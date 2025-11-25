////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      MTD_HSI2XGX1HUTLIB.cpp
//
// Description:
//      Hardware unit test for testing HSI2x and GX1x/D96 MultiTimeDomain operation.
//
////////////////////////////////////////////////////////////////////////////////

#ifndef RUNTIMEDATA_HXX
#endif
    
// Unison includes
#include <Unison.h>                // This has to be below PatSetup.hxx and evision's header file
#include <dev/UTLDigitalSupport.h>
#include <UTLErrorHandlerSA.hxx>
#include "UTL_GenBurstExec.h"

#include <unit_test/LtxUtso.h>
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "dev/UTLPatSetupSupport.h" // for UTLWFCompilerSupport
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "support_lib/hsi_digital/waveform_compile/HSI_WFCompiler.h"
#include "support_lib/hsi_digital/burst/HSI_BurstLoader.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "support_lib/d96_digital/D96SetPeriod.h"
#include "UTLDMDHelpers.h"
#include "cosmos/cosmlib/numeric/EngValue.h" // for SecondsValue,FrequencyValue,VoltageValue,RealValue
 
static StringS ActiveBurst;
//----------------------------------------------------------------------------

static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

namespace {
static PinM  P_TRIG("P_TRIG");
static PinML SerDesTxPins("SerDesTxPins");
static PinML LSPins("LSPins");
static PinML CapturePins("CapturePins"); // 4 pos gx pins in LSPins, P_1P - P_4P, all receive same data

static StringS testSerdesSeq("testSerdesSeq");
static StringS PatGXTrigCapture("PatGXTrigCapture");
static StringS PatGXMatchSerdesSeq("PatGXMatchSerdesSeq");
static StringS LSCapt("LSCapt");
static StringS ActivePat("PatGXMatchSerdesSeq");

// The test the executes a serdes pattern and captures it with DPin is very unreliable
// The timing of the serdes data vs the DPin can cause FFFF0000 to be seeen as FFFFF000
// because of when the capture data is strobed. Because of the variance the data sent
// from the serdes will not be checked if checkSerdesData = false;
static bool checkSerdesData = false;

static std::array<int, 9> getPatternSlotUsage(std::string patNameStr, bool dumpPatSlots=false) {
    int domainId(0), dataRatio(32);
    UTLDigitalSlice digSlice(domainId, dataRatio);

    HSIPatternAllocator *PA = HSIPatternAllocator::Instance();
    HSI_PatternLV *patlv = HSI_PatternLV::GetPatternLV(patNameStr, digSlice);
    int pid = patlv->GetPID();
    HSIPatObjectData& patData = PA->GetPatternInfo(pid);
    
    std::array<int, 9> checkArray;
    int pgidVal;

    for(std::vector<SlotUsage>::iterator subPatIter = patData.subPatUsage.begin(); subPatIter != patData.subPatUsage.end(); subPatIter++) {
        SlotUsage& subPatSlotUsage = *subPatIter;
        for (std::map<int, std::vector<int>>::iterator segIter = subPatSlotUsage.begin(); segIter != subPatSlotUsage.end(); segIter++) {
            std::vector<int>& patSlots = segIter->second;
            int pgid = 0;
            for (std::vector<int>::iterator pinIter = patSlots.begin(); pinIter != patSlots.end(); pinIter++){
                checkArray[pgid] = *pinIter;
                pgid++;
            }
        }
    }

    if(dumpPatSlots){
        std::cout << "checkArray: ";

        for(int i=0; i < 9; i++) {
            std::cout << checkArray[i] << " ";
        }
        std::cout << std::endl;
        std::cout << std::endl;
    }

    return checkArray;
}

static int DumpCaptureInd(UnsignedM1D &CaptureData, bool dumpData) {
    int captureDataPerLine = 32;
    char buff[4096];
    SiteIter site_iter = ActiveSites.Begin();
    SITE site = site_iter.GetValue ();
    int captureDataSize = CaptureData.GetSize();
    int idx(0), startIdx(0);

    for (; idx < captureDataSize; ++idx) { // find first index of signature
        if ((CaptureData[site][idx])) {
            startIdx = idx;
            break;
        }
    }

    if(dumpData) {
        for (; idx < captureDataSize - idx; idx += captureDataPerLine) {
            cout << idx << ":\t";
            for (int wordIdx = 0; wordIdx < captureDataPerLine; ++wordIdx) {
                sprintf( buff, "%01X ", CaptureData[site][idx+wordIdx] );
                cout << buff;
            }
            cout << endl;
        }
    }
    return startIdx;
}

static void createSequenceDataArray(UnsignedS2D &TxSymbolData) {
    utl_IPinML pins = UTL_GetInternalPinML(SerDesTxPins);

    // Create the S2D data 
    for(utl_IPinMLIter piter = pins.Begin(); !piter.End(); ++piter) {
        int index(0);
        int pinIndex = piter->GetPinIndex();
        unsigned int allOnes = 0xFFFFFFFF;
        unsigned int allZeros = 0x00000000;

        for (; index < 4; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 8; index++) TxSymbolData[pinIndex][index] = allZeros;
        for (; index < 12; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 16; index++) TxSymbolData[pinIndex][index] = allZeros;
        for (; index < 20; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 24; index++) TxSymbolData[pinIndex][index] = allZeros;
        for (; index < 28; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 32; index++) TxSymbolData[pinIndex][index] = allZeros;

        for (; index < 40; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 48; index++) TxSymbolData[pinIndex][index] = allZeros;
        for (; index < 56; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 64; index++) TxSymbolData[pinIndex][index] = allZeros;

        for (; index < 80; index++) TxSymbolData[pinIndex][index] = allOnes;
        for (; index < 96; index++) TxSymbolData[pinIndex][index] = allZeros;

        for (; index < 128; index++) TxSymbolData[pinIndex][index] = allOnes;

        for (; index < 512; index++) TxSymbolData[pinIndex][index] = allZeros;
    }
}

static void setupAndTestSerdes(UnsignedS2D TxSymbolData, UnsignedM1D &LSCaptureData, bool defineSeq) {
    const int captureLength(512); // 512 GX Samples = 16384 dataset array bits (32x512)
    const StringS datasetName("dataset");
    const DatasetStruct TxStruct("Drive", "SRAM", "", "RPT 1");    
    const StringS1D TxSymbolInstr(0);

//____________________________ Define SERDES Connection ______________________________
    SERDES.Connect        (SerDesTxPins, SERDES_DCL_TO_DUT);
    SERDES.SetVswing      (SerDesTxPins, 0.8);
    SERDES.SetVcom        (SerDesTxPins, 0.0);
    SERDES.SetCommonMode  (SerDesTxPins, SERDES_COM_MODE_OFF);
    SERDES.SetDriveMode   (SerDesTxPins, SERDES_DRV_MODE_PAT);
    SERDES.SetJitterMode  (SerDesTxPins, SERDES_JT_MODE_OFF);
    
    if(defineSeq) {
        SERDES.DefineDataset(datasetName, SerDesTxPins, TxStruct, TxSymbolData, TxSymbolInstr);
        SERDES.DefineSequence(testSerdesSeq, SerDesTxPins, SERDES_DISPARITY_NONE, 32);
        SERDES.AddDataset(testSerdesSeq, datasetName);
        SERDES.EndSequence(testSerdesSeq);
    }

//____________________________ Define DIGITAL Connection ______________________________
    DIGITAL.SetTimeout(1);
    DIGITAL.Connect(P_TRIG, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(LSPins, DIGITAL_DCL_TO_DUT);

//____________________________ Setup Triggers ______________________________
    DIGITAL.ConnectSyncRefs(PatGXTrigCapture);
    SERDES.ConnectTrigger(SerDesTxPins, "GXPatTrig");

//____________________________ Start HSI2x ______________________________
    SERDES.Select(testSerdesSeq);
    SERDES.Prepare();
    SERDES.Start(testSerdesSeq, true);

//____________________________ Start Capture ______________________________
    DIGITAL.DefineParallelCapture(CapturePins, LSCapt, captureLength);
    DIGITAL.StartCapture(LSCapt);

//____________________________ Execute Pattern to Trigger HSI2x and Capture on GX ______________________________
    DIGITAL.ExecutePattern(PatGXTrigCapture);

    if (RunTime.BreakpointActive("DuringTest"))
    RunTime.Breakpoint("DuringTest", StringS("Execute PatGXTrigCapture - DuringTest\n"));

    BoolM TimeoutStatus = DIGITAL.WaitForCapture(LSCapt);
    if (TimeoutStatus.AnyEqual(true)) {
        cout << endl << "Capture timed out" << endl;
    }
//____________________________ Capture Data ______________________________
    UnsignedM1D MySimulatedCapture;
    DIGITAL.ReadCapture(LSCapt, LSCaptureData, MySimulatedCapture);
    SERDES.Stop(testSerdesSeq);
}

static void checkData(UnsignedS2D TxSymbolData, UnsignedM1D LSCaptureData, IntS &testID, bool dumpData=false) {
    IMPORT_UT_CONTEXT();
    int startIdx;
    const float startIdxExp(20), startIdxAccuracy(0.25);
    startIdx = DumpCaptureInd(LSCaptureData, dumpData); // "Align" capture data on first rising edge and store into startIdx

    UnsignedM expValU, lowLimU, hiLimU;
    FloatM expValF, lowLimF, hiLimF;
    TMResultM resultM;

    if (checkSerdesData) {

    for ( int x = 0; x < LSCaptureData.GetSize() - startIdx; ++x ) {
        expValU = LSCaptureData[x+startIdx];
        lowLimU = (TxSymbolData[0][x] & 0x0000000F);
        hiLimU = (TxSymbolData[0][x] & 0x0000000F);
        
        resultM = DLOG.Value(CapturePins, expValU, lowLimU, hiLimU, UTL_VOID, "Check meas data matches sent data", UTL_VOID, UTL_VOID, ++testID, ER_PASS, true);
        CHECK_EQUAL(TM_PASS,resultM);
    }

    testID += 1000;
    expValF = startIdx;
    lowLimF = startIdxExp - startIdxExp*startIdxAccuracy;
    hiLimF  = startIdxExp + startIdxExp*startIdxAccuracy;
    std::cout << std::endl;
    resultM = DLOG.Value(CapturePins, expValF, lowLimF, hiLimF, UTL_VOID, "Check signature delay within tolerance", UTL_VOID, UTL_VOID, ++testID, ER_PASS, true);
    CHECK_EQUAL(TM_PASS,resultM);
    }
}

static void cleanUpSerdes(bool clearSeq) {
    SERDES.DisconnectTrigger(SerDesTxPins);
    DIGITAL.DisconnectSyncRefs();

    DIGITAL.Disconnect(LSPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(P_TRIG, DIGITAL_DCL_TO_DUT);
    DIGITAL.ClearCapture(LSCapt);
    SERDES.Disconnect(SerDesTxPins, SERDES_DCL_TO_DUT);
    if(clearSeq) {
        SERDES.DeleteSequence(testSerdesSeq);
        SERDES.DeleteAllWaveforms();
    }

    if (RunTime.BreakpointActive("AfterTest"))
    RunTime.Breakpoint("AfterTest", StringS("ExecuteSerdesPattern AfterTest\n"));
}

static void connectRunVerifyCleanDigital (bool expectPass) {
    IMPORT_UT_CONTEXT();
    DIGITAL.Connect(P_TRIG, DIGITAL_DCL_TO_DUT);
    DIGITAL.Connect(LSPins, DIGITAL_DCL_TO_DUT);
    SERDES.Connect(SerDesTxPins, SERDES_DCL_TO_DUT);

    const UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ActualCycleCount;
    BoolS EnableDatalog = true;
    TMResultM resultM;

    resultM = DIGITAL.TestPattern(ActivePat, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActivePat, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (expectPass) CHECK(resultM == TM_PASS);
    else CHECK(resultM == TM_FAIL);

    if (RunTime.BreakpointActive("DuringTest"))
    RunTime.Breakpoint("DuringTest", StringS("Execute PatGXMatchSerdesSeq - DuringTest\n"));

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, UTL_VOID);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    SERDES.Disconnect(SerDesTxPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(P_TRIG, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(LSPins, DIGITAL_DCL_TO_DUT);
}




bool systemFail = false;
TMResultM CheckConnectionResistance (PinML FromPins, PinML ToPins, const FloatM &LoLimit, const FloatM &HiLimit, FloatS FI1, IntS &testID)
{
    TMResultM test_result = TM_PASS;
    TMResultM local_result = TM_PASS;
    
    DatalogFilterS logSetting = TestProg.GetDatalogFilter();

    if (FI1 == UTL_VOID)
        FI1 = 1_mA;

    // Disonnect SerdesPins and Digital
    SERDES.Disconnect( FromPins, SERDES_DCL_TO_DUT );
    DIGITAL.Disconnect( ToPins, DIGITAL_DCL_TO_DUT );

    // Set up for ToPins
    // Force 0V on 50 mA range. Do not measure
    VI.ForceV(ToPins, 0.0);
    VI.SetMeasureIRange(ToPins, 2_mA);
    VI.Force(FromPins, VI_FORCE_I, 0_mA, 25_mA, 1_V, -1_V);
    
    // Connect the VI
    VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);
    
    // Setup for FromPins (1st measurement)
    // Force FI1 (1 mA) on HSI2x, Measure Voltage on HSI2x, save M1 (VclampHi = 1V, VclampLo = -1V)
    VI.Force(FromPins, VI_FORCE_I, FI1, 25_mA, 1_V, -1_V);
    
    // Initialize all the pins, before the measurement
    VI.InitializeMeasure(FromPins);

    // Set the measurement parameters
    VI.SetMeasureMethod(MEASURE_PARALLEL);
    VI.SetMeasureSamples(FromPins, 16);

    // measure voltage
    TIME.Wait(20e-3);
    VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
    FloatM1D ResultsAtFI;
    FloatM simValue1(8*FI1); // 8 Ohms * 1 mA = 8 mV | blue ribon cable has an estimated resistance value between 5-10 Ohms
    VI.ReadMeasureAverage(FromPins, ResultsAtFI, simValue1);
    FloatM1D expVminValAtFI(FromPins.GetNumPins(), -0.001); //low estimate of 1 Ohm
    FloatM1D expVmaxValAtFI(FromPins.GetNumPins(), +0.016); //high estimate of 14 Ohms

    DLOG.Value(FromPins, ResultsAtFI, expVminValAtFI, expVmaxValAtFI, "V", "CheckConnectionResistance() - ResultsAtFI", "FailConnection", UTL_VOID, testID, ER_PASS, true);

    if (RunTime.BreakpointActive("AfterTest")) {
        RunTime.Breakpoint("AfterTest","CheckConnectionResistance - ResultsAtFI");
    }


    // Setup for ToPins (2nd measurement)
    // Force (50 mV) on Gx,  Measure Voltage on HSI2x,  save M2 (IclampHi = 5mA, IclampLo=-5mA)
    VI.Force(ToPins, VI_FORCE_V, 50_mV, 50_mV, 5_mA, -5_mA);

    // measure voltage
    TIME.Wait(20e-3);
    VI.StartMeasure(FromPins, VI_MEASURE_V,  VI_MEASURE_AVERAGE);
    FloatM1D ResultsAtFV;
    FloatM simValue2(58*FI1); // 58 Ohms * 1 mA = 58 mV | 50 mV shift + the expected 8 Ohms from above
    VI.ReadMeasureAverage(FromPins, ResultsAtFV, simValue2);
    FloatM1D expVminValAtFV(FromPins.GetNumPins(), 0.049);
    FloatM1D expVmaxValAtFV(FromPins.GetNumPins(), 0.066);
	
	DLOG.Value(FromPins, ResultsAtFV, expVminValAtFV, expVmaxValAtFV, "V", "CheckConnectionResistance() - ResultsAtFV", "FailConnection", UTL_VOID, ++testID, ER_PASS, true);
    
    if (RunTime.BreakpointActive("AfterTest")) {
        RunTime.Breakpoint("AfterTest","CheckConnectionResistance - ResultsAtFV");
    }
    
    FloatM1D expVminDelta(FromPins.GetNumPins(), 0.042);
    FloatM1D expVmaxDelta(FromPins.GetNumPins(), 0.058);
    TestProg.SetDatalogFilter(DATALOG_FILTER_ON);
    test_result = DLOG.Value(ToPins, ResultsAtFV-ResultsAtFI, expVminDelta, expVmaxDelta, "V", "CheckConnectionResistance() - Delta", "FailConnection", UTL_VOID, ++testID, ER_PASS, true);
    TestProg.SetDatalogFilter(DATALOG_FILTER_OFF);
    
    // Disconnect the VI
    VI.ForceV(ToPins, 0.0);
    VI.Force(FromPins, VI_FORCE_I, 0_mA, 25_mA, 1_V, -1_V);
    VI.Disconnect(FromPins + ToPins);
    
    if (RunTime.BreakpointActive("AfterConnectionTest"))
	RunTime.Breakpoint("AfterConnectionTest", StringS("After ConnectionTest\n"));
	
	TestProg.SetDatalogFilter(logSetting);

    return (test_result);
}

TMResultM CheckHSIlevels(PinML hsiPins, FloatM minLevel, FloatM maxLevel, IntS &testID){
    TMResultM test_result = TM_PASS;
    
    VI.Connect(hsiPins, VI_TO_DUT, VI_MODE_VM);
    VIMeasureModeM1D mode(hsiPins.GetNumPins(),VI_MEASURE_AVERAGE);
    FloatM1D vih(hsiPins.GetNumPins(),1.2);
    UnsignedM1D samples(hsiPins.GetNumPins(), 16);
    FloatM1D delay(hsiPins.GetNumPins(),0);
        
    VI.StartMeasure(hsiPins, VI_MEASURE_V, mode, vih, samples, delay);
    
    FloatM1D resultV;
    FloatM expValue;
    VI.ReadMeasureAverage(hsiPins, resultV, expValue);
    VI.Disconnect(hsiPins);
    
    FloatM1D min(hsiPins.GetNumPins(), minLevel);
    FloatM1D max(hsiPins.GetNumPins(), maxLevel);
    test_result = DLOG.Value(hsiPins, resultV, min, max, "V", "No KAP running", "evDefaultBin", UTL_VOID, testID, ER_PASS, true);
    
    return (test_result);
}
 





   

}

static bool CheckFailCounter (PinML pins, StringS message, UnsignedS expected_value) {
    bool ret = true;
    UnsignedM1D value (pins.GetNumPins(), 0);
    DIGITAL.ReadCounter (pins, DIGITAL_FAIL_COUNTER, value, expected_value);
    //cout << "CheckFailCounter: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailCounter pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

static bool CheckFailFlag (PinML pins, StringS message, BoolS expected_value) {
    bool ret = true;
    BoolM1D value (pins.GetNumPins(), false);
    DIGITAL.ReadFlag (pins, DIGITAL_FLAG_FAIL, value, expected_value);
    //cout << "CheckFailFlag: " << " Value: " << value << " Expected_Value: " << expected_value << endl;
    if (value != expected_value) {
        ret = false;
        char buff[1024];
        for (int ii=0; ii<pins.GetNumPins(); ii++) {
            SiteIter site_iter = ActiveSites.Begin();
            for (site_iter.Begin(); !site_iter.End(); ++site_iter) {
                if (value[ii][site_iter.GetValue()] != expected_value)
                    sprintf (buff, "*ERROR*");
                else
                    sprintf (buff, "       ");

                std::cout << message << " " << buff << " FailFlag pin: " << pins[ii].GetName() << ", site: " << site_iter.GetValue() << ", expected: " << expected_value << ", actual: "<< value[ii][site_iter.GetValue()] << std::endl;
            }
        }
    }
    return ret;
}

static utl_HWAttr& getGx1HwAttr()
{
    return GX::GXDigitalSupport::GetGXHWAttrFilter();
}


static void AdjustGX1Period()
{
    using namespace LTXC::PHX_GX1::SEG1::STG;
    PinML AllPins("LSPins+P_TRIG");                              
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    iPins.SetFilter(getGx1HwAttr());

    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    const LTXC::Core::Resource res(iPins.GetFilteredTesterBusResource());
    SitesContext site_cxt(LOADED_SITES_TYPE);
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
    	reg.setResource(segItr.getFirstResourceItem());
	//cout << "Res: " << res << " First Res: " << segItr.getFirstResourceItem() << endl;
	for (int ts = 0; ts < 64; ts++) {	    
    	    reg.write(TG_PERIOD_P, ts);
    	    reg.write(TG_PERIOD, 0x200);
	    reg.write(TG_PERIOD_P, ts);
	    unsigned int val = reg.read(TG_PERIOD);
	    double val_f1 = val * (5.0e-9/512.0);
	    //cout << "Timeset: " << ts << " Period iVal: " << val << " fVal: " << val_f1 * 1e9 << "ns" << endl;
	}
	
    }    
    
}

utl_HWAttr &getD96DigitalFilter()
{
    static utl_HWAttr DigitalFilter;
    if (DigitalFilter.GetNumHWTypes() == 0) {
        UTL_RESOURCE_MANAGER *PM = UTL_RESOURCE_MANAGER::instance();
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_32));
        DigitalFilter.Add(PM->GetHardwareType(UTL_DMD_HWTYPE_DD1096_64));
    }
    return DigitalFilter;
}


static void AdjustDPinPeriod()
{
    using namespace LTXC::PHX_GX1::SEG1::STG;
    PinML AllPins("LSPins+P_TRIG");                              
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    
    CSCInstrumentType* instrType = UTL_DMDGetInstrumentType(csc::keInstrumentType_DPin96);
    
    
    iPins.SetFilter(getD96DigitalFilter());
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg = hwc.getRegister();
    const LTXC::Core::Resource res(iPins.GetFilteredTesterBusResource());
    SitesContext site_cxt(LOADED_SITES_TYPE);
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
    	reg.setResource(segItr.getFirstResourceItem());
	for (int ts = 0; ts < 64; ts++) {
            instrType->setPeriod(ts, 10e-9);
        }
    }    
}

