// ============================================================================
// TzdConsole.cpp - Interactive console with syntax highlighting,
//                  clipboard, history, and line editing
// ============================================================================

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#endif

#include "TzdConsole.h"
#include <iostream>
#include <algorithm>
#include <cstring>

#ifdef _WIN32
#include <windows.h>
#include <winuser.h>
#endif

// ============================================================================
// ANSI color codes
// ============================================================================
static const char* ANSI_RESET   = "\033[0m";
static const char* ANSI_RED     = "\033[31m";
static const char* ANSI_GREEN   = "\033[32m";
static const char* ANSI_YELLOW  = "\033[33m";
static const char* ANSI_BLUE    = "\033[34m";
static const char* ANSI_MAGENTA = "\033[35m";
static const char* ANSI_CYAN    = "\033[36m";
static const char* ANSI_WHITE   = "\033[37m";
static const char* ANSI_BBLUE   = "\033[94m";
static const char* ANSI_BGREEN  = "\033[92m";
static const char* ANSI_BYELLOW = "\033[93m";
static const char* ANSI_BCYAN   = "\033[96m";
static const char* ANSI_BMAGENTA = "\033[95m";
static const char* ANSI_GRAY     = "\033[90m";
static const char* ANSI_BRED     = "\033[91m";

// ============================================================================
// Keywords and Types
// ============================================================================
static const std::vector<std::string> KEYWORDS = {
    "fun", "class", "struct", "enum", "interface", "implements",
    "var", "let", "const", "static", "native", "final", "readonly",
    "public", "private", "protected", "override", "virtual", "abstract",
    "if", "else", "elif", "for", "while", "do",
    "ret", "return", "break", "continue",
    "import", "export", "namespace", "using",
    "new", "extends", "super", "this",
    "try", "catch", "throw", "finally", "switch", "case", "default",
    "in", "is", "as", "out", "ref", "sizeof", "typeof",
    "null", "true", "false", "and", "or", "not",
    "async", "await", "yield"
};

static const std::vector<std::string> TYPES = {
    "int", "float", "double", "string", "bool", "long",
    "ptr", "void", "array", "map", "function", "hwnd",
    "char", "byte", "short", "uint", "ulong"
};

// ============================================================================
// Constructor / Destructor
// ============================================================================
TzdConsole::TzdConsole()
    : m_highlightEnabled(true)
    , m_vtEnabled(false)
    , m_historyIndex(-1)
    , m_cursorPos(0)
    , m_braceCount(0)
    , m_inString(false)
    , m_inBlockComment(false)
{
#ifdef _WIN32
    m_hInput = GetStdHandle(STD_INPUT_HANDLE);
    m_hOutput = GetStdHandle(STD_OUTPUT_HANDLE);

    // Save old modes
    GetConsoleMode(m_hInput, &m_oldInputMode);
    GetConsoleMode(m_hOutput, &m_oldOutputMode);

    // Enable Virtual Terminal Processing on output
    DWORD outMode = m_oldOutputMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING;
    SetConsoleMode(m_hOutput, outMode);
    m_vtEnabled = true;
#endif
}

TzdConsole::~TzdConsole() {
#ifdef _WIN32
    // Restore original console modes
    SetConsoleMode(m_hInput, m_oldInputMode);
    SetConsoleMode(m_hOutput, m_oldOutputMode);
#endif
}

// ============================================================================
// Static methods
// ============================================================================
std::string TzdConsole::ansiColor(const std::string& code) {
    return code;
}

std::string TzdConsole::ansiReset() {
    return ANSI_RESET;
}

void TzdConsole::printColored(const std::string& text, const std::string& color) {
    std::cout << color << text << ANSI_RESET;
}

void TzdConsole::printError(const std::string& text) {
    std::cout << ANSI_BRED << text << ANSI_RESET << std::endl;
}

void TzdConsole::printSuccess(const std::string& text) {
    std::cout << ANSI_BGREEN << text << ANSI_RESET << std::endl;
}

void TzdConsole::printPrompt(const std::string& text) {
    std::cout << ANSI_BCYAN << text << ANSI_RESET;
}

void TzdConsole::clearScreen() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(m_hOutput, &csbi);
    DWORD cells = csbi.dwSize.X * csbi.dwSize.Y;
    COORD home = {0, 0};
    DWORD written;
    FillConsoleOutputCharacter(m_hOutput, ' ', cells, home, &written);
    FillConsoleOutputAttribute(m_hOutput, csbi.wAttributes, cells, home, &written);
    SetConsoleCursorPosition(m_hOutput, home);
#else
    std::cout << "\033[2J\033[H";
#endif
}

// ============================================================================
// Keyword/Type checking
// ============================================================================
const std::vector<std::string>& TzdConsole::getKeywords() { return KEYWORDS; }
const std::vector<std::string>& TzdConsole::getTypes() { return TYPES; }

bool TzdConsole::isKeyword(const std::string& s) {
    return std::find(KEYWORDS.begin(), KEYWORDS.end(), s) != KEYWORDS.end();
}

bool TzdConsole::isType(const std::string& s) {
    return std::find(TYPES.begin(), TYPES.end(), s) != TYPES.end();
}

