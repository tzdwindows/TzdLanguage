#include "TzdProgressBar.h"

#include <algorithm>
#include <cstdio>
#include <iomanip>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <io.h>
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace {
const char* const kSpinnerFrames[] = {
    "\xE2\xA0\x8B", // ⠋
    "\xE2\xA0\x99", // ⠙
    "\xE2\xA0\xB9", // ⠹
    "\xE2\xA0\xB8", // ⠸
    "\xE2\xA0\xBC", // ⠼
    "\xE2\xA0\xB4", // ⠴
    "\xE2\xA0\xA6", // ⠦
    "\xE2\xA0\xA7", // ⠧
    "\xE2\xA0\x87", // ⠇
    "\xE2\xA0\x8F"  // ⠏
};
constexpr size_t kSpinnerCount = sizeof(kSpinnerFrames) / sizeof(kSpinnerFrames[0]);

const char* const kSubBlocks[] = {
    " ",
    "\xE2\x96\x8F", // ▏
    "\xE2\x96\x8E", // ▎
    "\xE2\x96\x8D", // ▍
    "\xE2\x96\x8C", // ▌
    "\xE2\x96\x8B", // ▋
    "\xE2\x96\x8A", // ▊
    "\xE2\x96\x89", // ▉
    "\xE2\x96\x88"  // █
};

void writeRawStdout(const std::string& s) {
    if (s.empty()) return;
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &mode)) {
        DWORD written = 0;
        WriteConsoleA(hOut, s.data(), static_cast<DWORD>(s.size()), &written, nullptr);
        return;
    }
#endif
    std::fwrite(s.data(), 1, s.size(), stdout);
    std::fflush(stdout);
}

std::string themeFillAnsi(TzdProgressTheme theme, double posRatio) {
    switch (theme) {
    case TzdProgressTheme::Cyan:
        return (posRatio < 0.5) ? "\033[38;5;39m" : "\033[38;5;44m";
    case TzdProgressTheme::Emerald:
        return (posRatio < 0.5) ? "\033[38;5;36m" : "\033[38;5;48m";
    case TzdProgressTheme::Sunset:
        return (posRatio < 0.35) ? "\033[38;5;203m" : (posRatio < 0.7 ? "\033[38;5;209m" : "\033[38;5;220m");
    case TzdProgressTheme::Neon:
        return (posRatio < 0.5) ? "\033[38;5;135m" : "\033[38;5;51m";
    case TzdProgressTheme::Mono:
    default:
        return "\033[97m";
    }
}
} // namespace

TzdProgressBar::TzdProgressBar(size_t total,
                               const std::string& title,
                               size_t barWidth,
                               const std::string& theme)
    : m_total(total),
      m_barWidth(barWidth < 8 ? 8 : barWidth),
      m_title(title),
      m_theme(parseTheme(theme)),
      m_startTime(std::chrono::steady_clock::now()),
      m_lastRenderTime(m_startTime - std::chrono::milliseconds(100)) {
    initTerminal();
}

TzdProgressBar::~TzdProgressBar() {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_hasRendered && !m_finished && m_vtEnabled) {
        writeRawStdout("\033[?25h\n");
    }
}

void TzdProgressBar::initTerminal() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleMode(hOut, &mode)) {
        m_isTty = true;
        if (!(mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
            GetConsoleMode(hOut, &mode);
        }
        m_vtEnabled = (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
    } else {
        m_isTty = (_isatty(_fileno(stdout)) != 0);
        m_vtEnabled = m_isTty;
    }
#else
    m_isTty = (isatty(STDOUT_FILENO) != 0);
    m_vtEnabled = m_isTty;
#endif
}

size_t TzdProgressBar::getTerminalColumns() const {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &csbi)) {
        int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        if (cols > 20) return static_cast<size_t>(cols);
    }
#else
    struct winsize ws {};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0 && ws.ws_col > 20) {
        return static_cast<size_t>(ws.ws_col);
    }
#endif
    return 100;
}

TzdProgressTheme TzdProgressBar::parseTheme(const std::string& name) {
    if (name == "emerald" || name == "green") return TzdProgressTheme::Emerald;
    if (name == "sunset" || name == "warm") return TzdProgressTheme::Sunset;
    if (name == "neon" || name == "purple") return TzdProgressTheme::Neon;
    if (name == "mono" || name == "plain") return TzdProgressTheme::Mono;
    return TzdProgressTheme::Cyan;
}

std::string TzdProgressBar::formatDuration(double seconds) {
    if (seconds < 0.0) seconds = 0.0;
    std::ostringstream oss;
    if (seconds < 60.0) {
        oss << std::fixed << std::setprecision(1) << seconds << "s";
    } else {
        int totalSec = static_cast<int>(seconds + 0.5);
        int mins = totalSec / 60;
        int secs = totalSec % 60;
        oss << mins << "m" << std::setw(2) << std::setfill('0') << secs << "s";
    }
    return oss.str();
}

