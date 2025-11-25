//------------------------------------------------------------------------------
// xs_digital_sync.cpp
//
// This is the global physical driver for the X series digital. 
// It handles all global digital properties of Sync Reference.
//------------------------------------------------------------------------------
#define TPA 1
#include <reg_arrays.h>
#undef TPA
#include <map>

#include <EVm_SyncBus.h>

#include "xs_digital.h"
#include <dev/UTLDigitalSupport.h>
#include "dev/UTL_ModelSupport.h"   // For UTLTestProgSupport

#include <TestProg.hxx> // for EV_CURTP
#include "testerbus/manager/TesterBusIf.h"
#include "hwp.h"



namespace {

    UTL_PROPERTY_MANAGER *pMan = NULL;

    bool debug_xs_sb_exec = false;

    typedef std::map<StringS, DigitalSyncRefInfoStruct> PinSyncInfoMap;

    //------------------------------------------------------------------------------
    class ConcurrentCache
    {
    private:
        // Singleton class
        ConcurrentCache();
        // destructor intentionally not implemented

        // wrap UTLRuntimeSupport and manage containers
        unsigned int GetActiveSection();

        typedef std::vector<PinSyncInfoMap *> PinSyncInfoMaps; // only records pin-based sync data for Trigger / Clock setup
        PinSyncInfoMaps pinSyncInfoMaps;

        std::vector<StringS> cachedFlagNames;

    public:
        static ConcurrentCache &Instance() { 
            static ConcurrentCache* concurrentCache = new ConcurrentCache();
            return *concurrentCache;
        }

        // pin based connections
        DigitalSyncRefInfoStruct &GetPinSyncInfoStruct(const StringS &syncRef);
        PinSyncInfoMap &GetPinSyncInfoMap();

        void     SetCachedFlagName(const StringS &syncRef);
        StringS &GetCachedFlagName(const StringS &syncRef);
    };

    ConcurrentCache::ConcurrentCache()
    {
        // Presize vectors for typical usage with default values
        pinSyncInfoMaps.resize(5, NULL);
        for(PinSyncInfoMaps::iterator itr = pinSyncInfoMaps.begin(), etr = pinSyncInfoMaps.end(); itr!=etr; ++itr)
            *itr = new PinSyncInfoMap;
        cachedFlagNames.resize(5, UTL_VOID);
    }

    DigitalSyncRefInfoStruct &ConcurrentCache::GetPinSyncInfoStruct(const StringS &syncRef)
    {
        unsigned int sectionNum(GetActiveSection());
        PinSyncInfoMap::iterator itr = pinSyncInfoMaps[sectionNum]->find(syncRef);
        if(itr != pinSyncInfoMaps[sectionNum]->end())
            return (itr->second);

        PinSyncInfoMap *pinSyncInfoMap = pinSyncInfoMaps[sectionNum];
        pinSyncInfoMap->insert( std::pair<StringS, DigitalSyncRefInfoStruct >(syncRef, DigitalSyncRefInfoStruct()));

        itr = pinSyncInfoMaps[sectionNum]->find(syncRef);
        return (itr->second);
    }

    PinSyncInfoMap &ConcurrentCache::GetPinSyncInfoMap()
    {
        unsigned int sectionNum(GetActiveSection());
        return *(pinSyncInfoMaps[sectionNum]);
    }

    void ConcurrentCache::SetCachedFlagName(const StringS &syncRef)
    {
        unsigned int sectionNum(GetActiveSection());
        cachedFlagNames[sectionNum] = syncRef;
    }

    StringS &ConcurrentCache::GetCachedFlagName(const StringS &syncRef)
    {
        unsigned int sectionNum(GetActiveSection());
        return cachedFlagNames[sectionNum];
    }

    // private
    unsigned int ConcurrentCache::GetActiveSection()
    {
        int sectionNum(UTLRuntimeSupport::GetActiveSection());
        sectionNum = (sectionNum < 0) ? 0 : sectionNum;
        if(sectionNum >= pinSyncInfoMaps.size()) {
            pinSyncInfoMaps.resize(sectionNum+1, NULL);
        }
        if(!pinSyncInfoMaps[sectionNum])
            pinSyncInfoMaps[sectionNum] = new PinSyncInfoMap;

        if(sectionNum >= cachedFlagNames.size()) {
            cachedFlagNames.resize(sectionNum+1, UTL_VOID);
        }
        return static_cast<unsigned int>(sectionNum);
    }

    // *****************************************************************************
    // Properties classes
    // *****************************************************************************
    // driver wrapper services for Sync Ref

    enum SB_SRVS_Status  // Same as EV_SYNCREF_CADENCE_Status
    {
        SB_SRVS_STATUS_GOOD             = 0x0000,   // EV_SRC_STATUS_GOOD
        SB_SRVS_STATUS_NO_CONNECT       = 0x0001,   // EV_SRC_STATUS_NO_CONNECT
        SB_SRVS_STATUS_BAD_SYNCREF_NAME = 0x0002,   // EV_SRC_STATUS_BAD_SYNCREF_NAME
        SB_SRVS_STATUS_BAD_SYNCREF_PGID = 0x0004,   // EV_SRC_STATUS_BAD_SYNCREF_PGID
        SB_SRVS_STATUS_RESOLVE_ERROR    = 0x0008,   // EV_SRC_STATUS_RESOLVE_ERROR
        SB_SRVS_STATUS_NO_GLOBAL_FLAG   = 0x0010,   // EV_SRS_STATUS_NO_GLOBAL_FLAG
        SB_SRVS_STATUS_NO_SYNCREF       = 0x0020,   // EV_SRS_STATUS_NO_SYNCREF
        SB_SRVS_STATUS_NO_PATSETUP      = 0x0040,   // EV_SRS_STATUS_NO_PATSETUP
        SB_SRVS_STATUS_NO_SRNAME_IN_PAT = 0x0080,   // EV_SRS_STATUS_NO_SRNAME_IN_PAT
        SB_SRVS_DIGITAL_FAULT_ERROR     = 0x0100,   // SB_SRVS_STATUS_NO_SRNAME_IN_PAT
        SB_SRVS_STATUS_UNKNOWN          = 0x8000    // new unknow error status
    };

