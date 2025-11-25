////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      GX1D96MixDigitalTestLIB.cpp
//
// Description:
//      Hardware unit test for testing mixed digital GX1 and D96 operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
#include <API/DPS16.h>
#include <CInstrumentManager.h>

#include <unit_test/LtxUtso.h>
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "config/phx_gx1/GX1Globals.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

// Set the environment variable GX1D96MixDigitalHUT_DEBUG before executing the test. (e.g., $ setenv GX1D96MixDigitalHUT_DEBUG 0x1; GX1D96MixDigitalTestHUT.ut)
// BIT_16 = 0x00010000 - To enable DUMP_DATALOG_STRUCTS
// BIT_17 = 0x00020000 - To enable DUMP_CAPTURE_STRUCTS
// BIT_18 = 0x00040000 - To enable DUMP_UNISON_STRUCTS

// ---------------------------------------------------------------------------

namespace {
    unsigned int DUMP_DATALOG_STRUCTS = 0x00010000;
    unsigned int DUMP_CAPTURE_STRUCTS = 0x00020000;
    unsigned int DUMP_UNISON_STRUCTS  = 0x00040000;

    unsigned int RUN_D96              = 0x00000001;
    unsigned int RUN_GX1              = 0x00000002;
    unsigned int RUN_Mix              = 0x00000004;
    unsigned int RUN_Trig             = 0x00000008;
    unsigned int RUN_Skip             = 0x00000010;
    unsigned int ENABLE_SYSTEM_CHECK  = 0x00000020;

    unsigned int hut_debug_code = 0;

/////////////////////////////////////////////////////////////////////////////////////////
    const IntS  MaxFails = 50;

    const int32 Num_D96_Pins = 32;      

    const int32 PatternD96_Pass_CycleCount = 32;
    const int32 PatternD96_Pass_CycleCount_inhibit = 0;

    const int32 PatBurstD96_Pass_Stop_Count = 17;

    const int32 PatternD96_Fail_CycleCount = 53;
    const int32 PatternD96_Fail_CycleCount_StopOnFail = 6;
    const int32 PatternD96_Fail_CycleCount_IgnoreFail = 8;

    const int32 PatternD96_Fail_Ignore_Count = 6;

    const int32 PatternD96_Fail_NumFailCycleCount = 5; // (6,8,11,12,49)
    const int32 PatternD96_Fail_NumFailCycleCount_IgnoreFail = 4; // (8,11,12,49)

    const int32 PatternD96_DspSend_Parallel_CycleCount = 143;
    const int32 PatternD96_DspCapture_Parallel_CycleCount = 127;
    const int32 PatternD96_DspSendCapture_Parallel_CycleCount = 143;

    const int32 PatternD96_DspSend_Serial_CycleCount = 175;
    const int32 PatternD96_DspCapture_Serial_CycleCount = 191;
    const int32 PatternD96_DspSendCapture_Serial_CycleCount = 175;

    const int32 PatternD96_Scan_CycleCount = 112;
    const int32 PatternD96_Scan_NumFailCycleCount = 10; 

    const int32 PatternD96_Loop_CycleCount = 1632;
    const int32 PatternD96_Loop_CycleCount_Modified = 3332;

    const int32 PatternD96_CLoop_CycleCount = 192;

    const int32 PatternD96_CpuLoop2_CycleCount_min = 646;

    const int32 PatternD96_RptCpu_CycleCount_min = 54; // (53 + atleast 1 cycle exercised by RPT_CPU)

    const int32 PatternD96_NestedLoop_CycleCount = 34811;

    const int32 PatternD96_MatchLoop_CycleCount_Pass = 239;
    const int32 PatternD96_MatchLoop_CycleCount_Timeout = 216;

    const int32 PatternD96_MatchLoop_StopOnFail_CycleCount = 112;

    const int32 PatternD96_TrigPin_CycleCount = 101;

    const int32 PatternD96_Flag_CycleCount = 13;
    const int32 PatternD96_Flag_CycleCount_inhibit = 19;

/////////////////////////////////////////////////////////////////////////////////////////
    const int32 Num_GX1_Pins = 32;  
    const int32 GX1_StopOnFail_Res = 1;

    const int32 PatternGX1_Pass_CycleCount = 32;
    const int32 PatternGX1_Pass_CycleCount_inhibit = 0;

    const int32 PatBurstGX1_Pass_Stop_Count = 29;

    const int32 PatternGX1_Fail_CycleCount = 47;
    const int32 PatternGX1_Fail_CycleCount_StopOnFail = 15;   
    const int32 PatternGX1_Fail_CycleCount_IgnoreFail = 17;

    const int32 PatternGX1_Fail_OverflowCycleCount = 1146;

    const int32 PatternGX1_Fail_Ignore_Count = 15;

    const int32 PatternGX1_Fail_NumFailCycleCount = 13; // (15,17,19,20,24,28,29,30,33,37,39,41,43)
    const int32 PatternGX1_Fail_NumFailCycleCount_IgnoreFail = 12; // (17,19,20,24,28,29,30,33,37,39,41,43)

    const int32 PatternGX1_Fail_Overflow_NumFailCycleCount = 1023;

    const int32 PatternGX1_DspSend_Parallel_CycleCount = 239;
    const int32 PatternGX1_DspCapture_Parallel_CycleCount = 33;
    const int32 PatternGX1_DspSendCapture_Parallel_CycleCount = 239;

    const int32 PatternGX1_DspSend_Serial_CycleCount = 268;
    const int32 PatternGX1_DspCapture_Serial_CycleCount = 94;
    const int32 PatternGX1_DspSendCapture_Serial_CycleCount = 268;

    const int32 PatternGX1_RegSend_Parallel_CycleCount = 271;
    const int32 PatternGX1_RegSend_Serial_CycleCount = 285;
    const int32 PatternGX1_RegSendDspCapture_Parallel_CycleCount = 271;
    const int32 PatternGX1_RegSendDspCapture_Serial_CycleCount = 285;

    const int32 PatternGX1_Scan_CycleCount = 202;
    const int32 PatternGX1_Scan_NumFailCycleCount = 10; 

    const int32 PatternGX1_Loop_CycleCount = 1632;
    const int32 PatternGX1_Loop_CycleCount_Modified = 3332;

    const int32 PatternGX1_CLoop_CycleCount = 131;

    const int32 PatternGX1_CpuLoop2_CycleCount_min = 1544;

    const int32 PatternGX1_RptCpu_CycleCount_min = 48; // (47 + atleast 1 cycle exercised by RPT_CPU)

    const int32 PatternGX1_NestedLoop_CycleCount = 52785;

    const int32 PatternGX1_MatchLoop_CycleCount_Pass = 288;
    const int32 PatternGX1_MatchLoop_CycleCount_Timeout = 267;

    const int32 PatternGX1_MatchLoop_StopOnFail_CycleCount = 258; // GX1 firmware has +1 resolution for StopOnFail

    const int32 PatternGX1_TrigPin_CycleCount = 100;

    const int32 PatternGX1_Flag_CycleCount = 13;
    const int32 PatternGX1_Flag_CycleCount_inhibit = 19;

/////////////////////////////////////////////////////////////////////////////////////////
    const int32 Num_Mix_Pins = (Num_D96_Pins + Num_D96_Pins); 

    const int32 PatternMix_Pass_CycleCount = (6+101+6+31*101+4); // 3248;
    const int32 PatternMix_Pass_CycleCount_inhibit = 0;

    const int32 PatternMix_Pass_Stop_Count = 80;

    const int32 PatternMix_Fail_D96_CycleCount = 76;
    const int32 PatternMix_Fail_D96_CycleCount_StopOnFail = 48;  // fail on D96 pins Only
    const int32 PatternMix_Fail_D96_Ignore_Count = 48;

    const int32 PatternMix_Fail_GX1_CycleCount = 76;
    const int32 PatternMix_Fail_GX1_CycleCount_StopOnFail = 9+1; // fail on GX1 pins Only  GX1 FW has +1 resolution for StopOnFail
    const int32 PatternMix_Fail_GX1_Ignore_Count = 9;

    const int32 PatternMix_Fail_CycleCount = 76;
    const int32 PatternMix_Fail_CycleCount_inhibit = 0;
    const int32 PatternMix_Fail_CycleCount_StopOnFail = 19;  // fail on D96 & GX1 pins
    const int32 PatternMix_Fail_Ignore_Count = 36;

    const int32 PatternMix_Fail_NumFailCycleCount = 7; //  (19,28,36,43,51,60,67)
    const int32 PatternMix_Fail_NumFailCycleCount_IgnoreFail = 4; // (43,51,60,67)

    const int32 PatternMix_DspSend_Parallel_D96_CycleCount = 255;
    const int32 PatternMix_DspSend_Parallel_GX1_CycleCount = 255;
    const int32 PatternMix_DspSend_Parallel_CycleCount = 255;

    const int32 PatternMix_DspCapture_Parallel_D96_CycleCount = 287;
    const int32 PatternMix_DspCapture_Parallel_GX1_CycleCount = 287;
    const int32 PatternMix_DspCapture_Parallel_CycleCount = 287;

    const int32 PatternMix_DspSend_Serial_D96_CycleCount = 253;
    const int32 PatternMix_DspSend_Serial_GX1_CycleCount = 253;
    const int32 PatternMix_DspSend_Serial_CycleCount = 253;

    const int32 PatternMix_DspCapture_Serial_D96_CycleCount = 348;
    const int32 PatternMix_DspCapture_Serial_GX1_CycleCount = 225;
    const int32 PatternMix_DspCapture_Serial_CycleCount = 317;

    const int32 PatternMix_RegSend_Parallel_GX1_CycleCount = 287;
    const int32 PatternMix_RegSend_Serial_GX1_CycleCount = 316;
    const int32 PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount = 271;
    const int32 PatternMix_RegSendDspCapture_Serial_GX1_CycleCount = 287;

    const int32 PatternMix_DspSendCapture_Parallel_D96_CycleCount = 239;
    const int32 PatternMix_DspSendCapture_Serial_D96_CycleCount = 255;

    const int32 PatternMix_DspSendCapture_Parallel_GX1_CycleCount = 239;
    const int32 PatternMix_DspSendCapture_Serial_GX1_CycleCount = 255;

    const int32 PatternMix_DspSendCapture_Parallel_CycleCount = 239;
    const int32 PatternMix_DspSendCapture_Serial_CycleCount = 255;

    const int32 PatternMix_RegSendCapture_Parallel_GX1_CycleCount = 271;
    const int32 PatternMix_RegSendCapture_Serial_GX1_CycleCount = 287;

    const int32 PatternMix_Scan_D96_CycleCount = 228;
    const int32 PatternMix_Scan_D96_NumFailCycleCount = 14; 

    const int32 PatternMix_Scan_GX1_CycleCount = 328;
    const int32 PatternMix_Scan_GX1_NumFailCycleCount = 16; 

    const int32 PatternMix_Scan_CycleCount = 328;
    const int32 PatternMix_Scan_NumFailCycleCount = 16; 

    const int32 PatternMix_Loop_CycleCount = (6+101+6+31*101+4); // 3248;
    const int32 PatternMix_Loop_CycleCount_Modified = PatternMix_Loop_CycleCount+200+31*100; // 6548

    const int32 PatternMix_CLoop_CycleCount = (6+101+6+16+1+14*26+4); // 498;

    const int32 PatternMix_CpuLoop2_CycleCount_min = 647;

    const int32 PatternMix_NestedLoop_CycleCount = 22640;

    const int32 PatternMix_MatchLoop_CycleCount_Pass = 328;
    const int32 PatternMix_MatchLoop_CycleCount_Timeout = 312;

    const int32 PatternMix_MatchLoop_StopOnFail_CycleCount_D96 = 108;
    const int32 PatternMix_MatchLoop_StopOnFail_CycleCount_GX1 = 111;

    const int32 PatternMix_TrigPin_CycleCount = 101;

    const int32 PatternMix_Flag_CycleCount = 113;
    const int32 PatternMix_Flag_CycleCount_inhibit = 35;

    bool systemFail = false;

    TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, FloatS FI2)
    {
        TMResultM test_result = TM_PASS;
        TMResultM local_result = TM_PASS;

        DatalogFilterS saved_dlog_filter = TestProg.GetDatalogFilter();
        if (saved_dlog_filter == DATALOG_FILTER_OFF) {
            TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
        }
        if (FI1 == UTL_VOID)
            FI1 = 1 mA;
        if (FI2 == UTL_VOID)
            FI2 = 25 mA;
        std::stringstream forceCurrentInfo;
        forceCurrentInfo << "CheckConnectionResistance(FromPins = " << FromPins << ", ToPins = " << ToPins << ", LoLimit = " << LoLimit << ", HiLimit = " << HiLimit << ", FI1 = " << FI1 << ", FI2 = " << FI2 << ")";
        DLOG.DebugText(forceCurrentInfo.str().c_str());

        // Set all pins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(FromPins + ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(FromPins + ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (FromPins + ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(FromPins + ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins + ToPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI1;
        FloatM simValue1(2.5*FI1); // 2.5*1 mA = 2.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI1, simValue1);
        FloatM1D expVminValAtFI1(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI1(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, 1000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI1, expVminValAtFI1, expVmaxValAtFI1, "V", "CheckConnectionResistance() - ResultsAtFI1", "FailConnection", UTL_VOID, -11001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI1");
        }

        // Setup for FromPins (2nd measurement)
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 50 mA, 5.7 V, -1 V);
        TIME.Wait(200e-3);
        VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
        FloatM1D ResultsAtFI2;
        FloatM simValue2(2.5*FI2); // 2.5*25 mA=62.5 mV
        VI.ReadMeasureAverage(FromPins, ResultsAtFI2, simValue2);
        FloatM1D expVminValAtFI2(FromPins.GetNumPins(), -0.5);
        FloatM1D expVmaxValAtFI2(FromPins.GetNumPins(), +0.5);
        local_result = DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, 2000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, ResultsAtFI2, expVminValAtFI2, expVmaxValAtFI2, "V", "CheckConnectionResistance() - ResultsAtFI2", "FailConnection", UTL_VOID, -12001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - ResultsAtFI2");
        }

        // Compute the resitance
        FloatM1D Resistance(FromPins.GetNumPins(), 0);
        Resistance = (ResultsAtFI2 - ResultsAtFI1) / (FI2 - FI1);
        FloatM1D expRminVal(FromPins.GetNumPins(), LoLimit);
        FloatM1D expRmaxVal(FromPins.GetNumPins(), HiLimit);
        local_result = DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, 3000, ER_PASS, false);
        if ((local_result != TM_PASS) || (saved_dlog_filter != DATALOG_FILTER_OFF)) {
            DLOG.Value(FromPins, Resistance, expRminVal, expRmaxVal, "ohm", "CheckConnectionResistance() - Resistance", "FailConnection", UTL_VOID, -13001, ER_PASS, true);
        }
        test_result = DLOG.AccumulateResults(test_result, local_result);
        if ((RunTime.BreakpointActive("OnFail") && local_result.AnyEqual(TM_FAIL)) || RunTime.BreakpointActive("AfterTest")) {
            StringS eventStr = RunTime.BreakpointActive("AfterTest")?"AfterTest":"OnFail";
            RunTime.Breakpoint(eventStr,"CheckConnectionResistance - Resistance");
        }

        // Disconnect the VI
        VI.Disconnect(FromPins + ToPins);

        // Disconnect the DIGITAL
        DIGITAL.Disconnect(FromPins + ToPins, DIGITAL_DCL_TO_DUT);
        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }
}

// ---------------------------------------------------------------------------

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;

    return (code);
} // htoi ()

//----------------------------------------------------------------------------

static bool IsOnTester() {
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//----------------------------------------------------------------------------

class TestGroupSegmentContext {
public:
    TestGroupSegmentContext(const char* flownode_name);
    ~TestGroupSegmentContext();
private:
    EVO_FlowNode* flow_node_ptr;
    EVO_Test *test_ptr;
};

TestGroupSegmentContext::TestGroupSegmentContext(const char* flownode_name) :
    flow_node_ptr(NULL), test_ptr(NULL)
{
    BaseSymbol *symb1 = TR_FindSymbol(flownode_name);
    bool ret = false;
    if ((symb1 != NULL) && (symb1->GetType() == EV_FLOWNODE)) {
        flow_node_ptr = (EVO_FlowNode *)symb1;
        BaseSymbol *symb2 = flow_node_ptr->GetExecuteObj();
        if (symb2 != NULL) {
            switch (symb2->GetType()) {
                case EV_CTEST:
                case EV_ETEST:
                case EV_UTEST:
                    test_ptr = (EVO_Test *)symb2;
                    // Set the Test Segment Context, at the beginning of TestGroup execution
                    test_ptr->SetTestSegmentContext(true);
                    break;
            }
        }
    }
}

TestGroupSegmentContext::~TestGroupSegmentContext()
{
    if (test_ptr != NULL) {
        // Release the Test Segment Context, at the end of TestGroup execution
        test_ptr->ReleaseTestSegmentContext(true);
    }
}

//----------------------------------------------------------------------------

static utl_HWAttr& getGx1HwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}

//----------------------------------------------------------------------------

static int32 GetGX1CycleCount(const PinML& pins)
{
    LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.SetFilter(getGx1HwAttr());
    const LTXC::Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());
    LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
    reg.setResource(*segItr);
    int32 cycleCount = reg.read(LTXC::PHX_GX1::SEG1::STG::FCC_TSTCB);
    return cycleCount;
}

//----------------------------------------------------------------------------

static int32 GetD96CycleCount()
{
    CSCInstrumentManager* instrMgr = CSCInstrumentManager::getIMInstance();
    int32 cycleCount = instrMgr->getTotalCycleCount();
    return cycleCount;
}

//----------------------------------------------------------------------------

static void DumpArrayOfIntS(const std::string prefix, const ArrayOfIntS& ArrayIntS)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int arrayints_size = ArrayIntS.GetSize();
    std::cout << prefix << "ArrayIntS.GetSize () = " << arrayints_size << ", Data = [ ";
    for (RArrayOfIntSIter iter = ArrayIntS.Begin(); !iter.End(); ++iter) {
        std::cout << *iter << ", ";
    }
    std::cout << "]" << std::endl;
}

//----------------------------------------------------------------------------

static void DumpStringM1D(const std::string prefix, const StringM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        StringS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (StringS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [" << std::endl;
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << prefix << "    [" << ii << "] = >>>>" << SiteData1D[ii] << "<<<<" << std::endl;
        } // for (int ii = 0; ...)
        std::cout << prefix << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpUnsignedM1D(const std::string prefix, const UnsignedM1D& DataM1D)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    SiteIter site_iter = ActiveSites.Begin();
    for (site_iter.Begin (); !site_iter.End (); ++site_iter) {
        SITE site = site_iter.GetValue ();
        std::cout << prefix << "Site : " << site;
        UnsignedS1D SiteData1D = (DataM1D != UTL_VOID) ? DataM1D[site] : (UnsignedS1D)UTL_VOID;
        int SiteData1DSize = (SiteData1D != UTL_VOID) ? SiteData1D.GetSize () : -1;
        std::cout << ", SiteData1D.GetSize () = " << SiteData1DSize << ", Data = [ ";
        for (int ii = 0; ii < SiteData1DSize; ii++) {
            std::cout << SiteData1D[ii] << ", ";
        } // for (int ii = 0; ...)
        std::cout << "]" << std::endl;
    }
}

//----------------------------------------------------------------------------

static void DumpArrayOfUnsignedM1D(const std::string prefix, const ArrayOfUnsignedM1D& M1DArray)
{
    if ((hut_debug_code & DUMP_UNISON_STRUCTS) == 0)
        return;

    int m1darray_size = M1DArray.GetSize();
    std::cout << prefix << "M1DArray.GetSize () = " << m1darray_size << std::endl;
    int index = 0;
    char index_buffer[32];
    for (RArrayOfUnsignedM1DIter iter = M1DArray.Begin(); !iter.End(); ++iter) {
        sprintf(index_buffer, "%d", index++);
        DumpUnsignedM1D(prefix + index_buffer, *iter);
    }
}

//----------------------------------------------------------------------------

static void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternInfo:" << std::endl;
    std::cout << "        BurstName = "     << patternInfo.BurstName       << std::endl;
    std::cout << "        PatternBurst = "  << patternInfo.Burst.GetName() << std::endl;
    std::cout << "        PatternSetup = "  << patternInfo.Setup.GetName() << std::endl;
    std::cout << "        Result = "        << patternInfo.Result          << std::endl;
    std::cout << "        CollectMode = "   << patternInfo.Mode            << std::endl;
    std::cout << "        NumRecords = "    << patternInfo.NumRecords      << std::endl;
    std::cout << "        FailOverflow = "  << patternInfo.FailOverflow    << std::endl;
    std::cout << "        Count = "         << patternInfo.Count           << std::endl;
    DumpUnsignedM1D("            ", patternInfo.Count);
    std::cout << "        PatternObject = " << patternInfo.PatternObject   << std::endl;
    std::cout << "        VecOffset = "     << patternInfo.VecOffset       << std::endl;
    DumpUnsignedM1D("            ", patternInfo.VecOffset);
    std::cout << "        SourceFile = "    << patternInfo.SourceFile      << std::endl;
    std::cout << "        SourceLine = "    << patternInfo.SourceLine      << std::endl;
    DumpUnsignedM1D("            ", patternInfo.SourceLine);
    std::cout << "        ScanRegister = "  << patternInfo.ScanRegister    << std::endl;
    std::cout << "        ScanBit = "       << patternInfo.ScanBit         << std::endl;

    std::cout << "        DomainName = "    << patternInfo.DomainName      << std::endl;
    std::cout << "        DataRatio = "     << patternInfo.DataRatio       << std::endl;
    DumpArrayOfIntS("            ", patternInfo.DataRatio);
    std::cout << "        MTDCount = "      << patternInfo.MTDCount        << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDCount);
    std::cout << "        MTDVecOffset = "  << patternInfo.MTDVecOffset    << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDVecOffset);
    std::cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine   << std::endl;
    DumpArrayOfUnsignedM1D("            ", patternInfo.MTDSourceLine);
}

//----------------------------------------------------------------------------

static void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if ((hut_debug_code & DUMP_DATALOG_STRUCTS) == 0)
        return;

    std::cout << "    PatternPinInfo:" << std::endl;
    std::cout << "        Pins = "             << pinInfo.Pins             << std::endl;
    std::cout << "        NumRecords = "       << pinInfo.NumRecords       << std::endl;
    std::cout << "        FailingPinsCount = " << pinInfo.FailingPinsCount << std::endl;
    DumpUnsignedM1D("            ", pinInfo.FailingPinsCount);
    std::cout << "        PinStatus = "        << pinInfo.PinStatus        << std::endl;
    std::cout << "        DatalogChar = "      << pinInfo.DatalogChar      << std::endl;
    DumpStringM1D("            ", pinInfo.DatalogChar);
}

