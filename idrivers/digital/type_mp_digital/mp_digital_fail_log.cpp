// ***************************************************************************** 
// mp_digital_fail_log.cpp
// This is the physical driver for the ModifyVectors syntax of the MPT (Tornado) digital type. 
// ***************************************************************************** 

#include "mp_digital.h"
#include "dev/UTLDigitalSupport.h"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "support_lib/mp_digital/burst_support/MP_PatternExec.h"

#include "UTL_CosmosExceptions.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"

#include "UTLTempPgidCache.h"

#include <algorithm>
#include <set>
#include "dev/UTLPatSetupSupport.h"  // for UTLWFCompilerSupport
#include "UnisonDriver.h"


static UTL_PROPERTY_MANAGER *pMan = NULL;

using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 
// MP_CF_EXEC Property
// ***************************************************************************** 

class MP_CF_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    MP_CF_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_CF_EXEC,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_WRITE |
                                                    UTL_PROPERTY_WITHOUT_VALIDATE |
                                                    UTL_PROPERTY_WITHOUT_CACHE))
    {
        _debugPrint = (getenv("DataCaptureDebug") != NULL);
    }
    
    void Read(UTL_GENERIC_STRUCT & value);

private:
    void setupForCapture(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails);
    void collectResults(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails);

    static bool _debugPrint;
};

bool MP_CF_EXEC::_debugPrint = false;

namespace {
    const unsigned int MP_LogMaxFails = (0xffffffff / 20) * 8;     // 4G 32-bit words in SODIMM, but uses 20 words per 8 vector group
    const unsigned int captStartAddr = 0;                          // always start capture at address 0
}

static bool calculateMaxFails(int phase, unsigned int totalMaxFails, unsigned int &setupMaxFails, unsigned int &captureMaxFails)
{
    bool done = false;
    setupMaxFails = (totalMaxFails > MP_LogMaxFails) ? MP_LogMaxFails : totalMaxFails;
    if (phase > 0) {
        captureMaxFails = totalMaxFails;
        if (totalMaxFails > MP_LogMaxFails) {
            // There is probably a more efficient way of computing how many more fails we need for passes greater than 1. But
            // the totalMaxFails field is an unsigned 32 bit integer. So we have to be careful with the math.
            int64_t remc = totalMaxFails;
            remc -= (MP_LogMaxFails * phase);
            if (remc <= 0)
                captureMaxFails = MP_LogMaxFails + remc;
            else
                captureMaxFails = MP_LogMaxFails;
            int64_t rems = totalMaxFails;
            rems -= (MP_LogMaxFails * (phase + 1));             // setup is for the next phase
            if (rems <= 0) {            // Done
                done = true;
                setupMaxFails = MP_LogMaxFails + rems;
            }
        }
        else {                          // Done
            setupMaxFails = 0;
            done = true;
        }
    }
    return done;
}

