// ***************************************************************************** 
// D96_digital_fail_log.cpp
// ***************************************************************************** 

#include "D96_digital.h"
#include "DMD_PatternLV.h"
#include "vector"
#include "map"
#include <CSCSV_DigiCaptureManager.h>
#include <vector>
#include <string>
#include <CSCVFMManager.h>
#include <map>
#include "DMD_DigCaptMemMgr.h"

static UTL_PROPERTY_MANAGER *pMan = NULL;

static CSC::DMD::CSCCaptureMode savedCaptureMode;
static CSC::DMD::CSCMatchCaptureMode savedMatchCaptureMode;
static CSC::DMD::CSCDCMAttr savedCaptureAttribute;
static CSC::DMD::CSCDCMArm savedArmControl;
static CSC::DMD::CSCDCMTrig savedTrigControl;
static unsigned int savedTrigCycle;
static unsigned int savedStopCounter;
static bool savedMaxFailMode;
static CSC::DMD::CSCEnableStatus savedStopEnable;

// ***************************************************************************** 
// D96_CF_EXEC Property
// ***************************************************************************** 

class D96_CF_EXEC : public UTL_PROPERTY_STRUCT
{
public:
    D96_CF_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_DT_CF_EXEC,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_WRITE |
                                                    UTL_PROPERTY_WITHOUT_VALIDATE |
                                                    UTL_PROPERTY_WITHOUT_CACHE))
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

bool D96_CF_EXEC::_debugPrint = false;
bool D96_CF_EXEC::_captPrint = false;

static const unsigned int D96_LogMaxFails = 0x1ffffff;

static bool calculateMaxFails(int phase, unsigned int totalMaxFails, unsigned int &setupMaxFails, unsigned int &captureMaxFails)
{
    bool done = false;
    setupMaxFails = (totalMaxFails > D96_LogMaxFails) ? D96_LogMaxFails : totalMaxFails;
    if (phase > 0) {
        captureMaxFails = totalMaxFails;
        if (totalMaxFails > D96_LogMaxFails) {
            // There is probably a more efficient way of computing how many more fails we need for passes greater than 1. But
            // the totalMaxFails field is an unsigned 32 bit integer. So we have to be careful with the math.
            int64_t remc = totalMaxFails;
            remc -= (D96_LogMaxFails * phase);
            if (remc <= 0)
                captureMaxFails = D96_LogMaxFails + remc;
            else
                captureMaxFails = D96_LogMaxFails;
            int64_t rems = totalMaxFails;
            rems -= (D96_LogMaxFails * (phase + 1)); // setup is for the next phase
            if (rems <= 0) { // Done
                done = true;
                setupMaxFails = D96_LogMaxFails + rems;
            }
        }
        else { // Done
            setupMaxFails = 0;
            done = true;
        }
    }
    return done;
}

static bool GetCarePins(const UTL_DTCaptureFailsStruct& Data, int slice_index, utl_IPinML &careiPins, PinML &testCarePins)
{
    // get strobed setup pins, limited by the user data pins
    UTL::PatternSetup setup = RunTime.GetActivePatternSetup();
    int patSetupId = setup.GetIdentifier();
    UTLWFCompilerSupport wfcomp(patSetupId);
    if (wfcomp.Valid() == false)
        return false; // Should never happen

    // in this context, test care pins is the intersection of user pins, and slice pins
    testCarePins = Data.UserPins * wfcomp.GetPins(Data.Slice[slice_index]);
    careiPins = UTL_GetInternalPinML(testCarePins);
    careiPins.SetFilter(DIGITAL_D96_DRIVER::GetHwAttrFilter());
    utl_IPinMLIter careiPinIter = careiPins.Begin(NO_SITES);
    if (careiPinIter.End())
        return false; // there are no strobed pins of interest
    return true;
}

void D96_CF_EXEC::Read(UTL_GENERIC_STRUCT & value)
{
    UTL_DTCaptureFailsStruct& Data = (UTL_DTCaptureFailsStruct &)value;
    std::map<UTL_DRIVER*, UTL_DTCaptureFailsResStruct> &resmap = Data.GetResultStructMap();
    UTL_DTCaptureFailsResStruct &res = resmap[DIGITAL_D96_DRIVER::GetDriver()];
    try {
        if ((res.Done == false) || (Data.Phase < 0)) { // if Done we NOP
            int nslices = Data.ValidSlice.size();

            unsigned int setupMaxFails, captureMaxFails;
            res.Done = calculateMaxFails(Data.Phase, Data.MaxFails, setupMaxFails, captureMaxFails);    
                                        // if the Phase is 0 we save and setup the tester, if the phase is < 0 we restore
            if (Data.Phase > 0) {       // everything else we collect results and then setup the next execution
                // retrieve DCM captured cycles into the return structure
                if (res.Fails == NULL) {
                    UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "NULL Fails structure passed to D96 CaptureFails driver.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
                    return;
                }
                (*res.Fails).clear();
                (*res.Fails).resize(nslices);
                for (int si = 0; si < nslices; si++) {
                    if (Data.ValidSlice[si])
                        collectResults(Data, res, si, captureMaxFails);
                }
            }
            if ((res.Done == false) || (Data.Phase < 0)) {
                for (int si = 0; si < nslices; si++) {
                    setupForCapture(Data, res, si, setupMaxFails); // setup for next execution
                }
            }
        }
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        res.HasError = true;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        res.HasError = true;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        res.HasError = true;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        res.HasError = true;
    }
}