//----------------------------------------------------------------------------

void DumpCaptureByPinNames(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();
            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %d, Pins:", cycle);
                int sigCnt = 0;
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    if (CycleData.Data[di][*siteItr][word] & bit) {
                        StringS signalName = Pins[di][pin].GetName();
                        printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                    }
                }
                printf("\n");
            }
        }
    }
}
//----------------------------------------------------------------------------

void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int nPins = Pins.GetNumPins();
            unsigned cycleCnt = CycleData.CycleCount[*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

            printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
                printf("    Cycle %d, Pins:", cycle);
                int sigCnt = 0;
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    if (CycleData.Data[*siteItr][word] & bit) {
                        StringS signalName = Pins[pin].GetName();
                        printf(((sigCnt++ % 16) == 0 ? "\n      %s" : ", %s"), (const char *) signalName);
                    }
                }
                printf("\n");
            }
    }
}
//----------------------------------------------------------------------------

void DumpCaptureAsTable(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    int num_domains = CycleData.Data.GetSize();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < num_domains; di++) {
            int nPins = Pins[di].GetNumPins();

            unsigned cycleCnt = CycleData.CycleCount[di][*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[di][*siteItr];

            printf("  ---- Domain %s DataRatio %d, Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (const char *)CycleData.DomainNames[di], (int)CycleData.DataRatio[di], (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[di][*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[di][*siteItr][cyc] : cyc + 1;
                printf("    Cycle %-4d: ", cycle);
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    printf("%d", (CycleData.Data[di][*siteItr][word] & bit) ? 1 : 0);
                }
                printf("\n");
            }
        }
    }
}
//----------------------------------------------------------------------------

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    if ((hut_debug_code & DUMP_CAPTURE_STRUCTS) == 0)
        return;

    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int nPins = Pins.GetNumPins();

            unsigned cycleCnt = CycleData.CycleCount[*siteItr];
            unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

            printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

            int numFails = CycleData.FailCycles[*siteItr].GetSize();
            for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
                unsigned cycle = (numFails > 0) ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
                printf("    Cycle %-4d: ", cycle);
                for (int pin = 0; pin < nPins; pin++) {
                    unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? cyc : pin;
                    unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE) ? pin : cyc;
                    unsigned bit = 0x80000000 >> (bitIdx % nativeWordSize);
                    unsigned word = (bitIdx / nativeWordSize) + (recordIdx * dataWordSize);
                    printf("%d", (CycleData.Data[*siteItr][word] & bit) ? 1 : 0);
                }
                printf("\n");
            }
        }
}

typedef map<int, set<string> > ExpectFailData;
template <class T>
ostream& operator<<(ostream& out, set<T> data)
{
    out << "{";
    for (auto itr = data.begin(); itr != data.end(); itr++)
        out << ((itr == data.begin()) ? "" : ", ") << *itr;
    out << "}";
    return out;
}

void CheckCaptureResults (DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode, const ExpectFailData& expectCycleData)
{
    IMPORT_UT_CONTEXT();

    unsigned nativeWordSize = sizeof(unsigned)* 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        int nPins = Pins.GetNumPins();
        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        int numFails = CycleData.FailCycles[*siteItr].GetSize();
        int numExpectFails = expectCycleData.size();
        CHECK_EQUAL(numExpectFails, numFails);
        auto expectCycleDataIter = expectCycleData.begin();
        for (int failCycleIdx = 0; failCycleIdx < min(numFails, numExpectFails); expectCycleDataIter++, failCycleIdx++)
        {
            CHECK_EQUAL(expectCycleDataIter->first, CycleData.FailCycles[*siteItr][failCycleIdx]);
            if (expectCycleDataIter->first != CycleData.FailCycles[*siteItr][failCycleIdx])
            continue;
            set<string> failingPins;
            for (int pin = 0; pin < nPins; pin++)
            {
                unsigned recordIdx = (PackMode == DIGITAL_PACK_BY_CYCLE)? failCycleIdx : pin;
                unsigned bitIdx = (PackMode == DIGITAL_PACK_BY_CYCLE)? pin : failCycleIdx;
                unsigned bit = 0x80000000 >>(bitIdx % nativeWordSize);
                unsigned word = (bitIdx / nativeWordSize)+(recordIdx * dataWordSize);
                if (CycleData.Data[*siteItr][word] & bit)
                {
                    StringS signalName = Pins[pin].GetName();
                    failingPins.insert((const char *)signalName);
                }
            }
            CHECK_EQUAL(expectCycleDataIter->second, failingPins);
        }
    }
}

// ---------------------------------------------------------------------------
const double invalidFloat = DIGITAL.GetInvalidFloatValue();

const char* toString(double value)
{ 
    // Yeah, this is a hack!  But for a test case, I wanted a cheap way to convert values in printf() to
    // engineering notation strings.  It supports up to 10 calls before reusing the internal buffers.
    static char buf[10][32];
    static int bufNum = 0;
    char* curBuf;

    curBuf = &buf[bufNum][0];
    bufNum = (bufNum+1) % 10;
    sprintf(curBuf, (value == invalidFloat) ? "INVALID_FLOAT" : "%fns", value * 1e9);
    return curBuf;
}

// ---------------------------------------------------------------------------

static void checkEdgeResults(const PinML& pins, double expect, double tolerance,
                             const UnitTest::TestDetails& m_details, UnitTest::TestResults& testResults_)
{
    int nPins = pins.GetNumPins();

    FloatM1D edgeLoc(nPins, 0);
    FloatM allPass;
    FloatM lastPass;

    DIGITAL.ReadSearchResult(edgeLoc, FloatM1D(nPins, expect));
    CHECK_CLOSE(expect, edgeLoc, tolerance);
    if (edgeLoc.AnyLess(expect - tolerance) || edgeLoc.AnyGreater(expect + tolerance)) {
        printf("Transition Expected At %s, Found At:\n", toString(expect));
        for (int pin = 0; pin < nPins; pin++) {
            if (pins[pin].GetSlotChannel() != -1) {
                printf("    Pin '%s'", (const char *) (pins[pin].GetName()));
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
                    printf("  SITE_%d: %s", (int) *siteItr, toString((double) edgeLoc[*siteItr][pin]));
                printf("\n");
            }
        }
    }

    DIGITAL.ReadSearchAllPass(allPass, FloatM(expect));
    CHECK_CLOSE(expect, allPass, tolerance);
    if (allPass.AnyLess(expect - tolerance) || allPass.AnyGreater(expect + tolerance)) {
        printf("All Pass Transition Expected At %s, Found At:", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            printf("  SITE_%d: %s", (int) *siteItr, toString((double) allPass[*siteItr]));
        printf("\n");
    }
    DIGITAL.ReadSearchLastPass(lastPass, FloatM(expect));
    CHECK_CLOSE(expect, lastPass, tolerance);
    if (lastPass.AnyLess(expect - tolerance) || lastPass.AnyGreater(expect + tolerance)) {
        printf("Last Pass Transition Expected At %s, Found At:\n", toString(expect));
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            printf("  SITE_%d: %s", (int) *siteItr, toString((double) lastPass[*siteItr]));
        printf("\n");
    }
}

// ---------------------------------------------------------------------------

static StringS BurstName("");
static int ignoreCount(0);

static TMResultM DoTestPattern()
{
    return DIGITAL.TestPattern(BurstName, true, TM_PASS); 
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    // This must be the second test (to configure various debug bits/controls)
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("GX1D96MixDigitalHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "GX1D96MixDigitalHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "DUMP_DATALOG_STRUCTS", DUMP_DATALOG_STRUCTS },
            { "DUMP_CAPTURE_STRUCTS", DUMP_CAPTURE_STRUCTS },
            { "DUMP_UNISON_STRUCTS",  DUMP_UNISON_STRUCTS  },
            { "RUN_D96",              RUN_D96              },
            { "RUN_GX1",              RUN_GX1              },
            { "RUN_Mix",              RUN_Mix              },
            { "RUN_Trig",             RUN_Trig             },
            { "RUN_Skip",             RUN_Skip             },
            { "ENABLE_SYSTEM_CHECK",  ENABLE_SYSTEM_CHECK  }
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
                else if ((expr.GetType() == SV_UINT) && (expr.GetIntValue() > 0)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // else part of if (HUT_DEBUG_STRING != NULL)
} // TEST(PHXTestBurstInit)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(GXSystemCheckTest)
{
    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    if ((hut_debug_code & ENABLE_SYSTEM_CHECK) == 0) {
        cout << endl << "Skipping TEST(GXSystemCheckTest)" << endl << endl;
        return;
    }
    cout << endl << "Start of TEST(GXSystemCheckTest)" << endl;

    FloatM LoLimit(1), HiLimit(6);
    FloatS FI1(1 mA), FI2(25 mA);
    TMResultM CheckEven = CheckConnectionResistance ("AllEvenPins", "AllOddPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckEven == TM_PASS);
    TMResultM CheckOdd = CheckConnectionResistance ("AllOddPins", "AllEvenPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckOdd == TM_PASS);
    if ((CheckEven != TM_PASS) || (CheckOdd != TM_PASS)) {
        systemFail = true;
    }
    ev_RunTime.Zap(TRUE); // To ensure PWT objects get executed

    cout << "End of TEST(GXSystemCheckTest)" << endl;
}

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Burst_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 1) PHX - D96 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.1) TestPattern(PatternD96_Pass)" << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;
        
        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Pass";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_Pass_CycleCount);
        CHECK(D96cycleCount_from_API == PatternD96_Pass_CycleCount);
        if (D96cycleCount_from_API != PatternD96_Pass_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternD96_Pass_CycleCount << "." << std::endl;

        }

        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, PatternD96_Pass_CycleCount_inhibit);
        CHECK(D96inhibitCycleCount == PatternD96_Pass_CycleCount_inhibit);
        if (D96inhibitCycleCount != PatternD96_Pass_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << PatternD96_Pass_CycleCount_inhibit << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Pass_CycleCount);
            if (D96cycleCount != PatternD96_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.1) TestPattern(PatternD96_Pass)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.2) TestPattern(PatBurstD96_Pass_StopCount)" << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatBurstD96_Pass_StopCount";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatBurstD96_Pass_Stop_Count);
            if (D96cycleCount != PatBurstD96_Pass_Stop_Count) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatBurstD96_Pass_Stop_Count << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.2) TestPattern(PatBurstD96_Pass_StopCount)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.3) TestPattern(PatternD96_Fail)" << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }    

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Fail_CycleCount);
            if (D96cycleCount != PatternD96_Fail_CycleCount) {
                std::cout << "    ERROR: Failing burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.3) TestPattern(PatternD96_Fail)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.6) TestPattern(PatternD96_Fail) with datalog" << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail";
        StringS SourceFileName("D96_Pattern_Fail");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Fail_CycleCount);
            if (D96cycleCount != PatternD96_Fail_CycleCount) {
                std::cout << "    ERROR: Failing burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Fail_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternD96_Fail_NumFailCycleCount);
            if (numPatInfoRecs != PatternD96_Fail_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternD96_Fail_NumFailCycleCount << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternD96_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternD96_Fail_NumFailCycleCount" << "." <<std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternD96_Fail_NumFailCycleCount]      = {   6,  8, 11, 12, 49 };
                    int expPatternInfoVecOffsetArray[PatternD96_Fail_NumFailCycleCount]  = {   5,  7, 10, 11, 48 };
                    int expPatternInfoSourceLineArray[PatternD96_Fail_NumFailCycleCount] = {  31, 33, 36, 37, 74 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternD96_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternD96_Fail_NumFailCycleCount" << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternD96_Fail_NumFailCycleCount] = { 1, 2, 2, 3, 3 };
                    bool expPatternPinInfoPinStatus[PatternD96_Fail_NumFailCycleCount][Num_D96_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  false, true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,  
                          true,  true,  true,  true,  true,  true,  false, true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  false, true,  true,  
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  false },
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_D96_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.6) TestPattern(PatternD96_Fail_datalog)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.7) TestPattern(PatternD96_Fail) with datalog & IgnoreFail" << std::endl;
        std::cout << "    ----------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail";
        StringS SourceFileName("D96_Pattern_Fail");
        ignoreCount = PatternD96_Fail_Ignore_Count;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        burst_modes.IgnoreCount = ignoreCount;
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Fail_CycleCount);
            if (D96cycleCount != PatternD96_Fail_CycleCount) {
                std::cout << "    ERROR: Failing burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Fail_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternD96_Fail_NumFailCycleCount_IgnoreFail);
            if (numPatInfoRecs != PatternD96_Fail_NumFailCycleCount_IgnoreFail) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternD96_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternD96_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternD96_Fail_NumFailCycleCount_IgnoreFail" << "." <<std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternInfoCountArray[PatternD96_Fail_NumFailCycleCount_IgnoreFail]      = {   8, 11, 12, 49 };
                    int expPatternInfoVecOffsetArray[PatternD96_Fail_NumFailCycleCount_IgnoreFail]  = {   7, 10, 11, 48 };
                    int expPatternInfoSourceLineArray[PatternD96_Fail_NumFailCycleCount_IgnoreFail] = {  33, 36, 37, 74 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternD96_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternD96_Fail_NumFailCycleCount_IgnoreFail" << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternD96_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternPinInfoFailingPinsCount[PatternD96_Fail_NumFailCycleCount_IgnoreFail] = { 2, 2, 3, 3 };
                    bool expPatternPinInfoPinStatus[PatternD96_Fail_NumFailCycleCount_IgnoreFail][Num_D96_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  false, true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,  
                          true,  true,  true,  true,  true,  true,  false, true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  false, true,  true,  
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  false },
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_D96_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.7) TestPattern(PatternD96_Fail_datalog_IgnoreFail)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.8.b) ExecutePattern(PatternD96_Fail)" << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail";
        DIGITAL.ExecutePattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Fail_CycleCount);
            if (D96cycleCount != PatternD96_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.8.b) ExecutePattern(PatternD96_Fail)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.9) StartPattern(PatternD96_Pass), WaitForPatternResult(), ReadPatternStatus()" << std::endl;
        std::cout << "    ------------------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Pass";
        DIGITAL.StartPattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Pass_CycleCount);
            if (D96cycleCount != PatternD96_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.9) StartPattern(PatternD96_Pass), WaitForPatternResult(), ReadPatternStatus()\n"));
        }

        std::cout << std::endl;
        std::cout << "    -------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.10) AbortPattern()" << std::endl;
        std::cout << "    -------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_CpuLoop";
        DIGITAL.StartPattern(BurstName);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("Before AbortPattern() - In CPU Loop\n"));
        }
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.10) AbortPattern(PatternD96_CpuLoop)\n"));
        }
    }
    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 1.11) TestPattern(PatternD96_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Fail_Overflow";
        StringS SourceFileName("D96_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternD96_Fail_Overflow");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            if (patternInfo.FailOverflow == true) {
                cout << "Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (1.11) TestPattern(PatternGX1_Fail_datalog)\n"));
        }

    }


    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Burst Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_FailLog_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (!IsOnTester()) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 2) PHX - D96 FailLog Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96 Digital FailLog Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML logPins("D96_AllPins");
    const int D96DomainIdx = 0;
    ArrayOfPinML logPinsByDomain(1);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

    if (IsOnTester()) {
         // KK_ToDo:  repeat 4 tests below for non-Domain version

        {
            std::cout << std::endl;
            std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 2.1.b) CaptureDomainFailCycles(PatBurstD96_Fail_IgnoreCount) by Cycles " << std::endl;
            std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstD96_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternD96_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternD96_Fail_NumFailCycleCount_IgnoreFail] = { 8, 11, 12, 49 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins)
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (2.1.b) CaptureDomainFailCycles(PatBurstD96_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 2.2) CaptureDomainFailCycles(PatBurstD96_Fail_IgnoreCount) by Pins " << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstD96_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternD96_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternD96_Fail_NumFailCycleCount_IgnoreFail] = { 8, 11, 12, 49 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (2.2) CaptureDomainFailCycles(PatBurstD96_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Teset 2.3) CaptureAllDomainCycles(PatBurstD96_Fail_IgnoreCount) by Cycles " << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstD96_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternD96_Fail_CycleCount };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (2.3) CaptureAllDomainCycles(PatBurstD96_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 2.4) CaptureAllDomainCycles(PatBurstD96_Fail_IgnoreCount) by Pins " << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstD96_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternD96_Fail_CycleCount };
            int expNumWords[numSlices] = { ((PatternD96_Fail_CycleCount + 31) / 32) };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == numSlices);
            CHECK(cycleData.DataWordSize.GetSize() == numSlices);
            CHECK(cycleData.CycleCount.GetSize() == numSlices);
            CHECK(cycleData.FailCycles.GetSize() == numSlices);
            CHECK(cycleData.DomainNames.GetSize() == numSlices);
            CHECK(cycleData.DataRatio.GetSize() == numSlices);
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (2.4) CaptureAllDomainCycles(PatBurstD96_Fail_IgnoreCount)");
        }
    } // if OnTester

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX TestGroupD96 FailLog Tests" << std::endl;

} // TEST(PHX_TestGroupD96_FailLog_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_DSP_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 3) PHX - D96 DSP Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 DSP Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.1) DspSend Parallel v Functional Compare" << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par");
        StringS sendRef("SendRef_par");
        PinML sendPins ("D96_DspSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternD96_DspSend_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspSend_Parallel_CycleCount);
            if (D96cycleCount != PatternD96_DspSend_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspSend_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.1) TestPattern(PatternD96_DspSend_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.2) DspCapture Parallel v Functional Drive" << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_par");
        StringS captureRef("CaptureRef_par");
        PinML capturePins ("D96_DspCapture_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternD96_DspCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspCapture_Parallel_CycleCount);
            if (D96cycleCount != PatternD96_DspCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspCapture_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.2) TestPattern(PatternD96_DspCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.3) DspSend Serial v Functional Compare" << std::endl;
        std::cout << "    ---------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser");
        StringS sendRef("SendRef_ser");
        PinML sendPins ("D96_DspSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternD96_DspSend_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspSend_Serial_CycleCount);
            if (D96cycleCount != PatternD96_DspSend_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspSend_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.3) TestPattern(PatternD96_DspSend_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.4) DspCapture Serial v Functional Drive" << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_ser");
        StringS captureRef("CaptureRef_ser");
        PinML capturePins ("D96_DspCapture_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 7;
        UnsignedS WordSize = 11;
        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternD96_DspCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }


        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspCapture_Serial_CycleCount);
            if (D96cycleCount != PatternD96_DspCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspCapture_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.4) TestPattern(PatternD96_DspCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.5) DspSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par");
        StringS sendRef("SendRef_par");
        PinML sendPins ("D96_DspSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par");
        StringS captureRef("CaptureRef_par");
        PinML capturePins ("D96_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternD96_DspSendCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspSendCapture_Parallel_CycleCount);
            if (D96cycleCount != PatternD96_DspSendCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspSendCapture_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.1) TestPattern(PatternD96_DspSendCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 3.6) DspSend Serial v DspCapture Serial " << std::endl;
        std::cout << "    ---------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser");
        StringS sendRef("SendRef_ser");
        PinML sendPins ("D96_DspSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser");
        StringS captureRef("CaptureRef_ser");
        PinML capturePins ("D96_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternD96_DspSendCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_DspSendCapture_Serial_CycleCount);
            if (D96cycleCount != PatternD96_DspSendCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_DspSendCapture_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (3.1) TestPattern(PatternD96_DspSendCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 DSP Tests" << std::endl;

} // TEST(PHX_TestGroupD96_DSP_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Scan_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 4) PHX - D96 Scan Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Scan Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96_Scan");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);
    
    std::cout << std::endl;
    std::cout << "    --------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test 4.1) TestPattern(PatternD96_Scan)" << std::endl;
    std::cout << "    --------------------------------------------------" << std::endl;

    std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

    BurstName = "PatternD96_Scan";
    StringS SourceFileName("D96_Pattern_Scan");

    DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
    resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    if (resultM != TM_FAIL) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
        }
    }
    patternInfo = DIGITAL.GetPatternInfo();
    patternPinInfo = DIGITAL.GetPatternPinInfo();
    DumpPatternInfo(patternInfo);
    DumpPatternPinInfo(patternPinInfo);
    if (IsOnTester()) {
        int32 D96cycleCount = GetD96CycleCount();
        CHECK(D96cycleCount == PatternD96_Scan_CycleCount);
        if (D96cycleCount != PatternD96_Scan_CycleCount) {
            std::cout << "    ERROR: Scan burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Scan_CycleCount << "." << std::endl;
        }
        CHECK(patternInfo.BurstName == BurstName);
        CHECK(patternInfo.PatternObject != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == PatternD96_Scan_NumFailCycleCount);
        if (numPatInfoRecs != PatternD96_Scan_NumFailCycleCount) {
            std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                      << ".  Expected = " << PatternD96_Scan_NumFailCycleCount << "." << std::endl;
        }
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == PatternD96_Scan_NumFailCycleCount);
            if (patternInfo.NumRecords[*siteItr] != PatternD96_Scan_NumFailCycleCount) {
                std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                          << ".  Expected = " << PatternD96_Scan_NumFailCycleCount << "." <<std::endl;
            }
            if (patternInfo.NumRecords[*siteItr] == PatternD96_Scan_NumFailCycleCount) {
                int expPatternInfoCountArray[PatternD96_Scan_NumFailCycleCount]      = {  32, 33, 34, 35, 36, 37, 38, 39, 40, 41 };
                int expPatternInfoVecOffsetArray[PatternD96_Scan_NumFailCycleCount]  = {  21, 21, 21, 21, 21, 21, 21, 21, 21, 21 };
                int expPatternInfoSourceLineArray[PatternD96_Scan_NumFailCycleCount] = {  57, 57, 57, 57, 57, 57, 57, 57, 57, 57 };
                int expPatternInfoScanRegArray[PatternD96_Scan_NumFailCycleCount]    = {   1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };
                int expPatternInfoScanBitArray[PatternD96_Scan_NumFailCycleCount]    = {  11, 12, 13, 14, 15, 16, 17, 18, 19, 20 };

                for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                    CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                    CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                    CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                    CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                    CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                    CHECK_EQUAL(expPatternInfoScanRegArray[ii], patternInfo.ScanRegister[*siteItr][0]);
                    CHECK_EQUAL(expPatternInfoScanBitArray[ii], patternInfo.ScanBit[*siteItr][ii]);
                }
            }
        }
