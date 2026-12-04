// ─── TzdLang Language Server ─────────────────────────────────────────────
// 修复：局部变量带类型声明（var int a）和构造函数参数（Thread(target)）误报未声明的问题
// 新增：动态加载 C++ 解释器系统自带的 Native 类和函数

import antlr4 from "antlr4";
import TzdLangLexer from "../TzdLangLexer.mjs";
import TzdLangParser from "../TzdLangParser.mjs";
import { detectRecursions } from "./recursionDetector.mjs";

import path from "path";
import fs from "fs";
import { fileURLToPath } from "url";
import os from "os";
import { execFile } from "child_process";

import {
  createConnection,
  TextDocuments,
  Diagnostic,
  DiagnosticSeverity,
  CompletionItemKind,
  InsertTextFormat,
  Range,
  TextEdit,
  MarkupKind,
  TextDocumentSyncKind,
} from "vscode-languageserver/node";

import { TextDocument } from "vscode-languageserver-textdocument";

const __filename = fileURLToPath(import.meta.url);
const __dirname = path.dirname(__filename);

const connection = createConnection();
const documents = new TextDocuments(TextDocument);

let configuredToolsPath = "";
let configuredStdlibPath = "";
let configuredExtensionPath = "";
const workspaceRoots = [];

function uriToFsPath(uri) {
  if (!uri) return "";
  if (uri.startsWith("file:///"))
    return decodeURIComponent(uri.slice(8).replace(/\//g, path.sep));
  return uri;
}

function fsPathToUri(fsPath) {
  return "file:///" + fsPath.replace(/\\/g, "/");
}

function safeText(node) {
  try {
    if (!node) return "";
    if (typeof node.getText === "function") return node.getText();
    if (node.symbol && typeof node.symbol.text === "string")
      return node.symbol.text;
    return String(node.text ?? "");
  } catch {
    return "";
  }
}

function fileExistsSafe(filePath) {
  try {
    return fs.existsSync(filePath);
  } catch {
    return false;
  }
}

/**
 * 多源、深层、智能解析 import 路径
 * 支持:
 * 1. 相对路径: "gl/GLWindow.tzd", "./helper.tzd", "../lib/A.tzd"
 * 2. 点号语法: "gl.GLWindow" -> "gl/GLWindow.tzd"
 * 3. 省略后缀: "gl/GLWindow" -> "gl/GLWindow.tzd"
 * 4. 优先级检索:
 *    - 当前文档所在目录及逐级向上直至根目录的 stdlib 目录
 *    - 所有工作区 Workspace 文件夹及其 stdlib 目录
 *    - 客户端传入的自定义 stdlibPath
 *    - TzdTools.exe 所在目录及其子/父 stdlib 目录
 *    - 插件自身打包内置的 stdlib 目录
 */
const packageManifestCache = new Map(); // manifestPath -> { mtimeMs, manifest }
let packagesIndexBuilt = false;

function readCachedPackageManifest(manifestPath) {
  try {
    const norm = path.normalize(manifestPath);
    const stat = fs.statSync(norm);
    const prev = packageManifestCache.get(norm);
    if (prev && prev.mtimeMs === stat.mtimeMs) return prev.manifest;
    const raw = fs.readFileSync(norm, "utf8");
    const parsed = JSON.parse(raw);
    packageManifestCache.set(norm, { mtimeMs: stat.mtimeMs, manifest: parsed });
    return parsed;
  } catch (_) {
    return null;
  }
}

function getPackageRoots(docUri) {
  const roots = [];
  const seen = new Set();
  const addRoot = (dir) => {
    if (!dir) return;
    const norm = path.normalize(dir);
    const key = norm.toLowerCase();
    if (!seen.has(key) && fileExistsSafe(norm)) {
      try {
        if (fs.statSync(norm).isDirectory()) {
          seen.add(key);
          roots.push(norm);
        }
      } catch (_) {}
    }
  };

  const docFsPath = uriToFsPath(docUri);
  if (docFsPath) {
    let cur = path.dirname(docFsPath);
    for (let i = 0; i < 6; i++) {
      addRoot(path.join(cur, "tzd_packages"));
      const parent = path.dirname(cur);
      if (!parent || parent === cur) break;
      cur = parent;
    }
  }
  for (const ws of workspaceRoots) {
    if (ws) addRoot(path.join(ws, "tzd_packages"));
  }
  if (configuredToolsPath) {
    const toolsDir = path.dirname(configuredToolsPath);
    addRoot(path.join(toolsDir, "tzd_packages"));
    addRoot(path.join(toolsDir, "..", "tzd_packages"));
    addRoot(path.join(toolsDir, "..", "..", "tzd_packages"));
  }
  if (configuredExtensionPath) {
    addRoot(path.join(configuredExtensionPath, "tzd_packages"));
    addRoot(path.join(configuredExtensionPath, "..", "..", "tzd_packages"));
  }
  addRoot(path.resolve(__dirname, "..", "..", "..", "tzd_packages"));
  return roots;
}

function resolveImportPath(importStr, docUri) {
  if (!importStr || typeof importStr !== "string") return null;

  let raw = importStr.trim();
  if (
    (raw.startsWith('"') && raw.endsWith('"')) ||
    (raw.startsWith("'") && raw.endsWith("'"))
  ) {
    raw = raw.slice(1, -1).trim();
  }
  if (!raw) return null;

  // 1. 点号语法转路径: 如 gl.GLWindow -> gl/GLWindow.tzd
  if (!raw.includes("/") && !raw.includes("\\") && raw.includes(".")) {
    raw = raw.replace(/\./g, "/") + ".tzd";
  }

  // 2. 构造文件名候选（原样与补全 .tzd）
  const candidates = [raw];
  if (!raw.endsWith(".tzd")) {
    candidates.push(raw + ".tzd");
  }

  // 3. 同时支持带或不带 "stdlib/" 前缀
  const altCandidates = [];
  for (const c of candidates) {
    altCandidates.push(c);
    if (c.startsWith("stdlib/") || c.startsWith("stdlib\\")) {
      altCandidates.push(c.slice(7));
    } else {
      altCandidates.push("stdlib/" + c);
    }
  }

  // 4. 绝对路径快速命中
  for (const c of altCandidates) {
    const normC = c.replace(/\//g, path.sep);
    if (path.isAbsolute(normC) && fileExistsSafe(normC)) {
      try {
        if (fs.statSync(normC).isFile()) return path.normalize(normC);
      } catch (_) {}
    }
  }

  // 5. 组装所有检索根目录
  const searchRoots = [];

  const docFsPath = uriToFsPath(docUri);
  if (docFsPath) {
    const docDir = path.dirname(docFsPath);
    searchRoots.push(docDir);
    searchRoots.push(path.join(docDir, "stdlib"));

    // 向上逐级检索父目录的 stdlib (最多回溯 6 层)
    let cur = docDir;
    for (let i = 0; i < 6; i++) {
      const parent = path.dirname(cur);
      if (!parent || parent === cur) break;
      searchRoots.push(path.join(parent, "stdlib"));
      searchRoots.push(parent);
      cur = parent;
    }
  }

  // 工作区目录
  for (const ws of workspaceRoots) {
    if (ws) {
      searchRoots.push(ws);
      searchRoots.push(path.join(ws, "stdlib"));
    }
  }

  // 配置的 stdlibPath
  if (configuredStdlibPath && fileExistsSafe(configuredStdlibPath)) {
    searchRoots.push(configuredStdlibPath);
  }

  // TzdTools.exe 所在目录
  if (configuredToolsPath) {
    const toolsDir = path.dirname(configuredToolsPath);
    searchRoots.push(toolsDir);
    searchRoots.push(path.join(toolsDir, "stdlib"));
    searchRoots.push(path.join(toolsDir, "..", "stdlib"));
    searchRoots.push(path.join(toolsDir, "..", "..", "stdlib"));
  }

  // 插件自身目录及内置 stdlib
  if (configuredExtensionPath) {
    searchRoots.push(path.join(configuredExtensionPath, "stdlib"));
    searchRoots.push(configuredExtensionPath);
  }
  searchRoots.push(path.resolve(__dirname, "..", "stdlib"));
  searchRoots.push(path.resolve(__dirname, ".."));
  searchRoots.push(path.resolve(__dirname, "..", "..", "stdlib"));
  searchRoots.push(path.resolve(__dirname, "..", "..", "..", "stdlib"));
  searchRoots.push(path.resolve(__dirname, "..", "..", "..", "x64", "Release", "stdlib"));

  // 6. 依次比对并验证文件存在
  const tested = new Set();
  for (const root of searchRoots) {
    if (!root) continue;
    for (const c of altCandidates) {
      const normC = c.replace(/\//g, path.sep);
      const fullPath = path.resolve(root, normC);
      const lower = fullPath.toLowerCase();
      if (tested.has(lower)) continue;
      tested.add(lower);
      if (fileExistsSafe(fullPath)) {
        try {
          if (fs.statSync(fullPath).isFile()) {
            return path.normalize(fullPath);
          }
        } catch (_) {}
      }
    }
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
}

// ──────────────────────────────────────────────────────────────────────────
// 全局缓存与白名单
// ──────────────────────────────────────────────────────────────────────────
const classCache = new Map();
const globalFunctionsCache = new Map(); // fnName -> [{ name, signature, argsCount, location, docComment }]
const globalVariablesCache = new Map(); // varName -> { name, type, isConst, value, location }

let defaultBuiltins = { classes: ["Runtime"], functions: [], docs: {} };
try {
  const bPath = path.join(__dirname, "builtins.json");
  if (fs.existsSync(bPath)) {
    defaultBuiltins = JSON.parse(fs.readFileSync(bPath, "utf-8"));
  }
} catch (e) {
  console.error("Failed to load builtins.json:", e);
}

const cachedRuntimeSymbols = {
  classes: Array.isArray(defaultBuiltins.classes) ? [...defaultBuiltins.classes] : ["Runtime"],
  functions: Array.isArray(defaultBuiltins.functions) ? [...defaultBuiltins.functions] : [],
  docs: defaultBuiltins.docs || {},
};

function getBuiltinDocMarkdown(fnName) {
  const d = cachedRuntimeSymbols.docs[fnName];
  if (!d) {
    if (cachedRuntimeSymbols.functions.includes(fnName)) {
      return `### ⚡ 本地原生函数: \`${fnName}()\`\n\nTzdLang 运行时内置 Native C++ 函数。`;
    }
    return null;
  }
  let md = `### ⚡ 内置本地函数: \`${d.signature || fnName + "()"}\`\n\n${d.summary || ""}\n\n`;
  if (d.params && d.params.length > 0) {
    md += `**参数:**\n`;
    for (const p of d.params) {
      md += `- \`${p.name}\` (${p.type || "any"}): ${p.desc || ""}\n`;
    }
    md += `\n`;
  }
  if (d.returns) {
    md += `**返回值:**\n- ${d.returns}\n\n`;
  }
  if (d.example) {
    md += `**示例:**\n\`\`\`tzdlang\n${d.example}\n\`\`\`\n`;
  }
  return md;
}

function isBuiltinFunction(name) {
  return (
    cachedRuntimeSymbols.functions.includes(name) ||
    Boolean(cachedRuntimeSymbols.docs[name])
  );
}


const KEYWORDS = new Set([
  "enum",
  "var",
  "let",
  "const",
  "class",
  "fun",
  "return",
  "ret",
  "import",
  "if",
  "else",
  "while",
  "for",
  "break",
  "continue",
  "switch",
  "case",
  "default",
  "try",
  "catch",
  "throw",
  "new",
  "this",
  "super",
  "true",
  "false",
  "null",
  "print",
  "printf",
  "out",
  "int",
  "float",
  "string",
  "bool",
  "void",
  "ptr",
  "pointer",
  "function",
  "in",
  "native",
  "abstract",
  "static",
  "public",
  "private",
  "protected",
  "Runtime",
  "extends",
  "double",
  "long",
  "char",
  "byte",
  "short",
  "any",
  "object",
  "f32",
  "f64",
  "i32",
  "i64",
  "Map",
  "hwnd",
  "fn",
  "gpu",
]);

// ──────────────────────────────────────────────────────────────────────────
// C++ 动态反射提取
// ──────────────────────────────────────────────────────────────────────────

function fetchRuntimeSymbolsFromCpp(toolsPath) {
  if (!toolsPath || !fileExistsSafe(toolsPath)) return;

  const tempDir = os.tmpdir();
  const tempFilePath = path.join(tempDir, "tzd_get_symbols_temp.tzd");
  const scriptContent = "print(getSymbols());\n";

  try {
    fs.writeFileSync(tempFilePath, scriptContent, "utf-8");
  } catch (e) {
    connection.console.error("[TzdLang] 无法创建临时反射脚本文件:" + e);
    return;
  }

  const args = [`--runMainTzd=${tempFilePath}`];

  execFile(toolsPath, args, (error, stdout, stderr) => {
    fs.unlink(tempFilePath, () => {});

    if (error) {
      connection.console.error("[TzdLang] 动态同步 C++ 符号失败: " + error.message);
      return;
    }

    if (!stdout || !stdout.trim()) return;

    try {
      const cleanOutput = stdout.trim();
      const classesMatch = cleanOutput.match(/"classes"\s*:\s*\[([^\]]*)\]/);
      const functionsMatch = cleanOutput.match(
        /"functions"\s*:\s*\[([^\]]*)\]/,
      );

      if (classesMatch && classesMatch[1]) {
        const parsedClasses = classesMatch[1]
          .replace(/"/g, "")
          .split(",")
          .map((item) => item.trim())
          .filter((item) => item.length > 0);
        for (const c of parsedClasses) {
          if (!cachedRuntimeSymbols.classes.includes(c)) {
            cachedRuntimeSymbols.classes.push(c);
          }
        }
      }
      if (functionsMatch && functionsMatch[1]) {
        const parsedFunctions = functionsMatch[1]
          .replace(/"/g, "")
          .split(",")
          .map((item) => item.trim())
          .filter((item) => item.length > 0);
        for (const f of parsedFunctions) {
          if (!cachedRuntimeSymbols.functions.includes(f)) {
            cachedRuntimeSymbols.functions.push(f);
          }
        }
      }

      connection.console.log(
        `[TzdLang] 成功同步 C++ 符号！加载系统函数: ${cachedRuntimeSymbols.functions.length} 个, 系统类: ${cachedRuntimeSymbols.classes.length} 个`,
      );

      // 同步完成后重新校验所有已打开的文档，立即清除误报的未声明错误
      for (const doc of documents.all()) {
        validateDocument(doc);
      }
    } catch (e) {
      connection.console.error("[TzdLang] 解析 C++ 符号失败: " + e);
    }
  });
}

// ──────────────────────────────────────────────────────────────────────────
// 解析器与 AST 提取
// ──────────────────────────────────────────────────────────────────────────

function parseTzd(text) {
  const chars = new antlr4.InputStream(text);
  const lexer = new TzdLangLexer(chars);
  const tokens = new antlr4.CommonTokenStream(lexer);
  const parser = new TzdLangParser(tokens);
  parser.buildParseTrees = true;

  const errListener = new (class extends antlr4.error.ErrorListener {
    constructor() {
      super();
      this.errors = [];
    }
    syntaxError(recognizer, sym, line, col, msg) {
      this.errors.push({
        line: Math.max(line - 1, 0),
        column: Math.max(col, 0),
        message: msg,
        sym,
      });
    }
  })();
  parser.removeErrorListeners();
  parser.addErrorListener(errListener);
  let tree = null;
  try {
    tree = parser.program();
  } catch (e) {}
  const diagnostics = errListener.errors.map((e) => {
    const line = e.line;
    const col = e.column;
    const len =
      e.sym && e.sym.stop >= e.sym.start ? e.sym.stop - e.sym.start + 1 : 1;
    return Diagnostic.create(
      Range.create(line, col, line, col + Math.max(len, 1)),
      e.message || "Syntax error",
      DiagnosticSeverity.Error,
      "tzdlang",
    );
  });
  return { tree, diagnostics };
}

function collectEveryNode(tree, cb) {
  if (!tree) return;
  const stack = [tree];
  while (stack.length) {
    const node = stack.pop();
    if (!node || node.ruleIndex === undefined) continue;
    cb(node);
    if (node.children && node.children.length) {
      for (let i = node.children.length - 1; i >= 0; i--) {
        const c = node.children[i];
        if (c && typeof c === "object") stack.push(c);
      }
    }
  }
}

function extractClassDefs(tree, text, uri) {
  const defs = [];
  if (!tree) return defs;
  const lines = text.split("\n");

  collectEveryNode(tree, (node) => {
    if (node.ruleIndex === 8) {
      // ClassDecl
      try {
        const qn =
          typeof node.qualifiedName === "function"
            ? node.qualifiedName(0)
            : null;
        const className = qn ? safeText(qn) : "";
        if (!className) return;

        let parentName = null;
        if (
          typeof node.qualifiedName === "function" &&
          node.qualifiedName().length > 1
        ) {
          parentName = safeText(node.qualifiedName(1)) || null;
        } else {
          const children = node.children || [];
          for (let i = 0; i < children.length; i++) {
            const txt = safeText(children[i]);
            if (txt === "extends" || txt === ":") {
              if (i + 1 < children.length)
                parentName = safeText(children[i + 1]) || null;
            }
          }
        }

        const startLine = node.start ? Math.max(node.start.line - 1, 0) : 0;
        const stopLine = node.stop
          ? Math.max(node.stop.line - 1, 0)
          : lines.length - 1;
        const members = [];

        // ⭐ 优先从 AST 语法树提取成员（精准捕获静态方法、普通方法、构造函数、属性）
        const body =
          typeof node.classBody === "function" ? node.classBody() : null;
        if (body && typeof body.classMember === "function") {
          const cms = body.classMember();
          for (const cm of cms) {
            const md =
              typeof cm.memberDecl === "function" ? cm.memberDecl() : null;
            if (!md) continue;

            if (
              md instanceof TzdLangParser.MethodStaticDeclContext ||
              md instanceof TzdLangParser.MethodDeclContext ||
              md instanceof TzdLangParser.MethodAbstractDeclContext
            ) {
              const idNode =
                typeof md.IDENTIFIER === "function" ? md.IDENTIFIER() : null;
              if (!idNode) continue;
              const singleId = Array.isArray(idNode) ? idNode[0] : idNode;
              if (!singleId) continue;
              const name = singleId.getText();
              const sym =
                singleId.symbol ||
                (typeof singleId.getSymbol === "function"
                  ? singleId.getSymbol()
                  : null);
              const mLine = sym ? sym.line - 1 : 0;
              const mCol = sym ? sym.column : 0;

              const pl =
                typeof md.paramList === "function" ? md.paramList() : null;
              const signature = pl ? pl.getText() : "";
              const argsCount =
                pl && typeof pl.param === "function" ? pl.param().length : 0;
              const isStatic =
                md instanceof TzdLangParser.MethodStaticDeclContext;
              const tt =
                typeof md.typeType === "function" ? md.typeType() : null;
              const returnType = tt ? tt.getText() : "";

              let bodyText = "";
              const b = typeof md.block === "function" ? md.block() : null;
              if (b && b.start && b.stop) {
                bodyText = text.slice(b.start.start, b.stop.stop + 1);
              }

              members.push({
                name,
                kind: "method",
                isStatic,
                signature,
                returnType,
                argsCount,
                bodyText,
                location: {
                  uri,
                  range: Range.create(mLine, mCol, mLine, mCol + name.length),
                },
              });
            } else if (md instanceof TzdLangParser.ConstructorDeclContext) {
              const idNode =
                typeof md.IDENTIFIER === "function" ? md.IDENTIFIER() : null;
              if (!idNode) continue;
              const singleId = Array.isArray(idNode) ? idNode[0] : idNode;
              if (!singleId) continue;
              const name = singleId.getText();
              const sym =
                singleId.symbol ||
                (typeof singleId.getSymbol === "function"
                  ? singleId.getSymbol()
                  : null);
              const mLine = sym ? sym.line - 1 : 0;
              const mCol = sym ? sym.column : 0;

              const pl =
                typeof md.paramList === "function" ? md.paramList() : null;
              const signature = pl ? pl.getText() : "";
              const argsCount =
                pl && typeof pl.param === "function" ? pl.param().length : 0;

              members.push({
                name,
                kind: "constructor",
                signature,
                argsCount,
                location: {
                  uri,
                  range: Range.create(mLine, mCol, mLine, mCol + name.length),
                },
              });
            } else if (
              md instanceof TzdLangParser.FieldVarDeclContext ||
              md instanceof TzdLangParser.FieldLetDeclContext ||
              md instanceof TzdLangParser.FieldConstDeclContext
            ) {
              const idNode =
                typeof md.IDENTIFIER === "function" ? md.IDENTIFIER() : null;
              if (idNode) {
                const singleId = Array.isArray(idNode) ? idNode[0] : idNode;
                if (singleId) {
                  const name = singleId.getText();
                  const sym =
                    singleId.symbol ||
                    (typeof singleId.getSymbol === "function"
                      ? singleId.getSymbol()
                      : null);
                  const mLine = sym ? sym.line - 1 : 0;
                  const mCol = sym ? sym.column : 0;
                  const tt =
                    typeof md.typeType === "function" ? md.typeType() : null;
                  let type = tt ? tt.getText() : null;
                  const expr =
                    typeof md.expression === "function"
                      ? md.expression()
                      : null;
                  let initStr = "";
                  if (expr && expr.start && expr.stop) {
                    initStr = text
                      .slice(expr.start.start, expr.stop.stop + 1)
                      .trim();
                  }
                  if (!type && initStr) {
                    const newM = initStr.match(/^new\s+([A-Z][a-zA-Z0-9_]*)/);
                    if (newM) type = newM[1];
                    else if (/^-?\d+\.\d+$/.test(initStr)) type = "float";
                    else if (/^-?\d+$/.test(initStr)) type = "int";
                    else if (/^"(?:[^"\\]|\\.)*"$/.test(initStr)) type = "string";
                    else if (initStr === "true" || initStr === "false")
                      type = "bool";
                  }
                  const isConst = md instanceof TzdLangParser.FieldConstDeclContext;
                  const isStatic = isConst || (typeof md.STATIC === "function" && !!md.STATIC());
                  members.push({
                    name,
                    kind: "field",
                    type,
                    isStatic,
                    isConst,
                    value: initStr,
                    location: {
                      uri,
                      range: Range.create(
                        mLine,
                        mCol,
                        mLine,
                        mCol + name.length,
                      ),
                    },
                  });
                }
              }
            }
          }
        }

        // 回退机制：若 AST 无法提取到成员，使用支持所有修饰符的行正则提取
        if (members.length === 0) {
          let depth = 0;
          for (let i = startLine; i <= stopLine; i++) {
            const lineStr = lines[i];
            const cleanLine = lineStr
              .replace(/"(?:[^"\\]|\\.)*"/g, '""')
              .replace(/\/\/.*/, "");
            const lineStartDepth = depth;
            for (let char of cleanLine) {
              if (char === "{") depth++;
              else if (char === "}") depth--;
            }
            if (lineStartDepth === 1) {
              let m = lineStr.match(
                /^\s*(?:(?:public|private|protected|static)\s+)*(var|let|const)\s+(?:([a-zA-Z_]\w*)\s+)?([a-zA-Z_]\w*)(?:\s*=\s*(.*?))?(?:;|$)/,
              );
              if (m) {
                const declKind = m[1];
                let type = m[2] || null;
                const name = m[3];
                const initExpr = m[4] ? m[4].trim() : "";
                const isConst = declKind === "const";
                const isStatic = isConst || /^\s*(?:(?:public|private|protected)\s+)*static\b/.test(lineStr);
                if (!type && initExpr) {
                  const newM = initExpr.match(/^new\s+([A-Z][a-zA-Z0-9_]*)/);
                  if (newM) type = newM[1];
                  else if (/^-?\d+\.\d+$/.test(initExpr)) type = "float";
                  else if (/^-?\d+$/.test(initExpr)) type = "int";
                  else if (/^"(?:[^"\\]|\\.)*"$/.test(initExpr))
                    type = "string";
                  else if (initExpr === "true" || initExpr === "false")
                    type = "bool";
                }
                const col = lineStr.indexOf(name);
                members.push({
                  name,
                  kind: "field",
                  type,
                  isStatic,
                  isConst,
                  value: initExpr,
                  location: {
                    uri,
                    range: Range.create(i, col, i, col + name.length),
                  },
                });
                continue;
              }
              m = lineStr.match(
                /^\s*(?:(?:public|private|protected|static|abstract)\s+)*fun\s+([a-zA-Z_]\w*)\s*\((.*?)\)(?:\s*->\s*([a-zA-Z_]\w*(?:\[\])?))?/,
              );
              if (m) {
                const col = lineStr.indexOf(m[1]);
                const returnType = m[3] || "";
                const args = m[2]
                  .split(",")
                  .map((x) => x.trim())
                  .filter((x) => x.length > 0);

                let bodyLines = [];
                let bDepth = 0;
                let started = false;
                for (let j = i; j <= stopLine; j++) {
                  const l = lines[j];
                  bodyLines.push(l);
                  for (const c of l
                    .replace(/"(?:[^"\\]|\\.)*"/g, '""')
                    .replace(/\/\/.*/, "")) {
                    if (c === "{") {
                      bDepth++;
                      started = true;
                    } else if (c === "}") {
                      bDepth--;
                    }
                  }
                  if (started && bDepth === 0) break;
                }

                members.push({
                  name: m[1],
                  kind: "method",
                  isStatic:
                    /^\s*static\b/.test(lineStr) ||
                    /\bstatic\s+fun\b/.test(lineStr),
                  signature: m[2],
                  returnType,
                  argsCount: args.length,
                  bodyText: bodyLines.join("\n"),
                  location: {
                    uri,
                    range: Range.create(i, col, i, col + m[1].length),
                  },
                });
                continue;
              }
              m = lineStr.match(
                new RegExp(
                  `^\\s*(?:(?:public|private|protected)\\s+)*${className}\\s*\\((.*?)\\)`,
                ),
              );
              if (m) {
                const col = lineStr.indexOf(className);
                const args = m[1]
                  .split(",")
                  .map((x) => x.trim())
                  .filter((x) => x.length > 0);
                members.push({
                  name: className,
                  kind: "constructor",
                  signature: m[1],
                  argsCount: args.length,
                  location: {
                    uri,
                    range: Range.create(i, col, i, col + className.length),
                  },
                });
              }
            }
          }
        }

        defs.push({
          className,
          parentName,
          file: uri,
          members,
          range: {
            start: { line: startLine, character: 0 },
            end: { line: stopLine, character: 0 },
          },
        });
      } catch {}
    }
  });
  return defs;
}

/**
 * 提取文本中的所有 import 语句
 */
function extractImportStatements(text) {
  const results = [];
  if (!text) return results;
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i++) {
    const rawLine = lines[i];
    const cleanLine = rawLine.replace(/\/\/.*/, "");
    const m = cleanLine.match(/^\s*import\s+["']([^"']+)["']\s*;?/);
    if (m) {
      const rawPath = m[1];
      const quoteStart = rawLine.indexOf(rawPath) - 1;
      const quoteEnd = quoteStart + rawPath.length + 2;
      results.push({
        line: i,
        rawPath,
        range: Range.create(i, Math.max(quoteStart, 0), i, quoteEnd),
        fullLineRange: Range.create(i, 0, i, rawLine.length),
      });
    }
  }
  return results;
}

