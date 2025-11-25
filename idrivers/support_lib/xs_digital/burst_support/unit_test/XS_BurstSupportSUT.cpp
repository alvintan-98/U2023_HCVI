#include "unit_test/LtxSutMacros.h"
#include "RunTimeData.hxx"
#include "UTL_ModelInterface.h"
#include "PWTResolver.h"
#include "XS_WFCompiler.h"
#include "TIPattern.hxx"
#include "XS_PatternExec.h"

#define _BurstLoader 1
#define _PatternExec 0
#define _BurstLoaderEvent 1

#if _BurstLoader
TEST(BurstLoader)
{
    const char *patterns[] = { "VPatA", "VPatDPM" };

    // run the PWT resolver
    PWTResolver::Instance()->Submit("VPSA");
    PWTResolver::Instance()->Execute();

    int numPatterns = sizeof(patterns) / sizeof (const char *);
    for (int i = 0; i < numPatterns; i++)
    {
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol (patterns[i], EV_TI_PATTERN);
        CHECK(tipat != NULL);
        if (!tipat) continue;

        static const char *XS_DIGITAL_PATTERN_TYPE = "FX";
        unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId(XS_DIGITAL_PATTERN_TYPE);
        vector<int> XS_PatternLVIdArray;
        UTLPatternSupport patSupport(tipat->GetTIPatternID());
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        // Iterate digital slices
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            // get the XS version of the pattern, if any
            UTLPatternType cpatType(XS_CPM_PAT, digital_typeid, (*dsIter).GetDataRatio());
            UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, (*dsIter).GetDataRatio());
            UTLInstrPatVarSupport cpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, cpatType);
            UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
            if (cpat_translv.Valid())
            {
                XS_PatternLVIdArray.push_back (cpat_translv.GetID());
                cout << __PRETTY_FUNCTION__ << " found CPM pattern " << patSupport.GetName() << " id=" << cpat_translv.GetID() << endl;
            }
            if (dpat_translv.Valid())
            {
                XS_PatternLVIdArray.push_back (dpat_translv.GetID());
                cout << __PRETTY_FUNCTION__ << " found DPM pattern " << patSupport.GetName() << " id=" << dpat_translv.GetID() << endl;
            }        
        } // for

        // Make sure all of the CPM and DPM patterns have PIDs and Physical Addresses
        for ( vector<int>::iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (*it);
            CHECK(xs_patternlv_ptr != NULL);
            if (xs_patternlv_ptr == NULL)
                continue;
            int physicalAddress = xs_patternlv_ptr->GetPhysicalAddr();
            CHECK(physicalAddress >= 0);
            int pid = xs_patternlv_ptr->GetPID();
            CHECK(pid > 0);
            cout << xs_patternlv_ptr->GetName() << " PhysAddr=" << physicalAddress << " PID=" << pid << endl;
        }
    }
}
#endif