/*
        CHECK(patternInfo.DataRatio.GetSize() == 1);
        if (patternInfo.DataRatio.GetSize() == 1) {
            CHECK(patternInfo.DataRatio[0] == 1);
        }
        else {
            std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                      << "].  Expected = " << "1." << std::endl;
            std::cout << "    ***** SPR154471 ***** " << std::endl;
        }
*/
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == PatternD96_Scan_NumFailCycleCount);
            if (patternInfo.NumRecords[*siteItr] != PatternD96_Scan_NumFailCycleCount) {
                std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                          << ".  Expected = " << PatternD96_Scan_NumFailCycleCount << "." << std::endl;
            }
            if (patternPinInfo.NumRecords[*siteItr] == PatternD96_Scan_NumFailCycleCount) {
                int expPatternPinInfoFailingPinsCount[PatternD96_Scan_NumFailCycleCount] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
                bool expPatternPinInfoPinStatus[PatternD96_Scan_NumFailCycleCount][Num_D96_Pins] = {
                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { true,  true,  true,  true,  true,  true,  true,  true,  
                      false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true }
                };
                for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                    CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                    for (int jj = 0; jj < Num_D96_Pins; ++jj) {
                        CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                        if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                            std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                        }
                    }
                } //for ii
            } // if
        } // for site
    } // IsOnTester
    if (RunTime.BreakpointActive("AfterTest")) {
        RunTime.Breakpoint("AfterTest", StringS("After (4.1) TestPattern(PatternD96_Scan)\n"));
    }       

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Scan Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Scan_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Loops_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 5) PHX - D96 Loops Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Loops Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.1.a) ModifyLoopCounter(), ModifyRepeatCounter(), WaitForPattern()" << std::endl;
        std::cout << "    ------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;


        BurstName = "PatternD96_Loop";
        DIGITAL.ModifyRepeatCounter("PatternD96_Loop.RPT_LABEL", 301); 
        DIGITAL.ModifyLoopCounter("PatternD96_Loop.LOOP_LABEL", 201);
        DIGITAL.StartPattern(BurstName);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Loop_CycleCount_Modified);
            if (D96cycleCount != PatternD96_Loop_CycleCount_Modified) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Loop_CycleCount_Modified << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.1.a) ModifyLoopCounter(201), ModifyRepeatCounter(301), WaitForPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()" << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        DIGITAL.ModifyRepeatCounter("PatternD96_Loop.RPT_LABEL", 101); 
        DIGITAL.ModifyLoopCounter("PatternD96_Loop.LOOP_LABEL", 101);
        DIGITAL.StartPattern(BurstName);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Loop_CycleCount);
            if (D96cycleCount != PatternD96_Loop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Loop_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.2) Conditional Loops " << std::endl;
        std::cout << "    ----------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_CLoop";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(TimeOutStatus == true);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, false);
        CHECK(FlagStatus == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, true);
        CHECK(FlagStatus == true);

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_CLoop_CycleCount);
            if (D96cycleCount != PatternD96_CLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_CLoop_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.2) (PatternD96_CLoop)\n"));
        }

    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.3) CPU Loops " << std::endl;
        std::cout << "    --------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_CpuLoop2";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
            CHECK(FlagStatus == false);
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount >= PatternD96_CpuLoop2_CycleCount_min);
            if (D96cycleCount < PatternD96_CpuLoop2_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = minimum " << PatternD96_CpuLoop2_CycleCount_min << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.3) (PatternD96_CpuLoop2)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.4) RPT_CPU " << std::endl;
        std::cout << "    ------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_RptCpu";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
        CHECK(FlagStatus == false);

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount >= PatternD96_RptCpu_CycleCount_min);
            if (D96cycleCount < PatternD96_RptCpu_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = minimum " << PatternD96_RptCpu_CycleCount_min << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.4) (PatternD96_RptCpu)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.5) Nested Loops " << std::endl;
        std::cout << "    -----------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_NestedLoop";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_NestedLoop_CycleCount);
            if (D96cycleCount != PatternD96_NestedLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_NestedLoop_CycleCount << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.5) (PatternD96_NestedLoop)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.6.1) Match Loops (1st iter) " << std::endl;
        std::cout << "    -----------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 17;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(0,1);

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternD96_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternD96_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 108;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternD96_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.6.1) (PatternD96_MatchLoop_1st)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.6.2) Match Loops (13th iter) " << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 17;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(12,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][0] = 1;
            data[SITE_2][9] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternD96_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternD96_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 1392;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternD96_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.6.2) (PatternD96_MatchLoop_13th)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.6.3) Match Loops (last iter) " << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 17;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(16,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][13] = 1;
            data[SITE_2][7] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternD96_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternD96_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 1820;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternD96_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.6.3) (PatternD96_MatchLoop_last)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 5.6.4) Match Loops (Timeout) " << std::endl;
        std::cout << "    ----------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 17;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][4] = 1;
            data[SITE_2][9] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_MatchLoop_CycleCount_Timeout);
        CHECK(D96cycleCount_from_API == PatternD96_MatchLoop_CycleCount_Timeout);

        int inhibit_cycle_count = 1820;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_MatchLoop_CycleCount_Timeout);
            if (D96cycleCount != PatternD96_MatchLoop_CycleCount_Timeout) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_MatchLoop_CycleCount_Timeout << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (5.6.4) (PatternD96_MatchLoop_Timeout)\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Scan Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Scan_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Search_Test)
{
    if (((hut_debug_code & RUN_D96) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 6) PHX - D96 Search Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Search Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroupD96", "MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    double stb_fail_2_pass_output = FloatS("t_expect_output");
    double stb_pass_2_fail_output = FloatS("t_expect_output");
    double stb_spread_output = FloatS("t_tolerance_output");

    PinML output_pins("D96_PinsB");
    int nPins = output_pins.GetNumPins();
    PinML SearchPins_output;
    for (int pin = 0; pin < nPins; pin++) {
        if (output_pins[pin].GetSlotChannel() != -1) {
            PinType pt = output_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_output += output_pins[pin];
            }
        }
    }
    
    double stb_fail_2_pass_bidirect = FloatS("t_expect_bidirect");
    double stb_pass_2_fail_bidirect = FloatS("t_expect_bidirect");
    double stb_spread_bidirect = FloatS("t_tolerance_bidirect");

    PinML bidirect_pins("D96_PinsC+D96_PinsD");
    nPins = bidirect_pins.GetNumPins();
    PinML SearchPins_bidirect;
    for (int pin = 0; pin < nPins; pin++) {
        if (bidirect_pins[pin].GetSlotChannel() != -1) {
            PinType pt = bidirect_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_bidirect += bidirect_pins[pin];
            }
        }
    }

    Axis Axis_FullRange = Axis::Find("Search_FullRange");
    Axis Axis_5Percent = Axis::Find("Search_5Percent");
    Axis Axis_90Percent = Axis::Find("Search_90Percent");
    Axis Axis_FullRangeReverse = Axis::Find("Search_FullRangeReverse");

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6) TestPattern(PatternD96_Search) " << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Search";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6) TestPattern(PatternD96_Search)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.1.1) ExecuteSearch(PatternD96_Search) - Linear - Fail_2_Pass  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.1.1) ExecuteSearch(Linear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.1.2) ExecuteSearch(PatternD96_Search) - Linear - FAIL only  " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.1.2) ExecuteSearch(Linear) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.1.3) ExecuteSearch(PatternD96_Search) - Linear - PASS only  " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_90Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.1.3) ExecuteSearch(Linear) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.2.1) ExecuteSearch(PatternD96_Search) - Linear_Fail_2_Pass - Fail_2_Pass " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.2.1) ExecuteSearch(Linear_Fail_2_Pass) - Fail_2_Pass \n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.2.2) ExecuteSearch(PatternD96_Search) - Linear_Fail_2_Pass - FAIL only  " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.2.2) ExecuteSearch(Linear_Fail_2_Pass) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.3.1) ExecuteSearch(PatternD96_Search) - Linear_Pass_2_Fail - Pass_2_Fail   " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.3.1) ExecuteSearch(Linear_Pass_2_Fail) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.3.2) ExecuteSearch(PatternD96_Search) - Linear_Pass_2_Fail - PASS only  " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_90Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.3.2) ExecuteSearch(Linear_Pass_2_Fail) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.4.1) ExecuteSearch(PatternD96_Search) - LinearLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.4.1) ExecuteSearch(LinearLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.4.2) ExecuteSearch(PatternD96_Search) - LinearLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.4.2) ExecuteSearch(LinearLinear) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.5.1) ExecuteSearch(PatternD96_Search) - Binary - Fail_2_Pass  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.5.1) ExecuteSearch(Binary) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.5.2) ExecuteSearch(PatternD96_Search) - Binary - Pass_2_Fail  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (12.4.2) ExecuteSearch(Binary) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.5.3) ExecuteSearch(PatternD96_Search) - Binary - FAIL only  " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.4.3) ExecuteSearch(Binary) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.6.1) ExecuteSearch(PatternD96_Search) - BinaryLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.6.1) ExecuteSearch(BinaryLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 6.6.2) ExecuteSearch(PatternD96_Search) - BinaryLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternD96_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (6.6.2) ExecuteSearch(BinaryLinear) - Pass_2_Fail\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Search Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Search_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_TrigPin_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 7.1) PHX - D96 TrigPin Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 TrigPin Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96_TrigPin", "SyncTableD96_TrigPin");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////

    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 7.1) TriggerPin(PatternD96_TrigPin) " << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowD96_Pin1");

        PinML const trigSys1("TrigSys1");

        BurstName = "PatternD96_TrigPin";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            for (uint32_t loopNo = 0; loopNo < 2; loopNo++)
            {
                bool trig1 = loopNo & 1;

                ////////////////////////////////////////////////////////////////////////////
                // Connect generators
                if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut4", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

                ////////////////////////////////////////////////////////////////////////////
                // Connect actors
                SYS.ConnectSyncRef(trigSys1, sync1);

                //TIME.Wait(0.1);

                SYS.ClearTrigger(trigSys1);

                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));

                TMResultM result = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
                    }
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternD96_TrigPin_CycleCount);
                CHECK(cycleCount_from_API == PatternD96_TrigPin_CycleCount);
                if (cycleCount_from_API != PatternD96_TrigPin_CycleCount) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << PatternD96_TrigPin_CycleCount << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (7.1) TriggerPin(PatternD96_TrigPin\n"));
                }

                //TIME.Wait(0.5);

                CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));

                // disconnect
                SYS.DisconnectSyncRef(trigSys1);

                if (trig1) DIGITAL.DisconnectSyncRef(sync1);
            } // loopNo

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);

    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 TrigPin Tests" << std::endl;
} // TEST(PHX_TestGroupD96_TrigPin_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_TrigPat_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 7.2) PHX - D96 TrigPat Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 TrigPat Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96_TrigPat", "SyncTableD96_TrigPat");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////

    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 7.2) TriggerPat(PatternD96_TrigPat) " << std::endl;
        std::cout << "    -----------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowD96_Pat1");

        PinML const trigSys1("TrigSys1");

        BurstName = "PatternD96_TrigPat";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            ////////////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefs(BurstName);

            ////////////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigSys1, sync1);

            SYS.ClearTrigger(trigSys1);

            //TIME.Wait(0.1);

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));

            resultM = DIGITAL.TestPattern(BurstName, false, TM_NOTEST);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_NOTEST);
            if (resultM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
                }
            }

            UnsignedM expectCycles = 33;

            for (uint32_t loopNo = 0; loopNo < 1; loopNo++)
            {
                bool trig1 = (loopNo == 0);

                if (IsOnTester())
                {
                    CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
                CHECK(cycleCount_from_API == expectCycles);
                if (cycleCount_from_API != expectCycles) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << expectCycles << "." << std::endl;
                }

                //TIME.Wait(0.5);

                //CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));
                if (trig1 != SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1))) {
                        std::cout << "    ERROR: ReadTriggerState(trig1))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig1 = " << trig1 << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (7.2) TriggerPat(PatternD96_TrigPat\n"));
                }

                      
                SYS.ClearTrigger(trigSys1);

                //TIME.Wait(0.1);

                expectCycles += 13;
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            } // loopNo

            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK_EQUAL(TM_PASS, resultM);

            expectCycles += 7; // 20-13

            UnsignedM cycleCount_from_API;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
            CHECK(cycleCount_from_API == expectCycles);
            if (cycleCount_from_API != expectCycles) {          
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                              << ".  Expected = " << expectCycles << "." << std::endl;
            }

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));

            // disconnect
            SYS.DisconnectSyncRef(trigSys1);

            DIGITAL.DisconnectSyncRefs();

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);
    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 TrigPat Tests" << std::endl;

} // TEST(PHX_TestGroupD96_TrigPat_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupD96_Misc_Test)
{
    if (((hut_debug_code & RUN_Skip) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 8) PHX - D96 Misc Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - D96 Misc Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupD96");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 8.1) TestPattern(PatternD96_Flag)" << std::endl;
        std::cout << "    --------------------------------------------------" << std::endl;
        
        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternD96_Flag";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

      
        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternD96_Flag_CycleCount);
        CHECK(D96cycleCount_from_API == PatternD96_Flag_CycleCount);
        if (D96cycleCount_from_API != PatternD96_Flag_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternD96_Flag_CycleCount << "." << std::endl;

        }

        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, PatternD96_Flag_CycleCount_inhibit);
        CHECK(D96inhibitCycleCount == PatternD96_Flag_CycleCount_inhibit);
        if (D96inhibitCycleCount != PatternD96_Flag_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << PatternD96_Flag_CycleCount_inhibit << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternD96_Flag_CycleCount);
            if (D96cycleCount != PatternD96_Flag_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternD96_Flag_CycleCount << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (8.1) TestPattern(PatternD96_Flag)\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - D96 Misc Tests" << std::endl;

} // TEST(PHX_TestGroupD96_Misc_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Burst_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 9) PHX - GX1 Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);       

    {       
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.1) TestPattern(PatternGX1_Pass) " << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Pass";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_Pass_CycleCount);
        CHECK(GX1cycleCount_from_API == PatternGX1_Pass_CycleCount);
        if (GX1cycleCount_from_API != PatternGX1_Pass_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_Pass_CycleCount << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, PatternGX1_Pass_CycleCount_inhibit);
        CHECK(GX1inhibitCycleCount == PatternGX1_Pass_CycleCount_inhibit);
        if (GX1inhibitCycleCount != PatternGX1_Pass_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << PatternGX1_Pass_CycleCount_inhibit << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Pass_CycleCount);
            if (GX1cycleCount != PatternGX1_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.1) TestPattern(PatternGX1_Pass)\n"));
        }
    }

    {       
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.2) TestPattern(PatBurstGX1_Pass_StopCount) " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatBurstGX1_Pass_StopCount";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatBurstGX1_Pass_Stop_Count);
            if (GX1cycleCount != PatBurstGX1_Pass_Stop_Count) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatBurstGX1_Pass_Stop_Count << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.2) TestPattern(PatBurstGX1_Pass_StopCount)\n"));
        }
    }

    {   
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.3) TestPattern(PatternGX1_Fail) " << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }    

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Fail_CycleCount);
            if (GX1cycleCount != PatternGX1_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.3) TestPattern(PatternGX1_Fail)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.6) TestPattern(PatternGX1_Fail) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail";
        StringS SourceFileName("GX1_Pattern_Fail");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Fail_CycleCount);
            if (GX1cycleCount != PatternGX1_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Fail_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternGX1_Fail_NumFailCycleCount);
            if (numPatInfoRecs != PatternGX1_Fail_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternGX1_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount << "." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternGX1_Fail_NumFailCycleCount]      = { 15, 17, 19, 20, 24, 28, 29, 30, 33, 37, 39, 41, 43 };
                    int expPatternInfoVecOffsetArray[PatternGX1_Fail_NumFailCycleCount]  = { 14, 16, 18, 19, 23, 27, 28, 29, 32, 36, 38, 40, 42 };
                    int expPatternInfoSourceLineArray[PatternGX1_Fail_NumFailCycleCount] = { 40, 42, 44, 45, 49, 53, 54, 55, 58, 62, 64, 66, 68 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternGX1_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternGX1_Fail_NumFailCycleCount] = { 1, 2, 1, 1, 2, 2, 2, 3, 1, 2, 2, 2, 1 };
                    bool expPatternPinInfoPinStatus[PatternGX1_Fail_NumFailCycleCount][Num_GX1_Pins] = {
                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true }, // PE00-PE07, PF00-PF07, PG00-PG07, PH00-PH07

                        { false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_GX1_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.6) TestPattern(PatternGX1_Fail_datalog)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.7) TestPattern(PatternGX1_Fail) with datalog & IgnoreFail " << std::endl;
        std::cout << "    -----------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        int ignoreCount = PatternGX1_Fail_Ignore_Count;
        BurstName = "PatternGX1_Fail";
        StringS SourceFileName = "GX1_Pattern_Fail";
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        burst_modes.IgnoreCount = ignoreCount;
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Fail_CycleCount);
            if (GX1cycleCount != PatternGX1_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Fail_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternGX1_Fail_NumFailCycleCount_IgnoreFail);
            if (numPatInfoRecs != PatternGX1_Fail_NumFailCycleCount_IgnoreFail) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternGX1_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternInfoCountArray[PatternGX1_Fail_NumFailCycleCount_IgnoreFail]      = { 17,19,20,24,28,29,30,33,37,39,41,43 };
                    int expPatternInfoVecOffsetArray[PatternGX1_Fail_NumFailCycleCount_IgnoreFail]  = { 16,18,19,23,27,28,29,32,36,38,40,42 };
                    int expPatternInfoSourceLineArray[PatternGX1_Fail_NumFailCycleCount_IgnoreFail] = { 42,44,45,49,53,54,55,58,62,64,66,68 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternGX1_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternGX1_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternGX1_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternPinInfoFailingPinsCount[PatternGX1_Fail_NumFailCycleCount_IgnoreFail] = { 2, 1, 1, 2, 2, 2, 3, 1, 2, 2, 2, 1 };
                    bool expPatternPinInfoPinStatus[PatternGX1_Fail_NumFailCycleCount_IgnoreFail][Num_GX1_Pins] = {
                        { false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true }, // PE00-PE07, PF00-PF07, PG00-PG07, PH00-PH07

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          false, false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_GX1_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.7) TestPattern(PatternGX1_Fail_datalog_IgnoreFail)\n"));
        }
    }

    {   
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.8.b) ExecutePattern(PatternGX1_Fail)" << std::endl;
        std::cout << "    -------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail";             
        
        DIGITAL.ExecutePattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Fail_CycleCount);
            if (GX1cycleCount != PatternGX1_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.8.b) ExecutePattern(PatternGX1_Fail)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.9) StartPattern(PatternGX1_Pass), WaitForPatternResult(), ReadPatternStatus() " << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Pass";
        DIGITAL.StartPattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Pass_CycleCount);
            if (GX1cycleCount != PatternGX1_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.9) StartPattern(PatternGX1_Pass), WaitForPatternResult(), ReadPatternStatus()\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    -------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.10) AbortPattern()" << std::endl;
        std::cout << "    -------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_CpuLoop";
        DIGITAL.StartPattern(BurstName);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("Before AbortPattern() - In CPU Loop\n"));
        }
        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.10) AbortPattern(PatternGX1_CpuLoop)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 9.11) TestPattern(PatternGX1_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Fail_Overflow";
        StringS SourceFileName("GX1_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == "PatternGX1_Fail_Overflow");
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (9.11) TestPattern(PatternGX1_Fail_datalog)\n"));
        }

    }
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Burst Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_FailLog_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (!IsOnTester()) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 10) PHX - GX1 FailLog Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX GX1 Digital FailLog Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");
    PinML logPins("GX1_PinsE+GX1_PinsG");
    const int GX1DomainIdx = 0;
    ArrayOfPinML logPinsByDomain(1);
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

    if (IsOnTester()) {
         // KK_ToDo:  repeat 4 tests below for non-Domain version
        {
            std::cout << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 10.1.b) CaptureDomainFailCycles(PatBurstGX1_Fail_IgnoreCount) by Cycles " << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstGX1_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternGX1_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternGX1_Fail_NumFailCycleCount_IgnoreFail] = { 17, 19, 20, 24, 28, 29, 30, 33, 37, 39, 41, 43 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins/32)
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (10.1.b) CaptureDomainFailCycles(PatBurstGX1_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 10.2) CaptureDomainFailCycles(PatBurstGX1_Fail_IgnoreCount) by Pins " << std::endl;
            std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstGX1_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternGX1_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternGX1_Fail_NumFailCycleCount_IgnoreFail] = {  17, 19, 20, 24, 28, 29, 30, 33, 37, 39, 41, 43 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (10.2) CaptureDomainFailCycles(PatBurstGX1_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Teset 10.3) CaptureAllDomainCycles(PatBurstGX1_Fail_IgnoreCount) by Cycles " << std::endl;
            std::cout << "    ---------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstGX1_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternGX1_Fail_CycleCount };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (10.3) CaptureAllDomainCycles(PatBurstGX1_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 10.4) CaptureAllDomainCycles(PatBurstGX1_Fail_IgnoreCount) by Pins " << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;

            BurstName = "PatBurstGX1_Fail_IgnoreCount";

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternGX1_Fail_CycleCount };
            int expNumWords[numSlices] = { ((PatternGX1_Fail_CycleCount + 31) / 32) };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == numSlices);
            CHECK(cycleData.DataWordSize.GetSize() == numSlices);
            CHECK(cycleData.CycleCount.GetSize() == numSlices);
            CHECK(cycleData.FailCycles.GetSize() == numSlices);
            CHECK(cycleData.DomainNames.GetSize() == numSlices);
            CHECK(cycleData.DataRatio.GetSize() == numSlices);
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (10.4) CaptureAllDomainCycles(PatBurstGX1_Fail_IgnoreCount)");
        }
    } // if OnTester

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX GX1 Digital FailLog Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_FailLog_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_DSP_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 11) PHX - GX1 DSP Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 DSP Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.1) DspSend Parallel v Functional Compare " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par");
        StringS sendRef("SendRef_par");
        PinML sendPins ("GX1_DspSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        BurstName = "PatternGX1_DspSend_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspSend_Parallel_CycleCount);
            if (GX1cycleCount != PatternGX1_DspSend_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspSend_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.1) TestPattern(PatternGX1_DspSend_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.2) DspCapture Parallel v Functional Drive " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_par");
        StringS captureRef("CaptureRef_par");
        PinML capturePins ("GX1_DspCapture_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternGX1_DspCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
       
        if (IsOnTester()) {
            int32 GX1cycleCount =GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspCapture_Parallel_CycleCount);
            if (GX1cycleCount != PatternGX1_DspCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspCapture_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.2) TestPattern(PatternGX1_DspCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.3) DspSend Serial v Functional Compare " << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser");
        StringS sendRef("SendRef_ser");
        PinML sendPins ("GX1_DspSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        BurstName = "PatternGX1_DspSend_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspSend_Serial_CycleCount);
            if (GX1cycleCount != PatternGX1_DspSend_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspSend_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.3) TestPattern(PatternGX1_DspSend_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.4) DspCapture Serial v Functional Drive " << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_ser");
        StringS captureRef("CaptureRef_ser");
        PinML capturePins ("GX1_DspCapture_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 7;
        UnsignedS WordSize = 11;
        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternGX1_DspCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspCapture_Serial_CycleCount);
            if (GX1cycleCount != PatternGX1_DspCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspCapture_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.4) TestPattern(PatternGX1_DspCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.5) RegSend Parallel v Functional Compare " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("RegSend_par");
        StringS sendRef("RegSendRef_par");
        PinML sendPins ("GX1_RegSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_RegSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        BurstName = "PatternGX1_RegSend_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_RegSend_Parallel_CycleCount);
            if (GX1cycleCount != PatternGX1_RegSend_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_RegSend_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.5) TestPattern(PatternGX1_RegSend_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.6) RegSend Serial v Functional Compare " << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("RegSend_ser");
        StringS sendRef("RegSendRef_ser");
        PinML sendPins ("GX1_RegSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_RegSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        BurstName = "PatternGX1_RegSend_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_RegSend_Serial_CycleCount);
            if (GX1cycleCount != PatternGX1_RegSend_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_RegSend_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.6) TestPattern(PatternGX1_RegSend_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.7) DspSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par");
        StringS sendRef("SendRef_par");
        PinML sendPins ("GX1_DspSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par");
        StringS captureRef("CaptureRef_par");
        PinML capturePins ("GX1_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternGX1_DspSendCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspSendCapture_Parallel_CycleCount);
            if (GX1cycleCount != PatternGX1_DspSendCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspSendCapture_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.7) TestPattern(PatternGX1_DspSendCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.8) DspSend Serial v DspCapture Serial " << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser");
        StringS sendRef("SendRef_ser");
        PinML sendPins ("GX1_DspSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser");
        StringS captureRef("CaptureRef_ser");
        PinML capturePins ("GX1_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternGX1_DspSendCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_DspSendCapture_Serial_CycleCount);
            if (GX1cycleCount != PatternGX1_DspSendCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_DspSendCapture_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.8) TestPattern(PatternGX1_DspSendCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.9) RegSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par");
        StringS sendRef("RegSendRef_par");
        PinML sendPins ("GX1_RegSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_RegSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par");
        StringS captureRef("RegSendCaptureRef_par");
        PinML capturePins ("GX1_RegSendDspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0, j=0; i< MaxWords; i++, j++) {
            j = (j>3 ? 0 : 1);
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        BurstName = "PatternGX1_RegSendDspCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_RegSendDspCapture_Parallel_CycleCount);
            if (GX1cycleCount != PatternGX1_RegSendDspCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_RegSendDspCapture_Parallel_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.9) TestPattern(PatternGX1_RegSendDspCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 11.10) RegSend Serial v DspCapture Serial " << std::endl;
        std::cout << "    -----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser");
        StringS sendRef("RegSendRef_ser");
        PinML sendPins ("GX1_RegSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_RegSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser");
        StringS captureRef("RegSendCaptureRef_ser");
        PinML capturePins ("GX1_RegSendDspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        BurstName = "PatternGX1_RegSendDspCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_RegSendDspCapture_Serial_CycleCount);
            if (GX1cycleCount != PatternGX1_RegSendDspCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_RegSendDspCapture_Serial_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (11.10) TestPattern(PatternGX1_RegSendDspCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 DSP Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_DSP_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Scan_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 12) PHX - GX1 Scan Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Scan Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1_Scan");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    std::cout << std::endl;
    std::cout << "    ----------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test 12.1) TestPattern(PatternGX1_Scan) " << std::endl;
    std::cout << "    ----------------------------------------------------" << std::endl;

    std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

    BurstName = "PatternGX1_Scan";
    StringS SourceFileName("GX1_Pattern_Scan");
    DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
    resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    if (resultM != TM_FAIL) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
        }
    }
    patternInfo = DIGITAL.GetPatternInfo();
    patternPinInfo = DIGITAL.GetPatternPinInfo();
    DumpPatternInfo(patternInfo);
    DumpPatternPinInfo(patternPinInfo);
    if (IsOnTester()) {
        int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
        CHECK(GX1cycleCount == PatternGX1_Scan_CycleCount);
        if (GX1cycleCount != PatternGX1_Scan_CycleCount) {
            std::cout << "    ERROR: Scan burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Scan_CycleCount << "." << std::endl;
        }
        CHECK(patternInfo.BurstName == BurstName);
        CHECK(patternInfo.PatternObject != UTL_VOID);
        CHECK(patternInfo.Setup != UTL_VOID);
        //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
        IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
        CHECK(numPatInfoRecs == PatternGX1_Scan_NumFailCycleCount);
        if (numPatInfoRecs != PatternGX1_Scan_NumFailCycleCount) {
            std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                      << ".  Expected = " << PatternGX1_Scan_NumFailCycleCount << "." << std::endl;
        }
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK(patternInfo.NumRecords[*siteItr] == PatternGX1_Scan_NumFailCycleCount);
            if (patternInfo.NumRecords[*siteItr] != PatternGX1_Scan_NumFailCycleCount) {
                std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                          << ".  Expected = " << PatternGX1_Scan_NumFailCycleCount << "." <<std::endl;
            }
            if (patternInfo.NumRecords[*siteItr] == PatternGX1_Scan_NumFailCycleCount) {
                int expPatternInfoCountArray[PatternGX1_Scan_NumFailCycleCount]      = { 38, 39, 40, 41, 42, 43, 44, 45, 46, 47 };
                int expPatternInfoVecOffsetArray[PatternGX1_Scan_NumFailCycleCount]  = { 27, 27, 27, 27, 27, 27, 27, 27, 27, 27 };
                int expPatternInfoSourceLineArray[PatternGX1_Scan_NumFailCycleCount] = { 62, 62, 62, 62, 62, 62, 62, 62, 62, 62 };
                int expPatternInfoScanRegArray[PatternGX1_Scan_NumFailCycleCount]    = {  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };
                int expPatternInfoScanBitArray[PatternGX1_Scan_NumFailCycleCount]    = { 11, 12, 13, 14, 15, 16, 17, 18, 19, 20 };

                for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                    CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                    CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                    CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                    CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                    CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                    CHECK_EQUAL(expPatternInfoScanRegArray[ii], patternInfo.ScanRegister[*siteItr][0]);
                    CHECK_EQUAL(expPatternInfoScanBitArray[ii], patternInfo.ScanBit[*siteItr][ii]);
                }
            }
        }