    // Supports for Sync reference services error messages can be shared
    enum SYNC_REF_ERROR_TYPE {
        SB_Error_Param,
        SB_Error_MSD_Error,
        SB_Error_Invalid
    };

    const char *SB_ErrorFormat[] = {
        "Attempt made to perform \"%s\" with invalid parameter \"%s\" setting.", // SB_Error_Param
        "%s failed.",                                                            // SB_Error_MSD_Error
        "Illegal task number."                                                   // SB_Error_Invalid
    };

    //==============================================================================
    // Sync Bus Supports
    //==============================================================================

    enum SYNCREF_FUNCTION_NAME_TYPE {
        SB_EXEC_ConSyncs_P,
        SB_EXEC_ConPinRefTrg,
        SB_EXEC_ConPinRefClk,
        SB_EXEC_DisconnectAll,
        SB_EXEC_DiscSyncRef,
        SB_EXEC_ConSyncFlag,
        SB_EXEC_DiscSyncFlag,
        SB_EXEC_ClearLatch,
        SB_EXEC_GetFlagSyncRef,
    };

    const char *SYNCREF_FunctionName[] = {
        "ConnectSyncRefs()",
        "ConnectSyncRefTrigger()",
        "ConnectSyncRefClock()",
        "DisconnectSyncRefs()",
        "DisconnectSyncRef()",
        "ConnectFlag()",
        "DisconnectFlag()",
        "ClearSyncRefTriggerLatch()",
        "GetFlagSyncRef()",
    };

    //------------------------------------------------------------------------------
    bool InPatSetupScope()
    {
        PatternSetup PSetup = RunTime.GetActivePatternSetup();
        return (PSetup != UTL_VOID);
    }

    //------------------------------------------------------------------------------
    IntM GetCrate(const IntM& slotM)
    {
        IntM crateM = -1;
        for( SiteIter sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
            int slot = slotM[*sitr];
            int cage = -1;
            LTXC::Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(slot, cage);
            crateM[*sitr] = cage;
        }
        return crateM;
    }

    //------------------------------------------------------------------------------
    int GetCtChan(const int slot)
    {
        static std::map<int, int> CtBySlot;
        if(CtBySlot.size() == 0) {

            CtBySlot[ 13] =  96; CtBySlot[ 14] =  64; CtBySlot[ 15] =  32; CtBySlot[ 16] =   0; // cage 0
            CtBySlot[ 18] =  16; CtBySlot[ 19] =  48; CtBySlot[ 20] =  80; CtBySlot[ 21] = 112;

            CtBySlot[ 45] = 224; CtBySlot[ 46] = 192; CtBySlot[ 47] = 160; CtBySlot[ 48] = 128; // cage 1
            CtBySlot[ 50] = 144; CtBySlot[ 51] = 176; CtBySlot[ 52] = 208; CtBySlot[ 53] = 240;

            CtBySlot[ 77] = 352; CtBySlot[ 78] = 320; CtBySlot[ 79] = 288; CtBySlot[ 80] = 256; // cage 2
            CtBySlot[ 82] = 272; CtBySlot[ 83] = 304; CtBySlot[ 84] = 336; CtBySlot[ 85] = 368;

            CtBySlot[109] = 480; CtBySlot[110] = 448; CtBySlot[111] = 416; CtBySlot[112] = 384; // cage 3
            CtBySlot[114] = 400; CtBySlot[115] = 432; CtBySlot[116] = 464; CtBySlot[117] = 496;
        }

        int ctChan(-1);
        std::map<int,int>::iterator it = CtBySlot.find(slot);
        if(it != CtBySlot.end()) {
            ctChan = it->second;
        }
        else {
            std::stringstream msg;   
            msg << "GetCtChan: Invalid slot " << slot << ".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
        }

        if(debug_xs_sb_exec)
            std::cout << "GetCtChan(slot = " << slot << ") = " << ctChan << std::endl;

        return ctChan;
    }

    //------------------------------------------------------------------------------
    bool CheckStatus(const enum SB_SRVS_Status &msdStatus, const char *functName)
    {
        bool retStatus = true;
        if (msdStatus != SB_SRVS_STATUS_GOOD)
        {
            char errMsg[400];
            sprintf(errMsg, SB_ErrorFormat[SB_Error_MSD_Error], functName);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            retStatus = false;
        }
        return retStatus;
    }
    