#if _PatternExec
TEST(PatternExec)
{
    const char *patterns[] = { "VPatDPM" };

    // run the PWT resolver
    PWTResolver::Instance()->Submit("VPSA");
    PWTResolver::Instance()->Execute();

    int numPatterns = sizeof(patterns) / sizeof (const char *);
    for (int i = 0; i < numPatterns; i++)
    {
        EVO_TIPattern *tipat = (EVO_TIPattern *)TR_FindSymbol (patterns[i], EV_TI_PATTERN);
        CHECK(tipat != NULL);
        if (!tipat) continue;

        static const char *XS_DIGITAL_PATTERN_TYPE = "FX";
        unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId(XS_DIGITAL_PATTERN_TYPE);
        vector<int> XS_PatternLVIdArray;
        UTLPatternSupport patSupport(tipat->GetTIPatternID());
        UTLDigitalSliceIter dsIter = patSupport.GetDigitalSliceIter();
        // Iterate digital slices
        for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
            // get the XS version of the pattern, if any
            UTLPatternType dpatType(XS_DPM_PAT, digital_typeid, (*dsIter).GetDataRatio());
            UTLInstrPatVarSupport dpat_translv = patSupport.GetTranslatedPatternVar(*dsIter, dpatType);
            if (dpat_translv.Valid())
            {
                XS_PatternLVIdArray.push_back (dpat_translv.GetID());
                cout << __PRETTY_FUNCTION__ << " found DPM pattern " << patSupport.GetName() << " id=" << dpat_translv.GetID() << endl;
            }        
        } // for

        // Make sure all of the DPM patterns have PIDs and Physical Addresses
        for ( vector<int>::iterator it = XS_PatternLVIdArray.begin (); it < XS_PatternLVIdArray.end (); it++) {
            XS_PatternLV *xs_patternlv_ptr = XS_PatternLVManager::Instance () -> GetPatternLV (*it);
            CHECK(xs_patternlv_ptr != NULL);
            if (xs_patternlv_ptr == NULL)
                continue;
            int physicalAddress = xs_patternlv_ptr->GetPhysicalAddr();
            CHECK(physicalAddress >= 0);
            int pid = xs_patternlv_ptr->GetPID();
            CHECK(pid > 0);
            cout << xs_patternlv_ptr->GetName() << " PhysAddr=" << physicalAddress << " PID=" << pid << endl;


            const UTL::StringS BurstName(xs_patternlv_ptr->GetName());
            const UTL::StringS MethodName("TEST(PatternExec)");
            int task(UTL_BURST_TEST);
            bool dlog_enable(true);
            unsigned int burstId(UTLBurstExecSupport::ActivateBurst(BurstName, MethodName, task, dlog_enable));

            XS_FX_PatternExec* xs_pattern_exec_ptr = XS_PatternExecMgr::Instance()->GetPatternExec(burstId);
            CHECK(xs_pattern_exec_ptr != NULL);
            if (xs_pattern_exec_ptr == NULL)
                continue;
            
            // case UTL_BURST_START:             patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, dummy,  XS_EXEC_PHASE_1);
            // case UTL_BURST_EXEC:              patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, dummy,  XS_EXEC_ALL_PHASES, true);
            // case UTL_BURST_TEST:     result = patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, result, XS_EXEC_ALL_PHASES);
            // case UTL_BURST_CAP_FAIL: 
            // case UTL_BURST_CAP_ALL:
            // default:                          patExec -> Execute(XS_TS_ExecFullCONT, dbl_timeout, dummy,  XS_EXEC_ALL_PHASES, true);

            // bool XS_FX_PatternExec::Execute (XS_TS_ExecMode PatExecMode, double timeout, TMResultM& BurstResult, XS_ExecPhase phase, bool disable_dlog)

            XS_TS_ExecMode PatExecMode(XS_TS_ExecFullCONT);
            double timeout(1.0);
            TMResultM BurstResult;
            XS_ExecPhase Phase(XS_EXEC_ALL_PHASES);
            bool disable_dlog(!dlog_enable);

            bool status  = xs_pattern_exec_ptr -> Execute(PatExecMode, timeout, BurstResult, Phase, disable_dlog);
            xs_pattern_exec_ptr -> DebugDump(stdout, 0);
        }
    }
}
#endif

#if _BurstLoaderEvent
TEST(BurstLoaderEvent)
{
    // run the PWT resolver
    PWTResolver::Instance()->Submit("VPSA");
    PWTResolver::Instance()->Execute();

    EVO_PatSetup *evoPatSetup = (EVO_PatSetup *)TR_FindSymbol("VPSA");
    CHECK(evoPatSetup != NULL);

    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_PATTERN_INFO,         0, 0);
    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_PATTERN_TYPE_SUMMARY, 0, 0);
    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_PATTERN_RES_SUMMARY,  0, 0);
    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_BURST_TYPE_SUMMARY,   0, 0);
    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_BURST_RES_SUMMARY,    0, 0);
    UTL_BurstLoaderEvent(UTL_BL_SUBMIT_FREE_USAGE_INFO,      0, 0);
    UTL_BurstLoaderEvent(UTL_BL_DEBUG_DUMP,                  0, 0);
}

#endif

bool SetupForTests()
{
    SharedMemory::lock shmLock;
    UTL_GateModelDriverCalls(false);
    Loadboard* lb = (Loadboard *)TR_FindSymbol("FVLB1_Generic_Site1_0000_Site2_0032_Site3_0064_Site4_0096", EV_LOADBOARD);
    if (lb != NULL)
        EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

    EVO_PatSetup::CheckAndBindPatterns(TRUE);
    SetUnitTestCheckAdvisory(true);
    // Generate WFCompiler translation tables and report hardware types
    XS::WFCompilerManager *WCM = XS::WFCompilerManager::instance();
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    std::vector<int> hwtypes(2);
    hwtypes[0] = RM -> GetHardwareType("FX1");
    hwtypes[1] = RM -> GetHardwareType("FX2");
    WCM -> GenTranslationTables(hwtypes);

    return true;
}

bool PresetupPattern()
{
    CompilePatterns("XS_BurstSupportSUT.una", "XS");
    EVM_PinModes::InitializeEnum();
    return true;
}

// *****************************************************************************

LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("XS_BurstSupportSUT.una", PresetupPattern, SetupForTests);