static void ReadAlignmentRegisters()
{

    PinML AllPins("P_1P");                              
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    iPins.SetFilter(getGx1HwAttr());

    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    const LTXC::Core::Resource res(iPins.GetFilteredTesterBusResource());
    SitesContext site_cxt(LOADED_SITES_TYPE);
    for (LTXC::Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {

    	reg.setResource(segItr.getFirstResourceItem());

        unsigned int val = reg.read(LTXC::PHX_GX1::SEG1::STG::MOON_REF50_CNT);
        std::cout << "GX1: MOON_REF50_CNT = " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_PM);
        std::cout << "GX1: PAT_START_PM = " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_MOON_CNT);
        std::cout << "GX1: PAT_START_MOON_CNT = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_CSR);
        std::cout << "GX1: PAT_START_CSR = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_INST_T0);
        std::cout << "GX1: PAT_START_INST_T0 = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::MSYNC_DLY);
        std::cout << "GX1: MSYNC_DLY = " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_GX1::SEG1::STG::PAT_START_CLK_CNT);
        std::cout << "GX1: PAT_START_CLK_CNT = " << std::hex << val << std::endl;
        
        std::cout << std::endl;
    }

    PinML HSPins("TX_1P");                              
    utl_IPinML hiPins = UTL_GetInternalPinML(HSPins);
    //    hiPins.SetFilter(getGxHwAttr());

    const LTXC::Core::Resource hres(hiPins.GetFilteredTesterBusResource());
    for (LTXC::Core::SegmentRsrcIter segItr(hres); !segItr.atEnd(); ++segItr) {

    	reg.setResource(segItr.getFirstResourceItem());
    
        unsigned int val;
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::MOON_REF50_CNT);
        std::cout << "HSI2x: MOON_REF50_CNT = " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PAT_START_PM);
        std::cout << "HSI2x: PAT_START_PM = " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PAT_START_MOON_CNT);
        std::cout << "HSI2x: PAT_START_MOON_CNT = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PAT_START_CSR);
        std::cout << "HSI2x: PAT_START_CSR = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PAT_START_INST_T0);
        std::cout << "HSI2x: PAT_START_INST_T0 = " << std::hex << val << std::endl;
        
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::MSYNC_DLY);
        std::cout << "HSI2x: MSYNC_DLY= " << std::hex << val << std::endl;
        
        val = reg.read(LTXC::PHX_HSI2x::SEG1::HS2::PAT_START_CLK_CNT);
        std::cout << "HSI2x: PAT_START_CLK_CNT= " << std::hex << val << std::endl;
        
        std::cout << std::endl;
    }
        
        
}

static bool DPinInstalled = true;

////////////////////////////////////////////////////////////////////////////////
TEST (LoadBoardCheck)
{
    OpVar var = OpVar::Find("En_LoadBoardCheck");
    if (var.Valid() && (var.GetContent().GetBoolValue() == true)){
        cout << endl << endl << "Start of TEST(LoadBoardCheck)" << endl;

        PinM myDigitalPin("P_1P");
        IntM myDigitalPinSlotM = myDigitalPin.GetSlotNumber();
	SiteIter siteItr = ActiveSites.Begin();
        IntS myDigitalPinSlotS = myDigitalPinSlotM[*siteItr];
        BoolS slotValid(false);
        StringS1D Info = SYS.GetHardwareType(myDigitalPinSlotS, slotValid);
        if (slotValid) {
            for (RStringS1DIter instr = Info.Begin(); ! instr.End(); ++instr) {
                if ((*instr == "GX1") || (*instr == "GX1_256")) {
                    DPinInstalled = false;
                    break;
		}
            }
        }

        //check for SQA Fixture #6        
        setenv("FAIL_ON_LOADBOARD_MISMATCH", "1", 1);
        std::string systemType = LTXC::Core::TesterBusIf().getSystemTypeName();
        systemFail = false;
        if (systemType == "VTAP") { //dxv
            systemFail = !UT_ValidateLoadBoard(UT_LoadBoard(979, 1677, 00, 01)); // LTXC_PHX_MAINSTREET_VTAP5
            
            //print fingerboard information if availible
            LTXC::Core::Resource handlerRsrc("LoadBoardHandler");
            if (handlerRsrc.empty()) {
                std::cout << "No LoadBoardHandler found" << std::endl;
                return;
            }
            LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
            LTXC::Core::Instrument *lbrd = NULL;
            LTXC::Core::HWContext &hwc(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext());
            int module = 0;
            for (LTXC::Core::SlotRsrcIter sltItr(handlerRsrc); !sltItr.atEnd(); ++sltItr) {
                LTXC::CommonSys::LoadBoard *lb(dynamic_cast<LTXC::CommonSys::LoadBoard*> (&sltItr.getInstrument()));
                if (!lb)
                    continue; // Can't happen; even a "NotPresent" loadboard is a LoadBoard
                LTXC::CommonSys::LoadBoard::HwInterface &lbrdIf(lb->getHwInterface());
                int mod;
                translator.systemSlot2physicalCageSlot(lbrdIf.getProvider().getSlotId(), mod);
                if (mod != module)
                    continue;
                
                // Redetect, in case the loadboard(s) were changed recently
                LTXC::Core::Instrument *inst(&lbrdIf.getHandler());
                LTXC::CommonSys::LoadBoardHandler *handler(dynamic_cast<LTXC::CommonSys::LoadBoardHandler*>(inst));
                LTXC::Core::HWContext::ResourcePusher HandlerPusher(hwc, handlerRsrc);
                handler->initialize(hwc);
                
                LTXC::Core::HWContext::ResourcePusher LoadboardPusher(hwc, *sltItr);
                if (lbrdIf.isLbrdPresent(hwc))
                    lbrd = lb;
                break;
            }
            if (!lbrd) {
                std::cout << "No loadboard detected for module " << module << std::endl;
                return;
            }
            LTXC::Core::Instrument::InstrModList modList(lbrd->getModules());
            for (LTXC::Core::Instrument::InstrModList::iterator mtr(modList.begin()), mEnd(modList.end()); mtr != mEnd; ++mtr) {
                LTXC::Core::InstrumentModule *mod(*mtr);
                const std::string name = mod->getId().getFullName();
                const std::string partnum = mod->getId().partNum();
                std::cout << "FingerBoard: " << name << " with part number: " << partnum << std::endl;
            }
        } else if (systemType == "Diamondx") {
            systemFail = !UT_ValidateLoadBoard(UT_LoadBoard(979, 2029, 0, 100)); //SQA fixture #6
        }
    }
    cout << "End of TEST(LoadBoardCheck)" << endl;
}

// ***************************************************************************** *************************

TEST(PHXSystemCheckTest)
{
    OpVar op_var = OpVar::Find("En_SystemCheck");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping SystemCheck Test" << endl;
        return;
    }


    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);
    cout << endl << "Start of TEST(PHXSystemCheckTest)" << endl;
    IntS testID(10000);

    FloatM LoLimit(1), HiLimit(15);      // resistance limit (ohms)
    FloatS FI1(1 mA);

    PinML serDesPins("SerDesTxPins");
    PinML lsPins("LSContinuityPins");
    PinMLIter serdespin_iter(serDesPins.Begin());
    PinMLIter lspin_iter(lsPins.Begin());
    int pin_counter = 0;
    for (; !serdespin_iter.End(), !lspin_iter.End(); ++serdespin_iter,++lspin_iter, ++pin_counter) {
        PinM from_pin = *serdespin_iter;
	PinM to_pin = *lspin_iter;
	if ((from_pin == UTL_VOID) || (to_pin == UTL_VOID))
	    break;
        TMResultM CheckConnection = CheckConnectionResistance(from_pin, to_pin, LoLimit, HiLimit, FI1, ++testID); // checking only first pin 
        CHECK(CheckConnection == TM_PASS);
        TIME.Wait(100e-3);
        if (CheckConnection != TM_PASS) 
            systemFail = true;
    }
    cout << endl << "End of TEST(PHXSystemCheckTest)" << endl;
    checkSerdesData = (getenv("CHECK_SERDES_DATA") != NULL);
}

TEST(HSI2X_MTDSimpleFunctional)
{
    OpVar op_var = OpVar::Find("En_MTDSimpleFunctional");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDSimpleFunctional Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MTDSimpleFunctional)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital0", "ACMask", "LevelsMask", "MTDSimplePatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDSimpleBurst1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDSimpleBurst2";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low High Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDSimpleBurst3";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low High\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDSimpleBurst4";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail\n"));
    }

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDSimpleFunctional)" << endl;

}

TEST(HSI2X_MTDBasicFunctional)
{
    OpVar op_var = OpVar::Find("En_MTDBasicFunctional");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDBasicFunctional Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MTDBasicFunctional)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital1", "ACMask", "LevelsMask", "MTDPatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ExpectedCycleCount3 = 8192;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicHigh")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicHigh")?"AfterFunctionalBasicHigh":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicHigh")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicHigh")?"AfterFunctionalBasicHigh":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicLow")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicLow")?"AfterFunctionalBasicLow":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble TestA  (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst3a";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount3, ExpectedCycleCount3, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount3, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicScramble")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicScramble")?"AfterFunctionalBasicScramble":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble TestA\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble TestB (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst3";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicScramble")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicScramble")?"AfterFunctionalBasicScramble":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble TestB\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Ignore Count\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOn Count\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst123\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst132\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst1";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Test (ExecutetPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst3";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("IgnoreCount ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOnCount ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern Burst123\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern Burst132\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DigitalPatternStatusM status;
    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst1";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst3";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Ignore Count StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);


    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOn Count StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst123 StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst132 StartPattern\n"));
    }





    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDBasicFunctional)" << endl;
}

TEST(HSI2X_MTDBasicFunctionalNpins)
{
    OpVar op_var = OpVar::Find("En_MTDBasicFunctionalNPins");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDBasicFunctionalNPins Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MTDBasicFunctionalNpins)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital1NpinsLoad", "ACMask", "LevelsMask", "MTDPatSetup1NPins", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ExpectedCycleCount3 = 8192;
    UnsignedM ActualCycleCount;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble TestA with NPins (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    ActiveBurst = "MTDBurst1NPins";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalBasicScrambleNPins")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalBasicScrambleNPins")?"AfterFunctionalBasicScrambleNPins":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble NPins\n"));
    }


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDBasicFunctionalNpins)" << endl;

}

TEST(HSI2X_MTDBasicFunctionalDR1)
{
    OpVar op_var = OpVar::Find("En_MTDBasicFunctionalDR1");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDBasicFunctionalDR1 Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MTDBasicFunctionalDR1)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigitalDR1", "ACMask", "LevelsMask", "MTDPatSetupDR1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 524288;
    UnsignedM ActualCycleCount;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing MTDBurst1DR1 (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    ActiveBurst = "MTDBurst1DR1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalDR1")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalDR1")?"AfterFunctionalDR1":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Functional DR1\n"));
    }


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDBasicFunctionalDR1)" << endl;

}

TEST(HSI2X_MTDBasicFunctionalDR8)
{
    OpVar op_var = OpVar::Find("En_MTDBasicFunctionalDR8");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDBasicFunctionalDR8 Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MTDBasicFunctionalDR8)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigitalDR8", "ACMask", "LevelsMask", "MTDPatSetupDR8", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 524288;
    UnsignedM ActualCycleCount;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing MTDBurst1DR8 (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    ActiveBurst = "MTDBurst1DR8";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalDR8")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalDR8")?"AfterFunctionalDR8":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Functional DR8\n"));
    }


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDBasicFunctionalDR8)" << endl;

}


TEST(HSI2X_MixedFunctional)
{
    OpVar op_var = OpVar::Find("En_MixedFunctional");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MixedFunctional Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MixedFunctional)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigital1", "ACMask", "LevelsMask", "MixedPatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 169472;
    UnsignedM ExpectedCycleCount2 = 169472;
    UnsignedM ExpectedCycleCount3 = 122880;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurst1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High Mixed\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurst2";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount2, ExpectedCycleCount2, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount2, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low Mixed\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurst3";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    ExpectedCycleCount = 4096;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount3, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount3, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble Mixed\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurst4";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail Mixed\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurst4";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail Mixed\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount Mixed Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MixedBurstIgnoreCount";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Ignore Count Mixed\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount Mixed Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurstStopOnCount";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOn Count Mixed\n"));
    }



    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MixedFunctional)" << endl;

}


TEST(HSI2X_MixedFunctionalDR16_1)
{
    OpVar op_var = OpVar::Find("En_MixedFunctionalDR16_1");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MixedFunctionalDR16_1 Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2X_MixedFunctionalDR16_1)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigital_DR16_1", "ACMask", "LevelsMask", "MixedPatSetupDR16_1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 4096;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Mixed Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurstDR16_1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalMixedDR16")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalMixedDR16")?"AfterFunctionalMixedDR16":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High Mixed DR16\n"));
    }


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MixedFunctionalDR16_1)" << endl;

}

TEST(MixedSerdesBurst)
{
    OpVar op_var = OpVar::Find("En_MixedSerdesBurst");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MixedSerdesBurst Test" << endl;
        return;
    }

    cout << endl << "Start of TEST(MixedSerdesBurst)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedSerdesBurst", "ACMask", "LevelsMask", "PatSetupSerdesBurst", "Levels1", "STBasicTrig");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 

    const int captureLength(512);
    const int numPins = SerDesTxPins.GetNumPins();
    IntS testID(1000);

    UnsignedS2D TxSymbolData(numPins, captureLength);
    createSequenceDataArray(TxSymbolData);

    UnsignedM1D LSCaptureData;
    bool defineSequence(true);
    setupAndTestSerdes(TxSymbolData, LSCaptureData, defineSequence);

    checkData(TxSymbolData, LSCaptureData, testID, true);

    bool clearSequence(true);
    cleanUpSerdes(clearSequence);

    cout << "End of TEST(MixedSerdesBurst)" << endl;
}


TEST(MixedPatternSlotUsage)
{
    OpVar op_var = OpVar::Find("En_MixedPatternSlotUsage");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MixedPatternSlotUsage Test" << endl;
        return;
    }

    cout << endl << "Start of TEST(MixedPatternSlotUsage)" << endl;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mixed Digital/Serdes Pattern Slot Usage Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    const int captureLength(512);
    const int numPins = SerDesTxPins.GetNumPins();
    bool defineSequence(true);
    bool clearSequence(false);
    bool expectPass(true);
    bool dumpSlotUsage(false);
    IntS testID(1000);

    std::array<int, 9> digitalBeforeAlter, digitalAfterAlter, digitalAfterFix;

    { // Start with valid SERDES
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedSerdesBurst", "ACMask", "LevelsMask", "PatSetupSerdesBurst", "Levels1", "STBasicTrig");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        UnsignedS2D TxSymbolData(numPins, captureLength);
        createSequenceDataArray(TxSymbolData);

        UnsignedM1D LSCaptureData;
        defineSequence = true;
        setupAndTestSerdes(TxSymbolData, LSCaptureData, defineSequence);

        checkData(TxSymbolData, LSCaptureData, testID, true);

        clearSequence = false;
        cleanUpSerdes(clearSequence);
    }
    { // Now run and verify DIGITAL passes, then force DIGITAL to fail
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedPatternSlotUsage", "ACMask", "LevelsMask", "PatSetupMixedPatternSlotUsage", "Levels1");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        expectPass = true;
        connectRunVerifyCleanDigital(expectPass);

        digitalBeforeAlter = getPatternSlotUsage("PatGXMatchSerdesSeq", dumpSlotUsage);
        // Verify the first two pins in the pattern pgid 0, and pgid 2 are using the same slot
        CHECK_EQUAL(digitalBeforeAlter[0], digitalBeforeAlter[2]);
        

        // Alter the pattern to force a fail
        UTL::Pattern pat("PatGXMatchSerdesSeq");
        if (pat.Valid()) {
            UTL::StringS vectorZeroFail = pat.GetAliasData(0);
            for(int i = 0; i < 32; i++) {
                vectorZeroFail[i] = '0'; // change the 32 dataratio TX_1P to fail (force to 0 instead of 1)
            }
            pat.SetAliasData(0, vectorZeroFail);

            expectPass = false;
            connectRunVerifyCleanDigital(expectPass);

            digitalAfterAlter = getPatternSlotUsage("PatGXMatchSerdesSeq", dumpSlotUsage);
            // Verify the first two pins in the pattern pgid 0, and pgid 2 are not using the same slot
            CHECK(digitalAfterAlter[0] != digitalAfterAlter[2]);

        }
    }
    { // Verify SERDES still passes
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedSerdesBurst", "ACMask", "LevelsMask", "PatSetupSerdesBurst", "Levels1", "STBasicTrig");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        UnsignedS2D TxSymbolData(numPins, captureLength);
        createSequenceDataArray(TxSymbolData);

        UnsignedM1D LSCaptureData;
        defineSequence = false;
        setupAndTestSerdes(TxSymbolData, LSCaptureData, defineSequence);

        checkData(TxSymbolData, LSCaptureData, testID, true);

        clearSequence = false;
        cleanUpSerdes(clearSequence);
    }
    { // Fix DIGITAL and verify it passes
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedPatternSlotUsage", "ACMask", "LevelsMask", "PatSetupMixedPatternSlotUsage", "Levels1");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        // Alter the pattern to pass again
        UTL::Pattern pat("PatGXMatchSerdesSeq");
        if (pat.Valid()) {
            UTL::StringS vectorZeroFail = pat.GetAliasData(0);
            for(int i = 0; i < 32; i++) {
                vectorZeroFail[i] = '1'; // change the 32 dataratio TX_1P to pass again
            }
            pat.SetAliasData(0, vectorZeroFail);

            expectPass = true;
            connectRunVerifyCleanDigital(expectPass);

            digitalAfterFix = getPatternSlotUsage("PatGXMatchSerdesSeq", dumpSlotUsage);
            // Verify the first two pins in the pattern pgid 0, and pgid 2 are using the same slot
            CHECK_EQUAL(digitalAfterFix[0], digitalAfterFix[2]);
        }
    }
    { // Run SERDES and then delete the sequence
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedSerdesBurst", "ACMask", "LevelsMask", "PatSetupSerdesBurst", "Levels1", "STBasicTrig");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        UnsignedS2D TxSymbolData(numPins, captureLength);
        createSequenceDataArray(TxSymbolData);

        UnsignedM1D LSCaptureData;
        defineSequence = false;
        setupAndTestSerdes(TxSymbolData, LSCaptureData, defineSequence);

        checkData(TxSymbolData, LSCaptureData, testID, true);

        clearSequence = true;
        cleanUpSerdes(clearSequence);
    }
    { // Verify DIGITAL still passes
        UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
        UnitTestSetupObjects setupObjects("TestGroup_MixedPatternSlotUsage", "ACMask", "LevelsMask", "PatSetupMixedPatternSlotUsage", "Levels1");
        CHECK(setupObjects.Valid());
        if (!setupObjects.Valid())
           return; 

        expectPass = true;
        connectRunVerifyCleanDigital(expectPass);
    }

    cout << "End of TEST(MixedPatternSlotUsage)" << endl;
}

