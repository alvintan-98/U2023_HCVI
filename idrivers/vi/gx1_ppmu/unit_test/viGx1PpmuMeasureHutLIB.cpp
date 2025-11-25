//-----------------------------------------------------------------------------
//  viGx1PpmuMeasureHutLIB.cpp
//-----------------------------------------------------------------------------
//  This unit tests Connect/Disconnect, FV/MI, FI/MV, FV/MV modes and VoltageClamp
//  functionality of the gx1 ppmu driver.
//
//  For testing is used DMDx PPMU Jig board
//
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <dev/UTLDigitalSupport.h>
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include <unit_test/LtxUtso.h>
#include "dev/UnisonDriver.h"

// Set the environment variable HUT_DEBUG before executing the test. (e.g., $ setenv HUT_DEBUG 0x1; viGx1PpmuMeasureHUT.ut)
// BIT_0  = 0x00000001 - To enable ENABLE_FI_MV_3Range
// BIT_1  = 0x00000002 - To enable ENABLE_FV_MI_Simple
// BIT_2  = 0x00000004 - To enable ENABLE_FV_MI
// BIT_3  = 0x00000008 - To enable ENABLE_ClampV
// BIT_4  = 0x00000010 - To enable ENABLE_SetMeasureSamples
// BIT_5  = 0x00000020 - To enable ENABLE_VIConnectDisconnect
// BIT_6  = 0x00000040 - To enable ENABLE_FVMVDCtest
// BIT_7  = 0x00000080 - Not used
// ...
// BIT_31 = 0x80000000 - Not used

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

#include "gx1_ppmu_const.h"
    const double MAX_ICLAMP_FORCEV(50e-3);  //TODO replace with MAX_ICLAMP and check
    bool betaSpears(false);
    unsigned int hut_debug_code = 0;
    const unsigned int ENABLE_FI_MV_3Range        = 0x00000001;
    const unsigned int ENABLE_FV_MI_Simple        = 0x00000002;
    const unsigned int ENABLE_FV_MI               = 0x00000004;
    const unsigned int ENABLE_ClampV              = 0x00000008;
    const unsigned int ENABLE_SetMeasureSamples   = 0x00000010;
    const unsigned int ENABLE_VIConnectDisconnect = 0x00000020;
    const unsigned int ENABLE_FVMVDCtest          = 0x00000040;

    FloatS1D  arrToFloatS1D(double * src_array, int size, int inc = 1)
    {
        FloatS1D arr(size);
        for (int i = 0; i < size; ++i) {
            arr[i] = *src_array;
            src_array += inc;
        }
        return arr;
    }

    unsigned int htoi(const char* s)
    {
        unsigned int code;
        std::istringstream(s) >> std::hex >> code;
        return (code);
    }

    bool IsExec16pins()
    {
        bool exec16pins = false;
        OpVar OpVar = OpVar::Find("exec16pins");
        if (OpVar.Valid()) {
            const Expression expr = OpVar.GetContent();
            if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                exec16pins = true;
            }
        }
        else {
            std::cout << "WARNING: OpVar: " << "exec16pins " << " is NOT defined, but used." << std::endl;
        }
        return exec16pins;
    }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture
}

// This must be 2nd test within this unit test, so it can configure based on OpVars settings
TEST(InitBeforeRunnig)
{
    std::cout << std::endl << "----------- TEST(InitBeforeRunnig) --------------------" << std::endl;

    // This must be the first test
    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("HUT_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "    HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {
            { "ENABLE_FI_MV_3Range",        ENABLE_FI_MV_3Range        },
            { "ENABLE_FV_MI_Simple",        ENABLE_FV_MI_Simple        },
            { "ENABLE_FV_MI",               ENABLE_FV_MI               },
            { "ENABLE_ClampV",              ENABLE_ClampV              },
            { "ENABLE_SetMeasureSamples",   ENABLE_SetMeasureSamples   },
            { "ENABLE_VIConnectDisconnect", ENABLE_VIConnectDisconnect },
            { "ENABLE_FVMVDCtest",          ENABLE_FVMVDCtest          }
        };

        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "    WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        } // for (int ii = 0; ...)
        std::cout << "    HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }

    // Reduce the active sites for 16 channel testing
    if (IsExec16pins()) {
        RunTime.SetActiveSites(SITE_1);
        std::cout << "    WARNING: Reducing ActiveSites to SITE_1 (due to exec16pins setting)" << std::endl;
    }
    else {
        RunTime.SetActiveSites(SITE_1+SITE_2+SITE_3);
    }

    betaSpears = false;
    // 1.1: Check betaSpears OpVar to identify whether to run with Beta Spear limits / checks or not
    OpVar OpVar = OpVar::Find("betaSpears");
    if (OpVar.Valid()) {
        const Expression expr = OpVar.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
            betaSpears = true;
        }
    }
    // 1.2: Check environemnt variable to identify whether to run with Beta Spear limits / checks or not
    static bool gx1_beta_spears = !!::getenv("GX1_BETA_SPEARS");
    betaSpears |= gx1_beta_spears;
    // 1.3: Check board revision information to identify whether to run with Beta Spear limits / checks or not
    PinML const pinsAll("PMUJigBoardPins_AllPins");
    utl_IPinML ipins = UTL_GetInternalPinML(pinsAll);
    ipins.SetFilter(GX::GXDigitalSupport::GetGXHWAttrFilter());
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
        int slot = slotItr.getSlotId();
        BoolS SlotValid(false);
        BoardInfoStruct SlotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
        if ((SlotValid) && ((strcmp(SlotInfo.PartName, "PHX_GX1") == 0) || (strcmp(SlotInfo.PartName, "PHX_GX1_256") == 0))) {
            if ((SlotInfo.Variation < 2) || ((SlotInfo.Variation >= 10) && (SlotInfo.Variation < 12))) {
                betaSpears |= true;
            }
        }
    }
    std::cout << "    betaSpears: " << betaSpears << std::endl;
}

// Digital pins are one-based
TEST(DigitalPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][3] = { {0, 64, 128}, {6, 70, 134} };
  PinM pin("P000");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][2], chans[SITE_3]);
  //std::cout << "GX1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << ", " << chans[SITE_3] << std::endl;

  PinML pins("P000+P001");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][2], chans[SITE_3]);
    //std::cout << "GX1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << ", " << chans[SITE_3] << std::endl;
  }

  // Only when all 3 sites are active, following test is valid
  if (ActiveSites.IsSiteEnabled (SITE_1) && ActiveSites.IsSiteEnabled (SITE_2) && ActiveSites.IsSiteEnabled (SITE_3)) {
    int chanExpects[6] = {0, 64, 128, 6, 70, 134};
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    utl_IPinMLIter ipinItr;
    int chanId(0);
    for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
      int chan = (*ipinItr).GetBoardChannel();
      CHECK_EQUAL(chanExpects[chanId], chan);
      //std::cout << "GX1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
    }
  }
}

