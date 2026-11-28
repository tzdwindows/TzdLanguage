#ifndef TZD_DEBUGGER_H
#define TZD_DEBUGGER_H

#include "Generated/TzdInterpreter.h"
#include <string>
#include <vector>
#include <unordered_map>

namespace TzdDebugger {
    extern bool g_DebugActive;
    void startDebugServer(TzdInterpreter* interpreter, const std::string& host, int port);
    void shutdownServer();
    bool hasBreakpointsInFunction(const std::string& file, int startLine, int endLine);
    std::vector<int> getBreakpointsInRange(const std::string& file, int startLine, int endLine);
    void suspendAtGpuBreakpoint(TzdInterpreter* interpreter, const std::string& file, int line,
                                const std::string& gpuFrameName,
                                const std::unordered_map<std::string, TzdValue>& gpuLocals);
    bool isStepping();
    bool hasAnyBreakpoints();
}

#endif