bool enableFailDump = false;

// ---------------------------------------------------------------------------
// *****************************************************************************
void DumpCaptureByPinNames(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    if (enableFailDump == false) return;
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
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

void DumpCaptureAsTable(DigitalPackedFailsStruct& CycleData, const PinML& Pins, const DigitalPackModeS& PackMode)
{
    if (enableFailDump == false) return;
    int nPins = Pins.GetNumPins();
    unsigned nativeWordSize = sizeof(unsigned) * 8;
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        unsigned cycleCnt = CycleData.CycleCount[*siteItr];
        unsigned dataWordSize = CycleData.DataWordSize[*siteItr];

        printf("  ---- Cycle Data for Site %d, Total Cycles = %d, DataWordSize = %d ----\n", (int) *siteItr, cycleCnt, dataWordSize);

        for (unsigned cyc = 0; cyc < cycleCnt; cyc++) {
            unsigned cycle = CycleData.FailCycles[*siteItr].Valid() ? CycleData.FailCycles[*siteItr][cyc] : cyc + 1;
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

void DumpPatternInfo(const DigitalPatternInfoStruct& patternInfo)
{
    if (enableFailDump == false) return;

    cout << "    PatternInfo:" << endl;
    cout << "        BurstName = " << patternInfo.BurstName << endl;
    cout << "        PatternBurst = " << patternInfo.Burst.GetName() << endl;
    cout << "        PatternSetup = " << patternInfo.Setup.GetName() << endl;
    cout << "        CollectMode = " << patternInfo.Mode << endl;
    cout << "        Result = " << patternInfo.Result << endl;
    cout << "        NumRecords = " << patternInfo.NumRecords << endl;
    cout << "        Count = " << patternInfo.Count << endl;
    cout << "        PatternObject = " << patternInfo.PatternObject << endl;
    cout << "        VecOffset = " << patternInfo.VecOffset << endl;
    cout << "        SourceFile = " << patternInfo.SourceFile << endl;
    cout << "        SourceLine = " << patternInfo.SourceLine << endl;
    cout << "        ScanRegister = " << patternInfo.ScanRegister << endl;
    cout << "        ScanBit = " << patternInfo.ScanBit << endl;
    cout << "        DomainName = " << patternInfo.DomainName << endl;
    cout << "        DataRatio = " << patternInfo.DataRatio << endl;
    cout << "        MTDCount = " << patternInfo.MTDCount << endl;
    cout << "        MTDVecOffset = " << patternInfo.MTDVecOffset << endl;
    cout << "        MTDSourceLine = " << patternInfo.MTDSourceLine << endl;
}

void DumpPatternPinInfo(const DigitalPatternPinStruct& pinInfo)
{
    if (enableFailDump == false) return;

    cout << "    PatternPinInfo:" << endl;
    int nPins = pinInfo.Pins.GetNumPins();
    cout << "      Pins =";
    for (int i = 0; i < nPins; i++)
        cout << " " << pinInfo.Pins[i].GetName();
    cout << endl;

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        cout << "      Site " << *siteItr << ":" << endl;
        int numRecs = pinInfo.NumRecords[*siteItr];
        cout << "        NumRecords = " << numRecs << endl;
        for (int rec = 0; rec < numRecs; rec++) {
            cout << "        Record " << rec << ":" << endl;
            cout << "          FailingPinsCount = " << pinInfo.FailingPinsCount[*siteItr][rec] << endl;
            cout << "          PinStatus =   ";
            for (int i = 0; i < nPins; i++)
                cout << pinInfo.PinStatus[*siteItr][rec][i];
            cout << endl;
            cout << "          DatalogChar = " << pinInfo.DatalogChar[*siteItr][rec] << endl;
        }
    }

    int numHdrs = pinInfo.HeaderPins.GetSize();
    for (int i = 0; i < numHdrs; i++) {
        PinML headerPins = pinInfo.HeaderPins[i];
        cout << "HeaderPins[" << i << "]:";
        nPins = headerPins.GetNumPins();
        for (int j = 0; j < nPins; j++)
            cout << " " << headerPins[j].GetName();
        cout << endl;
    }
}



//----------------------------------------------------------------------------
void DumpCaptureByPinNames(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if (enableFailDump == false) return;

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
void DumpCaptureAsTable(DigitalPackedFailsStructArray& CycleData, const ArrayOfPinML& Pins, const DigitalPackModeS& PackMode)
{
    if (enableFailDump == false) return;
    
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


TEST(HSI2x_FailLogTest_MTD)
{
    OpVar op_var = OpVar::Find("En_FailogTestMTD");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping FailLogTest_MTD Test" << endl;
        return;
    }

    //    enableFailDump = true;
    cout << endl << "Start of TEST(HSI2x_FailLogTest_MTD)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital1", "ACMask", "LevelsMask", "MTDPatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    PinML logPinsHS("SerDesTxPosPins"); // HSI2x pins
    PinML logPinsLS("SerDesTxPosPins+LSPins");     // GX Pins

    ArrayOfPinML logPins(2, logPinsHS);
    PinML logPinsAll = logPinsHS+logPinsLS;
    logPins[0] = logPinsHS;
    logPins[1] = logPinsLS;

    int nPins[2];
    nPins[0]    = logPins[0].GetNumPins();
    nPins[1]    = logPins[1].GetNumPins();
    DigitalPackedFailsStructArray cycleData;
    TMResultM resultM;
 

    BoolS EnableDatalog = true;


    int startCycle = 1;
    int maxCycles = 16384;
    int numCycles = 16384;

    ActiveBurst = "MTDBurst1";
//     resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
//     DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
//     CHECK(resultM == TM_PASS);



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MTDBurst1) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    int numSlices = 2;
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(0, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins)
            CHECK_EQUAL(0, cycleData.CycleCount[di][*siteItr]);
        }
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MTDBurst1) PackByCycle Dumping\n"));


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MTDBurst1) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    ActiveBurst = "MTDBurst1";
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(0, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins)
            CHECK_EQUAL(0, cycleData.CycleCount[di][*siteItr]);
        }
    }
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MTDBurst1) PackByPins Dumping\n"));


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MTDBurst1) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    int dataWordSize[2];
    dataWordSize[0] = nPins[0] / 32 + ((nPins[0] % 32) ? 1 : 0);
    dataWordSize[1] = nPins[1] / 32 + ((nPins[1] % 32) ? 1 : 0);
    // check CaptureAllCycles with pack-by-cycle format

    int HSIDomainIdx = 0;
    int GXDomainIdx = 1;
    int expCycCnt[2];
    expCycCnt[HSIDomainIdx] = 16384;
    expCycCnt[GXDomainIdx] = 256;
    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
            CHECK_EQUAL(dataWordSize[di], cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
        }
    }

    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS(
                                                     "After CaptureAllCycles(Th1) PackByCycle Dumping\n"));
    
    // check CaptureAllCycles with pack-by-pins format
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MTDBurst1) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    int expNumWords[2];
    expNumWords[HSIDomainIdx] = (expCycCnt[HSIDomainIdx] + 31) / 32;
    expNumWords[GXDomainIdx] = (expCycCnt[GXDomainIdx] + 31) / 32;
    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
            CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]);
        }
    }

    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(Th1) PackByPins Dumping\n"));
    


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MTDBurst4) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4";
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(0, cycleData.DataWordSize[0][*siteItr]);         
        CHECK_EQUAL(0, cycleData.CycleCount[0][*siteItr]);
        CHECK_EQUAL(0, cycleData.FailCycles[0][*siteItr].GetSize());
        
        // GX data fails captured
        CHECK_EQUAL(1, cycleData.DataWordSize[1][*siteItr]); 
        CHECK_EQUAL(6, cycleData.CycleCount[1][*siteItr]);
        CHECK_EQUAL(6, cycleData.FailCycles[1][*siteItr].GetSize());
        
        // 6 fails, check failing cycless 
        CHECK_EQUAL(13, cycleData.FailCycles[1][*siteItr][0]);
        CHECK_EQUAL(14, cycleData.FailCycles[1][*siteItr][1]);
        CHECK_EQUAL(15, cycleData.FailCycles[1][*siteItr][2]);
        CHECK_EQUAL(16, cycleData.FailCycles[1][*siteItr][3]);
        CHECK_EQUAL(18, cycleData.FailCycles[1][*siteItr][4]);
        CHECK_EQUAL(20, cycleData.FailCycles[1][*siteItr][5]);

        // get fail pins
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][0]);   // Pin P_1N
        CHECK_EQUAL(0x01000000, cycleData.Data[1][*siteItr][1]);   // Pin P_3N
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][2]);   // Pin P_1N
        CHECK_EQUAL(0x01000000, cycleData.Data[1][*siteItr][3]);   // Pin P_3N
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][4]);   // Pin P_1N
        CHECK_EQUAL(0x00400000, cycleData.Data[1][*siteItr][5]);   // Pin P_5N
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MTDBurst1) PackByCycle Dumping\n"));

    enableFailDump = false;


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MTDBurst4) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(0, cycleData.DataWordSize[0][*siteItr]);         
        CHECK_EQUAL(0, cycleData.CycleCount[0][*siteItr]);
        CHECK_EQUAL(0, cycleData.FailCycles[0][*siteItr].GetSize());
        
        // GX data fails captured
        CHECK_EQUAL(1, cycleData.DataWordSize[1][*siteItr]); 
        CHECK_EQUAL(6, cycleData.CycleCount[1][*siteItr]);
        CHECK_EQUAL(6, cycleData.FailCycles[1][*siteItr].GetSize());
        
        // 6 fails, check failing cycless 
        CHECK_EQUAL(13, cycleData.FailCycles[1][*siteItr][0]);
        CHECK_EQUAL(14, cycleData.FailCycles[1][*siteItr][1]);
        CHECK_EQUAL(15, cycleData.FailCycles[1][*siteItr][2]);
        CHECK_EQUAL(16, cycleData.FailCycles[1][*siteItr][3]);
        CHECK_EQUAL(18, cycleData.FailCycles[1][*siteItr][4]);
        CHECK_EQUAL(20, cycleData.FailCycles[1][*siteItr][5]);

        // get fail cycles per pin
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][0]);   // Pin P_1P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][1]);   // Pin P_2P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][2]);   // Pin P_3P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][3]);   // Pin P_4P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][4]);   // Pin P_5P
        CHECK_EQUAL(0xA8000000, cycleData.Data[1][*siteItr][5]);   // Pin P_1N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][6]);   // Pin P_2N
        CHECK_EQUAL(0x50000000, cycleData.Data[1][*siteItr][7]);   // Pin P_3N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][8]);   // Pin P_4N
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][9]);   // Pin P_5N
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MTDBurst1) PackByPins Dumping\n"));



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MTDBurst4) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);

    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(1, cycleData.DataWordSize[0][*siteItr]);         
        CHECK_EQUAL(16384, cycleData.CycleCount[0][*siteItr]);
        
        // GX data cycles captured
        CHECK_EQUAL(1, cycleData.DataWordSize[1][*siteItr]); 
        CHECK_EQUAL(24, cycleData.CycleCount[1][*siteItr]);

        for (int cycleIndex = 0; cycleIndex < 16384; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[0][*siteItr][cycleIndex]);   // all HSI2x cycle No fails 


        // get fail pins
        for (int cycleIndex = 0; cycleIndex < 12; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][cycleIndex]);   // cycle 0-12, no fails 
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][12]);   // cycke 13, fail  Pin P_1P
        CHECK_EQUAL(0x01000000, cycleData.Data[1][*siteItr][13]);   // cycke 14, fail Pin P_3P
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][14]);   // cycke 15, fail Pin P_1P
        CHECK_EQUAL(0x01000000, cycleData.Data[1][*siteItr][15]);   // cycke 16, fail Pin P_3P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][16]);   // cycle 17, no fails 
        CHECK_EQUAL(0x04000000, cycleData.Data[1][*siteItr][17]);   // cycke 18, fail Pin P_1P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][18]);   // cycle 19, no fails 
        CHECK_EQUAL(0x00400000, cycleData.Data[1][*siteItr][19]);   // cycke 20, fail Pin P_5P
        for (int cycleIndex = 20; cycleIndex < 24; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][cycleIndex]);   // cycle 20-255, no fails 
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(MTDBurst1) PackByCycle Dumping\n"));


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MTDBurst4) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[0] == 64);
        CHECK(cycleData.DataRatio[1] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(512, cycleData.DataWordSize[0][*siteItr]);         
        CHECK_EQUAL(16384, cycleData.CycleCount[0][*siteItr]);
        
        // GX data fails captured
        CHECK_EQUAL(1, cycleData.DataWordSize[1][*siteItr]); 
        CHECK_EQUAL(24, cycleData.CycleCount[1][*siteItr]);
        
        CHECK_EQUAL(15, cycleData.Data[1][*siteItr].GetSize());

        // get fail cycles per pin
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][0]);   // Pin TX_1P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][1]);   // Pin TX_2P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][2]);   // Pin TX_3P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][3]);   // Pin TX_4P
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][4]);   // Pin TX_5P
        CHECK_EQUAL(0x000A4000, cycleData.Data[1][*siteItr][5]);   // Pin P_1P, fail cycles 13, 15, 18
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][6]);   // Pin P_2P
        CHECK_EQUAL(0x00050000, cycleData.Data[1][*siteItr][7]);   // Pin P_3P, fail cycles 14, 16
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][8]);   // Pin P_4P
        CHECK_EQUAL(0x00001000, cycleData.Data[1][*siteItr][9]);   // Pin P_5P, fail cycle 20
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][10]);   // Pin P_1N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][11]);   // Pin P_2N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][12]);   // Pin P_3N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][13]);   // Pin P_4N
        CHECK_EQUAL(0x00000000, cycleData.Data[1][*siteItr][14]);   // Pin P_5N
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(MTDBurst1) PackByPins Dumping\n"));



    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2x_FailLogTest_MTD)" << endl;

}