TEST(IFRangeIMRangeIClampDependency)
{
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);
    EV_CURTP -> SetMajorId(10000000);
    EV_CURTP -> SetMinorId(0);

    PinML pins;
    if (IsExec16pins()) {
        pins = PinML("PMUJigBoardPins");
    }
    else {
        pins = PinML("PMUJigBoardPins_AllPins");
    }

    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID; 
  
    VI.SetTimeout(1.0); // 1 sec
  
    // Initialize Clamp/Force
    VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, ICLAMP_50mA);
    VI.Force(pins, VI_FORCE_I, 0.0, IRANGE_50mA, DEFAULT_VCLAMP_POS, DEFAULT_VCLAMP_NEG);

    VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.ConnectDZ(pins, VI_MODE_LOCAL);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    // 1. FIMV

    VI.Force(pins,
             VI_FORCE_I,
             15e-3,
             IRANGE_50mA,
             DEFAULT_VCLAMP_POS,
             DEFAULT_VCLAMP_NEG);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_50mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_50mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_50mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_50mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(15e-3, VI.GetForceI(pins), 1e-10);

    VI.Force(pins,
             VI_FORCE_I,
             1e-3,
             IRANGE_2mA,
             DEFAULT_VCLAMP_POS,
             DEFAULT_VCLAMP_NEG);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

    VI.StartMeasure(pins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    MAX_VOLTAGE,
                    2,
                    10e-6);
    CHECK_EQUAL(false, VI.Wait(pins));
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);
    CHECK_CLOSE(MAX_VOLTAGE, VI.GetMeasureVRange(pins), 1e-10);

    VI.SetMeasureIRange(pins, IRANGE_200uA);
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

    // 2. FIMI

    VI.StartMeasure(pins,
                    VI_MEASURE_I,
                    VI_MEASURE_AVERAGE,
                    IRANGE_50mA,
                    2,
                    10e-6);
    CHECK_EQUAL(false, VI.Wait(pins));
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

    VI.SetMeasureIRange(pins, IRANGE_20uA);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(1e-3, VI.GetForceI(pins), 1e-10);

    // 3. FVMI

    VI.Force(pins,
             VI_FORCE_V,
             2e-3,
             MAX_VOLTAGE,
             ICLAMP_2uA,
             -ICLAMP_2uA);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_2mA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_2mA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_2mA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);

    VI.SetMeasureIRange(pins, IRANGE_200uA);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_200uA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_200uA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_200uA), VI.GetClampImin(pins), 1e-10);

    // 4. FVMV

    VI.StartMeasure(pins,
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    MAX_VOLTAGE,
                    2,
                    10e-6);
    CHECK_EQUAL(false, VI.Wait(pins));
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pins));
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_200uA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_200uA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_200uA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);
    CHECK_CLOSE(MAX_VOLTAGE, VI.GetMeasureVRange(pins), 1e-10);

    VI.SetMeasureIRange(pins, IRANGE_20uA);
    CHECK_CLOSE(IRANGE_2mA, VI.GetForceIRange(pins), 1e-10);
    CHECK_CLOSE(IRANGE_20uA, VI.GetMeasureIRange(pins), 1e-10);
    CHECK_CLOSE(getIClampFromIRange(IRANGE_20uA), VI.GetClampImax(pins), 1e-10);
    CHECK_CLOSE(-getIClampFromIRange(IRANGE_20uA), VI.GetClampImin(pins), 1e-10);
    CHECK_CLOSE(2e-3, VI.GetForceV(pins), 1e-10);

    VI.ForceI(pins, 0.0);
    VI.ForceV(pins, 0.0);
    VI.Disconnect(pins);
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}

// Test the Measure Rountines: force current and measure voltage
TEST(FI_MV_3Range)
{
    std::cout << std::endl << "----------- TEST(FI_MV_3Range) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_FI_MV_3Range)) {
        cout << endl << "    WARNING: Skipping test FI_MV_3Range." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(20000000);
    EV_CURTP -> SetMinorId(0);

    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

    enum { forceSize = 2, ifRangeSize = 3 , pinGroups = 4} ;
    double vResistors[pinGroups] =  { 324.0, 4700.0,  56200.0, 750000.0 };

    double ifRanges[ifRangeSize]          = { IRANGE_50mA, IRANGE_2mA, IRANGE_200uA };
    double ifRangeResolution[ifRangeSize] = {      500 uA,      20 uA,         2 uA };

    double forceI[ifRangeSize][pinGroups][forceSize]  =
        {   //       324.0,                4700.0,             56200.0,        750000.0  : Four pinGroups for four type resistors
            { {  10 mA,   5.0 mA }, {   1 mA,   0.5 mA }, { 100 uA, 50 uA }, { 4 uA, 2 uA } },  //  50mA FI range
            { {   1 mA,   0.5 mA }, {   1 mA,   0.5 mA }, { 100 uA, 50 uA }, { 4 uA, 2 uA } },  //   2mA FI range
            { { 200 uA, 100.0 uA }, { 200 uA, 100.0 uA }, { 100 uA, 50 uA }, { 4 uA, 2 uA } }   // 200uA FI range
        };

    // 1 - Use PinGroup: 324                    Ohm for FI range:  50mA
    // 2 - Use PinGroup: 324, 4.7k              Ohm for FI range:   2mA
    // 4 - Use PinGroup: 324, 4.7k, 56.2k, 750k Ohm for FI range: 200uA
    int numberOfPinGroupsToBreak[ifRangeSize] = { 1, 2, 4 };

    PinML pinsAll;
    StringS1D pinRngGrName(pinGroups);

    if (IsExec16pins()) {
        pinsAll = PinML("PMUJigBoardPins");
        pinRngGrName[3] = "PG750k";
        pinRngGrName[2] = "PG56k2";
        pinRngGrName[1] = "PG4k7";
        pinRngGrName[0] = "PG324";
    }
    else {
        pinsAll = PinML("PMUJigBoardPins_AllPins");
        pinRngGrName[3] = "PG750k_AllPins";
        pinRngGrName[2] = "PG56k2_AllPins";
        pinRngGrName[1] = "PG4k7_AllPins";
        pinRngGrName[0] = "PG324_AllPins";
    }

    // Invalid measure value
    VI.SetInvalidMeasureValue(pinsAll, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

    VI.InitializeMeasure(pinsAll);
    VI.SetMeasureMethod(MEASURE_PARALLEL);

    // Initialize Clamp/Force
    VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);
    VI.Force(pinsAll, VI_FORCE_I, 0.0, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
    DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);
    for (int iRng = 0; iRng < ((betaSpears == true) ? 2 : ifRangeSize); iRng++) {  // For betaSpear limit to use first 2 FI ranges (IRANGE_50mA, IRANGE_2mA). It does not support IRANGE_200uA.
        std::cout << "    FI Range: "  << feng(ifRanges[iRng]) << "A" << std::endl;
        for (int pinGroupInd = 0; pinGroupInd < pinGroups; ++pinGroupInd) {
            if (numberOfPinGroupsToBreak[iRng] == pinGroupInd)
                break;
            PinML pins(pinRngGrName[pinGroupInd]);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
            for (int index = 0; index < ((betaSpears == true) ? 1 : forceSize); ++index) {
                EV_CURTP -> SetMajorId(20000000 + iRng*1000000 + pinGroupInd*100000 + index*10000);
                EV_CURTP -> SetMinorId(0);
                double iForces = forceI[iRng][pinGroupInd][index];
                double vExpect = iForces * vResistors[pinGroupInd];
                double tolerance = fabs(vExpect) * 0.002 + 10.0e-3; // 0.2% + 10mV
                // NOTE: Eventhough the doubleling of FI tolerance needs to be doubled for > 3V, but even at lower than 3V without the warm-up we are seeing occational fails.
                //       Hence to make the HUT immune from this mess, always double the FI tolerance.
                double iftolerance = (ifRangeResolution[iRng] * vResistors[pinGroupInd]) * 2;

                // Clamp/Force setup
                VI.Force(pins, VI_FORCE_I, iForces, ifRanges[iRng], MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
                delayMgr.Wait(0.001);

                std::cout << "        FI: " << std::setw(8) << feng(iForces) <<  "A, Res: " << std::setw(8) << feng(vResistors[pinGroupInd])  << "ohm, MV expected: " << std::setw(8) << feng(vExpect) << "V, MV tolerance: " << std::setw(8) << feng(tolerance) << "V, FI tolerance: " << std::setw(8) << feng(iftolerance) << "V" << std::endl;
                // start measure
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, DEFAULT_VMEAS_RANGE, 10, 10e-6);

                FloatM1D Results;
                VI.ReadMeasureAverage(pins, Results, vExpect);
                {
                    FloatM1D ResultsLowLimit(pins.GetNumPins(), (vExpect - tolerance - iftolerance));
                    FloatM1D ResultsHighLimit(pins.GetNumPins(), (vExpect + tolerance + iftolerance));
                    std::stringstream DlogText;
                    DlogText << "TEST(FI_MV_3Range), IRange: " << ifRanges[iRng] << ", PinGroup: " << pinRngGrName[pinGroupInd] << ", iForce: " << iForces;
                    TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                    CHECK_EQUAL(TM_PASS, TMResultLocal);
                    if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                        EV_BreakPoint(DlogText.str().c_str());
                }
            }
            VI.Disconnect(pins);
        }
    }
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}