std::string TzdProgressBar::truncateUtf8(const std::string& s, size_t maxCols) {
    if (maxCols == 0) return "";
    size_t cols = 0;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        size_t charBytes = 1;
        size_t charCols = 1;
        if ((c & 0x80) == 0) {
            charBytes = 1;
            charCols = 1;
        } else if ((c & 0xE0) == 0xC0) {
            charBytes = 2;
            charCols = 1;
        } else if ((c & 0xF0) == 0xE0) {
            charBytes = 3;
            charCols = 2;
        } else if ((c & 0xF8) == 0xF0) {
            charBytes = 4;
            charCols = 2;
        }
        if (i + charBytes > s.size()) break;
        if (cols + charCols > maxCols) break;
        cols += charCols;
        i += charBytes;
    }
    return s.substr(0, i);
}

void TzdProgressBar::setTotal(size_t total) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_total = total;
}

void TzdProgressBar::setTitle(const std::string& title) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_title = title;
}

void TzdProgressBar::setTheme(const std::string& theme) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_theme = parseTheme(theme);
}

void TzdProgressBar::setBarWidth(size_t width) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_barWidth = (width < 8) ? 8 : width;
}

void TzdProgressBar::setShowRate(bool show) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_showRate = show;
}

void TzdProgressBar::setShowEta(bool show) {
    std::lock_guard<std::mutex> lk(m_mutex);
    m_showEta = show;
}

void TzdProgressBar::update(size_t current, const std::string& label) {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_finished) return;
    m_current = (m_total > 0 && current > m_total) ? m_total : current;
    if (!label.empty()) m_label = label;
    ++m_spinnerIdx;

    auto now = std::chrono::steady_clock::now();
    if (!m_isTty && m_current < m_total &&
        std::chrono::duration_cast<std::chrono::milliseconds>(now - m_lastRenderTime).count() < 150) {
        return;
    }
    m_lastRenderTime = now;
    render(State::Running);
}

void TzdProgressBar::tick(size_t step, const std::string& label) {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_finished) return;
    m_current += step;
    if (m_total > 0 && m_current > m_total) m_current = m_total;
    if (!label.empty()) m_label = label;
    ++m_spinnerIdx;
    m_lastRenderTime = std::chrono::steady_clock::now();
    render(State::Running);
}

void TzdProgressBar::finish(const std::string& message) {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_finished) return;
    if (m_total > 0) m_current = m_total;
    m_finished = true;
    render(State::Success, message);
}

void TzdProgressBar::fail(const std::string& message) {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_finished) return;
    m_finished = true;
    render(State::Failed, message);
}

void TzdProgressBar::clear() {
    std::lock_guard<std::mutex> lk(m_mutex);
    if (m_vtEnabled) {
        writeRawStdout("\r\033[K\033[?25h");
    } else if (m_isTty) {
        writeRawStdout("\r");
    }
}