TEST(HSI2x_FailLogTestDR16Mixed)
{
    OpVar op_var = OpVar::Find("En_FailogTestDR16Mixed");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping FailogTestDR16Mixed Test" << endl;
        return;
    }

    //    enableFailDump = true;
    cout << endl << "Start of TEST(HSI2x_FailLogTestDR16Mixed" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigital_DR16_1", "ACMask", "LevelsMask", "MixedPatSetupDR16_1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    PinML logPinsHS("SerDesHSTxPosPins"); // HSI2x pins
    PinML logPinsLS("SerDesHSTxPosPins+GXHSPosPins+P_TRIG");     // GX Pins

    ArrayOfPinML logPins(2, logPinsHS);
    PinML logPinsAll = logPinsHS+logPinsLS;
    int GXDomainIdx = 0;
    int HSIDomainIdx = 1;


    logPins[HSIDomainIdx] = logPinsHS;
    logPins[GXDomainIdx] = logPinsLS;

    int nPins[2];
    nPins[GXDomainIdx]    = logPins[GXDomainIdx].GetNumPins();
    nPins[HSIDomainIdx]    = logPins[HSIDomainIdx].GetNumPins();
    DigitalPackedFailsStructArray cycleData;
    TMResultM resultM;
 

    BoolS EnableDatalog = true;


    int startCycle = 1;
    int maxCycles = 2048;
    int numCycles = 2048;   ;

    ActiveBurst = "MixedBurstDR16_1";



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MixedBurstDR16_1) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    int numSlices = 2;
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK_EQUAL(cycleData.DataRatio[0], 1);
        CHECK_EQUAL(cycleData.DataRatio[HSIDomainIdx], 16);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(0, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins)
            CHECK_EQUAL(0, cycleData.CycleCount[di][*siteItr]);
        }
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail_DR16", StringS("After CaptureFailCycles(MixedBurstDR16_1) PackByCycle Dumping\n"));


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MixedBurstDR16_1) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    
    ActiveBurst = "MixedBurstDR16_1";
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK_EQUAL(cycleData.DataRatio[0], 1);
        CHECK_EQUAL(cycleData.DataRatio[HSIDomainIdx], 16);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(0, cycleData.DataWordSize[di][*siteItr]); // num_of_32bit_words (32 pins)
            CHECK_EQUAL(0, cycleData.CycleCount[di][*siteItr]);
        }
    }
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MixedBurstDR16_1) PackByCycle Dumping\n"));


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MixedBurstDR16_1) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;
    int dataWordSize[2];
    dataWordSize[0] = nPins[0] / 32 + ((nPins[0] % 32) ? 1 : 0);
    dataWordSize[HSIDomainIdx] = nPins[1] / 32 + ((nPins[1] % 32) ? 1 : 0);
    // check CaptureAllCycles with pack-by-cycle format

    int expCycCnt[2];
    expCycCnt[HSIDomainIdx] = 2048;
    expCycCnt[GXDomainIdx] = 128;
    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
            CHECK_EQUAL(dataWordSize[di], cycleData.DataWordSize[di][*siteItr]); // expect: 16 pins / 32 + (remainder != 0)
        }
    }

    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail_DR16", StringS("After CaptureAllCycles(MixedBurstDR16_1) PackByCycle Dumping\n"));
    
    // check CaptureAllCycles with pack-by-pins format
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MixedBurstDR16_1) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    int expNumWords[2];
    expNumWords[HSIDomainIdx] = (expCycCnt[HSIDomainIdx] + 31) / 32;
    expNumWords[GXDomainIdx] = (expCycCnt[GXDomainIdx] + 31) / 32;
    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, maxCycles);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        for (int di = 0; di < cycleData.Data.GetSize(); di++) {
            CHECK_EQUAL(expCycCnt[di], cycleData.CycleCount[di][*siteItr]);
            CHECK_EQUAL(expNumWords[di], cycleData.DataWordSize[di][*siteItr]);
        }
    }

    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureAllCycles(MixedBurstDR16_1) PackByPins Dumping\n"));
    



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MixedBurstDR16_1_Fail) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    numCycles = 8192;
    ActiveBurst = "MixedBurstDR16";
    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[HSIDomainIdx] == 16);
        CHECK(cycleData.DataRatio[GXDomainIdx] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(0, cycleData.DataWordSize[HSIDomainIdx][*siteItr]);         
        CHECK_EQUAL(0, cycleData.CycleCount[HSIDomainIdx][*siteItr]);
        CHECK_EQUAL(0, cycleData.FailCycles[HSIDomainIdx][*siteItr].GetSize());
        
        // GX data fails captured
        CHECK_EQUAL(1, cycleData.DataWordSize[GXDomainIdx][*siteItr]); 
        CHECK_EQUAL(20, cycleData.CycleCount[GXDomainIdx][*siteItr]);
        CHECK_EQUAL(20, cycleData.FailCycles[GXDomainIdx][*siteItr].GetSize());
        
        // 20 fails, check failing cycless 
        CHECK_EQUAL(260, cycleData.FailCycles[GXDomainIdx][*siteItr][0]);
        CHECK_EQUAL(261, cycleData.FailCycles[GXDomainIdx][*siteItr][1]);
        CHECK_EQUAL(262, cycleData.FailCycles[GXDomainIdx][*siteItr][2]);
        CHECK_EQUAL(263, cycleData.FailCycles[GXDomainIdx][*siteItr][3]);
        CHECK_EQUAL(268, cycleData.FailCycles[GXDomainIdx][*siteItr][4]);
        CHECK_EQUAL(269, cycleData.FailCycles[GXDomainIdx][*siteItr][5]);
        CHECK_EQUAL(274, cycleData.FailCycles[GXDomainIdx][*siteItr][6]);
        CHECK_EQUAL(404, cycleData.FailCycles[GXDomainIdx][*siteItr][7]);
        CHECK_EQUAL(407, cycleData.FailCycles[GXDomainIdx][*siteItr][8]);
        CHECK_EQUAL(411, cycleData.FailCycles[GXDomainIdx][*siteItr][9]);
        CHECK_EQUAL(417, cycleData.FailCycles[GXDomainIdx][*siteItr][10]);
        CHECK_EQUAL(418, cycleData.FailCycles[GXDomainIdx][*siteItr][11]);
        CHECK_EQUAL(443, cycleData.FailCycles[GXDomainIdx][*siteItr][12]);
        CHECK_EQUAL(485, cycleData.FailCycles[GXDomainIdx][*siteItr][13]);
        CHECK_EQUAL(493, cycleData.FailCycles[GXDomainIdx][*siteItr][14]);
        CHECK_EQUAL(501, cycleData.FailCycles[GXDomainIdx][*siteItr][15]);
        CHECK_EQUAL(506, cycleData.FailCycles[GXDomainIdx][*siteItr][16]);
        CHECK_EQUAL(508, cycleData.FailCycles[GXDomainIdx][*siteItr][17]);
        CHECK_EQUAL(511, cycleData.FailCycles[GXDomainIdx][*siteItr][18]);
        CHECK_EQUAL(512, cycleData.FailCycles[GXDomainIdx][*siteItr][19]);
        // get fail pins
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][0]);   // fail 1 pins, Pin P_3P, Pin P_4P
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][1]);   // fail 2 pins, Pin P_2P
        CHECK_EQUAL(0x05000000, cycleData.Data[GXDomainIdx][*siteItr][2]);   // fail 3 pins, Pin P_2P, Pin P_4P
        CHECK_EQUAL(0x06000000, cycleData.Data[GXDomainIdx][*siteItr][3]);   // fail 4 pins, Pin P_2P, Pin P_3P
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][4]);   // fail 5 pins, Pin P_2P
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][5]);   // fail 6 pins, Pin P_3P, Pin P_4P
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][6]);   // fail 7 pins, Pin P_1P, Pin P_2P, Pin P_3P
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][7]);   // fail 8 pins, Pin P_1P, Pin P_2P
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][8]);   // fail 9 pins, Pin P_2P
        CHECK_EQUAL(0x08000000, cycleData.Data[GXDomainIdx][*siteItr][9]);   // fail 10 pins, Pin P_1P
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][10]);  // fail 11 pins, Pin P_1P, Pin P_2P, Pin P_3P
        CHECK_EQUAL(0x0F000000, cycleData.Data[GXDomainIdx][*siteItr][11]);  // fail 12 pins, Pin P_1P, Pin P_2P, Pin P_3P, Pin P_4P
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][12]);  // fail 13 pins, Pin P_1P, Pin P_2P
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][13]);  // fail 14 pins, Pin P_1P, Pin P_2P, Pin P_3P
        CHECK_EQUAL(0x0A000000, cycleData.Data[GXDomainIdx][*siteItr][14]);  // fail 15 pins, Pin P_1P, Pin P_3P
        CHECK_EQUAL(0x02000000, cycleData.Data[GXDomainIdx][*siteItr][15]);  // fail 16 pins, Pin P_3P
        CHECK_EQUAL(0x07000000, cycleData.Data[GXDomainIdx][*siteItr][16]);  // fail 17 pins, Pin P_2P, Pin P_3P, Pin P_4P
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][17]);  // fail 18 pins, Pin P_3P, Pin P_4P
        CHECK_EQUAL(0x01000000, cycleData.Data[GXDomainIdx][*siteItr][18]);  // fail 19 pins, Pin P_4
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][19]);  // fail 20 pins, Pin P_1P, Pin P_2P                        
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail_DR16", StringS("After CaptureFailCycles(MixedBurstDR16) PackByCycle Dumping\n"));

    enableFailDump = false;


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureFailCycles(MixedBurstFailDR16) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureDomainFailCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[HSIDomainIdx] == 16) ;
        CHECK(cycleData.DataRatio[GXDomainIdx] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(0, cycleData.DataWordSize[HSIDomainIdx][*siteItr]);         
        CHECK_EQUAL(0, cycleData.CycleCount[HSIDomainIdx][*siteItr]);
        CHECK_EQUAL(0, cycleData.FailCycles[HSIDomainIdx][*siteItr].GetSize());
        
        // GX data fails captured
        CHECK_EQUAL(1, cycleData.DataWordSize[GXDomainIdx][*siteItr]); 
        CHECK_EQUAL(20, cycleData.CycleCount[GXDomainIdx][*siteItr]);
        CHECK_EQUAL(20, cycleData.FailCycles[GXDomainIdx][*siteItr].GetSize());
        
        // 20 fails, check failing cycless 
        CHECK_EQUAL(260, cycleData.FailCycles[GXDomainIdx][*siteItr][0]);   // fail 1 pins, Pin P_3P, Pin P_4P                         
        CHECK_EQUAL(261, cycleData.FailCycles[GXDomainIdx][*siteItr][1]);   // fail 2 pins, Pin P_2P                                   
        CHECK_EQUAL(262, cycleData.FailCycles[GXDomainIdx][*siteItr][2]);   // fail 3 pins, Pin P_2P, Pin P_4P                         
        CHECK_EQUAL(263, cycleData.FailCycles[GXDomainIdx][*siteItr][3]);   // fail 4 pins, Pin P_2P, Pin P_3P                         
        CHECK_EQUAL(268, cycleData.FailCycles[GXDomainIdx][*siteItr][4]);   // fail 5 pins, Pin P_2P                                   
        CHECK_EQUAL(269, cycleData.FailCycles[GXDomainIdx][*siteItr][5]);   // fail 6 pins, Pin P_3P, Pin P_4P                         
        CHECK_EQUAL(274, cycleData.FailCycles[GXDomainIdx][*siteItr][6]);   // fail 7 pins, Pin P_1P, Pin P_2P, Pin P_3P               
        CHECK_EQUAL(404, cycleData.FailCycles[GXDomainIdx][*siteItr][7]);   // fail 8 pins, Pin P_1P, Pin P_2P                         
        CHECK_EQUAL(407, cycleData.FailCycles[GXDomainIdx][*siteItr][8]);   // fail 9 pins, Pin P_2P                                   
        CHECK_EQUAL(411, cycleData.FailCycles[GXDomainIdx][*siteItr][9]);   // fail 10 pins, Pin P_1P                                  
        CHECK_EQUAL(417, cycleData.FailCycles[GXDomainIdx][*siteItr][10]);  // fail 11 pins, Pin P_1P, Pin P_2P, Pin P_3P              
        CHECK_EQUAL(418, cycleData.FailCycles[GXDomainIdx][*siteItr][11]);  // fail 12 pins, Pin P_1P, Pin P_2P, Pin P_3P, Pin P_4P    
        CHECK_EQUAL(443, cycleData.FailCycles[GXDomainIdx][*siteItr][12]);  // fail 13 pins, Pin P_1P, Pin P_2P                        
        CHECK_EQUAL(485, cycleData.FailCycles[GXDomainIdx][*siteItr][13]);  // fail 14 pins, Pin P_1P, Pin P_2P, Pin P_3P              
        CHECK_EQUAL(493, cycleData.FailCycles[GXDomainIdx][*siteItr][14]);  // fail 15 pins, Pin P_1P, Pin P_3P                        
        CHECK_EQUAL(501, cycleData.FailCycles[GXDomainIdx][*siteItr][15]);  // fail 16 pins, Pin P_3P                                  
        CHECK_EQUAL(506, cycleData.FailCycles[GXDomainIdx][*siteItr][16]);  // fail 17 pins, Pin P_2P, Pin P_3P, Pin P_4P              
        CHECK_EQUAL(508, cycleData.FailCycles[GXDomainIdx][*siteItr][17]);  // fail 18 pins, Pin P_3P, Pin P_4P                        
        CHECK_EQUAL(511, cycleData.FailCycles[GXDomainIdx][*siteItr][18]);  // fail 19 pins, Pin P_4                                   
        CHECK_EQUAL(512, cycleData.FailCycles[GXDomainIdx][*siteItr][19]);  // fail 20 pins, Pin P_1P, Pin P_2P                        
        
        // get fail cycles per pin
        int dIndex = 0;
        // TX_1P .. TX_4P have no fails, they are the HSI pins
        for (int pIndex = 0; pIndex < 4; pIndex++) {
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + pIndex]);   // Pin TX_1P[0] (cycles 0 - 255)
        }
        dIndex += 4;
        
        // the following pins are P_1P, P_2P, P_3P and P_4P
        
        
        CHECK_EQUAL(0x037E1000, cycleData.Data[GXDomainIdx][*siteItr][dIndex]);     // Pin P_1P, fail 7, 8, 10-15, 20
        CHECK_EQUAL(0x7BBC9000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+1]);   // Pin P_2P, fail 2-5, 7-9, 11-14, 17, 20
        CHECK_EQUAL(0x9637C000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+2]);   // Pin P_3P  fail 1, 4, 6, 7, 11, 12, 14, 15, 16, 17,18
        CHECK_EQUAL(0xA410E000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+3]);   // Pin P_4P  fail 1,3,6, 12, 17, 18
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail_DR16", StringS("After CaptureFailCycles(MixedBurstDR16) PackByCycle Dumping\n"));
        


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MixedBurstFailDR16) PackByCycle" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_CYCLE, startCycle, numCycles);

    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[HSIDomainIdx] == 16);
        CHECK(cycleData.DataRatio[GXDomainIdx] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(1, cycleData.DataWordSize[HSIDomainIdx][*siteItr]);         
        CHECK_EQUAL(8192, cycleData.CycleCount[HSIDomainIdx][*siteItr]);
        
        // GX data cycles captured
        CHECK_EQUAL(1, cycleData.DataWordSize[GXDomainIdx][*siteItr]); 
        CHECK_EQUAL(512, cycleData.CycleCount[GXDomainIdx][*siteItr]);

        for (int cycleIndex = 0; cycleIndex < 8192; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[HSIDomainIdx][*siteItr][cycleIndex]);   // all HSI2x cycle No fails 


        // get fail pins
        int dIndex = 0;
        for (int cycleIndex = 0; cycleIndex < 259; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][cycleIndex]);   // cycle 1-259, no fails 
        dIndex += 259;
        
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 260, fail 1 pins, Pin P_3P, Pin P_4P                         
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 261, fail 2 pins, Pin P_2P                                                          
        CHECK_EQUAL(0x05000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycle 262, fail 3 pins, Pin P_2P, Pin P_4P
        CHECK_EQUAL(0x06000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 263, fail 4 pins, Pin P_2P, Pin P_3P                         
        for (int cycleIndex = 0; cycleIndex < 4; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 264-267, no fails 
        dIndex += 4;
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 268, fail 5 pins, Pin P_2P
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 269, fail 6 pins, Pin P_3P, Pin P_4P                         
        for (int cycleIndex = 0; cycleIndex < 4; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 270-273, no fails 
        dIndex += 4;
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 274, fail 7 pins, Pin P_1P, Pin P_2P, Pin P_3P    
        for (int cycleIndex = 0; cycleIndex < 129; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 275-403, no fails 
        dIndex += 129;
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 404, fail 8 pins, Pin P_1P, Pin P_2P                         
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycle 405, no fails 
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycle 406, no fails 
        CHECK_EQUAL(0x04000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycle 407, fail 9 pins, Pin P_2P                                   
        for (int cycleIndex = 0; cycleIndex < 3; cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 408-410, no fails 
        dIndex += 3;
        CHECK_EQUAL(0x08000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 411, fail 10 pins, Pin P_1P                                  
        for (int cycleIndex = 0; cycleIndex < 5;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 412 -416, no fails 
        dIndex += 5;
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 417, fail 11 pins, Pin P_1P, Pin P_2P, Pin P_3P              
        CHECK_EQUAL(0x0F000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 418, fail 12 pins, Pin P_1P, Pin P_2P, Pin P_3P, Pin P_4P    
        for (int cycleIndex = 0; cycleIndex < 24;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 419 -442, no fails 
        dIndex += 24;
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 443,fail 13 pins, Pin P_1P, Pin P_2P                        
        for (int cycleIndex = 0; cycleIndex < 41;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 444 -484, no fails 
        dIndex += 41;
        CHECK_EQUAL(0x0E000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 485,fail 14 pins, Pin P_1P, Pin P_2P, Pin P_3P              
        for (int cycleIndex = 0; cycleIndex < 7;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 486 -492, no fails 
        dIndex += 7;
        CHECK_EQUAL(0x0A000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 493,fail 15 pins, Pin P_1P, Pin P_3P                        
        for (int cycleIndex = 0; cycleIndex < 7;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 494 -500, no fails 
        dIndex += 7;
        CHECK_EQUAL(0x02000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 501,fail 16 pins, Pin P_3P                                  
        for (int cycleIndex = 0; cycleIndex < 4;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 502 -505, no fails 
        dIndex += 4;
        CHECK_EQUAL(0x07000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 506 fail 17 pins, Pin P_2P, Pin P_3P, Pin P_4P              
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 507, no fails
        CHECK_EQUAL(0x03000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 508 fail 18 pins, Pin P_3P, Pin P_4P                                    
        for (int cycleIndex = 0; cycleIndex < 2;  cycleIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+cycleIndex]);   // cycle 509 -510, no fails 
        dIndex += 2;
        CHECK_EQUAL(0x01000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 511 fail 19 pins, Pin P_4                                   
        CHECK_EQUAL(0x0C000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex++]);   // cycke 512 fail 20 pins, Pin P_1P, Pin P_2P                        
        
    }
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_CYCLE);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail_DR16", StringS("After CaptureFailCycles(MixedBurstDR16) PackByCycle Dumping\n"));



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing CaptureAllCycles(MixedBurstFailDR16) PackByPins" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    cycleData = DIGITAL.CaptureAllDomainCycles(logPinsAll, ActiveBurst, 1, DIGITAL_PACK_BY_PINS, startCycle, numCycles);
    CHECK_EQUAL(numSlices, cycleData.Data.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataWordSize.GetSize());
    CHECK_EQUAL(numSlices, cycleData.CycleCount.GetSize());
    CHECK_EQUAL(numSlices, cycleData.FailCycles.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DomainNames.GetSize());
    CHECK_EQUAL(numSlices, cycleData.DataRatio.GetSize());
    if (cycleData.DataRatio.GetSize() == numSlices) {
        CHECK(cycleData.DataRatio[HSIDomainIdx] == 16);
        CHECK(cycleData.DataRatio[GXDomainIdx] == 1);
    }
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // HSI data no fail cycles
        CHECK_EQUAL(256, cycleData.DataWordSize[HSIDomainIdx][*siteItr]);         
        CHECK_EQUAL(8192, cycleData.CycleCount[HSIDomainIdx][*siteItr]);
        CHECK_EQUAL(2304, cycleData.Data[HSIDomainIdx][*siteItr].GetSize());

        int dIndex = 0;
        for (int pIndex = 0; pIndex < 9; pIndex++) {
            for (int cIndex = 0; cIndex < 192; cIndex++)
                CHECK_EQUAL(0x00000000, cycleData.Data[HSIDomainIdx][*siteItr][dIndex + cIndex]); 
            dIndex += 192;
        }


        
        // GX data fails captured
        CHECK_EQUAL(16, cycleData.DataWordSize[GXDomainIdx][*siteItr]); 
        CHECK_EQUAL(512, cycleData.CycleCount[GXDomainIdx][*siteItr]);
        CHECK_EQUAL(144, cycleData.Data[GXDomainIdx][*siteItr].GetSize());


        dIndex = 0;
        for (int pIndex = 0; pIndex < 4; pIndex++) {
            for (int cIndex = 0; cIndex < 16; cIndex++)
                CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + cIndex]);   // Pin TX_1P[0] (cycles 0 - 255)
            dIndex += 16;
        }


        // the following pins are P_1P, P_2P, P_3P and P_4P

        for (int cIndex = 0; cIndex < 8; cIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + cIndex]);   // Pin P_1P[0] (cycles 0 - 255)
        dIndex += 8;

        CHECK_EQUAL(0x00004000, cycleData.Data[GXDomainIdx][*siteItr][dIndex]);     // Pin P_1P[8]  (cycle 256-287)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+1]);   // Pin P_1P[9]  (cycle 288-319)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+2]);   // Pin P_1P[10] (cycle 320-351)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+3]);   // Pin P_1P[11] (cycle 352-383)
        CHECK_EQUAL(0x00001020, cycleData.Data[GXDomainIdx][*siteItr][dIndex+4]);   // Pin P_1P[12] (cycle 384-415)
        CHECK_EQUAL(0xC0000020, cycleData.Data[GXDomainIdx][*siteItr][dIndex+5]);   // Pin P_1P[13] (cycle 416-447)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+6]);   // Pin P_1P[14] (cycle 448-479)
        CHECK_EQUAL(0x08080001, cycleData.Data[GXDomainIdx][*siteItr][dIndex+7]);   // Pin P_1P[15] (cycle 480-511)
        dIndex += 8;
        for (int cIndex = 0; cIndex < 8; cIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + cIndex]);   // Pin P_2P[0] (cycles 0 - 255)
        dIndex += 8;

        CHECK_EQUAL(0x0E104000, cycleData.Data[GXDomainIdx][*siteItr][dIndex]);     // Pin P_2P[8]  (cycle 256-287)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+1]);   // Pin P_2P[9]  (cycle 288-319)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+2]);   // Pin P_2P[10] (cycle 320-351)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+3]);   // Pin P_2P[11] (cycle 352-383)
        CHECK_EQUAL(0x00001200, cycleData.Data[GXDomainIdx][*siteItr][dIndex+4]);   // Pin P_2P[12] (cycle 384-415)
        CHECK_EQUAL(0xC0000020, cycleData.Data[GXDomainIdx][*siteItr][dIndex+5]);   // Pin P_2P[13] (cycle 416-447)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+6]);   // Pin P_2P[14] (cycle 448-479)
        CHECK_EQUAL(0x08000041, cycleData.Data[GXDomainIdx][*siteItr][dIndex+7]);   // Pin P_2P[15] (cycle 480-511)
        dIndex += 8;
        for (int cIndex = 0; cIndex < 8; cIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + cIndex]);   // Pin P_2P[0] (cycles 0 - 255)
        dIndex += 8;

        CHECK_EQUAL(0x12084000, cycleData.Data[GXDomainIdx][*siteItr][dIndex]);     // Pin P_3P[8]  (cycle 256-287)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+1]);   // Pin P_3P[9]  (cycle 288-319)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+2]);   // Pin P_3P[10] (cycle 320-351)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+3]);   // Pin P_3P[11] (cycle 352-383)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+4]);   // Pin P_3P[12] (cycle 384-415)
        CHECK_EQUAL(0xC0000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+5]);   // Pin P_3P[13] (cycle 416-447)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+6]);   // Pin P_3P[14] (cycle 448-479)
        CHECK_EQUAL(0x08080850, cycleData.Data[GXDomainIdx][*siteItr][dIndex+7]);   // Pin P_3P[15] (cycle 480-511)
        dIndex += 8;
        for (int cIndex = 0; cIndex < 8; cIndex++)
            CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex + cIndex]);   // Pin P_2P[0] (cycles 0 - 255)
        dIndex += 8;

        CHECK_EQUAL(0x14080000, cycleData.Data[GXDomainIdx][*siteItr][dIndex]);     // Pin P_4P[8]  (cycle 256-287)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+1]);   // Pin P_4P[9]  (cycle 288-319)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+2]);   // Pin P_4P[10] (cycle 320-351)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+3]);   // Pin P_4P[11] (cycle 352-383)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+4]);   // Pin P_4P[12] (cycle 384-415)
        CHECK_EQUAL(0x40000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+5]);   // Pin P_4P[13] (cycle 416-447)
        CHECK_EQUAL(0x00000000, cycleData.Data[GXDomainIdx][*siteItr][dIndex+6]);   // Pin P_4P[14] (cycle 448-479)
        CHECK_EQUAL(0x00000052, cycleData.Data[GXDomainIdx][*siteItr][dIndex+7]);   // Pin P_4P[15] (cycle 480-511)
        
    } 
    
    
    DumpCaptureByPinNames(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    DumpCaptureAsTable(cycleData, logPins, DIGITAL_PACK_BY_PINS);
    if (RunTime.BreakpointActive("AfterBurstFail_DR16"))
        RunTime.Breakpoint("AfterBurstFail", StringS("After CaptureFailCycles(MixedBurstFailDR16) PackByCycle Dumping\n"));



    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2x_FailLogTestDR16Mixed)" << endl;

}

struct DLMtdSliceRec {
    int count;
    int offset;
    int srcLine;
};

struct DLMtdRec {
    int numSlices;
    DLMtdSliceRec sliceData[5];
};

struct DLPinFailRec {
    int numFails;
    const char* failStr;
};

struct DLRec {
    int count;
    int vecOffset;
    const char* srcFile;
    int srcLine;
    int scanReg;
    int scanBit;
    DLMtdRec mtdRec;
    DLPinFailRec pinFails;
};


struct DLRec mtdDrDLExpect[] = {
    { (13-1)*64+1, 12, "MTDPat4",   191, -1, -1, {2, {{(13-1)*64+1, 12, 191},   {13, 12, 191}}},  {1,   "..........F.........."} },  // [0]
    { (14-1)*64+1, 13, "MTDPat4",   192, -1, -1, {2, {{(14-1)*64+1, 13, 192},   {14, 13, 192}}},  {1,   "............F........"} },  // [1]
    { (15-1)*64+1, 14, "MTDPat4",   193, -1, -1, {1, {{(15-1)*64+1, 14, 193},   {15, 14, 193}}},  {1,  "..........F.........."} },  // [2]
    { (16-1)*64+1, 15, "MTDPat4",   194, -1, -1, {3, {{(16-1)*64+1, 15, 194},   {16, 15, 194}}},  {1,  "............F........"} },  // [3]
    { (18-1)*64+1, 17, "MTDPat4",   196, -1, -1, {3, {{(18-1)*64+1, 17, 196},   {18, 17, 196}}},  {1,  "..........F.........."} },  // [4]
    { (20-1)*64+1, 19, "MTDPat4",   198, -1, -1, {3, {{(20-1)*64+1, 19, 198},   {20, 19, 198}}},  {1,  "..............F......"} },  // [5]

};
 

struct DLRec mtdDrDLExpect2[] = {
    {(260-1)*16+1 , 3  , "MixedPatDR16_1_Fail",   17 , -1, -1, {2, {{260, 3  , 17 },{(260-1)*16+1, 3  , 17 }}},  {2,   "..........FF."} },  // [0] // fail 1 pins, Pin P_3P, Pin P_4P                         
    {(261-1)*16+1 , 4  , "MixedPatDR16_1_Fail",   18 , -1, -1, {2, {{261, 4  , 18 },{(261-1)*16+1, 4  , 18 }}},  {1,   ".........F..."} },  // [0] // fail 2 pins, Pin P_2P                                   
    {(262-1)*16+1 , 5  , "MixedPatDR16_1_Fail",   19 , -1, -1, {2, {{262, 5  , 19 },{(262-1)*16+1, 5  , 19 }}},  {2,   ".........F.F."} },  // [0] // fail 3 pins, Pin P_2P, Pin P_4P                         
    {(263-1)*16+1 , 6  , "MixedPatDR16_1_Fail",   20 , -1, -1, {2, {{263, 6  , 20 },{(263-1)*16+1, 6  , 20 }}},  {2,   ".........FF.."} },  // [0] // fail 4 pins, Pin P_2P, Pin P_3P                         
    {(268-1)*16+1 , 11 , "MixedPatDR16_1_Fail",   25 , -1, -1, {2, {{268, 11 , 25 },{(268-1)*16+1, 11 , 25 }}},  {1,   ".........F..."} },  // [0] // fail 5 pins, Pin P_2P                                   
    {(269-1)*16+1 , 12 , "MixedPatDR16_1_Fail",   26 , -1, -1, {2, {{269, 12 , 26 },{(269-1)*16+1, 12 , 26 }}},  {2,   "..........FF."} },  // [0] // fail 6 pins, Pin P_3P, Pin P_4P                         
    {(274-1)*16+1 , 17 , "MixedPatDR16_1_Fail",   31 , -1, -1, {2, {{274, 17 , 31 },{(274-1)*16+1, 17 , 31 }}},  {3,   "........FFF.."} },  // [0] // fail 7 pins, Pin P_1P, Pin P_2P, Pin P_3P               
    {(404-1)*16+1 , 19 , "MixedPatDR16_1_Fail",   33 , -1, -1, {2, {{404, 19 , 33 },{(404-1)*16+1, 19 , 33 }}},  {2,   "........FF..."} },  // [0] // fail 8 pins, Pin P_1P, Pin P_2P                         
    {(407-1)*16+1 , 22 , "MixedPatDR16_1_Fail",   36 , -1, -1, {2, {{407, 22 , 36 },{(407-1)*16+1, 22 , 36 }}},  {1,   ".........F..."} },  // [0] // fail 9 pins, Pin P_2P                                   
    {(411-1)*16+1 , 26 , "MixedPatDR16_1_Fail",   40 , -1, -1, {2, {{411, 26 , 40 },{(411-1)*16+1, 26 , 40 }}},  {1,   "........F...."} },  // [0] // fail 10 pins, Pin P_1P                                  
    {(417-1)*16+1 , 32 , "MixedPatDR16_1_Fail",   46 , -1, -1, {2, {{417, 32 , 46 },{(417-1)*16+1, 32 , 46 }}},  {3,   "........FFF.."} },  // [0] // fail 11 pins, Pin P_1P, Pin P_2P, Pin P_3P              
    {(418-1)*16+1 , 33 , "MixedPatDR16_1_Fail",   47 , -1, -1, {2, {{418, 33 , 47 },{(418-1)*16+1, 33 , 47 }}},  {4,   "........FFFF."} },  // [0] // fail 12 pins, Pin P_1P, Pin P_2P, Pin P_3P, Pin P_4P    
    {(443-1)*16+1 , 58 , "MixedPatDR16_1_Fail",   72 , -1, -1, {2, {{443, 58 , 72 },{(443-1)*16+1, 58 , 72 }}},  {2,   "........FF..."} },  // [0] // fail 13 pins, Pin P_1P, Pin P_2P                        
    {(485-1)*16+1 , 100, "MixedPatDR16_1_Fail",   114, -1, -1, {2, {{485, 100, 114},{(485-1)*16+1, 100, 114}}},  {3,   "........FFF.."} },  // [0] // fail 14 pins, Pin P_1P, Pin P_2P, Pin P_3P              
    {(493-1)*16+1 , 108, "MixedPatDR16_1_Fail",   122, -1, -1, {2, {{493, 108, 122},{(493-1)*16+1, 108, 122}}},  {2,   "........F.F.."} },  // [0] // fail 15 pins, Pin P_1P, Pin P_3P                        
    {(501-1)*16+1 , 116, "MixedPatDR16_1_Fail",   130, -1, -1, {2, {{501, 116, 130},{(501-1)*16+1, 116, 130}}},  {1,   "..........F.."} },  // [0] // fail 16 pins, Pin P_3P                                  
    {(506-1)*16+1 , 121, "MixedPatDR16_1_Fail",   135, -1, -1, {2, {{506, 121, 135},{(506-1)*16+1, 121, 135}}},  {3,   ".........FFF."} },  // [0] // fail 17 pins, Pin P_2P, Pin P_3P, Pin P_4P              
    {(508-1)*16+1 , 123, "MixedPatDR16_1_Fail",   137, -1, -1, {2, {{508, 123, 137},{(508-1)*16+1, 123, 137}}},  {2,   "..........FF."} },  // [0] // fail 18 pins, Pin P_3P, Pin P_4P                        
    {(511-1)*16+1 , 126, "MixedPatDR16_1_Fail",   140, -1, -1, {2, {{511, 126, 140},{(511-1)*16+1, 126, 140}}},  {1,   "...........F."} },  // [0] // fail 19 pins, Pin P_4                                   
    {(512-1)*16+1 , 127, "MixedPatDR16_1_Fail",   141, -1, -1, {2, {{512, 127, 141},{(512-1)*16+1, 127, 141}}},  {2,   "........FF..."} },  // [0] // fail 20 pins, Pin P_1P, Pin P_2P                        
};                                                                                                                 
                                                                                                                   


TEST(HSI2x_DatalogTestMTD)
{
    OpVar op_var = OpVar::Find("En_DatalogTestMTD");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2x_DatalogTestMTD Test" << endl;
        return;
    }

    enableFailDump = false;

    cout << endl << "Start of TEST(HSI2x_DatalogTestMTD)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital1", "ACMask", "LevelsMask", "MTDPatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ActualCycleCount;
    const int maxFails = 10;

    int HSIDomainIdx = 0;
    int GXDomainIdx = 1;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Datalog test for Passing MTD pattern" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst1";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    // there should be 1 passing datalog record
    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 1);
    if (numPatInfoRecs != 1)
        cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 1." << endl;


    // check that datalog pattern results contain one pass record
    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DumpPatternInfo(patternInfo);

    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == "MTDBurst1");
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
    int numSlices = patternInfo.DataRatio.GetSize();
    CHECK_EQUAL(2, numSlices);
    int numMTDRecs = patternInfo.MTDCount.GetSize();
    CHECK_EQUAL(1, numMTDRecs);
    numMTDRecs = patternInfo.MTDVecOffset.GetSize();
    CHECK_EQUAL(1, numMTDRecs);
    numMTDRecs = patternInfo.MTDSourceLine.GetSize();
    CHECK_EQUAL(1, numMTDRecs);
    

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK(patternInfo.Result[*siteItr] == TM_PASS);
        CHECK(patternInfo.NumRecords[*siteItr] == 1);
        if (patternInfo.NumRecords[*siteItr] != 1) {
            cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                 << patternInfo.NumRecords[*siteItr];
            cout << ".  Expected = 1." << endl;
        } else {
            
            cout << "cycle count (site " << (int) *siteItr << ") = "
                 << patternInfo.Count[*siteItr] << endl;
            

            CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
            CHECK_EQUAL(64, patternInfo.DataRatio[0]);
            CHECK_EQUAL(1, patternInfo.DataRatio[1]);

            CHECK_EQUAL(256, patternInfo.MTDCount[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(16384, patternInfo.MTDCount[0][*siteItr][HSIDomainIdx]);

            CHECK_EQUAL(15, patternInfo.MTDVecOffset[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(15, patternInfo.MTDVecOffset[0][*siteItr][HSIDomainIdx]);

            CHECK_EQUAL(147, patternInfo.MTDSourceLine[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(119, patternInfo.MTDSourceLine[0][*siteItr][HSIDomainIdx]);
            CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
            CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
        }
    }
    

    // check that datalog pin results contain one pass record
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    CHECK(patternPinInfo.Pins != UTL_VOID);
    DumpPatternPinInfo(patternPinInfo);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
        if (patternPinInfo.NumRecords[*siteItr] != 1) {
            cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                 << patternPinInfo.NumRecords[*siteItr];
            cout << ".  Expected = 1." << endl;
        } else {
            CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
        }
        CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][0] , ".....................");
    }




    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterDatallogMTDPass")) {
        StringS eventStr = RunTime.BreakpointActive("AfterDatallogMTDPass")?"AfterDatallogMTDPass":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterDatallogMTDPass Expect Pass\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << " Performing Datalog test for Failing MTD pattern" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);


    // there should be 5 fall datalog records
    numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 6);
    if (numPatInfoRecs != 6)
        cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;


    // check that datalog pattern results contain 5 fail records
    patternInfo = DIGITAL.GetPatternInfo();
    DumpPatternInfo(patternInfo);
    patternPinInfo = DIGITAL.GetPatternPinInfo();
    DumpPatternPinInfo(patternPinInfo);

    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == "MTDBurst4");
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        for (int recIndex = 0; recIndex < 4; recIndex++) {
            CHECK(patternInfo.PatternObject[*siteItr][recIndex] != UTL_VOID);
            
            CHECK_EQUAL(mtdDrDLExpect[recIndex].count, patternInfo.Count[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect[recIndex].vecOffset, patternInfo.VecOffset[*siteItr][recIndex]);
            std::string expectFile(mtdDrDLExpect[recIndex].srcFile);
            const char* actualFile  = (const char*)patternInfo.SourceFile[*siteItr][recIndex];
            CHECK_EQUAL(strcmp(expectFile.c_str(), actualFile), 0);
            //            CHECK_EQUAL(mtdDrDLExpect[recIndex].srcLine, patternInfo.SourceLine[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect[recIndex].scanReg, patternInfo.ScanRegister[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect[recIndex].scanBit, patternInfo.ScanBit[*siteItr][recIndex]);
            
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[GXDomainIdx].count, patternInfo.MTDCount[recIndex][*siteItr][GXDomainIdx]);   
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[HSIDomainIdx].count, patternInfo.MTDCount[recIndex][*siteItr][HSIDomainIdx]);   
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[GXDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][GXDomainIdx]);    
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[HSIDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][HSIDomainIdx]);
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[GXDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][GXDomainIdx]);    
            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[HSIDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][HSIDomainIdx]);
            //            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[GXDomainIdx].srcLine, patternInfo.MTDSourceLine[recIndex][*siteItr][GXDomainIdx]);    
            //            CHECK_EQUAL(mtdDrDLExpect[recIndex].mtdRec.sliceData[HSIDomainIdx].srcLine, patternInfo.MTDSourceLine[recIndex][*siteItr][HSIDomainIdx]);
            
            CHECK_EQUAL(mtdDrDLExpect[recIndex].pinFails.numFails, patternPinInfo.FailingPinsCount[*siteItr][recIndex]);
            std::string expectFails(mtdDrDLExpect[recIndex].pinFails.failStr);
            std::string actualFails((const char*)patternPinInfo.DatalogChar[*siteItr][recIndex]);
            CHECK_EQUAL(expectFails.c_str(), actualFails.c_str());
        }
    }



    enableFailDump = false;

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterDatallogMTDFail")) {
        StringS eventStr = RunTime.BreakpointActive("AfterDatallogMTDFail")?"AfterDatallogMTDFail":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterDatallogMTDFail Expect Fail\n"));
    }


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2x_DatalogTestMTD)" << endl;

}