// Test the Measure Rountines: Force voltage and measure current
TEST(FV_MI_Simple)
{
    std::cout << std::endl << "----------- TEST(FV_MI_Simple) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_FV_MI_Simple)) {
        cout << endl << "    WARNING: Skipping test FV_MI_Simple." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(30000000);
    EV_CURTP -> SetMinorId(0);

    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

    enum { forceSize = 5 };
    double forceV[forceSize]  =          {          3.24,        0.324,          4.7,         5.62,         3.75 };
    double vResistors[forceSize] =       {         324.0,        324.0,       4700.0,      56200.0,     750000.0 };
    //  double iExpects[forceSize] =     {         10 mA,         1 mA,         1 mA,       100 uA,         5 uA };
    double tolerancePercent[forceSize] = {         0.005,        0.005,        0.005,        0.005,        0.005 }; // MI % accuracy in double
    double toleranceValue[forceSize] =   { 820e-6+152e-6,  10e-6+16e-6,      30e-6+0,       3e-6+0,      30e-6+0 }; // MI accuracy + RDUT 5ohm variance
    double imRanges[forceSize] =         {   IRANGE_50mA,   IRANGE_2mA,   IRANGE_2mA, IRANGE_200uA,  IRANGE_20uA };
    double vfRange = 5.5;

    PinML pinsAll;
    StringS1D pinRngGrName(5);

    if (IsExec16pins()) {
        pinsAll = PinML("PMUJigBoardPins");
        pinRngGrName[4] = "PG750k";
        pinRngGrName[3] = "PG56k2";
        pinRngGrName[2] = "PG4k7";
        pinRngGrName[1] = "PG324";
        pinRngGrName[0] = "PG324";
    }
    else {
        pinsAll = PinML("PMUJigBoardPins_AllPins");
        pinRngGrName[4] = "PG750k_AllPins";
        pinRngGrName[3] = "PG56k2_AllPins";
        pinRngGrName[2] = "PG4k7_AllPins";
        pinRngGrName[1] = "PG324_AllPins";
        pinRngGrName[0] = "PG324_AllPins";
    }

    // Invalid measure value
    VI.SetInvalidMeasureValue(pinsAll, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

    VI.InitializeMeasure(pinsAll);
    VI.SetMeasureMethod(MEASURE_PARALLEL);

    // Initialize Clamp/Force
    VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);

    for (int index = 0; index < ((betaSpears == true) ? 3 : forceSize); ++index) {
        EV_CURTP -> SetMajorId(30000000 + index*1000000);
        EV_CURTP -> SetMinorId(0);
        std::cout << "    MI Range: " << feng(imRanges[index]) << "A" << std::endl;
        PinML pins(pinRngGrName[index]);
        VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

        double iExpects (forceV[index]/vResistors[index]);
        double tolerance = (iExpects * tolerancePercent[index]) + toleranceValue[index];

        // Clamp/Force setup
        VI.Force(pins, VI_FORCE_V, forceV[index], vfRange, MAX_ICLAMP_FORCEV);
        delayMgr.Wait(0.001);

        // change measure range
        VI.SetMeasureIRange(pins, imRanges[index]);
        CHECK_EQUAL(imRanges[index], VI.GetMeasureIRange(pins));
        CHECK_CLOSE(getIClampFromIRange(imRanges[index]), VI.GetClampImax(pins),0.001);
        CHECK_CLOSE(-getIClampFromIRange(imRanges[index]), VI.GetClampImin(pins),0.001);

        std::cout << "        FV: " << std::setw(8) << feng(forceV[index]) << "V, Res: " << std::setw(8) << feng(vResistors[index]) << "ohm, MI expected: " << std::setw(8) << feng(iExpects) << "A, MI tolerance: " << std::setw(8) << feng(tolerance) << "A" << std::endl;
        // start measure
        VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE,imRanges[index], 10, 10e-6);

        FloatM1D Results;
        VI.ReadMeasureAverage(pins, Results, iExpects);
        {
            FloatM1D ResultsLowLimit(pins.GetNumPins(), (iExpects - tolerance));
            FloatM1D ResultsHighLimit(pins.GetNumPins(), (iExpects + tolerance));
            std::stringstream DlogText;
            DlogText << "TEST(FV_MI_Simple) - ReadMeasureAverage(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << forceV[index];
            TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "A", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
            CHECK_EQUAL(TM_PASS, TMResultLocal);
            if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                EV_BreakPoint(DlogText.str().c_str());
        }
        VI.Disconnect(pins);
    }
}

