#include "NoteEventReport.h"
#include <mutex>
#include <chrono>
#include <condition_variable>

// to notify host about event reports (S6F11 or S6F13) receiving
class FAdemoEventReport : public NoteEventReport {
public:
    FAdemoEventReport();
    virtual ~FAdemoEventReport();
    virtual void notify(int iHandle, bool bIsAnnotated, SECS_U4 CEID, SECS_U4 DATAID, CDataItem& rpt);
    bool waitFor(SECS_U4 expectedCEID, int timeout = 5);

private:
    SECS_U4 lastReceivedCEID;
    std::mutex mtx;
    std::condition_variable condVar;
};