TEST(HSI2x_DatalogTestDR16Mixed)
{

    OpVar op_var = OpVar::Find("En_DatalogTestDR16Mixed");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2x_DatalogTestDR16Mixed Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(HSI2x_DatalogTestDR16Mixed)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigital_DR16_1", "ACMask", "LevelsMask", "MixedPatSetupDR16_1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    PinML logPinsHS("SerDesHSTxPosPins"); // HSI2x pins
    PinML logPinsLS("SerDesHSTxPosPins+GXHSPosPins+P_TRIG");     // GX Pins

    ArrayOfPinML logPins(2, logPinsHS);
    PinML logPinsAll = logPinsHS+logPinsLS;
    int GXDomainIdx = 0;
    int HSIDomainIdx = 1;


    logPins[HSIDomainIdx] = logPinsHS;
    logPins[GXDomainIdx] = logPinsLS;

    DigitalPackedFailsStructArray cycleData;
    TMResultM resultM;

    int startCycle = 1;
    int maxCycles = 1536;
    int numCycles = 1536;   ;
    const int maxFails = 60;
    BoolS EnableDatalog = true;

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Datalog test for Passing Mixed pattern" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurstDR16_1";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    // there should be 1 passing datalog record
    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    CHECK(numPatInfoRecs == 1);
    if (numPatInfoRecs != 1)
        cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = 10." << endl;


    // check that datalog pattern results contain one pass record
    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    DumpPatternInfo(patternInfo);

    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == "MixedBurstDR16_1");
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK(patternInfo.Result[*siteItr] == TM_PASS);
        CHECK(patternInfo.NumRecords[*siteItr] == 1);
        if (patternInfo.NumRecords[*siteItr] != 1) {
            cout << "patternInfo.NumRecords[" << *siteItr << "] = "
                 << patternInfo.NumRecords[*siteItr];
            cout << ".  Expected = 1." << endl;
        } else {
            
            cout << "cycle count (site " << (int) *siteItr << ") = "
                 << patternInfo.Count[*siteItr] << endl;
            

            CHECK(patternInfo.PatternObject[*siteItr][0] != UTL_VOID);
            CHECK_EQUAL(1, patternInfo.DataRatio[0]);
            CHECK_EQUAL(16, patternInfo.DataRatio[1]);

            CHECK_EQUAL(256, patternInfo.MTDCount[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(4096, patternInfo.MTDCount[0][*siteItr][HSIDomainIdx]);

            CHECK_EQUAL(127, patternInfo.MTDVecOffset[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(127, patternInfo.MTDVecOffset[0][*siteItr][HSIDomainIdx]);

            CHECK_EQUAL(141, patternInfo.MTDSourceLine[0][*siteItr][GXDomainIdx]);
            CHECK_EQUAL(141, patternInfo.MTDSourceLine[0][*siteItr][HSIDomainIdx]);
            CHECK_EQUAL(-1, patternInfo.ScanRegister[*siteItr][0]);
            CHECK_EQUAL(-1, patternInfo.ScanBit[*siteItr][0]);
        }
    }
    


    // check that datalog pin results contain one pass record
    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    CHECK(patternPinInfo.Pins != UTL_VOID);
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        CHECK(patternPinInfo.NumRecords[*siteItr] == 1);
        if (patternPinInfo.NumRecords[*siteItr] != 1) {
            cout << "patternPinInfo.NumRecords[" << *siteItr << "] = "
                 << patternPinInfo.NumRecords[*siteItr];
            cout << ".  Expected = 1." << endl;
        } else {
            CHECK(patternPinInfo.FailingPinsCount[*siteItr][0] == 0);
        }
        CHECK_EQUAL(patternPinInfo.DatalogChar[*siteItr][0] , ".............");
    }


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterDatallogMixedPass")) {
        StringS eventStr = RunTime.BreakpointActive("AfterDatallogMixedPass")?"AfterDatallogMixedPass":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterDatallogMixedPass Expect Pass\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << " Performing Datalog test for Failing Mixed pattern" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MixedBurstDR16";
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);

    int expectedRecs = 15;

    // there should be at least 15 fall datalog records
    numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    if (numPatInfoRecs == 20) {
        // this is OK if running on Dxv system
    }
    else {
        CHECK(numPatInfoRecs == expectedRecs);
        if (numPatInfoRecs != expectedRecs)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << expectedRecs << endl;
    }


    // check that datalog pattern results contain 20 fail records
    patternInfo = DIGITAL.GetPatternInfo();
    DumpPatternInfo(patternInfo);
    patternPinInfo = DIGITAL.GetPatternPinInfo();
    DumpPatternPinInfo(patternPinInfo);

    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == "MixedBurstDR16");
    CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
        
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {

        for (int recIndex = 0; recIndex < expectedRecs; recIndex++) {
            CHECK(patternInfo.PatternObject[*siteItr][recIndex] != UTL_VOID);
            
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].count, patternInfo.Count[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].vecOffset, patternInfo.VecOffset[*siteItr][recIndex]);
            std::string expectFile(mtdDrDLExpect2[recIndex].srcFile);
            const char* actualFile  = (const char*)patternInfo.SourceFile[*siteItr][recIndex];
            CHECK_EQUAL(strcmp(expectFile.c_str(), actualFile), 0);
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].srcLine, patternInfo.SourceLine[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].scanReg, patternInfo.ScanRegister[*siteItr][recIndex]);
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].scanBit, patternInfo.ScanBit[*siteItr][recIndex]);
            
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[GXDomainIdx].count, patternInfo.MTDCount[recIndex][*siteItr][GXDomainIdx]);   
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[HSIDomainIdx].count, patternInfo.MTDCount[recIndex][*siteItr][HSIDomainIdx]);   
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[GXDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][GXDomainIdx]);    
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[HSIDomainIdx].offset, patternInfo.MTDVecOffset[recIndex][*siteItr][HSIDomainIdx]);
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[GXDomainIdx].srcLine, patternInfo.MTDSourceLine[recIndex][*siteItr][GXDomainIdx]);    
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].mtdRec.sliceData[HSIDomainIdx].srcLine, patternInfo.MTDSourceLine[recIndex][*siteItr][HSIDomainIdx]);
            
            CHECK_EQUAL(mtdDrDLExpect2[recIndex].pinFails.numFails, patternPinInfo.FailingPinsCount[*siteItr][recIndex]);
            std::string expectFails(mtdDrDLExpect2[recIndex].pinFails.failStr);
            std::string actualFails((const char*)patternPinInfo.DatalogChar[*siteItr][recIndex]);
            CHECK_EQUAL(expectFails.c_str(), actualFails.c_str());
        }
    }



    enableFailDump = false;


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterDatallogMixedFail")) {
        StringS eventStr = RunTime.BreakpointActive("AfterDatallogMixedFail")?"AfterDatallogMixedFail":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterDatallogMixedFail Expect Fail\n"));
    }

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
   cout << "End of TEST(HSI2x_DatalogTestDR16Mixed)" << endl;

}