// Test the Measure Rountines: Force voltage and measure current
TEST(FV_MI)
{
    std::cout << std::endl << "----------- TEST(FV_MI) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_FV_MI)) {
        cout << endl << "    WARNING: Skipping test FV_MI." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(40000000);
    EV_CURTP -> SetMinorId(0);

    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

    enum { forceSize = 5, measSampleSize = 2, measMethodSize = 2, multiplierSize = 3 };
    double forceV[forceSize]  =          {        3.24,      0.324,       2.35,       0.562,       0.75 };
    double vResistors[forceSize] =       {       324.0,      324.0,     4700.0,     56200.0,   750000.0 };
    //  double iExpects[forceSize] =     {       10 mA,       1 mA,     500 uA,       10 uA,       1 uA };
    double tolerancePercent[forceSize] = {         0.1,        0.1,        0.1,         0.1,        0.2 };
    double imRanges[forceSize] =         { IRANGE_50mA, IRANGE_2mA, IRANGE_2mA, IRANGE_20uA, IRANGE_2uA };
    double vfRange = 5.5;

    int measSamples[measSampleSize] = { 1, 4 };
    int measSamplesChange[measSampleSize] = { 2, 6 };
    MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };
    const char* measMethodsNames[measMethodSize] = { "MEASURE_SERIAL", "MEASURE_PARALLEL" };
    double multiplierArray[multiplierSize] = { 1.0, 1.5, 0.5 };

    PinML pinsAll;
    StringS1D pinRngGrName(5);

    if (IsExec16pins()) {
        pinsAll = PinML("PMUJigBoardPins");
        pinRngGrName[4] = "PG750k";
        pinRngGrName[3] = "PG56k2";
        pinRngGrName[2] = "PG4k7";
        pinRngGrName[1] = "PG324";
        pinRngGrName[0] = "PG324";
    }
    else {
        pinsAll = PinML("PMUJigBoardPins_AllPins");
        pinRngGrName[4] = "PG750k_AllPins";
        pinRngGrName[3] = "PG56k2_AllPins";
        pinRngGrName[2] = "PG4k7_AllPins";
        pinRngGrName[1] = "PG324_AllPins";
        pinRngGrName[0] = "PG324_AllPins";
    }

    // Invalid measure value
    VI.SetInvalidMeasureValue(pinsAll, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

    VI.InitializeMeasure(pinsAll);

    // Initialize Clamp/Force
    VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);
    //    VI.Force(pinsAll, VI_FORCE_I, 0.0, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
    for (int i = 0; i < ((betaSpears == true) ? 1 : multiplierSize); i++) {
        FloatS1D vForces = arrToFloatS1D(forceV, forceSize);
        double multiplier = multiplierArray[i];
        vForces *= multiplier;
        std::cout << "    Multiplier: " << multiplier << std::endl;

        for (int index = 0; index < ((betaSpears == true) ? 3 : forceSize); ++index) {
            std::cout << "        ForceIndex: " << index << std::endl;
            PinML pins(pinRngGrName[index]);
            VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);

            double iExpectsDouble = (forceV[index]*multiplier)/vResistors[index];
            FloatM1D iExpects (pins.GetNumPins(), vForces[index]/vResistors[index]);

            // Clamp/Force setup
            VI.Force(pins, VI_FORCE_V, vForces[index], vfRange, MAX_ICLAMP_FORCEV);
            delayMgr.Wait(0.001);

            double toleranceDouble = iExpectsDouble * tolerancePercent[index];
            FloatM1D tolerance = iExpects * tolerancePercent[index];
            FloatM expectedGangVal = MATH.Sum(iExpects);
            FloatM toleranceGangVal = expectedGangVal * tolerancePercent[index];

            // change measure range
            VI.SetMeasureIRange(pins, imRanges[index]);
            CHECK_EQUAL(imRanges[index], VI.GetMeasureIRange(pins));
            CHECK_CLOSE(getIClampFromIRange(imRanges[index]), VI.GetClampImax(pins),0.001);
            CHECK_CLOSE(-getIClampFromIRange(imRanges[index]), VI.GetClampImin(pins),0.001);

            for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
                std::cout << "            Method: " << measMethodsNames[methodIdx] << std::endl;
                MEASURE_METHOD const measMethod(measMethods[methodIdx]); // serial, parrallel
                VI.SetMeasureMethod(measMethod);
                CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod());

                for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000);
                    EV_CURTP -> SetMinorId(0);
                    std::cout << "                FV: " << std::setw(8) << feng(forceV[index]*multiplier) << "V, Res: " << std::setw(8) << feng(vResistors[index])        << "ohm, MI expected: " << std::setw(8) << feng(iExpectsDouble) << "A, MI tolerance: " << std::setw(8) << feng(toleranceDouble) << "A, measSamples: " << measSamples[sampleIdx] << std::endl;
                    // start measure
                    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE, imRanges[index], measSamples[sampleIdx], 10e-6);

                    // read measure
                    FloatM1D Results;
                    VI.ReadMeasureAverage(pins, Results, iExpects);
                    {
                        FloatM1D ResultsLowLimit(pins.GetNumPins(), (iExpectsDouble - toleranceDouble));
                        FloatM1D ResultsHighLimit(pins.GetNumPins(), (iExpectsDouble + toleranceDouble));
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - ReadMeasureAverage(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamples: " << measSamples[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "A", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }

                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000 + 100);
                    EV_CURTP -> SetMinorId(0);
                    {
                        UnsignedM1D UnsignedResults;
                        VI.ReadMeasureCount(pins, UnsignedResults, measSamples[sampleIdx]);
                        UnsignedM1D ResultsLimit(pins.GetNumPins(), measSamples[sampleIdx]);
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - ReadMeasureCount(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamples: " << measSamples[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(pins, UnsignedResults, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }

                    VI.SetMeasureSamples(pins, measSamplesChange[sampleIdx]);
                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000 + 200);
                    EV_CURTP -> SetMinorId(0);
                    {
                        UnsignedM1D UnsignedResults = VI.GetMeasureSamples(pins);
                        UnsignedM1D ResultsLimit(pins.GetNumPins(), measSamplesChange[sampleIdx]);
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - GetMeasureSamples(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamplesChange: " << measSamplesChange[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(pins, UnsignedResults, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }

                    // start auto measure
                    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
                    // read measure
                    VI.ReadMeasureAverage(pins, Results, iExpects);
                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000 + 300);
                    EV_CURTP -> SetMinorId(0);
                    {
                        FloatM1D ResultsLowLimit(pins.GetNumPins(), (iExpectsDouble - toleranceDouble));
                        FloatM1D ResultsHighLimit(pins.GetNumPins(), (iExpectsDouble + toleranceDouble));
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - ReadMeasureAverage(auto), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamples: " << measSamples[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "A", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }

                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000 + 400);
                    EV_CURTP -> SetMinorId(0);
                    {
                        FloatM Results;
                        VI.ReadMeasureGanged(pins, Results , expectedGangVal);
                        FloatM ResultsLowLimit(expectedGangVal - toleranceGangVal);
                        FloatM ResultsHighLimit(expectedGangVal + toleranceGangVal);
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - ReadMeasureGanged(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamples: " << measSamples[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(Results, ResultsLowLimit, ResultsHighLimit, "A", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }

                    // start and read measure
                    VI.MeasureIAverage(pins, Results, iExpects);
                    EV_CURTP -> SetMajorId(40000000 + i*1000000 + index*100000 + methodIdx*10000 + sampleIdx*1000 + 500);
                    EV_CURTP -> SetMinorId(0);
                    {
                        FloatM1D ResultsLowLimit(pins.GetNumPins(), (iExpectsDouble - toleranceDouble));
                        FloatM1D ResultsHighLimit(pins.GetNumPins(), (iExpectsDouble + toleranceDouble));
                        std::stringstream DlogText;
                        DlogText << "TEST(FV_MI) - MeasureIAverage(), MIRange: " << imRanges[index] << ", PinGroup: " << pinRngGrName[index] << ", vForce: " << (forceV[index]*multiplier) << ", measSamples: " << measSamples[sampleIdx];
                        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "A", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                        CHECK_EQUAL(TM_PASS, TMResultLocal);
                        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                            EV_BreakPoint(DlogText.str().c_str());
                    }
                }
            }
            VI.Disconnect(pins);
        }
    }
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}

