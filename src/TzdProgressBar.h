#pragma once

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <string>
#include <unordered_map>

enum class TzdProgressTheme {
    Cyan,
    Emerald,
    Sunset,
    Neon,
    Mono
};

class TzdProgressBar {
public:
    explicit TzdProgressBar(size_t total = 100,
                            const std::string& title = "",
                            size_t barWidth = 32,
                            const std::string& theme = "cyan");
    ~TzdProgressBar();

    void setTotal(size_t total);
    void setTitle(const std::string& title);
    void setTheme(const std::string& theme);
    void setBarWidth(size_t width);
    void setShowRate(bool show);
    void setShowEta(bool show);

    void update(size_t current, const std::string& label = "");
    void tick(size_t step = 1, const std::string& label = "");
    void finish(const std::string& message = "");
    void fail(const std::string& message = "");
    void clear();

    size_t current() const { return m_current; }
    size_t total() const { return m_total; }
    bool isFinished() const { return m_finished; }

private:
    enum class State { Running, Success, Failed };

    void initTerminal();
    size_t getTerminalColumns() const;
    void render(State state, const std::string& overrideMsg = "");
    static TzdProgressTheme parseTheme(const std::string& name);
    static std::string formatDuration(double seconds);
    static std::string truncateUtf8(const std::string& s, size_t maxCols);

    size_t m_total = 100;
    size_t m_current = 0;
    size_t m_barWidth = 32;
    size_t m_spinnerIdx = 0;
    std::string m_title;
    std::string m_label;
    TzdProgressTheme m_theme = TzdProgressTheme::Cyan;
    bool m_showRate = true;
    bool m_showEta = true;
    bool m_vtEnabled = false;
    bool m_isTty = false;
    bool m_finished = false;
    bool m_hasRendered = false;
    std::chrono::steady_clock::time_point m_startTime;
    std::chrono::steady_clock::time_point m_lastRenderTime;
    mutable std::mutex m_mutex;
};

namespace tzd_progress {
int64_t create(size_t total, const std::string& title, size_t width = 32, const std::string& theme = "cyan");
void update(int64_t id, size_t current, const std::string& label = "");
void tick(int64_t id, size_t step = 1, const std::string& label = "");
void setTheme(int64_t id, const std::string& theme);
void finish(int64_t id, const std::string& message = "");
void fail(int64_t id, const std::string& message = "");
} // namespace tzd_progress