void D96_CF_EXEC::collectResults(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    utl_IPinML careiPins;
    PinML testCarePins;
    if (!GetCarePins(Data, slice_index, careiPins, testCarePins))
        return;

    CSCVFMManager* vfmMgr = CSCVFMManager::getInstance();
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    try {

        res.TotalCycles[slice_index] = instrMgr->getTotalCycleCount();      // need to report back the acutual number of executed cycles
        (*res.Fails)[slice_index].resize(ActiveSites.GetLargestSite() + 1); // the structure needs to be allocated for processFails() to use even there is no fails.

        csc::VecMemAddr captStartAddr = DMD_DigCaptMemMgr::getInstance()->getNextAvailAddr();
        if (_captPrint || _debugPrint) printf("Capture Start Address = 0x%lx\n", captStartAddr); //SPR 161389

        csc::SignalID signalID = UTL_DMDGetSignalID(careiPins, DIGITAL_D96_DRIVER::Get_DD1096_32_HWType());

        unsigned nPins = res.Pins.GetNumPins();
        unsigned nativeWordSize = sizeof(unsigned) * 8;

        // Set the VFM data source to DCM (not History RAM).  Set the VFM capture depth, which is the
        // maximum number of cycles to be recorded by the VFM software.
        vfmMgr->setCaptureSource(CSC::DMD::DCM);
        vfmMgr->setCaptureDepth(maxFails);
        if (_debugPrint) printf("Phase %d, NumPins = %d, Maximum fails to capture = %d\n", Data.Phase, nPins, maxFails);

        // initialize the Virtual Fail Memory and load it from the DCM hardware capture memory
        vfmMgr->createVFM();            // from rtom/CSCVFMImpl::acquireFailStatus()
        vfmMgr->retrieveFailMemory();   // from rtom/CSCVFMImpl::acquireFailData()

        // load the VFM data into the return structure (by site)
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

            SITE site = *siteItr;
            int dmdSite = UTL_DMDSites::getDMDSite(*siteItr);

            bool sitePassed = !instrMgr->getFailStatusBySite(signalID, dmdSite);
            if (_debugPrint && sitePassed) printf("Site %d: passed\n", site);
            if (sitePassed)
                continue;

            CSCVFM* vfm = vfmMgr->getVFM(dmdSite);
            unsigned failCount = vfm->getFailCount();
            if (_debugPrint) printf("Site %d: failed, Fail Count = %d\n", site, failCount);
            if (failCount > 0)
                (*res.Fails)[slice_index][site].resize(failCount);

            // The Data element of the returned result is an array of UTL_DigitalFailRecord per
            // slice and site Each UTL_DigitalFailRecord contains a fail cycle and an array of 
            // bits, one for each possible user Pin. If the pin fails on that cycle, the bit 
            // should be set to 1. For pass the bit should be set to 0 (default).

            std::vector<csc::SignalID> userSignals(nPins);
            int pinIdx = 0;
            for (utl_IPinMLIter piter = res.Pins.Begin(site); !piter.End(); piter++) // capture the user pin signalIds for use later
                userSignals[(*piter).GetPinIndex()] = UTL_DMDGetSignalID(*piter);

            for (unsigned cycIdx = 0; cycIdx < failCount; cycIdx++) {
                // select the fail cycle data to which the following vfm operation apply
                vfm->setIndex(cycIdx);                  

                csc::CycleCount failCycle;
                CSCVFMData* failData;
                vfm->getFailRecord(&failCycle, &failData);      // from rtom/CSCVFMImpl::getCycleCount()
                UTL_DigitalFailRecord &rec = (*res.Fails)[slice_index][site][cycIdx];
                rec.SetFail(failCycle, nPins);

                std::vector<csc::SignalID> failSignals;
                failData->getFailSignals(failSignals);          // from rtom/CSCVFMImpl::getCumulativeFail()
                unsigned int nFails = failSignals.size();

                if (_debugPrint) printf("  Cycle %lu, Captured Failing Pins:", failCycle);  //SPR 161389

                int prntIdx = 0;
                for (pinIdx = 0; pinIdx < nPins; pinIdx++) {
                    for (unsigned failIdx = 0; failIdx < nFails; failIdx++) { // walk failing pins
                        csc::SignalID failSignalId = failSignals[failIdx];
                        if (userSignals[pinIdx] == failSignalId) {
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
        // release the VFM memory
        vfmMgr->removeVFM();                                    // from rtom/CSCVFMImpl::acquireFailStatus()
    }
    catch (CSCFatalException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        vfmMgr->removeVFM();
        res.HasError = true;
    }
    catch (CSCErrorException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        vfmMgr->removeVFM();
        res.HasError = true;
    }
    catch (CSCException &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.getMessage().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        vfmMgr->removeVFM();
        res.HasError = true;
    }
    catch (std::exception &e) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, e.what(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        vfmMgr->removeVFM();
        res.HasError = true;
    }
}

// This method will setup the tester for:
//    1st Execution: Phase = 0
//    nth Execution: Phase > 0
//    Restore:       Phase < 0
void D96_CF_EXEC::setupForCapture(const UTL_DTCaptureFailsStruct& Data, UTL_DTCaptureFailsResStruct &res, int slice_index, unsigned int maxFails)
{
    utl_IPinML careiPins;
    PinML testCarePins;
    if (!GetCarePins(Data, slice_index, careiPins, testCarePins))
        return;
        
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();

    if (Data.Phase < 0) { // indicates restore
        // restore previous hardware setup
        instrMgr->setCaptureMode(savedCaptureMode);
        instrMgr->setMatchCaptureMode(savedMatchCaptureMode);
        instrMgr->selectCaptureAttribute(savedCaptureAttribute);
        instrMgr->setArmControl(savedArmControl);
        instrMgr->setTrigControl(savedTrigControl);
        instrMgr->setTrigCycle(savedTrigCycle);
        instrMgr->setStopCounter(savedStopCounter);
        instrMgr->setMaxFailModeEnable(savedMaxFailMode); 
        if (savedStopEnable == CSC::DMD::DISABLE)
            instrMgr->disableStopCounter();
    }
    else if (Data.Phase == 0) {
        // save current hardware setup
        instrMgr->getCaptureMode(savedCaptureMode);
        savedMatchCaptureMode = instrMgr->getMatchCaptureMode();
        savedCaptureAttribute = instrMgr->getCaptureAttribute();
        savedArmControl = instrMgr->getArmControl();
        savedTrigControl = instrMgr->getTrigControl();
        savedTrigCycle = instrMgr->getTrigCycle();
        savedStopCounter = instrMgr->getStopCounter();
        savedStopEnable = instrMgr->getStopCounterStatus();
        savedMaxFailMode = instrMgr->getMaxFailModeEnable();

        // disable deserializers, reset arm/trig controls, and enable FC/DC controls in case a StartCapture()
        // has been performed previously
        CSCSV_DigiCaptureManager::getInstance()->disableDeserializers();
        instrMgr->resetArmTrig();      
        
        // setup to capture only failing cycles
        instrMgr->setCaptureMode(CSC::DMD::CAPTURE_FAILS);

        // setup to never capture data inside a match loop
        instrMgr->setMatchCaptureMode(CSC::DMD::NEVER_CAPTURE);

        // setup to capture the cycle number with each capture
        instrMgr->selectCaptureAttribute(CSC::DMD::DCM_ATTR_VEC_CYC);

        // setup to capture cycles starting at the user-supplied StartCycle number
        instrMgr->setArmControl(CSC::DMD::DCM_ARM_ALWAYS);
        unsigned startCycle = (slice_index < res.StartCycle.size()) ? res.StartCycle[slice_index] : 0;
        if (startCycle < 1) {
            startCycle = 1;
        }
        if (startCycle == 1) {
            instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_ALWAYS);
        } else {
            instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_CYCLE);
            instrMgr->setTrigCycle(startCycle);
        }

        instrMgr->setMaxFailModeEnable(false);
        // setup the maximum number of cycles to capture
        instrMgr->setStopCounter(maxFails);
        instrMgr->enableStopCounter();

        // Note: the capture memory start address is set as part of executing the burst in
        // DMD_PatternExec::setStartAddress(addr).  The capture enable toggle bits are also set
        // at that time since it requires knowledge of the burst start vector.
        DIGITAL_D96_DRIVER::SetupBurstRestart(); // arm for another burst execution
    }
    else { // re-execution of capture
        unsigned startCycle = (slice_index < res.StartCycle.size()) ? res.StartCycle[slice_index] : 0;
        if (startCycle < 1) {
            startCycle = 1;
        }
        if (startCycle == 1) {
            instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_ALWAYS);
        } else {
            instrMgr->setTrigControl(CSC::DMD::DCM_TRIG_CYCLE);
            instrMgr->setTrigCycle(startCycle);
        }
        // setup the maximum number of cycles to capture    
        instrMgr->setStopCounter(maxFails);
        DIGITAL_D96_DRIVER::SetupBurstRestart(); // arm for another burst execution
    }
}

// ***************************************************************************** 

void DIGITAL_D96_DRIVER::InitializeFailLog()
{
    pMan = GetPropertyManager();

    RegisterProperty (new D96_CF_EXEC ());
}