// Testing Clamp Voltage working
//
TEST(ClampV)
{
    std::cout << std::endl << "----------- TEST(ClampV) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_ClampV)) {
        cout << endl << "    WARNING: Skipping test ClampV." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(50000000);
    EV_CURTP -> SetMinorId(0);

    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

    enum { forceSize = 2, ifRangeSize = 2 /* 4 */ };
    double vResistors[ifRangeSize+2] = {         324,       4700,        56200,       750000 };
    double ifRanges[ifRangeSize+2] =   { IRANGE_50mA, IRANGE_2mA, IRANGE_200uA, IRANGE_200uA };

    double forceI[ifRangeSize+2][forceSize] = {
        {  10e-3,   5e-3,}, //  50mA
        {   1e-3,   5e-4 }, //   2mA
        { 100e-6,  50e-6 }, // 200uA
        {   5e-6, 2.5e-6 }, // 200uA
    };

    PinML pinsAll;
    StringS1D pinRngGrName(4);

    if (IsExec16pins()) {
        pinsAll = PinML("PMUJigBoardPins");
        pinRngGrName[3] = "PG750k";
        pinRngGrName[2] = "PG56k2";
        pinRngGrName[1] = "PG4k7";
        pinRngGrName[0] = "PG324";
    }
    else {
        pinsAll = PinML("PMUJigBoardPins_AllPins");
        pinRngGrName[3] = "PG750k_AllPins";
        pinRngGrName[2] = "PG56k2_AllPins";
        pinRngGrName[1] = "PG4k7_AllPins";
        pinRngGrName[0] = "PG324_AllPins";
    }

    // Invalid measure value
    VI.SetInvalidMeasureValue(pinsAll, 2e32);
    CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pinsAll));

    FloatM1D Results;
    FloatM ResultsM;
    UnsignedM1D UnsignedResults;

    VI.InitializeMeasure(pinsAll);

    // Initialize Clamp/Force
    VI.Force(pinsAll, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);
    VI.Force(pinsAll, VI_FORCE_I, 0.0, MAX_FI_RANGE, MAX_VCLAMP_POS, MIN_VCLAMP_NEG);

    FloatM ClampVmax;
    FloatM ClampVmin;

    DIGITAL.SetDriveMode(pinsAll,DIGITAL_DRV_MODE_OFF);
    DIGITAL.Connect(pinsAll, DIGITAL_DCL_TO_DUT);

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    for (int iRng = 0; iRng < ifRangeSize; iRng++) {
        std::cout << "    FI Range: "  << feng(ifRanges[iRng]) << "A" << std::endl;

        PinML pins(pinRngGrName[iRng]);
        VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);
        VI.SetMeasureSamples(pins,10);

        for (int index = 0; index < forceSize; ++index) {
            EV_CURTP -> SetMajorId(50000000 + iRng*1000000 + index*100000);
            EV_CURTP -> SetMinorId(0);
            double iForces = forceI[iRng][index];
            double vExpect = iForces * vResistors[iRng];
            // Clamp/Force setup
            VI.Force(pins, VI_FORCE_I, iForces, ifRanges[iRng], MAX_VCLAMP_POS, MIN_VCLAMP_NEG);
            double tolerance = fabs(vExpect) * 0.20; // 20% of expected value (Because of 200uA leakage)

            std::cout << "        FI: " << std::setw(8) << feng(iForces) << "A, MV expected: " << std::setw(8) << feng(vExpect) << "V, MV tolerance: " << std::setw(8) << feng(tolerance) << "V" << std::endl;
            VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);

            VI.ReadMeasureAverage(pins, Results, vExpect);
            {
                FloatM1D ResultsLowLimit(pins.GetNumPins(), (vExpect - tolerance));
                FloatM1D ResultsHighLimit(pins.GetNumPins(), (vExpect + tolerance));
                std::stringstream DlogText;
                DlogText << "TEST(ClampV) - ReadMeasureAverage(), FIRange: " << ifRanges[iRng] << ", PinGroup: " << pinRngGrName[iRng] << ", iForce: " << (iForces);
                TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                CHECK_EQUAL(TM_PASS, TMResultLocal);
                if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                    EV_BreakPoint(DlogText.str().c_str());
            }

            ClampVmax = vExpect - vExpect*0.2; // 20 % Vclamp less than vExpects
            VI.Force(pins, VI_FORCE_I, iForces, ifRanges[iRng], ClampVmax, MIN_VCLAMP_NEG);
            VI.StartMeasure(pins,VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VI.ReadMeasureAverage(pins, Results, ClampVmax);
            std::cout << "        Measure with ClampVMax set to 20% less than vExpect" << std::endl;
            EV_CURTP -> SetMajorId(50000000 + iRng*1000000 + index*100000 + 10000);
            EV_CURTP -> SetMinorId(0);
            {
                FloatM1D ResultsLowLimit(pins.GetNumPins(), (ClampVmax - tolerance));
                FloatM1D ResultsHighLimit(pins.GetNumPins(), (ClampVmax + tolerance));
                std::stringstream DlogText;
                DlogText << "TEST(ClampV) - ReadMeasureAverage(ClampVMax), FIRange: " << ifRanges[iRng] << ", PinGroup: " << pinRngGrName[iRng] << ", iForce: " << (iForces);
                TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                CHECK_EQUAL(TM_PASS, TMResultLocal);
                if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                    EV_BreakPoint(DlogText.str().c_str());
            }

            // Check with HW Engr. whether ClampLow are enabled for Gamma and later Spears
            EV_CURTP -> SetMajorId(50000000 + iRng*1000000 + index*100000 + 20000);
            EV_CURTP -> SetMinorId(0);
            if (false && (betaSpears == false)) {
                // TODO, HACK: Spear beta does not support ClampLow, hence removed the check
                ClampVmin = vExpect * 0.625; // vExpect/3;
                VI.Force(pins, VI_FORCE_I, iForces/4, ifRanges[iRng], MAX_VCLAMP_POS, ClampVmin);
                VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
                VI.ReadMeasureAverage(pins, Results, ClampVmin);
                std::cout << "        Measure with ClampVMin set to 60% of the vExpect" << std::endl;

                FloatM1D ResultsLowLimit(pins.GetNumPins(), (ClampVmin - tolerance));
                FloatM1D ResultsHighLimit(pins.GetNumPins(), (ClampVmin + tolerance));
                std::stringstream DlogText;
                DlogText << "TEST(ClampV) - ReadMeasureAverage(ClampVmin), FIRange: " << ifRanges[iRng] << ", PinGroup: " << pinRngGrName[iRng] << ", iForce: " << (iForces/4);
                TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
                CHECK_EQUAL(TM_PASS, TMResultLocal);
                if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
                    EV_BreakPoint(DlogText.str().c_str());
            }
        }
        VI.Disconnect(pins);
    }
    DIGITAL.Disconnect(pinsAll, DIGITAL_DCL_TO_DUT);
}

