#include "FAdemoAlarmReport.h"
#include <iostream>
#include <string>

FAdemoAlarmReport::FAdemoAlarmReport()
{
}

FAdemoAlarmReport::~FAdemoAlarmReport()
{
}


void FAdemoAlarmReport::notify(int iHandle, bool bIsSet, SECS_ALCD ALCD, SECS_ALID ALID, std::string ALTX)
{
    std::unique_lock<std::mutex> lock(mtx);
    lastReceivedALTX = ALTX;
    condVar.notify_all();
}

bool FAdemoAlarmReport::waitFor(const std::string &expectedALTX, int timeout)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::unique_lock<std::mutex> lock(mtx);

    if (expectedALTX == lastReceivedALTX) {
        return true;
    }

    int remainingTime = timeout;
    while (remainingTime > 0) {
        remainingTime = timeout - (std::chrono::duration_cast<std::chrono::seconds>(std::chrono::high_resolution_clock::now() - start).count());
        if (remainingTime < 0) {
            break;
        }
        condVar.wait_for(lock, std::chrono::seconds(1));
        if (expectedALTX == lastReceivedALTX) {
            return true;
        }
    }

    return false;
}