/**
 * 提取文件中的顶层全局函数（严格限定在 braceDepth === 0 的全局作用域，类内方法不在此列）
 */
function extractTopLevelFunctions(text, uri) {
  const funcs = [];
  if (!text) return funcs;
  const lines = text.split("\n");
  let inBlockComment = false;
  let braceDepth = 0;

  for (let i = 0; i < lines.length; i++) {
    const rawLine = lines[i];
    let cleanLine = rawLine.replace(/"(?:[^"\\]|\\.)*"/g, '""');

    if (inBlockComment) {
      if (cleanLine.includes("*/")) {
        cleanLine = cleanLine.slice(cleanLine.indexOf("*/") + 2);
        inBlockComment = false;
      } else {
        continue;
      }
    }
    if (cleanLine.includes("/*")) {
      const startIdx = cleanLine.indexOf("/*");
      const endIdx = cleanLine.indexOf("*/", startIdx + 2);
      if (endIdx !== -1) {
        cleanLine = cleanLine.slice(0, startIdx) + cleanLine.slice(endIdx + 2);
      } else {
        cleanLine = cleanLine.slice(0, startIdx);
        inBlockComment = true;
      }
    }
    cleanLine = cleanLine.replace(/\/\/.*/, "");
    if (!cleanLine.trim()) continue;

    // 只有处于顶层全局作用域 (braceDepth === 0) 或 module 顶层时，声明的函数才是全局函数
    const isModuleOpen = /^\s*module\s+[a-zA-Z_][\w.]*\s*\{/.test(cleanLine);
    if (braceDepth === 0 || (braceDepth === 1 && /\bmodule\b/.test(text))) {
      const m = cleanLine.match(
        /^\s*(?:(?:public|private|protected|static|abstract|native)\s+)*fun\s+([a-zA-Z_]\w*)\s*\((.*?)\)(?:\s*->\s*([a-zA-Z_]\w*(?:\[\])?))?/
      );
      if (m) {
        const fnName = m[1];
        const paramStr = m[2];
        const returnType = m[3] || "";
        const col = rawLine.indexOf(fnName);
        const args = paramStr
          .split(",")
          .map((x) => x.trim())
          .filter((x) => x.length > 0);
        const docComment = extractDocComment(text, i);
        const fnDef = {
          name: fnName,
          signature: paramStr,
          returnType: returnType,
          argsCount: args.length,
          location: {
            uri,
            range: Range.create(i, col, i, col + fnName.length),
          },
          docComment,
        };
        funcs.push(fnDef);

        if (!globalFunctionsCache.has(fnName)) {
          globalFunctionsCache.set(fnName, []);
        }
        const list = globalFunctionsCache.get(fnName);
        if (
          !list.some(
            (existing) =>
              existing.location.uri === uri &&
              existing.location.range.start.line === i
          )
        ) {
          list.push(fnDef);
        }
      }
    }

    // 统计大括号深度
    for (const ch of cleanLine) {
      if (ch === "{") braceDepth++;
      else if (ch === "}") braceDepth = Math.max(0, braceDepth - 1);
    }
  }
  return funcs;
}

/**
 * 提取文件中的顶层常量与变量（严格限定在 braceDepth === 0 的全局作用域）
 */