TEST(SetMeasureSamples)
{
    std::cout << std::endl << "----------- TEST(SetMeasureSamples) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_SetMeasureSamples)) {
        cout << endl << "    WARNING: Skipping test SetMeasureSamples." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(60000000);
    EV_CURTP -> SetMinorId(0);

    PinML pins;
    if (IsExec16pins()) {
        pins = PinML("PMUJigBoardPins");
    }
    else {
        pins = PinML("PMUJigBoardPins_AllPins");
    }

    FloatM1D FVM(pins.GetNumPins());

    DIGITAL.SetDriveMode(pins,DIGITAL_DRV_MODE_OFF);
    DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);

    VI.Connect(pins,VI_TO_DUT,VI_MODE_LOCAL);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    UnsignedM1D MeasSamplesSet(pins.GetNumPins(), 10);

    VI.SetMeasureSamples(pins,MeasSamplesSet);
    {
        UnsignedM1D UnsignedResults = VI.GetMeasureSamples(pins);
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - GetMeasureSamples(10)";
        TMResultM TMResultLocal = DLOG.Value(pins, UnsignedResults, MeasSamplesSet, MeasSamplesSet, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }

    UnsignedM1D MeasSamples;
    VI.ReadMeasureCount(pins, MeasSamples, MeasSamplesSet);
    EV_CURTP -> SetMajorId(60000000 + 1000000);
    EV_CURTP -> SetMinorId(0);
    {
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - ReadMeasureCount(10)";
        TMResultM TMResultLocal = DLOG.Value(pins, MeasSamples, MeasSamplesSet, MeasSamplesSet, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }

    VI.ForceV(pins, 0.0);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5 V, 15, 10e-6);
    FloatM1D Results;
    VI.ReadMeasureAverage(pins, Results, 1 V);
    EV_CURTP -> SetMajorId(60000000 + 2000000);
    EV_CURTP -> SetMinorId(0);
    {
        UnsignedM1D ResultsLimit(pins.GetNumPins(), 15);
        UnsignedM1D UnsignedResults = VI.GetMeasureSamples(pins);
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - GetMeasureSamples(15)";
        TMResultM TMResultLocal = DLOG.Value(pins, UnsignedResults, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }
    VI.ReadMeasureCount(pins, MeasSamples, 15);
    EV_CURTP -> SetMajorId(60000000 + 3000000);
    EV_CURTP -> SetMinorId(0);
    {
        UnsignedM1D ResultsLimit(pins.GetNumPins(), 15);
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - ReadMeasureCount(15)";
        TMResultM TMResultLocal = DLOG.Value(pins, MeasSamples, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }

    VI.SetMeasureSamples(pins, 20);
    EV_CURTP -> SetMajorId(60000000 + 4000000);
    EV_CURTP -> SetMinorId(0);
    {
        UnsignedM1D ResultsLimit(pins.GetNumPins(), 20);
        UnsignedM1D UnsignedResults = VI.GetMeasureSamples(pins);
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - GetMeasureSamples(20)";
        TMResultM TMResultLocal = DLOG.Value(pins, UnsignedResults, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }

    VI.ReadMeasureCount(pins,MeasSamples,20);
    EV_CURTP -> SetMajorId(60000000 + 5000000);
    EV_CURTP -> SetMinorId(0);
    {
        UnsignedM1D ResultsLimit(pins.GetNumPins(), 20);
        std::stringstream DlogText;
        DlogText << "TEST(SetMeasureSamples) - ReadMeasureCount(15)";
        TMResultM TMResultLocal = DLOG.Value(pins, MeasSamples, ResultsLimit, ResultsLimit, "", DlogText.str().c_str(), UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint(DlogText.str().c_str());
    }

    VI.Disconnect(pins);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
}

TEST(VIConnectDisconnect)
{
    std::cout << std::endl << "----------- TEST(VIConnectDisconnect) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_VIConnectDisconnect)) {
        cout << endl << "    WARNING: Skipping test VIConnectDisconnect." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(70000000);
    EV_CURTP -> SetMinorId(0);

    // Check Connect/Disconnect VI
    PinML pins;
    if (IsExec16pins()) {
        pins = PinML("PMUJigBoardPins");
    }
    else {
        pins = PinML("PMUJigBoardPins_AllPins");
    }

    int pinsNum = pins.GetNumPins();
    FloatM1D Results(pinsNum);

    FloatM forceV (1.7 V);
    VI.ForceV(pins, forceV);
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_OFF);
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
    VI.SetMeasureIRange (pins, IRANGE_50mA);
    VI.Connect(pins,VI_TO_DUT, VI_MODE_LOCAL);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.5 V, 1, 20e-6);
    VI.ReadMeasureAverage(pins, Results, forceV);
    // Check and datalog result
    {
        FloatM tolerance = forceV * 0.02;  // 2%
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (forceV - tolerance));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (forceV + tolerance));
        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", "TEST(VIConnectDisconnect) - Results (1.7V)", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(VIConnectDisconnect) - Results (1.7V)");
    }

    // Change ForceV
    forceV = 1.5 V;
    VI.ForceV(pins, forceV);
    VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.5 V, 1, 20e-6);
    VI.ReadMeasureAverage(pins, Results, forceV);
    EV_CURTP -> SetMajorId(70000000 + 1000000);
    EV_CURTP -> SetMinorId(0);
    // Check and datalog result
    {
        FloatM tolerance = forceV * 0.02;  //2%
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (forceV - tolerance));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (forceV + tolerance));
        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", "TEST(VIConnectDisconnect) - Results (1.5V)", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(VIConnectDisconnect) - Results (1.5V)");
    }

    //Disconnect all -  end of test
    VI.Disconnect(pins);
    DIGITAL.Disconnect(pins,DIGITAL_DCL_TO_DUT);
}