/*
        CHECK(patternInfo.DataRatio.GetSize() == 1);
        if (patternInfo.DataRatio.GetSize() == 1) {
            CHECK(patternInfo.DataRatio[0] == 1);
        }
        else {
            std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                      << "].  Expected = " << "1." << std::endl;
            std::cout << "    ***** SPR154471 ***** " << std::endl;
        }
*/
        CHECK(patternPinInfo.Pins != UTL_VOID);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            CHECK(patternPinInfo.NumRecords[*siteItr] == PatternGX1_Scan_NumFailCycleCount);
            if (patternInfo.NumRecords[*siteItr] != PatternGX1_Scan_NumFailCycleCount) {
                std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                          << ".  Expected = " << PatternGX1_Scan_NumFailCycleCount << "." << std::endl;
            }
            if (patternPinInfo.NumRecords[*siteItr] == PatternGX1_Scan_NumFailCycleCount) {
                int expPatternPinInfoFailingPinsCount[PatternGX1_Scan_NumFailCycleCount] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
                bool expPatternPinInfoPinStatus[PatternGX1_Scan_NumFailCycleCount][Num_GX1_Pins] = {
                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },

                    { false, true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true,  
                      true,  true,  true,  true,  true,  true,  true,  true },
                };
                for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                    CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                    for (int jj = 0; jj < Num_GX1_Pins; ++jj) {
                        CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                        if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                            std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                        }
                    }
                }
            }
        }
    }
    if (RunTime.BreakpointActive("AfterTest")) {
        RunTime.Breakpoint("AfterTest", StringS("After (12.1) TestPattern(PatternGX1_Scan)\n"));
    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Scan Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Scan_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Loop_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 13) PHX - GX1 Loop Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Loop Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternStatusM status;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.1.a) ModifyLoopCounter(), ModifyRepeatCounter(), WaitForPattern()" << std::endl;
        std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Loop";
        DIGITAL.ModifyRepeatCounter("PatternGX1_Loop.RPT_LABEL", 301); 
        DIGITAL.ModifyLoopCounter("PatternGX1_Loop.LOOP_LABEL", 201);
        DIGITAL.StartPattern(StringS("PatternGX1_Loop"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Loop_CycleCount_Modified);
            if (GX1cycleCount != PatternGX1_Loop_CycleCount_Modified) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Loop_CycleCount_Modified << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.1.a) ModifyLoopCounter(201), ModifyRepeatCounter(301), WaitForPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()" << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        DIGITAL.ModifyRepeatCounter("PatternGX1_Loop.RPT_LABEL", 101); 
        DIGITAL.ModifyLoopCounter("PatternGX1_Loop.LOOP_LABEL", 101);
        DIGITAL.StartPattern(StringS("PatternGX1_Loop"));
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Loop_CycleCount);
            if (GX1cycleCount != PatternGX1_Loop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Loop_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.2) Conditional Loops " << std::endl;
        std::cout << "    -----------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_CLoop";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(TimeOutStatus == false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(TimeOutStatus == true);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, false);
            CHECK(FlagStatus == false);
            DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, true);
            CHECK(FlagStatus == true);
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_CLoop_CycleCount);
            if (GX1cycleCount != PatternGX1_CLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_CLoop_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.2) (PatternGX1_CLoop)\n"));
        }

    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.3) CPU Loops " << std::endl;
        std::cout << "    ---------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_CpuLoop2";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
            CHECK(FlagStatus == false);
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount >= PatternGX1_CpuLoop2_CycleCount_min);
            if (GX1cycleCount < PatternGX1_CpuLoop2_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = minimum " << PatternGX1_CpuLoop2_CycleCount_min << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.3) (PatternGX1_CpuLoop2)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.4) RPT_CPU   " << std::endl;
        std::cout << "    ---------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_RptCpu";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
        CHECK(FlagStatus == false);

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount >= PatternGX1_RptCpu_CycleCount_min);
            if (GX1cycleCount < PatternGX1_RptCpu_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = minimum " << PatternGX1_RptCpu_CycleCount_min << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.4) (PatternGX1_RptCpu)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.5) Nested Loops " << std::endl;
        std::cout << "    ------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_NestedLoop";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_NestedLoop_CycleCount);
            if (GX1cycleCount != PatternGX1_NestedLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_NestedLoop_CycleCount << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.5) (PatternGX1_NestedLoop)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.6.1) Match Loops (1st iter) " << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 15;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(0,1);

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternGX1_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternGX1_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 137;
        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternGX1_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.6.1) (PatternGX1_MatchLoop_1st)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.6.2) Match Loops (13th iter) " << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 15;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(12,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][5] = 1;
            data[SITE_2][7] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternGX1_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternGX1_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 1769;
        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternGX1_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.6.2) (PatternGX1_MatchLoop_13th)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.6.3) Match Loops (last iter) " << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 15;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(14,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][13] = 1;
            data[SITE_2][7] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternGX1_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternGX1_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 2041;
        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternGX1_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Pass << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.6.3) (PatternGX1_MatchLoop_last)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 13.6.4) Match Loops (Timeout) " << std::endl;
        std::cout << "    -----------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_MatchLoop";

        StringS sendName("Send_MatchLoop");
        StringS sendRef("SendRef_MatchLoop");
        PinML sendPins ("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 15;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][4] = 1;
            data[SITE_2][9] = 1; 
        }

        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_MatchLoop_CycleCount_Timeout);
        CHECK(GX1cycleCount_from_API == PatternGX1_MatchLoop_CycleCount_Timeout);
        if (GX1cycleCount_from_API != PatternGX1_MatchLoop_CycleCount_Timeout) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Timeout << "." << std::endl;

        }

        int inhibit_cycle_count = 2041;
        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_MatchLoop_CycleCount_Timeout);
            if (GX1cycleCount != PatternGX1_MatchLoop_CycleCount_Timeout) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_MatchLoop_CycleCount_Timeout << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (13.6.4) (PatternGX1_MatchLoop_Timeout)\n"));
        }
    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Loop Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Loop_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Search_Test)
{
    if (((hut_debug_code & RUN_GX1) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 14) PHX - GX1 Search Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Search Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroupGX1", "MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    double stb_fail_2_pass_output = FloatS("t_expect_output");
    double stb_pass_2_fail_output = FloatS("t_expect_output");
    double stb_spread_output = FloatS("t_tolerance_output");

    PinML output_pins("GX1_PinsE");
    int nPins = output_pins.GetNumPins();
    PinML SearchPins_output;
    for (int pin = 0; pin < nPins; pin++) {
        if (output_pins[pin].GetSlotChannel() != -1) {
            PinType pt = output_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_output += output_pins[pin];
            }
        }
    }

    double stb_fail_2_pass_bidirect = FloatS("t_expect_bidirect");
    double stb_pass_2_fail_bidirect = FloatS("t_expect_bidirect");
    double stb_spread_bidirect = FloatS("t_tolerance_bidirect");

    PinML bidirect_pins("GX1_PinsG+GX1_PinsH");
    nPins = bidirect_pins.GetNumPins();
    PinML SearchPins_bidirect;
    for (int pin = 0; pin < nPins; pin++) {
        if (bidirect_pins[pin].GetSlotChannel() != -1) {
            PinType pt = bidirect_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_bidirect += bidirect_pins[pin];
            }
        }
    }

    Axis Axis_FullRange = Axis::Find("Search_FullRange");
    Axis Axis_FullRangeReverse = Axis::Find("Search_FullRangeReverse");
    Axis Axis_5Percent = Axis::Find("Search_5Percent");
    Axis Axis_90Percent = Axis::Find("Search_90Percent");

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14) TestPattern(PatternGX1_Search) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Search";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14) TestPattern(PatternGX1_Search)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.1.1) ExecuteSearch(PatternGX1_Search) - Linear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.1.1) ExecuteSearch(Linear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.1.2) ExecuteSearch(PatternGX1_Search) - Linear - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.1.2) ExecuteSearch(Linear) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.1.3) ExecuteSearch(PatternGX1_Search) - Linear - PASS only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_90Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.1.3) ExecuteSearch(Linear) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.2.1) ExecuteSearch(PatternGX1_Search) - Linear_Fail_2_Pass - Fail_2_Pass " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.2.1) ExecuteSearch(Linear_Fail_2_Pass) - Fail_2_Pass \n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.2.2) ExecuteSearch(PatternGX1_Search) - Linear_Fail_2_Pass - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.2.2) ExecuteSearch(Linear_Fail_2_Pass) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.3.1) ExecuteSearch(PatternGX1_Search) - Linear_Pass_2_Fail - Pass_2_Fail   " << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.3.1) ExecuteSearch(Linear_Pass_2_Fail) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.3.2) ExecuteSearch(PatternGX1_Search) - Linear_Pass_2_Fail - PASS only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_90Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.3.2) ExecuteSearch(Linear_Pass_2_Fail) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.4.1) ExecuteSearch(PatternGX1_Search) - LinearLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.4.1) ExecuteSearch(LinearLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.4.2) ExecuteSearch(PatternGX1_Search) - LinearLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.4.2) ExecuteSearch(LinearLinear) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.5.1) ExecuteSearch(PatternGX1_Search) - Binary - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.5.1) ExecuteSearch(Binary) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.5.2) ExecuteSearch(PatternGX1_Search) - Binary - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.4.2) ExecuteSearch(Binary) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.5.3) ExecuteSearch(PatternGX1_Search) - Binary - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = 0;
        double expect = invalidFloat;

        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.4.3) ExecuteSearch(Binary) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.6.1) ExecuteSearch(PatternGX1_Search) - BinaryLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;

        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;

        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.6.1) ExecuteSearch(BinaryLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 14.6.2) ExecuteSearch(PatternGX1_Search) - BinaryLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternGX1_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;

        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (14.6.2) ExecuteSearch(BinaryLinear) - Pass_2_Fail\n"));
        }
    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Search Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Search_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_TrigPin_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 15.1) PHX - GX1 TrigPin Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 TrigPin Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1_TrigPin", "SyncTableGX1_TrigPin");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("GX1_TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////

    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("GX1_TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 15.1) TriggerPin(PatternGX1_TrigPin) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowGX1_Pin1");
        StringS const sync2("SyncRowGX1_Pin2");
        StringS const sync3("SyncRowGX1_Pin3");

        PinML const trigSys1("TrigSys1");
        PinML const trigSys2("TrigSys2");
        PinML const trigSys3("TrigSys3");

        BurstName = "PatternGX1_TrigPin";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            for (uint32_t loopNo = 0; loopNo < 9; loopNo++)
            {
                bool trig1 = loopNo & 1;
                bool trig2 = loopNo & 2;
                bool trig3 = loopNo & 4;

                ////////////////////////////////////////////////////////////////////////////
                // Connect generators
                if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

                ////////////////////////////////////////////////////////////////////////////
                // Connect actors
                SYS.ConnectSyncRef(trigSys1, sync1);
                SYS.ConnectSyncRef(trigSys2, sync2);
                SYS.ConnectSyncRef(trigSys3, sync3);

                //TIME.Wait(0.1);

                SYS.ClearTrigger(trigSys1);
                SYS.ClearTrigger(trigSys2);
                SYS.ClearTrigger(trigSys3);

                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));

                if (RunTime.BreakpointActive("BeforeTest")) {
                    RunTime.Breakpoint("BeforeTest", StringS("Before (23) TriggerPin(PatternMix_TriggerPin\n"));
                }

                TMResultM result = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
                    }
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternGX1_TrigPin_CycleCount);
                CHECK(cycleCount_from_API == PatternGX1_TrigPin_CycleCount);
                if (cycleCount_from_API != PatternGX1_TrigPin_CycleCount) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << PatternGX1_TrigPin_CycleCount << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (15.1) TriggerPin(PatternGX1_TrigPin\n"));
                }

                //TIME.Wait(0.5);

                CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));
                CHECK_EQUAL(trig2, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2)));
                CHECK_EQUAL(trig3, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3)));

                // disconnect
                SYS.DisconnectSyncRef(trigSys1);
                SYS.DisconnectSyncRef(trigSys2);
                SYS.DisconnectSyncRef(trigSys3);

                if (trig1) DIGITAL.DisconnectSyncRef(sync1);
                if (trig2) DIGITAL.DisconnectSyncRef(sync2);
                if (trig3) DIGITAL.DisconnectSyncRef(sync3);
            } // loopNo

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);

    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 TrigPin Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_TrigPin_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_TrigPat_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 15.2) PHX - GX1 TrigPat Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Trigger Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1_TrigPat", "SyncTableGX1_TrigPat");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("GX1_TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////

    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("GX1_TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 15.2) TriggerPat(PatternGX1_TrigPat) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowGX1_Pat1");
        StringS const sync2("SyncRowGX1_Pat2");
        StringS const sync3("SyncRowGX1_Pat3");

        PinML const trigSys1("TrigSys1");
        PinML const trigSys2("TrigSys2");
        PinML const trigSys3("TrigSys3");

        BurstName = "PatternGX1_TrigPat";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            ////////////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefs(BurstName);

            ////////////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigSys1, sync1);
            SYS.ConnectSyncRef(trigSys2, sync2);
            SYS.ConnectSyncRef(trigSys3, sync3);

            SYS.ClearTrigger(trigSys1);
            SYS.ClearTrigger(trigSys2);
            SYS.ClearTrigger(trigSys3);

            //TIME.Wait(0.1);

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));

            TMResultM resultM = DIGITAL.TestPattern(BurstName, true, TM_NOTEST);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_NOTEST);
            if (resultM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
                }
            }

            UnsignedM expectCycles = 33;

            for (uint32_t loopNo = 0; loopNo < 3; loopNo++)
            {
                bool trig1 = (loopNo == 0);
                bool trig2 = (loopNo == 1);
                bool trig3 = (loopNo == 2);

                if (IsOnTester())
                {
                    CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
                CHECK(cycleCount_from_API == expectCycles);
                if (cycleCount_from_API != expectCycles) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << expectCycles << "." << std::endl;
                }

                //TIME.Wait(0.5);

                //CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));
                if (trig1 != SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1))) {
                        std::cout << "    ERROR: ReadTriggerState(trig1))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig1 = " << trig1 << "." << std::endl;
                }
                        
                //CHECK_EQUAL(trig2, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2)));
                if (trig2 != SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2))) {
                        std::cout << "    ERROR: ReadTriggerState(trig2))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig2 = " << trig2 << "." << std::endl;
                }

                //CHECK_EQUAL(trig3, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3)));
                if (trig3 != SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3))) {
                        std::cout << "    ERROR: ReadTriggerState(trig3))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig3 = " << trig3 << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (15.2) TriggerPat(PatternGX1_TrigPat\n"));
                }

                SYS.ClearTrigger(trigSys1);
                SYS.ClearTrigger(trigSys2);
                SYS.ClearTrigger(trigSys3);

                //TIME.Wait(0.1);

                expectCycles += 13;
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            } // loopNo

            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK_EQUAL(TM_PASS, resultM);

            expectCycles += 7;      // 20-13

            UnsignedM cycleCount_from_API;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
            CHECK(cycleCount_from_API == expectCycles);
            if (cycleCount_from_API != expectCycles) {          
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                              << ".  Expected = " << expectCycles << "." << std::endl;
            }

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));

            // disconnect
            SYS.DisconnectSyncRef(trigSys1);
            SYS.DisconnectSyncRef(trigSys2);
            SYS.DisconnectSyncRef(trigSys3);

            DIGITAL.DisconnectSyncRefs();

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);

    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 TrigPat Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_TrigPat_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupGX1_Misc_Test)
{
    if (((hut_debug_code & RUN_Skip) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 16) PHX - GX1 Misc Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX - GX1 Misc Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupGX1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML gx1_pins("GX1_AllPins");

    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {       
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 16.1) TestPattern(PatternGX1_Flag) " << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternGX1_Flag";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternGX1_Flag_CycleCount);
        CHECK(GX1cycleCount_from_API == PatternGX1_Flag_CycleCount);
        if (GX1cycleCount_from_API != PatternGX1_Flag_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternGX1_Flag_CycleCount << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, PatternGX1_Flag_CycleCount_inhibit);
        CHECK(GX1inhibitCycleCount == PatternGX1_Flag_CycleCount_inhibit);
        if (GX1inhibitCycleCount != PatternGX1_Flag_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << PatternGX1_Flag_CycleCount_inhibit << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternGX1_Flag_CycleCount);
            if (GX1cycleCount != PatternGX1_Flag_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternGX1_Flag_CycleCount << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (16.1) TestPattern(PatternGX1_Flag)\n"));
        }
    }

    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX - GX1 Misc Tests" << std::endl;

} // TEST(PHX_TestGroupGX1_Misc_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Burst_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 17) PHX - Mixed Burst Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Burst Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.1) TestPattern(PatternMix_Pass)" << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Pass";
        resultM = DIGITAL.TestPattern(StringS("PatternMix_Pass"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_Pass_CycleCount);
        CHECK(cycleCount_from_API == PatternMix_Pass_CycleCount);
        if (cycleCount_from_API != PatternMix_Pass_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << PatternMix_Pass_CycleCount << "." << std::endl;
        }

        UnsignedM cyclecount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cyclecount_inhibit, PatternMix_Pass_CycleCount_inhibit);
        CHECK_EQUAL(cyclecount_inhibit, PatternMix_Pass_CycleCount_inhibit);
        if (cyclecount_inhibit != PatternMix_Pass_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cyclecount_inhibit 
                          << ".  Expected = " << PatternMix_Pass_CycleCount_inhibit << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Pass_CycleCount);
            if (GX1cycleCount != PatternMix_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_Pass_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Pass_CycleCount);
            if (D96cycleCount != PatternMix_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.1) TestPattern(PatternMix_Pass)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.2) TestPattern(PatternMix_Pass_StopCount) " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatBurstMix_Pass_StopCount";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Pass_Stop_Count);
            if (GX1cycleCount != PatternMix_Pass_Stop_Count) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Pass_Stop_Count << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Pass_Stop_Count);
            if (D96cycleCount != PatternMix_Pass_Stop_Count) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Pass_Stop_Count << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.2) TestPattern(PatternMix_Pass_StopCount)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.3.1) TestPattern(PatternMix_Fail_D96) " << std::endl;
        std::cout << "                             Fail on D96 pins (Only)          " << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_D96";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_Fail_D96_CycleCount);
        CHECK(cycleCount_from_API == PatternMix_Fail_D96_CycleCount);
        if (cycleCount_from_API != PatternMix_Fail_D96_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << PatternMix_Fail_D96_CycleCount << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_D96_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_Fail_D96_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_D96_CycleCount);
            if (D96cycleCount != PatternMix_Fail_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_Fail_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.3.1) TestPattern(PatternMix_Fail_D96)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.3.2) TestPattern(PatternMix_Fail_GX1) " << std::endl;
        std::cout << "                             Fail on GX1 pins (Only)          " << std::endl;
        std::cout << "    ----------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_Fail_GX1_CycleCount);
        CHECK(cycleCount_from_API == PatternMix_Fail_GX1_CycleCount);
        if (cycleCount_from_API != PatternMix_Fail_GX1_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << PatternMix_Fail_GX1_CycleCount << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_Fail_GX1_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_GX1_CycleCount);
            if (D96cycleCount != PatternMix_Fail_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_Fail_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.3.2) TestPattern(PatternMix_Fail_GX1)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.3.3) TestPattern(PatternMix_Fail) " << std::endl;
        std::cout << "                             Fail on D96 & GX1 pins       " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_Fail_CycleCount);
        CHECK(cycleCount_from_API == PatternMix_Fail_CycleCount);
        if (cycleCount_from_API != PatternMix_Fail_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
        }

        UnsignedM cyclecount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cyclecount_inhibit, PatternMix_Fail_CycleCount_inhibit);
        CHECK_EQUAL(cyclecount_inhibit, PatternMix_Fail_CycleCount_inhibit);
        if (cyclecount_inhibit != PatternMix_Fail_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cyclecount_inhibit 
                          << ".  Expected = " << PatternMix_Fail_CycleCount_inhibit << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_CycleCount);
            if (D96cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.3.3) TestPattern(PatternMix_Fail)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.6) TestPattern(PatternMix_Fail) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail";
        StringS SourceFileName = "Mix_Pattern_Fail";           
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_CycleCount);
            if (D96cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }

            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternMix_Fail_NumFailCycleCount);
            if (numPatInfoRecs != PatternMix_Fail_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternMix_Fail_NumFailCycleCount << "." << std::endl;
            }

            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Fail_NumFailCycleCount << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternMix_Fail_NumFailCycleCount]      = { 19, 28, 36, 43, 51, 60, 67 };
                    int expPatternInfoVecOffsetArray[PatternMix_Fail_NumFailCycleCount]  = { 18, 27, 35, 42, 50, 59, 66 };
                    int expPatternInfoSourceLineArray[PatternMix_Fail_NumFailCycleCount] = { 45, 55, 64, 72, 81, 91, 99 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Fail_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Fail_NumFailCycleCount << "." << std::endl;
                }

                if (patternPinInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternMix_Fail_NumFailCycleCount] = { 2, 2, 4, 10, 2, 1, 2 };
                    bool expPatternPinInfoPinStatus[PatternMix_Fail_NumFailCycleCount][Num_Mix_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  false, true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true }, // PinsA, PinsB, PinsC, PinsD, PinsE, PinsF, PinsG, PinsH

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,

                          true,  false, true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,

                          true,  false, true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  false, true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, false, false, false, false, false, false, false,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  false, true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,

                          true,  false, true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  false, true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_Mix_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                } // if
            } // for siteItr

        } // IsOnTester
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.6) TestPattern(PatternMix_Fail_datalog)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.7) TestPattern(PatternMix_Fail) with datalog & IgnoreFail" << std::endl;
        std::cout << "    -----------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        ignoreCount = PatternMix_Fail_Ignore_Count;
        BurstName = "PatternMix_Fail";
        StringS SourceFileName = "Mix_Pattern_Fail";
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        burst_modes.IgnoreCount = ignoreCount;
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_CycleCount);
            if (D96cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == "PatternMix_Fail");
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternMix_Fail_NumFailCycleCount_IgnoreFail);
            if (numPatInfoRecs != PatternMix_Fail_NumFailCycleCount_IgnoreFail) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternMix_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Fail_NumFailCycleCount_IgnoreFail << std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternInfoCountArray[PatternMix_Fail_NumFailCycleCount_IgnoreFail]      = { 43, 51, 60, 67 };
                    int expPatternInfoVecOffsetArray[PatternMix_Fail_NumFailCycleCount_IgnoreFail]  = { 42, 50, 59, 66 };
                    int expPatternInfoSourceLineArray[PatternMix_Fail_NumFailCycleCount_IgnoreFail] = { 72, 81, 91, 99 };
                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount_IgnoreFail);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Fail_NumFailCycleCount_IgnoreFail) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Fail_NumFailCycleCount_IgnoreFail << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternMix_Fail_NumFailCycleCount_IgnoreFail) {
                    int expPatternPinInfoFailingPinsCount[PatternMix_Fail_NumFailCycleCount_IgnoreFail] = { 10, 2, 1, 2};
                    bool expPatternPinInfoPinStatus[PatternMix_Fail_NumFailCycleCount_IgnoreFail][Num_Mix_Pins] = {

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, false, false, false, false, false, false, false,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true }, // PinsA, PinsB, PinsC, PinsD, PinsE, PinsF, PinsG, PinsH

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  false, true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,

                          true,  false, true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  false, true,  true,  true,  true,

                          true,  true,  true,  true,  true,  true,  true,  true, 
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  false, true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_Mix_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.7) TestPattern(PatternMix_Fail_datalog_IgnoreFail)\n"));
        }
    }
            
    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.8) ExecutePattern(PatternMix_Fail)" << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail";
        DIGITAL.ExecutePattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK(resultM == TM_NOTEST);
        if (resultM != TM_NOTEST) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
            }
        }
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Fail_CycleCount);
            if (GX1cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }           
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Fail_CycleCount);
            if (D96cycleCount != PatternMix_Fail_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Fail_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.8) ExecutePattern(PatternMix_Fail)\n"));
        }
    }
    {
        PinML logPinsGXFirst("GX1_PinsE+GX1_PinsG+D96_AllPins");
        PinML logPinsD96First("D96_AllPins+GX1_PinsE+GX1_PinsG");
        DigitalPackedFailsStruct cycleData;

        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.8.1) CaptureFailCycles(PatternMix_Fail)" << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail";
        if (IsOnTester())
        {
            // expected failures in PatternMix_Fail
            ExpectFailData expectCycleData = 
            {
                { 19, set<string>{ "PB02", "PD07" } },
                { 28, set<string>{ "PE01", "PG00" } },
                { 36, set<string>{ "PB00", "PD07", "PE01", "PG01"} },
                { 43, set<string>{ "PB03", "PD00", "PD01", "PD02", "PD03", "PD04", "PD05", "PD06", "PD07", "PG00" } },
                { 51, set<string>{ "PB06", "PD00"} },
                { 60, set<string>{ "PE01"} },
                { 67, set<string>{ "PD03", "PG01"} }
            };
            int startCycle = 1;
            int maxCycles = 1000;
            cycleData = DIGITAL.CaptureFailCycles(logPinsGXFirst, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);

            DumpCaptureByPinNames(cycleData, logPinsGXFirst, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPinsGXFirst, DIGITAL_PACK_BY_CYCLE);
            CheckCaptureResults (cycleData, logPinsGXFirst, DIGITAL_PACK_BY_CYCLE, expectCycleData);
            
            cycleData = DIGITAL.CaptureFailCycles(logPinsD96First, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);

            DumpCaptureByPinNames(cycleData, logPinsD96First, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPinsD96First, DIGITAL_PACK_BY_CYCLE);
            CheckCaptureResults (cycleData, logPinsD96First, DIGITAL_PACK_BY_CYCLE, expectCycleData);
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.8.1) CaptureFailCycles(PatternMix_Fail)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.9) StartPattern(PatternMix_Pass), WaitForPatternResult(), ReadPatternStatus() " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Pass";
        DIGITAL.StartPattern(BurstName);
        resultM = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Pass_CycleCount);
            if (GX1cycleCount != PatternMix_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Pass_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Pass_CycleCount);
            if (D96cycleCount != PatternMix_Pass_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Pass_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.9) StartPattern(PatternMix_Pass), WaitForPatternResult(), ReadPatternStatus()\n"));
        }
    }
    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.10) TestPattern(PatternMix_Fail_D96_Overflow) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_D96_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_D96_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == false);
            if (patternInfo.FailOverflow == true) {
                cout << "D96 Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == false);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.10) TestPattern(PatternMix_Fail_D96_Overflow)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.11) TestPattern(PatternMix_Fail_GX1_Overflow) with datalog" << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_GX1_Overflow";
        StringS SourceFileName = "Mix_Pattern_Fail_GX1_Overflow";            
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "GX1 Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1023;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                    cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                         << patternInfo.NumRecords[*siteItr];
                    cout << ".  Expected = " << newMaxFails << "." << endl;
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.11) TestPattern(PatternMix_Fail_GX1_Overflow)\n"));
        }
    }

    { 
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.12) TestPattern(PatternMix_Fail_Overflow) with datalog " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Fail_Overflow";
        StringS SourceFileName("Mix_Pattern_Fail_Overflow");
        int newMaxFails = 1100;
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PATTERN, newMaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        {
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PATTERN);
            CHECK(patternInfo.FailOverflow == true);
            if (patternInfo.FailOverflow == true) {
                cout << "Mixed Fail overflow, max fails limited to 1023" << endl;
                newMaxFails = 1100; // with more D96 fails ahead
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.FailOverflow[*siteItr] == true);
                if (patternInfo.FailOverflow[*siteItr] == true) {
                    CHECK(patternInfo.NumRecords[*siteItr] == newMaxFails);
                    if (patternInfo.NumRecords[*siteItr] != newMaxFails) {
                        cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                             << patternInfo.NumRecords[*siteItr];
                        cout << ".  Expected = " << newMaxFails << "." << endl;
                    }
                }
            }
        }

        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.12) TestPattern(PatternMix_Fail_Overflow)\n"));
        }
    }


    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------" << std::endl;
        std::cout << "    Performing (Test 17.13) AbortPattern()" << std::endl;
        std::cout << "    -------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_CpuLoop";
        DIGITAL.StartPattern(BurstName);
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
        CHECK(status == DIGITAL_PATTERN_RUNNING);

        DIGITAL.AbortPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (17.13) AbortPattern(PatternMix_CpuLoop)\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital TestGroupMix Burst Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Burst_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_FailLog_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (!IsOnTester()) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 18) D96/GX1 Mix FailLog Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital FailLog Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    BurstName = "PatBurstMix_Fail_IgnoreCount";

    std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

    if (IsOnTester()) {
         // KK_ToDo:  repeat 4 tests below for non-Domain version
        {
            std::cout << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 18.1) CaptureDomainFailCycles(PatBurstMix_Fail_IgnoreCount) by Cycles" << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternMix_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternMix_Fail_NumFailCycleCount_IgnoreFail] = { 43, 51, 60, 67 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (64 pins/2)
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (18.1) CaptureDomainFailCycles(PatBurstMix_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 18.2) CaptureDomainFailCycles(PatBurstMix_Fail_IgnoreCount) by Pins" << std::endl;
            std::cout << "    ------------------------------------------------------------------------------------" << std::endl;

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternMix_Fail_NumFailCycleCount_IgnoreFail };
            int expCycCnt[numSlices][PatternMix_Fail_NumFailCycleCount_IgnoreFail] = {  43, 51, 60, 67 };
            cycleData = DIGITAL.CaptureDomainFailCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(1, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                    if (expNumCycCnt[di] == cycleData.CycleCount[di][*siteItr]) {
                        for (int fci = 0; fci < expNumCycCnt[di]; ++fci) {
                            CHECK_EQUAL(expCycCnt[di][fci], cycleData.FailCycles[di][fci][*siteItr]);
                        }
                    }
                }
            }
            DumpCaptureByPinNames(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (18.2) CaptureDomainFailCycles(PatBurstMix_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Teset 18.3) CaptureAllDomainCycles(PatBurstMix_Fail_IgnoreCount) by Cycles" << std::endl;
            std::cout << "    --------------------------------------------------------------------------------------" << std::endl;

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternMix_Fail_CycleCount };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_CYCLE, startCycle, maxCycles);
            CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
            CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
            CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
            CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(2, cycleData.DataWordSize[di][*siteItr]);
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_CYCLE);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (18.3) CaptureAllDomainCycles(PatBurstMix_Fail_IgnoreCount)");
        }

        {
            std::cout << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------" << std::endl;
            std::cout << "    Performing (Test 18.4) CaptureAllDomainCycles(PatBurstMix_Fail_IgnoreCount) by Pins" << std::endl;
            std::cout << "    -----------------------------------------------------------------------------------" << std::endl;

            int startCycle = 1;
            int maxCycles = 1000;
            const int numSlices = 1;
            int expNumCycCnt[numSlices] = { PatternMix_Fail_CycleCount };
            int expNumWords[numSlices] = { ((PatternMix_Fail_CycleCount + 31) / 32) };
            cycleData = DIGITAL.CaptureAllDomainCycles(logPins, BurstName, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
            CHECK(cycleData.Data.GetSize() == numSlices);
            CHECK(cycleData.DataWordSize.GetSize() == numSlices);
            CHECK(cycleData.CycleCount.GetSize() == numSlices);
            CHECK(cycleData.FailCycles.GetSize() == numSlices);
            CHECK(cycleData.DomainNames.GetSize() == numSlices);
            CHECK(cycleData.DataRatio.GetSize() == numSlices);
            if (cycleData.DataRatio.GetSize() == numSlices) {
                CHECK(cycleData.DataRatio[0] == 1);
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                for (int di = 0; di < cycleData.Data.GetSize(); di++) {
                    CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]); 
                    CHECK_EQUAL(expNumCycCnt[di], cycleData.CycleCount[di][*siteItr]);
                }
            }
            DumpCaptureAsTable(cycleData, logPinsByDomain, DIGITAL_PACK_BY_PINS);
            if (RunTime.BreakpointActive("AfterTest"))
                RunTime.Breakpoint("AfterTest", "After (18.4) CaptureAllDomainCycles(PatBurstMix_Fail_IgnoreCount)");
        }
    } // if OnTester

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital FailLog Tests" << std::endl;

} // TEST(PHX_TestGroupMix_FailLog_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_DSP_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 19) D96/GX1 Mix DSP Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital DSP Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.1) DspSend Parallel v Functional Compare " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)                " << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par_D96");
        StringS sendRef("SendRef_par_D96");
        PinML sendPins ("D96_DspSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_DspSend_Parallel_D96";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Parallel_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Parallel_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_D96_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.1) TestPattern(PatternMix_DspSend_Parallel_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.2) DspCapture Parallel v Functional Drive " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)                 " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_par_D96");
        StringS captureRef("CaptureRef_par_D96");
        PinML capturePins ("D96_DspCapture_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternMix_DspCapture_Parallel_D96";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }
        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: captureData[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Parallel_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Parallel_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.2) TestPattern(PatternMix_DspCapture_Parallel_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.3) DspSend Serial v Functional Compare " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)              " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser_D96");
        StringS sendRef("SendRef_ser_D96");
        PinML sendPins ("D96_DspSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_DspSend_Serial_D96";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Serial_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Serial_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.3) TestPattern(PatternMix_DspSend_Serial_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.4) DspCapture Serial v Functional Drive " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)               " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_ser_D96");
        StringS captureRef("CaptureRef_ser_D96");
        PinML capturePins ("D96_DspCapture_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 7;
        UnsignedS WordSize = 11;
        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternMix_DspCapture_Serial_D96";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D Capture;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, Capture, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            //std::cout << "Capture[" << i << "] = " << Capture[i] << ", MySimCapture[" << i << "] = " << MySimCapture[i] << std::endl;
            CHECK(Capture[i] == MySimCapture[i]);
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Serial_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Serial_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.4) TestPattern(PatternMix_DspCapture_Serial_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.5) DspSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)                 " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par_D96");
        StringS sendRef("SendRef_par_D96");
        PinML sendPins ("D96_DspSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par_D96");
        StringS captureRef("CaptureRef_par_D96");
        PinML capturePins ("D96_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Parallel_D96";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Parallel_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Parallel_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Parallel_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.5) TestPattern(PatternMix_DspSendCapture_Parallel_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.1.6) DspSend Serial v DspCapture Serial " << std::endl;
        std::cout << "                             DSP on D96 pins (Only)             " << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser_D96");
        StringS sendRef("SendRef_ser_D96");
        PinML sendPins ("D96_DspSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser_D96");
        StringS captureRef("CaptureRef_ser_D96");
        PinML capturePins ("D96_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Serial_D96";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Serial_D96_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Serial_D96_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Serial_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_D96_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.1.6) TestPattern(PatternMix_DspSendCapture_Serial_D96)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << "    ---------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.1) DspSend Parallel v Functional Compare " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)                " << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par_GX1");
        StringS sendRef("SendRef_par_GX1");
        PinML sendPins ("GX1_DspSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_DspSend_Parallel_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Parallel_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Parallel_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.1) TestPattern(PatternMix_DspSend_Parallel_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.2) DspCapture Parallel v Functional Drive " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)                 " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_par_GX1");
        StringS captureRef("CaptureRef_par_GX1");
        PinML capturePins ("GX1_DspCapture_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternMix_DspCapture_Parallel_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: captureData[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Parallel_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount =GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Parallel_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.2) TestPattern(PatternMix_DspCapture_Parallel_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.3) DspSend Serial v Functional Compare " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)              " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser_GX1");
        StringS sendRef("SendRef_ser_GX1");
        PinML sendPins ("GX1_DspSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_DSPSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_DspSend_Serial_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Serial_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Serial_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.3) TestPattern(PatternMix_DspSend_Serial_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.4) DspCapture Serial v Functional Drive " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)               " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName("Capture_ser_GX1");
        StringS captureRef("CaptureRef_ser_GX1");
        PinML capturePins ("GX1_DspCapture_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType refType = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins);
        CHECK(refType == UTL_PAT_REF_Capture);
        CHECK(refPins == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 7;
        UnsignedS WordSize = 11;
        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);

        DIGITAL.StartCapture (captureName);

        BurstName = "PatternMix_DspCapture_Serial_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData;
        UnsignedM1D MySimCapture(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            MySimCapture.SetValue(i,j);
        }

        DIGITAL.ReadCapture (captureName, captureData, MySimCapture);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, MaxWords);
        CHECK(WordCount == MaxWords);
        for(int i = 0; i< MaxWords; i++) 
        {
            CHECK(captureData[i] == MySimCapture[i]);
            if (captureData[i] != MySimCapture[i]) {
                std::cout << "    ERROR: captureData[" << i << "] = " << captureData[i] << ".  Expected = " << MySimCapture[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Serial_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Serial_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.4) TestPattern(PatternMix_DspCapture_Serial_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << "    ---------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.5) RegSend Parallel v Functional Compare " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)                " << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("RegSend_par_GX1");
        StringS sendRef("RegSendRef_par");
        PinML sendPins ("GX1_RegSend_Parallel_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_RegSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));

        UnsignedM1D data(MaxWords);
        for (int i = 0, j = 0; i< MaxWords; i++) {
            j = (j>3 ? 0 : 1);
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);

        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_RegSend_Parallel_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_RegSend_Parallel_GX1_CycleCount);
            if (D96cycleCount != PatternMix_RegSend_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_RegSend_Parallel_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_RegSend_Parallel_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_RegSend_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_RegSend_Parallel_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.5) TestPattern(PatternMix_RegSend_Parallel_GX1_CycleCount)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.6) RegSend Serial v Functional Compare " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)              " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("RegSend_ser_GX1");
        StringS sendRef("RegSendRef_ser");
        PinML sendPins ("GX1_RegSend_Serial_Pins");

        UTL::PinML refPins;
        UTL_ReferenceType reftype = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins);
        CHECK(reftype == UTL_PAT_REF_RegSend);
        CHECK(refPins == sendPins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_LSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        BurstName = "PatternMix_RegSend_Serial_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_RegSend_Serial_GX1_CycleCount);
            if (D96cycleCount != PatternMix_RegSend_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_RegSend_Serial_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_RegSend_Serial_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_RegSend_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_RegSend_Serial_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.6) TestPattern(PatternMix_RegSend_Serial_GX1_CycleCount)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.7) DspSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)                 " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par_GX1");
        StringS sendRef("SendRef_par_GX1");
        PinML sendPins ("GX1_DspSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par_GX1");
        StringS captureRef("CaptureRef_par_GX1");
        PinML capturePins ("GX1_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Parallel_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Parallel_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Parallel_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.7) TestPattern(PatternMix_DspSendCapture_Parallel_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.8) DspSend Serial v DspCapture Serial " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)             " << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser_GX1");
        StringS sendRef("SendRef_ser_GX1");
        PinML sendPins ("GX1_DspSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser_GX1");
        StringS captureRef("CaptureRef_ser_GX1");
        PinML capturePins ("GX1_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Serial_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Serial_GX1_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Serial_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.8) TestPattern(PatternMix_DspSendCapture_Serial_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.9) RegSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "                             DSP on GX1 pins (Only)                 " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_par_GX1");
        StringS sendRef("RegSendRef_par_GX1");
        PinML sendPins ("GX1_RegSend_Parallel_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_RegSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_par_GX1");
        StringS captureRef("RegSendCaptureRef_par_GX1");
        PinML capturePins ("GX1_RegSendDspCapture_Parallel_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, UnsignedS(MaxWords));
        UnsignedM1D data(MaxWords);
        for (int i = 0, j=0; i< MaxWords; i++, j++) {
            j = (j>3 ? 0 : 1);
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineParallelCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords));
        DIGITAL.StartCapture (captureName);

        BurstName = "PatternMix_RegSendDspCapture_Parallel_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount);
            if (D96cycleCount != PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_RegSendDspCapture_Parallel_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.9) TestPattern(PatternMix_RegSendDspCapture_Parallel_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.2.10) RegSend Serial v DspCapture Serial " << std::endl;
        std::cout << "                              DSP on GX1 pins (Only)             " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName("Send_ser_GX1");
        StringS sendRef("RegSendRef_ser_GX1");
        PinML sendPins ("GX1_RegSend_Serial_Pins");
        UTL::PinML refPins_send;
        UTL_ReferenceType reftype_send = UTLPatternSupport::GetPinReferenceInfo(sendRef, refPins_send);
        CHECK(reftype_send == UTL_PAT_REF_RegSend);
        CHECK(refPins_send == sendPins);

        StringS captureName("Capture_ser_GX1");
        StringS captureRef("RegSendCaptureRef_ser_GX1");
        PinML capturePins ("GX1_RegSendDspCapture_Serial_Pins");
        UTL::PinML refPins_capture;
        UTL_ReferenceType refType_capture = UTLPatternSupport::GetPinReferenceInfo(captureRef, refPins_capture);
        CHECK(refType_capture == UTL_PAT_REF_Capture);
        CHECK(refPins_capture == capturePins);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;
        DIGITAL.DefineSerialSend(sendPins, sendName, sendRef, "send_group", MaxWords, WordSize, WORD_MSB_FIRST);
        UnsignedM1D data(MaxWords);
        for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
        {
            data.SetValue(i,j);
        }
        DIGITAL.LoadSend (sendName, data);
        DIGITAL.StartSend (sendName);

        DIGITAL.DefineSerialCapture (capturePins, captureName, captureRef, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.StartCapture (captureName);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 1);
        if (getCaptureNames.GetSize() == 1) {
            CHECK(getCaptureNames[0] == captureName);
            if (getCaptureNames[0] == captureName) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins);
                //CHECK(getCaptureInfo.CaptureRef == captureRef);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_RegSendDspCapture_Serial_GX1";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName);

        CHECK((TimeoutStatus.AnyEqual(true)) == false);
        if (TimeoutStatus.AnyEqual(true))
        {
            // The capture did not complete on one site at least.
                std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
        }

        UnsignedM WordCount;
        DIGITAL.ReadCaptureWordCount (captureName, WordCount, UnsignedS(MaxWords));
        CHECK(WordCount == MaxWords);
        if (WordCount != MaxWords) {
            std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
        }

        UnsignedM1D captureData(MaxWords);
        DIGITAL.ReadCapture (captureName, captureData, data);

        for(int i = 0; i < MaxWords; i++) 
        {
            CHECK(captureData[i] == data[i]);
            if (captureData[i] != data[i]) {
                std::cout << "    ERROR: Capture[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_RegSendDspCapture_Serial_GX1_CycleCount);
            if (D96cycleCount != PatternMix_RegSendDspCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_RegSendDspCapture_Serial_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_RegSendDspCapture_Serial_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_RegSendDspCapture_Serial_GX1_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_RegSendDspCapture_Serial_GX1_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.2.10) TestPattern(PatternMix_RegSendDspCapture_Serial_GX1)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << "    ---------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.1) DspSend Parallel v Functional Compare " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins                 " << std::endl;
        std::cout << "    ---------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName_D96("Send_par_D96");
        StringS sendRef_D96("SendRef_par_D96");
        PinML sendPins_D96("D96_DspSend_Parallel_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_par_GX1");
        StringS sendRef_GX1("SendRef_par_GX1");
        PinML sendPins_GX1("GX1_DspSend_Parallel_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins_GX1, sendName_GX1, sendRef_GX1, "Group_par", UnsignedS(MaxWords));
        DIGITAL.DefineParallelSend(sendPins_D96, sendName_D96, sendRef_D96, "Group_par", UnsignedS(MaxWords));

        // KK_ToDo:  Send different data

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);
        DIGITAL.StartSend (sendName_GX1);

        BurstName = "PatternMix_DspSend_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Parallel_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Parallel_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Parallel_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.1) TestPattern(PatternMix_DspSend_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.2) DspCapture Parallel v Functional Drive " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins                  " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName_D96("Capture_par_D96");
        StringS captureRef_D96("CaptureRef_par_D96");
        PinML capturePins_D96("D96_DspCapture_Parallel_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType refType_D96 = UTLPatternSupport::GetPinReferenceInfo(captureRef_D96, refPins_D96);
        CHECK(refType_D96 == UTL_PAT_REF_Capture);
        CHECK(refPins_D96 == capturePins_D96);

        StringS captureName_GX1("Capture_par_GX1");
        StringS captureRef_GX1("CaptureRef_par_GX1");
        PinML capturePins_GX1("GX1_DspCapture_Parallel_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType refType_GX1 = UTLPatternSupport::GetPinReferenceInfo(captureRef_GX1, refPins_GX1);
        CHECK(refType_GX1 == UTL_PAT_REF_Capture);
        CHECK(refPins_GX1 == capturePins_GX1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelCapture (capturePins_D96, captureName_D96, captureRef_D96, UnsignedS(MaxWords));
        DIGITAL.DefineParallelCapture (capturePins_GX1, captureName_GX1, captureRef_GX1, UnsignedS(MaxWords));

        StringS1D captures(2);
        captures[0] = captureName_D96;
        captures[1] = captureName_GX1;

        DIGITAL.StartCapture (captures);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 2);
        if (getCaptureNames.GetSize() == 2) {
            int i = ((getCaptureNames[0] == captureName_GX1) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_GX1);
            if (getCaptureNames[i] == captureName_GX1) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_GX1);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins_GX1);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_GX1);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins_GX1.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
            else {
                std::cout << "    ERROR: getCaptureNames[" << i << "] = " << getCaptureNames[i] 
                          << ".  Expected = " << captureName_GX1 << "." << std::endl;

            }
            i = ((getCaptureNames[0] == captureName_D96) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_D96);
            if (getCaptureNames[i] == captureName_D96) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_D96);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins_D96);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_D96);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins_D96.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
            else {
                std::cout << "    ERROR: getCaptureNames[" << i << "] = " << getCaptureNames[i] 
                          << ".  Expected = " << captureName_D96 << "." << std::endl;

            }
        }

        BurstName = "PatternMix_DspCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        {   // D96
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_D96);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData;
            UnsignedM1D MySimCapture(MaxWords);
            for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
            {
                MySimCapture.SetValue(i,j);
            }


            DIGITAL.ReadCapture (captureName_D96, captureData, MySimCapture);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_D96, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            for(int i = 0; i< MaxWords; i++) 
            {
                CHECK(captureData[i] == MySimCapture[i]);
                if (captureData[i] != MySimCapture[i]) {
                    std::cout << "    ERROR: captureData_D96[" << i << "] = " << captureData[i] 
                              << ".  Expected = " << MySimCapture[i] << "." << std::endl;
                }

            }
        }            

        {   // GX1
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_GX1);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData;
            UnsignedM1D MySimCapture(MaxWords);
            for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
            {
                MySimCapture.SetValue(i,j);
            }

            DIGITAL.ReadCapture (captureName_GX1, captureData, MySimCapture);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_GX1, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            for(int i = 0; i< MaxWords; i++) 
            {
                CHECK(captureData[i] == MySimCapture[i]);
                if (captureData[i] != MySimCapture[i]) {
                    std::cout << "    ERROR: captureData_GX1[" << i << "] = " << captureData[i] 
                              << ".  Expected = " << MySimCapture[i] << "." << std::endl;
                }

            }
        }            

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Parallel_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount =GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Parallel_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Parallel_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.2) TestPattern(PatternMix_DspCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.3) DspSend Serial v Functional Compare " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins               " << std::endl;
        std::cout << "    -------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName_D96("Send_ser_D96");
        StringS sendRef_D96("SendRef_ser_D96");
        PinML sendPins_D96("D96_DspSend_Serial_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_ser_GX1");
        StringS sendRef_GX1("SendRef_ser_GX1");
        PinML sendPins_GX1("GX1_DspSend_Serial_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        StringS sendGroupName("send_group");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 9;
        UnsignedS WordSize = 5;

        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        BurstName = "PatternMix_DspSend_Serial";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }
        
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSend_Serial_CycleCount);
            if (D96cycleCount != PatternMix_DspSend_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSend_Serial_CycleCount);
            if (GX1cycleCount != PatternMix_DspSend_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSend_Serial_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.3) TestPattern(PatternMix_DspSend_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.4) DspCapture Serial v Functional Drive " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins                " << std::endl;
        std::cout << "    --------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS captureName_D96("Capture_ser_D96");
        StringS captureRef_D96("CaptureRef_ser_D96");
        PinML capturePins_D96("D96_DspCapture_Serial_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType refType_D96 = UTLPatternSupport::GetPinReferenceInfo(captureRef_D96, refPins_D96);
        CHECK(refType_D96 == UTL_PAT_REF_Capture);
        CHECK(refPins_D96 == capturePins_D96);

        StringS captureName_GX1("Capture_ser_GX1");
        StringS captureRef_GX1("CaptureRef_ser_GX1");
        PinML capturePins_GX1("GX1_DspCapture_Serial_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType refType_GX1 = UTLPatternSupport::GetPinReferenceInfo(captureRef_GX1, refPins_GX1);
        CHECK(refType_GX1 == UTL_PAT_REF_Capture);
        CHECK(refPins_GX1 == capturePins_GX1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 7;
        UnsignedS WordSize = 11;
        DIGITAL.DefineSerialCapture (capturePins_D96, captureName_D96, captureRef_D96, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);
        DIGITAL.DefineSerialCapture (capturePins_GX1, captureName_GX1, captureRef_GX1, UnsignedS(MaxWords), WordSize, WORD_LSB_FIRST);

        StringS1D captures(2);
        captures[0] = captureName_D96;
        captures[1] = captureName_GX1;

        DIGITAL.StartCapture (captures);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 2);
        if (getCaptureNames.GetSize() == 2) {
            int i = ((getCaptureNames[0] == captureName_D96) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_D96);
            if (getCaptureNames[i] == captureName_D96) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_D96);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins_D96);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_D96);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_LSB_FIRST);
            }
            i = ((getCaptureNames[0] == captureName_GX1) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_GX1);
            if (getCaptureNames[i] == captureName_GX1) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_GX1);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins_GX1);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_GX1);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_LSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        { // D96
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_D96);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData;
            UnsignedM1D MySimCapture(MaxWords);
            for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
            {
                MySimCapture.SetValue(i,j);
            }

            DIGITAL.ReadCapture (captureName_D96, captureData, MySimCapture);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_D96, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            for(int i = 0; i< MaxWords; i++) 
            {
                CHECK(captureData[i] == MySimCapture[i]);
                if (captureData[i] != MySimCapture[i]) {
                    std::cout << "    ERROR: captureData_D96[" << i << "] = " << captureData[i] 
                              << ".  Expected = " << MySimCapture[i] << "." << std::endl;
                }
            }
        }

        { // GX1
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_GX1);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Serial Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData;
            UnsignedM1D MySimCapture(MaxWords);
            for(int i = 0, j=(MaxWords-1); i < MaxWords; i++, j--) 
            {
                MySimCapture.SetValue(i,j);
            }

            DIGITAL.ReadCapture (captureName_GX1, captureData, MySimCapture);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_GX1, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            for(int i = 0; i< MaxWords; i++) 
            {
                CHECK(captureData[i] == MySimCapture[i]);
                if (captureData[i] != MySimCapture[i]) {
                    std::cout << "    ERROR: captureData_GX1[" << i << "] = " << captureData[i] 
                              << ".  Expected = " << MySimCapture[i] << "." << std::endl;
                }
            }
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspCapture_Serial_CycleCount);
            if (D96cycleCount != PatternMix_DspCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspCapture_Serial_CycleCount);
            if (GX1cycleCount != PatternMix_DspCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspCapture_Serial_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.4) TestPattern(PatternMix_DspCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.5) DspSend Parallel v DspCapture Parallel " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins                  " << std::endl;
        std::cout << "    ----------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName_D96("Send_par_D96");
        StringS sendRef_D96("SRef_p_D96");
        PinML sendPins_D96("D96_DspSend_Parallel_Pins");
        UTL::PinML refPins_send_D96;
        UTL_ReferenceType reftype_send_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_send_D96);
        CHECK(reftype_send_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send_D96 == sendPins_D96);

        StringS captureName_D96("Capture_par_D96");
        StringS captureRef_D96("CRef_p_D96");
        PinML capturePins_D96("D96_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture_D96;
        UTL_ReferenceType refType_capture_D96 = UTLPatternSupport::GetPinReferenceInfo(captureRef_D96, refPins_capture_D96);
        CHECK(refType_capture_D96 == UTL_PAT_REF_Capture);
        CHECK(refPins_capture_D96 == capturePins_D96);

        StringS sendGroupName("send_group");

        StringS sendName_GX1("Send_par_GX1");
        StringS sendRef_GX1("SRef_p_GX1");
        PinML sendPins_GX1("GX1_DspSend_Parallel_Pins");
        UTL::PinML refPins_send_GX1;
        UTL_ReferenceType reftype_send_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_send_GX1);
        CHECK(reftype_send_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send_GX1 == sendPins_GX1);

        StringS captureName_GX1("Capture_par_GX1");
        StringS captureRef_GX1("CRef_p_GX1");
        PinML capturePins_GX1("GX1_DspCapture_Parallel_Pins");
        UTL::PinML refPins_capture_GX1;
        UTL_ReferenceType refType_capture_GX1 = UTLPatternSupport::GetPinReferenceInfo(captureRef_GX1, refPins_capture_GX1);
        CHECK(refType_capture_GX1 == UTL_PAT_REF_Capture);
        CHECK(refPins_capture_GX1 == capturePins_GX1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 16;
        DIGITAL.DefineParallelSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, UnsignedS(MaxWords));
        DIGITAL.DefineParallelSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, UnsignedS(MaxWords));

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        StringS1D getSendNames = DIGITAL.GetSendNames();
        CHECK(getSendNames.GetSize() == 2);
        if (getSendNames.GetSize() == 2) {
            int i = ((getSendNames[0] == sendName_D96) ? 0 : 1);
            CHECK(getSendNames[i] == sendName_D96);
            if (getSendNames[i] == sendName_D96) {
                DigitalSendInfoStruct getSendInfo = DIGITAL.GetSendInfo(sendName_D96);
                CHECK(getSendInfo.Type == DIGITAL_SEND_PARALLEL);
                CHECK(getSendInfo.Pins == sendPins_D96);
                CHECK(getSendInfo.SendRef == sendRef_D96);
                CHECK(getSendInfo.GroupName == sendGroupName);
                CHECK(getSendInfo.WordCount == MaxWords);
                CHECK(getSendInfo.WordSize == sendPins_D96.GetNumPins());
                CHECK(getSendInfo.WordOrientation == WORD_MSB_FIRST);
            }
            i = ((getSendNames[0] == sendName_GX1) ? 0 : 1);
            CHECK(getSendNames[i] == sendName_GX1);
            if (getSendNames[i] == sendName_GX1) {
                DigitalSendInfoStruct getSendInfo = DIGITAL.GetSendInfo(sendName_GX1);
                CHECK(getSendInfo.Type == DIGITAL_SEND_PARALLEL);
                CHECK(getSendInfo.Pins == sendPins_GX1);
                CHECK(getSendInfo.SendRef == sendRef_GX1);
                CHECK(getSendInfo.GroupName == sendGroupName);
                CHECK(getSendInfo.WordCount == MaxWords);
                CHECK(getSendInfo.WordSize == sendPins_GX1.GetNumPins());
                CHECK(getSendInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        DIGITAL.DefineParallelCapture (capturePins_D96, captureName_D96, captureRef_D96, UnsignedS(MaxWords));
        DIGITAL.DefineParallelCapture (capturePins_GX1, captureName_GX1, captureRef_GX1, UnsignedS(MaxWords));

        StringS1D captures(2);
        captures[0] = captureName_D96;
        captures[1] = captureName_GX1;

        DIGITAL.StartCapture (captures);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 2);
        if (getCaptureNames.GetSize() == 2) {
            int i = ((getCaptureNames[0] == captureName_D96) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_D96);
            if (getCaptureNames[i] == captureName_D96) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_D96);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins_D96);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_D96);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins_D96.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
            i = ((getCaptureNames[0] == captureName_GX1) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_GX1);
            if (getCaptureNames[i] == captureName_GX1) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_GX1);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_PARALLEL);
                CHECK(getCaptureInfo.Pins == capturePins_GX1);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_GX1);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == capturePins_GX1.GetNumPins());
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Parallel";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        {   // D96
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_D96);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData(MaxWords);
            DIGITAL.ReadCapture (captureName_D96, captureData, data);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_D96, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            if (WordCount != MaxWords) {
                std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
            }

            for(int i = 0; i < MaxWords; i++) 
            {
                CHECK(captureData[i] == data[i]);
                if (captureData[i] != data[i]) {
                    std::cout << "    ERROR: captureData_D96[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
                }
            }
        }
        {   // GX1
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_GX1);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData(MaxWords);
            DIGITAL.ReadCapture (captureName_GX1, captureData, data);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_GX1, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            if (WordCount != MaxWords) {
                std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
            }

            for(int i = 0; i < MaxWords; i++) 
            {
                CHECK(captureData[i] == data[i]);
                if (captureData[i] != data[i]) {
                    std::cout << "    ERROR: captureData_GX1[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
                }
            }
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Parallel_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Parallel_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Parallel_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Parallel_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.5) TestPattern(PatternMix_DspSendCapture_Parallel)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 19.3.6) DspSend Serial v DspCapture Serial " << std::endl;
        std::cout << "                             DSP on D96 & GX1 pins              " << std::endl;
        std::cout << "    ------------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        StringS sendName_D96("Send_ser_D96");
        StringS sendRef_D96("SRef_s_D96");
        PinML sendPins_D96("D96_DspSend_Serial_Pins");
        UTL::PinML refPins_send_D96;
        UTL_ReferenceType reftype_send_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_send_D96);
        CHECK(reftype_send_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send_D96 == sendPins_D96);

        StringS captureName_D96("Capture_ser_D96");
        StringS captureRef_D96("CRef_s_D96");
        PinML capturePins_D96("D96_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture_D96;
        UTL_ReferenceType refType_capture_D96 = UTLPatternSupport::GetPinReferenceInfo(captureRef_D96, refPins_capture_D96);
        CHECK(refType_capture_D96 == UTL_PAT_REF_Capture);
        CHECK(refPins_capture_D96 == capturePins_D96);

        StringS sendGroupName("send_group");

        StringS sendName_GX1("Send_ser_GX1");
        StringS sendRef_GX1("SRef_s_GX1");
        PinML sendPins_GX1("GX1_DspSend_Serial_Pins");
        UTL::PinML refPins_send_GX1;
        UTL_ReferenceType reftype_send_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_send_GX1);
        CHECK(reftype_send_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_send_GX1 == sendPins_GX1);

        StringS captureName_GX1("Capture_ser_GX1");
        StringS captureRef_GX1("CRef_s_GX1");
        PinML capturePins_GX1("GX1_DspCapture_Serial_Pins");
        UTL::PinML refPins_capture_GX1;
        UTL_ReferenceType refType_capture_GX1 = UTLPatternSupport::GetPinReferenceInfo(captureRef_GX1, refPins_capture_GX1);
        CHECK(refType_capture_GX1 == UTL_PAT_REF_Capture);
        CHECK(refPins_capture_GX1 == capturePins_GX1);

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 5;
        UnsignedS WordSize = 9;

        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,i);
        }
        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        StringS1D getSendNames = DIGITAL.GetSendNames();
        CHECK(getSendNames.GetSize() == 2);
        if (getSendNames.GetSize() == 2) {
            CHECK(getSendNames[0] == sendName_GX1);
            if (getSendNames[0] == sendName_GX1) {
                DigitalSendInfoStruct getSendInfo = DIGITAL.GetSendInfo(sendName_GX1);
                CHECK(getSendInfo.Type == DIGITAL_SEND_SERIAL);
                CHECK(getSendInfo.Pins == sendPins_GX1);
                CHECK(getSendInfo.SendRef == sendRef_GX1);
                CHECK(getSendInfo.GroupName == sendGroupName);
                CHECK(getSendInfo.WordCount == MaxWords);
                CHECK(getSendInfo.WordSize == WordSize);
                CHECK(getSendInfo.WordOrientation == WORD_MSB_FIRST);
            }
            CHECK(getSendNames[1] == sendName_D96);
            if (getSendNames[1] == sendName_D96) {
                DigitalSendInfoStruct getSendInfo = DIGITAL.GetSendInfo(sendName_D96);
                CHECK(getSendInfo.Type == DIGITAL_SEND_SERIAL);
                CHECK(getSendInfo.Pins == sendPins_D96);
                CHECK(getSendInfo.SendRef == sendRef_D96);
                CHECK(getSendInfo.GroupName == sendGroupName);
                CHECK(getSendInfo.WordCount == MaxWords);
                CHECK(getSendInfo.WordSize == WordSize);
                CHECK(getSendInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        DIGITAL.DefineSerialCapture (capturePins_D96, captureName_D96, captureRef_D96, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialCapture (capturePins_GX1, captureName_GX1, captureRef_GX1, UnsignedS(MaxWords), WordSize, WORD_MSB_FIRST);

        StringS1D captures(2);
        captures[0] = captureName_D96;
        captures[1] = captureName_GX1;

        DIGITAL.StartCapture (captures);

        StringS1D getCaptureNames = DIGITAL.GetCaptureNames();
        CHECK(getCaptureNames.GetSize() == 2);
        if (getCaptureNames.GetSize() == 2) {
            int i = ((getCaptureNames[0] == captureName_D96) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_D96);
            if (getCaptureNames[i] == captureName_D96) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_D96);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                if (getCaptureInfo.Type != DIGITAL_CAPTURE_SERIAL) {
                    std::cout << "    ERROR: GetCaptureInfo.Type= " << getCaptureInfo.Type << ".  Expected = " << DIGITAL_CAPTURE_SERIAL << "." << std::endl;
                }
                CHECK(getCaptureInfo.Pins == capturePins_D96);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_D96);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
            i = ((getCaptureNames[0] == captureName_GX1) ? 0 : 1);
            CHECK(getCaptureNames[i] == captureName_GX1);
            if (getCaptureNames[i] == captureName_GX1) {
                DigitalCaptureInfoStruct getCaptureInfo = DIGITAL.GetCaptureInfo(captureName_GX1);
                CHECK(getCaptureInfo.Type == DIGITAL_CAPTURE_SERIAL);
                CHECK(getCaptureInfo.Pins == capturePins_GX1);
                //CHECK(getCaptureInfo.CaptureRef == captureRef_GX1);
                CHECK(getCaptureInfo.MaxWords == MaxWords);
                CHECK(getCaptureInfo.WordSize == WordSize);
                CHECK(getCaptureInfo.WordOrientation == WORD_MSB_FIRST);
            }
        }

        BurstName = "PatternMix_DspSendCapture_Serial";
        resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        {   // D96
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_D96);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData(MaxWords);
            DIGITAL.ReadCapture (captureName_D96, captureData, data);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_D96, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            if (WordCount != MaxWords) {
                std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
            }

            for(int i = 0; i < MaxWords; i++) 
            {
                CHECK(captureData[i] == data[i]);
                if (captureData[i] != data[i]) {
                    std::cout << "    ERROR: captureData_D96[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
                }
            }
        }
        {   // GX1
            BoolM TimeoutStatus = DIGITAL.WaitForCapture (captureName_GX1);

            CHECK((TimeoutStatus.AnyEqual(true)) == false);
            if (TimeoutStatus.AnyEqual(true))
            {
                // The capture did not complete on one site at least.
                    std::cout << "    ERROR: Parallel Capture Timeout! " << TimeoutStatus << ".  Expected = TM_FAIL." << std::endl;
            }

            UnsignedM1D captureData(MaxWords);
            DIGITAL.ReadCapture (captureName_GX1, captureData, data);

            UnsignedM WordCount;
            DIGITAL.ReadCaptureWordCount (captureName_GX1, WordCount, UnsignedS(MaxWords));
            CHECK(WordCount == MaxWords);
            if (WordCount != MaxWords) {
                std::cout << "    ERROR: Capture WordCount = " << WordCount << ".  Expected = " << MaxWords << "." << std::endl;
            }

            for(int i = 0; i < MaxWords; i++) 
            {
                CHECK(captureData[i] == data[i]);
                if (captureData[i] != data[i]) {
                    std::cout << "    ERROR: captureData_D96[" << i << "] = " << captureData[i] << ".  Expected = " << data[i] << "." << std::endl;
                }
            }
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_DspSendCapture_Serial_CycleCount);
            if (D96cycleCount != PatternMix_DspSendCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_DspSendCapture_Serial_CycleCount);
            if (GX1cycleCount != PatternMix_DspSendCapture_Serial_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_DspSendCapture_Serial_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (19.3.6) TestPattern(PatternMix_DspSendCapture_Serial)\n"));
        }

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital DSP Tests" << std::endl;

} // TEST(PHX_TestGroupMix_DSP_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Scan_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 20) D96/GX1 Mix Scan Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Scan Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix_Scan");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 20.1) TestPattern(PatternMix_Scan_D96) " << std::endl;
        std::cout << "                           Scan on D96 pins (Only)          " << std::endl;
        std::cout << "    --------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Scan_D96";
        StringS SourceFileName("Mix_Pattern_Scan_D96");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Scan_D96_CycleCount);
            if (D96cycleCount != PatternMix_Scan_D96_CycleCount) {
                std::cout << "    ERROR: Scan burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Scan_D96_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Scan_D96_CycleCount);
            if (GX1cycleCount != PatternMix_Scan_D96_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Scan_D96_CycleCount << "." << std::endl;
            }

            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternMix_Scan_D96_NumFailCycleCount);
            if (numPatInfoRecs != PatternMix_Scan_D96_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternMix_Scan_D96_NumFailCycleCount << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Scan_D96_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_D96_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Scan_D96_NumFailCycleCount << "." <<std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternMix_Scan_D96_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternMix_Scan_D96_NumFailCycleCount]      = { 140,141,142,143,144,145,146,147,148,149,159,168,195,204 };
                    int expPatternInfoVecOffsetArray[PatternMix_Scan_D96_NumFailCycleCount]  = {  29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29 };
                    int expPatternInfoSourceLineArray[PatternMix_Scan_D96_NumFailCycleCount] = {  68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68, 68 };
                    int expPatternInfoScanRegArray[PatternMix_Scan_D96_NumFailCycleCount]    = {   1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };
                    int expPatternInfoScanBitArray[PatternMix_Scan_D96_NumFailCycleCount]    = {  11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 30, 39, 66, 75 };

                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(expPatternInfoScanRegArray[ii], patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(expPatternInfoScanBitArray[ii], patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_D96_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_D96_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Scan_D96_NumFailCycleCount << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_D96_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternMix_Scan_D96_NumFailCycleCount] = { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 };
                    bool expPatternPinInfoPinStatus[PatternMix_Scan_D96_NumFailCycleCount][Num_Mix_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_Mix_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    } //for ii
                } // if
            } // for site
        } // IsOnTester
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (20.1) TestPattern(PatternMix_Scan_D96)\n"));
        }
    } // (Test 16.1)

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 20.2) TestPattern(PatternMix_Scan_GX1) " << std::endl;
        std::cout << "                           Scan on GX1 pins (Only)          " << std::endl;
        std::cout << "    --------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Scan_GX1";
        StringS SourceFileName("Mix_Pattern_Scan_GX1");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Scan_GX1_CycleCount);
            if (D96cycleCount != PatternMix_Scan_GX1_CycleCount) {
                std::cout << "    ERROR: Scan burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Scan_GX1_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Scan_GX1_CycleCount);
            if (GX1cycleCount != PatternMix_Scan_GX1_CycleCount) {
                std::cout << "    ERROR: Scan burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Scan_GX1_CycleCount << "." << std::endl;
            }
            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternMix_Scan_GX1_NumFailCycleCount);
            if (numPatInfoRecs != PatternMix_Scan_GX1_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternMix_Scan_GX1_NumFailCycleCount << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Scan_GX1_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_GX1_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternMix_Scan_GX1_NumFailCycleCount" << "." <<std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternMix_Scan_GX1_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternMix_Scan_GX1_NumFailCycleCount]      = { 156,157,158,159,160,161,162,163,164,165,166,177,188,199,210,221 };
                    int expPatternInfoVecOffsetArray[PatternMix_Scan_GX1_NumFailCycleCount]  = {  45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45, 45 };
                    int expPatternInfoSourceLineArray[PatternMix_Scan_GX1_NumFailCycleCount] = {  85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85, 85 };
                    int expPatternInfoScanRegArray[PatternMix_Scan_GX1_NumFailCycleCount]    = {   1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1 };
                    int expPatternInfoScanBitArray[PatternMix_Scan_GX1_NumFailCycleCount]    = {  11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 32, 43, 54, 65, 76 };

                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(expPatternInfoScanRegArray[ii], patternInfo.ScanRegister[*siteItr][0]);
                        CHECK_EQUAL(expPatternInfoScanBitArray[ii], patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_GX1_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_GX1_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << "PatternMix_Scan_GX1_NumFailCycleCount" << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_GX1_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternMix_Scan_GX1_NumFailCycleCount] = { 1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1 };
                    bool expPatternPinInfoPinStatus[PatternMix_Scan_GX1_NumFailCycleCount][Num_Mix_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },


                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_Mix_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    }
                }
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (20.2) TestPattern(PatternMix_Scan_GX1)\n"));
        }

    } // (Test 16.2)

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 20.3) TestPattern(PatternMix_Scan) " << std::endl;
        std::cout << "                           Scan on D96 & GX1 pins       " << std::endl;
        std::cout << "    ----------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Scan";
        StringS SourceFileName("Mix_Pattern_Scan");
        DigitalBurstModes burst_modes(DIGITAL_COLLECT_PIN_FAILS, MaxFails);
        resultM = DIGITAL.TestPattern(BurstName, burst_modes, true, TM_FAIL);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }
        patternInfo = DIGITAL.GetPatternInfo();
        patternPinInfo = DIGITAL.GetPatternPinInfo();
        DumpPatternInfo(patternInfo);
        DumpPatternPinInfo(patternPinInfo);
        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Scan_CycleCount);
            if (D96cycleCount != PatternMix_Scan_CycleCount) {
                std::cout << "    ERROR: Scan burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Scan_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Scan_CycleCount);
            if (GX1cycleCount != PatternMix_Scan_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Scan_CycleCount << "." << std::endl;
            }

            CHECK(patternInfo.BurstName == BurstName);
            CHECK(patternInfo.PatternObject != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            //CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS); // if datalog is turned On, the mode will be set to DIGITAL_COLLECT_ALL_PINS
            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            CHECK(numPatInfoRecs == PatternMix_Scan_NumFailCycleCount);
            if (numPatInfoRecs != PatternMix_Scan_NumFailCycleCount) {
                std::cout << "    ERROR: DIGITAL.GetNumPatternInfoRecs() = " << numPatInfoRecs 
                          << ".  Expected = " << PatternMix_Scan_NumFailCycleCount << "." << std::endl;
            }
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
                CHECK(patternInfo.NumRecords[*siteItr] == PatternMix_Scan_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Scan_NumFailCycleCount << "." <<std::endl;
                }
                if (patternInfo.NumRecords[*siteItr] == PatternMix_Scan_NumFailCycleCount) {
                    int expPatternInfoCountArray[PatternMix_Scan_NumFailCycleCount]      = {  3,111,119,140,141,142,143,144,145,146,147,148,149,153,175,220 };
                    int expPatternInfoVecOffsetArray[PatternMix_Scan_NumFailCycleCount]  = {  2, 10, 18, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 40 };
                    int expPatternInfoSourceLineArray[PatternMix_Scan_NumFailCycleCount] = { 38, 48, 57, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 73, 85 };
                    int expPatternInfoScanRegArray[PatternMix_Scan_NumFailCycleCount]    = { -1, -1, -1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1,  1, -1 };
                    int expPatternInfoScanBitArray[PatternMix_Scan_NumFailCycleCount]    = { -1, -1, -1, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 24, 46, -1 };

                    for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                        CHECK(patternInfo.PatternObject[*siteItr][ii] != UTL_VOID);
                        CHECK_EQUAL(expPatternInfoVecOffsetArray[ii], patternInfo.VecOffset[*siteItr][ii]);
                        CHECK(patternInfo.SourceFile[*siteItr][ii] == SourceFileName);
                        CHECK_EQUAL(expPatternInfoSourceLineArray[ii], patternInfo.SourceLine[*siteItr][ii]);
                        CHECK_EQUAL(expPatternInfoScanRegArray[ii], patternInfo.ScanRegister[*siteItr][ii]);
                        CHECK_EQUAL(expPatternInfoScanBitArray[ii], patternInfo.ScanBit[*siteItr][ii]);
                    }
                }
            }
