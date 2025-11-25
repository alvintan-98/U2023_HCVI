// ***************************************************************************** 
// gx_digital_fail_log.cpp
// This is the physical driver for the ModifyVectors syntax of the DPIN96 digital type. 
// *****************************************************************************
// 02/14/2013 AED:  Ported & split from D96_digital_fail_log.cpp
// 02/22/2013 AED:  Gutted version with art's dummy support classes to eliminate
//                  the need for all the header files
// 02/26/2013 AED:  Began repopulating
// 04/16/2013 AED:  Removed blank methods & conditional compilation
// 04/17/2013 AED:  Compiled w/o errors (but warning about exception logic)
// 

#include "UnisonDriver.h"               
#include "gx_digital.h"            // Orig
#include "dev/UTLDigitalSupport.h"      // Orig
#include "dev/UTLPatSetupSupport.h"      // For UTLWFCompilerSupport
#include "UTL_CosmosExceptions.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/RsrcItemIter.h"


#include <GX_PatternExec.h>
#include <GX_PatHwAccess.h>

typedef std::exception CSCFatalException;   //TODO: Replace these when available
typedef std::exception CSCErrorException;   //Note: These cause compiler warnings
typedef std::exception CSCException;

using namespace std;
using namespace LTXC;

static UTL_PROPERTY_MANAGER *pMan = NULL;
// ============================================================================= 
// DIGITAL_PR_CF_XXX property support services 
// ============================================================================= 

static UTL_PROPERTY_DESCRIPTION GetUsageFlags(bool RD, bool WR, bool VL, bool DC, bool CO, bool WCC, bool RND)
{
    int ret = UTL_PROPERTY_WITHOUT_GLOBAL_SS;
    if (RD == false)
        ret |= UTL_PROPERTY_WITHOUT_READ;
    if (WR == false)
        ret |= UTL_PROPERTY_WITHOUT_WRITE;
    if (VL == false)
        ret |= UTL_PROPERTY_WITHOUT_VALIDATE;
    if (CO)
    {
        if ((RD != false) || (WR != false))
        {
            cout << "error!! with RD = " << RD << ", WR = " << WR << ", CO = " << CO << endl;
        }
        ret |= UTL_PROPERTY_CACHE_ONLY;
    }
    else if (DC)
        ret |= UTL_PROPERTY_WITHOUT_CACHE;
    if (WCC)
        ret |= UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS;
    if (RND)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                        "The Round property method is no longer supported.",
                        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return UTL_PROPERTY_DESCRIPTION(ret);
}

// ***************************************************************************** 
// GX_CF_EXEC Property
// ***************************************************************************** 

class GX_CF_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    GX_CF_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_CF_EXEC,
                        GetUsageFlags(true, false, false, true, false, false, false))
    {
        _debugPrint = (getenv("DataCaptureDebug") != NULL);
        _captPrint = (getenv("DisplayCapture") != NULL);
    }
    
    void Read(UTL_GENERIC_STRUCT & value);
private:
    void setupForCapture(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails);
    void collectResults(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails);

    static bool _debugPrint;
    static bool _captPrint;
};


bool GX_CF_EXEC::_debugPrint = false;
bool GX_CF_EXEC::_captPrint = false;
void GX_CF_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTCaptureFailsStruct& Data = (UTL_DTCaptureFailsStruct &)value;
    std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = Data.GetResultStructMap();
    UTL_DTCaptureFailsResStruct &res = resmap[GX_DIGITAL_DRIVER::GetDriver()];

    if (res.Done == false) {		// if Done we NOP
        int nslices = Data.ValidSlice.size();
        int si = 0;

        try {
            unsigned int captureMaxFails;
            captureMaxFails = Data.MaxFails;
			// if the Phase is 0 we save and setup the tester, if the phase is < 0 we restore
            if (Data.Phase > 0) {	// everything else we collect results and then setup the next execution
                // retrieve DCM captured cycles into the return structure
                if (res.Fails == NULL) {
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "NULL Fails structure passed to GX CaptureFails driver.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }

                (*res.Fails).clear();
                (*res.Fails).resize(nslices);
                for (si = 0; si < nslices; si++)
                    if (Data.ValidSlice[si])
                        collectResults(Data, res, si, captureMaxFails);
                res.Done = true;
            }

            if (res.Done == false) {
                for (si = 0; si < nslices; si++)
                    setupForCapture(Data, res, si, captureMaxFails);		// setup for next execution
                // wait for any delays requested by other instrument drivers before starting burst
                UTL_DELAY_MANAGER*  delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
                delayMgr->WaitForSystem();

                // The startBurst will done in the global driver to support various digital instruments
            }
        }
        UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
    }
}