TEST(FVMVDCtest)
{
    std::cout << std::endl << "----------- TEST(FVMVDCtest) ------" << std::endl;
    if (!(hut_debug_code & ENABLE_FVMVDCtest)) {
        cout << endl << "    WARNING: Skipping test FVMVDCtest." << endl;
        return;
    }
    EV_CURTP -> SetMajorId(80000000);
    EV_CURTP -> SetMinorId(0);

    PinML pins;
    if (IsExec16pins()) {
        pins = PinML("PMUJigBoardPins");
    }
    else {
        pins = PinML("PMUJigBoardPins_AllPins");
    }

    int num_pins = pins.GetNumPins();
    DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);

    // Setup an initial condition
    VI.SetMeasureIRange (pins, IRANGE_50mA);
    VI.ForceV (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
    FloatM  forceV (1.6);

    DCTEST.Setup (
        pins,
        VI_FORCE_V,
        forceV,
        MAX_VFORCE_RANGE,
        VI_MEASURE_V,
        MAX_VFORCE,
        MAX_ICLAMP_FORCEV * 2, // no error when the iclamp (100 mA) is bigger than the max iclamp (75 mA)
        -MAX_ICLAMP_FORCEV * 2,
        forceV * 1.1,
        forceV * 0.9);

    FloatM1D Results;

    // Test parallel:
    DCTEST.Measure (pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK, 0.001 sec, UTL_VOID, 10, Results, forceV);
    {
        FloatM1D ResultsLowLimit = DCTEST.GetLowLimits(pins);
        FloatM1D ResultsHighLimit = DCTEST.GetHighLimits(pins);
        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", "TEST(FVMVDCtest) - MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED");
    }

    // Test serial:
    DCTEST.Measure (pins, MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK, 0.001 sec, UTL_VOID, 1, Results, forceV);
    EV_CURTP -> SetMajorId(80000000 + 1000000);
    EV_CURTP -> SetMinorId(0);
    {
        FloatM1D ResultsLowLimit = DCTEST.GetLowLimits(pins);
        FloatM1D ResultsHighLimit = DCTEST.GetHighLimits(pins);
        TMResultM TMResultLocal = DLOG.Value(pins, Results, ResultsLowLimit, ResultsHighLimit, "V", "TEST(FVMVDCtest) - MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - MEASURE_SERIAL, OPTIMIZE_FOR_ACCURACY");
    }

    VI.Disconnect (pins);

    // Test the info structure parameters:
    DCTESTInfoStruct info = DCTEST.GetInfo (pins);
    CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
    CHECK(info.ForceTypes == VI_FORCE_V);
    CHECK(info.MeasureTypes == VI_MEASURE_V);
    CHECK(info.Sequence == VI_NO_BREAK);
    EV_CURTP -> SetMajorId(80000000 + 2000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(forceV, info.ForceValues, 1 uV);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (forceV - 1 uV));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (forceV + 1 uV));
        TMResultM TMResultLocal = DLOG.Value(pins, info.ForceValues, ResultsLowLimit, ResultsHighLimit, "V", "TEST(FVMVDCtest) - DCTESTInfoStruct.ForceValues", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ForceValues");
    }
    EV_CURTP -> SetMajorId(80000000 + 3000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(MAX_VFORCE_RANGE, info.ForceRanges, 1 uV);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (MAX_VFORCE_RANGE - 1 uV));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (MAX_VFORCE_RANGE + 1 uV));
        TMResultM TMResultLocal = DLOG.Value(pins, info.ForceRanges, ResultsLowLimit, ResultsHighLimit, "V", "TEST(FVMVDCtest) - DCTESTInfoStruct.ForceRanges", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ForceRanges");
    }
    EV_CURTP -> SetMajorId(80000000 + 4000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(MAX_VOLTAGE, info.MeasureRanges, 1 uA);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (MAX_VOLTAGE - 1 uA));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (MAX_VOLTAGE + 1 uA));
        TMResultM TMResultLocal = DLOG.Value(pins, info.MeasureRanges, ResultsLowLimit, ResultsHighLimit, "A", "TEST(FVMVDCtest) - DCTESTInfoStruct.MeasureRanges", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.MeasureRanges");
    }
    EV_CURTP -> SetMajorId(80000000 + 5000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(-MAX_ICLAMP_FORCEV, info.ClampMinValues, 1 uA);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (-MAX_ICLAMP_FORCEV * 2 - 1 uA));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (-MAX_ICLAMP_FORCEV * 2 + 1 uA));
        TMResultM TMResultLocal = DLOG.Value(pins, info.ClampMinValues, ResultsLowLimit, ResultsHighLimit, "A", "TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMinValues", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMinValues");
    }
    EV_CURTP -> SetMajorId(80000000 + 6000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(-getIClampFromIRange(IRANGE_50mA), VI.GetClampImax, 1 uA);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (-getIClampFromIRange(IRANGE_50mA) - 1 uA));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (-getIClampFromIRange(IRANGE_50mA) + 1 uA));
        TMResultM TMResultLocal = DLOG.Value(pins, VI.GetClampImin(pins), ResultsLowLimit, ResultsHighLimit, "A", "TEST(FVMVDCtest) - VI.GetClampImin", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if (RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMinValues");
    }
    EV_CURTP -> SetMajorId(80000000 + 7000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(MAX_ICLAMP_FORCEV, info.ClampMaxValues, 1 uA);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (MAX_ICLAMP_FORCEV * 2 - 1 uA));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (MAX_ICLAMP_FORCEV * 2 + 1 uA));
        TMResultM TMResultLocal = DLOG.Value(pins, info.ClampMaxValues, ResultsLowLimit, ResultsHighLimit, "A", "TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMaxValues", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMaxValues");
    }
    EV_CURTP -> SetMajorId(80000000 + 8000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(getIClampFromIRange(IRANGE_50mA), VI.GetClampImax, 1 uA);
        FloatM1D ResultsLowLimit(pins.GetNumPins(), (getIClampFromIRange(IRANGE_50mA) - 1 uA));
        FloatM1D ResultsHighLimit(pins.GetNumPins(), (getIClampFromIRange(IRANGE_50mA) + 1 uA));
        TMResultM TMResultLocal = DLOG.Value(pins, VI.GetClampImax(pins), ResultsLowLimit, ResultsHighLimit, "A", "TEST(FVMVDCtest) - VI.GetClampImax", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if (RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.ClampMinValues");
    }
    EV_CURTP -> SetMajorId(80000000 + 9000000);
    EV_CURTP -> SetMinorId(0);
    {
        // CHECK_CLOSE(0.001 sec, info.SettlingDelay, 1 usec);
        FloatM ResultsLowLimit(0.001 - 1 usec);
        FloatM ResultsHighLimit(0.001 + 1 usec);
        TMResultM TMResultLocal = DLOG.Value(info.SettlingDelay, ResultsLowLimit, ResultsHighLimit, "S", "TEST(FVMVDCtest) - DCTESTInfoStruct.SettlingDelay", UTL_VOID, UTL_VOID, -1);
        CHECK_EQUAL(TM_PASS, TMResultLocal);
        if ((RunTime.BreakpointActive("OnFail") && (TMResultLocal != TM_PASS)) || RunTime.BreakpointActive("AfterTest"))
            EV_BreakPoint("TEST(FVMVDCtest) - DCTESTInfoStruct.SettlingDelay");
    }
    CHECK(info.MeasureDelays >= 0);
}

// Read the PMU connect state
void readConnectState(const PinML & pins, VIConnectPathM1D & pmuPathM1D, DigitalConnectPathM1D & dclPathM1D)
{
    using namespace LTXC;
    using namespace LTXC::PHX_GX1::SEG1::STG;

    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    iPins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter pmuPathM1DItr(pmuPathM1D, pinItr);
    utl_IRWEnumM1DIter dclPathM1DItr(dclPathM1D, pinItr);
    for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr) {
        rsrc = pinItr->GetTesterBusResourceItem();
        // Push resource into the context for access.
        Core::HWContext::ResourcePusher pushit(hwc, rsrc);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(hwc.getResource().getFirstResourceItem());
        unsigned int const dutCon(reg.read(DUT_CONNECT));
        if (pmuPathM1D != UTL_VOID) {
            if ((dutCon & DUT_CONNECT_PMU_CON) == DUT_CONNECT_PMU_CON)
                *pmuPathM1DItr = VI_TO_DUT;
            else
                *pmuPathM1DItr = VI_DISCONNECTED;
        }
        if (dclPathM1D != UTL_VOID) {
            if ((dutCon & DUT_CONNECT_DCL_CON) == DUT_CONNECT_DCL_CON)
                *dclPathM1DItr = DIGITAL_DCL_TO_DUT;
            else
                *dclPathM1DItr = DIGITAL_ALL_PATHS;
        }
    }
}