/*
            CHECK(patternInfo.DataRatio.GetSize() == 1);
            if (patternInfo.DataRatio.GetSize() == 1) {
                CHECK(patternInfo.DataRatio[0] == 1);
            }
            else {
                std::cout << "    ERROR: patternInfo.DataRatio.GetSize() = [" << patternInfo.DataRatio.GetSize() 
                          << "].  Expected = " << "1." << std::endl;
                std::cout << "    ***** SPR154471 ***** " << std::endl;
            }
*/
            CHECK(patternPinInfo.Pins != UTL_VOID);
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                CHECK(patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_NumFailCycleCount);
                if (patternInfo.NumRecords[*siteItr] != PatternMix_Scan_NumFailCycleCount) {
                    std::cout << "    ERROR: patternInfo.NumRecords[" << *siteItr << "] = " << patternInfo.NumRecords[*siteItr] 
                              << ".  Expected = " << PatternMix_Scan_NumFailCycleCount << "." << std::endl;
                }
                if (patternPinInfo.NumRecords[*siteItr] == PatternMix_Scan_NumFailCycleCount) {
                    int expPatternPinInfoFailingPinsCount[PatternMix_Scan_NumFailCycleCount] = { 1, 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 2 };
                    bool expPatternPinInfoPinStatus[PatternMix_Scan_NumFailCycleCount][Num_Mix_Pins] = {
                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  false, true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  false,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  false, true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          false, true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true },

                        { true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  false, true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          true,  true,  true,  true,  true,  true,  true,  true,  
                          false, true,  true,  true,  true,  true,  true,  true }
                    };
                    for (int ii = 0; ii < patternPinInfo.NumRecords[*siteItr]; ++ii) {
                        CHECK_EQUAL(expPatternPinInfoFailingPinsCount[ii], patternPinInfo.FailingPinsCount[*siteItr][ii]);
                        for (int jj = 0; jj < Num_Mix_Pins; ++jj) {
                            CHECK_EQUAL(expPatternPinInfoPinStatus[ii][jj], patternPinInfo.PinStatus[*siteItr][ii][jj]);
                            if (patternPinInfo.PinStatus[*siteItr][ii][jj] != expPatternPinInfoPinStatus[ii][jj]) {
                                std::cout << "    ERROR: patternPinInfo.PinStatus[" << *siteItr << "][" << ii << "][" << jj << "] = " << patternPinInfo.PinStatus[*siteItr][ii][jj] << ".  Expected = " << expPatternPinInfoPinStatus[ii][jj] << "." << std::endl;
                            }
                        }
                    } //for ii
                } // if
            } // for site
        } // IsOnTester
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (20.3) TestPattern(PatternMix_Scan)\n"));
        }
    } // (Test 16.3)

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital Scan Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Scan_Test)


