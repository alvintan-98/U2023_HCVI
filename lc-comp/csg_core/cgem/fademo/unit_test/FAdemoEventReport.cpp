#include "FAdemoEventReport.h"
#include <iostream>
#include <string>

FAdemoEventReport::FAdemoEventReport()
{
}

FAdemoEventReport::~FAdemoEventReport()
{
}

void FAdemoEventReport::notify(int iHandle, bool bIsAnnotated, SECS_U4 CEID, SECS_U4 DATAID, CDataItem& rpt)
{
    std::unique_lock<std::mutex> lock(mtx);
    lastReceivedCEID = CEID;
    condVar.notify_all();
}

bool FAdemoEventReport::waitFor(SECS_U4 expectedCEID, int timeout)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::unique_lock<std::mutex> lock(mtx);

    if (expectedCEID == lastReceivedCEID) {
        return true;
    }

    int remainingTime = timeout;
    while (remainingTime > 0) {
        remainingTime = timeout - (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - start).count());
        if (remainingTime < 0) {
            break;
        }
        condVar.wait_for(lock, std::chrono::seconds(1));
        if (expectedCEID == lastReceivedCEID) {
            return true;
        }
    }

    return false;
}
