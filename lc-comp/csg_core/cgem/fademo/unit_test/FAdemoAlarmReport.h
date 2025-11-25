#include "NoteAlarmReport.h"
#include <mutex>
#include <chrono>
#include <condition_variable>

// Notifies wxWidgets application about alarm report (S5F1) receiving
class FAdemoAlarmReport : public NoteAlarmReport {
public:
    FAdemoAlarmReport();
    virtual ~FAdemoAlarmReport();
    virtual void notify(int iHandle, bool bIsSet, SECS_ALCD ALCD, SECS_ALID ALID, std::string ALTX);
    bool waitFor(const std::string &expectedALTX, int timeout = 5);

private:
    std::string lastReceivedALTX;
    std::mutex mtx;
    std::condition_variable condVar;
};
