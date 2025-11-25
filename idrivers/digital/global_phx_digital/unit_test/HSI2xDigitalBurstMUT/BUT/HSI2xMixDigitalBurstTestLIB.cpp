////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Module:      HSI2xMixDigitalBurstTestLIB.cpp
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
#include <API/DPS16.h>
#include <CInstrumentManager.h>
#include "UTL_GenBurstExec.h"

#include <unit_test/LtxUtso.h>
#include "MP1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "dev/UTLPatSetupSupport.h" // for UTLWFCompilerSupport


// *****************************************************************************

void GenCaptureDataExp(UnsignedM1D& CaptureDataExpect);
void DumpCapture(UnsignedM1D& CaptureData);
int CheckCaptureData(UnsignedM1D& CaptureData, UnsignedM1D& CaptureDataExpect);

namespace {

    unsigned int DUMP_CAPTURE_STRUCTS = 0x00020000;
    unsigned int RUN_Mix              = 0x00000004;
    unsigned int RUN_Trig             = 0x00000010;
    unsigned int RUN_Skip             = 0x00000020;
    unsigned int ENABLE_SYSTEM_CHECK  = 0x00000040;

    unsigned int hut_debug_code = 0;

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

        // Connect SerdesPins
        SERDES.Connect(FromPins, SERDES_DCL_AC_TO_DUT);
        // Set LSPins to VTT mode (0V)
        DIGITAL.SetInstrumentMode(ToPins, "GX1:PWRMODE:HISPEED");
        DIGITAL.Connect(ToPins, DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveMode(ToPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode (ToPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(ToPins, 0 V);

        // Initialize all the pins, before the measurement
        VI.InitializeMeasure(FromPins + ToPins);
        // Connect the VI
        VI.Connect(FromPins + ToPins, VI_TO_DUT, VI_MODE_LOCAL);

        // Set the measurement parameters
        VI.SetMeasureMethod(MEASURE_PARALLEL);
        VI.SetMeasureSamples(FromPins, 16);

        // Set up for ToPins
        // Force 0V on 50 mA range. Do not measure
        VI.ForceV(ToPins, 0.0);
        VI.SetMeasureIRange(ToPins, 50e-3);

        // Setup for FromPins (1st measurement)
        // Force FI1 (1 mA) on 50 mA range,  Measure Voltage, save M1 (VclampHi = 5.7V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI1, 25 mA, 1 V, -1 V);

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
        // Force FI2 (25 mA) on 50 mA range,  Measure Voltage,  save M2 (VclampHi = 1V, VclampLo=-1V)
        VI.Force(FromPins, VI_FORCE_I, FI2, 25 mA, 1 V, -1 V);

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
        
        if (RunTime.BreakpointActive("AfterConnectionTest"))
            RunTime.Breakpoint("AfterConnectionTest", StringS("After ConnectionTest\n"));

        // Disconnect the DIGITAL
        SERDES.Disconnect( FromPins, SERDES_DCL_AC_TO_DUT );
        DIGITAL.Disconnect( ToPins, DIGITAL_DCL_TO_DUT );

        TestProg.SetDatalogFilter(saved_dlog_filter);

        return (test_result);
    }

    TMResultM PHX_HSI2X_MixDigTestVerifyCapture(StringS& captureName)
    {
        TMResultM test_result = TM_PASS;

        BoolM TimeoutStatus = DIGITAL.WaitForCapture( captureName );
        if (TimeoutStatus.AnyEqual(true)) {
            cout << endl << "Capture timed out" << endl;
            test_result = TM_FAIL;
        }
        else {

            UnsignedM1D LSCaptureData;
            UnsignedM1D MySimulatedCapture;
            DIGITAL.ReadCapture( captureName, LSCaptureData, MySimulatedCapture );

            // check capture data to generate PASS/FAIL
            UnsignedM1D LSCaptureDataExp;
            GenCaptureDataExp( LSCaptureDataExp );
            int checkCaptureStatus = CheckCaptureData( LSCaptureData, LSCaptureDataExp );
            if (!checkCaptureStatus)
                test_result = TM_FAIL;

            // dump capture data on FAIL
            if (!checkCaptureStatus || (hut_debug_code & DUMP_CAPTURE_STRUCTS)) {
                DumpCapture( LSCaptureData );
            }
        }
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

void GenCaptureDataExp(UnsignedM1D& CaptureDataExpect)
{
    SiteIter site_iter = ActiveSites.Begin();
    SITE site = site_iter.GetValue ();

    int numWords = 128;
    int numPaddingWords = 32;
    CaptureDataExpect.Resize( numWords + numPaddingWords );

    int basePulseVecCount = 4;
    int segmentCount;
    for (int index = 0; index < numWords; index++) {

        if ( index < ( numWords / 4 ))
            segmentCount = basePulseVecCount * 4;
        else if ( index < ( numWords / 2 ))
            segmentCount = basePulseVecCount * 2;
        else if ( index < numWords)
            segmentCount = basePulseVecCount;

        CaptureDataExpect[site][index] = (( index % (numWords / segmentCount)) < (numWords / segmentCount / 2)) ? 0xf : 0;
    }

    // removed due to broken TX_5N connection
    // append end of burst padding and end marker
    // for (int index = 0; index < numPaddingWords; index++) {
    //     if ( index < ( numPaddingWords - 8 ))
    //         CaptureDataExpect[site][numWords + index] = 0;
    //     else
    //         CaptureDataExpect[site][numWords + index] = ( index % 2 );
    // }
}

void DumpCapture(UnsignedM1D& CaptureData)
{
    int captureDataPerLine = 64;
    char buff[8192];
    SiteIter site_iter = ActiveSites.Begin();
    SITE site = site_iter.GetValue ();

    int captureDataSize = CaptureData.GetSize();
    for ( int dataIdx = 0; dataIdx < captureDataSize; dataIdx += captureDataPerLine) {
        cout << dataIdx << ":\t";
        for ( int idx = 0; idx < captureDataPerLine; ++idx ) {
            sprintf( buff, "%01X ", CaptureData[site][dataIdx+idx] );
            cout << buff;
        }
        cout << endl;
    }
    cout << endl;

}

int CheckCaptureData(UnsignedM1D& CaptureData, UnsignedM1D& CaptureDataExpect)
{
    int status = 1;

    SiteIter site_iter = ActiveSites.Begin();
    SITE site = site_iter.GetValue ();

    // find first non-zero data location
    int patOffset = -1;
    for ( int idx = 0; idx < CaptureData.GetSize(); ++idx ){
        if ( CaptureData[site][idx] != 0 ) {
            patOffset = idx;
            break;
        }
    }

    if ( patOffset == -1 ) {
        cout << endl << "CheckCaptureData: no non-zero data found" << endl;
        status = 0;
    }
    else {
        // match expect data pattern
        char buff[8192];

        for ( int idx = 0; idx < CaptureDataExpect.GetSize(); ++idx ) {
            if ( CaptureData[site][patOffset + idx] != CaptureDataExpect[site][idx] ) {
                cout << endl << "CheckCaptureData: incorrect data at " << (patOffset + idx) << endl;
                sprintf( buff, "\tActual 0x%01x, expect 0x%01x", CaptureData[site][patOffset + idx], CaptureDataExpect[site][idx] );
                cout << buff << endl;
                status = 0;
                break;
            }
        }
    }
    return status;
}

void PHX_HSI2X_MixDigTestSetup(PinML& lsPins, PinML& serDesPins, PinML& capturePins, StringS& captureName, int captureLength)
{
    DIGITAL.SetTimeout( 1 );
    DIGITAL.Connect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Connect( serDesPins, SERDES_DCL_TO_DUT );

    DIGITAL.DefineParallelCapture( capturePins, captureName, captureLength );
    DIGITAL.StartCapture( captureName );
}

void PHX_HSI2X_MixDigTestCleanup(PinML& lsPins, PinML& serDesPins)
{
    DIGITAL.Disconnect( lsPins, DIGITAL_DCL_TO_DUT );
    SERDES.Disconnect( serDesPins, SERDES_DCL_TO_DUT );
}


// ***************************************************************************** *************************

static StringS BurstName("");

//----------------------------------------------------------------------------
//----------------------------------------------------------------------------
TEST(PHXTestBurstInit)
{
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("HSI2GX1MixDigitalHUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HSI2GX1MixDigitalHUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    } // if (HUT_DEBUG_STRING != NULL)
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "DUMP_CAPTURE_STRUCTS", DUMP_CAPTURE_STRUCTS },
            { "RUN_Mix",              RUN_Mix              },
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
    } // else part of if (HUT_DEBUG_STRING != NULL)
} // TEST(PHXTestBurstInit)

TEST(PHXSystemCheckTest)
{
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    systemFail = false;
    DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

    if ((hut_debug_code & ENABLE_SYSTEM_CHECK) == 0) {
        cout << endl << "Skipping PHX System Check Test" << endl;
        return;
    }
    cout << endl << "Start of PHX System Check Test" << endl;

    FloatM LoLimit(1), HiLimit(8);      // resistance limit (ohms)
    FloatS FI1(1 mA), FI2(25 mA);

    TMResultM CheckConnection = CheckConnectionResistance("SerDesTxPins", "LSInterleavedPins", LoLimit, HiLimit, FI1, FI2);
    CHECK(CheckConnection == TM_PASS);

    if (CheckConnection != TM_PASS) {
        systemFail = true;
    }
}

TEST(PHX_HSI2X_MultiTimeDomainBurstTest)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping PHX HSI2x Multiple Time Domain Burst Test" << std::endl;
        return;
    }
    cout << endl << "Start of PHX HSI2x Multiple Time Domain Burst Test" << endl;

    PinML LSPins("LSPins");
    PinML SerDesTxPins("SerDesTxPins");
    PinML CapturePins("CapturePins");
    StringS LSCapture = "LSCapt";
    int captureLength = 4096;

    UnitTestSetupObjects setupObjects("TimingMask", "LevelsMask", "Levels1", "PatSetupMix");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    

    int captureLoopIterations = 10;
    for (int loop = 0; loop < captureLoopIterations; loop++) {

        //
        // test setup
        //
        PHX_HSI2X_MixDigTestSetup(LSPins, SerDesTxPins, CapturePins, LSCapture, captureLength);

        //
        // function under test - ExecutePattern
        //
        DIGITAL.ExecutePattern(StringS("PatBurstMix_Pass"));

        //
        // verify result
        //
        TMResultM checkCaptureStatus = PHX_HSI2X_MixDigTestVerifyCapture(LSCapture);
        CHECK(checkCaptureStatus == TM_PASS);
        if (checkCaptureStatus != TM_PASS)
            cout << "Failed loop iteration: " << loop << endl;

        if (RunTime.BreakpointActive("AfterBurst"))
            RunTime.Breakpoint("AfterBurst", StringS("After ExecutePattern(PatBurstMix_Pass)\n"));

        //
        // clean-up
        //
        PHX_HSI2X_MixDigTestCleanup(LSPins, SerDesTxPins);

        if (checkCaptureStatus != TM_PASS)
            systemFail = true;
    }
}


TEST(PHX_HSI2X_StartPatternTest)
{
    if (((hut_debug_code & RUN_Mix) == 0) || (systemFail)) {
        std::cout << std::endl << "Skipping PHX HSI2x StartPattern Test" << std::endl;
        return;
    }    
    cout << endl << "Start of PHX HSI2x StartPattern Test" << endl;
    cout << endl;

    PinML LSPins("LSPins");
    PinML SerDesTxPins("SerDesTxPins");
    PinML CapturePins("CapturePins");
    StringS LSCapture = "LSCapt";
    int captureLength = 4096;

    //
    // test setup
    //
    UnitTestSetupObjects setupObjects("TimingMask", "LevelsMask", "Levels1", "PatSetupMix");
    CHECK(setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    

    PHX_HSI2X_MixDigTestSetup(LSPins, SerDesTxPins, CapturePins, LSCapture, captureLength);

    //
    // API under test - StartPattern
    //
    DIGITAL.StartPattern(StringS("PatBurstMix_Pass"));
    DIGITAL.WaitForPattern();

    //
    // verify result
    //
    TMResultM checkCaptureStatus = PHX_HSI2X_MixDigTestVerifyCapture(LSCapture);
    CHECK(checkCaptureStatus == TM_PASS);

    if (RunTime.BreakpointActive("AfterBurst"))
        RunTime.Breakpoint("AfterBurst", StringS("After StartPattern(PatBurstMix_Pass)\n"));

    //
    // clean-up
    //
    PHX_HSI2X_MixDigTestCleanup(LSPins, SerDesTxPins);

    if (checkCaptureStatus != TM_PASS)
        systemFail = true;
}


namespace {

    //--------------------------------------------------------------------------
    class CheckReport
    {
    public:
        CheckReport(const char* patsetup)
        {
            IMPORT_UT_CONTEXT();

            EVO_PatSetup* pat_setup = (EVO_PatSetup*)TR_FindSymbol(patsetup, EV_PAT_SETUP);
            CHECK_ABORT_FAIL(pat_setup != NULL);

            // For debugging just run the report without redirecting to file and/or checking gold file.
            static bool skipRedirect = !!::getenv("SKIP_REDIRECT");
            static bool skipCheck    = !!::getenv("SKIP_CHECK");

            std::stringstream reportName, goldName;
            reportName << "ResourceReport_" << patsetup << ".txt";
            goldName << reportName.str() << ".gold";

            if(!skipRedirect) {
                // Pattern report uses std::cout and is checked by this unit test.
                // RedirectCout constructor will re-direct cout to a file.
                // RedirectCout destructor will restore cout.
                RedirectCout rco(reportName.str().c_str());
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }
            else {
                CHECK(pat_setup->GetPatternCompileInfo() == true);
            }

            if(skipRedirect || skipCheck)
                return;

            // Check that the files match
            std::stringstream cmd;
            cmd << "diff -q " << reportName.str().c_str() << " " << goldName.str().c_str();
            CHECK(system(cmd.str().c_str()) == 0);
        }

    private:
        class RedirectCout
        {
        public:
            RedirectCout(const char* outFile)
            {
                fileOFS.open (outFile);
                backupSB = std::cout.rdbuf();
                std::streambuf *fileSB = fileOFS.rdbuf();
                std::cout.rdbuf(fileSB);
            }
            ~RedirectCout()
            {
                std::cout.rdbuf(backupSB);
                fileOFS.close();
            }
        private:
            std::streambuf *backupSB;
            std::ofstream fileOFS;
        };
    };
};