//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Loop_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 21) D96/GX1 Mix Loop Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Loop Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;
    DigitalPatternInfoStruct patternInfo;
    DigitalPatternPinStruct patternPinInfo;
    DigitalPackedFailsStructArray cycleData;
    DigitalPatternStatusM status;
    BoolM FlagStatus;
    BoolM TimeOutStatus;

    std::cout << std::endl;
    std::cout << "    -------------------------------------------------------------------------------------" << std::endl;
    std::cout << "    Performing (Test 21.1.a) ModifyLoopCounter(), ModifyRepeatCounter(), WaitForPattern()" << std::endl;
    std::cout << "    -------------------------------------------------------------------------------------" << std::endl;

    {
        BurstName = "PatternMix_Loop";
        DIGITAL.ModifyRepeatCounter("PatternMix_Loop.RPT_LABEL", 301); 
        DIGITAL.ModifyLoopCounter("PatternMix_Loop.LOOP_LABEL", 201);
        DIGITAL.StartPattern(BurstName);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Loop_CycleCount_Modified);
            if (GX1cycleCount != PatternMix_Loop_CycleCount_Modified) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Loop_CycleCount_Modified << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Loop_CycleCount_Modified);
            if (D96cycleCount != PatternMix_Loop_CycleCount_Modified) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Loop_CycleCount_Modified << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (Test 21.1.a) ModifyLoopCounter(201), ModifyRepeatCounter(301), WaitForPattern()\n"));
        }

        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()" << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------------" << std::endl;

        DIGITAL.ModifyRepeatCounter("PatternMix_Loop.RPT_LABEL", 101); 
        DIGITAL.ModifyLoopCounter("PatternMix_Loop.LOOP_LABEL", 101);
        DIGITAL.StartPattern(BurstName);
        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);
        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Loop_CycleCount);
            if (GX1cycleCount != PatternMix_Loop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_Loop_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Loop_CycleCount);
            if (D96cycleCount != PatternMix_Loop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_Loop_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (Test 21.1.b) ModifyLoopCounter(Restored), ModifyRepeatCounter(Restored), WaitForPattern()\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.2) Conditional Loops " << std::endl;
        std::cout << "    -----------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_CLoop";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F1, true);
            CHECK(TimeOutStatus == true);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_F2, true);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        DIGITAL.ReadFlag(DIGITAL_FLAG_F1, FlagStatus, false);
        CHECK(FlagStatus == false);
        DIGITAL.ReadFlag(DIGITAL_FLAG_F2, FlagStatus, true);
        CHECK(FlagStatus == true);

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_CLoop_CycleCount);
            if (D96cycleCount != PatternMix_CLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_CLoop_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_CLoop_CycleCount);
            if (GX1cycleCount != PatternMix_CLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_CLoop_CycleCount << "." << std::endl;
            }

        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.2) (PatternMix_CLoop)\n"));
        }

    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.3) CPU Loops " << std::endl;
        std::cout << "    ---------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_CpuLoop2";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
        CHECK(status == DIGITAL_PATTERN_IDLE);

        if (IsOnTester()) {
            DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, FlagStatus, false);
            CHECK(FlagStatus == false);
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount >= PatternMix_CpuLoop2_CycleCount_min);
            if (D96cycleCount < PatternMix_CpuLoop2_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = minimum " << PatternMix_CpuLoop2_CycleCount_min << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount >= PatternMix_CpuLoop2_CycleCount_min);
            if (GX1cycleCount < PatternMix_CpuLoop2_CycleCount_min) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_CpuLoop2_CycleCount_min << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.3) (PatternMix_CpuLoop2)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.4) RPT_CPU  " << std::endl;
        std::cout << "    --------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_RptCpu";
        DIGITAL.StartPattern(BurstName);

        if (IsOnTester()) {
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
            CHECK(TimeOutStatus == false);
            DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
            TimeOutStatus = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, false);
            CHECK(TimeOutStatus == false);
        }

        DIGITAL.WaitForPattern();
        resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
        CHECK(resultM == TM_FAIL);
        if (resultM != TM_FAIL) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        DIGITAL.SetTimeout(2);
        CallbackFunction callback(DoTestPattern);

    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.5) Nested Loops " << std::endl;
        std::cout << "    ------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_NestedLoop";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_NestedLoop_CycleCount);
            if (D96cycleCount != PatternMix_NestedLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_NestedLoop_CycleCount << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_NestedLoop_CycleCount);
            if (GX1cycleCount != PatternMix_NestedLoop_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_NestedLoop_CycleCount << "." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.5) (PatternMix_NestedLoop)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.6.1) Match Loops (1st iter) " << std::endl;
        std::cout << "    ------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_MatchLoop";

        StringS sendName_D96("Send_MatchLoop_D96");
        StringS sendRef_D96("SendRef_MLoop_D96");
        PinML sendPins_D96("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_MatchLoop_GX1");
        StringS sendRef_GX1("SendRef_MLoop_GX1");
        PinML sendPins_GX1("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        StringS sendGroupName("send_group");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 23;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(0,1);

        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 100 ;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.6.1) (PatternD96_MatchLoop_1st)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.6.2) Match Loops (17th iter) " << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_MatchLoop";

        StringS sendName_D96("Send_MatchLoop_D96");
        StringS sendRef_D96("SendRef_MLoop_D96");
        PinML sendPins_D96("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_MatchLoop_GX1");
        StringS sendRef_GX1("SendRef_MLoop_GX1");
        PinML sendPins_GX1("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        StringS sendGroupName("send_group");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 23;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(16,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][0] = 1;
            data[SITE_2][15] = 1; 
        }

        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count = 1684;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.6.2) (PatternD96_MatchLoop_17th)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.6.3) Match Loops (last iter) " << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_MatchLoop";

        StringS sendName_D96("Send_MatchLoop_D96");
        StringS sendRef_D96("SendRef_MLoop_D96");
        PinML sendPins_D96("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_MatchLoop_GX1");
        StringS sendRef_GX1("SendRef_MLoop_GX1");
        PinML sendPins_GX1("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        StringS sendGroupName("send_group");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 23;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        data.SetValue(22,1);
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][13] = 1;
            data[SITE_2][7] = 1; 
        }

        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(D96cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (D96cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        int inhibit_cycle_count =2278 ;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Pass);
        CHECK(GX1cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Pass);
        if (GX1cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Pass) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (D96cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_MatchLoop_CycleCount_Pass);
            if (GX1cycleCount != PatternMix_MatchLoop_CycleCount_Pass) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Pass << "." << std::endl;
            }

        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.6.3) (PatternD96_MatchLoop_last)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 21.6.4) Match Loops (Timeout)   " << std::endl;
        std::cout << "    -------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_MatchLoop";

        StringS sendName_D96("Send_MatchLoop_D96");
        StringS sendRef_D96("SendRef_MLoop_D96");
        PinML sendPins_D96("D96_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_D96;
        UTL_ReferenceType reftype_D96 = UTLPatternSupport::GetPinReferenceInfo(sendRef_D96, refPins_D96);
        CHECK(reftype_D96 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_D96 == sendPins_D96);

        StringS sendName_GX1("Send_MatchLoop_GX1");
        StringS sendRef_GX1("SendRef_MLoop_GX1");
        PinML sendPins_GX1("GX1_DspSend_MatchLoop_Pins");

        UTL::PinML refPins_GX1;
        UTL_ReferenceType reftype_GX1 = UTLPatternSupport::GetPinReferenceInfo(sendRef_GX1, refPins_GX1);
        CHECK(reftype_GX1 == UTL_PAT_REF_DSPSend);
        CHECK(refPins_GX1 == sendPins_GX1);

        StringS sendGroupName("send_group");

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        int MaxWords = 23;
        UnsignedS WordSize = 1;
        
        DIGITAL.DefineSerialSend(sendPins_D96, sendName_D96, sendRef_D96, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);
        DIGITAL.DefineSerialSend(sendPins_GX1, sendName_GX1, sendRef_GX1, sendGroupName, MaxWords, WordSize, WORD_MSB_FIRST);

        UnsignedM1D data(MaxWords);
        for (int i = 0; i< MaxWords; i++) {
            data.SetValue(i,0);
        }
        if (ActiveSites.GetNumSites() > 1) {
            data[SITE_1][0] = 1;
            data[SITE_2][22] = 1; 
        }

        DIGITAL.LoadSend (sendName_D96, data);
        DIGITAL.LoadSend (sendName_GX1, data);

        DIGITAL.StartSend (sendName_D96);

        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM D96cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, D96cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Timeout);
        CHECK(D96cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Timeout);
        if (D96cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Timeout) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << D96cycleCount_from_API 
                          << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Timeout << "." << std::endl;

        }

        int inhibit_cycle_count = 2278;
        UnsignedM D96inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, D96inhibitCycleCount, inhibit_cycle_count);
        CHECK(D96inhibitCycleCount == inhibit_cycle_count);
        if (D96inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << D96inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;
        }

        UnsignedM GX1cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, GX1cycleCount_from_API, PatternMix_MatchLoop_CycleCount_Timeout);
        CHECK(GX1cycleCount_from_API == PatternMix_MatchLoop_CycleCount_Timeout);
        if (GX1cycleCount_from_API != PatternMix_MatchLoop_CycleCount_Timeout) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << GX1cycleCount_from_API 
                          << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Timeout << "." << std::endl;

        }

        UnsignedM GX1inhibitCycleCount;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, GX1inhibitCycleCount, inhibit_cycle_count);
        CHECK(GX1inhibitCycleCount == inhibit_cycle_count);
        if (GX1inhibitCycleCount != inhibit_cycle_count) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << GX1inhibitCycleCount 
                          << ".  Expected = " << inhibit_cycle_count << "." << std::endl;

        }

        if (IsOnTester()) {
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_MatchLoop_CycleCount_Timeout);
            if (D96cycleCount != PatternMix_MatchLoop_CycleCount_Timeout) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Timeout << "." << std::endl;
            }

            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_MatchLoop_CycleCount_Timeout);
            if (GX1cycleCount != PatternMix_MatchLoop_CycleCount_Timeout) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_MatchLoop_CycleCount_Timeout << "." << std::endl;
            }

        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (21.6.4) (PatternMix_MatchLoop_Timeout)\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital Loop Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Loop_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Search_Test)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 22) PHX - Mixed Search Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Search Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("TestGroupMix", "MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    double stb_fail_2_pass_output = FloatS("t_expect_output");
    double stb_pass_2_fail_output = FloatS("t_expect_output");
    double stb_spread_output = FloatS("t_tolerance_output");

    PinML output_pins("D96_PinsB+GX1_PinsE");
    int nPins = output_pins.GetNumPins();

    PinML SearchPins_output;

    for (int pin = 0; pin < nPins; pin++) {
        if (output_pins[pin].GetSlotChannel() != -1) {
            PinType pt = output_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_output += output_pins[pin];
            }
        }
    }

    double stb_fail_2_pass_bidirect = FloatS("t_expect_bidirect");
    double stb_pass_2_fail_bidirect = FloatS("t_expect_bidirect");
    double stb_spread_bidirect = FloatS("t_tolerance_bidirect");

    PinML bidirect_pins("D96_PinsC+D96_PinsD+GX1_PinsG+GX1_PinsH");
    nPins = bidirect_pins.GetNumPins();

    PinML SearchPins_bidirect;

    for (int pin = 0; pin < nPins; pin++) {
        if (bidirect_pins[pin].GetSlotChannel() != -1) {
            PinType pt = bidirect_pins[pin].GetPinType();
            if (pt.GetDirection() != PINTYPE_INPUT) {
                SearchPins_bidirect += bidirect_pins[pin];
            }
        }
    }

    Axis Axis_FullRange = Axis::Find("Search_FullRange");
    Axis Axis_FullRangeReverse = Axis::Find("Search_FullRangeReverse");
    Axis Axis_5Percent = Axis::Find("Search_5Percent");
    Axis Axis_90Percent = Axis::Find("Search_90Percent");

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22) TestPattern(PatternMix_Search) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Search";
        resultM = DIGITAL.TestPattern(BurstName, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
            }
        }

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22) TestPattern(PatternMix_Search)\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.1.1) ExecuteSearch(PatternMix_Search) - Linear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.1.1) ExecuteSearch(Linear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.1.2) ExecuteSearch(PatternMix_Search) - Linear - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = 0;
        double expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = 0;
        expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_output);
        status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);


        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.1.2) ExecuteSearch(Linear) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.1.3) ExecuteSearch(PatternMix_Search) - Linear - PASS only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = 0;
        double expect = invalidFloat;
        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = 0;
        expect = invalidFloat;
        Axis_90Percent.ChangePinFilter(SearchPins_output);
        status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.1.3) ExecuteSearch(Linear) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.2.1) ExecuteSearch(PatternMix_Search) - Linear_Fail_2_Pass - Fail_2_Pass " << std::endl;
        std::cout << "    ---------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.2.1) ExecuteSearch(Linear_Fail_2_Pass) - Fail_2_Pass \n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.2.2) ExecuteSearch(PatternMix_Search) - Linear_Fail_2_Pass - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = 0;
        double expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = 0;
        expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_output);
        status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_LINEAR_FAIL_TO_PASS);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL_TO_PASS : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.2.2) ExecuteSearch(Linear_Fail_2_Pass) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.3.1) ExecuteSearch(PatternMix_Search) - Linear_Pass_2_Fail - Pass_2_Fail   " << std::endl;
        std::cout << "    -----------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.3.1) ExecuteSearch(Linear_Pass_2_Fail) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.3.2) ExecuteSearch(PatternMix_Search) - Linear_Pass_2_Fail - PASS only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = 0;
        double expect = invalidFloat;
        Axis_90Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = 0;
        expect = invalidFloat;
        Axis_90Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_90Percent, BurstName, DIGITAL_SEARCH_LINEAR_PASS_TO_FAIL);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_PASS_TO_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.3.2) ExecuteSearch(Linear_Pass_2_Fail) - PASS only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.4.1) ExecuteSearch(PatternMix_Search) - LinearLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.4.1) ExecuteSearch(LinearLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.4.2) ExecuteSearch(PatternMix_Search) - LinearLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_LINEAR_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.4.2) ExecuteSearch(LinearLinear) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.5.1) ExecuteSearch(PatternMix_Search) - Binary - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.5.1) ExecuteSearch(Binary) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.5.2) ExecuteSearch(PatternMix_Search) - Binary - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (12.5.2) ExecuteSearch(Binary) - Pass_2_Fail\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.5.3) ExecuteSearch(PatternMix_Search) - Binary - FAIL only  " << std::endl;
        std::cout << "    --------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = 0;
        double expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = 0;
        expect = invalidFloat;
        Axis_5Percent.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_5Percent, BurstName, DIGITAL_SEARCH_BINARY);
        CHECK(status == (IsOnTester() ? DIGITAL_SEARCH_NO_TRANSITION_FAIL : DIGITAL_SEARCH_SUCCESSFUL));
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.5.3) ExecuteSearch(Binary) - FAIL only\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.6.1) ExecuteSearch(PatternMix_Search) - BinaryLinear - Fail_2_Pass  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_fail_2_pass_output;
        Axis_FullRange.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_fail_2_pass_bidirect;
        Axis_FullRange.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRange, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.6.1) ExecuteSearch(BinaryLinear) - Fail_2_Pass\n"));
        }
    }

    {
        std::cout << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 22.6.2) ExecuteSearch(PatternMix_Search) - BinaryLinear - Pass_2_Fail  " << std::endl;
        std::cout << "    ----------------------------------------------------------------------------------------" << std::endl;

        BurstName = "PatternMix_Search";

        double tolerance = stb_spread_output;
        double expect = stb_pass_2_fail_output;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_output);
        DigitalSearchStatusM status = DIGITAL.ExecuteSearch(SearchPins_output, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_output, expect, tolerance, m_details, testResults_);

        tolerance = stb_spread_bidirect;
        expect = stb_pass_2_fail_bidirect;
        Axis_FullRangeReverse.ChangePinFilter(SearchPins_bidirect);
        status = DIGITAL.ExecuteSearch(SearchPins_bidirect, Axis_FullRangeReverse, BurstName, DIGITAL_SEARCH_BINARY_LINEAR);
        CHECK(status == DIGITAL_SEARCH_SUCCESSFUL);
        checkEdgeResults(SearchPins_bidirect, expect, tolerance, m_details, testResults_);

        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (22.6.2) ExecuteSearch(BinaryLinear) - Pass_2_Fail\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital TestGroupMix Search Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Search_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_TrigPin_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 23.1) PHX - Mixed TrigPin Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital TrigPin Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix_TrigPin", "SyncTableMix_TrigPin");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////

    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 23.1) TriggerPin(PatternMix_TrigPin) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowMix_Pin1");
        StringS const sync2("SyncRowMix_Pin2");
        StringS const sync3("SyncRowMix_Pin3");
        StringS const sync4("SyncRowMix_Pin4");

        PinML const trigSys1("TrigSys1");
        PinML const trigSys2("TrigSys2");
        PinML const trigSys3("TrigSys3");
        PinML const trigSys4("TrigSys4");

        BurstName = "PatternMix_TrigPin";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            for (uint32_t loopNo = 0; loopNo < 16; loopNo++)
            {
                bool trig1 = loopNo & 1;
                bool trig2 = loopNo & 2;
                bool trig3 = loopNo & 4;
                bool trig4 = loopNo & 8;

                ////////////////////////////////////////////////////////////////////////////
                // Connect generators
                if (trig1) DIGITAL.ConnectSyncRefTrigger(sync1, "TrigOut1", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                if (trig2) DIGITAL.ConnectSyncRefTrigger(sync2, "TrigOut2", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                if (trig3) DIGITAL.ConnectSyncRefTrigger(sync3, "TrigOut3", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
                if (trig4) DIGITAL.ConnectSyncRefTrigger(sync4, "TrigOut4", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

                ////////////////////////////////////////////////////////////////////////////
                // Connect actors
                SYS.ConnectSyncRef(trigSys1, sync1);
                SYS.ConnectSyncRef(trigSys2, sync2);
                SYS.ConnectSyncRef(trigSys3, sync3);
                SYS.ConnectSyncRef(trigSys4, sync4);

                //TIME.Wait(0.1);

                SYS.ClearTrigger(trigSys1);
                SYS.ClearTrigger(trigSys2);
                SYS.ClearTrigger(trigSys3);
                SYS.ClearTrigger(trigSys4);

                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));
                CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), false)));

                if (RunTime.BreakpointActive("BeforeTest")) {
                    RunTime.Breakpoint("BeforeTest", StringS("Before (23) TriggerPin(PatternMix_TriggerPin\n"));
                }

                TMResultM result = DIGITAL.TestPattern(BurstName, true, TM_PASS);
                DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
                CHECK(resultM == TM_PASS);
                if (resultM != TM_PASS) {
                    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                        std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL." << std::endl;
                    }
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_TrigPin_CycleCount);
                CHECK(cycleCount_from_API == PatternMix_TrigPin_CycleCount);
                if (cycleCount_from_API != PatternMix_TrigPin_CycleCount) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << PatternMix_TrigPin_CycleCount << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (23.1) TriggerPin(PatternMix_TrigPin\n"));
                }

                //TIME.Wait(0.5);

                CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));
                CHECK_EQUAL(trig2, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2)));
                CHECK_EQUAL(trig3, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3)));
                CHECK_EQUAL(trig4, SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), trig4)));

                // disconnect
                SYS.DisconnectSyncRef(trigSys1);
                SYS.DisconnectSyncRef(trigSys2);
                SYS.DisconnectSyncRef(trigSys3);
                SYS.DisconnectSyncRef(trigSys4);

                if (trig1) DIGITAL.DisconnectSyncRef(sync1);
                if (trig2) DIGITAL.DisconnectSyncRef(sync2);
                if (trig3) DIGITAL.DisconnectSyncRef(sync3);
                if (trig4) DIGITAL.DisconnectSyncRef(sync4);
            } // loopNo

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);

    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital TrigPin Tests" << std::endl;

} // TEST(PHX_TestGroupMix_TrigPin_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_TrigPat_Test)
{
    if (((hut_debug_code & RUN_Trig) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 23.2) PHX - Mixed TrigPat Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital TrigPat Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix_TrigPat", "SyncTableMix_TrigPat");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML trig_pins("TrigPins");

    DIGITAL.Connect(trig_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState(trig_pins, DIGITAL_DRV_STATE_LOW);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    ////////////////////////////////////////////////////////////////////////////


    CHECK(PinML("TrigSys").Valid());
    CHECK(PinML("TrigPins").Valid());

    {
        std::cout << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 23.2) TriggerPat(PatternMix_TrigPat) " << std::endl;
        std::cout << "    ------------------------------------------------------" << std::endl;

        StringS const sync1("SyncRowMix_Pat1");
        StringS const sync2("SyncRowMix_Pat2");
        StringS const sync3("SyncRowMix_Pat3");
        StringS const sync4("SyncRowMix_Pat4");

        PinML const trigSys1("TrigSys1");
        PinML const trigSys2("TrigSys2");
        PinML const trigSys3("TrigSys3");
        PinML const trigSys4("TrigSys4");

        BurstName = "PatternMix_TrigPat";

        Sites SavedSites = ActiveSites;
    
        // Serialize sites as all sites of TrigPins share same tester channel
        for (SiteIter siteItr = SavedSites.Begin(); !siteItr.End(); ++siteItr) {
            RunTime.SetActiveSites(*siteItr);

            ////////////////////////////////////////////////////////////////////////////
            // Connect generators
            DIGITAL.ConnectSyncRefs(BurstName);

            ////////////////////////////////////////////////////////////////////////////
            // Connect actors
            SYS.ConnectSyncRef(trigSys1, sync1);
            SYS.ConnectSyncRef(trigSys2, sync2);
            SYS.ConnectSyncRef(trigSys3, sync3);
            SYS.ConnectSyncRef(trigSys4, sync4);

            SYS.ClearTrigger(trigSys1);
            SYS.ClearTrigger(trigSys2);
            SYS.ClearTrigger(trigSys3);
            SYS.ClearTrigger(trigSys4);

            //TIME.Wait(0.1);

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), false)));

            TMResultM resultM = DIGITAL.TestPattern(BurstName, true, TM_NOTEST);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            CHECK(resultM == TM_NOTEST);
            if (resultM != TM_NOTEST) {
                for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                    std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_NOTEST." << std::endl;
                }
            }

            UnsignedM expectCycles = 33;

            for (uint32_t loopNo = 0; loopNo < 4; loopNo++)
            {
                bool trig1 = (loopNo == 0);
                bool trig2 = (loopNo == 1);
                bool trig3 = (loopNo == 2);
                bool trig4 = (loopNo == 3);

                if (IsOnTester())
                {
                    CHECK_EQUAL(false, DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true));
                }

                UnsignedM cycleCount_from_API;
                DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
                CHECK(cycleCount_from_API == expectCycles);
                if (cycleCount_from_API != expectCycles) {          
                        std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                                  << ".  Expected = " << expectCycles << "." << std::endl;
                }

                //TIME.Wait(0.5);

                //CHECK_EQUAL(trig1, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1)));
                if (trig1 != SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), trig1))) {
                        std::cout << "    ERROR: ReadTriggerState(trig1))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig1 = " << trig1 << "." << std::endl;
                }
                        
                //CHECK_EQUAL(trig2, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2)));
                if (trig2 != SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), trig2))) {
                        std::cout << "    ERROR: ReadTriggerState(trig2))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig2 = " << trig2 << "." << std::endl;
                }

                //CHECK_EQUAL(trig3, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3)));
                if (trig3 != SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), trig3))) {
                        std::cout << "    ERROR: ReadTriggerState(trig3))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig3 = " << trig3 << "." << std::endl;
                }

                //CHECK_EQUAL(trig4, SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), trig4)));
                if (trig4 != SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), trig4))) {
                        std::cout << "    ERROR: ReadTriggerState(trig4))  loopNo = " << loopNo 
                                  << ",  Site = " << (*siteItr) << ", trig4 = " << trig4 << "." << std::endl;
                }

                if (RunTime.BreakpointActive("AfterTest")) {
                    RunTime.Breakpoint("AfterTest", StringS("After (23.2) TriggerPat(PatternMix_TrigPat\n"));
                }

                SYS.ClearTrigger(trigSys1);
                SYS.ClearTrigger(trigSys2);
                SYS.ClearTrigger(trigSys3);
                SYS.ClearTrigger(trigSys4);

                //TIME.Wait(0.1);

                expectCycles += 13;
                DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

            } // loopNo

            resultM = DIGITAL.WaitForPatternResult(TM_PASS);
            CHECK_EQUAL(TM_PASS, resultM);

            expectCycles += 7;  // 20-13

            UnsignedM cycleCount_from_API;
            DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, expectCycles);
            CHECK(cycleCount_from_API == expectCycles);
            if (cycleCount_from_API != expectCycles) {          
                    std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                              << ".  Expected = " << expectCycles << "." << std::endl;
            }

            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys1, BoolM1D(trigSys1.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys2, BoolM1D(trigSys2.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys3, BoolM1D(trigSys3.GetNumPins(), false)));
            CHECK_EQUAL(false, SYS.ReadTriggerState(trigSys4, BoolM1D(trigSys4.GetNumPins(), false)));

            // disconnect
            SYS.DisconnectSyncRef(trigSys1);
            SYS.DisconnectSyncRef(trigSys2);
            SYS.DisconnectSyncRef(trigSys3);
            SYS.DisconnectSyncRef(trigSys4);

            DIGITAL.DisconnectSyncRefs();

        } // sites

        // restore active sites
        RunTime.SetActiveSites(SavedSites);

    } // test

    DIGITAL.Disconnect(trig_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital TrigPat Tests" << std::endl;

} // TEST(PHX_TestGroupMix_TrigPat_Test)

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------