// ============================================================================
// Tokenizer
// ============================================================================
std::vector<TzdConsole::Token> TzdConsole::tokenize(const std::string& line) {
    std::vector<Token> tokens;
    size_t i = 0;
    size_t len = line.size();

    while (i < len) {
        // Whitespace
        if (isspace((unsigned char)line[i])) {
            size_t start = i;
            while (i < len && isspace((unsigned char)line[i])) i++;
            tokens.push_back({TokenType::Whitespace, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Line comment
        if (i + 1 < len && line[i] == '/' && line[i+1] == '/') {
            tokens.push_back({TokenType::Comment, line.substr(i), (int)i, (int)(len - i)});
            i = len;
            continue;
        }

        // Block comment
        if (i + 1 < len && line[i] == '/' && line[i+1] == '*') {
            size_t start = i;
            i += 2;
            while (i + 1 < len && !(line[i] == '*' && line[i+1] == '/')) i++;
            if (i + 1 < len) i += 2;
            tokens.push_back({TokenType::Comment, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // String literal
        if (line[i] == '"') {
            size_t start = i;
            i++; // skip opening quote
            while (i < len) {
                if (line[i] == '\\' && i + 1 < len) { i += 2; continue; }
                if (line[i] == '"') { i++; break; }
                i++;
            }
            tokens.push_back({TokenType::String, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Single-quoted string
        if (line[i] == '\'') {
            size_t start = i;
            i++;
            while (i < len) {
                if (line[i] == '\\' && i + 1 < len) { i += 2; continue; }
                if (line[i] == '\'') { i++; break; }
                i++;
            }
            tokens.push_back({TokenType::String, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Number
        if (isdigit((unsigned char)line[i]) || (line[i] == '.' && i + 1 < len && isdigit((unsigned char)line[i+1]))) {
            size_t start = i;
            // Handle hex
            if (line[i] == '0' && i + 1 < len && (line[i+1] == 'x' || line[i+1] == 'X')) {
                i += 2;
                while (i < len && isxdigit((unsigned char)line[i])) i++;
            } else {
                while (i < len && (isdigit((unsigned char)line[i]) || line[i] == '.')) i++;
            }
            tokens.push_back({TokenType::Number, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Identifier or keyword
        if (isalpha((unsigned char)line[i]) || line[i] == '_') {
            size_t start = i;
            while (i < len && (isalnum((unsigned char)line[i]) || line[i] == '_')) i++;
            std::string word = line.substr(start, i - start);

            TokenType type;
            if (isKeyword(word)) type = TokenType::Keyword;
            else if (isType(word)) type = TokenType::Type;
            else if (i < len && line[i] == '(') type = TokenType::Function;
            else type = TokenType::Identifier;

            tokens.push_back({type, word, (int)start, (int)(i - start)});
            continue;
        }

        // Annotation (@JitToGpu, @Native, etc.)
        if (line[i] == '@' && i + 1 < len && (isalpha((unsigned char)line[i+1]) || line[i+1] == '_')) {
            size_t start = i;
            i++;
            while (i < len && (isalnum((unsigned char)line[i]) || line[i] == '_')) i++;
            tokens.push_back({TokenType::Annotation, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Operators and punctuation
        if (strchr("+-*/%=<>!&|^~?:.,;(){}[]@", line[i])) {
            size_t start = i;
            i++;
            // Multi-char operators
            if (i < len && strchr("=+-*/<>|&", line[i])) i++;
            tokens.push_back({TokenType::Operator, line.substr(start, i - start), (int)start, (int)(i - start)});
            continue;
        }

        // Unknown character
        tokens.push_back({TokenType::Unknown, std::string(1, line[i]), (int)i, 1});
        i++;
    }

    return tokens;
}

std::string TzdConsole::tokenColor(TokenType type) {
    switch (type) {
        case TokenType::Keyword:  return ANSI_BBLUE;
        case TokenType::Type:      return ANSI_CYAN;
        case TokenType::String:    return ANSI_GREEN;
        case TokenType::Number:    return ANSI_YELLOW;
        case TokenType::Operator:  return ANSI_WHITE;
        case TokenType::Comment:    return ANSI_GRAY;
        case TokenType::Function:   return ANSI_BYELLOW;
        case TokenType::Annotation: return ANSI_BMAGENTA;
        case TokenType::Identifier: return ANSI_WHITE;
        case TokenType::Whitespace:return "";
        default:                   return "";
    }
}

// ============================================================================
// Syntax highlighting
// ============================================================================
std::string TzdConsole::highlightLine(const std::string& line) {
    if (!m_highlightEnabled || !m_vtEnabled) return line;

    auto tokens = tokenize(line);
    std::string result;
    for (const auto& tok : tokens) {
        std::string color = tokenColor(tok.type);
        if (color.empty()) {
            result += tok.text;
        } else {
            result += color + tok.text + ANSI_RESET;
        }
    }
    return result;
}

// ============================================================================
// Render line with highlighting and cursor
// ============================================================================
void TzdConsole::renderLine(const std::string& prompt, const std::string& line, size_t cursor) {
    size_t targetCol = utf8DisplayWidth(prompt, prompt.size()) + utf8DisplayWidth(line, cursor);

    if (!m_vtEnabled) {
        std::string buf;
        buf.reserve(prompt.size() + line.size() + 64);
        buf += "\r";
        buf += prompt;
        buf += line;
        buf += "\033[K\r";
        for (size_t i = 0; i < targetCol; i++) buf += "\033[C";
        std::cout.write(buf.data(), buf.size());
        std::cout.flush();
        return;
    }

    std::string buf;
    buf.reserve(prompt.size() + line.size() * 2 + 64);
    buf += "\033[?25l\r";
    buf += ANSI_BCYAN;
    buf += prompt;
    buf += ANSI_RESET;
    if (m_highlightEnabled) {
        buf += highlightLine(line);
    } else {
        buf += line;
    }
    buf += "\033[K\033[";
    buf += std::to_string(targetCol + 1);
    buf += "G\033[?25h";

    std::cout.write(buf.data(), buf.size());
    std::cout.flush();
}

size_t TzdConsole::utf8DisplayWidth(const std::string& s, size_t byteLimit) {
    size_t width = 0;
    size_t limit = (byteLimit < s.size()) ? byteLimit : s.size();
    size_t i = 0;
    while (i < limit) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c < 0x80) {
            width += 1;
            i += 1;
        } else {
            uint32_t cp = 0;
            size_t seqLen = 1;
            if ((c & 0xE0) == 0xC0 && i + 1 < limit) {
                cp = ((c & 0x1F) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3F);
                seqLen = 2;
            } else if ((c & 0xF0) == 0xE0 && i + 2 < limit) {
                cp = ((c & 0x0F) << 12) |
                     ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
                     (static_cast<unsigned char>(s[i + 2]) & 0x3F);
                seqLen = 3;
            } else if ((c & 0xF8) == 0xF0 && i + 3 < limit) {
                cp = ((c & 0x07) << 18) |
                     ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 12) |
                     ((static_cast<unsigned char>(s[i + 2]) & 0x3F) << 6) |
                     (static_cast<unsigned char>(s[i + 3]) & 0x3F);
                seqLen = 4;
            } else {
                i += 1;
                width += 1;
                continue;
            }
            i += seqLen;
            bool wide = (cp >= 0x1100 && cp <= 0x115F) ||
                        (cp >= 0x2E80 && cp <= 0xA4CF) ||
                        (cp >= 0xAC00 && cp <= 0xD7AF) ||
                        (cp >= 0xF900 && cp <= 0xFAFF) ||
                        (cp >= 0xFE10 && cp <= 0xFE6F) ||
                        (cp >= 0xFF00 && cp <= 0xFF60) ||
                        (cp >= 0xFFE0 && cp <= 0xFFE6) ||
                        (cp >= 0x20000 && cp <= 0x3FFFF);
            width += wide ? 2 : 1;
        }
    }
    return width;
}

bool TzdConsole::isBlockComplete(const std::vector<std::string>& lines) {
    int braces = 0, parens = 0, brackets = 0;
    bool inStr = false, inBlock = false;
    char delim = '"';
    for (const auto& line : lines) {
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            char next = (i + 1 < line.size()) ? line[i + 1] : '\0';
            if (inBlock) {
                if (c == '*' && next == '/') { inBlock = false; ++i; }
                continue;
            }
            if (inStr) {
                if (c == '\\') { ++i; }
                else if (c == delim) { inStr = false; }
                continue;
            }
            if (c == '/' && next == '/') break;
            if (c == '/' && next == '*') { inBlock = true; ++i; continue; }
            if (c == '"' || c == '\'') { inStr = true; delim = c; continue; }
            if (c == '{') braces++;
            else if (c == '}') braces--;
            else if (c == '(') parens++;
            else if (c == ')') parens--;
            else if (c == '[') brackets++;
            else if (c == ']') brackets--;
        }
    }
    if (braces > 0 || parens > 0 || brackets > 0 || inStr || inBlock) return false;

    // If the last non-empty line is a standalone annotation (e.g. @JitToGpu), wait for the following declaration
    for (auto it = lines.rbegin(); it != lines.rend(); ++it) {
        size_t a = it->find_first_not_of(" \t\r\n");
        if (a == std::string::npos) continue;
        if ((*it)[a] == '@') return false;
        break;
    }
    return true;
}

void TzdConsole::renderBlock(const std::string& prompt, const std::string& continuePrompt,
                             const std::vector<std::string>& lines, size_t cursorRow, size_t cursorCol,
                             int& prevRenderedLines, int& prevCursorRow) {
    std::string buf;
    buf.reserve(256);
    buf += "\033[?25l";

    if (prevCursorRow > 0) {
        buf += "\033[";
        buf += std::to_string(prevCursorRow);
        buf += "A";
    }
    buf += "\r";

    for (size_t r = 0; r < lines.size(); ++r) {
        const std::string& p = (r == 0) ? prompt : continuePrompt;
        buf += ANSI_BCYAN;
        buf += p;
        buf += ANSI_RESET;
        if (m_highlightEnabled && m_vtEnabled) {
            buf += highlightLine(lines[r]);
        } else {
            buf += lines[r];
        }
        buf += "\033[K";
        if (r + 1 < lines.size()) {
            buf += "\r\n";
        }
    }
    if (prevRenderedLines > (int)lines.size()) {
        buf += "\033[J";
    }

    int up = (int)lines.size() - 1 - (int)cursorRow;
    if (up > 0) {
        buf += "\033[";
        buf += std::to_string(up);
        buf += "A";
    }
    const std::string& curPrompt = (cursorRow == 0) ? prompt : continuePrompt;
    size_t targetCol = utf8DisplayWidth(curPrompt, curPrompt.size()) +
                       utf8DisplayWidth(lines[cursorRow], cursorCol);
    buf += "\033[";
    buf += std::to_string(targetCol + 1);
    buf += "G\033[?25h";

    std::cout.write(buf.data(), buf.size());
    std::cout.flush();

    prevRenderedLines = (int)lines.size();
    prevCursorRow = (int)cursorRow;
}

// ============================================================================
// Clipboard
// ============================================================================
std::string TzdConsole::clipboardPaste() {
#ifdef _WIN32
    std::string result;
    if (!OpenClipboard(nullptr)) return result;
    HANDLE hData = GetClipboardData(CF_UNICODETEXT);
    if (hData) {
        wchar_t* wide = (wchar_t*)GlobalLock(hData);
        if (wide) {
            int len = (int)GlobalSize(hData) / sizeof(wchar_t);
            // Convert wide to UTF-8
            int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wide, len, nullptr, 0, nullptr, nullptr);
            if (utf8Len > 0) {
                result.resize(utf8Len);
                WideCharToMultiByte(CP_UTF8, 0, wide, len, &result[0], utf8Len, nullptr, nullptr);
                // Remove trailing null
                if (!result.empty() && result.back() == '\0') result.pop_back();
            }
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
    return result;
#else
    return "";
#endif
}

void TzdConsole::clipboardCopy(const std::string& text) {
#ifdef _WIN32
    if (!OpenClipboard(nullptr)) return;
    EmptyClipboard();
    // Convert UTF-8 to wide
    int wideLen = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), nullptr, 0);
    if (wideLen > 0) {
        HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, (wideLen + 1) * sizeof(wchar_t));
        if (hMem) {
            wchar_t* wide = (wchar_t*)GlobalLock(hMem);
            MultiByteToWideChar(CP_UTF8, 0, text.c_str(), (int)text.size(), wide, wideLen);
            wide[wideLen] = 0;
            GlobalUnlock(hMem);
            SetClipboardData(CF_UNICODETEXT, hMem);
        }
    }
    CloseClipboard();
#endif
}

// ============================================================================
// Read line with full editing support
// ============================================================================
std::string TzdConsole::readLine(const std::string& prompt) {
    m_lineBuffer.clear();
    m_cursorPos = 0;

    // Print prompt
    printPrompt(prompt);
    std::cout.flush();

    if (!m_pasteQueue.empty()) {
        m_lineBuffer = std::move(m_pasteQueue.front());
        m_pasteQueue.pop_front();
        renderLine(prompt, m_lineBuffer, m_lineBuffer.size());
        std::cout << "\r\n";
        if (!m_lineBuffer.empty()) {
            m_history.push_back(m_lineBuffer);
            m_historyIndex = (int)m_history.size();
        }
        return m_lineBuffer;
    }

#ifdef _WIN32
    DWORD oldMode = 0;
    if (!GetConsoleMode(m_hInput, &oldMode)) {
        // Stdin is piped or redirected - not an interactive console
        std::string line;
        if (std::getline(std::cin, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            m_lineBuffer = line;
            if (!m_lineBuffer.empty()) {
                m_history.push_back(m_lineBuffer);
                m_historyIndex = (int)m_history.size();
            }
            return m_lineBuffer;
        }
        return "exit"; // EOF reached
    }

    // Switch to raw input mode for per-keystroke reading with Unicode
    DWORD newMode = ENABLE_WINDOW_INPUT;
    SetConsoleMode(m_hInput, newMode);

    std::string draftLine;
    size_t draftCursor = 0;
    INPUT_RECORD ir;
    DWORD eventsRead;

    while (true) {
        if (!ReadConsoleInputW(m_hInput, &ir, 1, &eventsRead) || eventsRead == 0) {
            break;
        }
        if (ir.EventType != KEY_EVENT) continue;
        if (!ir.Event.KeyEvent.bKeyDown) continue;

        WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
        wchar_t wch = ir.Event.KeyEvent.uChar.UnicodeChar;
        DWORD ctrl = ir.Event.KeyEvent.dwControlKeyState;

        bool isCtrl = (ctrl & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED)) != 0;

        // Enter key
        if (vk == VK_RETURN) {
            std::cout << "\r\n";
            // Add to history
            if (!m_lineBuffer.empty()) {
                m_history.push_back(m_lineBuffer);
                m_historyIndex = (int)m_history.size();
            }
            break;
        }

        // Backspace
        if (vk == VK_BACK) {
            if (m_cursorPos > 0) {
                bool allSpacesBefore = true;
                for (size_t i = 0; i < m_cursorPos; ++i) {
                    if (m_lineBuffer[i] != ' ') {
                        allSpacesBefore = false;
                        break;
                    }
                }
                if (allSpacesBefore && m_cursorPos >= 4) {
                    size_t targetCol = ((m_cursorPos - 1) / 4) * 4;
                    m_lineBuffer.erase(targetCol, m_cursorPos - targetCol);
                    m_cursorPos = targetCol;
                } else {
                    // Delete multi-byte UTF-8 character before cursor
                    size_t charStart = m_cursorPos - 1;
                    while (charStart > 0 && (static_cast<unsigned char>(m_lineBuffer[charStart]) & 0xC0) == 0x80) {
                        charStart--;
                    }
                    size_t charLen = m_cursorPos - charStart;
                    m_lineBuffer.erase(charStart, charLen);
                    m_cursorPos = charStart;
                }
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }

        // Delete key
        if (vk == VK_DELETE) {
            if (m_cursorPos < m_lineBuffer.size()) {
                size_t charLen = 1;
                while (m_cursorPos + charLen < m_lineBuffer.size() &&
                       (static_cast<unsigned char>(m_lineBuffer[m_cursorPos + charLen]) & 0xC0) == 0x80) {
                    charLen++;
                }
                m_lineBuffer.erase(m_cursorPos, charLen);
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }

        // Arrow keys
        if (vk == VK_LEFT) {
            if (m_cursorPos > 0) {
                size_t prev = m_cursorPos - 1;
                while (prev > 0 && (static_cast<unsigned char>(m_lineBuffer[prev]) & 0xC0) == 0x80) {
                    prev--;
                }
                m_cursorPos = prev;
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }
        if (vk == VK_RIGHT) {
            if (m_cursorPos < m_lineBuffer.size()) {
                size_t next = m_cursorPos + 1;
                while (next < m_lineBuffer.size() && (static_cast<unsigned char>(m_lineBuffer[next]) & 0xC0) == 0x80) {
                    next++;
                }
                m_cursorPos = next;
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }
        if (vk == VK_HOME) {
            m_cursorPos = 0;
            renderLine(prompt, m_lineBuffer, m_cursorPos);
            continue;
        }
        if (vk == VK_END) {
            m_cursorPos = m_lineBuffer.size();
            renderLine(prompt, m_lineBuffer, m_cursorPos);
            continue;
        }

        // History navigation
        if (vk == VK_UP) {
            if (m_historyIndex > 0) {
                if (m_historyIndex == (int)m_history.size()) {
                    draftLine = m_lineBuffer;
                    draftCursor = m_cursorPos;
                }
                m_historyIndex--;
                m_lineBuffer = m_history[m_historyIndex];
                m_cursorPos = m_lineBuffer.size();
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }
        if (vk == VK_DOWN) {
            if (m_historyIndex < (int)m_history.size() - 1) {
                m_historyIndex++;
                m_lineBuffer = m_history[m_historyIndex];
                m_cursorPos = m_lineBuffer.size();
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            } else if (m_historyIndex == (int)m_history.size() - 1) {
                m_historyIndex = (int)m_history.size();
                m_lineBuffer = draftLine;
                m_cursorPos = (draftCursor <= m_lineBuffer.size()) ? draftCursor : m_lineBuffer.size();
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            // If already at m_historyIndex == m_history.size(), do nothing (preserve current input).
            continue;
        }

        // Ctrl+C: copy current line to clipboard
        if (isCtrl && (wch == 3 || vk == 'C')) {
            if (!m_lineBuffer.empty()) {
                clipboardCopy(m_lineBuffer);
                std::cout << "\r\n[Copied to clipboard]\r\n";
                printPrompt(prompt);
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }

        // Ctrl+V: paste from clipboard (preserve multi-line newlines via m_pasteQueue)
        if (isCtrl && (wch == 22 || vk == 'V')) {
            std::string clip = clipboardPaste();
            if (!clip.empty()) {
                // Normalize CRLF / CR to LF
                std::string norm;
                norm.reserve(clip.size());
                for (size_t i = 0; i < clip.size(); ++i) {
                    if (clip[i] == '\r') {
                        if (i + 1 < clip.size() && clip[i + 1] == '\n') continue;
                        norm += '\n';
                    } else {
                        norm += clip[i];
                    }
                }
                size_t nl = norm.find('\n');
                if (nl == std::string::npos) {
                    m_lineBuffer.insert(m_cursorPos, norm);
                    m_cursorPos += norm.size();
                    renderLine(prompt, m_lineBuffer, m_cursorPos);
                } else {
                    std::string firstPart = norm.substr(0, nl);
                    m_lineBuffer.insert(m_cursorPos, firstPart);
                    m_cursorPos += firstPart.size();
                    renderLine(prompt, m_lineBuffer, m_cursorPos);
                    std::cout << "\r\n";

                    size_t pos = nl + 1;
                    while (pos <= norm.size()) {
                        size_t nextNl = norm.find('\n', pos);
                        if (nextNl == std::string::npos) {
                            std::string tail = norm.substr(pos);
                            if (!tail.empty()) m_pasteQueue.push_back(tail);
                            break;
                        }
                        m_pasteQueue.push_back(norm.substr(pos, nextNl - pos));
                        pos = nextNl + 1;
                    }
                    if (!m_lineBuffer.empty()) {
                        m_history.push_back(m_lineBuffer);
                        m_historyIndex = (int)m_history.size();
                    }
                    break;
                }
            }
            continue;
        }

        // Ctrl+L: clear screen
        if (isCtrl && (wch == 12 || vk == 'L')) {
            clearScreen();
            printPrompt(prompt);
            renderLine(prompt, m_lineBuffer, m_cursorPos);
            continue;
        }

        // Regular printable character (ASCII + Unicode / Chinese IME)
        if (wch >= 32 && wch != 127) {
            char utf8Buf[8] = {0};
            int utf8Bytes = WideCharToMultiByte(CP_UTF8, 0, &wch, 1, utf8Buf, sizeof(utf8Buf), nullptr, nullptr);
            if (utf8Bytes > 0) {
                m_lineBuffer.insert(m_cursorPos, utf8Buf, utf8Bytes);
                m_cursorPos += utf8Bytes;
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }

        // Tab / Shift+Tab: indent or dedent 4 spaces
        if (vk == VK_TAB) {
            bool isShift = (ctrl & SHIFT_PRESSED) != 0;
            if (isShift) {
                size_t removeCount = 0;
                while (removeCount < 4 && removeCount < m_lineBuffer.size() && m_lineBuffer[removeCount] == ' ') {
                    removeCount++;
                }
                if (removeCount > 0) {
                    m_lineBuffer.erase(0, removeCount);
                    m_cursorPos = (m_cursorPos >= removeCount) ? (m_cursorPos - removeCount) : 0;
                    renderLine(prompt, m_lineBuffer, m_cursorPos);
                }
            } else {
                m_lineBuffer.insert(m_cursorPos, "    ");
                m_cursorPos += 4;
                renderLine(prompt, m_lineBuffer, m_cursorPos);
            }
            continue;
        }
    }

    // Always restore original console mode so std::cin / input() works normally
    SetConsoleMode(m_hInput, oldMode);
#else
    // Fallback: use getline
    std::string line;
    std::getline(std::cin, line);
    m_lineBuffer = line;
    if (!m_lineBuffer.empty()) {
        m_history.push_back(m_lineBuffer);
        m_historyIndex = (int)m_history.size();
    }
#endif

    return m_lineBuffer;
}

// ============================================================================
// Run interactive loop with multi-line support
// ============================================================================
void TzdConsole::run(const std::string& prompt, const std::string& continuePrompt,
                     ProcessCallback callback) {
#ifdef _WIN32
    DWORD oldMode = 0;
    if (GetConsoleMode(m_hInput, &oldMode)) {
        auto clampUtf8Col = [](const std::string& s, size_t col) -> size_t {
            if (col >= s.size()) return s.size();
            while (col > 0 && (static_cast<unsigned char>(s[col]) & 0xC0) == 0x80) col--;
            return col;
        };
        auto splitLines = [](const std::string& text) -> std::vector<std::string> {
            std::vector<std::string> out;
            size_t pos = 0;
            while (pos <= text.size()) {
                size_t nl = text.find('\n', pos);
                if (nl == std::string::npos) {
                    out.push_back(text.substr(pos));
                    break;
                }
                std::string part = text.substr(pos, nl - pos);
                if (!part.empty() && part.back() == '\r') part.pop_back();
                out.push_back(std::move(part));
                pos = nl + 1;
            }
            if (out.empty()) out.push_back("");
            return out;
        };
        auto joinLines = [](const std::vector<std::string>& lines) -> std::string {
            std::string out;
            for (size_t i = 0; i < lines.size(); ++i) {
                if (i > 0) out += '\n';
                out += lines[i];
            }
            return out;
        };
        auto trimCopy = [](const std::string& s) -> std::string {
            size_t a = s.find_first_not_of(" \t\r\n");
            if (a == std::string::npos) return "";
            size_t b = s.find_last_not_of(" \t\r\n");
            return s.substr(a, b - a + 1);
        };

        while (true) {
            struct EditSnap {
                std::vector<std::string> lines;
                size_t row = 0;
                size_t col = 0;
            };
            std::vector<std::string> lines = {""};
            size_t cursorRow = 0;
            size_t cursorCol = 0;
            std::vector<std::string> draftLines = {""};
            size_t draftRow = 0;
            size_t draftCol = 0;
            std::vector<EditSnap> undoStack;
            auto pushUndo = [&]() {
                if (undoStack.size() >= 100) undoStack.erase(undoStack.begin());
                undoStack.push_back({lines, cursorRow, cursorCol});
            };
            int prevRenderedLines = 1;
            int prevCursorRow = 0;
            bool justRecalled = false;
            bool shouldExit = false;
            m_historyIndex = (int)m_history.size();

            renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);

            DWORD newMode = ENABLE_WINDOW_INPUT;
            SetConsoleMode(m_hInput, newMode);

            INPUT_RECORD ir;
            DWORD eventsRead;
            bool submit = false;

            while (true) {
                if (!ReadConsoleInputW(m_hInput, &ir, 1, &eventsRead) || eventsRead == 0) {
                    shouldExit = true;
                    break;
                }
                if (ir.EventType != KEY_EVENT || !ir.Event.KeyEvent.bKeyDown) continue;

                WORD vk = ir.Event.KeyEvent.wVirtualKeyCode;
                wchar_t wch = ir.Event.KeyEvent.uChar.UnicodeChar;
                DWORD ctrl = ir.Event.KeyEvent.dwControlKeyState;
                bool isCtrl = (ctrl & (LEFT_CTRL_PRESSED | RIGHT_CTRL_PRESSED)) != 0;
                bool isShift = (ctrl & SHIFT_PRESSED) != 0;
                auto hasQueuedKeyDown = [&]() -> bool {
                    INPUT_RECORD peekBuf[8];
                    DWORD peekCount = 0;
                    if (!PeekConsoleInputW(m_hInput, peekBuf, 8, &peekCount) || peekCount == 0) return false;
                    for (DWORD pi = 0; pi < peekCount; ++pi) {
                        if (peekBuf[pi].EventType == KEY_EVENT && peekBuf[pi].Event.KeyEvent.bKeyDown) return true;
                    }
                    return false;
                };

                if (vk == VK_RETURN) {
                    if ((justRecalled && isBlockComplete(lines)) ||
                        (!isCtrl && !isShift && cursorRow + 1 == lines.size() && isBlockComplete(lines))) {
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                        int down = (int)lines.size() - 1 - (int)cursorRow;
                        if (down > 0) std::cout << "\033[" << down << "B";
                        std::cout << "\r\n";
                        submit = true;
                        break;
                    }
                    // Insert newline at cursor (skip auto-indent during terminal paste bursts so leading spaces aren't doubled)
                    justRecalled = false;
                    bool isPasteBurst = hasQueuedKeyDown();
                    if (!isPasteBurst) pushUndo();
                    std::string& cur = lines[cursorRow];
                    std::string tail = cur.substr(cursorCol);
                    cur.erase(cursorCol);

                    std::string indent;
                    if (!isPasteBurst && trimCopy(tail).empty()) {
                        for (char ch : cur) {
                            if (ch == ' ' || ch == '\t') indent += ch;
                            else break;
                        }
                        auto startsKw = [](const std::string& s, const char* kw) {
                            size_t klen = strlen(kw);
                            if (s.size() < klen || s.compare(0, klen, kw) != 0) return false;
                            if (s.size() == klen) return true;
                            char nxt = s[klen];
                            return nxt == ' ' || nxt == '\t' || nxt == '(' || nxt == '{';
                        };
                        std::string tCur = trimCopy(cur);
                        if (!tCur.empty()) {
                            bool opensBlock = (tCur.back() == '{');
                            bool isBracelessHeader = false;
                            if (!opensBlock && tCur.back() != ';' && tCur.back() != '}') {
                                if (startsKw(tCur, "if") || startsKw(tCur, "else") ||
                                    startsKw(tCur, "for") || startsKw(tCur, "while")) {
                                    isBracelessHeader = true;
                                }
                            }
                            if (opensBlock || isBracelessHeader) {
                                indent += "    ";
                            } else if (tCur.back() == ';') {
                                // If previous non-empty line was a braceless control-flow header, return to its indent
                                for (int pr = (int)cursorRow - 1; pr >= 0; --pr) {
                                    std::string pt = trimCopy(lines[pr]);
                                    if (pt.empty()) continue;
                                    if (pt.back() != '{' && pt.back() != ';' && pt.back() != '}' &&
                                        (startsKw(pt, "if") || startsKw(pt, "else") ||
                                         startsKw(pt, "for") || startsKw(pt, "while"))) {
                                        std::string pIndent;
                                        for (char ch : lines[pr]) {
                                            if (ch == ' ' || ch == '\t') pIndent += ch;
                                            else break;
                                        }
                                        if (pIndent.size() < indent.size()) {
                                            indent = pIndent;
                                        }
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    lines.insert(lines.begin() + cursorRow + 1, indent + tail);
                    cursorRow++;
                    cursorCol = indent.size();
                    if (!isPasteBurst) {
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (isCtrl && (wch == 26 || vk == 'Z')) {
                    justRecalled = false;
                    if (!undoStack.empty()) {
                        EditSnap snap = std::move(undoStack.back());
                        undoStack.pop_back();
                        lines = std::move(snap.lines);
                        cursorRow = (snap.row < lines.size()) ? snap.row : 0;
                        cursorCol = clampUtf8Col(lines[cursorRow], snap.col);
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (isCtrl && (wch == 3 || vk == 'C')) {
                    int down = (int)lines.size() - 1 - (int)cursorRow;
                    if (down > 0) std::cout << "\033[" << down << "B";
                    std::cout << "^C\r\n";
                    lines = {""};
                    cursorRow = 0;
                    cursorCol = 0;
                    prevRenderedLines = 1;
                    prevCursorRow = 0;
                    justRecalled = false;
                    m_historyIndex = (int)m_history.size();
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_BACK) {
                    justRecalled = false;
                    if (cursorCol > 0) {
                        pushUndo();
                        bool allSpacesBefore = true;
                        for (size_t i = 0; i < cursorCol; ++i) {
                            if (lines[cursorRow][i] != ' ') {
                                allSpacesBefore = false;
                                break;
                            }
                        }
                        if (allSpacesBefore && cursorCol >= 4) {
                            size_t targetCol = ((cursorCol - 1) / 4) * 4;
                            lines[cursorRow].erase(targetCol, cursorCol - targetCol);
                            cursorCol = targetCol;
                        } else {
                            size_t charStart = cursorCol - 1;
                            while (charStart > 0 && (static_cast<unsigned char>(lines[cursorRow][charStart]) & 0xC0) == 0x80) {
                                charStart--;
                            }
                            lines[cursorRow].erase(charStart, cursorCol - charStart);
                            cursorCol = charStart;
                        }
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    } else if (cursorRow > 0) {
                        pushUndo();
                        size_t prevLen = lines[cursorRow - 1].size();
                        lines[cursorRow - 1] += lines[cursorRow];
                        lines.erase(lines.begin() + cursorRow);
                        cursorRow--;
                        cursorCol = prevLen;
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (vk == VK_DELETE) {
                    justRecalled = false;
                    if (cursorCol < lines[cursorRow].size()) {
                        size_t charLen = 1;
                        while (cursorCol + charLen < lines[cursorRow].size() &&
                               (static_cast<unsigned char>(lines[cursorRow][cursorCol + charLen]) & 0xC0) == 0x80) {
                            charLen++;
                        }
                        lines[cursorRow].erase(cursorCol, charLen);
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    } else if (cursorRow + 1 < lines.size()) {
                        lines[cursorRow] += lines[cursorRow + 1];
                        lines.erase(lines.begin() + cursorRow + 1);
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (vk == VK_LEFT) {
                    justRecalled = false;
                    if (cursorCol > 0) {
                        size_t prev = cursorCol - 1;
                        while (prev > 0 && (static_cast<unsigned char>(lines[cursorRow][prev]) & 0xC0) == 0x80) prev--;
                        cursorCol = prev;
                    } else if (cursorRow > 0) {
                        cursorRow--;
                        cursorCol = lines[cursorRow].size();
                    }
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_RIGHT) {
                    justRecalled = false;
                    if (cursorCol < lines[cursorRow].size()) {
                        size_t next = cursorCol + 1;
                        while (next < lines[cursorRow].size() && (static_cast<unsigned char>(lines[cursorRow][next]) & 0xC0) == 0x80) next++;
                        cursorCol = next;
                    } else if (cursorRow + 1 < lines.size()) {
                        cursorRow++;
                        cursorCol = 0;
                    }
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_HOME) {
                    justRecalled = false;
                    cursorCol = 0;
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_END) {
                    justRecalled = false;
                    cursorCol = lines[cursorRow].size();
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_UP) {
                    if (cursorRow > 0) {
                        justRecalled = false;
                        cursorRow--;
                        cursorCol = clampUtf8Col(lines[cursorRow], cursorCol);
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    } else if (m_historyIndex > 0) {
                        if (m_historyIndex == (int)m_history.size()) {
                            draftLines = lines;
                            draftRow = cursorRow;
                            draftCol = cursorCol;
                        }
                        m_historyIndex--;
                        lines = splitLines(m_history[m_historyIndex]);
                        cursorRow = 0;
                        cursorCol = lines[0].size();
                        justRecalled = true;
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (vk == VK_DOWN) {
                    if (cursorRow + 1 < lines.size()) {
                        justRecalled = false;
                        cursorRow++;
                        cursorCol = clampUtf8Col(lines[cursorRow], cursorCol);
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    } else if (m_historyIndex < (int)m_history.size() - 1) {
                        m_historyIndex++;
                        lines = splitLines(m_history[m_historyIndex]);
                        cursorRow = lines.size() - 1;
                        cursorCol = lines.back().size();
                        justRecalled = true;
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    } else if (m_historyIndex == (int)m_history.size() - 1) {
                        m_historyIndex = (int)m_history.size();
                        lines = draftLines;
                        cursorRow = (draftRow < lines.size()) ? draftRow : 0;
                        cursorCol = clampUtf8Col(lines[cursorRow], draftCol);
                        justRecalled = false;
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    // When already at m_historyIndex == m_history.size(), do nothing at bottom line so user input is never lost.
                    continue;
                }

                if (isCtrl && (wch == 22 || vk == 'V')) {
                    justRecalled = false;
                    std::string clip = clipboardPaste();
                    if (!clip.empty()) {
                        std::string norm;
                        norm.reserve(clip.size());
                        for (size_t i = 0; i < clip.size(); ++i) {
                            if (clip[i] == '\r') {
                                if (i + 1 < clip.size() && clip[i + 1] == '\n') continue;
                                norm += '\n';
                            } else {
                                norm += clip[i];
                            }
                        }
                        auto pasted = splitLines(norm);
                        if (pasted.size() == 1) {
                            lines[cursorRow].insert(cursorCol, pasted[0]);
                            cursorCol += pasted[0].size();
                        } else {
                            std::string tail = lines[cursorRow].substr(cursorCol);
                            lines[cursorRow].erase(cursorCol);
                            lines[cursorRow] += pasted[0];
                            for (size_t pi = 1; pi + 1 < pasted.size(); ++pi) {
                                lines.insert(lines.begin() + cursorRow + pi, pasted[pi]);
                            }
                            size_t lastRow = cursorRow + pasted.size() - 1;
                            lines.insert(lines.begin() + lastRow, pasted.back() + tail);
                            cursorRow = lastRow;
                            cursorCol = pasted.back().size();
                        }
                        renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    }
                    continue;
                }

                if (isCtrl && (wch == 12 || vk == 'L')) {
                    clearScreen();
                    prevRenderedLines = 1;
                    prevCursorRow = 0;
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (vk == VK_TAB) {
                    justRecalled = false;
                    pushUndo();
                    if (isShift) {
                        size_t removeCount = 0;
                        if (!lines[cursorRow].empty() && lines[cursorRow][0] == '\t') {
                            removeCount = 1;
                        } else {
                            while (removeCount < 4 && removeCount < lines[cursorRow].size() && lines[cursorRow][removeCount] == ' ') {
                                removeCount++;
                            }
                        }
                        if (removeCount > 0) {
                            lines[cursorRow].erase(0, removeCount);
                            cursorCol = (cursorCol >= removeCount) ? (cursorCol - removeCount) : 0;
                        }
                    } else {
                        lines[cursorRow].insert(cursorCol, "    ");
                        cursorCol += 4;
                    }
                    renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                    continue;
                }

                if (wch >= 32 && wch != 127) {
                    justRecalled = false;
                    bool isPasteBurst = hasQueuedKeyDown();
                    char utf8Buf[8] = {0};
                    int utf8Bytes = WideCharToMultiByte(CP_UTF8, 0, &wch, 1, utf8Buf, sizeof(utf8Buf), nullptr, nullptr);
                    if (utf8Bytes > 0) {
                        if (!isPasteBurst && wch == '}') {
                            bool allSpacesBefore = true;
                            for (size_t i = 0; i < cursorCol; ++i) {
                                if (lines[cursorRow][i] != ' ') {
                                    allSpacesBefore = false;
                                    break;
                                }
                            }
                            if (allSpacesBefore && cursorCol >= 4) {
                                // Only dedent '}' if current indent is deeper than its matching '{' line
                                int depth = 0;
                                size_t targetIndent = 0;
                                bool foundBrace = false;
                                for (int pr = (int)cursorRow - 1; pr >= 0 && !foundBrace; --pr) {
                                    const std::string& pl = lines[pr];
                                    for (int ci = (int)pl.size() - 1; ci >= 0; --ci) {
                                        if (pl[ci] == '}') depth++;
                                        else if (pl[ci] == '{') {
                                            if (depth == 0) {
                                                size_t ind = 0;
                                                while (ind < pl.size() && pl[ind] == ' ') ind++;
                                                targetIndent = ind;
                                                foundBrace = true;
                                                break;
                                            }
                                            depth--;
                                        }
                                    }
                                }
                                if (foundBrace && cursorCol > targetIndent) {
                                    pushUndo();
                                    size_t del = std::min<size_t>(4, cursorCol - targetIndent);
                                    lines[cursorRow].erase(cursorCol - del, del);
                                    cursorCol -= del;
                                }
                            }
                        }
                        lines[cursorRow].insert(cursorCol, utf8Buf, utf8Bytes);
                        cursorCol += utf8Bytes;

                        // Smart auto-dedent for `else` ONLY when deeper than its matching `if`
                        if (!isPasteBurst && wch == 'e' && cursorCol >= 8) {
                            std::string prefix = lines[cursorRow].substr(0, cursorCol);
                            if (prefix.size() >= 8 && prefix.compare(prefix.size() - 4, 4, "else") == 0) {
                                size_t indentEnd = prefix.size() - 4;
                                bool allSpaces = true;
                                for (size_t i = 0; i < indentEnd; ++i) {
                                    if (prefix[i] != ' ') {
                                        allSpaces = false;
                                        break;
                                    }
                                }
                                if (allSpaces && indentEnd >= 4) {
                                    int depth = 0;
                                    bool foundIf = false;
                                    size_t ifIndent = indentEnd;
                                    for (int pr = (int)cursorRow - 1; pr >= 0; --pr) {
                                        std::string pt = trimCopy(lines[pr]);
                                        if (pt.empty()) continue;
                                        if (pt.find('}') != std::string::npos) depth++;
                                        if (pt.find('{') != std::string::npos && depth > 0) depth--;
                                        if (depth == 0 && pt.rfind("if", 0) == 0 &&
                                            (pt.size() == 2 || pt[2] == ' ' || pt[2] == '\t' || pt[2] == '(')) {
                                            size_t ind = 0;
                                            while (ind < lines[pr].size() && lines[pr][ind] == ' ') ind++;
                                            ifIndent = ind;
                                            foundIf = true;
                                            break;
                                        }
                                    }
                                    if (foundIf && indentEnd > ifIndent) {
                                        pushUndo();
                                        size_t del = std::min<size_t>(4, indentEnd - ifIndent);
                                        lines[cursorRow].erase(0, del);
                                        cursorCol -= del;
                                    }
                                }
                            }
                        }

                        if (!isPasteBurst) {
                            renderBlock(prompt, continuePrompt, lines, cursorRow, cursorCol, prevRenderedLines, prevCursorRow);
                        }
                    }
                    continue;
                }
            }

            SetConsoleMode(m_hInput, oldMode);
            if (shouldExit) break;
            if (!submit) continue;

            std::string fullText = joinLines(lines);
            std::string trimmed = trimCopy(fullText);
            if (trimmed.empty()) continue;

            if (m_history.empty() || m_history.back() != fullText) {
                m_history.push_back(fullText);
            }
            m_historyIndex = (int)m_history.size();

            if (trimmed == "exit" || trimmed == "exit;") break;
            if (trimmed == "clear" || trimmed == "cls") {
                clearScreen();
                continue;
            }
            if (trimmed == "history") {
                for (size_t i = 0; i < m_history.size(); i++) {
                    std::cout << "  [" << (i + 1) << "] " << m_history[i] << std::endl;
                }
                continue;
            }

            if (!callback(fullText + "\n")) break;
        }
        return;
    }
#endif

    // Piped / non-interactive fallback
    std::string inputBuffer;
    m_braceCount = 0;
    m_parenCount = 0;
    m_bracketCount = 0;
    m_inString = false;
    m_inBlockComment = false;
    char stringDelim = '"';

    while (true) {
        std::string p = (inputBuffer.empty()) ? prompt : continuePrompt;
        std::string line = readLine(p);

        // Handle exit
        std::string trimLine = line;
        size_t start = trimLine.find_first_not_of(" \t\r\n");
        if (start != std::string::npos) trimLine = trimLine.substr(start);
        else trimLine.clear();
        size_t end = trimLine.find_last_not_of(" \t\r\n");
        if (end != std::string::npos) trimLine = trimLine.substr(0, end + 1);

        if (inputBuffer.empty() && (trimLine == "exit" || trimLine == "exit;")) break;
        if (inputBuffer.empty() && (trimLine == "clear" || trimLine == "cls")) {
            clearScreen();
            inputBuffer.clear();
            m_braceCount = 0;
            m_parenCount = 0;
            m_bracketCount = 0;
            m_inString = false;
            m_inBlockComment = false;
            continue;
        }
        if (inputBuffer.empty() && trimLine == "history") {
            for (size_t i = 0; i < m_history.size(); i++) {
                std::cout << "  [" << (i + 1) << "] " << m_history[i] << std::endl;
            }
            continue;
        }

        // Track braces, parens, brackets, strings, and comments for multi-line input
        for (size_t i = 0; i < line.size(); ++i) {
            char c = line[i];
            char next = (i + 1 < line.size()) ? line[i + 1] : '\0';

            if (m_inBlockComment) {
                if (c == '*' && next == '/') {
                    m_inBlockComment = false;
                    ++i;
                }
                continue;
            }
            if (m_inString) {
                if (c == '\\') {
                    ++i; // skip escaped char
                } else if (c == stringDelim) {
                    m_inString = false;
                }
                continue;
            }
            if (c == '/' && next == '/') {
                break; // rest of line is comment
            }
            if (c == '/' && next == '*') {
                m_inBlockComment = true;
                ++i;
                continue;
            }
            if (c == '"' || c == '\'') {
                m_inString = true;
                stringDelim = c;
                continue;
            }
            if (c == '{') m_braceCount++;
            else if (c == '}') m_braceCount--;
            else if (c == '(') m_parenCount++;
            else if (c == ')') m_parenCount--;
            else if (c == '[') m_bracketCount++;
            else if (c == ']') m_bracketCount--;
        }
        if (m_braceCount < 0) m_braceCount = 0;
        if (m_parenCount < 0) m_parenCount = 0;
        if (m_bracketCount < 0) m_bracketCount = 0;

        inputBuffer += line + "\n";

        // Execute when all opened braces/parens/brackets are closed and not inside string/block-comment.
        // Blank lines inside an open block are preserved rather than prematurely submitting incomplete code.
        if (m_braceCount == 0 && m_parenCount == 0 && m_bracketCount == 0 &&
            !m_inString && !m_inBlockComment) {
            std::string toExec = inputBuffer;
            size_t s = toExec.find_first_not_of(" \t\r\n");
            if (s != std::string::npos) {
                bool shouldContinue = callback(toExec);
                if (!shouldContinue) break;
            }
            inputBuffer.clear();
            m_braceCount = 0;
            m_parenCount = 0;
            m_bracketCount = 0;
            m_inString = false;
            m_inBlockComment = false;
        }
    }
}

// ============================================================================
// Cursor movement helpers
// ============================================================================
void TzdConsole::moveCursorLeft(int n) {
    if (m_vtEnabled) {
        std::cout << "\033[" << n << "D";
    }
}

void TzdConsole::moveCursorRight(int n) {
    if (m_vtEnabled) {
        std::cout << "\033[" << n << "C";
    }
}

void TzdConsole::moveCursorTo(int col) {
    if (m_vtEnabled) {
        std::cout << "\r";
        if (col > 0) std::cout << "\033[" << col << "C";
    }
}