void TzdProgressBar::render(State state, const std::string& overrideMsg) {
    auto now = std::chrono::steady_clock::now();
    double elapsed = std::chrono::duration<double>(now - m_startTime).count();
    double ratio = (m_total > 0)
                       ? std::clamp(static_cast<double>(m_current) / static_cast<double>(m_total), 0.0, 1.0)
                       : 0.0;

    std::ostringstream out;
    if (m_vtEnabled) {
        out << "\033[?25l\r";
    } else {
        out << "\r";
    }

    // Status icon / spinner
    if (m_vtEnabled) {
        if (state == State::Success) {
            out << "  \033[92m\xE2\x9C\x94\033[0m "; // ✔
        } else if (state == State::Failed) {
            out << "  \033[91m\xE2\x9C\x98\033[0m "; // ✘
        } else {
            out << "  \033[96m" << kSpinnerFrames[m_spinnerIdx % kSpinnerCount] << "\033[0m ";
        }
    } else {
        if (state == State::Success) out << "  [OK] ";
        else if (state == State::Failed) out << "  [ERR] ";
        else out << "  [*] ";
    }

    // Title
    if (!m_title.empty()) {
        if (m_vtEnabled) out << "\033[1;97m" << m_title << "\033[0m ";
        else out << m_title << " ";
    }

    // Progress bar
    if (m_total > 0) {
        double exactUnits = ratio * static_cast<double>(m_barWidth);
        size_t fullCells = static_cast<size_t>(exactUnits);
        size_t fracIdx = static_cast<size_t>((exactUnits - static_cast<double>(fullCells)) * 8.0 + 0.5);
        if (fracIdx >= 8) {
            if (fullCells < m_barWidth) {
                ++fullCells;
                fracIdx = 0;
            } else {
                fracIdx = 0;
            }
        }

        if (m_vtEnabled) {
            for (size_t c = 0; c < m_barWidth; ++c) {
                double posRatio = static_cast<double>(c) / static_cast<double>(m_barWidth);
                if (c < fullCells) {
                    if (state == State::Success) out << "\033[38;5;48m";
                    else if (state == State::Failed) out << "\033[91m";
                    else out << themeFillAnsi(m_theme, posRatio);
                    out << "\xE2\x96\x88"; // █
                } else if (c == fullCells && fracIdx > 0 && state == State::Running) {
                    out << themeFillAnsi(m_theme, posRatio) << kSubBlocks[fracIdx];
                } else {
                    out << "\033[38;5;238m\xE2\x96\x91"; // ░
                }
            }
            out << "\033[0m ";
        } else {
            out << "[";
            for (size_t c = 0; c < m_barWidth; ++c) {
                out << (c < fullCells ? '#' : '-');
            }
            out << "] ";
        }

        // Percentage + count
        int pct = static_cast<int>(ratio * 100.0 + 0.5);
        if (m_vtEnabled) out << "\033[96m";
        out << std::setw(3) << pct << "%";
        if (m_vtEnabled) out << "\033[0m ";
        else out << " ";

        if (m_vtEnabled) out << "\033[90m(" << m_current << "/" << m_total << ")\033[0m";
        else out << "(" << m_current << "/" << m_total << ")";
    } else {
        if (m_vtEnabled) out << "\033[90m(" << m_current << ")\033[0m";
        else out << "(" << m_current << ")";
    }

    // Timing / Rate / ETA
    if (m_vtEnabled) out << " \033[90m" << formatDuration(elapsed);
    else out << " " << formatDuration(elapsed);

    if (m_showRate && elapsed > 0.05 && m_current > 0) {
        double rate = static_cast<double>(m_current) / elapsed;
        out << " \xC2\xB7 " << std::fixed << std::setprecision(1) << rate << "/s";
    }
    if (m_showEta && state == State::Running && m_total > 0 && m_current > 0 && m_current < m_total && elapsed > 0.05) {
        double eta = elapsed * (static_cast<double>(m_total - m_current) / static_cast<double>(m_current));
        out << " \xC2\xB7 ETA " << formatDuration(eta);
    }
    if (m_vtEnabled) out << "\033[0m";

    // Label / Final message (clamped so it never wraps the terminal line)
    const std::string& tailText = !overrideMsg.empty() ? overrideMsg : m_label;
    if (!tailText.empty()) {
        size_t termCols = getTerminalColumns();
        size_t usedApprox = 26 + m_title.size() + m_barWidth;
        size_t avail = (termCols > usedApprox + 4) ? (termCols - usedApprox - 4) : 16;
        std::string clipped = truncateUtf8(tailText, avail);
        if (m_vtEnabled) {
            out << " \033[37m" << clipped << "\033[0m";
        } else {
            out << " " << clipped;
        }
    }

    if (m_vtEnabled) {
        out << "\033[K";
        if (state != State::Running) {
            out << "\033[?25h\n";
        }
    } else {
        if (state != State::Running) {
            out << "\n";
        }
    }

    writeRawStdout(out.str());
    m_hasRendered = true;
}

namespace tzd_progress {
namespace {
std::mutex g_regMutex;
int64_t g_nextId = 1;
std::unordered_map<int64_t, std::shared_ptr<TzdProgressBar>> g_bars;

std::shared_ptr<TzdProgressBar> findBar(int64_t id) {
    std::lock_guard<std::mutex> lk(g_regMutex);
    auto it = g_bars.find(id);
    return (it != g_bars.end()) ? it->second : nullptr;
}
} // namespace

int64_t create(size_t total, const std::string& title, size_t width, const std::string& theme) {
    auto bar = std::make_shared<TzdProgressBar>(total, title, width, theme);
    std::lock_guard<std::mutex> lk(g_regMutex);
    int64_t id = g_nextId++;
    g_bars[id] = std::move(bar);
    return id;
}

void update(int64_t id, size_t current, const std::string& label) {
    if (auto bar = findBar(id)) bar->update(current, label);
}

void tick(int64_t id, size_t step, const std::string& label) {
    if (auto bar = findBar(id)) bar->tick(step, label);
}

void setTheme(int64_t id, const std::string& theme) {
    if (auto bar = findBar(id)) bar->setTheme(theme);
}

void finish(int64_t id, const std::string& message) {
    std::shared_ptr<TzdProgressBar> bar;
    {
        std::lock_guard<std::mutex> lk(g_regMutex);
        auto it = g_bars.find(id);
        if (it != g_bars.end()) {
            bar = it->second;
            g_bars.erase(it);
        }
    }
    if (bar) bar->finish(message);
}

void fail(int64_t id, const std::string& message) {
    std::shared_ptr<TzdProgressBar> bar;
    {
        std::lock_guard<std::mutex> lk(g_regMutex);
        auto it = g_bars.find(id);
        if (it != g_bars.end()) {
            bar = it->second;
            g_bars.erase(it);
        }
    }
    if (bar) bar->fail(message);
}
} // namespace tzd_progress