// This test sets up to test the POST_UNLOAD in the GX1 VI driver. Force -1V, 5V, 15mA and measure -1V, 5V, and 15mA.
// To verify the TP Unload, purposely leaving channels connected and forcing voltage and current
// so that we can use Voltmeter to manually measure voltage on these channels' pogos.
// Or we can hook the Voltmeter and execute the command to display the voltage from the meter:
// /usr/local/natinst/ni4882/bin/gpibintctrl < /csc/proj/Phoenix/GPIB/HP34401/Meas_V_DC_addr20.txt
// FI channels    : DP_0, DP_64, DP_128, DP_6, DP_70, DP_134
// FV Neg channels: DP_59, DP_123, DP_187, DP_61, DP_125, DP_189
// FV Pos Channels: DP_3, DP_67, DP_131, DP_61, DP_125, DP_189
TEST(PostUnload)
{
    std::cout << std::endl << "----------- TEST(PostUnload) ------" << std::endl;

    using namespace LTXC::PHX_GX1::SEG1::STG;

    PinML pinsI("P000+P001");
    PinML pinsVneg("P030+P031");
    PinML pinsVpos("P032+P033");
    PinML pinsV(pinsVneg + pinsVpos);
    PinML pins(pinsV + pinsI);
    PinML pinsDcl("P034+P035");

    double const vForceNeg(-1.0); // -1V
    double const vForcePos(5.0);  // 5V
    double const iForce(15e-3);   // 15mA
    double const mvRange(5.0); 
    double const miRange(IRANGE_50mA);
    int const sample(10);
    double const meadDelay(10e-6);
    double const vTolNeg(0.10 * fabs(vForceNeg));
    double const vTolPos(0.10 * fabs(vForcePos));
    double const iTol(0.10 * fabs(iForce));
    VIConnectPathM1D pmuPathM1D(pins.GetNumPins());
    DigitalConnectPathM1D dclPathM1D(pinsDcl.GetNumPins());

    VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    readConnectState(pins, pmuPathM1D, UTL_VOID);
    CHECK_EQUAL(VI_TO_DUT, pmuPathM1D);

    DIGITAL.Connect(pinsDcl, DIGITAL_DCL_TO_DUT);
    readConnectState(pinsDcl, UTL_VOID, dclPathM1D);
    CHECK_EQUAL(DIGITAL_DCL_TO_DUT, dclPathM1D);

    VI.Force(pinsVneg, VI_FORCE_V, vForceNeg, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);
    VI.Force(pinsVpos, VI_FORCE_V, vForcePos, MAX_VFORCE_RANGE, MAX_ICLAMP_FORCEV);
    VI.Force(pinsI, VI_FORCE_I, iForce, IRANGE_50mA, DEFAULT_VCLAMP_POS, DEFAULT_VCLAMP_NEG);

    VI.StartMeasure(pinsV, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRange, sample, meadDelay);
    VI.StartMeasure(pinsI, VI_MEASURE_I, VI_MEASURE_AVERAGE, miRange, sample, meadDelay);
    VI.StartMeasure(pinsDcl, VI_MEASURE_V, VI_MEASURE_AVERAGE, mvRange, sample, meadDelay);

    // confirm the 15mA force by measuring current
    FloatM1D iMeasM1D;
    VI.ReadMeasureAverage(pinsI, iMeasM1D, iForce);
    CHECK_CLOSE(iForce, iMeasM1D, iTol);

    // confirm the -1V force by measuring voltage
    FloatM1D vMeasNegM1D;
    VI.ReadMeasureAverage(pinsVneg, vMeasNegM1D, vForceNeg);
    CHECK_CLOSE(vForceNeg, vMeasNegM1D, vTolNeg);

    // confirm the 5V force by measuring voltage
    FloatM1D vMeasPosM1D;
    VI.ReadMeasureAverage(pinsVpos, vMeasPosM1D, vForcePos);
    CHECK_CLOSE(vForcePos, vMeasPosM1D, vTolPos);
}