    bool ev_syncref_ctpatgen_timing_load(int32 tpin, tr_float_t a0_period)
    {
        bool return_status = true;
        evTestCh tch(tpin);

        if ((tpin >= 0) && (tpin < MAX_TESTER_PINS_ARRAYSIZE))
        {
            if (a0_period != TR_NO_FLOAT) // For syncref timing load
            {
                evReg.Write(VXSCMDCT,   tpin,  0x420);
                evReg.Write(FAFMTMDCTC, tpin,  0x20);
                evWrite(VXMSBCPER,  tch,   a0_period, 0);

                evReg.Write(TSPTRCTC,   tpin,  0x80);
                evWrite(TGD1CTC,    tch,   0.0e-9, 0);
                evWrite(TGD2CTC,    tch,   a0_period / 2, 0);
                evWrite(TGD3CTC,    tch,   0.0e-9, 0);
                evWrite(TGD4CTC,    tch,   0.0e-9, 0);
                evReg.Write(TGD12EVCTC, tpin,  0x00a300a2);
                evReg.Write(TGD34EVCTC, tpin,  0x00a000a4);

                evReg.Write(TSPTRCTC,   tpin,  0x81);
                evWrite(TGD1CTC,    tch,   0.0e-9, 0);
                evWrite(TGD2CTC,    tch,   a0_period / 2, 0);
                evWrite(TGD3CTC,    tch,   0.0e-9, 0);
                evWrite(TGD4CTC,    tch,   0.0e-9, 0);
                evReg.Write(TGD12EVCTC, tpin,  0x00a300a2);
                evReg.Write(TGD34EVCTC, tpin,  0x00a000a5);

                // Clean CT PatGen writing requires the following sequence:
                // VXSCMDCT (0x420) -> Timing && event update -> VXSCMDCT (0x730)
                evReg.Write(TSPTRCTC,   tpin,  0x80);  // Note1
                evReg.Write(VXSCMDCT,   tpin,  0x730);
                // Preset Clock to High and Trigger to Low as Clock uses RO and trigger uses NRZ.
                evReg.Write(FAFMTMDCTC, tpin,  0xb00);
            }
            else // Timing load for TR
            {
                evReg.Write(VXSCMDCT,     tpin,  0x420);
                evReg.Write(FAFMTMDCTC,   tpin,  0x20);

                evReg.Write(TSPTRCTC,     tpin,  0x80);
                evWrite(TGD1CTC,          tch,   0.0e-9, 0);
                evWrite(TGD2CTC,          tch,   0.0e-9, 0);
                evWrite(TGD3CTC,          tch,   0.0e-9, 0);
                evWrite(TGD4CTC,          tch,   0.0e-9, 0);
                evReg.Write(TGD12EVCTC,   tpin,  0x00A000A0);
                evReg.Write(TGD34EVCTC,   tpin,  0x00A000A4);

                evReg.Write(TSPTRCTC,     tpin,  0x81);
                evWrite(TGD1CTC,          tch,   0.0e-9, 0);
                evWrite(TGD2CTC,          tch,   0.0e-9, 0);
                evWrite(TGD3CTC,          tch,   0.0e-9, 0);
                evWrite(TGD4CTC,          tch,   0.0e-9, 0);
                evReg.Write(TGD12EVCTC,   tpin,  0x00A000A0);
                evReg.Write(TGD34EVCTC,   tpin,  0x00A000A5);
                // Preset Trigger to Low as Trigger uses NRZ.
                evReg.Write(FAFMTMDCTC,   tpin,  0x800);
                evReg.Write(TSPTRCTC,     tpin,  0x80);  // Note1
            }
        }
        else
        {
            return_status = false;  // Test channel is out of range.
        }

        return (return_status);
    }

/* ***************************************************************************** */

    
    // Load SyncRef Timing into hardware. This function validates a0 period (30.3ns ~ 5.24ms).
    MSDI_ETIC_API bool EVm_LoadA0Timing(const char *trigger_name, const int& ct_chan, const double& a0_per)
    {
        bool status = true;

        // Evaluate A0 period.
        // A0 period is downloaded into CT PATGEN that has VXMSCBPER as a period register.
        // The evaluation of A0 period is done by checking the lower and upper limit
        // of VXMSBCPER register.
        tr_float_t loc_min_limit = 30.0e-9; // 30.0ns
        tr_float_t loc_max_limit = 5.24001e-3; // 5.24ms
        if ((a0_per < loc_min_limit) || (a0_per > loc_max_limit))
        {
            EV_String errorStr;
            errorStr.sprintf("A0 period for Syncref '%s' is out of range.\nMinimum = %s; Value = %s; Maximum = %s",
                             EV_NS(trigger_name),
                             evR_get_float(loc_min_limit, "S"),
                             evR_get_float(a0_per, "S"),
                             evR_get_float(loc_max_limit, "S"));
            UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, errorStr.getString());
            status = false;
        }

        // All site has the same data for msdi thread syncref. Only setup for the first site if not hardware multisite.
        // Then download A0 timing on run-time.
        ev_syncref_ctpatgen_timing_load(ct_chan, (tr_float_t)a0_per);  // Download the syncref a0 timing.

        return (status);
    }