TEST (HSI2xKeepAliveTest)
{
    OpVar op_var = OpVar::Find("En_HSIKeepAliveTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2xHSIKeepAliveTest" << endl;
        return;
    }

    bool verbose = false;
    OpVar op_varVerbose = OpVar::Find("VerboseMode");
    if (op_varVerbose.Valid() && (op_varVerbose.GetContent().GetBoolValue() == true)) {
        verbose = true;
    }



    cout << endl << "Start of TEST(HSI2xKeepAliveTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_HSI2xDigital1", "ACMask", "LevelsMask", "HSIPatSetup1", "Levels_KAP");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return; 
    PinML serDesPins("SerDesTxPins");
    PinML serDesPosPins("SerDesTxPosPins");
    PinML serDesNegPins("SerDesTxPins-SerDesTxPosPins");
    PinML lsPins("LSPins");
       
    DIGITAL.Connect(lsPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(lsPins, DIGITAL_DRV_MODE_LOW);
    
    SERDES.Connect( serDesPins, SERDES_DCL_DC_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_ON);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    TMResultM resultM;

    BoolS EnableDatalog = true;
    DigitalPatternStatusM status;
    const int maxFails = 30;
    Pattern kap;
    IntS testNum(90000);
    FloatM minLevel = 400_mV;
    FloatM midLevel_1 = 550_mV;
    FloatM midLevel_2 = 650_mV;
    FloatM maxLevel = 800_mV;
                      

    ActiveBurst = "HSIBurst1";

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(HSIBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS, resultM);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesPosPins, minLevel, midLevel_1, testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesNegPins, midLevel_2, maxLevel, ++testNum));
                                                                   
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(HSIBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(HSIBurst1) with KeepAlive pattern HSIKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("HSIKapMin"));

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    CHECK_EQUAL(TM_PASS, resultM);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                     : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                           : "TM_NOTEST")))
                 << ".  Expected = TM_PASS" << endl;
        }
    }
    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "HSIKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1P", minLevel, midLevel_1, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1N", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3P", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3N", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5P", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5N", minLevel, midLevel_1, ++testNum));
                                                           
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(HSIBurst1) with KeepAlive pattern HSIKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(HSIBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK_EQUAL(TM_PASS, resultM); // for a HSI only pattern the status will always be TM_PASS

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesPosPins, minLevel, midLevel_1, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesNegPins, midLevel_2, maxLevel, ++testNum));
                                                                   
	
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(HSIBurst1) with no active KeepAlive\n"));
    }


    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(HSIBurst1) with KeepAlive pattern HSIKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;


    DIGITAL.SetActiveKeepAlivePattern(Pattern("HSIKapMin"));

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK_EQUAL(TM_PASS, resultM); // for a HSI only pattern the status will always be TM_PASS

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "HSIKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1P", minLevel, midLevel_1, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1N", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3P", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3N", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5P", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5N", minLevel, midLevel_1, ++testNum));
                                                           
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(HSIBurst1) with KeepAlive pattern HSIKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(HSIBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  


    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS, resultM);
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesPosPins, minLevel, midLevel_1, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels(serDesNegPins, midLevel_2, maxLevel, ++testNum));
                                                                   
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(HSIBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(HSIBurst1) with KeepAlive pattern HSIKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("HSIKapMin"));

    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS, resultM);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "HSIKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE
    
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1P", minLevel, midLevel_1, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_1N", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3P", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_3N", midLevel_1, midLevel_2, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5P", midLevel_2, maxLevel, ++testNum));
    CHECK_EQUAL(TM_PASS, CheckHSIlevels("TX_5N", minLevel, midLevel_1, ++testNum));
                                                           
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(HSIBurst1) with KeepAlive pattern HSIKapMin\n"));
    }

    struct PinData {
        PinM HsiPin;
        PinM GXPin;
    };

    struct KATestStruct {
    public:
        bool increasing;
        std::vector<PinData> Pins;
    };

 
    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing PPMU voltage check on HSI KeepAlive pattern"   << endl;
    cout << "--------------------------------------------------------------"   << endl;
    
    KATestStruct KATestData = { true, { {"TX_1P", "P_1P"}, {"TX_2P", "P_2P"}, {"TX_3P", "P_3P"}, {"TX_4P", "P_4P"} , {"TX_5P", "P_5P"}}};


    FloatM value(-1.0);
    FloatM zeroLevel(-1.0);

    // verify the voltage measured on each in is increasing (each in increases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinData>::iterator itr= KATestData.Pins.begin(); itr != KATestData.Pins.end(); ++itr) {
        PinData  pins(*itr);
        FloatM vih = DIGITAL.GetVih(pins.GXPin);
        
        
        VI.Connect(pins.HsiPin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pins.HsiPin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pins.HsiPin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Min loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV > value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Min loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Min loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV < value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Min loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
        }
        else
            zeroLevel = resultV;
        value = resultV;
        
        VI.Disconnect(pins.HsiPin);
    }
    

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  
    
 
    // run the pattern without KeepAlive, verify no pattern is running after the StartPattern
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE,status);


    // measure the pins values they shoud all be approximately the same with driving 0
    value = -1.0;
    PinM serdesPin("TX_1P");
    FloatM vswing = SERDES.GetVswing(serdesPin);
    FloatM tolerance = vswing* 0.125; 
    FloatM loLimit = 0; // zeroLevel - tolerance;
    FloatM hiLimit = zeroLevel + tolerance;
    
    for(std::vector<PinData>::iterator itr= KATestData.Pins.begin(); itr != KATestData.Pins.end(); ++itr) {
        PinData pins(*itr);
        FloatM vih = DIGITAL.GetVih(pins.GXPin);
        
        
        VI.Connect(pins.HsiPin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pins.HsiPin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pins.HsiPin, resultV, expValue);

        if (resultV < loLimit || resultV > hiLimit) {
            cout << "Measure NoKap loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " , loLimit = " <<  loLimit << ", hiLimit = " << hiLimit << endl;
            IntS MinorId (300);
            resultM = DLOG.Value (pins.HsiPin, resultV, loLimit, hiLimit, UTL_VOID, "No Kap Pat VI Meas", UTL_VOID, UTL_VOID, MinorId);
            CHECK_EQUAL(TM_PASS,resultM);
        }
        else {
            if (verbose) {
                cout << "PASS, Measure NoKap loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " , loLimit = " <<  loLimit << ", hiLimit = " << hiLimit << endl;
            }
        }

        VI.Disconnect(pins.HsiPin);
    }

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  


    // run with HSIKapMax pattern, verify decreasing voltages on each pin


    DIGITAL.SetActiveKeepAlivePattern(Pattern("HSIKapMax"));
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS, resultM);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "HSIKapMax");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK_EQUAL(DIGITAL_PATTERN_IDLE, status);  // for a HSI only pattern the status will always be IDLE

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(HSIBurst1) with KeepAlive pattern HSIKapMax\n"));
    }

    KATestData = { false, { {"TX_1P", "P_1P"}, {"TX_2P", "P_2P"}, {"TX_3P", "P_3P"}, {"TX_4P", "P_4P"} , {"TX_5P", "P_5P"}}};
    value = -1.0;

    // verify the voltage measured on each in is decreasing (each in decreases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinData>::iterator itr= KATestData.Pins.begin(); itr != KATestData.Pins.end(); ++itr) {
        PinData pins(*itr);
        FloatM vih = DIGITAL.GetVih(pins.GXPin);
        
        
        VI.Connect(pins.HsiPin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pins.HsiPin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pins.HsiPin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Max loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV > value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Max loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Max loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV < value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Max loop, pin " << pins.HsiPin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
        }
        value = resultV;
        
        VI.Disconnect(pins.HsiPin);
    }
    

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK_EQUAL(TM_PASS,resultM);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(HSI2xKeepAliveTest)" << endl;

}
 


TEST (HSI2xMTDKeepAliveTest)
{
    if (DPinInstalled == true) return;

    OpVar op_var = OpVar::Find("En_MTDKeepAliveTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2xMTDKeepAliveTest" << endl;
        return;
    }

    bool verbose = false;
    OpVar op_varVerbose = OpVar::Find("VerboseMode");
    if (op_varVerbose.Valid() && (op_varVerbose.GetContent().GetBoolValue() == true)) {
        verbose = true;
    }


    cout << endl << "Start of TEST(HSI2xMTDKeepAliveTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigitalKap", "ACMask", "LevelsMask", "MTDPatSetupKap", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    TMResultM resultM;

    BoolS EnableDatalog = true;
    DigitalPatternStatusM status;
    const int maxFails = 30;
    Pattern kap;


    ActiveBurst = "MTDBurstKap";

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(MTDBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(MTDBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(MTDBurst1) with KeepAlive pattern MTDKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("MTDKapMin"));

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                     : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                           : "TM_NOTEST")))
                 << ".  Expected = TM_PASS" << endl;
        }
    }
    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MTDKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(MTDBurst1) with KeepAlive pattern MTDKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(MTDBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

	
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(MTDBurst1) with no active KeepAlive\n"));
    }


    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(MTDBurst1) with KeepAlive pattern MTDKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;


    DIGITAL.SetActiveKeepAlivePattern(Pattern("MTDKapMin"));

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MTDKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(MTDBurst1) with KeepAlive pattern MTDKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(MTDBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  


    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MTDBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(MTDBurst1) with KeepAlive pattern MTDKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("MTDKapMin"));

    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_KAP,status);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MTDKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MTDBurst1) with KeepAlive pattern MTDKapMin\n"));
    }


    struct KATestStruct {
    public:
        bool increasing;
        std::vector<PinM> Pin;
    };

 
    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing PPMU voltage check on MTD KeepAlive pattern"   << endl;
    cout << "--------------------------------------------------------------"   << endl;
    
    KATestStruct KATestData = { true, { "P_1P", "P_2P", "P_3P", "P_4P", "P_5P"}};

    FloatM value(-1.0);
    FloatM zeroLevel(-1.0);

    // verify the voltage measured on each in is increasing (each in increases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV > value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV < value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
        }
        else
            zeroLevel = resultV;
        value = resultV;
        
        VI.Disconnect(pin);
    }
    

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  
    
 
    // run the pattern without KeepAlive, verify no pattern is running after the StartPattern
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    // measure the pins values they shoud all be approximately the same with driving 0
    value = -1.0;
    PinM serdesPin("TX_1P");
    FloatM vswing = SERDES.GetVswing(serdesPin);
    FloatM tolerance = vswing* 0.125; 
    FloatM loLimit = 0; // zeroLevel - tolerance;
    FloatM hiLimit = zeroLevel + tolerance;
    
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);

        if (resultV < loLimit || resultV > hiLimit) {
            cout << "Measure NoKap loop, pin " << pin << " ,mesured value = " << resultV << " , loLimit = " <<  loLimit << ", hiLimit = " << hiLimit << endl;
            IntS MinorId (300);
            resultM = DLOG.Value (pin, resultV, loLimit, hiLimit, UTL_VOID, "No Kap Pat VI Meas", UTL_VOID, UTL_VOID, MinorId);
            CHECK(resultM == TM_PASS);
        }
        else {
            if (verbose)
                cout << "PASS, Measure NoKap loop, pin " << pin << " ,mesured value = " << resultV << " , loLimit = " <<  loLimit << ", hiLimit = " << hiLimit << endl;
        }

        VI.Disconnect(pin);
    }

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  


    // run with MTDKapMax pattern, verify decreasing voltages on each pin


    DIGITAL.SetActiveKeepAlivePattern(Pattern("MTDKapMax"));
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_KAP,status);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MTDKapMax");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MTDBurst1) with KeepAlive pattern MTDKapMax\n"));
    }

    KATestData = { false, { "P_1P", "P_2P", "P_3P", "P_4P", "P_5P"}};
    value = -1.0;

    // verify the voltage measured on each in is decreasing (each in decreases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV > value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                    CHECK(resultV < value);
                }
                else {
                    if (verbose)
                        cout << "PASS, Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << endl;
                }
            }
        }
        value = resultV;
        
        VI.Disconnect(pin);
    }
    

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(HSI2xMTDKeepAliveTest)" << endl;

}   


