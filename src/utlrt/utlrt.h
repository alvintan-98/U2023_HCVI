#include <atomic>

class UtlrtSignals
{
public:
    static void installSignalHandler();
    static int receivedSignal();
    static void setReceivedSignal(int signum);
    static void exitMainLoop();
    static void setDuringProgramLoad(bool duringProgramLoad);
    static bool duringProgramLoad();

private:
    UtlrtSignals() {};
    static std::atomic<int> m_receivedSignal;
    static std::atomic<bool> m_duringProgramLoad;
};
