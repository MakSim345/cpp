// TDiff - time difference utility for batch files / shell scripts.
//
// First run stores the current time in a file; second run prints how long
// passed since the first run and removes the file.
//
// Uses std::chrono::steady_clock: it never jumps (unlike the wall clock) and on
// both Windows (QueryPerformanceCounter) and Linux (CLOCK_MONOTONIC) it counts
// from system boot, so values written by one process are valid in the next.

#include "gen.h"

namespace
{
using Clock = std::chrono::steady_clock;
using namespace std::chrono;

const char* const kStampFile = "_txapl.log";

void PrintIntroduction()
{
    std::cout <<
        "  +-----------------------------------------------------------+\n"
        "  | This is a time difference utility for batch files.        |\n"
        "  | Usage: no arguments needed. First run will remember the   |\n"
        "  | current time. Second run will show you how long time      |\n"
        "  | passed since first run.                                   |\n"
        "  |                                                           |\n"
        "  |                   YS (c) 2007-2026                        |\n"
        "  +-----------------------------------------------------------+\n";
}

// "850 ms", "12.345 sec", "1:02:03.456 (h:mm:ss.ms)"
std::string FormatDuration(nanoseconds elapsed)
{
    const auto ms = duration_cast<milliseconds>(elapsed).count();
    char buf[64];

    if (ms < 1000)
    {
        std::snprintf(buf, sizeof(buf), "%lld ms", static_cast<long long>(ms));
    }
    else if (ms < 60 * 1000)
    {
        std::snprintf(buf, sizeof(buf), "%.3f sec", ms / 1000.0);
    }
    else
    {
        const auto h = duration_cast<hours>(elapsed);
        const auto m = duration_cast<minutes>(elapsed - h);
        const auto s = duration_cast<seconds>(elapsed - h - m);
        std::snprintf(buf, sizeof(buf), "%lld:%02lld:%02lld.%03lld (h:mm:ss.ms)",
                      static_cast<long long>(h.count()),
                      static_cast<long long>(m.count()),
                      static_cast<long long>(s.count()),
                      static_cast<long long>(ms % 1000));
    }
    return buf;
}
} // namespace

int main(int argc, char* argv[])
{
    if (argc > 1)
    {
        const std::string arg = argv[1];
        if (arg == "/?" || arg == "-?" || arg == "-h" || arg == "--help" || arg == "help")
        {
            PrintIntroduction();
            return 0;
        }
    }

    const auto now = Clock::now().time_since_epoch();

    std::ifstream inTmpTimestampFile(kStampFile);
    if (inTmpTimestampFile)
    {
        // Second run: read the stored time, print the difference, remove the file.
        long long startNs = 0;
        inTmpTimestampFile >> startNs;
        inTmpTimestampFile.close();
        std::remove(kStampFile);

        const auto elapsed = duration_cast<nanoseconds>(now) - nanoseconds(startNs);
        if (elapsed.count() < 0)
        {
            // steady_clock restarts on reboot - the stored value is meaningless.
            std::cerr << "Invalid start time in " << kStampFile << " (system rebooted?)\n";
            return 1;
        }

        std::cout << "Operation took " << FormatDuration(elapsed) << ".\n";
        return 0;
    }

    // First run: remember the current time.
    std::ofstream outTmpTimestampFile(kStampFile);
    outTmpTimestampFile << duration_cast<nanoseconds>(now).count() << '\n';
    if (!outTmpTimestampFile)
    {
        std::cerr << "Error during save to file " << kStampFile << '\n';
        return 1;
    }
    return 0;
}