TEST(PHX_TestGroupMix_Misc_Test)
{
    if (((hut_debug_code & RUN_Skip) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping (Test 24) PHX - Mixed Misc Tests" << std::endl;
        return;
    }    

    std::cout << std::endl << "Start of PHX D96/GX1 Mix Digital Misc Tests" << std::endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects("MaskTiming", "MaskLevels", "Levels0", "PatSetupMix");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    PinML d96_pins("D96_AllPins");
    PinML gx1_pins("GX1_AllPins");
    PinML logPins("D96_AllPins+GX1_PinsE+GX1_PinsG");
    const int D96DomainIdx = 0;
    const int GX1DomainIdx = 1;
    ArrayOfPinML logPinsByDomain(2);
    logPinsByDomain[D96DomainIdx] = "D96_AllPins";
    logPinsByDomain[GX1DomainIdx] = "GX1_PinsE+GX1_PinsG";

    DIGITAL.Connect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(gx1_pins, DIGITAL_DCL_TO_DUT);

    TMResultM resultM;

    DIGITAL.SetTimeout(2);
    CallbackFunction callback(DoTestPattern);

    {
        std::cout << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;
        std::cout << "    Performing (Test 24.1) TestPattern(PatternMix_Flag)" << std::endl;
        std::cout << "    ---------------------------------------------------" << std::endl;

        std::cout << "    Number of Sites = " << ActiveSites.GetNumSites() << std::endl;

        BurstName = "PatternMix_Flag";
        resultM = DIGITAL.TestPattern(StringS("PatternMix_Flag"), true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if (resultM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                std::cout << "    ERROR: Site " << *siteItr << " Pass/Fail status = " << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS." << std::endl;
            }
        }

        UnsignedM cycleCount_from_API;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, cycleCount_from_API, PatternMix_Flag_CycleCount);
        CHECK(cycleCount_from_API == PatternMix_Flag_CycleCount);
        if (cycleCount_from_API != PatternMix_Flag_CycleCount) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_CYCLE_COUNTER))= " << cycleCount_from_API 
                          << ".  Expected = " << PatternMix_Flag_CycleCount << "." << std::endl;
        }

        UnsignedM cyclecount_inhibit;
        DIGITAL.ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER, cyclecount_inhibit, PatternMix_Flag_CycleCount_inhibit);
        CHECK_EQUAL(cyclecount_inhibit, PatternMix_Flag_CycleCount_inhibit);
        if (cyclecount_inhibit != PatternMix_Flag_CycleCount_inhibit) {          
                std::cout << "    ERROR: ReadCounter(DIGITAL_INHIBIT_CYCLE_COUNTER))= " << cyclecount_inhibit 
                          << ".  Expected = " << PatternMix_Flag_CycleCount_inhibit << "." << std::endl;
        }

        if (IsOnTester()) {
            int32 GX1cycleCount = GetGX1CycleCount(gx1_pins);
            CHECK(GX1cycleCount == PatternMix_Flag_CycleCount);
            if (GX1cycleCount != PatternMix_Flag_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) GX1 cycle count = " << GX1cycleCount 
                          << ".  Expected = " << PatternMix_Flag_CycleCount << "." << std::endl;
            }
            int32 D96cycleCount = GetD96CycleCount();
            CHECK(D96cycleCount == PatternMix_Flag_CycleCount);
            if (D96cycleCount != PatternMix_Flag_CycleCount) {
                std::cout << "    ERROR: Normal burst (TestPattern) D96 cycle count = " << D96cycleCount 
                          << ".  Expected = " << PatternMix_Flag_CycleCount << "." << std::endl;
            }
        }
        if (RunTime.BreakpointActive("AfterTest")) {
            RunTime.Breakpoint("AfterTest", StringS("After (24.1) TestPattern(PatternMix_Flag)\n"));
        }
    }

    DIGITAL.Disconnect(d96_pins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(gx1_pins, DIGITAL_DCL_TO_DUT);
    ev_RunTime.Zap();

    std::cout << std::endl << "End of PHX D96/GX1 Mix Digital Misc Tests" << std::endl;

} // TEST(PHX_TestGroupMix_Misc_Test)