TEST (HSI2xMixedKeepAliveTest)
{
    if (DPinInstalled == true) return;

    OpVar op_var = OpVar::Find("En_MixedKeepAliveTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2xMixedKeepAliveTest" << endl;
        return;
    }

    cout << endl << "Start of TEST(HSI2xMixedKeepAliveTest)" << endl;

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigitalKap", "ACMask", "LevelsMask", "MixedPatSetupKap", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
        return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);

    TMResultM resultM;

    BoolS EnableDatalog = true;
    DigitalPatternStatusM status;
    Pattern kap;
    const int maxFails = 30;


    ActiveBurst = "MixedKapBurst1";

    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(MixedBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();
    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(MixedBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing TestPattern(MixedBurst1) with KeepAlive pattern MixedKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("MixedKapMin"));

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    CHECK(resultM == TM_PASS);
    if (resultM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = "
                 << ((resultM[*siteItr] == TM_PASS) ? "TM_PASS"
                     : ((resultM[*siteItr] == TM_FAIL) ? "TM_FAIL"
                        : ((resultM[*siteItr] == TM_FAIL) ? "TM_TIMEOUT"
                           : "TM_NOTEST")))
                 << ".  Expected = TM_PASS" << endl;
        }
    }
    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MixedKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After TestPattern(MixedBurst1) with KeepAlive pattern MixedKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(MixedBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;
    
    DIGITAL.ClearActiveKeepAlivePattern();

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(MixedBurst1) with no active KeepAlive\n"));
    }


    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing ExecutePattern(MixedBurst1) with KeepAlive pattern MixedKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;


    DIGITAL.SetActiveKeepAlivePattern(Pattern("MixedKapMin"));

    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MixedKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After ExecutePattern(MixedBurst1) with KeepAlive pattern MixedKapMin\n"));
    }



    cout << "------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(MixedBurst1) with no active KeepAlive pattern" << endl;
    cout << "------------------------------------------------------------" << endl;

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  

    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MixedBurst1) with no active KeepAlive\n"));
    }

    cout << "---------------------------------------------------------------------" << endl;
    cout << "  Performing StartPattern(MixedBurst1) with KeepAlive pattern MixedKapMin " << endl;
    cout << "---------------------------------------------------------------------" << endl;

    DIGITAL.SetActiveKeepAlivePattern(Pattern("MixedKapMin"));

    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_KAP,status);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MixedKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MixedBurst1) with KeepAlive pattern MixedKapMin\n"));
    }


    struct KATestStruct {
    public:
        bool increasing;
        std::vector<PinM> Pin;
    };

 
    cout << "--------------------------------------------------------------"   << endl;
    cout << "  Performing PPMU voltage check on KeepAlive pattern"   << endl;
    cout << "--------------------------------------------------------------"   << endl;
    
    KATestStruct KATestData = { true, { "P_1P", "P_2P", "P_3P", "P_4P", "P_5P"}};

    FloatM value(-1.0);
    FloatM zeroLevel(-1.0);

    // verify the voltage measured on each in is increasing (each in increases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value <<  ", expect increasing values" << endl;
                    CHECK(resultV > value);
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << ", expect decreasing values"<< endl;
                    CHECK(resultV < value);
                }
            }
        }
        else
            zeroLevel = resultV;
        value = resultV;
        
        VI.Disconnect(pin);
    }
    

    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  
    
 
    // run the pattern without KeepAlive, verify no pattern is running after the StartPattern
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    // measure the pins values they shoud all be approximately the same with driving 0
    value = -1.0;
    PinM serdesPin("TX_1P");
    FloatM vswing = SERDES.GetVswing(serdesPin);
    FloatM tolerance = vswing* 0.125; 
    FloatM loLimit = 0;
    FloatM hiLimit = zeroLevel + tolerance;
    
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);
        if (resultV < loLimit || resultV > hiLimit) {
            cout << "Measure NoKap loop, pin " << pin << " ,mesured value = " << resultV << " , loLimit = " <<  loLimit << ", hiLimit = " << hiLimit << endl;
            IntS MinorId (300);
            resultM = DLOG.Value (pin, resultV, loLimit, hiLimit, UTL_VOID, "No Kap Pat VI Meas", UTL_VOID, UTL_VOID, MinorId);
            CHECK(resultM == TM_PASS);
        }

        VI.Disconnect(pin);
    }


    
    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();  


    // run with MixedKapMax pattern, verify decreasing voltages on each pin

    DIGITAL.SetActiveKeepAlivePattern(Pattern("MixedKapMax"));
    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_KAP,status);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MixedKapMax");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterBurstKAP")) {
        StringS eventStr = RunTime.BreakpointActive("AfterBurstKAP")?"AfterBurstKAP":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("After StartPattern(MixedBurst1) with KeepAlive pattern MixedKapMax\n"));
    }

    value = -1.0;
    KATestData = { false, { "P_1P", "P_2P", "P_3P", "P_4P", "P_5P"}};
    

    // verify the voltage measured on each in is dereasing (each in decreases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);
        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value <<  ", expect increasing values" << endl;
                    CHECK(resultV > value);
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Max loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value <<  ", expect decreasing values" << endl;
                    CHECK(resultV < value);
                }
            }
        }
        value = resultV;
        
        VI.Disconnect(pin);
    }

    DIGITAL.AbortPattern();  



    // switch from MexedKapMin to MixedKapMin


    DIGITAL.SetActiveKeepAlivePattern(Pattern("MixedKapMin"));

    DIGITAL.StartPattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_RUNNING);
    CHECK_EQUAL(DIGITAL_PATTERN_KAP,status);

    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    kap = DIGITAL.GetActiveKeepAlivePattern();
    CHECK(kap.GetName() == "MixedKapMin");
    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_KAP);
    CHECK(status == DIGITAL_PATTERN_KAP);

    if (RunTime.BreakpointActive("AfterBurstKAP"))
        RunTime.Breakpoint("AfterBurstKAP", StringS("After StartPattern(MixedBurst1) with KeepAlive pattern MixedKapMin\n"));


    KATestData = { true, { "P_1P", "P_2P", "P_3P", "P_4P", "P_5P"}};
    value = -1.0;

    // verify the voltage measured on each in is increasing (each in increases the dutycycle of 1 values in the KeepAlive pattern)
    for(std::vector<PinM>::iterator itr= KATestData.Pin.begin(); itr != KATestData.Pin.end(); ++itr) {
        PinM pin(*itr);
        FloatM vih = DIGITAL.GetVih(pin);
        
        
        VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
        
        unsigned int numSamples = 1000;
        VI.StartMeasure(pin, VI_MEASURE_V, VI_MEASURE_AVERAGE, vih + 1, numSamples, 0.0);
        
        FloatM resultV;
        FloatM expValue;
        VI.ReadMeasureAverage(pin, resultV, expValue);

        if (value != -1.0) {
            if (KATestData.increasing) {
                if (resultV <= value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value <<  ", expect increasing values" << endl;
                    CHECK(resultV > value);
                }
            }
            else {
                if (resultV > value) {
                    cout << "Measure Min loop, pin " << pin << " ,mesured value = " << resultV << " ,previous Value = " << value << ", expect decreasing values"<< endl;
                    CHECK(resultV < value);
                }
            }
        }
        else
            zeroLevel = resultV;
        value = resultV;
        
        VI.Disconnect(pin);
    }
    

    // turn off KAP
    
    DIGITAL.ClearActiveKeepAlivePattern();
    DIGITAL.AbortPattern();

    resultM = DIGITAL.TestPattern(ActiveBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);



    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
 
    cout << "Start of TEST(HSI2xMixedKeepAliveTest)" << endl;

}

void ModifyCompareMode(int row, EVO_PatSetup* patSetup, bool maskStrobes)
{
    EVM_PinModesRow* pinModeRow = patSetup->GetPinModesRow (row);
    if (pinModeRow != NULL) {
        if (maskStrobes)
            pinModeRow->SetCompare("Cmp:Mask");
        else
            pinModeRow->SetCompare("Cmp:Pattern");
    }
}

void ModifyDriveMode(int row, EVO_PatSetup* patSetup, int mode)
{
    EVM_PinModesRow* pinModeRow = patSetup->GetPinModesRow (row);
    if (pinModeRow != NULL) {
        switch (mode){
        case 0:
            pinModeRow->SetDrive("Drv:DriveOn");
            break;
        case 1:
            pinModeRow->SetDrive("Drv:DriveLow");
            break;
        case 2:
            pinModeRow->SetDrive("Drv:DriveHigh");
            break;
        default:
            pinModeRow->SetDrive("Drv:DriveOn");
            break;
        }
    }
}

TEST(PHX_HSI2X_PinModes)
{
    OpVar op_var = OpVar::Find("En_PinModes");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping PinModes Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(PHX_HSI2X_PinModes)" << endl;
    PinML serDesPins("SerDesTxPins");
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MixedDigital2", "ACMask", "LevelsMask", "MTDPatSetup2", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return;
       
    EVO_PatSetup* symb = (EVO_PatSetup*)TR_FindSymbol("MTDPatSetup2");
       
    PinML lsPins("LSPins+P_TRIG");
    PinML pPins ("P_1P + P_2P + P_3P + P_4P + P_5P");
    PinML nPins ("P_1N + P_2N + P_3N + P_4N + P_5N");
    
    PinML sergroup1("TX_1P+TX_2P+TX_1N+TX_2N");
    PinML sergroup2("TX_3P+TX_3N");
    PinML sergroup3("TX_4P+TX_5P+TX_4N+TX_5N");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);

    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 1024;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing PinModes Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstPM";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);

    // PinModes are initial set to HIGH
    cout << "Check initial PinModes - P1+PD:Low, P3:On, P4+P5:High" << endl;
    CHECK (CheckFailCounter ("P_1P","", 11)  == true);
    CHECK (CheckFailCounter ("P_2P","", 8)  == true);
    CHECK (CheckFailCounter ("P_3P","", 15)  == true);
    CHECK (CheckFailCounter ("P_4P","", 10)  == true);
    CHECK (CheckFailCounter ("P_5P","", 8)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterPinModes")) {
        StringS eventStr = RunTime.BreakpointActive("AfterPinModes")?"AfterPinModes":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterPinModes Expect Fail\n"));
    }
    
    //change modes with serdes.setdrivemode
    SerdesDrvModeM1D drvPat(10, SERDES_DRV_MODE_PAT);
    SERDES.SetDriveMode(serDesPins, drvPat);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    cout << "Check after SERDES.SetDriveMode(Pat) on all pins" << endl;
    CHECK (CheckFailCounter ("P_1P","", 13)  == true);
    CHECK (CheckFailCounter ("P_2P","", 16)  == true);
    CHECK (CheckFailCounter ("P_3P","", 15)   == true);
    CHECK (CheckFailCounter ("P_4P","", 14)  == true);
    CHECK (CheckFailCounter ("P_5P","", 16)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterPinModes")) {
        StringS eventStr = RunTime.BreakpointActive("AfterPinModes")?"AfterPinModes":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterPinModes Expect Fail\n"));
    }
    
    //change modes with dig.setcomparemode
    DigitalCmpModeM1D cmpMode(10, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode(pPins+nPins, cmpMode);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    cout << "Check after DIGITAL.SetCompareMode - GX Pins:CMP_MASK" << endl;
    CHECK (CheckFailCounter ("P_1P","", 0)  == true);
    CHECK (CheckFailCounter ("P_2P","", 0)  == true);
    CHECK (CheckFailCounter ("P_3P","", 0)  == true);
    CHECK (CheckFailCounter ("P_4P","", 0)  == true);
    CHECK (CheckFailCounter ("P_5P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterPinModes")) {
        StringS eventStr = RunTime.BreakpointActive("AfterPinModes")?"AfterPinModes":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterPinModes Expect Fail\n"));
    }

    //change modes with dig.setcomparemode
    DigitalCmpModeM1D cmpMode2(10, DIGITAL_CMP_MODE_PATTERN);
    DIGITAL.SetCompareMode(pPins+nPins, cmpMode2);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    cout << "Check after DIGITAL.SetCompareMode - GX Pins:CMP_Patter" << endl;
    CHECK (CheckFailCounter ("P_1P","", 13)  == true);
    CHECK (CheckFailCounter ("P_2P","", 16)  == true);
    CHECK (CheckFailCounter ("P_3P","", 15)  == true);
    CHECK (CheckFailCounter ("P_4P","", 14)  == true);
    CHECK (CheckFailCounter ("P_5P","", 16)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 
    
    //change modes in pattern setup
    // Patternsetup pinModes P1+PD:Low, P3:On, P4+P5:High"
    ModifyCompareMode(3, symb, false);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    cout << "Check after modify PatSetup:PinMode GXPins: CmpPattern, pinMode= P1+P2:Low, P3:On, P4+P5:High " << endl;
    CHECK (CheckFailCounter ("P_1P","", 11)  == true);
    CHECK (CheckFailCounter ("P_2P","", 8)  == true);
    CHECK (CheckFailCounter ("P_3P","", 15)  == true);
    CHECK (CheckFailCounter ("P_4P","", 10)  == true);
    CHECK (CheckFailCounter ("P_5P","", 8)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterPinModes")) {
        StringS eventStr = RunTime.BreakpointActive("AfterPinModes")?"AfterPinModes":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterPinModes Expect Fail\n"));
    }

    // Modify pin mode for P3 to HIGH    
    ModifyDriveMode(2, symb, 2);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    cout << "Check after modify PatSetup:PinMode P4+P5: DrvHigh, pinMode= P1+P2:Low, P3:High, P4+P5:High " << endl;
    CHECK (CheckFailCounter ("P_1P","", 11)  == true);
    CHECK (CheckFailCounter ("P_2P","", 8)  == true);
    CHECK (CheckFailCounter ("P_3P","", 9)  == true);
    CHECK (CheckFailCounter ("P_4P","", 10)  == true);
    CHECK (CheckFailCounter ("P_5P","", 8)  == true);
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 


    // Modify P4+P5 to Low using SERDES.SetDriveMode
    SerdesDrvModeM1D drvPat2(5, SERDES_DRV_MODE_LOW);
    SERDES.SetDriveMode(sergroup3, drvPat2);
    
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    cout << "Check after SERDES.SetDriveMode(Low) on P4+P5" << endl;
    CHECK (CheckFailCounter ("P_1P","", 11)  == true);
    CHECK (CheckFailCounter ("P_2P","", 8)  == true);
    CHECK (CheckFailCounter ("P_3P","", 9)  == true);
    CHECK (CheckFailCounter ("P_4P","", 14)  == true);
    CHECK (CheckFailCounter ("P_5P","", 16)  == true);
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", true)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterPinModes")) {
        StringS eventStr = RunTime.BreakpointActive("AfterPinModes")?"AfterPinModes":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("AfterPinModes Expect Fail\n"));
    }





    // Put the PatternSetup pinModes back to P1+P2:Low, P3:On, P4+P5:High
    ModifyDriveMode(0, symb, 1);
    ModifyDriveMode(1, symb, 2);
    ModifyDriveMode(2, symb, 0);

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(PHX_HSI2X_PinModes)" << endl;

}

TEST(DrvSearch)
{
    OpVar op_var = OpVar::Find("En_DrvSearch");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping DrvSearch Test" << endl;
        return;
    }
    cout << endl << "Start of TEST(DrvSearch)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital1", "ACMask", "LevelsMask", "MTDPatSetup1", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    ActiveBurst = "MTDBurst1";
    TMResultM resultM;
    StringS DlogMsg;
    
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing DrvSearch Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("BeforeDrvSearch Expect Pass\n"));
    }

    // Move the drive edge to ensure the compare is programmed correctly 

    if (resultM == TM_PASS) {       
        Search modify_drive_1; 
        Axis axis = Axis::Find("Axis_t1drv");
        CHECK(axis.Valid());  
        modify_drive_1.SetAxis(axis);    
        int num_steps = modify_drive_1.GetNumberOfSteps();      
        CHECK (num_steps = 20);
        SearchErrorsS execute_result = modify_drive_1.ExecuteStep(16);  // Move the drive edge past strobe to make fail
        CHECK(execute_result == SEARCH_NO_ERRORS);
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_FAIL);
        DlogMsg = ActiveBurst;
        DlogMsg += ActiveBurst + "Expect Fail";
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultM == TM_FAIL);
        if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterDrvSearch")) {
            StringS eventStr = RunTime.BreakpointActive("AfterDrvSearch")?"AfterDrvSearch":"OnFail";
            RunTime.Breakpoint(eventStr, StringS("AfterDrvSearch Expect Fail\n"));
        }

        // ---------------------------------------------------------------------------
        // Restore all the timing exceptions
        // ---------------------------------------------------------------------------
        modify_drive_1.Restore(false);
        DlogMsg = ActiveBurst;
        DlogMsg += " Restored Timing";
        resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogMsg, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);
        if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterDrvSearch")) {
            StringS eventStr = RunTime.BreakpointActive("AfterDrvSearch")?"AfterDrvSearch":"OnFail";
            RunTime.Breakpoint(eventStr, StringS("AfterDrvSearch Restored Timing Expect Pass\n"));
        }
    }
    

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(DrvSearch)" << endl;  
    
}

TEST(HSI2X_MTDBasicFunctional_FreqDomain)
{
    OpVar op_var = OpVar::Find("En_MTDBasicFunctional_FreqDomain");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDBasicFunctional_FreqDomain Test" << endl;
        return;
    }

    cout << endl << "Start of TEST(HSI2X_MTDBasicFunctional_FreqDomain)" << endl;
    
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDDigital_FreqDomain", "ACMask", "LevelsMask", "MTDPatSetup1_FreqDomain", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst1_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalFreqHigh")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalFreqHigh")?"AfterFunctionalFreqHigh":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalFreqHigh")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalFreqHigh")?"AfterFunctionalFreqHigh":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalFreqLow")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalFreqLow")?"AfterFunctionalFreqLow":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst3_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctionalFreqScramble")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctionalFreqScramble")?"AfterFunctionalFreqScramble":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
    CHECK(resultM == TM_FAIL);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4_F";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);
    
    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Ignore Count\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);
    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOn Count\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (TestPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (checkSerdesData)
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst123\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132_F";
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (checkSerdesData)
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst132\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst1_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Test (ExecutetPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst3_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    
    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4_F";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail ExecutePattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("IgnoreCount ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);
    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOnCount ExecutePattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (ExecutePattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    if (checkSerdesData)
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern Burst123\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132_F";
    DIGITAL.ExecutePattern(ActiveBurst);
    resultM = DIGITAL.WaitForPatternResult(TM_NOTEST);
    CHECK(resultM == TM_NOTEST);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_NOTEST).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High ExecutePattern Burst132\n"));
    }



    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Burst (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DigitalPatternStatusM status;
    ExpectedCycleCount = 16384;
    ActiveBurst = "MTDBurst1_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);


    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect High Test Pattern (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    // Execute the pattern 
    ActiveBurst = "MTDPat1";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect High StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Low Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst2_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Low StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Scramble Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst3_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);
    
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Scramble StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Expect Fail Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurst4_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    CHECK (CheckFailCounter ("P_1P","", 3)  == true);
    CHECK (CheckFailCounter ("P_3P","", 2)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_3P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Expect Fail StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Mask Fail Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 1536;
    ActiveBurst = "MTDBurst4_F";
    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_MASK);
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    CHECK (CheckFailCounter ("P_1P+P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P+P_2P+P_3P+P_4P+P_5P","", false)  == true); 

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Mask Fail StartPattern\n"));
    }

    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing IgnoreCount  Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    DIGITAL.SetCompareMode ("P_1P+P_3P+P_5P", DIGITAL_CMP_MODE_PATTERN);
    ActiveBurst = "MTDBurstIgnoreCount_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Ignore fails on first 8 vectors

    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_5P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P","", 0)  == true);
    
    CHECK (CheckFailFlag ("P_1P+P_5P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P","", false)  == true);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Ignore Count StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing StopOnCount  Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ActiveBurst = "MTDBurstStopOnCount_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_FAIL);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_FAIL);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    // Stop on Count, stop before the fails 

    ExpectedCycleCount = 832;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    //    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);


    CHECK (CheckFailCounter ("P_1P","", 1)  == true);
    CHECK (CheckFailCounter ("P_2P+P_3P+P_4P+P_5P","", 0)  == true);    
    CHECK (CheckFailFlag ("P_1P","", true)  == true); 
    CHECK (CheckFailFlag ("P_2P+P_3P+P_4P+P_5P","", false)  == true); 


    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_FAIL).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("StopOn Count StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst123 Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst123_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (checkSerdesData)
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst123 StartPattern\n"));
    }


    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing Burst132 Test (StartPattern)" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;

    ExpectedCycleCount = 49152;
    ActiveBurst = "MTDBurst132_F";
    DIGITAL.StartPattern(ActiveBurst);

    resultM = DIGITAL.WaitForPatternResult(TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    if (checkSerdesData)
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadPatternStatus(status, DIGITAL_PATTERN_IDLE);
    CHECK(status == DIGITAL_PATTERN_IDLE);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    if ((RunTime.BreakpointActive("OnFail") && resultM.Equal(TM_PASS).AnyEqual(false)) || RunTime.BreakpointActive("AfterFunctional")) {
        StringS eventStr = RunTime.BreakpointActive("AfterFunctional")?"AfterFunctional":"OnFail";
        RunTime.Breakpoint(eventStr, StringS("Burst132 StartPattern\n"));
    }

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
    
    cout << "End of TEST(HSI2X_MTDBasicFunctional_FreqDomain)" << endl;

}