// Load TR Timing into hardware.
    MSDI_ETIC_API bool EVm_LoadTRTiming(const int& tpin)
    {
        bool status = true;

        // Setup TR timing only.
        ev_syncref_ctpatgen_timing_load(tpin, TR_NO_FLOAT); // a0_value == TR_NO_FLOAT means TR timing setup.

        return (status);
    }


    //------------------------------------------------------------------------------
    // Connect the local syncbus line of pattern base trigger of current syncref table 
    // to global syncbus line
    // Derived from EVm_ConMsdiThToSyncBus
    int ConnectPatternTriggerLocalLineToGlobalLine (const int loaderId)
    {
        //---------------------------------------------------------------------
        // legacy case          command                performed by
        // -------------------- ---------------------- ------------------------
        // EV_SRCT_DUT_AS_DEST  EVm_ConnDUTSyncAsDest  XseriesEventHandler
        // EV_SRCT_CAGE_TO_DEST EVm_ConnCageToDestSync XseriesEventHandler
        // EV_SRCT_SYS_AS_DEST  EVm_ConnSysTrigAsDest  XseriesEventHandler
        //---------------------------------------------------------------------

        //---------------------------------------------------------------------
        // legacy case          command                performed by
        // -------------------- ---------------------- ------------------------
        // EV_SRCT_PEC_A0_TIME  EVm_LoadA0Timing       this method
        // EV_SRCT_PEC_TO_CAGE  EVm_ConnCTPatGen       this method
        // EV_SRCT_PEC_A0_TIME  EVm_FlushSyncBusLine   this method
        //---------------------------------------------------------------------

        // Get the current sync ref pattern triggers and lines.
        utl_HWAttr hwTypes(XS_DIGITAL_DRIVER::GetHwAttrFilter()); 
        std::vector<UTL_PatternTrigger> triggers;
        std::vector<int> lines;
        std::vector<std::string> syncRefNames;
      
        if(!UTL_GetSyncRefPatternTriggerAndSyncLine(hwTypes, triggers, lines, syncRefNames)) {
            char errMsg[256];
            sprintf(errMsg, "ConnectPatternTriggerLocalLineToGlobalLine: UTL_GetSyncRefPatternTriggerAndSyncLine failed");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            return DMSD_NO_SYNCREF;
        }

        UTLDigitalSetupSupport digitalSetup(UTLTestProgSupport::GetActiveDigitalID());

        const FloatS min_a0_period("30.0ns");
        const FloatS max_a0_period("5.24ms");

        bool status = true;
        bool passed = true;
        int numLines(lines.size());

        for(int i=0; i < numLines; ++i) {
            UTL_PatternTrigger trigger(triggers[i]);
            int line(lines[i]);
            std::string syncRefName(syncRefNames[i]); 
            int slot(trigger.slotId);
            int ctChan(GetCtChan(slot));
            UTL::FloatS A0Period(-1);

            
            if (lines[i] < 0)
            {   // load timing for tmu trigger
                status = EVm_LoadTRTiming (ctChan);
            }
            else
            {
                if(!digitalSetup.GetA0Period(StringS(syncRefName.c_str()), A0Period)) {
                    std::stringstream msg;
                    msg << "Unable to program the A0 Period for Syncref: \"" << syncRefName << "\"."
                        << " Check the Timing panel for PatternSetup object: \"" << digitalSetup.GetName() << "\".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                    passed = false;
                }
                else if((A0Period < min_a0_period) || (A0Period > max_a0_period)) {
                    A0Period.SetUnits("s");
                    std::stringstream msg;
                    msg << "A0 period for SyncRef \"" << syncRefName << "\" is out of range."
                        << " Minimum = " << min_a0_period
                        << ", Value = " << A0Period
                        << ", Maximum = " << max_a0_period
                        << ". Check the Timing panel for PatternSetup object: \"" << digitalSetup.GetName() << "\".";
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                    passed = false;
                }
                else {
                    status = EVm_LoadA0Timing (syncRefName.c_str(), ctChan, A0Period); // Load the A0 timing.
                    if(status == false) {
                        std::stringstream msg;
                        msg << "ConnectPatternTriggerLocalLineToGlobalLine: EVm_LoadA0Timing failed for SyncRef \"" << syncRefName << "\".";
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                        passed = false;
                    }
                }

                status = EVm_ConnCTPatGen (ctChan, line); // Connect A0 PEC to cage syncbus line.
                if(status == false) {
                    std::stringstream msg;
                    msg << "ConnectPatternTriggerLocalLineToGlobalLine: EVm_ConnCTPatGen failed for ctChan " << ctChan;
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                    passed = false;
                }
            }
        }

        // Flush out hidden triggers that require 4 clocks on syncbus clock line.
        for(int i=0; i < numLines; ++i) {
            UTL_PatternTrigger trigger(triggers[i]);
            int slot(trigger.slotId);
            int ctChan = GetCtChan(slot);
            status = EVm_FlushSyncBusLine (ctChan);
            if(status == false) {
                std::stringstream msg;
                msg << "ConnectPatternTriggerLocalLineToGlobalLine: EVm_FlushSyncBusLine failed for ctChan " << ctChan;
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                passed = false;
            }
        }

        if(debug_xs_sb_exec) {
            int numLines(lines.size());
            std::cout << "ConnectPatternTriggerLocalLineToGlobalLine (loaderId = " << loaderId << ") numLines = " << numLines << std::endl;
            for(int i=0; i < numLines; ++i) {
                std::string syncRefName(syncRefNames[i]);
                UTL_PatternTrigger trigger(triggers[i]);
                int line(lines[i]);
                int slot(trigger.slotId);
                int ctChan(GetCtChan(slot));
                UTL::FloatS A0Period(-1);
                digitalSetup.GetA0Period(StringS(syncRefName.c_str()), A0Period);
                std::cout << " syncRefName = " << syncRefName
                          << " trigger.slotId = " << trigger.slotId
                          << " trigger.segmentId = " << trigger.segmentId
                          << " trigger.instance = " << trigger.instance
                          << " line = " << line 
                          << " ctChan = " << ctChan
                          << " A0Period = " << A0Period
                          << std::endl;
            }
        }

        return passed ? DMSD_OK : DMSD_NO_SYNCREF;
    }

    //------------------------------------------------------------------------------
    // Disconnect the local syncbus line of pattern base trigger of current syncref table:
    // Derived from EVm_DisconMsdiThFromSyncBus
    int DisconnectPatternTriggerLocalLineFromGlobalLine ()
    {
        //--------------------------------------------------------------------------------
        // legacy case          command                           performed by
        // -------------------- --------------------------------- ------------------------
        // EV_SRCT_DUT_AS_DEST  EVm_DiscDUTSyncLine               XseriesEventHandler
        // EV_SRCT_CAGE_TO_DEST EVm_DiscCageFromGlobalAndDestCage XseriesEventHandler
        // EV_SRCT_SYS_AS_DEST  EVm_DiscSYSSyncLine               XseriesEventHandler
        //--------------------------------------------------------------------------------

        //--------------------------------------------------------------------------------
        // legacy case          command                           performed by
        // -------------------- --------------------------------- ------------------------
        // EV_SRCT_PEC_TO_CAGE  EVm_DiscCTPatGen                  this method
        //--------------------------------------------------------------------------------

        // Get the current sync ref pattern triggers and lines.
        utl_HWAttr hwTypes(XS_DIGITAL_DRIVER::GetHwAttrFilter()); 
        std::vector<UTL_PatternTrigger> triggers;
        std::vector<int> lines;
        std::vector<std::string> syncRefNames;

        if(!UTL_GetSyncRefPatternTriggerAndSyncLine(hwTypes, triggers, lines, syncRefNames)) {
            char errMsg[256];
            sprintf(errMsg, "DisconnectPatternTriggerLocalLineFromGlobalLine: UTL_GetSyncRefPatternTriggerAndSyncLine failed");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            return DMSD_NO_SYNCREF;
        }

        bool status = true;
        int numLines(lines.size());

        for(int i=0; i < numLines; ++i) {
            UTL_PatternTrigger trigger(triggers[i]);
            int line(lines[i]);
            int slot(trigger.slotId);
            int ctChan = GetCtChan(slot);
            int localLine = line;

            if (localLine < 0) // TMU trigger
                continue;

            status = EVm_DiscCTPatGen (ctChan, localLine);
            if(status == false) {
                std::stringstream msg;
                msg << "ConnectPatternTriggerLocalLineToGlobalLine: EVm_DiscCTPatGen failed.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                return DMSD_NO_SYNCREF;
            }
        }

        if(debug_xs_sb_exec) {
            int numLines(lines.size());
            std::cout << "DisconnectPatternTriggerLocalLineFromGlobalLine () numLines = " << numLines << std::endl;
            for(int i=0; i < numLines; ++i) {
                std::string syncRefName(syncRefNames[i]);
                UTL_PatternTrigger trigger(triggers[i]);
                int line(lines[i]);
                int slot(trigger.slotId);
                int ctChan(GetCtChan(slot));
                std::cout << " syncRefName = " << syncRefName
                          << " trigger.slotId = " << trigger.slotId
                          << " trigger.segmentId = " << trigger.segmentId
                          << " trigger.instance = " << trigger.instance
                          << " line = " << line 
                          << " ctChan = " << ctChan
                          << std::endl;
            }
        }

        return status ? DMSD_OK : DMSD_NO_SYNCREF;
    }

    //------------------------------------------------------------------------------
    // Read the syncbus allocations
    // Derived from EVm_ReadSyncBusAlloc
    int GetSyncLines(const char *syncRef, const PinML& pins, ev_multi_int &line)
    {
        // Caller guarantees a valid syncRef
        IntM1D syncLines(1);

        if (!UTL_GetSyncRefSourceLine(syncRef, pins, syncLines)) {
            std::stringstream msg;
            msg << "GetSyncLines failed for SyncRef \"" << syncRef << "\".";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return DMSD_INVALID_PIN;
        }

        const utl_IPinML iPins = UTL_GetInternalPinML(pins);
        utl_IPinMLIter pinItr;
        utl_IRIntM1DIter syncItr(syncLines, pinItr);

        for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
            int site = (*pinItr).GetSite();
            line[site] = *syncItr;
        }

        if(debug_xs_sb_exec) {
            std::cout << "GetSyncLines (syncRef = \"" << syncRef << "\")" << std::endl;
            const utl_IPinML iPins = UTL_GetInternalPinML(pins);
            utl_IPinMLIter pinItr;
            utl_IRIntM1DIter syncItr(syncLines, pinItr);
            for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
                int site = (*pinItr).GetSite();
                line[site] = *syncItr;
                std::cout << "  pin = " << (*pinItr).GetPinName() << ", line[site = " << site << "] = " << *syncItr << std::endl;
            }
        }

        return DMSD_OK;
    }

    //------------------------------------------------------------------------------
    // Read the global flag syncbus connection
    // Derived from EVm_ReadGlobalFlagSyncRefAlloc
    int GetGlobalFlagLines(const char *syncrefName, ev_multi_int32 &globalLine)
    {
        // Caller guarantees a valid syncRef
        IntM backPlaneLine(1);

        // Returns the system backplane sync lines allocated for the given sync reference.
        if(!UTL_GetSyncRefBackplaneLine(syncrefName, backPlaneLine))
            return DMSD_NO_SYNCREF;

        for (SiteIter sitr(LoadedSites.Begin()); !sitr.End(); ++sitr)
            globalLine[*sitr] = backPlaneLine[*sitr];

        if(debug_xs_sb_exec) {
            std::cout << "GetGlobalFlagLines (syncrefName = \"" << syncrefName << "\")" << std::endl;
            for (SiteIter sitr(LoadedSites.Begin()); !sitr.End(); ++sitr)
                std::cout << "  globalLine[site = " << *sitr << "] = " << globalLine[*sitr] << std::endl;
        }

        return DMSD_OK;
    }

    //------------------------------------------------------------------------------
    // Disconnect the channel from sync bus:
    // Derived from EVm_DisconPinFromSyncBus
    int DisconnectPinsFromSyncBus(const char *syncrefName, const PinML& pins)
    {
        if(debug_xs_sb_exec)
            std::cout << "DisconnectPinsFromSyncBus (syncrefName = \"" << syncrefName 
                      << "\", pins = \"" << pins.GetName() << "\")" << std::endl;

        ev_multi_int lineData;

        // Find the line data first:
        int status = GetSyncLines(syncrefName, pins, lineData);
        if (status != DMSD_OK) 
            return DMSD_ERROR;

        for (PinMLIter pitr = pins.Begin(); !pitr.End(); ++pitr) {
            EV_Pgid pgid = UTL_GetPgidFromPinM(*pitr);
            MSD_STATUS sts = EVm_DisconnectChanFromSyncBus (pgid, lineData);
            if(sts != MSD_OK) {
                std::stringstream msg;
                msg << "DisconnectPinsFromSyncBus: EVm_DisconnectChanFromSyncBus failed.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
                return DMSD_NO_SYNCREF;
            }

            if (sts != MSD_OK) 
                return DMSD_ERROR;
        }
        return DMSD_OK;
    }

    //------------------------------------------------------------------------------
    // Pattern mode service for ConnectSyncRefs(burst) and ConnectSyncRefs(pat)
    bool DoConnectSyncRefs(int loaderId)
    {
        bool retStatus = true;

        // Connect the local syncbus line of pattern base trigger of
        // current active syncref table to global syncbus line:
        int status =  ConnectPatternTriggerLocalLineToGlobalLine (loaderId);
        retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConSyncs_P]);

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // Pin mode service for ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
    bool DoConnectSyncRefTrigger(const StringS &syncRef, const PinM& pin, const DigitalCmpPathS& cmpPath,
                                 const EdgeTypeS& edgeType, const DigitalTriggerModeS& triggerMode)
    {
        bool retStatus = true;
        char errMsg[400];
        EV_Pgid pgid;

        ev_multi_int cageLine = -1;

        // check parameters
        // SPR144158 Trigger pin must be identical to the Syncref source pin
        PinML syncrefSrcPin = UTLSyncReferenceSupport::GetSourcePins(syncRef);
        if (pin.Valid() && pin == syncrefSrcPin[0]) {
            pgid = UTL_GetPgidFromPinML(PinML(pin));
        }
        else {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_ConPinRefTrg], "Pin");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            retStatus = false;
        }

        if (retStatus && InPatSetupScope())
        {
            // get the sync line data
            int status = GetSyncLines (syncRef, PinML(pin), cageLine);
            if (retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConPinRefTrg]))
            {
                MSD_SYNCBUS_SRC      compch   = (cmpPath == DIGITAL_CMP_VOH) ? MSD_SYNCBUS_VOH : MSD_SYNCBUS_VOL;
                MSD_SYNCBUS_SLOPE    trgslope = (edgeType == EDGE_RISING) ? MSD_SYNCBUS_RISING : MSD_SYNCBUS_FALLING;
                MSD_SYNCBUS_FRONTEND trgfe    = MSD_SYNCBUS_PULSE;
                if (triggerMode == DIGITAL_TRIGGER_PULSE)           trgfe = MSD_SYNCBUS_PULSE;
                else if (triggerMode == DIGITAL_TRIGGER_EDGE)       trgfe = MSD_SYNCBUS_EDGE;
                else if (triggerMode == DIGITAL_TRIGGER_LATCH)      trgfe = MSD_SYNCBUS_LATCH;

                // Connect Pec to local syncbus.
                // Connection from local to global syncbus is done as an entry object execution.
                status = EVm_ConnectChanToSyncTrg (pgid, compch, trgslope, trgfe, cageLine);
                retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConPinRefTrg]);
                if(retStatus && (triggerMode == DIGITAL_TRIGGER_LATCH)) {
                    status = EVm_SetupTmbdLatch (pgid, cageLine);
                    retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConPinRefTrg]);
                }
            }
        }

        if (retStatus)
        {
            // add entry to syncRef map
            DigitalSyncRefInfoStruct &pinInfo = ConcurrentCache::Instance().GetPinSyncInfoStruct(syncRef);
            pinInfo.TriggerPin = pin;
            pinInfo.TriggerCmpPath = cmpPath;
            pinInfo.TriggerEdgeType = edgeType;
            pinInfo.TriggerMode = triggerMode;
        }

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // Pin mode service for ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType)
    bool DoConnectSyncRefClock(const StringS &syncRef, const PinM& pin,
                               const DigitalCmpPathS& cmpPath, const EdgeTypeS& edgeType)
    {
        bool retStatus = true;
        char errMsg[400];

        // check parameters
        if (!pin.Valid())
        {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_ConPinRefClk], "Pin");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            return false;
        }

        // Clock pin must be in the same crate as the Syncref source pin
        PinML syncRefSrcPins = UTLSyncReferenceSupport::GetSourcePins(syncRef);
        PinM  syncRefSrcPin  = syncRefSrcPins[0];

        IntM syncRefSrcPinSlot = syncRefSrcPin.GetSlotNumber();
        IntM clockPinSlot      = pin.GetSlotNumber();

        IntM syncRefSrcPinCrate = GetCrate(syncRefSrcPinSlot);
        IntM clockPinCrate      = GetCrate(clockPinSlot);
                
        if (syncRefSrcPinCrate != clockPinCrate) {
            std::stringstream msg;
            msg << "Warning: Attempt made to perform \"ConnectSyncRefClock()\" with pin \"" << pin 
                << "\" not in the same crate as the SyncRef source pin \"" << syncRefSrcPin << "\"";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
            return false;
        }

        EV_Pgid pgid = UTL_GetPgidFromPinML(PinML(pin));
        ev_multi_int cageLine = -1;

        if (InPatSetupScope())
        {
            // get the sync line data
            int status = GetSyncLines (syncRef, syncRefSrcPins, cageLine); // use SyncRefSrc pins for line
            if (retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConPinRefClk]))
            {
                // Always setup Channel as SYNCBUS Clock source. SPR144158.
                MSD_SYNCBUS_SYSCLK sysClkMode = MSD_SYNCBUS_NOCLK; 
                // If sysclock is YESCLK, then compch and trgslope is ignored as 33MHz clock is on TMBD_ext.
                // If sysclock is NOCLK, then compch and trgslope is effective as channel clock goes to Sync Bus by TMBD
                MSD_SYNCBUS_SRC compch = (cmpPath == DIGITAL_CMP_VOH) ? MSD_SYNCBUS_VOH : MSD_SYNCBUS_VOL;
                MSD_SYNCBUS_SLOPE trgslope = (edgeType == EDGE_RISING) ? MSD_SYNCBUS_RISING : MSD_SYNCBUS_FALLING;

                // Connect Pec to local syncbus.
                // Connection from local to global syncbus is done as an entry object execution.
                status = EVm_ConnectChanToSyncClk (pgid, compch, trgslope, sysClkMode, cageLine); // use clock pin pgid for connection
                retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConPinRefTrg]);
            }
        }

        if (retStatus)
        {
            // add entry to syncRef map
            DigitalSyncRefInfoStruct& pinInfo = ConcurrentCache::Instance().GetPinSyncInfoStruct(syncRef);
            pinInfo.ClockPin = pin;
            pinInfo.ClockCmpPath = cmpPath;
            pinInfo.ClockEdgeType = edgeType;
        }

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // service for DisconnectSyncRefs() for both Pin and Pattern mode
    bool DoDisconnectSyncRefs()
    {
        bool retStatus = true;
        char errMsg[400];

        if (InPatSetupScope())
        {
            // disconnect all pattern-based SyncRefs
            // if no connections have been made ignore that condition
            int status = DisconnectPatternTriggerLocalLineFromGlobalLine();

            // disconnect all pin-based SyncRefs
            PinSyncInfoMap &pinSyncInfoMap = ConcurrentCache::Instance().GetPinSyncInfoMap();
            for (PinSyncInfoMap::iterator mapIter = pinSyncInfoMap.begin(); mapIter != pinSyncInfoMap.end(); mapIter++)
            {
                const StringS& syncRef = mapIter->first;
                if (syncRef.Valid())
                {
                    PinML pins = UTLSyncReferenceSupport::GetSourcePins(syncRef);
                    if (pins.Valid())
                    {
                        status = DisconnectPinsFromSyncBus (syncRef, pins);
                        retStatus &= CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_DisconnectAll]);
                    }
                }
            }
            pinSyncInfoMap.clear();
        }

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // service for DisconnectSyncRef(SyncRef) for Pin based syncrefs
    bool DoDisconnectSyncRef(const StringS &syncRef)
    {
        bool retStatus = true;
        char errMsg[400];

        // check parameters
        if (InPatSetupScope())
        {
            PinML pins = UTLSyncReferenceSupport::GetSourcePins(syncRef);
            if (!pins.Valid())
            {
                sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_DiscSyncRef], "Source Pins");
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
                retStatus = false;
            }
            else {
                int status = DisconnectPinsFromSyncBus (syncRef, pins);
                if (retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_DiscSyncRef]))
                {
                    // remove entry from syncRef map
                    PinSyncInfoMap &pinSyncInfoMap(ConcurrentCache::Instance().GetPinSyncInfoMap());
                    PinSyncInfoMap::iterator mapIter = pinSyncInfoMap.find(syncRef);
                    if (mapIter != pinSyncInfoMap.end())
                        pinSyncInfoMap.erase(mapIter);
                }
            }
        }

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // Pin mode service for ClearSyncRefTriggerLatch (syncRef)
    bool DoClearSyncRefTriggerLatch(const StringS &syncRef)
    {
        bool retStatus = true;
        char errMsg[400];
        EV_Pgid pgid;

        // check parameters
        PinML pins = UTLSyncReferenceSupport::GetSourcePins(syncRef);
        if (!pins.Valid())
        {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_ClearLatch], "Source Pins");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            retStatus = false;
        }
        else
            pgid = UTL_GetPgidFromPinML(pins);

        if (retStatus && InPatSetupScope())
        {
            // get the sync line data
            ev_multi_int32 lineData = -1;     // trigger line used for Latch mode
            PinML pins = UTLSyncReferenceSupport::GetSourcePins(syncRef);
            int status  = GetSyncLines (syncRef, pins, lineData);
            if (retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ClearLatch]))
            {
                status = EVm_SetupTmbdLatch (pgid, lineData);
                retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ClearLatch]);
            }
        }

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // service for ConnectFlag(Flag, syncRef)
    bool DoConnectFlag(const DigitalFlagS& flag, const StringS &syncRef)
    {
        char errMsg[400];
        bool retStatus = true;

        // check parameters
        if (flag != DIGITAL_FLAG_GF)
        {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_ConSyncFlag], "Flag");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            retStatus = false;
        }

        if (retStatus && InPatSetupScope())
        {
            // the following is adapted from connect_digital_pattern_msdicongf_s():

            // get the global flag sync bus line
            ev_multi_int32 globalLine;
            int status = GetGlobalFlagLines (syncRef, globalLine);
            if (retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConSyncFlag]))
            {
                status = EVm_GlobalSyncBusLineToGlobalFlag (globalLine, true, EV_CURTP->GetActiveSites());
                retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_ConSyncFlag]);
            }
        }

        if (retStatus)
            ConcurrentCache::Instance().SetCachedFlagName(syncRef); // set locally cached value

        return retStatus;
    }

    //------------------------------------------------------------------------------
    // service for DisconnectFlag(Flag)
    bool DoDisconnectFlag(const DigitalFlagS& flag)
    {
        char errMsg[400];
        bool retStatus = true;

        if (flag != DIGITAL_FLAG_GF)
        {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_DiscSyncFlag], "Flag");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            retStatus = false;
        }

        if (retStatus && InPatSetupScope())
        {
            int status = EVm_DisablePatternGlobalFlagOnSync();
            retStatus = CheckStatus(SB_SRVS_Status(status), SYNCREF_FunctionName[SB_EXEC_DiscSyncFlag]);
        }

        if (retStatus)
            ConcurrentCache::Instance().SetCachedFlagName(UTL_VOID); // clear locally cached value

        return retStatus;
    }

} // end namespace