static bool GetCarePins(const UTL_DTCaptureFailsStruct& Data, int slice_index, utl_IPinML &careiPins, PinML &testCarePins)
{
    // in this context, test care pins is the intersection of user pins, and slice pins
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    if(!setup.Valid()) return false;
    int patSetupId = setup.GetIdentifier();
    UTLWFCompilerSupport wfcomp(patSetupId);
    if (wfcomp.Valid() == false)
        return false; // Should never happen

    std::set<int> userPinsSet;
    for (PinMLIter userPinsIter = Data.UserPins.Begin(); !userPinsIter.End(); ++userPinsIter)
        userPinsSet.insert (UTL_GetPgidFromPinM(*userPinsIter));

    std::set<int> wfCompSlicePinsSet;
    for (PinMLIter wfCompSlicePinsIter = wfcomp.GetPins(Data.Slice[slice_index]).Begin(); !wfCompSlicePinsIter.End(); ++wfCompSlicePinsIter)
        wfCompSlicePinsSet.insert (UTL_GetPgidFromPinM(*wfCompSlicePinsIter));
        
    int setSize = std::max (userPinsSet.size(), wfCompSlicePinsSet.size());
    std::vector<int> carePinsVector (setSize);
    std::vector<int>::iterator it = std::set_intersection (userPinsSet.begin(), userPinsSet.end(), wfCompSlicePinsSet.begin(), wfCompSlicePinsSet.end(), carePinsVector.begin());
    carePinsVector.resize (it - carePinsVector.begin());
    
    testCarePins = UTL_GetPinMLFromPgid (UTLTempPgidCache::GetInstance()->GetPgid(carePinsVector));
    careiPins = UTL_GetInternalPinML(testCarePins);
    careiPins.SetFilter(MP_DIGITAL_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter careiPinIter = careiPins.Begin(NO_SITES);
    if (careiPinIter.End())
        return false; // there are no pins of interest
    return true;
}

void MP_CF_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTCaptureFailsStruct& Data = (UTL_DTCaptureFailsStruct &)value;
    std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = Data.GetResultStructMap();
    UTL_DTCaptureFailsResStruct &res = resmap[MP_DIGITAL_DRIVER::GetDriver()];
    if (res.Done == false) {            // if Done we NOP
        int nslices = Data.ValidSlice.size();

        res.HasError = true;
        try {
            unsigned int setupMaxFails, captureMaxFails;
            res.Done = calculateMaxFails(Data.Phase, Data.MaxFails, setupMaxFails, captureMaxFails);    
                                        // if the Phase is 0 we save and setup the tester, if the phase is < 0 we restore
            if (Data.Phase > 0) {       // everything else we collect results and then setup the next execution
                // retrieve DCM captured cycles into the return structure
                if (res.Fails == NULL) {
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_CF_EXEC::Read(): NULL Fails structure passed to MP CaptureFails driver.");
                    return;
                }
                (*res.Fails).clear();
                (*res.Fails).resize(nslices);
                for (int si = 0; si < nslices; si++) {
                    if (Data.ValidSlice[si])
                        collectResults(Data, res, si, captureMaxFails);
                }
            }
            if (res.Done == false) {
                for (int si = 0; si < nslices; si++) {
                    setupForCapture(Data, res, si, setupMaxFails); // setup for next execution
                }
            }
            res.HasError = false;
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    }
}

void MP_CF_EXEC::collectResults(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    utl_IPinML careiPins;
    PinML testCarePins;
    if (!GetCarePins(Data, slice_index, careiPins, testCarePins))
    {
        res.TotalCycles[slice_index] = 0;
        (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1);
        return;
    }

    unsigned nPins = res.Pins.GetNumPins();

    if (_debugPrint) printf("collectResults Phase %d, NumPins = %d, Maximum fails to capture = %d\n", Data.Phase, nPins, maxFails);

    // Read captured fails for a slice from hardware capture memory.  Merges failing cycles across multiple boards.
    MP_FailCaptureData failData;
    failData.retrieveCaptureData(testCarePins, captStartAddr, maxFails);

    // get number of executed cycles by reading the first segment of the current digital slice
    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    const Core::Resource myRsrcs(careiPins.GetFilteredTesterBusResource());
    if (_debugPrint) std::cout << "collectResults myRsrcs " << myRsrcs << std::endl;

    Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    int totalCyclcecount(MP_PatSeqHwAccess().getTotalCycleCount(reg));
    res.TotalCycles[slice_index] = totalCyclcecount > maxFails ? maxFails : totalCyclcecount;

    (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1);

    // load the fail data into the return structure (by site)
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        SITE site = *siteItr;

        std::vector<unsigned int> cycleVec;
        unsigned failCount = failData.getNumCapturedCycles(site, cycleVec);
        if (failCount == 0) {
            if (_debugPrint) printf("Site %d: passed\n", site);
            continue;
        }

        if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
        (*res.Fails)[slice_index][site].resize(failCount);

        // The Data element of the returned result is an array of UTL_DigitalFailRecord per
        // slice and site Each UTL_DigitalFailRecord contains a fail cycle and an array of 
        // bits, one for each possible user Pin. If the pin fails on that cycle, the bit 
        // should be set to 1. For pass the bit should be set to 0 (default).

        // get the user pin resources for use later
        std::vector<Core::Resource> userResources(nPins);
        int pinIdx = 0;
        for (utl_IPinMLIter piter = res.Pins.Begin(site); !piter.End(); piter++)
            userResources[(*piter).GetPinIndex()] = Core::Resource((*piter).GetTesterBusResourceItem());

        for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {

            unsigned vectorAddr;
            unsigned failCycle(cycleVec[cycIdx]);
            Core::Resource failingRsrcs;
            if (failData.getNextFailCycleData(failCycle, vectorAddr, failingRsrcs) == false) {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Internal error in MP_CF_EXEC::collectResults(): Attempt to access beyond end of capture data.");
                break;
            }

            UTL_DigitalFailRecord &rec = (*res.Fails)[slice_index][site][cycIdx];
            rec.SetFail(failCycle, nPins);

            unsigned int nFails = failingRsrcs.getNumResourceItems();

            if (_debugPrint) printf("  Cycle %d, Captured Failing Pins:", failCycle);

            int prntIdx = 0;
            for (pinIdx = 0; pinIdx < nPins; pinIdx++) {
                for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                    if (userResources[pinIdx] == *itemItr) {
                        rec.SetPinFail(pinIdx);
                        if (_debugPrint) {
                            StringS signalName = Data.UserPins[pinIdx].GetName();
                            printf(((prntIdx++ % 16) == 0 ? "\n    %s" : ", %s"), (const char *) signalName);
                        }
                        break;
                    }
                }
            }
            if (_debugPrint) printf("\n");
        }
    }
}