function extractTopLevelVariables(text, uri) {
  const vars = [];
  if (!text) return vars;
  const lines = text.split("\n");
  let inBlockComment = false;
  let braceDepth = 0;

  for (let i = 0; i < lines.length; i++) {
    const rawLine = lines[i];
    let cleanLine = rawLine
      .replace(/"(?:[^"\\]|\\.)*"/g, '""')
      .replace(/\/\/.*/, "");

    if (inBlockComment) {
      if (cleanLine.includes("*/")) {
        cleanLine = cleanLine.slice(cleanLine.indexOf("*/") + 2);
        inBlockComment = false;
      } else {
        continue;
      }
    }
    if (cleanLine.includes("/*")) {
      const startIdx = cleanLine.indexOf("/*");
      const endIdx = cleanLine.indexOf("*/", startIdx + 2);
      if (endIdx !== -1) {
        cleanLine = cleanLine.slice(0, startIdx) + cleanLine.slice(endIdx + 2);
      } else {
        cleanLine = cleanLine.slice(0, startIdx);
        inBlockComment = true;
      }
    }
    if (!cleanLine.trim()) continue;

    // 仅在顶层全局作用域 (braceDepth === 0) 记录全局变量
    if (braceDepth === 0) {
      const m = cleanLine.match(
        /^\s*(const|var|let)\s+(?:([a-zA-Z_]\w*)\s+)?([a-zA-Z_]\w*)\s*(?:=\s*(.*?))?(?:;|$)/
      );
      if (m) {
        const declKind = m[1];
        const type = m[2] || null;
        const name = m[3];
        const initVal = m[4] ? m[4].trim() : "";
        const isConst = declKind === "const";
        const col = rawLine.indexOf(name);
        const varDef = {
          name,
          type,
          isConst,
          value: initVal,
          location: {
            uri,
            range: Range.create(i, col, i, col + name.length),
          },
        };
        vars.push(varDef);
        globalVariablesCache.set(name, varDef);
      }
    }

    // 统计大括号深度
    for (const ch of cleanLine) {
      if (ch === "{") braceDepth++;
      else if (ch === "}") braceDepth = Math.max(0, braceDepth - 1);
    }
  }
  return vars;
}

/**
 * 递归加载并分析 import 的所有文件及其子 import
 */
const indexedFilesMtime = new Map(); // normFsPath -> mtimeMs
let stdlibIndexBuilt = false;

function indexSingleTzdFile(resolvedPath, visited = new Set()) {
  if (!resolvedPath || !fileExistsSafe(resolvedPath)) return;
  const normResolved = path.normalize(resolvedPath).toLowerCase();
  if (visited.has(normResolved)) return;
  visited.add(normResolved);

  try {
    const mtimeMs = fs.statSync(resolvedPath).mtimeMs;
    if (indexedFilesMtime.get(normResolved) === mtimeMs) {
      return; // Already indexed and unchanged
    }
    const fileContent = fs.readFileSync(resolvedPath, "utf-8");
    const fileUri = fsPathToUri(resolvedPath);

    extractTopLevelFunctions(fileContent, fileUri);
    extractTopLevelVariables(fileContent, fileUri);

    const { tree } = parseTzd(fileContent);
    const defs = extractClassDefs(tree, fileContent, fileUri);
    for (const def of defs) {
      classCache.set(def.className, def);
    }
    classCache.set(resolvedPath, { _file: true });
    indexedFilesMtime.set(normResolved, mtimeMs);

    loadImportClasses(fileContent, fileUri, visited);
  } catch (_) {}
}

function buildPackagesIndex(force = false) {
  if (packagesIndexBuilt && !force) return;
  packagesIndexBuilt = true;
  const pkgRoots = getPackageRoots(null);
  const visited = new Set();
  for (const pkgRoot of pkgRoots) {
    try {
      const entries = fs.readdirSync(pkgRoot, { withFileTypes: true });
      for (const ent of entries) {
        if (!ent.isDirectory()) continue;
        const pkgDir = path.join(pkgRoot, ent.name);
        const manifestPath = path.join(pkgDir, "tzdpkg.json");
        if (fileExistsSafe(manifestPath)) {
          const m = readCachedPackageManifest(manifestPath);
          if (m && m.entry) {
            const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
            if (fileExistsSafe(entryFile)) indexSingleTzdFile(entryFile, visited);
          }
        }
        const srcDir = path.join(pkgDir, "src");
        if (fileExistsSafe(srcDir)) {
          const walkPkg = (dir) => {
            try {
              for (const se of fs.readdirSync(dir, { withFileTypes: true })) {
                const full = path.join(dir, se.name);
                if (se.isDirectory()) walkPkg(full);
                else if (se.isFile() && se.name.endsWith(".tzd")) indexSingleTzdFile(full, visited);
              }
            } catch (_) {}
          };
          walkPkg(srcDir);
        }
      }
    } catch (_) {}
  }
}

function buildStdlibIndex() {
  if (stdlibIndexBuilt) return;
  stdlibIndexBuilt = true;
  const candidateDirs = [];
  if (configuredStdlibPath && fileExistsSafe(configuredStdlibPath)) {
    candidateDirs.push(configuredStdlibPath);
  }
  for (const ws of workspaceRoots) {
    const wsStd = path.join(ws, "stdlib");
    if (fileExistsSafe(wsStd)) candidateDirs.push(wsStd);
  }
  if (configuredExtensionPath) {
    const extStd = path.join(configuredExtensionPath, "stdlib");
    if (fileExistsSafe(extStd)) candidateDirs.push(extStd);
  }
  const visited = new Set();
  const walk = (dir) => {
    try {
      const entries = fs.readdirSync(dir, { withFileTypes: true });
      for (const ent of entries) {
        const full = path.join(dir, ent.name);
        if (ent.isDirectory()) walk(full);
        else if (ent.isFile() && ent.name.endsWith(".tzd")) indexSingleTzdFile(full, visited);
      }
    } catch (_) {}
  };
  for (const d of candidateDirs) walk(d);
  buildPackagesIndex(false);
}

function loadImportClasses(docText, docUri, visited = new Set()) {
  if (!docText) return;
  const docFsPath = uriToFsPath(docUri);
  if (docFsPath) visited.add(path.normalize(docFsPath).toLowerCase());

  const importStmts = extractImportStatements(docText);
  for (const item of importStmts) {
    const resolved = resolveImportPath(item.rawPath, docUri);
    if (!resolved || !fileExistsSafe(resolved)) continue;
    indexSingleTzdFile(resolved, visited);
  }
}

function getMembersIncludingInherited(className, seen = new Set()) {
  if (!className || seen.has(className)) return [];
  seen.add(className);
  const def = classCache.get(className);
  if (!def) return [];

  const result = Array.isArray(def.members) ? [...def.members] : [];
  if (def.parentName) {
    const parentMembers = getMembersIncludingInherited(def.parentName, seen);
    const ownNames = new Set(result.map((m) => m.name));
    for (const pm of parentMembers) {
      if (!ownNames.has(pm.name)) result.push(pm);
    }
  }
  return result;
}

/**
 * 提取某行前面紧邻的多行注释块（/** ... * / 或 /* ... * /）作为文档字符串。
 * lineNum 是声明所在行（0-indexed），会向上扫描查找注释。
 */
function extractDocComment(text, lineNum) {
  if (lineNum == null || lineNum < 0) return null;
  const lines = text.split("\n");

  // 向上跳过空行
  let i = lineNum - 1;
  while (i >= 0 && /^\s*$/.test(lines[i])) i--;
  if (i < 0) return null;

  // 找到以 */ 结尾的行
  if (!/\*\/\s*$/.test(lines[i])) return null;
  const closeIdx = i;

  // 向上找 /*
  let openIdx = -1;
  for (let j = closeIdx; j >= 0; j--) {
    if (/\/\*/.test(lines[j])) {
      openIdx = j;
      break;
    }
  }
  if (openIdx < 0) return null;

  // 取出注释内容，清理前缀符号（* 等）
  const commentLines = lines.slice(openIdx, closeIdx + 1);
  const cleaned = commentLines
    .map((l) =>
      l
        .replace(/^\s*\/\*+\s?/, "")
        .replace(/\s*\*+\/\s*$/, "")
        .replace(/^\s*\*\s?/, "")
    )
    .filter((l) => l.trim() !== "" || commentLines.length > 2);

  const content = cleaned.join("\n").trim();
  return content || null;
}

function extractParamInfo(arg) {
  let s = arg.trim();
  if (!s) return null;
  if (s.includes("=")) {
    s = s.split("=")[0].trim();
  }
  let type = "any";
  let name = "";
  if (s.includes(":")) {
    const parts = s.split(":");
    name = parts[0].trim();
    type = parts[1].trim();
  } else {
    const parts = s.split(/\s+/);
    if (parts.length > 1) {
      type = parts[0];
      name = parts[parts.length - 1];
    } else {
      name = parts[0];
    }
  }
  name = name.replace(/^[^\w]+|[^\w]+$/g, "");
  return name ? { name, type } : null;
}

// ⭐ IDEA 级作用域感知：提取光标处可见的局部变量、解构变量、类型变量、循环变量、枚举与函数参数
function extractVisibleLocals(text, cursorLine = -1) {
  const lines = text.split("\n");
  const maxLine = cursorLine >= 0 ? Math.min(cursorLine, lines.length - 1) : lines.length - 1;
  // Scope stack: each entry is { depth, vars: Map<name, info>, isFunc: bool }
  const scopeStack = [{ depth: 0, vars: new Map(), isFunc: false }];
  let braceDepth = 0;
  let pendingParams = null; // params parsed from `fun(...)` line before `{`

  const addVar = (name, info) => {
    if (!name || KEYWORDS.has(name)) return;
    scopeStack[scopeStack.length - 1].vars.set(name, info);
  };

  for (let i = 0; i <= maxLine; i++) {
    const rawLine = lines[i];
    const line = rawLine.replace(/"(?:[^"\\]|\\.)*"/g, '""').replace(/\/\/.*/, "");

    // Function declaration (top-level or method)
    let m = line.match(/\bfun(?:\s+([a-zA-Z_]\w*))?\s*\((.*?)\)/);
    if (m) {
      if (m[1]) addVar(m[1], { kind: "function", line: i });
      const pList = [];
      m[2].split(",").forEach((arg) => {
        const info = extractParamInfo(arg);
        if (info) pList.push({ name: info.name, kind: "parameter", type: info.type, line: i });
      });
      if (line.includes("{")) {
        // Push function scope immediately after extracting params
      } else {
        pendingParams = pList;
      }
      if (line.includes("{")) pendingParams = pList;
    }

    // Constructor params: ClassName(params)
    const ctorM = !m ? line.match(/^\s*[A-Z]\w*\s*\((.*?)\)/) : null;
    if (ctorM) {
      const pList = [];
      ctorM[1].split(",").forEach((arg) => {
        const info = extractParamInfo(arg);
        if (info) pList.push({ name: info.name, kind: "parameter", type: info.type, line: i });
      });
      pendingParams = pList;
    }

    // Open braces -> push lexical scope
    const opens = (line.match(/\{/g) || []).length;
    const closes = (line.match(/\}/g) || []).length;
    for (let o = 0; o < opens; o++) {
      braceDepth++;
      const newScope = { depth: braceDepth, vars: new Map(), isFunc: Boolean(pendingParams) };
      scopeStack.push(newScope);
      if (pendingParams) {
        for (const p of pendingParams) newScope.vars.set(p.name, p);
        pendingParams = null;
      }
    }

    // 1. var / let / const [type] name (support multiple declarations on the same line)
    for (const vm of line.matchAll(/\b(?:var|let|const)\s+(?:([a-zA-Z_]\w*(?:\[\])?)\s+)?([a-zA-Z_]\w*)\b/g)) {
      addVar(vm[2], { kind: "variable", type: vm[1] || undefined, line: i });
    }

    // 2. Tuple destructuring: (a, b, c) = ... or var (a, b, c) = ...
    const tupM = line.match(/^\s*(?:var\s+)?\(([^)]+)\)\s*=/);
    if (tupM) {
      for (const part of tupM[1].split(",")) {
        const id = part.trim();
        if (/^[a-zA-Z_]\w*$/.test(id)) addVar(id, { kind: "variable", line: i });
      }
    }

    // 3. Type name = ... (including f32/f64/i32/i64/Map/Class[])
    m = line.match(/\b([A-Z]\w*|int|float|double|long|short|byte|char|string|bool|void|ptr|pointer|hwnd|function|fn|f32|f64|i32|i64|Map)(?:\[\])?\s+([a-zA-Z_]\w*)\s*(?:=|;|$)/);
    if (m) addVar(m[2], { kind: "variable", type: m[1], line: i });

    // 4. for (x : arr) foreach variable
    m = line.match(/\bfor\s*\(\s*(?:(?:var|[a-zA-Z_]\w*)\s+)?([a-zA-Z_]\w*)\s*:/);
    if (m) addVar(m[1], { kind: "variable", line: i });

    // 5. Implicit assignment c = 10;
    m = line.match(/(?:^|[{};]\s*)([a-zA-Z_]\w*)\s*(?:\+|-|\*|\/|%|&|\||\^)?=/);
    if (m) addVar(m[1], { kind: "variable", line: i });

    // 6. catch(e)
    m = line.match(/\bcatch\s*\(\s*([a-zA-Z_]\w*)\s*\)/);
    if (m) addVar(m[1], { kind: "variable", line: i });

    // 7. enum Foo { ... }
    m = line.match(/\benum\s+([a-zA-Z_]\w*)/);
    if (m) addVar(m[1], { kind: "enum", type: "enum", line: i });

    // Close braces -> pop scopes only when scope-filtering for a specific cursorLine (not when cursorLine < 0)
    if (cursorLine >= 0 && i < maxLine) {
      for (let c = 0; c < closes; c++) {
        braceDepth = Math.max(0, braceDepth - 1);
        while (scopeStack.length > 1 && scopeStack[scopeStack.length - 1].depth > braceDepth) {
          scopeStack.pop();
        }
      }
    }
  }

  const merged = new Map();
  for (const sc of scopeStack) {
    for (const [k, v] of sc.vars.entries()) {
      merged.set(k, v);
    }
  }
  return [...merged.entries()].map(([name, info]) => ({ name, ...info }));
}