// Get GX carepins prior to collect results
static bool GetCarePins(const UTL_DTCaptureFailsStruct& Data, int slice_index, utl_IPinML &careiPins, PinML &testCarePins)
{
    // in this context, test care pins is the intersection of user pins, and slice pins
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    if(!setup.Valid()) return false;
    int patSetupId = setup.GetIdentifier();
    UTLWFCompilerSupport wfcomp(patSetupId);
    if (wfcomp.Valid() == false)
        return false; // Should never happen
    testCarePins = Data.UserPins * wfcomp.GetPins(Data.Slice[slice_index]);
    careiPins = UTL_GetInternalPinML(testCarePins);
    careiPins.SetFilter(GX_DIGITAL_DRIVER::GetGXHWAttrFilter());
    utl_IPinMLIter careiPinIter = careiPins.Begin(NO_SITES);
    if (careiPinIter.End())
        return false; // there are no pins of interest
    return true;
}

void GX_CF_EXEC::collectResults(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    // Assume there was no fail
    bool hasError = false;
    try {
        utl_IPinML careiPins;
        PinML testCarePins;
        if (!GetCarePins(Data, slice_index, careiPins, testCarePins)) {
            res.TotalCycles[slice_index] = 0;
            if (Data.Phase > 0)
                (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1);
            return;
        }
         
        unsigned int nPins = res.Pins.GetNumPins();

        if (_debugPrint) printf("Phase %d, Maximum fails to capture = %d\n", Data.Phase, maxFails);

        // Read captured fails from hardware capture memory.  Merges failing cycles across multiple boards.
        // Always start at 0
        unsigned int captStartAddr = 0;
        GX_FailCaptureData failData;
        failData.retrieveFailCaptureData(testCarePins, captStartAddr, maxFails);

        // get number of executed cycles by reading the first segment of the current digital slice
        const Core::Resource myRsrcs(careiPins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        Core::SegmentRsrcIter segItr(myRsrcs);
        Core::HWContext::ResourcePusher pushit(hwc, *segItr);
        GX_PatSeqHwAccess hwAccess;
        res.TotalCycles[slice_index] = hwAccess.getTotalCycleCount(hwc);
        (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1);

        // load the failcapture data into the return structure (by site)
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

            SITE site = *siteItr;
            vector<unsigned int> cycleVec;
            unsigned int failCount = failData.getNumFailCaptureCycles(site, cycleVec);
            if (failCount == 0) {
                if (_debugPrint) printf("Site %d: passed\n", site);
                continue;
            } else {
                if (failCount > maxFails)
                    failCount = maxFails;
            }
            
            if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
            (*res.Fails)[slice_index][site].resize(failCount);
            hasError = true;
            // The Data element of the returned result is an array of UTL_DigitalFailRecord per
            // slice and site Each UTL_DigitalFailRecord contains a fail cycle and an array of
            // bits, one for each possible user Pin. If the pin fails on that cycle, the bit
            // should be set to 1. For pass the bit should be set to 0 (default).
            std::vector<Core::Resource> userResources(nPins);
            int pinIdx = 0;
 
            for (utl_IPinMLIter piter = res.Pins.Begin(site); !piter.End(); ++piter) {
                 // capture the user pin signalIds for use later
                pinIdx = (*piter).GetPinIndex();
                userResources[pinIdx] = Core::Resource((*piter).GetTesterBusResourceItem());
            }
           
            for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                unsigned int failCycle = cycleVec[cycIdx];
                Core::Resource failingRsrcs;
                if (failData.getNextFailCaptureCycleData(failCycle, failingRsrcs) == false) {
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Attempt to access beyond end of data.");
                    break;
                }

                UTL_DigitalFailRecord &rec = (*res.Fails)[slice_index][site][cycIdx];
                rec.SetFail(failCycle, nPins);

                unsigned int nFails = failingRsrcs.getNumResourceItems();

                if (_debugPrint) printf("  Cycle %d, Captured Failing Pins:", failCycle);
                int prntIdx = 0;

                for (utl_IPinMLIter piter = res.Pins.Begin(site); !piter.End(); ++piter) {
                    // capture the user pin signalIds for use later
                    pinIdx = (*piter).GetPinIndex();
                    for (Core::RsrcItemIter itemItr(failingRsrcs); !itemItr.atEnd(); ++itemItr) {
                        if (userResources[pinIdx] == *itemItr) {
                            rec.SetPinFail(pinIdx);
                            if (_debugPrint) {
                                StringS signalName = Data.UserPins[pinIdx].GetName();
                                printf(((prntIdx++ % 16) == 0 ? "\n    %d::%s" : ", %d::%s"), pinIdx, (const char *) signalName);
                            }
                            break;
                        }
                    }
                }
                if (_debugPrint) printf("\n");
            }
        }
        res.HasError = hasError;
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// This method will setup the tester for:
//    1st Execution:	Phase = 0
//    Restore:		Phase < 0
void GX_CF_EXEC::setupForCapture(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    try {
        GX_PatCaptHwAccess captAccess;
        // disable deserializers, reset arm/trig controls, and enable FC/DC controls in case a StartCapture()
        // has been performed previously
        utl_IPinML careiPins;
        PinML testCarePins;
        if (!GetCarePins(Data, slice_index, careiPins, testCarePins)) {
            res.TotalCycles[slice_index] = 0;
            if (Data.Phase > 0)
                (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1);
            return;
        }
        if (_debugPrint) printf("Phase %d, Maximum fails to setup capture = %d\n", Data.Phase, maxFails);

        const Core::Resource myRsrcs(careiPins.GetFilteredTesterBusResource());
        Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
        unsigned startCycle = (slice_index < res.StartCycle.size()) ? res.StartCycle[slice_index] : 0;
        if (startCycle < 1) startCycle = 1;
        double numPages = ceil(((double)maxFails * 2.0)/63.0);
        unsigned int maxLen = static_cast<unsigned int>(static_cast<int>(numPages)) * 128;
        // Always start at 0
        unsigned int captStartAddr = 0;
        if (Data.Phase < 0) {               // indicates restore if necessary
        }
        else if (Data.Phase == 0) {

            for (Core::SegmentRsrcIter segItr(myRsrcs); !segItr.atEnd(); ++segItr) {
                Core::HWContext::ResourcePusher pushit(hwc, *segItr);

                captAccess.resetCaptStoreEngine(hwc);

                // always start capture at capture memory address zero
                captAccess.setCurrentCaptAddress(hwc, captStartAddr);

                // set maximum number of cycles to capture
                captAccess.setCaptMaxSampleCount(hwc, maxLen);

                // set first cycle within the burst to start capturing
                captAccess.setCaptStartCycle(hwc, startCycle, GX_CAPT_FAIL);
                captAccess.setCLCStartAddress(hwc, captStartAddr);
            }
        }
    }
    UTL_COSMOS_HANDLE_EXCEPTIONS(NO_SITES, UTL_VOID);
}

// ***************************************************************************** 

void GX_DIGITAL_DRIVER::InitializeFailLog()      
{                                         
    pMan = GetPropertyManager();          
                                          
    RegisterProperty (new GX_CF_EXEC ());
} //InitializeFailLog                      