// This method will setup the tester for:
//    1st Execution:    Phase = 0
//    nth Execution:    Phase > 0
//    Restore:          Phase < 0
void MP_CF_EXEC::setupForCapture(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    utl_IPinML careiPins;
    PinML testCarePins;
    if (!GetCarePins(Data, slice_index, careiPins, testCarePins))
        return;

    MP_PatCaptHwAccess captAccess;
    if (_debugPrint) printf("setupForCapture Phase %d, Maximum fails to setup capture = %d\n", Data.Phase, maxFails);

    Core::Register &reg(Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());
    const Core::Resource myRsrcs(careiPins.GetFilteredTesterBusResource());

    if (_debugPrint) std::cout << "setupForCapture myRsrcs " << myRsrcs << std::endl;

    if (Data.Phase < 0) {               // indicates restore if necessary
    }
    else if (Data.Phase == 0) {

        unsigned startCycle = (slice_index < res.StartCycle.size()) ? res.StartCycle[slice_index] : 0;
        if (startCycle < 1 )
            startCycle = 1;
        if (startCycle == 0xFFFFFFFF) startCycle = 0xFFFFFFF9;  // ignore all fails

        for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
            reg.setResource(*segItr);

            captAccess.resetCaptStoreEngine(reg);

            // always start fail capture at capture memory address zero
            captAccess.setFailCaptStartAddress(reg, captStartAddr);

            // set maximum number of cycles to capture
            captAccess.setFailCaptMaxSampleCount(reg, maxFails);

            // never capture data inside a match loop
            captAccess.setCaptMatchCycleEnable(reg, false);

            // conditionally capture based on pattern FC bits, but never capture DC
            captAccess.setCaptQualifyModes(reg, MP_CAPT_FC_COND, MP_CAPT_DC_OFF);

            // set first cycle within the burst to start capturing
            captAccess.setCaptStartCycle(reg, startCycle);
        }
    }
    else {              // re-execution of capture
        unsigned startCycle = (slice_index < res.StartCycle.size()) ? res.StartCycle[slice_index] : 0;
        if (startCycle < 1) startCycle = 1;

        for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
            // set maximum number of cycles to capture
            captAccess.setFailCaptMaxSampleCount(reg, maxFails);
            // set first cycle within the burst to start capturing
            captAccess.setCaptStartCycle(reg, startCycle);
        }
    }
}

// ***************************************************************************** 

void MP_DIGITAL_DRIVER::InitializeFailLog()
{
    pMan = GetPropertyManager();

    RegisterProperty (new MP_CF_EXEC ());
}