function isInsideJitToGpu(text, cursorLine) {
  const lines = text.split("\n");
  let depth = 0;
  let inGpuFunc = false;
  let gpuFuncDepth = 0;
  for (let i = 0; i <= Math.min(cursorLine, lines.length - 1); i++) {
    const l = lines[i];
    if (/\bfun\s+[a-zA-Z_]\w*\s*\(/.test(l)) {
      const prev = i > 0 ? lines[i - 1] : "";
      if (/@JitToGpu\b/.test(prev) || /@JitToGpu\b/.test(l)) {
        inGpuFunc = true;
        gpuFuncDepth = depth;
      }
    }
    const opens = (l.match(/\{/g) || []).length;
    const closes = (l.match(/\}/g) || []).length;
    depth += opens - closes;
    if (inGpuFunc && closes > 0 && depth <= gpuFuncDepth) {
      inGpuFunc = false;
    }
  }
  return inGpuFunc;
}

function findClassAtLine(docUri, lineNum) {
  for (const def of classCache.values()) {
    if (
      def.file === docUri &&
      def.range &&
      def.range.start.line <= lineNum &&
      def.range.end.line >= lineNum
    ) {
      return def;
    }
  }
  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
}

function resolveVarType(varName, text, docUri, lineNum) {
  if (!varName) return null;
  if (varName === "this")
    return findClassAtLine(docUri, lineNum)?.className || null;
  if (varName === "super")
    return findClassAtLine(docUri, lineNum)?.parentName || null;

  // Reject non-identifier expressions (e.g. arbitrary call arguments) before building RegExp
  if (!/^[A-Za-z_][A-Za-z0-9_]*$/.test(varName)) return null;
  const escapedVar = varName.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");

  // ⭐ 核心修复：如果 varName 本身就是已知类名（例如静态方法/属性访问 MathToolkit.square），直接解析为其自身类型
  if (classCache.has(varName)) return varName;
  if (new RegExp(`\\bclass\\s+${escapedVar}\\b`).test(text)) return varName;

  const lines = text.split("\n");


  // 1. 显式类型声明 (例如: int a = ... / TestError erro = ... / a: f32[])
  const exactPattern = new RegExp(
    `^\\s*([A-Z][A-Za-z0-9_]*|int|float|double|long|short|byte|char|string|bool|ptr|pointer|hwnd|function|fn|f32|f64|i32|i64|Map)(?:\\[\\])?\\s+${escapedVar}\\b`,
  );
  const colonPattern = new RegExp(`\\b${escapedVar}\\s*:\\s*([A-Za-z_][A-Za-z0-9_]*(?:\\[\\])?)`);
  for (let i = Math.min(lineNum, lines.length - 1); i >= 0; i--) {
    let m = lines[i].match(exactPattern);
    if (m) return m[1];
    let cm = lines[i].match(colonPattern);
    if (cm) return cm[1];
  }

  // 2. new 实例化推断 (例如: var err = new TestError / err = new TestError)
  const newPattern = new RegExp(
    `\\b(?:var|let|const|)\\s*${escapedVar}\\s*=\\s*new\\s+([A-Z][A-Za-z0-9_]*)`,
  );
  for (let i = Math.min(lineNum, lines.length - 1); i >= 0; i--) {
    let m = lines[i].match(newPattern);
    if (m) return m[1];
  }

  // 3. 字面量或表达式赋值推断 (例如: x = "100" / x = 12.3 / x = fn<<<...>>>(...) / x = new Test().a())
  const assignRegex = new RegExp(
    `\\b(?:var|let|const|)\\s*${escapedVar}\\s*=\\s*(.*);?`,
  );
  for (let i = Math.min(lineNum, lines.length - 1); i >= 0; i--) {
    let m = lines[i].match(assignRegex);
    if (m) {
      let val = m[1].trim().replace(/;$/, "").trim();
      if (val.startsWith('"') || val.startsWith("'")) return "string";
      if (val === "true" || val === "false") return "bool";
      if (/^-?\d+\.\d+$/.test(val)) return "float";
      if (/^-?\d+$/.test(val)) return "int";
      if (val.startsWith("[")) return "array";
      if (val.startsWith("{")) return "Map";
      if (val.startsWith("(") && val.includes(",")) return "tuple";
      const gpuLaunchM = val.match(/^([a-zA-Z_]\w*)\s*<<<[\s\S]*?>>>\s*\(/);
      if (gpuLaunchM) {
        const gf = globalFunctionsCache.get(gpuLaunchM[1]);
        if (gf && gf[0]?.returnType) return gf[0].returnType + "[]";
        return "array";
      }
      if (val.startsWith("new ")) {
        const nm = val.match(/^new\s+([A-Z][a-zA-Z0-9_]*)/);
        if (nm && !val.includes(".")) return nm[1];
      }
      if (val.includes(".") || val.endsWith(")")) {
        const t = evaluateChainType(val, docUri, i, text);
        if (t) return t;
      }
    }
    const tupAssignM = lines[i].match(new RegExp(`^\\s*(?:var\\s+)?\\([^)]*\\b${varName}\\b[^)]*\\)\\s*=\\s*(.*);?$`));
    if (tupAssignM) {
      const rhs = tupAssignM[1].trim();
      if (/<<<[\s\S]*?>>>/.test(rhs)) return "array";
    }
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
}

function extractExpressionBeforeDot(text) {
  let i = text.length - 1;
  while (i >= 0 && /\s/.test(text[i])) i--;
  if (i < 0 || text[i] !== ".") return "";
  i--; // skip dot
  while (i >= 0 && /\s/.test(text[i])) i--;
  if (i < 0) return "";

  let end = i + 1;
  let parenDepth = 0;
  let bracketDepth = 0;
  let inString = false;
  let stringChar = "";

  while (i >= 0) {
    const ch = text[i];
    if (inString) {
      if (ch === stringChar && (i === 0 || text[i - 1] !== "\\")) {
        inString = false;
      }
      i--;
      continue;
    }
    if (ch === '"' || ch === "'") {
      inString = true;
      stringChar = ch;
      i--;
      continue;
    }
    if (ch === ")" || ch === "]") {
      if (ch === ")") parenDepth++;
      else bracketDepth++;
      i--;
      continue;
    }
    if (ch === "(" || ch === "[") {
      if (ch === "(") {
        if (parenDepth > 0) parenDepth--;
        else break;
      } else {
        if (bracketDepth > 0) bracketDepth--;
        else break;
      }
      i--;
      continue;
    }

    if (parenDepth > 0 || bracketDepth > 0) {
      i--;
      continue;
    }

    if (/[a-zA-Z0-9_]/.test(ch) || ch === "." || /\s/.test(ch)) {
      i--;
    } else {
      break;
    }
  }

  let expr = text.slice(i + 1, end).trim();
  expr = expr.replace(/^(?:return|ret|var|let|const|case|throw)\s+/, "").trim();
  return expr;
}

function splitChainSegments(expr) {
  const segments = [];
  let current = "";
  let parenDepth = 0;
  let bracketDepth = 0;
  let inString = false;
  let stringChar = "";

  for (let i = 0; i < expr.length; i++) {
    const ch = expr[i];
    if (inString) {
      current += ch;
      if (ch === stringChar && (i === 0 || expr[i - 1] !== "\\")) inString = false;
      continue;
    }
    if (ch === '"' || ch === "'") {
      inString = true;
      stringChar = ch;
      current += ch;
      continue;
    }
    if (ch === "(") parenDepth++;
    else if (ch === ")") parenDepth--;
    else if (ch === "[") bracketDepth++;
    else if (ch === "]") bracketDepth--;

    if (ch === "." && parenDepth === 0 && bracketDepth === 0) {
      if (current.trim()) segments.push(current.trim());
      current = "";
    } else {
      current += ch;
    }
  }
  if (current.trim()) segments.push(current.trim());
  return segments;
}

function inferMethodReturnType(member, className, docUri, text, seen = new Set()) {
  if (!member) return null;
  if (member.returnType) return member.returnType;
  if (!member.bodyText) return null;

  const key = `${className || ""}.${member.name}`;
  if (seen.has(key)) return null;
  seen.add(key);

  const body = member.bodyText;
  const retRegex = /\b(?:return|ret)\s+([^;}\n\r]+)/g;
  let match;
  const returnExprs = [];
  while ((match = retRegex.exec(body)) !== null) {
    const expr = match[1].trim();
    if (expr) returnExprs.push(expr);
  }

  if (returnExprs.length === 0) {
    member.returnType = "void";
    return "void";
  }

  for (const expr of returnExprs) {
    const newMatch = expr.match(/^new\s+([A-Z][a-zA-Z0-9_]*)/);
    if (newMatch && !expr.includes(").")) {
      member.returnType = newMatch[1];
      return newMatch[1];
    }
    if (expr === "this") {
      member.returnType = className;
      return className;
    }
    if (expr === "super") {
      const def = className ? classCache.get(className) : null;
      if (def && def.parentName) {
        member.returnType = def.parentName;
        return def.parentName;
      }
    }
    if (/^"(?:[^"\\]|\\.)*"$/.test(expr) || /^'(?:[^'\\]|\\.)*'$/.test(expr)) {
      member.returnType = "string";
      return "string";
    }
    if (/^-?\d+\.\d+$/.test(expr)) {
      member.returnType = "float";
      return "float";
    }
    if (/^-?\d+$/.test(expr)) {
      member.returnType = "int";
      return "int";
    }
    if (expr === "true" || expr === "false") {
      member.returnType = "bool";
      return "bool";
    }
    if (/^\[.*\]$/.test(expr)) {
      member.returnType = "array";
      return "array";
    }
    if (/^\{.*\}$/.test(expr)) {
      member.returnType = "map";
      return "map";
    }
    if (expr === "null") continue;

    // Check local variable inside method body
    const varNameMatch = expr.match(/^([a-zA-Z_]\w*)$/);
    if (varNameMatch) {
      const vName = varNameMatch[1];
      const nvMatch = body.match(
        new RegExp(
          `\\b(?:var|let|const|)\\s*${vName}\\s*=\\s*new\\s+([A-Z][a-zA-Z0-9_]*)`
        )
      );
      if (nvMatch) {
        member.returnType = nvMatch[1];
        return nvMatch[1];
      }
      const tvMatch = body.match(
        new RegExp(
          `\\b([A-Z][a-zA-Z0-9_]*|int|float|string|bool)\\s+${vName}\\b`
        )
      );
      if (tvMatch) {
        member.returnType = tvMatch[1];
        return tvMatch[1];
      }
      const assignM = body.match(
        new RegExp(`\\b(?:var|let|const|)\\s*${vName}\\s*=\\s*(.*);?`)
      );
      if (assignM) {
        const aVal = assignM[1].trim().replace(/;$/, "").trim();
        if (aVal.startsWith('"') || aVal.startsWith("'")) {
          member.returnType = "string";
          return "string";
        }
        if (/^-?\d+$/.test(aVal)) {
          member.returnType = "int";
          return "int";
        }
        if (/^-?\d+\.\d+$/.test(aVal)) {
          member.returnType = "float";
          return "float";
        }
        if (aVal === "true" || aVal === "false") {
          member.returnType = "bool";
          return "bool";
        }
        if (aVal.includes(".") || aVal.endsWith(")")) {
          const subT = evaluateChainType(
            aVal,
            docUri,
            member.location?.range?.start?.line || 0,
            text,
            seen
          );
          if (subT) {
            member.returnType = subT;
            return subT;
          }
        }
      }
    }

    // Chained call in return
    if (expr.includes(".") || expr.endsWith(")")) {
      const subT = evaluateChainType(
        expr,
        docUri,
        member.location?.range?.start?.line || 0,
        text,
        seen
      );
      if (subT) {
        member.returnType = subT;
        return subT;
      }
    }
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
}

function evaluateChainType(exprStr, docUri, line, text, seen = new Set()) {
  if (!exprStr) return null;
  const segments = splitChainSegments(exprStr);
  if (segments.length === 0) return null;

  let currentType = null;
  const root = segments[0];

  // 1. new ClassName(...)
  const newMatch = root.match(/^new\s+([A-Z][a-zA-Z0-9_]*)/);
  if (newMatch) {
    currentType = newMatch[1];
  } else if (root === "this") {
    currentType = findClassAtLine(docUri, line)?.className || null;
  } else if (root === "super") {
    currentType = findClassAtLine(docUri, line)?.parentName || null;
  } else if (classCache.has(root)) {
    currentType = root;
  } else {
    // Check if root is a function call like foo()
    const callMatch = root.match(/^([a-zA-Z_]\w*)\s*\(/);
    if (callMatch) {
      const fnName = callMatch[1];
      const curClass = findClassAtLine(docUri, line);
      if (curClass) {
        const curMembers = getMembersIncludingInherited(curClass.className);
        const m = curMembers.find((x) => x.name === fnName);
        if (m && m.kind === "method") {
          currentType = inferMethodReturnType(
            m,
            curClass.className,
            docUri,
            text,
            seen
          );
        }
      }
      if (!currentType && text) {
        const fnRegex = new RegExp(
          `(?:^|\\n)\\s*(?:(?:public|private|protected|static)\\s+)*fun\\s+${fnName}\\s*\\([^)]*\\)\\s*(\\{[\\s\\S]*?\\})`
        );
        const fm = text.match(fnRegex);
        if (fm) {
          const fakeMember = { name: fnName, bodyText: fm[1] };
          currentType = inferMethodReturnType(
            fakeMember,
            null,
            docUri,
            text,
            seen
          );
        }
      }
    } else {
      currentType = resolveVarType(root, text, docUri, line);
    }
  }

  if (!currentType) return null;

  for (let i = 1; i < segments.length; i++) {
    if (!currentType) return null;
    if (
      [
        "int",
        "float",
        "string",
        "bool",
        "void",
        "null",
        "array",
        "map",
      ].includes(currentType)
    ) {
      return null;
    }

    const allMembers = getMembersIncludingInherited(currentType);
    if (!allMembers.length) return null;

    const seg = segments[i];
    const callMatch = seg.match(/^([a-zA-Z_]\w*)\s*(?:\(|$)/);
    if (!callMatch) return null;
    const memberName = callMatch[1];
    const member = allMembers.find((m) => m.name === memberName);
    if (!member) return null;

    if (member.kind === "method") {
      currentType = inferMethodReturnType(
        member,
        currentType,
        docUri,
        text,
        seen
      );
    } else {
      currentType = member.type || null;
    }
  }

  return currentType;
}

let lastLocalCacheUri = "";
let lastLocalCacheText = "";

function refreshLocalClassCache(text, docUri) {
  if (!text || !docUri) return;
  if (docUri === lastLocalCacheUri && text === lastLocalCacheText) return;
  try {
    loadImportClasses(text, docUri);
    const { tree } = parseTzd(text);
    const localDefs = extractClassDefs(tree, text, docUri);
    for (const def of localDefs) classCache.set(def.className, def);
    extractTopLevelFunctions(text, docUri);
    extractTopLevelVariables(text, docUri);
    lastLocalCacheUri = docUri;
    lastLocalCacheText = text;
  } catch (_) {}
}

// ──────────────────────────────────────────────────────────────────────────
// 智能提示、签名、跳转、Hover
// ──────────────────────────────────────────────────────────────────────────

const KEYWORD_ITEMS = [
  ["if", "if (${1:condition}) {\n\t$0\n}", "if 条件分支语句"],
  ["else", "else {\n\t$0\n}", "else 分支语句"],
  ["else if", "else if (${1:condition}) {\n\t$0\n}", "else if 备选分支"],
  ["while", "while (${1:condition}) {\n\t$0\n}", "while 循环语句"],
  ["for", "for (var ${1:i} = 0; ${1:i} < ${2:n}; ${1:i} = ${1:i} + 1) {\n\t$0\n}", "for 计数循环语句"],
  ["fun", "fun ${1:name}($2) {\n\t$0\n}", "函数声明定义"],
  ["var", "var ${1:name} = $0;", "变量声明语句"],
  ["let", "let ${1:name} = $0;", "局部变量声明语句"],
  ["const", "const ${1:name} = $0;", "只读常量声明语句"],
  ["class", "class ${1:Name} {\n\t$0\n}", "类定义声明"],
  ["return", "return $0;", "返回语句"],
  ["import", 'import "$0";', "模块导入语句"],
  ["try", "try {\n\t$1\n} catch (${2:e}) {\n\t$0\n}", "try-catch 异常捕获"],
  ["catch", "catch (${1:e}) {\n\t$0\n}", "catch 异常处理分支"],
  ["throw", "throw $0;", "异常抛出语句"],
  ["switch", "switch (${1:expr}) {\n\tcase ${2:val}:\n\t\t$0\n\t\tbreak;\n\tdefault:\n\t\tbreak;\n}", "switch 多路分支"],
  ["case", "case ${1:val}:\n\t$0\n\tbreak;", "case 分支标签"],
  ["default", "default:\n\t$0\n\tbreak;", "default 默认分支"],
  ["break", "break;", "跳出循环或分支"],
  ["continue", "continue;", "跳过本次循环进入下一轮"],
  ["new", "new ${1:Class}($0)", "实例化新对象"],
  ["this", "this", "当前类实例引用"],
  ["super", "super($0)", "父类方法/构造函数调用"],
  ["true", "true", "布尔值真"],
  ["false", "false", "布尔值假"],
  ["null", "null", "空值对象引用"],
  ["print", "print($0);", "标准输出打印"],
  ["println", "println($0);", "标准输出换行打印"],
];

function buildCompletions(text, line, col, docUri) {
  refreshLocalClassCache(text, docUri);
  const lines = text.split("\n");
  const lineText = lines[line] || "";
  const before = lineText.slice(0, col);

  // ─── 1. 提取当前前缀（光标左侧的标识符）───────────────────────────────────
  const prefixMatch = before.match(/([a-zA-Z_][\w]*)$/);
  const prefix = prefixMatch ? prefixMatch[1] : "";
  // before 去掉 prefix 之后的部分（即前缀开始前的文字）
  const beforePrefix = before.slice(0, before.length - prefix.length);

  // 帮助函数：按 prefix 过滤并评分排序
  // 精确匹配=0, 前缀匹配=1, 包含=2
  function filterItems(items) {
    if (!prefix) return items;
    const p = prefix.toLowerCase();
    return items
      .filter(it => it.label.toLowerCase().includes(p))
      .map(it => {
        const lbl = it.label.toLowerCase();
        const score = lbl === p ? "0" : lbl.startsWith(p) ? "1" : "2";
        return { ...it, sortText: score + (it.sortText || "9") };
      });
  }

  // ─── 2. 注释 / 字符串内 → 不补全 ──────────────────────────────────────────
  // 检查全文直到当前位置是否在块注释内
  const textUpToCursor = lines.slice(0, line).join("\n") + "\n" + before;
  {
    // 剥离字符串后检测 /* ... */
    const stripped = textUpToCursor.replace(/"(?:[^"\\]|\\.)*"/g, '""');
    const lastOpen = stripped.lastIndexOf("/*");
    const lastClose = stripped.lastIndexOf("*/");
    if (lastOpen > lastClose) return []; // 在块注释内
  }
  // 行内行注释 //
  if (/\/\//.test(before.replace(/"(?:[^"\\]|\\.)*"/g, '""'))) return [];
  // 行内字符串末尾未闭合（光标在字符串里）
  {
    let inStr = false, q = "";
    for (let i = 0; i < before.length; i++) {
      const ch = before[i];
      if (inStr) { if (ch === "\\" ) { i++; } else if (ch === q) inStr = false; }
      else if (ch === '"' || ch === "'") { inStr = true; q = ch; }
    }
    if (inStr) return [];
  }

  const items = [];

  // ─── 3. /** 块注释补全 ─────────────────────────────────────────────────────
  if (before.trimEnd().endsWith("/**")) {
    return [{ label: "/** */ (Doc block)", kind: 15 /*Snippet*/,
      insertTextFormat: 2, insertText: " * $0\n */", sortText: "0" }];
  }

  // ─── 3.5 @ 注解补全 (@JitToGpu, @JitCache 等) ────────────────────────────────
  if (/@\s*$/.test(beforePrefix)) {
    return filterItems([
      {
        label: "JitCache",
        kind: 15 /*Snippet*/,
        insertTextFormat: 2,
        insertText: "JitCache\nfun ${1:func_name}(${2:x}) {\n\t$0\n}",
        detail: "@JitCache — Enable method-level JIT compilation cache (.tzdjit)",
        sortText: "0",
      },
      {
        label: "CompileCache",
        kind: 15 /*Snippet*/,
        insertTextFormat: 2,
        insertText: "CompileCache\nfun ${1:func_name}(${2:x}) {\n\t$0\n}",
        detail: "@CompileCache — Alias for @JitCache (method-level JIT cache)",
        sortText: "0",
      },
      {
        label: "JitToGpu",
        kind: 15 /*Snippet*/,
        insertTextFormat: 2,
        insertText: "JitToGpu\nfun ${1:kernel_name}(gpu, ${2:arr}: f32[]) -> f32 {\n\tvar i = gpu.global_id();\n\t$0\n}",
        detail: "@JitToGpu — Compile function to GPU kernel (CUDA/OpenCL)",
        sortText: "0",
      },
    ]);
  }

  // ─── 3.6 <<<grid, block>>> 启动参数上下文补全 ──────────────────────────────
  if (/<<<[^>\n]*$/.test(beforePrefix)) {
    return filterItems([
      { label: "grid", kind: 5 /*Field*/, insertTextFormat: 2, insertText: "grid: ${1:1}", detail: "CUDA grid dimension", sortText: "0" },
      { label: "block", kind: 5 /*Field*/, insertTextFormat: 2, insertText: "block: ${1:256}", detail: "CUDA block dimension", sortText: "0" },
    ]);
  }

  // ─── 3.7 -> 返回类型位置 / 参数 : 类型位置补全 ─────────────────────────────
  if (/->\s*$/.test(beforePrefix) || /\bfun\s+[a-zA-Z_]\w*\s*\([^)]*:\s*$/.test(beforePrefix)) {
    const typeList = ["f32", "f32[]", "f64", "f64[]", "i32", "i32[]", "i64", "i64[]", "int", "float", "string", "bool", "void", "Map", "ptr", "function"];
    const tItems = typeList.map((t) => ({ label: t, kind: 25 /*TypeParameter*/, detail: "TzdLang type", sortText: "0" }));
    for (const [cn, def] of classCache.entries()) {
      if (!def._file && cn && !cn.startsWith("_")) {
        tItems.push({ label: cn, kind: 7 /*Class*/, detail: "class", sortText: "1" });
      }
    }
    return filterItems(tItems);
  }

  // ─── 3.8 import "..." 路径自动补全 ─────────────────────────────────────────
  const impPathMatch = before.match(/^\s*import\s+["']([^"']*)$/);
  if (impPathMatch) {
    const impItems = [];
    const seenPaths = new Set();
    const scanDir = (baseDir, relPrefix = "") => {
      try {
        if (!fs.existsSync(baseDir)) return;
        for (const ent of fs.readdirSync(baseDir, { withFileTypes: true })) {
          const rel = relPrefix ? `${relPrefix}/${ent.name}` : ent.name;
          if (ent.isDirectory()) scanDir(path.join(baseDir, ent.name), rel);
          else if (ent.name.endsWith(".tzd") && !seenPaths.has(rel)) {
            seenPaths.add(rel);
            impItems.push({ label: rel, kind: 17 /*File*/, detail: "TzdLang module", sortText: "0" });
          }
        }
      } catch {}
    };
    scanDir(path.join(__dirname, "..", "stdlib"));
    try {
      const curDir = path.dirname(URI.parse(docUri).fsPath);
      scanDir(curDir);
    } catch {}
    return impItems.filter((it) => it.label.toLowerCase().includes(impPathMatch[1].toLowerCase()));
  }

  // ─── 4. 成员访问（点号）上下文 ───────────────────────────────────────────────
  // 判断：去掉 prefix 后以 . 结尾（如 "obj." 或 "new A().b." 或 "obj.m")
  {
    const dotCtx = /\.\s*$/.test(beforePrefix);
    // 或者前缀本身前面紧跟着点
    const dotBeforePrefix = /\.\s*$/.test(beforePrefix);
    if (dotCtx || /\.\s*$/.test(beforePrefix)) {
      const exprPart = extractExpressionBeforeDot(beforePrefix);
      if (exprPart === "gpu") {
        const gpuItems = [
          { label: "global_id", kind: 2, insertTextFormat: 2, insertText: "global_id()", detail: "fun global_id() -> int", documentation: { kind: "markdown", value: "Global thread index (`block_id * block_dim + thread_id`)." }, sortText: "0" },
          { label: "thread_id", kind: 2, insertTextFormat: 2, insertText: "thread_id()", detail: "fun thread_id() -> int", documentation: { kind: "markdown", value: "Thread index within the current block (`threadIdx.x`)." }, sortText: "0" },
          { label: "block_id", kind: 2, insertTextFormat: 2, insertText: "block_id()", detail: "fun block_id() -> int", documentation: { kind: "markdown", value: "Block index within the grid (`blockIdx.x`)." }, sortText: "0" },
          { label: "block_dim", kind: 2, insertTextFormat: 2, insertText: "block_dim()", detail: "fun block_dim() -> int", documentation: { kind: "markdown", value: "Number of threads per block (`blockDim.x`)." }, sortText: "0" },
          { label: "grid_dim", kind: 2, insertTextFormat: 2, insertText: "grid_dim()", detail: "fun grid_dim() -> int", documentation: { kind: "markdown", value: "Number of blocks in the grid (`gridDim.x`)." }, sortText: "0" },
          { label: "sync", kind: 2, insertTextFormat: 2, insertText: "sync()", detail: "fun sync() -> void", documentation: { kind: "markdown", value: "Synchronize all threads in the current block (`__syncthreads()`)." }, sortText: "1" },
          { label: "barrier", kind: 2, insertTextFormat: 2, insertText: "barrier()", detail: "fun barrier() -> void", documentation: { kind: "markdown", value: "Block-level thread barrier." }, sortText: "1" },
          { label: "inject", kind: 2, insertTextFormat: 2, insertText: "inject(\"${1:name}\", ${2:value})", detail: "fun inject(name: string, value: any) -> void", documentation: { kind: "markdown", value: "Inject a CPU scalar, array, object, or function into `gpu.<name>` for `@JitToGpu`." }, sortText: "0" },
          { label: "call_cpu", kind: 2, insertTextFormat: 2, insertText: "call_cpu(\"${1:cpu_fn}\", ${2:args})", detail: "fun call_cpu(fn, ...args) -> void", documentation: { kind: "markdown", value: "Enqueue a call from a `@JitToGpu` GPU kernel/helper to execute a CPU function (up to 8 numeric args) after kernel completion." }, sortText: "0" },
          { label: "math", kind: 9 /*Module*/, detail: "gpu.math namespace", documentation: { kind: "markdown", value: "GPU math functions (`sin`, `cos`, `tan`, `sqrt`, `exp`, `log`, `pow`, `fma`, ...)." }, sortText: "0" },
        ];
        // Scan current document for gpu.inject("name", ...)
        const injectRe = /gpu\.inject\s*\(\s*["']([a-zA-Z_]\w*)["']\s*,\s*([^)]+)\)/g;
        const seenInjected = new Set(gpuItems.map((it) => it.label));
        let im;
        while ((im = injectRe.exec(text)) !== null) {
          const injName = im[1];
          const injExpr = im[2].trim();
          if (!seenInjected.has(injName)) {
            seenInjected.add(injName);
            gpuItems.push({
              label: injName,
              kind: 5 /*Field*/,
              detail: `injected from ${injExpr}`,
              documentation: { kind: "markdown", value: `Injected via \`gpu.inject("${injName}", ${injExpr})\`.` },
              sortText: "0",
            });
          }
        }
        return filterItems(gpuItems);
      }
      if (exprPart === "gpu.math") {
        const mathFns = [
          "sin", "cos", "tan", "asin", "acos", "atan", "atan2",
          "sinh", "cosh", "tanh", "sqrt", "rsqrt", "exp", "exp2",
          "log", "log2", "log10", "pow", "abs", "fabs", "floor",
          "ceil", "round", "trunc", "min", "max", "fmin", "fmax",
          "fma", "clamp", "lerp", "mix", "step", "smoothstep", "isnan", "isinf",
        ];
        return filterItems(mathFns.map((fn) => ({
          label: fn,
          kind: 2 /*Method*/,
          insertTextFormat: 2,
          insertText: `${fn}($0)`,
          detail: `gpu.math.${fn}(...)`,
          sortText: "0",
        })));
      }
      if (exprPart) {
        // Check enum members first: enum <exprPart> { A, B, C }
        const enumRe = new RegExp(`\\benum\\s+${exprPart.replace(/[.*+?^${}()|[\]\\]/g, "\\$&")}\\s*\\{([\\s\\S]*?)\\}`);
        const enumM = enumRe.exec(text);
        if (enumM) {
          const enumItems = enumM[1]
            .split(",")
            .map((s) => s.replace(/\/\/.*/g, "").trim())
            .filter((s) => /^[a-zA-Z_]\w*$/.test(s))
            .map((v) => ({
              label: v,
              kind: 20 /*EnumMember*/,
              detail: `${exprPart}.${v}`,
              sortText: "0",
            }));
          if (enumItems.length > 0) return filterItems(enumItems);
        }

        const isSuper = exprPart === "super";
        const targetType = evaluateChainType(exprPart, docUri, line, text);
        if (targetType) {
          const allMembers = getMembersIncludingInherited(targetType);
          const seen = new Set();
          for (const member of allMembers) {
            if (member.kind === "constructor" || seen.has(member.name)) continue;
            if (isSuper && member.kind !== "method") continue;
            seen.add(member.name);
            if (member.kind === "method") {
              const retType = member.returnType ||
                inferMethodReturnType(member, targetType, docUri, text) || "";
              const retLabel = retType && !["null"].includes(retType) ? ` -> ${retType}` : "";
              const docComment = extractDocComment(text, member.location?.range?.start?.line);
              items.push({
                label: member.name,
                kind: 2 /*Method*/,
                insertTextFormat: 2,
                insertText: `${member.name}($0)`,
                detail: `fun ${member.name}(${member.signature || ""})${retLabel}`,
                documentation: docComment ? { kind: "markdown", value: docComment } : undefined,
                sortText: "1",
              });
            } else {
              items.push({
                label: member.name,
                kind: 5 /*Field*/,
                detail: member.type ? `${member.type} field` : "field",
                sortText: "2",
              });
            }
          }
          if (items.length > 0) return filterItems(items);
        }

        // IDEA-style Postfix Completions (e.g. arr.for, cond.if, x.print, x.len, x.toString, x.ret, x.var)
        const dotPos = beforePrefix.lastIndexOf(".");
        const exprStartCol = dotPos - exprPart.length;
        if (dotPos >= 0 && exprStartCol >= 0) {
          const delRange = Range.create(line, exprStartCol, line, dotPos + 1);
          const makePostfix = (label, insertText, detail) => ({
            label,
            kind: 15 /*Snippet*/,
            insertTextFormat: 2,
            insertText,
            detail: `Postfix: ${detail}`,
            additionalTextEdits: [TextEdit.del(delRange)],
            sortText: "9",
          });
          const postfixItems = [
            makePostfix("print", `print(${exprPart});$0`, `print(${exprPart})`),
            makePostfix("toString", `toString(${exprPart})$0`, `toString(${exprPart})`),
            makePostfix("len", `len(${exprPart})$0`, `len(${exprPart})`),
            makePostfix("if", `if (${exprPart}) {\n\t$0\n}`, `if (${exprPart}) { ... }`),
            makePostfix("for", `for (\${1:item} : ${exprPart}) {\n\t$0\n}`, `for (item : ${exprPart}) { ... }`),
            makePostfix("ret", `ret ${exprPart};$0`, `ret ${exprPart};`),
            makePostfix("var", `var \${1:v} = ${exprPart};$0`, `var v = ${exprPart};`),
          ];
          return filterItems(postfixItems);
        }
      }
      // 点号上下文但目标类型未能推断 → 返回空，避免乱提示
      return [];
    }
  }

  // ─── 5. new 之后 → 只提示类名 ────────────────────────────────────────────
  if (/\bnew\s+$/.test(beforePrefix) || /\bnew\s+$/.test(before)) {
    const expectedTypeMatch = beforePrefix.match(/([A-Z][a-zA-Z0-9_]*)\s+[a-zA-Z_]\w*\s*=\s*new\s*$/);
    const expectedType = expectedTypeMatch ? expectedTypeMatch[1] : null;
    for (const [className, def] of classCache.entries()) {
      if (def._file || !className || className.startsWith("_") || className.startsWith("file:///")) continue;
      const sort = className === expectedType ? "0" : "1";
      items.push({
        label: className, kind: 4 /*Constructor*/,
        insertTextFormat: 2, insertText: `${className}($0)`,
        detail: def.parentName ? `extends ${def.parentName}` : "class",
        sortText: sort,
      });
    }
    for (const c of cachedRuntimeSymbols.classes) {
      items.push({ label: c, kind: 7 /*Class*/, insertTextFormat: 2, insertText: `${c}($0)`, detail: "Native C++ Class", sortText: "2" });
    }
    // Deduplicate items by label + kind while preserving highest-priority entry
  const deduped = [];
  const seenKeys = new Set();
  for (const it of items) {
    const key = `${it.label}::${it.kind}`;
    if (!seenKeys.has(key)) {
      seenKeys.add(key);
      deduped.push(it);
    }
  }
  return filterItems(deduped);
  }

  // ─── 6. var/let/const 类型位置 → 只提示类型名 ──────────────────────────
  if (/\b(?:var|let|const)\s+$/.test(before) || /\b(?:var|let|const)\s+[a-zA-Z_]\w*$/.test(before)) {
    // 在 var/let 关键词后面紧跟一个词 → 提示类型（但本语言的写法是 var T name，类型可以是类名）
    // 先用 prefix 来判断是否在输入类型
    // 这里只在 "var " 后面有前缀才提示
    if (/\b(?:var|let|const)\s+$/.test(before)) {
      const typeItems = [];
      const PRIMITIVE_TYPES = ["int","string","bool","float","void","f32","f64","i32","i64","Map"];
      for (const t of PRIMITIVE_TYPES) typeItems.push({ label: t, kind: 25 /*TypeParameter*/, detail: "primitive type", sortText: "0" });
      for (const [cn] of classCache.entries()) {
        if (!cn.startsWith("file:///") && !cn.startsWith("_")) {
          typeItems.push({ label: cn, kind: 7 /*Class*/, detail: "class type", sortText: "1" });
        }
      }
      return filterItems(typeItems);
    }
  }

  // ─── 7. 没有前缀（空格/纯触发）→ 不返回任何补全（避免乱显示）────────────
  // 只要用户没有在输入标识符词，直接返回空
  if (!prefix) return [];

  // ─── 8. 有前缀（用户在输入词）→ 智能组装候选集 ──────────────────────────
  //   a. 当前类成员（如果在类里面）
  const currentClass = findClassAtLine(docUri, line);
  if (currentClass) {
    // 类体内成员补全
    const allMembers = getMembersIncludingInherited(currentClass.className);
    const seenM = new Set();
    for (const m of allMembers) {
      if (m.kind === "constructor" || seenM.has(m.name)) continue;
      seenM.add(m.name);
      if (m.kind === "method") {
        const retType = m.returnType || inferMethodReturnType(m, currentClass.className, docUri, text) || "";
        const retLabel = retType ? ` -> ${retType}` : "";
        items.push({ label: m.name, kind: 2 /*Method*/,
          insertTextFormat: 2, insertText: `${m.name}($0)`,
          detail: `fun ${m.name}(${m.signature || ""})${retLabel}`,
          sortText: "0" });
      } else {
        items.push({ label: m.name, kind: 5 /*Field*/,
          detail: m.type ? `${m.type} field` : "field", sortText: "1" });
      }
    }
    // 父类方法覆写建议（只在类体顶层，不在方法体内）
    if (currentClass.parentName) {
      const parentMembers = getMembersIncludingInherited(currentClass.parentName);
      const seenOverride = new Set(allMembers.map(m => m.name));
      for (const pm of parentMembers) {
        if (pm.kind === "method" && !seenOverride.has(pm.name)) {
          items.push({
            label: `↩ ${pm.name}`, kind: 15 /*Snippet*/,
            insertTextFormat: 2,
            insertText: `${pm.name}(${pm.signature || ""}) {\n\t$0\n}`,
            detail: `Override: fun ${pm.name}(${pm.signature || ""})`,
            sortText: "0",
          });
        }
      }
    }
  }

  const inGpuContext = isInsideJitToGpu(text, line);

  //   b. 可见局部变量（作用域相关，优先级高）
  for (const v of extractVisibleLocals(text, line)) {
    if (!KEYWORDS.has(v.name) || v.name === "gpu") {
      items.push({ label: v.name, kind: 6 /*Variable*/,
        detail: v.type ? `${v.type}` : v.kind, sortText: v.name === "gpu" && inGpuContext ? "0" : "1" });
    }
  }
  if (inGpuContext) {
    items.push({ label: "gpu", kind: 9 /*Module*/, detail: "@JitToGpu context handle", sortText: "0" });
  }

  //   c. 全局函数 (包含跨文件导入的全局函数)
  for (const [fn, defs] of globalFunctionsCache.entries()) {
    const firstDef = defs && defs[0];
    const sig = firstDef ? firstDef.signature : "";
    const retLabel = firstDef && firstDef.returnType ? ` -> ${firstDef.returnType}` : "";
    const doc = firstDef ? firstDef.docComment : undefined;
    items.push({
      label: fn,
      kind: 3 /*Function*/,
      insertTextFormat: 2,
      insertText: `${fn}($0)`,
      detail: `fun ${fn}(${sig || ""})${retLabel}`,
      documentation: doc ? { kind: "markdown", value: doc } : undefined,
      sortText: "2",
    });
  }

  //   c2. 全局常量/变量 (包含跨文件导入的变量与常量)
  for (const [vn, vdef] of globalVariablesCache.entries()) {
    items.push({
      label: vn,
      kind: vdef.isConst ? 21 /*Constant*/ : 6 /*Variable*/,
      detail: vdef.isConst ? (vdef.value ? `const ${vn} = ${vdef.value}` : `const ${vn}`) : `var ${vn}`,
      sortText: "2",
    });
  }

  //   d. 类名
  for (const [cn, def] of classCache.entries()) {
    if (!def._file && cn && !cn.startsWith("file:///") && !cn.startsWith("_")) {
      items.push({ label: cn, kind: 7 /*Class*/, detail: "class", sortText: "3" });
    }
  }

  //   e. 运行时内置函数（带完整签名与中文注解文档）
  for (const f of cachedRuntimeSymbols.functions) {
    const docMd = getBuiltinDocMarkdown(f);
    const d = cachedRuntimeSymbols.docs[f];
    items.push({
      label: f,
      kind: 3 /*Function*/,
      insertTextFormat: 2,
      insertText: `${f}($0)`,
      detail: d?.signature || "Native C++ Function",
      documentation: docMd ? { kind: "markdown", value: docMd } : undefined,
      sortText: "2",
    });
  }

  //   f. 运行时内置类
  for (const c of cachedRuntimeSymbols.classes) {
    items.push({ label: c, kind: 7 /*Class*/, detail: "Native C++ Class", sortText: "3" });
  }

  //   g. 关键字与代码片段（控制语句优先级置前，支持快速补全 if、while 等）
  for (const [label, insert, doc] of KEYWORD_ITEMS) {
    const isControl = ["if", "else", "else if", "while", "for", "fun", "class", "return", "import", "try", "catch", "throw", "var", "let", "const"].includes(label);
    items.push({
      label,
      kind: insert.includes("\n") || insert.includes("${") ? 15 /*Snippet*/ : 14 /*Keyword*/,
      insertText: insert,
      insertTextFormat: 2,
      detail: doc,
      sortText: isControl ? "1" : "3",
    });
  }

  // Deduplicate items by label + kind while preserving highest-priority entry
  const deduped = [];
  const seenKeys = new Set();
  for (const it of items) {
    const key = `${it.label}::${it.kind}`;
    if (!seenKeys.has(key)) {
      seenKeys.add(key);
      deduped.push(it);
    }
  }
  return filterItems(deduped);
}

connection.onSignatureHelp((params) => {
  const doc = documents.get(params.textDocument.uri);
  if (!doc) return null;
  const text = doc.getText();
  const textLines = text.split("\n");
  const beforeCursor = textLines[params.position.line].substring(
    0,
    params.position.character,
  );

  function buildSigResult(members, className) {
    if (!members || members.length === 0) return null;
    return {
      signatures: members.map((m) => {
        const doc = extractDocComment(text, m.location?.range?.start?.line);
        const retPart = m.returnType ? ` -> ${m.returnType}` : "";
        return {
          label: `fun ${m.name}(${m.signature || ""})${retPart}`,
          documentation: doc
            ? { kind: "markdown", value: doc }
            : `${className ? className + "." : ""}${m.name}`,
          parameters: (m.signature || "")
            .split(",")
            .filter((p) => p.trim())
            .map((p) => ({ label: p.trim() })),
        };
      }),
      activeSignature: 0,
      activeParameter: countActiveParam(beforeCursor),
    };
  }

  // 计算当前光标是第几个参数
  function countActiveParam(before) {
    let depth = 0;
    let commas = 0;
    for (let i = before.length - 1; i >= 0; i--) {
      const ch = before[i];
      if (ch === ")" || ch === "]") depth++;
      else if (ch === "(" || ch === "[") {
        if (depth === 0) break;
        depth--;
      } else if (ch === "," && depth === 0) commas++;
    }
    return commas;
  }

  // Find enclosing unclosed '(' so signature help works across all arguments (1st, 2nd, 3rd...)
  let parenIdx = -1;
  {
    let depth = 0;
    for (let i = beforeCursor.length - 1; i >= 0; i--) {
      const ch = beforeCursor[i];
      if (ch === ")" || ch === "]") depth++;
      else if (ch === "(" || ch === "[") {
        if (depth === 0 && ch === "(") { parenIdx = i; break; }
        if (depth > 0) depth--;
      }
    }
  }
  if (parenIdx === -1) return null;
  const callPrefix = beforeCursor.slice(0, parenIdx).trimEnd();
  const activeParam = countActiveParam(beforeCursor);

  // 1. new ClassName(  → 构造函数签名
  const newMatch = callPrefix.match(/\bnew\s+([A-Z]\w*)$/);
  if (newMatch) {
    const def = classCache.get(newMatch[1]);
    if (def) {
      const ctors = def.members.filter((m) => m.kind === "constructor");
      if (ctors.length > 0) return { ...buildSigResult(ctors, newMatch[1]), activeParameter: activeParam };
    }
  }

  // 1.5 gpu.<method>( / gpu.math.<fn>(
  const gpuMathSig = callPrefix.match(/\bgpu\.math\.([a-zA-Z_]\w*)$/);
  if (gpuMathSig) {
    return {
      signatures: [{ label: `gpu.math.${gpuMathSig[1]}(x, ...) -> float`, documentation: `GPU math intrinsic \`${gpuMathSig[1]}\`.`, parameters: [{ label: "x" }] }],
      activeSignature: 0,
      activeParameter: activeParam,
    };
  }
  const gpuSig = callPrefix.match(/\bgpu\.([a-zA-Z_]\w*)$/);
  if (gpuSig) {
    const d = cachedRuntimeSymbols.docs[`gpu.${gpuSig[1]}`];
    if (d) {
      return {
        signatures: [{ label: d.signature || `gpu.${gpuSig[1]}(...)`, documentation: { kind: "markdown", value: d.description || "" }, parameters: (d.signature?.match(/\(([^)]*)\)/)?.[1] || "").split(",").filter((p) => p.trim()).map((p) => ({ label: p.trim() })) }],
        activeSignature: 0,
        activeParameter: activeParam,
      };
    }
  }

  // 2. obj.method(  → 成员方法签名（支持链式推断）
  const memberCallMatch = callPrefix.match(/^(.*)\.\s*([a-zA-Z_]\w*)$/);
  if (memberCallMatch) {
    const exprPart = memberCallMatch[1];
    const methodName = memberCallMatch[2];
    refreshLocalClassCache(text, params.textDocument.uri);
    const targetType = evaluateChainType(
      exprPart,
      params.textDocument.uri,
      params.position.line,
      text,
    );
    if (targetType) {
      const allMembers = getMembersIncludingInherited(targetType);
      const methods = allMembers.filter(
        (m) => m.name === methodName && m.kind === "method",
      );
      if (methods.length > 0) return { ...buildSigResult(methods, targetType), activeParameter: activeParam };
    }
  }

  // 3. 全局函数 fname( 或 fname<<<grid: G, block: B>>>(
  const strippedLaunchPrefix = callPrefix.replace(/<<<[\s\S]*?>>>\s*$/, "").trimEnd();
  const globalFnMatch = strippedLaunchPrefix.match(/\b([a-zA-Z_]\w*)$/);
  if (globalFnMatch) {
    const fnName = globalFnMatch[1];
    // 在 classCache 里找
    for (const def of classCache.values()) {
      if (!def._file && Array.isArray(def.members)) {
        const curClass = findClassAtLine(params.textDocument.uri, params.position.line);
        if (!curClass || def.className !== curClass.className) continue;
        const methods = def.members.filter(
          (m) => m.name === fnName && m.kind === "method",
        );
        if (methods.length > 0) return { ...buildSigResult(methods, def.className), activeParameter: activeParam };
      }
    }
    // 直接正则扫描全局 fun fnName(...)
    const lines2 = text.split("\n");
    const funRegex = new RegExp(
      `^\\s*(?:(?:public|private|protected|static|abstract)\\s+)*fun\\s+${fnName}\\s*\\(([^)]*)\\)(?:\\s*->\\s*([a-zA-Z_]\\w*(?:\\[\\])?))?`,
    );
    for (let i = 0; i < lines2.length; i++) {
      const fm = funRegex.exec(lines2[i]);
      if (fm) {
        const docStr = extractDocComment(text, i);
        const sig = fm[1].trim();
        const retType = fm[2] ? fm[2].trim() : "";
        const retPart = retType ? ` -> ${retType}` : "";
        return {
          signatures: [
            {
              label: `fun ${fnName}(${sig})${retPart}`,
              documentation: docStr
                ? { kind: "markdown", value: docStr }
                : `fun ${fnName}`,
              parameters: sig
                .split(",")
                .filter((p) => p.trim())
                .map((p) => ({ label: p.trim() })),
            },
          ],
          activeSignature: 0,
          activeParameter: activeParam,
        };
      }
    }
    // 跨文件全局函数
    if (globalFunctionsCache.has(fnName)) {
      const fns = globalFunctionsCache.get(fnName);
      if (fns && fns.length > 0) {
        return {
          signatures: fns.map((f) => ({
            label: `fun ${fnName}(${f.signature || ""})${f.returnType ? " -> " + f.returnType : ""}`,
            documentation: f.docComment ? { kind: "markdown", value: f.docComment } : `fun ${fnName}`,
            parameters: (f.signature || "").split(",").filter((p) => p.trim()).map((p) => ({ label: p.trim() })),
          })),
          activeSignature: 0,
          activeParameter: activeParam,
        };
      }
    }
    // 内置本地 C++ 函数文档
    const bd = cachedRuntimeSymbols.docs[fnName];
    if (bd) {
      const sigStr = bd.signature || `${fnName}(...)`;
      const paramStr = sigStr.match(/\(([^)]*)\)/)?.[1] || "";
      return {
        signatures: [
          {
            label: sigStr,
            documentation: { kind: "markdown", value: bd.description || "" },
            parameters: paramStr.split(",").filter((p) => p.trim()).map((p) => ({ label: p.trim() })),
          },
        ],
        activeSignature: 0,
        activeParameter: activeParam,
      };
    }
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
});

connection.onHover((params) => {
  const doc = documents.get(params.textDocument.uri);
  if (!doc) return null;
  const text = doc.getText();
  refreshLocalClassCache(text, params.textDocument.uri);
  const currentLine = text.split("\n")[params.position.line];
  if (!currentLine) return null;

  // ⭐ 优先级 0：import 语句悬浮显示真实解析路径
  const importMatch = currentLine.match(/^\s*import\s+["']([^"']+)["']/);
  if (importMatch) {
    const rawPath = importMatch[1];
    const resolved = resolveImportPath(rawPath, params.textDocument.uri);
    let md = `### 📦 导入模块: \`${rawPath}\`\n\n`;
    if (resolved && fileExistsSafe(resolved)) {
      md += `*真实路径*: \`${resolved}\`\n\n按 \`F12\` 可直接跳转到该源文件。`;
    } else {
      md += `⚠️ **警告**: 未能解析并找到该模块文件。请检查路径或库配置。`;
    }
    return { contents: { kind: MarkupKind.Markdown, value: md } };
  }

  let start = params.position.character;
  let end = params.position.character;

  while (start > 0 && /[a-zA-Z_0-9]/.test(currentLine[start - 1])) start--;
  while (end < currentLine.length && /[a-zA-Z_0-9]/.test(currentLine[end]))
    end++;
  if (start === end) return null;
  const word = currentLine.substring(start, end);

  // ⭐ 优先级 1：点号访问的类成员 (例如 A.a 或 err.toString() 或 MathToolkit.square() 或 new Test().a() 或 new Test().a().b())
  const beforeHover = currentLine.slice(0, start);
  if (/@\s*$/.test(beforeHover) && word === "JitToGpu") {
    const docMd = getBuiltinDocMarkdown("JitToGpu") ||
      "```tzdlang\n@JitToGpu\n```\nCompile this function into a GPU kernel (supports `<<<grid: G, block: B>>>` launch and direct CPU-style calls).";
    return { contents: { kind: MarkupKind.Markdown, value: docMd } };
  }
  if (/@\s*$/.test(beforeHover) && (word === "JitCache" || word === "CompileCache")) {
    const docMd = "```tzdlang\n@" + word + "\n```\n为当前函数或类方法开启方法级 JIT 编译缓存（`.tzdjit`）：首次编译后持久化机器码，后续启动直接加载复用。";
    return { contents: { kind: MarkupKind.Markdown, value: docMd } };
  }
  const isMemberHover = /\.\s*$/.test(beforeHover);
  if (isMemberHover) {
    const exprBeforeDot = extractExpressionBeforeDot(beforeHover);
    if (exprBeforeDot === "gpu") {
      const builtinGpuDoc = getBuiltinDocMarkdown(`gpu.${word}`);
      if (builtinGpuDoc) {
        return { contents: { kind: MarkupKind.Markdown, value: builtinGpuDoc } };
      }
      const gpuStaticDocs = {
        thread_id: "```tzdlang\nfun gpu.thread_id() -> int\n```\nThread index within the current block (`threadIdx.x`).",
        block_id: "```tzdlang\nfun gpu.block_id() -> int\n```\nBlock index within the grid (`blockIdx.x`).",
        block_dim: "```tzdlang\nfun gpu.block_dim() -> int\n```\nNumber of threads per block (`blockDim.x`).",
        grid_dim: "```tzdlang\nfun gpu.grid_dim() -> int\n```\nNumber of blocks in the grid (`gridDim.x`).",
        sync: "```tzdlang\nfun gpu.sync() -> void\n```\nSynchronize threads within the current block (`__syncthreads()`).",
        barrier: "```tzdlang\nfun gpu.barrier() -> void\n```\nBlock-level thread barrier.",
        call_cpu: "```tzdlang\nfun gpu.call_cpu(fn, ...args) -> void\n```\nExecute a CPU-context function from inside `@JitToGpu` (pass function name string or identifier + up to 8 numeric arguments).",
        math: "```tzdlang\nnamespace gpu.math\n```\nGPU math intrinsics (`sin`, `cos`, `tan`, `sqrt`, `exp`, `log`, `pow`, `fma`, ...).",
      };
      if (gpuStaticDocs[word]) {
        return { contents: { kind: MarkupKind.Markdown, value: gpuStaticDocs[word] } };
      }
      const escapedWord = word.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");
      const injMatch = text.match(new RegExp(`gpu\\.inject\\s*\\(\\s*["']${escapedWord}["']\\s*,\\s*([^)]+)\\)`));
      if (injMatch) {
        return {
          contents: {
            kind: MarkupKind.Markdown,
            value: `\`\`\`tzdlang\ngpu.${word}\n\`\`\`\nInjected via \`gpu.inject("${word}", ${injMatch[1].trim()})\`.`,
          },
        };
      }
    }
    if (exprBeforeDot === "gpu.math") {
      return {
        contents: {
          kind: MarkupKind.Markdown,
          value: `\`\`\`tzdlang\nfun gpu.math.${word}(...)\n\`\`\`\nGPU math intrinsic \`${word}\`.`,
        },
      };
    }
    let hoverTargetClass = null;
    if (exprBeforeDot) {
      hoverTargetClass = evaluateChainType(
        exprBeforeDot,
        params.textDocument.uri,
        params.position.line,
        text,
      );
    }
    if (hoverTargetClass) {
      const allMembers = getMembersIncludingInherited(hoverTargetClass);
      const member = allMembers.find((m) => m.name === word);
      if (member) {
        const docComment = extractDocComment(text, member.location?.range?.start?.line);
        if (member.kind === "method") {
          const retType =
            member.returnType ||
            inferMethodReturnType(member, hoverTargetClass, params.textDocument.uri, text) ||
            "";
          const retPart = retType && !["null"].includes(retType) ? ` -> ${retType}` : "";
          let mdValue = `\`\`\`tzdlang\n${member.isStatic ? "static " : ""}fun ${member.name}(${member.signature || ""})${retPart}\n\`\`\``;
          if (docComment) mdValue += `\n\n---\n${docComment}`;
          return { contents: { kind: MarkupKind.Markdown, value: mdValue } };
        } else {
          const typePart = member.type ? ` ${member.type}` : "";
          const prefix = member.isConst ? "const" : member.isStatic ? "static var" : "var";
          const valPart = member.value ? ` = ${member.value}` : "";
          let mdValue = `\`\`\`tzdlang\n${prefix}${typePart} ${member.name}${valPart}\n\`\`\``;
          if (docComment) mdValue += `\n\n---\n${docComment}`;
          return { contents: { kind: MarkupKind.Markdown, value: mdValue } };
        }
      }
    }
    // ⭐ 核心修复：如果是点号访问，目标类型不是类或未匹配到成员，返回 null，绝不误报全局同名变量或类
    return null;
  }

  // ⭐ 优先级 2：当前文件或导入的类定义
  const classDef = classCache.get(word);
  if (classDef && !classDef._file) {
    const ctors = classDef.members ? classDef.members.filter((m) => m.kind === "constructor") : [];
    let md = `\`\`\`tzdlang\nclass ${word}${classDef.parentName ? ` extends ${classDef.parentName}` : ""}\n\`\`\``;
    if (ctors.length > 0) {
      md += "\n\n**构造函数 / Constructors:**\n";
      for (const c of ctors) {
        md += `- \`${word}(${c.signature || ""})\`\n`;
      }
    }
    const docComment = extractDocComment(text, classDef.range?.start?.line);
    if (docComment) md += `\n\n---\n${docComment}`;
    return {
      contents: {
        kind: MarkupKind.Markdown,
        value: md,
      },
    };
  }

  // ⭐ 优先级 3：本文件内的局部变量或函数（调用推断模块预测类型）
  const visibleLocals = extractVisibleLocals(text);
  const local = visibleLocals.find((v) => v.name === word);
  if (local) {
    if (local.kind === "function") {
      return {
        contents: {
          kind: MarkupKind.Markdown,
          value: `\`\`\`tzdlang\nfun ${word}()\n\`\`\``,
        },
      };
    } else {
      const inferredType =
        resolveVarType(
          word,
          text,
          params.textDocument.uri,
          params.position.line,
        ) || "any";
      return {
        contents: {
          kind: MarkupKind.Markdown,
          value: `\`\`\`tzdlang\n${inferredType} ${word}\n\`\`\``,
        },
      };
    }
  }

  // ⭐ 优先级 3.4：本地/运行时内置 Native C++ 函数（展示完整参数、返回值与示例注解）
  if (!isMemberHover && isBuiltinFunction(word)) {
    const docMd = getBuiltinDocMarkdown(word);
    if (docMd) {
      return {
        contents: {
          kind: MarkupKind.Markdown,
          value: docMd,
        },
      };
    }
  }

  // ⭐ 优先级 3.5：跨文件导入的全局函数
  if (globalFunctionsCache.has(word)) {
    const fns = globalFunctionsCache.get(word);
    if (fns && fns.length > 0) {
      const f = fns[0];
      const retPart = f.returnType ? ` -> ${f.returnType}` : "";
      let md = `\`\`\`tzdlang\nfun ${word}(${f.signature || ""})${retPart}\n\`\`\``;
      if (f.docComment) md += `\n\n---\n${f.docComment}`;
      return { contents: { kind: MarkupKind.Markdown, value: md } };
    }
  }

  // ⭐ 优先级 3.6：跨文件导入的全局常量与变量
  if (globalVariablesCache.has(word)) {
    const v = globalVariablesCache.get(word);
    let md = `\`\`\`tzdlang\n${v.isConst ? "const" : "var"}${v.type ? " " + v.type : ""} ${word}${v.value ? ` = ${v.value}` : ""}\n\`\`\``;
    return { contents: { kind: MarkupKind.Markdown, value: md } };
  }

  // ⭐ 优先级 4 (最后兜底)：Native C++ 系统类
  if (cachedRuntimeSymbols.classes.includes(word)) {
    return {
      contents: {
        kind: MarkupKind.Markdown,
        value: `\`\`\`cpp\nNative C++ Class: ${word}\n\`\`\``,
      },
    };
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
});

// ──────────────────────────────────────────────────────────────────────────
// 全局检查：未声明变量/函数 + 语法错误
// ──────────────────────────────────────────────────────────────────────────

function checkUndeclared(text, docUri) {
  const diags = [];
  const lines = text.split("\n");
  const allowed = new Set([
    ...KEYWORDS,
    "JitToGpu",
    "JitCache",
    "CompileCache",
    "gpu",
    "f32",
    "f64",
    "i32",
    "i64",
    "Map",
    "Array",
    "String",
    "Number",
    "Int",
    "Float",
    "Bool",
    "Object",
    "Function",
  ]);

  for (const cls of classCache.keys()) {
    if (!cls.startsWith("file:///") && !cls.startsWith("_")) allowed.add(cls);
  }
  for (const fn of globalFunctionsCache.keys()) allowed.add(fn);
  for (const vn of globalVariablesCache.keys()) allowed.add(vn);
  for (const c of cachedRuntimeSymbols.classes) allowed.add(c);
  for (const f of cachedRuntimeSymbols.functions) allowed.add(f);

  const visibleLocals = extractVisibleLocals(text);
  for (const v of visibleLocals) allowed.add(v.name);

  // 把当前文件的所有类定义以及类成员、参数也加进去（防止类似 MathToolkit 或 op 误报）
  const localClasses = extractClassDefs(parseTzd(text).tree, text, docUri);
  for (const cls of localClasses) {
    allowed.add(cls.className);
    for (const member of cls.members) {
      allowed.add(member.name);
      if (member.signature) {
        member.signature.split(",").forEach((arg) => {
          const info = extractParamInfo(arg);
          if (info) allowed.add(info.name);
        });
      }
    }
  }

  // ⭐ 先整体剥离多行块注释 /* ... */ 再按行扫描，防止注释内单词触发误报
  let strippedText = text.replace(/\/\*[\s\S]*?\*\//g, (m) =>
    m.split("\n").map((ln, i) => (i === 0 ? "" : " ".repeat(ln.length))).join("\n")
  );
  const strippedLines = strippedText.split("\n");
  for (const sl of strippedLines) {
    const tupM = sl.match(/^\s*(?:var\s+)?\(([^)]+)\)\s*=/);
    if (tupM) {
      for (const part of tupM[1].split(",")) {
        const id = part.trim();
        if (/^[a-zA-Z_]\w*$/.test(id)) allowed.add(id);
      }
    }
  }

  for (let i = 0; i < lines.length; i++) {
    let origLine = lines[i];
    let cleanLine = strippedLines[i]
      .replace(/"(?:[^"\\]|\\.)*"/g, '""')
      .replace(/\/\/.*/, "");

    // 如果整行是 import 语句或 module 声明，忽略该行的变量误报
    const isImportLine = /^\s*import\b/.test(cleanLine);
    const isModuleDeclLine = /^\s*module\s+[a-zA-Z_][\w.]*\s*\{?/.test(cleanLine);

    let fnRegex = /(?:^|[^\w\.])([a-zA-Z_]\w*)\s*\(/g;
    let match;
    while ((match = fnRegex.exec(cleanLine)) !== null) {
      let name = match[1];
      const matchIdx = match.index + match[0].indexOf(name);
      const beforeFn = cleanLine.slice(0, matchIdx);
      const isNewExpr = /\bnew\s*$/.test(beforeFn);

      if (isNewExpr) {
        if (
          !allowed.has(name) &&
          !classCache.has(name) &&
          !cachedRuntimeSymbols.classes.includes(name)
        ) {
          let col = origLine.indexOf(name, match.index);
          diags.push(
            Diagnostic.create(
              Range.create(i, col, i, col + name.length),
              `未声明的类：'${name}'`,
              DiagnosticSeverity.Error,
              "tzdlang",
            ),
          );
        }
      } else {
        if (!allowed.has(name)) {
          let col = origLine.indexOf(name, match.index);
          diags.push(
            Diagnostic.create(
              Range.create(i, col, i, col + name.length),
              `未声明的函数：'${name}'`,
              DiagnosticSeverity.Error,
              "tzdlang",
            ),
          );
        }
      }
    }

    if (isImportLine || isModuleDeclLine) continue;

    let varRegex = /(?:^|[^\w\.])([a-zA-Z_]\w*)(?![\w\(\.:])/g;
    while ((match = varRegex.exec(cleanLine)) !== null) {
      let name = match[1];
      if (!allowed.has(name)) {
        // 如果当前是 class X 声明中的类名，或者 fun X 中的函数名，不误报
        if (new RegExp(`^\\s*class\\s+${name}\\b`).test(cleanLine)) continue;
        if (
          new RegExp(
            `^\\s*(?:(?:public|private|protected|static|abstract)\\s+)*fun\\s+${name}\\b`,
          ).test(cleanLine)
        )
          continue;
        if (/->\s*[a-zA-Z_]\w*/.test(cleanLine)) {
          const retTypeMatch = cleanLine.match(/->\s*([a-zA-Z_]\w*)/);
          if (retTypeMatch && retTypeMatch[1] === name) continue;
        }

        let col = origLine.indexOf(name, match.index);
        diags.push(
          Diagnostic.create(
            Range.create(i, col, i, col + name.length),
            `未声明的变量：'${name}'`,
            DiagnosticSeverity.Error,
            "tzdlang",
          ),
        );
      }
    }
  }
  return diags;
}

function semanticCheck(text, docUri) {
  const diags = [];
  const lines = text.split("\n");
  const localTypes = new Map();

  for (let i = 0; i < lines.length; i++) {
    const invalidOpMatch = lines[i].match(
      /([a-zA-Z_]\w*)\s*(?:\+\+|--)|(?:\+\+|--)\s*([a-zA-Z_]\w*)/,
    );
    if (invalidOpMatch) {
      const varName = invalidOpMatch[1] || invalidOpMatch[2];
      if (localTypes.get(varName) === "string") {
        const idx = lines[i].indexOf(invalidOpMatch[0]);
        diags.push(
          Diagnostic.create(
            Range.create(i, idx, i, idx + invalidOpMatch[0].length),
            `非法操作：不能对字符串变量 '${varName}' 使用自增或自减运算。`,
            DiagnosticSeverity.Error,
            "tzdlang",
          ),
        );
      }
    }
  }
  diags.push(...checkUndeclared(text, docUri));
  return diags;
}

async function validateDocument(document) {
  const text = document.getText();
  const { tree, diagnostics } = parseTzd(text);

  loadImportClasses(text, document.uri);
  const localDefs = extractClassDefs(tree, text, document.uri);
  for (const def of localDefs) classCache.set(def.className, def);

  const allDiags = [...diagnostics, ...semanticCheck(text, document.uri)];
  connection.sendDiagnostics({ uri: document.uri, diagnostics: allDiags });

  // ⭐ 递归检测：分析函数与类方法递归调用，向客户端发送可视化箭头标记
  try {
    const recursions = detectRecursions(text, tree);
    connection.sendNotification("tzdlang/recursions", {
      uri: document.uri,
      items: recursions,
    });
  } catch (err) {
    console.error("Recursion detection error:", err);
  }
}

connection.onRequest("tzdlang/getRecursions", (params) => {
  if (!params || !params.uri) return [];
  const doc = documents.get(params.uri);
  if (!doc) return [];
  try {
    const text = doc.getText();
    const { tree } = parseTzd(text);
    return detectRecursions(text, tree);
  } catch (_) {
    return [];
  }
});

connection.onInitialize((params) => {
  configuredToolsPath = params.initializationOptions?.toolsPath || "";
  configuredStdlibPath = params.initializationOptions?.stdlibPath || "";
  configuredExtensionPath = params.initializationOptions?.extensionPath || "";

  if (params.workspaceFolders && Array.isArray(params.workspaceFolders)) {
    for (const folder of params.workspaceFolders) {
      const fsP = uriToFsPath(folder.uri);
      if (fsP && !workspaceRoots.includes(fsP)) workspaceRoots.push(fsP);
    }
  } else if (params.rootUri) {
    const fsP = uriToFsPath(params.rootUri);
    if (fsP && !workspaceRoots.includes(fsP)) workspaceRoots.push(fsP);
  } else if (params.rootPath) {
    if (!workspaceRoots.includes(params.rootPath)) workspaceRoots.push(params.rootPath);
  }

  if (configuredToolsPath) {
    fetchRuntimeSymbolsFromCpp(configuredToolsPath);
  }
  setTimeout(() => buildStdlibIndex(), 10);
  return {
    capabilities: {
      textDocumentSync: { openClose: true, change: TextDocumentSyncKind.Full },
      completionProvider: { triggerCharacters: [".", ":", "@", "<", ">", "/", "\"", "'"] },
      signatureHelpProvider: { triggerCharacters: ["(", ","] },
      hoverProvider: true,
      definitionProvider: true,
    },
  };
});

documents.onDidOpen((e) => validateDocument(e.document));
documents.onDidChangeContent((e) => validateDocument(e.document));

connection.onCompletion(async (params) => {
  const doc = documents.get(params.textDocument.uri);
  if (!doc) return [];
  return buildCompletions(
    doc.getText(),
    params.position.line,
    params.position.character,
    doc.uri,
  );
});

function findDefinition(docUri, text, line, col) {
  refreshLocalClassCache(text, docUri);
  const lines = text.split("\n");
  if (line >= lines.length) return null;

  const currentLine = lines[line];
  if (!currentLine) return null;

  // ⭐ 0. 优先检测当前行是否是 import 语句：支持在 import 行上按 F12 直接跳转到导入的文件！
  const importMatch = currentLine.match(/^\s*import\s+["']([^"']+)["']/);
  if (importMatch) {
    const rawPath = importMatch[1];
    const resolved = resolveImportPath(rawPath, docUri);
    if (resolved && fileExistsSafe(resolved)) {
      return {
        uri: fsPathToUri(resolved),
        range: Range.create(0, 0, 0, 0),
      };
    }
  }

  let start = col;
  while (start > 0 && /[a-zA-Z_0-9]/.test(currentLine[start - 1])) start--;
  let end = col;
  while (end < currentLine.length && /[a-zA-Z_0-9]/.test(currentLine[end]))
    end++;

  if (start === end) return null;
  const word = currentLine.substring(start, end);
  const escaped = word.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");

  // ⭐ 新增功能：计算鼠标所在位置的方法调用参数个数
  const afterWord = currentLine.substring(start);
  const callMatch = afterWord.match(/^[a-zA-Z_]\w*\s*(?:<<<[\s\S]*?>>>)?\s*\(([^)]*)\)/);
  let calledArgsCount = -1; // -1 表示这不是一个函数调用，或者无法识别参数
  if (callMatch) {
    const argsStr = callMatch[1].trim();
    calledArgsCount = argsStr.length > 0 ? argsStr.split(",").length : 0;
  }

  const beforeCursor = currentLine.slice(0, start);
  const isNewCall = /\bnew\s*$/.test(beforeCursor);
  const isMemberAccess = /\.\s*$/.test(beforeCursor);

  // ⭐ 0.5 核心修复：如果是内置本地函数（且非自由类对象的点号成员访问），绝不能误跳转到导入类中的同名方法（如 DateTime.tzd 的 fun toString()）！
  if (!isMemberAccess && isBuiltinFunction(word)) {
    return null;
  }

  // 1. Super 构造函数跳转
  if (word === "super") {
    const currentClass = findClassAtLine(docUri, line);
    if (
      currentClass &&
      currentClass.parentName &&
      classCache.has(currentClass.parentName)
    ) {
      const pDef = classCache.get(currentClass.parentName);
      const ctors = pDef.members.filter((m) => m.kind === "constructor");
      // 尝试匹配相同参数个数的构造函数
      let target = ctors.find((c) => c.argsCount === calledArgsCount);
      if (!target) target = ctors[0];
      if (target && target.location) return target.location;
      return {
        uri: pDef.file,
        range: Range.create(pDef.range.start.line, 0, pDef.range.start.line, 5),
      };
    }
    return null;
  }

  // 2. 点号成员跳转 (例如 e.message 或 MathToolkit.square(6) 或 new Test().a() 或 new Test().a().b())
  if (isMemberAccess) {
    const exprBeforeDot = extractExpressionBeforeDot(beforeCursor);
    if (exprBeforeDot === "gpu") {
      const injPattern = new RegExp(`gpu\\.inject\\s*\\(\\s*["']${escaped}["']\\s*,`);
      for (let i = 0; i < lines.length; i++) {
        const m = injPattern.exec(lines[i]);
        if (m) {
          const colPos = lines[i].indexOf(word, m.index);
          return {
            uri: docUri,
            range: Range.create(i, colPos, i, colPos + word.length),
          };
        }
      }
      return null;
    }
    let targetClass = null;
    if (exprBeforeDot) {
      targetClass = evaluateChainType(exprBeforeDot, docUri, line, text);
    }
    if (targetClass) {
      const allMembers = getMembersIncludingInherited(targetClass);
      const matches = allMembers.filter((x) => x.name === word);
      if (matches.length > 0) {
        // ⭐ 精确匹配重载方法参数个数
        let target = matches.find((m) => m.argsCount === calledArgsCount);
        if (!target) target = matches[0]; // 如果没完全匹配的，返回第一个兜底
        if (target.location) return target.location;
      }
    }
    // ⭐ 核心修复：如果是点号成员访问，但在目标类或非对象类型（如 int）中未匹配到该成员，绝不能向下兜底匹配其它无关类的同名成员！
    return null;
  }

  // 2.5 如果当前光标在某个类内，且调用的方法/属性属于该类或其父类（支持类似 fun a() { b(); } 的直接成员调用）
  const curClassDef = findClassAtLine(docUri, line);
  if (curClassDef) {
    const classMembers = getMembersIncludingInherited(curClassDef.className);
    const matches = classMembers.filter((x) => x.name === word);
    if (matches.length > 0) {
      let target = matches.find((m) => m.argsCount === calledArgsCount);
      if (!target) target = matches[0];
      if (target.location) return target.location;
    }
  }

  // 3. 类名与构造函数跳转 (例如 new GLWindow(...) 或 GLWindow 或 class GLWindow)
  const def = classCache.get(word);
  if (def && def.file) {
    if (isNewCall || calledArgsCount !== -1) {
      const ctors = def.members ? def.members.filter((m) => m.kind === "constructor") : [];
      if (ctors.length > 0) {
        let targetCtor = ctors.find((c) => c.argsCount === calledArgsCount);
        if (!targetCtor) targetCtor = ctors[0];
        if (targetCtor && targetCtor.location) return targetCtor.location;
      }
    }
    return {
      uri: def.file,
      range: Range.create(
        def.range.start.line,
        0,
        def.range.start.line,
        word.length,
      ),
    };
  }

  // 4. 当前函数/方法内的参数跳转 (例如 static fun apply(op: function, val) 内的 op 或 val)
  for (let i = line; i >= 0; i--) {
    const l = lines[i];
    const fnMatch =
      l.match(
        /\b(?:(?:public|private|protected|static|abstract)\s+)*fun(?:\s+([a-zA-Z_]\w*))?\s*\((.*?)\)(?:\s*->\s*[a-zA-Z_]\w*(?:\[\])?)?/,
      ) || l.match(/^\s*[A-Z]\w*\s*\((.*?)\)/);
    if (fnMatch) {
      const paramStr = fnMatch[2] !== undefined ? fnMatch[2] : fnMatch[1];
      const paramIdx = l.indexOf(paramStr);
      const pParts = paramStr.split(",");
      let pOffset = paramIdx;
      for (const p of pParts) {
        const pRegex = new RegExp(`\\b${escaped}\\b`);
        const m = p.match(pRegex);
        if (m) {
          const colPos = pOffset + m.index;
          return {
            uri: docUri,
            range: Range.create(i, colPos, i, colPos + word.length),
          };
        }
        pOffset += p.length + 1;
      }
      break;
    }
  }

  // ⭐ 5. 本地函数精准正则匹配 (支持 static fun, public fun 等修饰符)
  const fnPattern = new RegExp(
    `^\\s*(?:(?:public|private|protected|static|abstract)\\s+)*fun\\s+${escaped}\\s*\\(([^)]*)\\)(?:\\s*->\\s*[a-zA-Z_]\\w*(?:\\[\\])?)?`,
  );
  let fallbackLoc = null;
  for (let i = 0; i < lines.length; i++) {
    const fm = fnPattern.exec(lines[i]);
    if (fm) {
      const defArgsStr = fm[1].trim();
      const defArgsCount =
        defArgsStr.length > 0 ? defArgsStr.split(",").length : 0;
      const matchCol = lines[i].indexOf(word);
      const loc = {
        uri: docUri,
        range: Range.create(i, matchCol, i, matchCol + word.length),
      };

      // 如果参数严格匹配，直接返回 (支持 @JitToGpu 隐式首参 gpu)
      const isGpuKernel =
        (i > 0 && /@JitToGpu\b/.test(lines[i - 1])) ||
        /^gpu(?:\s*,|$)/.test(defArgsStr);
      if (
        calledArgsCount !== -1 &&
        (defArgsCount === calledArgsCount ||
          (isGpuKernel && defArgsCount === calledArgsCount + 1))
      )
        return loc;
      if (!fallbackLoc) fallbackLoc = loc;
    }
  }
  if (fallbackLoc) return fallbackLoc; // 如果没有严格匹配的重载，就返回找到的第一个

  // ⭐ 5.5 跨文件导入的全局函数精准跳转
  if (globalFunctionsCache.has(word)) {
    const fns = globalFunctionsCache.get(word);
    if (fns && fns.length > 0) {
      let targetFn = fns.find((f) => f.argsCount === calledArgsCount);
      if (!targetFn) targetFn = fns[0];
      if (targetFn && targetFn.location) return targetFn.location;
    }
  }

  // 6. 如果在某个类内，且上述未匹配到，则在当前类或其继承链中尝试兜底查找
  // 避免在顶层调用未定义函数时错误跳转到不相关的类方法
  if (curClassDef) {
    const classMembers = getMembersIncludingInherited(curClassDef.className);
    const m = classMembers.find((x) => x.name === word);
    if (m && m.location) return m.location;
  }

  // 7. 本地普通变量兜底匹配
  const varPatterns = [
    new RegExp(
      `\\b(?:var|let|const|string|int|float|bool|ptr|function)\\s+(${escaped})\\b`,
    ),
    new RegExp(`^\\s*[A-Z][a-zA-Z0-9_]*\\s+(${escaped})\\s*=`),
  ];

  for (let i = 0; i < lines.length; i++) {
    for (const pat of varPatterns) {
      const m = pat.exec(lines[i]);
      if (m) {
        const matchCol = lines[i].indexOf(m[1]);
        return {
          uri: docUri,
          range: Range.create(i, matchCol, i, matchCol + word.length),
        };
      }
    }
  }

  // ⭐ 7.5 跨文件导入的全局常量与变量跳转
  if (globalVariablesCache.has(word)) {
    const v = globalVariablesCache.get(word);
    if (v && v.location) return v.location;
  }

  // 6b. 检索已安装的 tzdpkg 包目录 (tzd_packages/<pkg>/tzdpkg.json entry & src/)
  const pkgRoots = getPackageRoots(docUri);
  for (const pkgRoot of pkgRoots) {
    const normRaw = raw.replace(/\//g, path.sep);
    const pkgDir = path.join(pkgRoot, normRaw);
    const manifestPath = path.join(pkgDir, "tzdpkg.json");
    if (fileExistsSafe(manifestPath)) {
      const m = readCachedPackageManifest(manifestPath);
      if (m && m.entry) {
        const entryFile = path.resolve(pkgDir, String(m.entry).replace(/\//g, path.sep));
        if (fileExistsSafe(entryFile)) {
          try {
            if (fs.statSync(entryFile).isFile()) return path.normalize(entryFile);
          } catch (_) {}
        }
      }
      const fallbackSrc = path.join(pkgDir, "src", normRaw + ".tzd");
      if (fileExistsSafe(fallbackSrc)) {
        try {
          if (fs.statSync(fallbackSrc).isFile()) return path.normalize(fallbackSrc);
        } catch (_) {}
      }
    }
    for (const c of candidates) {
      const fullPkgFile = path.resolve(pkgRoot, c.replace(/\//g, path.sep));
      if (fileExistsSafe(fullPkgFile)) {
        try {
          if (fs.statSync(fullPkgFile).isFile()) return path.normalize(fullPkgFile);
        } catch (_) {}
      }
    }
  }

  return null;
}

connection.onDefinition(async (params) => {
  const doc = documents.get(params.textDocument.uri);
  if (!doc) return null;
  return findDefinition(
    doc.uri,
    doc.getText(),
    params.position.line,
    params.position.character,
  );
});

documents.listen(connection);
connection.onNotification("tzdlang/refreshPackages", () => {
  buildPackagesIndex(true);
});

connection.listen();
console.log("TzdLang Language Server started");