//------------------------------------------------------------------------------
// Properties classes
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// XS_SB_EXEC Property
//------------------------------------------------------------------------------
class XS_SB_EXEC : public  UTL_PROPERTY_STRUCT
{
public:
    XS_SB_EXEC () : UTL_PROPERTY_STRUCT(
                        DIGITAL_PR_SB_EXEC,
                        (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS |
                                                    UTL_PROPERTY_WITHOUT_CACHE))
    {
        debug_xs_sb_exec = (getenv("DEBUG_XS_SB_EXEC") != NULL);
    }

    void Read(UTL_GENERIC_STRUCT & value);
    void Write(const UTL_GENERIC_STRUCT & value);
    bool Validate(const UTL_GENERIC_STRUCT& value) const;
};

//------------------------------------------------------------------------------
void XS_SB_EXEC::Read(UTL_GENERIC_STRUCT& value)
{
    char errMsg[400];
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*)&value);

    switch(pValue->Task)
    {
     case SBTask_GetFlagSyncRef :  // task 14, GetFlagSyncRef(flag)
     {
        if (pValue->Flag != DIGITAL_FLAG_GF)
        {
            sprintf(errMsg, SB_ErrorFormat[SB_Error_Param], SYNCREF_FunctionName[SB_EXEC_GetFlagSyncRef], "Flag");
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errMsg);
            break;
        }
        pValue->FlagSyncRef = ConcurrentCache::Instance().GetCachedFlagName(pValue->SyncRef);
     }
     break;
     default:
     {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, SB_ErrorFormat[SB_Error_Invalid]);
     }
     break;
    }
}

