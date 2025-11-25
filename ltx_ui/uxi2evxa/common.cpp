#include <time.h>
#include "common.h"

#include "ProgramSessionImpl.h"
#include "evxa/MutexSupport.hxx"
#include "./ProgramEvents.h"
#include "uii/rt/ProgramEventsPublisherImpl.h"

using namespace std;
using namespace LTXC;

std::string const BRIDGE_CLIENT_NAME("Uxi2EvxaBridgeClient");

//-----------------------------------------------------------------------------
//
// Throws a runtime_error if the EVXA status is not ok.
//
//-----------------------------------------------------------------------------

void throwIfStatusNotOk(ProgramControl* programControl)
{
    EvxaMutex mutexLock(evxaMutex);

    if (programControl->getStatus() != EVXAStatus::OK)
        throw runtime_error(programControl->getStatusBuffer());
}


//-----------------------------------------------------------------------------
//
// Throws a runtime_error if the EVXA status is not ok.
//
//-----------------------------------------------------------------------------

void throwIfStatusNotOk(TestheadConnection* testheadConnection)
{
    EvxaMutex mutexLock(evxaMutex);

    if (testheadConnection->getStatus() != EVXAStatus::OK)
        throw runtime_error(testheadConnection->getStatusBuffer());
}


//-----------------------------------------------------------------------------
//
// Convert from UXI type to EVXA type.
//
//-----------------------------------------------------------------------------

EVX_Filter convertUxiToEvxa(LTXC::Uxi::DatalogFilter filter)
{
    EVX_Filter evxaFilter = EVX_FilterOff;

    // We do not want a default case in this switch statement so that we will
    // explictly get compile errors if new enums have been added.

    switch (filter)
    {
    case LTXC::Uxi::DatalogFilter::On:
        evxaFilter = EVX_FilterOn;
        break;
    case LTXC::Uxi::DatalogFilter::Off:
        evxaFilter = EVX_FilterOff;
        break;
    case LTXC::Uxi::DatalogFilter::Fail:
        evxaFilter = EVX_FilterFail;
        break;
    case LTXC::Uxi::DatalogFilter::Trigger:
        evxaFilter = EVX_FilterTrigger;
        break;
    case LTXC::Uxi::DatalogFilter::FailFunWave:
        evxaFilter = EVX_FilterFailFunWave;
        break;
    case LTXC::Uxi::DatalogFilter::FailFunPat:
        evxaFilter = EVX_FilterFailFunPat;
        break;
    case LTXC::Uxi::DatalogFilter::Clear:
#if UNISON_RELEASE >= 420
        evxaFilter = EVX_FilterClear;
#else
        throw runtime_error("Unsupported filter value");
#endif
        break;
    }

    return evxaFilter;
}


//-----------------------------------------------------------------------------
//
// Convert from UXI type to EVXA type.
//
//-----------------------------------------------------------------------------

LTXC::Uxi::DatalogFilter convertEvxaToUxi(EVX_Filter filter)
{
    LTXC::Uxi::DatalogFilter uxiFilter = LTXC::Uxi::DatalogFilter::Off;

    // We do not want a default case in this switch statement so that we will
    // explictly get compile errors if new enums have been added.

    switch (filter)
    {
    case EVX_FilterOn:
        uxiFilter = LTXC::Uxi::DatalogFilter::On;
        break;
    case EVX_FilterOff:
        uxiFilter = LTXC::Uxi::DatalogFilter::Off;
        break;
    case EVX_FilterFail:
        uxiFilter = LTXC::Uxi::DatalogFilter::Fail;
        break;
    case EVX_FilterTrigger:
        uxiFilter = LTXC::Uxi::DatalogFilter::Trigger;
        break;
    case EVX_FilterFailFunWave:
        uxiFilter = LTXC::Uxi::DatalogFilter::FailFunWave;
        break;
    case EVX_FilterFailFunPat:
        uxiFilter = LTXC::Uxi::DatalogFilter::FailFunPat;
        break;
#if UNISON_RELEASE >= 420
    case EVX_FilterClear:
        uxiFilter = LTXC::Uxi::DatalogFilter::Clear;
        break;
#endif
    }

    return uxiFilter;
}


//-----------------------------------------------------------------------------
//
// Constructs a valid std::string even if the input is a null pointer
//
//-----------------------------------------------------------------------------

string safeString(const char* str)
{
    return str ? str : "";
};

// Timestamp support

LTXC::Uxi::TimestampData createTimestampData()
{
    struct timespec tv;
    clock_gettime(CLOCK_REALTIME, &tv);
    return {tv.tv_sec, tv.tv_nsec};
}

static std::unique_ptr<UbiManager> ubiManagerPtr;

void connectToUbi(const std::string& testerName)
{
    ubiManagerPtr = unique_ptr<UbiManager>(new UbiManager(testerName));
}


UbiManager& ubiManager()
{
    return *ubiManagerPtr;
}