TEST(HSI2xT0AlignmentTest)
{
    OpVar op_var = OpVar::Find("En_T0AlignmentTest");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping HSI2xT0AlignmentTest" << endl;
        return;
    }

    bool verbose = false;
    OpVar op_varVerbose = OpVar::Find("VerboseMode");
    if (op_varVerbose.Valid() && (op_varVerbose.GetContent().GetBoolValue() == true)) {
        verbose = true;
    }

    cout << endl << "Start of TEST(HSI2xT0AlignmentTest)" << endl;

    int numUserSteps = 0;
    OpVar numUserStepsVar = OpVar::Find("NumFreqForTimeAlignmentTest");
    if (numUserStepsVar.Valid()) {
        const Expression expr = numUserStepsVar.GetContent();
        numUserSteps =  (expr.GetValue()).GetIntS();
    }

    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDAlignment", "ACMask", "LevelsMask", "MTDAlignmentSetup", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("HSPins+P_TRIG");
    PinML cmpPins("HSPins");
    PinML serDesPins("SerDesTxHSPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 2 );
    CallbackFunction CB(ExecBurst);
    BoolS EnableDatalog = true;
    TMResultM resultM;
    UnsignedM ExpectedCycleCount = 16384;
    UnsignedM ActualCycleCount;
    cout << "----------------------------------------------------------------------------"  << endl;
    cout << "  Performing T0 Alignment using Scramble Burst" << endl;
    cout << "----------------------------------------------------------------------------"  << endl;


    // first execute the pattern to make sure it passes.
    ActiveBurst = "MTDAlignmentPat";
    StringS DlogComment = ActiveBurst;
    resultM = DIGITAL.TestPattern(ActiveBurst, EnableDatalog, TM_PASS);
    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, ActiveBurst, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultM == TM_PASS);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER,  ActualCycleCount, ExpectedCycleCount);
    DLOG.Value(ActualCycleCount, ExpectedCycleCount, ExpectedCycleCount, UTL_VOID, ActiveBurst);
    CHECK_EQUAL(ExpectedCycleCount, ActualCycleCount);

    // search for the location of the T0 edge
    Parameter t1Per = Parameter::Find("t1_per");
    Expression t1Expr = t1Per.GetExpression(PARAM_SELECTED);



    Search walk_freq;
    Axis axis = Axis::Find("Axis_gx1_t0Alignment_freq");
    
    CHECK(axis.Valid());
    walk_freq.SetAxis(axis);
    int num_steps = walk_freq.GetNumberOfSteps();
    if (numUserSteps <= num_steps)
        num_steps = numUserSteps;
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    float minTime = 100000;
    float maxTime = -100000;

    std::cout << "Frequency Steps = " << num_steps << std::endl;

    int start_step = 0;
    int stop_step = num_steps;
    for (int ii=start_step; ii<stop_step; ++ii) {	
    	SearchErrorsS execute_result = walk_freq.ExecuteStep(ii);
    	CHECK(execute_result == SEARCH_NO_ERRORS);
    	FloatM tfreq_floatM = axis.GetValue(ii);
    	double tfreq_value = double(tfreq_floatM[first_active_site]);

        // std::cout << "Frequency for step = " << ii << " = " << LTXC::Cosmos::FrequencyValue(tfreq_value) << std::endl;
	// std::cout << "Master Clock       = " << RunTime.GetActivePatternSetup().GetMasterClockValue() << std::endl;

        FloatM t1Value = t1Expr.GetFloatValue();
    
	int min = 1000000;
	int max = 0;

        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        UnsignedM failCounterM (0);

        int NumPins = cmpPins.GetNumPins();
        // search the whole cycle width
        FloatS cycleLength = t1Value[first_active_site];

	//        const FloatS minimum = (cycleLength > 20e-9) ? cycleLength - 20e-9 : (FloatS) 0.0;
	//        const FloatS maximum = (cycleLength > 20e-9) ? cycleLength + 20e-9 : 2*cycleLength;

	float fmin = cycleLength *.70;
	if (fmin > cycleLength-17e-9)
	    // start the search at least 17ns before the TO edgue
	    fmin = cycleLength-17e-9;
        float fmax = fmin + cycleLength;;
	if (fmax < cycleLength + 17e-9)
	    // end the search at least 17ns after the T0 edgue
	    fmax = cycleLength + 17e-9;
	//	std::cout << "SetupSearch . minimum = " << minimum << ", maximum = " << maximum << std::endl;


	const FloatS minimum = fmin;
	const FloatS maximum = fmax;

	
        DIGITAL.SetupSearch(cmpPins, "t1_cmp", minimum, maximum);
        int numSteps = 320;
        double stepSize = (maximum - minimum) / numSteps;
        UnsignedM1D failCounts(NumPins, 0);
        FloatM1D values(NumPins, (double) minimum);
        // do linear search for fail-to-pass transition
        BoolM1D edgeFound(NumPins, false);
        BoolM1D passFound(NumPins, false);

        float minTimeFreq = 100000;
        float maxTimeFreq = -100000;

        for (int step = 0; step <= numSteps; step++) {
            // With each call to ExecuteSearchStep(), the supplied values are checked to determine that they are
            // within the range recorded by SetupSearch().
            failCounts = DIGITAL.ExecuteSearchStep(ActiveBurst, values);    
            // if the fail counts are invalid, an error has occurred due to invalid values, so bail out on the algorithm
            if (failCounts == UTL_VOID) {
                values = static_cast <double> (DIGITAL.GetInvalidFloatValue());
                break;
            }

            if (RunTime.BreakpointActive("DuringSearch")) {
                RunTime.Breakpoint("DuringSearch","T0 Alignment test, after ExecuteSearchStep");
            }

            bool continueSearch = false;
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                int site = *siteItr;
                for (int pin = 0; pin < NumPins; pin++) {
                    if (!edgeFound[*siteItr][pin]) {
                        if (failCounts[*siteItr][pin] == 0) {
                            // passing step
                            passFound[*siteItr][pin] = true;
                            values[*siteItr][pin] += stepSize;
                            continueSearch = true;
                        }
                        else {
                            // failing step: must have seen pass before a pass-to-fail edge can be seen
                            if (passFound[*siteItr][pin]) {
                                edgeFound[*siteItr][pin] = true;
                                if (RunTime.BreakpointActive("SearchEdgeFound")) {
                                    std::cout << "Edge found for Pin " << pin << "edge = " << LTXC::Cosmos::SecondsValue(values[*siteItr][pin]  - cycleLength)  << std::endl;
                                    RunTime.Breakpoint("SearchEdgeFound","T0 Alignment test, after EdgeFound");
                                }

                            }
                            else
                                continueSearch = true;
                        }
                        // if edge still not found on last step, set the value to invalidFloat (not found)
                        if (step == numSteps && !edgeFound[*siteItr][pin])
                            values[*siteItr][pin] = DIGITAL.GetInvalidFloatValue();
                    }
                }
            }
            if (!continueSearch)
                break;
        }

        
        // search done display the results.
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            int site = *siteItr;
            for (int pin = 0; pin < NumPins; pin++) {
                StringS pinName = cmpPins[pin].GetName();
                float value = values[*siteItr][pin] - cycleLength;
                if (value > maxTimeFreq)
                    maxTimeFreq = value;
                if (value < minTimeFreq)
                    minTimeFreq = value;

                if (verbose) 
                    std::cout << "site = " << *siteItr << ", GX Frequency = " << LTXC::Cosmos::FrequencyValue(tfreq_value) << ", HSI Frequency =" << LTXC::Cosmos::FrequencyValue(tfreq_value*64) << ", Pin = " << pinName << " = " << LTXC::Cosmos::SecondsValue(value) << std::endl;
            }
        }

        std::cout << "Minimum time = " << LTXC::Cosmos::SecondsValue(minTimeFreq) << ", Maximum time = " << LTXC::Cosmos::SecondsValue(maxTimeFreq) << " for HSI Frequency = " << LTXC::Cosmos::FrequencyValue(tfreq_value*64) << std::endl;


        if (RunTime.BreakpointActive("AfterAlignmentTest")) {
            RunTime.Breakpoint("AfterAlignmentTest","T0 Alignment test");
        }


        DIGITAL.RestoreSearchParam();

        if (verbose)
            std::cout << std::endl;

        if (maxTimeFreq > maxTime)
            maxTime = maxTimeFreq;
        if (minTimeFreq < minTime)
            minTime = minTimeFreq;
    }

    walk_freq.Restore(false);

    float checkMinTime = minTime;
    float checkMaxTime = maxTime;
    if (minTime < 0)
        checkMinTime = minTime*-1;

    if (maxTime < 0)
        checkMaxTime = maxTime*-1;

    FloatM zero(0.0);
    DLOG.Value(checkMinTime, zero, 20e-9, UTL_VOID, "Minimum T0 offset");
    DLOG.Value(checkMaxTime, zero, 20e-9, UTL_VOID, "Maximum T0 offset");
    if (checkSerdesData) {
    CHECK(checkMinTime < 20e-9);
    CHECK(checkMaxTime < 20e-9);
    }


    std::cout << "Minimum time = " << LTXC::Cosmos::SecondsValue(minTime) << ", Maximum time = " << LTXC::Cosmos::SecondsValue(maxTime) << " for " << num_steps << " frequencies" << std::endl;

    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(HSI2xT0AlignmentTest)" << endl;

}


TEST(PHX_HSI2X_MTDLatency_Period_Based)
{
    OpVar op_var = OpVar::Find("En_Latency_Period_Based");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDLatency_Period_Based Test" << endl;
        return;
    }

    if (DPinInstalled == true) return;

    cout << endl << "Start of TEST(PHX_HSI2X_MTDLatency_Period_Based)" << endl;
   
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDLatency", "ACMask", "LevelsMask", "MTDPatSetupLatency_Period_Based", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 1 );
    PinM lspin("P_1P");
       
    CallbackFunction CB(ExecBurst);   
    ActiveBurst = "MTDBurstLatency1";
    StringS DlogComment = ActiveBurst;
    int num_loops = 0;
    
    for (int jj=0; jj<num_loops; ++jj) { // Initial setup
        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
	
    Search walk_periods;
    Axis axis = Axis::Find("Axis_gx1");
    
    CHECK(axis.Valid());
    walk_periods.SetAxis(axis);
    int num_steps = walk_periods.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int NumRepeatabilitySteps = 10; //10
    int start_step = 0;
    int stop_step = num_steps;
    for (int ii=start_step; ii<=stop_step; ++ii) {	
    	SearchErrorsS execute_result = walk_periods.ExecuteStep(ii);
    	CHECK(execute_result == SEARCH_NO_ERRORS);
    	FloatM tper_floatM = axis.GetValue(ii);
    	double tper_value = double(tper_floatM[first_active_site]);
    	AdjustGX1Period(); //Write TG_PERIOD for GX1 to 5nS - 0x200
	//unsigned int offset = getLatencyOffset((tper_value / 64)*1e9);
	//cout << "tper: "  << (tper_value / 64)*1e9 << "," << "Offset: " << offset << endl;
	//AdjustHSIOffset(offset,serDesPins);
	int min = 1000000;
	int max = 0;
    	for (int repeatability_step=0; repeatability_step<NumRepeatabilitySteps; ++repeatability_step) {	    
    	    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    	    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    	    UnsignedM failCounterM (0);
	    DIGITAL.ReadCounter(lspin, DIGITAL_FAIL_COUNTER, failCounterM, UTL_VOID);
	    cout << ii  <<  "," << (tper_value / 64)*1e9 << "," <<  failCounterM[first_active_site] << endl;
    	    if (RunTime.BreakpointActive("PeriodWalk"))
    		RunTime.Breakpoint("PeriodWalk", ActiveBurst);
	    if (failCounterM[first_active_site] > max) max = failCounterM[first_active_site];
	    if (failCounterM[first_active_site] < min) min = failCounterM[first_active_site];
	    
       }
       cout << "Plot:" << ii  <<  "," << (tper_value / 64)*1e9 << "," << min << "," << max << endl; 
    }
    walk_periods.Restore(false);
    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(PHX_HSI2X_MTDLatency_Period_Based)" << endl;

}


TEST(PHX_HSI2X_MTDLatency_Frequency_Based)
{
    OpVar op_var = OpVar::Find("En_Latency_Frequency_Based");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDLatency_Frequency_Based Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(PHX_HSI2X_MTDLatency_Frequency_Based)" << endl;
    bool debug = false;
   
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDLatency_FreqDomain", "ACMask", "LevelsMask", "MTDPatSetupLatency_Freq_Based", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 1 );
    PinM lspin("P_1P");
       
    CallbackFunction CB(ExecBurst);   
    ActiveBurst = "MTDBurstLatency1_F";
    StringS DlogComment = ActiveBurst;
    int num_loops = 0;
    
    for (int jj=0; jj<num_loops; ++jj) { // Initial setup
        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
	
    Search walk_freq;
    Axis axis = Axis::Find("Axis_gx1_freq");
    
    CHECK(axis.Valid());
    walk_freq.SetAxis(axis);
    int num_steps = walk_freq.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int NumRepeatabilitySteps = 10; //10
    int start_step = 0;
    int stop_step = num_steps;
    for (int ii=start_step; ii<stop_step; ++ii) {       
        SearchErrorsS execute_result = walk_freq.ExecuteStep(ii);
        CHECK(execute_result == SEARCH_NO_ERRORS);
        FloatM tfreq_floatM = axis.GetValue(ii);
        double tfreq_value = double(tfreq_floatM[first_active_site]);
        AdjustGX1Period(); //Write TG_PERIOD for GX1 to 5nS - 0x200
        //unsigned int offset = getLatencyOffset((tper_value / 64)*1e9);
        //cout << "tper: "  << (tper_value / 64)*1e9 << "," << "Offset: " << offset << endl;
        //AdjustHSIOffset(offset,serDesPins);
        int min = 1000000;
        int max = 0;
        for (int repeatability_step=0; repeatability_step<NumRepeatabilitySteps; ++repeatability_step) {            
            TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
            DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
            UnsignedM failCounterM (0);
            DIGITAL.ReadCounter(lspin, DIGITAL_FAIL_COUNTER, failCounterM, UTL_VOID);
            //cout << ii  <<  "," << (tfreq_value * 64)/1e6 << "," <<  failCounterM[first_active_site] << endl;
            if (RunTime.BreakpointActive("PeriodWalk"))
                RunTime.Breakpoint("PeriodWalk", ActiveBurst);
            if (failCounterM[first_active_site] > max) max = failCounterM[first_active_site];
            if (failCounterM[first_active_site] < min) min = failCounterM[first_active_site];
            
            if (debug)
                ReadAlignmentRegisters();
        }
        cout << "Plot: " << ii  <<  ", " << LTXC::Cosmos::FrequencyValue((tfreq_value * 64)) << ", " << min << ", " << max << ", Master-Clock, " << RunTime.GetActivePatternSetup().GetMasterClockValue() << endl;

	if (RunTime.BreakpointActive("PeriodWalk_Step"))
	    RunTime.Breakpoint("PeriodWalk_Step", ActiveBurst);
    }
    walk_freq.Restore(false);
    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << "End of TEST(PHX_HSI2X_MTDLatency_Frequency_Based)" << endl;

}


TEST(PHX_HSI2X_MTDLatency_Period_Based_Using_DPin)
{
    OpVar op_var = OpVar::Find("En_Latency_Period_Based_Using_Dpin");
    if ((op_var.Valid() && (op_var.GetContent().GetBoolValue() == false)) || (systemFail)) {
        cout << endl << endl << "Skipping MTDLatency_Period_Based_Using_DPin Test" << endl;
        return;
    }


    cout << endl << "Start of TEST(PHX_HSI2X_MTDLatency_Period_Based_Using_DPin)" << endl;
    bool debug = false;
   
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);
    UnitTestSetupObjects setupObjects("TestGroup_MTDLatency_FreqDomainDpin", "ACMask", "LevelsMask", "MTDPatSetupLatency_Freq_Based_Dpin", "Levels1");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 
    PinML lsPins("LSPins+P_TRIG");
    PinML serDesPins("SerDesTxPins");
       
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );
    SERDES.SetCommonMode(serDesPins, SERDES_COM_MODE_OFF);
    DIGITAL.SetTimeout( 1 );
    PinM lspin("P_1P");
       
    CallbackFunction CB(ExecBurst);   
    ActiveBurst = "MTDBurstLatency1_F";
    StringS DlogComment = ActiveBurst;
    int num_loops = 0;
    
    for (int jj=0; jj<num_loops; ++jj) { // Initial setup
        TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
        DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultM == TM_PASS);

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", ActiveBurst);
    }
	
    Search walk_freq;
    Axis axis = Axis::Find("Axis_gx1_freq");
    
    CHECK(axis.Valid());
    walk_freq.SetAxis(axis);
    int num_steps = walk_freq.GetNumberOfSteps();
    SiteIter site_iter = ActiveSites.Begin();
    SITE first_active_site = *site_iter;

    int NumRepeatabilitySteps = 10; //10
    int start_step = 0;
    int stop_step = num_steps;
    for (int ii=start_step; ii<stop_step; ++ii) {	
    	SearchErrorsS execute_result = walk_freq.ExecuteStep(ii);
    	CHECK(execute_result == SEARCH_NO_ERRORS);
    	FloatM tfreq_floatM = axis.GetValue(ii);
    	double tfreq_value = double(tfreq_floatM[first_active_site]);
    	AdjustDPinPeriod(); //Write period to 10nS 
	int min = 1000000;
	int max = 0;
    	for (int repeatability_step=0; repeatability_step<NumRepeatabilitySteps; ++repeatability_step) {	    
    	    TMResultM resultM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    	    DLOG.Functional(RunTime.GetActivePatternSetup().GetPatternPins(), resultM, DlogComment, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    	    UnsignedM failCounterM (0);
	    DIGITAL.ReadCounter(lspin, DIGITAL_FAIL_COUNTER, failCounterM, UTL_VOID);
	    cout << ii  <<  "," << (tfreq_value * 64)/1e6 << "," <<  failCounterM[first_active_site] << endl;
    	    if (RunTime.BreakpointActive("PeriodWalk"))
    		RunTime.Breakpoint("PeriodWalk", ActiveBurst);
	    if (failCounterM[first_active_site] > max) max = failCounterM[first_active_site];
	    if (failCounterM[first_active_site] < min) min = failCounterM[first_active_site];
            
            if (debug)
                ReadAlignmentRegisters();
	    
       }
       cout << "Plot:" << ii  <<  "," << (tfreq_value * 64)/1e6 << "," << min << "," << max << endl; 
    }
    walk_freq.Restore(false);
    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );

    cout << endl << "End of TEST(PHX_HSI2X_MTDLatency_Period_Based_Using_DPin)" << endl;

}