//------------------------------------------------------------------------------
void XS_SB_EXEC::Write(const UTL_GENERIC_STRUCT& value)
{
    char errMsg[400];
    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*)&value);

    switch(pValue->Task)
    {
     case SBTask_ConSyncRefs :   // task 1, ConnectSyncRefs(Burst) task 2, ConnectSyncRefs(Pat)
     {
         DoConnectSyncRefs(pValue->BurstLoaderID);
     }
     break;
     case SBTask_ConPinRefTrg :    // task 5, ConnectSyncRefTrigger(SyncRef, Pin, CmpPath, EdgeType, TriggerMode)
     {
         DoConnectSyncRefTrigger(pValue->SyncRef, pValue->Pin, pValue->CmpPath, pValue->EdgeType, pValue->TriggerMode);
     }
     break;
     case SBTask_ConPinRefClk :    // task 6, ConnectSyncRefClock(SyncRef, Pin, CmpPath, EdgeType)
     {
         DoConnectSyncRefClock(pValue->SyncRef, pValue->Pin, pValue->CmpPath, pValue->EdgeType);
     }
     break;
     case SBTask_DisconnectAll :    // task 7, DisconnectSyncRefs()
     {
         DoDisconnectSyncRefs();
     }
     break;
     case SBTask_DiscSyncRef :     // task 8, DisconnectSyncRef(SyncRef)
     {
         DoDisconnectSyncRef(pValue->SyncRef);
     }
     break;
     case SBTask_ConSyncFlag :     // task 9, ConnectFlag(Flag, SyncRef)
     {
         DoConnectFlag(pValue->Flag,  pValue->SyncRef);
     }
     break;
     case SBTask_DiscSyncFlag :     // task 10, DisconnectFlag(Flag)
     {
         DoDisconnectFlag(pValue->Flag);
     }
     break;
     case SBTask_ClearLatch :     // task 13, ClearSyncRefTriggerLatch(syncRef)
     {
         DoClearSyncRefTriggerLatch(pValue->SyncRef);
     }
     break;
     default:
     {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, SB_ErrorFormat[SB_Error_Invalid]);
     }
     break;
    }
}

//------------------------------------------------------------------------------
bool XS_SB_EXEC::Validate(const UTL_GENERIC_STRUCT& value) const
{
    bool retStatus = true;

    UTL_DigitalSyncRefStruct* pValue((UTL_DigitalSyncRefStruct*)&value);

    if ((retStatus = pValue->CheckData()) == false)
       pValue->SetStatus(SB_STATE_STATUS_ERROR_STATE);

    return retStatus;
}

//------------------------------------------------------------------------------
void XS_DIGITAL_DRIVER::InitializeSync()
{
    pMan = GetPropertyManager();
    // RegisterProperty calls should start here.
    RegisterProperty (new XS_SB_EXEC ());
}
