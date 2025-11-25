//-----------------------------------------------------------------------------
// viMp1PpmuHUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the mp1_ppmu driver.
// Requires a tester with at least 1 MP1 board, in order to pass.
// 
// This is a 2 site program.
//
//   Pins                                 Unison Channels          Resistors
//   --------------------------------------------------------------------------------
//   pin1-2,pin7-8,pin31-32               0-3,12-15,60-63          50 Ohm to 0V
//   pin3,pin9,pin33                      4-5,16-17,64-65          500 Ohm to 0V
//   pin4,pin10,pin34                     6-7,18-19,66-67          5 KOhm to 0V
//   pin5,pin11,pin35                     8-9,20-21,68-69          50 KOhm to 0V
//   pin6,pin12,pin36                     10-11,22-23,70-71        500 KOhm to 0V
//   pin13-14,pin19-20,pin25-26,pin37-38  24-27,36-39,48-51,72-75  50 Ohm to 3.3V
//   pin15,pin21,pin27,pin39              28-29,40-41,52-53,76-77  500 Ohm to 3.3V
//   pin16,pin22,pin28,pin40              30-31,42-43,54-55,78-79  5 KOhm to 3.3V
//   pin17,pin23,pin29,pin41              32-33,44-45,56-57,80-81  50 KOhm to 3.3V
//   pin18,pin24,pin30,pin42              34-35,46-47,58-59,82-83  500 KOhm to 3.3V
//
//   PinGroups         Pins
//   --------------------------------------------------------------------------------
//   pgAll             "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
//                     pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
//                     pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36+
//                     pin37+pin38+pin39+pin40+pin41+pin42"
//   pgAllPos          "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
//                     pin31+pin32+pin33+pin34+pin35+pin36"
//   pgAllNeg          "pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
//                     pin25+pin26+pin27+pin28+pin29+pin30+pin37+pin38+pin39+pin40+pin41+pin42"
//   pgOdd             "pin1"
//   pgEven            "pin2"
//   pgRange40mA       "pin1+pin2+pin7+pin8+pin13+pin14+pin19+pin20+pin25+pin26+pin31+pin32+pin37+pin38"
//   pgRange4mA        "pin3+pin9+pin15+pin21+pin27+pin33+pin39"
//   pgRange400uA      "pin4+pin10+pin16+pin22+pin28+pin34+pin40"
//   pgRange40uA       "pin5+pin11+pin17+pin23+pin29+pin35+pin41"
//   pgRange4uA        "pin6+pin12+pin18+pin24+pin30+pin36+pin42"
//   pgRange40mAPos    "pin1+pin2+pin7+pin8+pin31+pin32"
//   pgRange40mANeg    "pin13+pin14+pin19+pin20+pin25+pin26+pin37+pin38"
//   pgRange4mAPos     "pin3+pin9+pin33"
//   pgRange4mANeg     "pin15+pin21+pin27+pin39"
//   pgRange400uAPos   "pin4+pin10+pin34"
//   pgRange400uANeg   "pin16+pin22+pin28+pin40"
//   pgRange40uAPos    "pin5+pin11+pin35"
//   pgRange40uANeg    "pin17+pin23+pin29+pin41"
//   pgRange4uAPos     "pin6+pin12+pin36"
//   pgRange4uANeg     "pin18+pin24+pin30+pin42"
// 
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

// Unison includes
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>

// Legacy Diamond includes
#include <CInstrumentManager.h>
#include <map>                               //    STL vector class
#include <vector>                            //    STL vector class

#include <unit_test/LtxUtso.h>

#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"

#include "../mp1_ppmu.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // setenv DEBUG_BITS <dec>
  typedef enum {
    DBG_VM        = 0x0001, // dec = 1
    DBG_LB        = 0x0002, // dec = 2
    DBG_ICLAMP    = 0x0004, // dec = 4
    DBG_VCLAMP    = 0x0008, // dec = 8
    DBG_VFVM      = 0x0010, // dec = 16
    DBG_IFVM      = 0x0020, // dec = 32
    DBG_VFIM      = 0x0040, // dec = 64
    DBG_IFIM      = 0x0080, // dec = 128
    DBG_DC        = 0x0100, // dec = 256
    DBG_IFR_IMR_IC= 0x0200, // dec = 512
    DBG_ALL       = DBG_VM     | // dec = 1023
                    DBG_LB     |
                    DBG_ICLAMP |
                    DBG_VCLAMP |
                    DBG_VFVM   |
                    DBG_IFVM   |
                    DBG_VFIM   |
                    DBG_IFIM   |
                    DBG_DC     |
                    DBG_IFR_IMR_IC
  } DBG_FIELDS;

  int getDebugBits() {
    static char * debugStr(::getenv("DEBUG_BITS"));
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
  }

  void Breakpoint (const char* BPName)
  {
    if (RunTime.BreakpointActive(BPName)) 
    {
      StringS UserStr = "At Breakpoint: ";
      UserStr += BPName;
      RunTime.Breakpoint(BPName, UserStr);
    }
  }

  double getIClampFromIRange(double iRange)
  {
    double iClamp(0.0);
    if (iRange <= IRANGE_4p096uA)
      iClamp = ICLAMP_4uA;
    else if (iRange <= IRANGE_40p96uA)
      iClamp = ICLAMP_40uA;
    else if (iRange <= IRANGE_409p6uA)
      iClamp = ICLAMP_400uA;
    else if (iRange <= IRANGE_4p096mA)
      iClamp = ICLAMP_4mA;
    else if (iRange <= IRANGE_40p96mA)
      iClamp = ICLAMP_40mA; 
    return iClamp;
  }

  enum { sourceSize = 2, rangeSize = 5 };

  const double GROUND_VOLTAGE(0.0);
  const double PULLUP_VOLTAGE(3.3);

  FloatM1D vmRefs[sourceSize][rangeSize];
  FloatM1D resRefs[sourceSize][rangeSize];
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6433, 0, 100))); // PPMU_Fixture
}

#if 1
TEST(TurnOn3p3V)
{
  //std::cout << "TurnOn3p3V" << std::endl;
  PinML pins("pgAll");
  utl_IPinML iPins(UTL_GetInternalPinML(pins));  // convert PinML to utl_IPinML
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
    reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3);
  }
}
#endif

// Below are test blocks categorized as in the syntax document
// Test the Config routines
TEST(Config)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  VI.SetConfig(pins, MAX_VOLTAGE, MAX_IRANGE, VI_CONFIG_CONTINUOUS);
  CHECK_EQUAL(MAX_VOLTAGE, VI.GetConfigV(pins));
  CHECK_EQUAL(MAX_IRANGE, VI.GetConfigI(pins));
  CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins));
}

#if 1
// Digital pins are one-based
TEST(DigitalPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {0, 1}, {2, 3} };
  PinM pin("pin1");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  //std::cout << "MP1 GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pin1+pin2");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    //std::cout << "MP1 GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {0, 1, 2, 3};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    //std::cout << "MP1 GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}
#endif

#if 1
// Below are test blocks categorized as in the syntax document
// Test the Connect routines
TEST(Connect)
{
  // run both on simulator and tester
  // test using pinlist
  PinML pins("pgAll");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 4 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM, VI_MODE_LOCAL };
  VI_CONNECT_MODE expModes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_LOCAL };

  VI.Initialize(pins);

  for (int pdx = 0; pdx < VIConnectPathSize; ++pdx) {
    for (int mdx = 0; mdx < VIConnectModeSize; ++mdx) {
      // test VI.Connect(PinML, path, mode)
      Breakpoint("Before_Connect");
      VI.Connect(pins, paths[pdx], modes[mdx]);
      Breakpoint("After_Connect");
      CHECK_EQUAL(paths[pdx], VI.GetConnectPath(pins));
      CHECK_EQUAL(expModes[mdx], VI.GetConnectMode(pins));
      // test VI.ConnectDZ(PinML, mode)
      if (modes[mdx] != VI_MODE_VM) {
        VI.ConnectDZ(pins, modes[mdx]);
        CHECK_EQUAL(expModes[mdx], VI.GetConnectDZMode(pins));
      }
    }
  }

  // test Disconnect
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));

  // Test multiple site values
  VIConnectPathM1D pathM1D(pins.GetNumPins());
  VIConnectModeM1D modeM1D(pins.GetNumPins());
  VIConnectModeM1D expModeM1D(pins.GetNumPins());
  pathM1D[SITE_1] = VI_TO_DUT;
  pathM1D[SITE_2] = VI_TO_DUT;
  modeM1D[SITE_1] = VI_MODE_LOCAL;
  modeM1D[SITE_2] = VI_MODE_REMOTE;
  expModeM1D[SITE_1] = VI_MODE_LOCAL;
  expModeM1D[SITE_2] = VI_MODE_LOCAL;

  // test VI.Connect(PinM, path, mode) for multiple site values
  VI.Connect(pins, pathM1D, modeM1D);
  // test VI.ConnectDZ(PinM, mode) for multiple site values
  VI.ConnectDZ(pins, modeM1D);
  CHECK_EQUAL(pathM1D, VI.GetConnectPath(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectMode(pins));
  CHECK_EQUAL(expModeM1D, VI.GetConnectDZMode(pins));

  // test Disconnect to restore the pin's setup to default
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Disconnect(pins);
  Breakpoint("After_Disconnect");
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
  CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(pins));
}
#endif

#if 1
// Test the Clamp/Force routines
TEST(Force)
{
  // run both on simulator and tester

  // test using pinlist
  PinML pins("pgAll");

  int const forceControlLen(6);
  VIForceControlS forceControls[forceControlLen] = {
    VI_FORCE_APPLY,
    VI_FORCE_CONNECT,
    VI_FORCE_ENABLE,
    VI_FORCE_REMOVE,
    VI_FORCE_DISABLE,
    UTL_VOID};

  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID;

  // Test forcing voltage for scalar values
  {
    int const vrangeLen = 3;
    double vforces[vrangeLen] =   {-1.0, 0.0,  3.0 };
    double vrangeshw[vrangeLen] = { 3.5, 3.5,  3.5 };
    int const iclampLen = 1;
    double iclamps[iclampLen] = {MAX_ICLAMP};
    double iclampshw[iclampLen] = {MAX_ICLAMP};

    for (int vdx = 0; vdx < vrangeLen; ++vdx) {
      double force = vforces[vdx];
      double const range(fabs(force) + 0.4);
      double rangehw = vrangeshw[vdx];
      VI.SetClampsI (pins, iclamps[0]);
      VI.ForceV(pins, force);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      // Test ForceV(PinML, FloatM1D, FloatM1D)
      VI.SetClampsI (pins, iclamps[0], -iclamps[0]);
      VI.ForceV(pins, force, range);
      CHECK_EQUAL(force, VI.GetForceV(pins));
      CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      CHECK_EQUAL(iclamps[0], VI.GetClampImax(pins));
      CHECK_EQUAL(-iclamps[0], VI.GetClampImin(pins));

      // since the force range is not symetrical, we only can test a negative
      // force if the force is bigger than 0 and less than or equal to 4.4.
      if (force > 0 && force <= 1.5) {
        VI.ForceV(pins, -force, -force - 0.4);
        CHECK_EQUAL(-force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
      }

      for (int idx = 0; idx < iclampLen; ++idx) {
	
        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx]);
        CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
        CHECK_EQUAL(force, VI.GetForceV(pins));
        CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
        CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
        CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));

        for (int jdx = 0; jdx < iclampLen; ++jdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
          VI.Force(pins, VI_FORCE_V, force, range, iclamps[idx], -iclamps[jdx]);
          CHECK_EQUAL(force, VI.GetForceV(pins));
          CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
          CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
          CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));

          for (int kdx = 0; kdx < forceControlLen; ++kdx) {
            // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
            VI.Force(
              pins,
              VI_FORCE_V,
              force,
              range, // voltage force range
              MAX_IRANGE, // current measure range
              iclamps[idx],
              -iclamps[jdx],
              forceControls[kdx]);
            CHECK_EQUAL(force, VI.GetForceV(pins));
            CHECK_EQUAL(rangehw, VI.GetForceVRange(pins));
            CHECK_EQUAL(iclampshw[idx], VI.GetClampImax(pins));
            CHECK_EQUAL(-iclampshw[idx], VI.GetClampImin(pins));
          }
        }
      }
    }
  }

  // Test forcing voltage for multisite values
  {
    FloatM1D vforceM1D(pins.GetNumPins());
    FloatM1D vrangeM1D(pins.GetNumPins());
    FloatM1D irangeM1D(pins.GetNumPins());
    FloatM1D iclampM1D(pins.GetNumPins());
    vforceM1D[SITE_1] = 1.5;
    vforceM1D[SITE_2] = 3.5;
    vrangeM1D[SITE_1] = 3.4;
    vrangeM1D[SITE_2] = 3.5;
    irangeM1D[SITE_1] = 0.024;
    irangeM1D[SITE_2] = 0.025;
    iclampM1D[SITE_1] = 0.025;
    iclampM1D[SITE_2] = 0.024;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceV(PinML, FloatM1D)
    VI.SetClampsI(pins, iclampM1D);
    VI.ForceV(pins, vforceM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));

    // Test ForceV(PinML, FloatM1D, FloatM1D)
    VI.ForceV(pins, vforceM1D, vrangeM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_V, vforceM1D, vrangeM1D, iclampM1D, -iclampM1D);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_V,
      vforceM1D,
      vrangeM1D, // voltage force range
      irangeM1D, // current measure range
      iclampM1D,
      -iclampM1D,
      forceControl);
    CHECK_EQUAL(vforceM1D, VI.GetForceV(pins));
    CHECK_EQUAL(MAX_VFORCE_RANGE, VI.GetForceVRange(pins));
    CHECK_EQUAL(ICLAMP_40mA, VI.GetClampImax(pins));
    CHECK_EQUAL(-ICLAMP_40mA, VI.GetClampImin(pins));
  }

  // Test forcing current for scalar values
  {
    int const irangeLen = 5;
    double iforces[irangeLen] =   {2e-6,     22e-6,    240e-6,   3e-3,     30e-3};
    double irangeshw[irangeLen] = {4.096e-6, 40.96e-6, 409.6e-6, 4.096e-3, MAX_IRANGE};
    double expectForces[irangeLen] = {IMIN_4p096mA, IMIN_4p096mA, 240e-6,   3e-3,     30e-3};
    double expectRanges[irangeLen] = {4.096e-3,     4.096e-3,     4.096e-3, 4.096e-3, MAX_IRANGE};
    for (int idx = 0; idx < irangeLen; ++idx) {
      double force = iforces[idx];
      double rangehw = irangeshw[idx];
      double expectForce = expectForces[idx];
      double expectRange = expectRanges[idx];

      // Test SetClampsV and ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, DEFAULT_MAX_VCLAMP, DEFAULT_MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(DEFAULT_MAX_VCLAMP, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, 2.5, UTL_VOID);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(DEFAULT_MIN_VCLAMP, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, UTL_VOID, -1.1);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      // Test SetClampsV and ForceI (PinML, FloatM1D)
      VI.SetClampsV(pins, utlVoidM1D, utlVoidM1D);
      VI.ForceI(pins, force, rangehw);
      CHECK_EQUAL(expectForce, VI.GetForceI(pins));
      CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      CHECK_EQUAL(2.5, VI.GetClampVmax(pins));
      CHECK_EQUAL(-1.1, VI.GetClampVmin(pins));

      Breakpoint("After_ForceI_ClampV");

      if (force) { // no need to test -0, it is the same as 0
        VI.ForceI(pins, -force);
        CHECK_EQUAL(-expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
      }
      for (int vdx = 1; --vdx >= 0;) { // inverse: no clampV restore
        int jdx = (vdx == 0 && idx == irangeLen - 2) ? irangeLen - 1 : idx;
        force = iforces[jdx];
        rangehw = irangeshw[jdx];
        double expectForce = expectForces[jdx];
        double expectRange = expectRanges[jdx];

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 1.0);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(1.0, VI.GetClampVmax(pins));
        CHECK_EQUAL(-1.0, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.9, -0.9);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.9, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, 0.5, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.9, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, -0.6);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
        VI.Force(pins, VI_FORCE_I, force, force + 10e-9, UTL_VOID, UTL_VOID);
        CHECK_EQUAL(expectForce, VI.GetForceI(pins));
        CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
        CHECK_EQUAL(0.5, VI.GetClampVmax(pins));
        CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));

        for (int kdx = 0; kdx < forceControlLen; ++kdx) {
          // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
          VI.Force(
            pins,
            VI_FORCE_I,
            force,
            force + 10e-9, // current force range
            3.5,           // voltage measure range
            3.4,
            UTL_VOID,
            forceControls[kdx]);

          CHECK_EQUAL(expectForce, VI.GetForceI(pins));
          CHECK_EQUAL(expectRange, VI.GetForceIRange(pins));
          CHECK_EQUAL(3.4, VI.GetClampVmax(pins));
          CHECK_EQUAL(-0.6, VI.GetClampVmin(pins));
        }
      }
    }
  }

  // Test forcing current for multsite values
  {
    int const numOfPins(pins.GetNumPins());
    FloatM1D iforceM1D(numOfPins);
    FloatM1D irangeM1D(numOfPins);
    FloatM1D vrangeM1D(numOfPins);
    FloatM1D vclampM1D(numOfPins);
    iforceM1D[SITE_1] = 2.2e-6;
    iforceM1D[SITE_2] = 25e-3;
    irangeM1D[SITE_1] = 4.096e-6;
    irangeM1D[SITE_2] = MAX_IRANGE;
    vrangeM1D[SITE_1] = MAX_VFORCE_RANGE;
    vrangeM1D[SITE_2] = MAX_VFORCE_RANGE;
    vclampM1D[SITE_1] = 1.06;
    vclampM1D[SITE_2] = 1.09;
    FloatM1D iExpectForceM1D(numOfPins);
    FloatM1D iExpectRangeM1D(numOfPins);
    iExpectForceM1D[SITE_1] = IMIN_4p096mA;
    iExpectForceM1D[SITE_2] = 25e-3;
    iExpectRangeM1D[SITE_1] = IRANGE_4p096mA;
    iExpectRangeM1D[SITE_2] = MAX_IRANGE;
    VIForceControlS forceControl(VI_FORCE_APPLY);

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.SetClampsV(pins, vclampM1D, -vclampM1D);
    VI.ForceI(pins, iforceM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    // Test ForceI(PinML, FloatM1D, FloatM1D)
    VI.ForceI(pins, iforceM1D, irangeM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D)
    // Cannot test this VI statement since the vclamp is not symetrical
    //VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D);

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D)
    VI.Force(pins, VI_FORCE_I, iforceM1D, irangeM1D, vclampM1D, -vclampM1D);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));

    // Test Force(PinML, VIForceTypeS, FloatM1D, FloatM1D, FloatM1D, FloatM1D, VIForceControlS)
    VI.Force(
      pins,
      VI_FORCE_I,
      iforceM1D,
      irangeM1D, // voltage force range
      vrangeM1D, // current measure range
      vclampM1D,
      -vclampM1D,
      forceControl);
    CHECK_EQUAL(iExpectForceM1D, VI.GetForceI(pins));
    CHECK_EQUAL(iExpectRangeM1D, VI.GetForceIRange(pins));
    CHECK_EQUAL(vclampM1D, VI.GetClampVmax(pins));
    CHECK_EQUAL(-vclampM1D, VI.GetClampVmin(pins));
  }

  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
TEST(ForceNearZeroAmp)
{
  // test using pinlist
  PinML pins("pgAll");

  int const irangeLen = 5;
  int const iforcePerRangeLen = 7; 
  double irangeshw[irangeLen] = {
     4.096e-6,
     40.96e-6,
     409.6e-6,
     4.096e-3,
     MAX_IRANGE};
  double iExpectRanges[irangeLen] = {
     4.096e-3,
     4.096e-3,
     4.096e-3,
     4.096e-3,
     MAX_IRANGE};
  double iforces[irangeLen][iforcePerRangeLen] = {
    {-2e-6,   -102.4e-9, -10.24e-9,  0.0,      10.24e-9,  102.4e-9, 2e-6  },
    {-22e-6,  -1.024e-6, -0.1024e-6, 0.0,      0.1024e-6, 1.024e-6, 22e-6 },
    {-240e-6, -10.24e-6, -1.024e-6,  0.0,      1.024e-6,  10.24e-6, 240e-6},
    {-3e-3,   -102.4e-6, -10.24e-6,  0.0,      10.24e-6,  102.4e-6, 3e-3  },
    {-30e-3,  -1.024e-3, -0.1024e-3, 0.0,      0.1024e-3, 1.024e-3, 30e-3 }};
  double iexpects[irangeLen][iforcePerRangeLen] = {
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-102.4e-6, -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 102.4e-6 },
    {-240e-6,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 240e-6   },
    {-3e-3,   -102.4e-6, -102.4e-6,  102.4e-6, 102.4e-6,  102.4e-6, 3e-3  },
    {-30e-3,  -1.024e-3, -1.024e-3,  1.024e-3, 1.024e-3,  1.024e-3, 30e-3 }};

  for (int rangeIdx = 0; rangeIdx < irangeLen; ++rangeIdx) {
    double rangehw = irangeshw[rangeIdx];
    double expectRange = iExpectRanges[rangeIdx];
    for (int forceIdx = 0; forceIdx < iforcePerRangeLen; ++forceIdx) {
      double force = iforces[rangeIdx][forceIdx];
      double expect = iexpects[rangeIdx][forceIdx];

      // Test ForceI(PinML, FloatM1D)
      VI.SetClampsV(pins, MAX_VCLAMP, MIN_VCLAMP);
      VI.ForceI(pins, force, rangehw);
      CHECK_CLOSE(expect, VI.GetForceI(pins), 1e-10);
      CHECK_CLOSE(expectRange, VI.GetForceIRange(pins), 1e-10);
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: voltage meter with CPU trigger
TEST(VMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  double vExpects[sourceSize] =  { GROUND_VOLTAGE, PULLUP_VOLTAGE };
  double resolutions[sourceSize] = {200e-3, 500e-3};
  double resistors[rangeSize] = {
     50,
     500,
     5000,
     50000,
     500000 };
  double const vmRange(3.5); 
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  int const measSample(512);
  MEASURE_METHOD const measMethod(MEASURE_SERIAL);

  VI.SetTimeout(1.0); // 1 sec

  bool isFirst(true);
  delayMgr.Wait(10e-3);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    double const resolutionVal(resolutions[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) {
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
  
      // Initialize Clamp/Force
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

      VI.Gate(measPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_VM);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      // use for debugging
      if (getDebugBits() & DBG_VM) {
        std::cout << "\nVMTest: measPins = " << measPins
          << ", source = " << source
          << ", resistor = " << resistors[rangeIdx]
          << std::endl;
      }

      double const expectedVal(isSim() ? 0.0 : vExpects[sourceIdx]);

      VI.SetMeasureMethod(measMethod);
      CHECK_EQUAL(measMethod, VI.GetMeasureMethod()); 

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_V,
        VI_MEASURE_AVERAGE,
        vmRange,
        measSample,
        10e-6);
      CHECK_EQUAL(false, VI.Wait(measPins));

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID;
      FloatM1D & Results(vmRefs[sourceIdx][rangeIdx]);     
      UnsignedM1D UnsignedResults;

      // read measure
      VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
      CHECK_EQUAL(1, UnsignedResults );
      VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

      // use for debugging
      if (getDebugBits() & DBG_VM) {
        int numPins(measPins.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
          std::cout << "expect = " << expectedVal
            << ", S1 meas = " <<  Results[SITE_1][i] 
            << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
        }
      }

      CHECK_CLOSE(expectedVal, Results, resolutionVal);

      if (isFirst) {
        // testing for timeout with 1 uS
        VI.SetTimeout(1e-6);
        VI.StartMeasure(
          measPins,
          VI_MEASURE_V,
          VI_MEASURE_AVERAGE,
          vmRange,
          measSample * 2, // to guarantee the timeout on fast CPU
          10e-6);
        BoolM1D waitStatus(VI.Wait(measPins));
        //CHECK_EQUAL(isSim() ? false : true, waitStatus);
        VI.SetTimeout(1.0); // set back to 1 sec
        isFirst = false;
      }
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
// Test loadboard: force voltage and measure current to test each resistor
TEST(Loadboard)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);
  // run both on simulator and tester

  enum { size = 42 };
  const char * pinNames[size] = {
    "pin1",  "pin2",  "pin3",  "pin4",  "pin5",  "pin6",  
    "pin7",  "pin8",  "pin9",  "pin10", "pin11", "pin12",
    "pin13", "pin14", "pin15", "pin16", "pin17", "pin18",
    "pin19", "pin20", "pin21", "pin22", "pin23", "pin24",
    "pin25", "pin26", "pin27", "pin28", "pin29", "pin30",
    "pin31", "pin32", "pin33", "pin34", "pin35", "pin36",
    "pin37", "pin38", "pin39", "pin40", "pin41", "pin42"
  };
  const char * chans[size] = {
    "0,1",   "2,3",   "4,5",   "6,7",   "8,9",   "10,11",
    "12,13", "14,15", "16,17", "18,19", "20,21", "22,23",
    "24,25", "26,27", "28,29", "30,31", "32,33", "34,35",
    "36,37", "38,39", "40,41", "42,43", "44,45", "46,47",
    "48,49", "50,51", "52,53", "54,55", "56,57", "58,59",
    "60,61", "62,63", "64,65", "66,67", "68,69", "70,71",
    "72,73", "74,75", "76,77", "78,79", "80,81", "82,83"
  };
  const char * portNames[size] = {
    "pe-0",  "pe-0",  "pe-0",  "pe-0",  "pe-0",  "pe-0",
    "pe-1",  "pe-1",  "pe-1",  "pe-1",  "pe-1",  "pe-1",
    "pe-2",  "pe-2",  "pe-2",  "pe-2",  "pe-2",  "pe-2", 
    "pe-3",  "pe-3",  "pe-3",  "pe-3",  "pe-3",  "pe-3",
    "pe-4",  "pe-4",  "pe-4",  "pe-4",  "pe-4",  "pe-4", 
    "pe-5",  "pe-5",  "pe-5",  "pe-5",  "pe-5",  "pe-5",
    "pe-6",  "pe-6",  "pe-6",  "pe-6",  "pe-6",  "pe-6"
  };
  int const signs[size]     = {
     1,       1,       1,       1,       1,       1,
     1,       1,       1,       1,       1,       1,
    -1,      -1,      -1,      -1,      -1,      -1,
    -1,      -1,      -1,      -1,      -1,      -1,
    -1,      -1,      -1,      -1,      -1,      -1,
     1,       1,       1,       1,       1,       1,
    -1,      -1,      -1,      -1,      -1,      -1 
  };
  double const resVals[size]  = {
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,
    50,      50,      500,     5000,    50000,   500000,     
    50,      50,      500,     5000,    50000,   500000
  };
  double const vForces[size]  = {
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65,
    1.65,    1.65,    1.70,    1.75,    1.80,    1.65
  };
  double const imRanges[size] = {
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6,
    40e-3,   40e-3,   4e-3,    400e-6,  40e-6,   4e-6
  };
  int const samples[size]     = {
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024,
    512,     512,     512,     1024,    1024,    1024 
  };
  const char * resNames[size] = {
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K",
    "50",   "50",     "500",   "5K",    "50K",  "500K"
  };
  double const vfRange(3.5);
  double const vmRange(3.5);

  VI.SetTimeout(10.0); // 1 sec

  // I. Validate each resistor on the loadboard

  // test using pinlist
  for (int idx = 0; idx < size; ++idx) {
    PinM const pin(pinNames[idx]);
    int const sign(signs[idx]);
    double const vForce(vForces[idx]);
    double const imRange(imRanges[idx]);
    double const resistorVal(resVals[idx]);
    int const measSample(samples[idx]);

    // Initialize Clamp/Force
    VI.Force(pin, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
    VI.Force(pin, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);
    VI.Gate(pin, VI_GATE_OFF_LOZ); // force voltage to 0 V also

    VI.Connect(pin, VI_TO_DUT, VI_MODE_VM);
    VI.ConnectDZ(pin, VI_MODE_LOCAL);
    VI.Gate(pin, VI_GATE_ON);
    VI.InitializeMeasure(pin);

    VI.SetMeasureMethod(MEASURE_SERIAL);

    VI.StartMeasure(
      pin,
      VI_MEASURE_V,
      VI_MEASURE_AVERAGE,
      vmRange,
      measSample,
      10e-6);
    CHECK_EQUAL(false, VI.Wait(pin));

    // read measure count and average
    FloatM1D utlVoidM1D(1);
    utlVoidM1D = UTL_VOID; 
    FloatM1D Results;
    FloatM1D Refs;
    UnsignedM1D UnsignedResults;
    VI.ReadMeasureCount(pin, UnsignedResults, utlVoidM1D);
    CHECK_EQUAL(1, UnsignedResults);
    VI.ReadMeasureAverage(pin, Refs, utlVoidM1D);

    double const resolution(resistorVal * 0.20); // 20 % resolution

    if (getDebugBits() & DBG_LB)
      std::cout << "pin= " << pinNames[idx]
        << ", port= " << portNames[idx]
        << ", chan= " << chans[idx]
        << ", vForce= " << vForce 
        << " V, ResistorName= " << resNames[idx] 
        << ", ResistorVal= " << resistorVal 
        << " Ohm, vfRange= " << vfRange 
        << " V, imRange= " << imRange
        << " A, source = " << (sign >= 0 ? 1 : 0)
        << ", S1 ref = " <<  Refs[SITE_1][0]
        << " V, S2 ref = " <<  Refs[SITE_2][0]
        << " V"
        << std::endl;
  
    VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);

    // Clamp/Force setup
    VI.Force(pin, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP, MIN_ICLAMP);
    delayMgr.Wait(100e-3);
      
    Breakpoint("After_ForceV");
      
    // start measure
    VI.StartMeasure(
      pin,
      VI_MEASURE_I,
      VI_MEASURE_AVERAGE,
      imRange,
      measSample,
      10e-6);
    CHECK_EQUAL(false, VI.Wait(pin));

    // read measure count and average
    VI.ReadMeasureCount(pin, UnsignedResults, utlVoidM1D);
    CHECK_EQUAL(1, UnsignedResults);
    VI.ReadMeasureAverage(pin, Results, utlVoidM1D);

    if (getDebugBits() & DBG_LB)
      std::cout << "expect = " << resistorVal
        << ", S1 meas = " <<  Results[SITE_1][0]
        << ", S1 Res = " << ((vForce - Refs[SITE_1][0]) / Results[SITE_1][0])
        << " Ohms, S2 meas = " <<  Results[SITE_2][0]
        << ", S2 Res = " << ((vForce - Refs[SITE_2][0]) / Results[SITE_2][0])
        << " Ohms" << std::endl;
    CHECK_CLOSE(resistorVal, (vForce - Refs) / Results, resolution);

    VI.ForceV(pin, 0.0);
    VI.Disconnect(pin);
    VI.Gate(pin, VI_GATE_OFF_LOZ); // include force 0V
  }

  // II. save the resistor values to be used by the following tests: VFIMTest, IFVMTest, ...

  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};

  double iRanges[sourceSize][rangeSize] = {
    {40e-3, 
    4e-3,
    400e-6,
    40e-6,
    4e-6},
    {40e-3, 
    4e-3,
    400e-6,
    40e-6,
    4e-6}};

  double expectResVals[sourceSize][rangeSize] = {
    {50,
    500,
    5000,
    50000,
    500000},
    {50,
    500,
    5000,
    50000,
    500000}};

  int const measSample(512);
  double const vForce(1.65);

  VI.SetTimeout(1.0); // 1 sec

  delayMgr.Wait(10e-3);

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) {
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);
      double const imRange(iRanges[sourceIdx][rangeIdx]);
      double const resistorVal(expectResVals[sourceIdx][rangeIdx]);
      FloatM1D & Resistors(resRefs[sourceIdx][rangeIdx]); // calculated resistor values to be saved
      FloatM1D & VmRefs(vmRefs[sourceIdx][rangeIdx]);  
      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
      UnsignedM1D UnsignedResults;
      FloatM1D Results;

      // Initialize Clamp/Force
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

      VI.Gate(measPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_REMOTE);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      // Clamp/Force setup
      VI.Force(measPins, VI_FORCE_V, vForce, vfRange, MAX_ICLAMP, MIN_ICLAMP);

      // start measure
      VI.StartMeasure(
        measPins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        imRange,
        measSample,
        10e-6);
      CHECK_EQUAL(false, VI.Wait(measPins));

      // read measure count and average
      VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
      CHECK_EQUAL(1, UnsignedResults);
      VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

      Resistors = (vForce - VmRefs) / Results;

      if (getDebugBits() & DBG_LB) {
        int numPins(measPins.GetNumPins());
        for (int i = 0; i < numPins; ++i) {
          std::cout << "expect = " << resistorVal
            << ", S1 Res = " << Resistors[SITE_1][i]
            << " Ohms, S2 Res = " << Resistors[SITE_2][i]
            << " Ohms" << std::endl;
        }
      }
      VI.ForceV(measPins, 0.0);
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
TEST(IFRangeIMRangeIClampDependency)
{
  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  PinML const pins("pgRange40mAPos");

  // Invalid measure value
  VI.SetInvalidMeasureValue(pins, 2e32);
  CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(pins));
  FloatM1D utlVoidM1D(pins.GetNumPins());
  utlVoidM1D = UTL_VOID; 
  
  VI.SetTimeout(1.0); // 1 sec
  
  // Initialize Clamp/Force
  VI.Force(pins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
  VI.Force(pins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  VI.Gate(pins, VI_GATE_ON);

  VI.InitializeMeasure(pins);

  double const percent(0.35); // 35 % of expected value
  double force = 3e-3; // 3 mA
  double frange = IRANGE_4p096mA;
  double iClamp(getIClampFromIRange(frange));
  double clamp = 1.85; // 1.85 V
  double mrange = 3.5; // 3.5 V
  double resistor = 50.0; // 50 Ohms
  unsigned int samples = 512;
  double expectedVal(isSim() ? 0.0 : force * resistor);
  double resolutionVal(fabs(expectedVal) * percent);
  FloatM1D Results;
  int numPins(pins.GetNumPins());

  // Clamp/Force setup
  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    clamp,
    UTL_VOID);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(frange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i] 
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  iClamp = getIClampFromIRange(frange);
  VI.SetMeasureIRange(pins, IRANGE_4p096mA);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_40p96mA;
  iClamp = getIClampFromIRange(frange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(frange);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  force = 1.75; // 1.75 V
  frange = 3.0; // 3.0 V
  clamp = 40e-3; // 40 mA
  expectedVal = (isSim() ? 0.0 : force / resistor);
  resolutionVal = fabs(expectedVal) * percent;
  
  iClamp = getIClampFromIRange(IRANGE_4p096mA);
  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  mrange = IRANGE_40p96mA;
  iClamp = getIClampFromIRange(mrange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_I,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(mrange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "A, S1 meas = " <<  Results[SITE_1][i] 
        << "A, S2 meas = " <<  Results[SITE_2][i]
        << "A" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  iClamp = getIClampFromIRange(IRANGE_409p6uA);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(IRANGE_4p096mA, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(3e-3, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(DEFAULT_IRANGE);
  VI.Initialize(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_40p96mA);
  VI.Force(
    pins,
    VI_FORCE_V,
    force,
    frange,
    clamp,
    -clamp);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(IRANGE_409p6uA);
  VI.SetMeasureIRange(pins, IRANGE_409p6uA);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(IRANGE_409p6uA, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(DEFAULT_IRANGE);
  VI.InitializeMeasure(pins);
  CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_IRANGE, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(DEFAULT_CURRENT, VI.GetForceI(pins), 1e-10);

  force = 3.5e-3; // 3.5 mA
  frange = IRANGE_4p096mA;
  mrange = 3.5; // 3.5 V
  expectedVal = isSim() ? 0.0 : force * resistor;
  resolutionVal = fabs(expectedVal) * percent;

  iClamp = getIClampFromIRange(frange);
  VI.Force(
    pins,
    VI_FORCE_I,
    force,
    frange,
    2.0,
    -1.2);
  delayMgr.Wait(0.001);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  iClamp = getIClampFromIRange(frange);
  VI.StartMeasure(
    pins,
    VI_MEASURE_V,
    VI_MEASURE_AVERAGE,
    mrange,
    samples,
    10e-6);
  CHECK_EQUAL(false, VI.Wait(pins));
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
  if (getDebugBits() & DBG_IFR_IMR_IC) {
    std::cout << "IFRangeIMRangeIClampDependency:" << std::endl;
    for (int i = 0; i < numPins; ++i) {
      std::cout << "expect = " << expectedVal
        << "V, S1 meas = " <<  Results[SITE_1][i] 
        << "V, S2 meas = " <<  Results[SITE_2][i]
        << "V" << std::endl;
    }
  }
  CHECK_CLOSE(expectedVal, Results, resolutionVal);

  iClamp = getIClampFromIRange(frange);
  VI.SetMeasureIRange(pins, IRANGE_4p096mA);
  CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pins));
  CHECK_CLOSE(frange, VI.GetForceIRange(pins), 1e-10);
  CHECK_CLOSE(frange, VI.GetMeasureIRange(pins), 1e-10);
  CHECK_CLOSE(iClamp, VI.GetClampImax(pins), 1e-10);
  CHECK_CLOSE(-iClamp, VI.GetClampImin(pins), 1e-10);
  CHECK_CLOSE(force, VI.GetForceI(pins), 1e-10);

  VI.ForceI(pins, 0.0);
  VI.ForceV(pins, 0.0);
  VI.Disconnect(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure current to test current clamps
TEST(CurrentClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 6, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { 0.65,    1.8,     2.4,     3.5,    -0.7,    -0.8 },
    { 0.65,    1.8,     2.4,     3.5,    -0.7,    -0.8 },
    { 0.65,    1.8,     2.4,     3.5,    -0.7,    -0.8 },
    { 0.65,    1.8,     2.4,     3.5,    -0.7,    -0.8 },
    { 0.65,    1.8,     2.4,     3.5,    -0.7,    -0.8 }},
    {
    { -0.5,    0.5,     1.8,     2.0,     2.5,     3.5 },
    { -0.5,    0.5,     1.8,     2.0,     2.5,     3.5 },
    { -0.5,    0.5,     1.8,     2.0,     2.5,     3.5 },
    { -0.5,    0.5,     1.8,     2.0,     2.5,     3.5 },
    { -0.5,    0.5,     1.8,     2.0,     2.5,     3.5 }}
    };
  double imRanges[sourceSize][rangeSize][vforceSize] = {
    {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }},
    {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    { 400e-6,  400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }}
    };
  double iClamps[sourceSize][rangeSize][vforceSize] = {
    {
    { 6.5e-3,  18e-3,   24e-3,   30e-3,   9e-3,    10e-3  },
    { 6.5e-4,  18e-4,   24e-4,   30e-4,   9e-4,    10e-4  },
    { 6.5e-5,  18e-5,   24e-5,   30e-5,   9e-5,    10e-5  },
    { 6.5e-6,  18e-6,   24e-6,   30e-6,   9e-6,    10e-6  },
    { 6.5e-7,  18e-7,   24e-7,   30e-7,   9e-7,    10e-7  }},
    {
    { 24e-3,   22e-3,   20e-3,   15e-3,   10e-3,   4e-3   },
    { 24e-4,   22e-4,   20e-4,   15e-4,   10e-4,   4e-4   },
    { 24e-5,   22e-5,   20e-5,   15e-5,   10e-5,   4e-5   },
    { 24e-6,   22e-6,   20e-6,   15e-6,   10e-6,   4e-6   },
    { 24e-7,   22e-7,   20e-7,   15e-7,   10e-7,   4e-7   }}
    };
  double expectedVals[sourceSize][rangeSize][vforceSize] = {
    {
    // no-cl   no-cl    cl       cl       no-cl    no-cl
    { 13e-3,   36e-3,   44e-3,   44e-3,  -14e-3,  -16e-3  },
    { 13e-4,   36e-4,   4.4e-3,  4.4e-3, -14e-4,  -16e-4  },
    { 13e-5,   36e-5,   444e-6,  444e-6, -14e-5,  -16e-5  },
    { 13e-6,   36e-6,   44e-6,   44e-6,  -14e-6,  -16e-6  },
    { 13e-7,   36e-7,   4.4e-6,  4.4e-6, -14e-7,  -16e-7  }},
    {
    // cl      cl       no-cl    no-cl    no-cl    no-cl
    {-55e-3,  -55e-3,  -30e-3,  -26e-3,  -16e-3,   4e-3   },
    {-5.5e-3, -5.5e-3, -30e-4,  -26e-4,  -16e-4,   4e-4   },
    {-555e-6, -555e-6, -30e-5,  -26e-5,  -16e-5,   4e-5   },
    {-55e-6,  -55e-6,  -30e-6,  -26e-6,  -16e-6,   4e-6   },
    {-5.5e-6, -5.5e-6, -30e-7,  -26e-7,  -16e-7,   4e-7   }}
    };
  double resolutions[rangeSize] = { // 1.5 of the spec limits
    3.2 * 10e-3,
    1.5 * 2e-3,
    1.5 * 200e-6,
    1.5 * 20e-6,
    1.5 * 2e-6 };
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 3.5,     3.5,     3.5,     3.5,     3.5,     3.5  };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANegIClamps", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) {
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));

      // Initialize Clamp/Force
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);
 
      VI.Gate(measPins, VI_GATE_OFF_LOZ);
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[sourceIdx][rangeIdx][forceIdx]);
          double const iClamp(iClamps[sourceIdx][rangeIdx][forceIdx]);
          if (vForce <= -1.0 && imRanges[sourceIdx][rangeIdx][forceIdx] >= 40e-3)
            continue;

          // use for debugging
          if (getDebugBits() & DBG_ICLAMP) {
            std::cout << "CurrentClamps: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", iMaxClamp = " << iClamp
              << ", iMinClamp = " << (-iClamp)
              << ", source = " << source
              << ", resistor = " << resistors[rangeIdx] << std::endl;
          }

          // Clamp/Force setup
          VI.Force(
            measPins,
            VI_FORCE_V,
            vForce,
            vfRanges[forceIdx],
            iClamp,
            -iClamp);
          delayMgr.Wait(0.1);
          double const expectedVal(isSim() ? 0.0 : (expectedVals[sourceIdx][rangeIdx][forceIdx]));
          double const resolutionVal(resolutions[rangeIdx]);

          VI.InitializeMeasure(measPins);

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_I,
              VI_MEASURE_AVERAGE,
                imRanges[sourceIdx][rangeIdx][forceIdx],
                measSamples[sampleIdx],
                10e-6);
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D ResultsUnsigned;

            // read measure
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
            VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
            CHECK_EQUAL(1, ResultsUnsigned);
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

            // use for debugging
            if (getDebugBits() & DBG_ICLAMP) {
              int numPins(measPins.GetNumPins());
              for (int i = 0; i < numPins; ++i) {
                std::cout << "expect = " << expectedVal
                  << ", S1 meas = " <<  Results[SITE_1][i] 
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
            }
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
        }
      }
      VI.ForceV(measPins, 0.0);
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: force current and measure voltage to test voltage clamps
TEST(VoltageClamps)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 1, measMethodSize = 1, vcRangeSize = 2 };
  double iForces[sourceSize][vcRangeSize][vforceSize]  = {
    {
    { 35e-3,   20e-3,   10e-3,  -10e-3,  -15e-3  },
    { 3.5e-3,  2e-3,    1e-3,   -1e-3,   -1.5e-3 },
    /*{ 350e-6,  200e-6,  100e-6, -100e-6, -150e-6 },
    { 35e-6,   20e-6,   10e-6,  -10e-6,  -15e-6  },
    { 3.5e-6,  2e-6,    1e-6,   -1e-6,   -1.5e-6 }*/},
    {
    {-30e-3,  -20e-3,  -10e-3,   8e-4,    4e-4  },
    {-3.0e-3, -2e-3,   -1e-3,    8e-5,    4e-5  },
    /*{-350e-6, -200e-6, -100e-6,  2e-6,    4e-6  },
    {-35e-6,  -20e-6,  -10e-6,   2e-7,    4e-7  },
    {-3.5e-6, -2e-6,   -1e-6,    2e-8,    4e-8  }*/}
    };
  double ifRanges[vcRangeSize][vforceSize] = {
    { 40e-3,   40e-3,   40e-3,   40e-3,   40e-3  },
    { 4e-3,    4e-3,    4e-3,    4e-3,    4e-3   },
    /*{ 400e-6,  400e-6,  400e-6,  400e-6,  400e-6 },
    { 40e-6,   40e-6,   40e-6,   40e-6,   40e-6  },
    { 4e-6,    4e-6,    4e-6,    4e-6,    4e-6   }*/};
  double maxVClamps[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,     3.65,    3.65   },
    { 3.65,    3.65,    3.65,    3.0,     2.0    }};
  double minVClamps[sourceSize][vforceSize] = {
    {-1.5,    -1.5,    -1.5,    -0.3,    -0.45   },
    {-1.4,    -1.2,    -1.0,    -1.5,    -1.5    }};
  // For the pins with resistor connect to ground:
  // IF >= 0, expect = maxVClamp
  // IF < 0, expect = minVClamp
  // For the pins with pullup resistor to 3.3V:
  // IF < 0, expect = 3.3V - Iforce * Resistor, No Vclamp since voltage value is positive
  // IF >= 0, expect = maxVClamp
  double vExpects[sourceSize][vforceSize] = {
    { 1.0,     0.6,     0.3,    -0.3,    -0.45   },
    { 1.8,     2.3,     2.8,     3.0,     2.0    }};
  double const resolutionVal(2 * 100e-3); // 2 times the spec
  double resistors[vcRangeSize] = {
     50,
     500,
     /*5000,
     50000,
     500000*/ };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,     3.5,     3.5,     3.5    };
  const char* measPinGroups[sourceSize][vcRangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    /*"pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"*/},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    /*"pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"*/}};
  const bool sources[sourceSize] = { true, false };

  int measSamples[measSampleSize] = { 51 };
  int measSamplesChange[measSampleSize] = { 256 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL };

  VI.SetTimeout(1.0); // 1 sec

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < vcRangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
  
      // Initialize Clamp/Force
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

      VI.Gate(measPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);
        double const maxVClamp(maxVClamps[sourceIdx][forceIdx]);
        double const minVClamp(minVClamps[sourceIdx][forceIdx]);
        double const vExpect(vExpects[sourceIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_VCLAMP) {
          std::cout << "\nVoltageClamps: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << maxVClamp
            << ", minVClamp = " << minVClamp
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }

        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          maxVClamp,
          minVClamp);
        delayMgr.Wait(0.1);

        Breakpoint("After_ForceI");

        double const expectedVal(isSim() ? 0.0 : vExpect);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            //Breakpoint("Before_StartMeasure");

            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              VI_MEASURE_AVERAGE,
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D UnsignedResults;

            // read measure
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults );
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

            // use for debugging
            if (getDebugBits() & DBG_VCLAMP) {
              int numPins(measPins.GetNumPins());
              for (int i = 0; i < numPins; ++i) {
                std::cout << "expect = " << expectedVal
                  << ", S1 meas = " <<  Results[SITE_1][i] 
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
            }
            CHECK_CLOSE(expectedVal, Results, resolutionVal);
          }
        }
      }
      VI.ForceI(measPins, 0.0);
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure voltage with CPU trigger
TEST(VFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][vforceSize]  = {
    { 1.75, 1.0, 0.5, -0.5, -1.0  },
    { 1.8,  1.75, 1.5,  1.4,  1.3  } };
  double vfRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.4 };
  double vmRanges[vforceSize] = 
    { 2.4,  2.4, 2.4,  3.4,  3.5  };
  double vmRangesChange[vforceSize] =
    { 3.4,  3.4, 3.5,  3.5,  3.5  };
  double const resolutionVal(0.15 * MAX_VOLTAGE); // 15% of max voltage
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) {
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
 
      VI.Gate(measPins, VI_GATE_OFF_LOZ);
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);
      for (int methodIdx = 0; methodIdx < measMethodSize; ++methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          const double vForce(vForces[sourceIdx][forceIdx]);

          // use for debugging
          if (getDebugBits() & DBG_VFVM) {
            std::cout << "\nVFVMTest: measPins = " << measPins
              << ", vForce = " << vForce
              << ", vmRange = " << vmRanges[forceIdx] 
              << ", source = " << source
              << std::endl;
          }
          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP);
          delayMgr.Wait(0.1);
          double const expectedVal(isSim() ? 0.0 : vForce);
          VI.InitializeMeasure(measPins);

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
            VI_MEASURE_AVERAGE,
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D ResultsUnsigned;

            // read measure
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
            VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
            CHECK_EQUAL(1, ResultsUnsigned);
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
            if (getDebugBits() & DBG_VFVM) {
              int numPins(measPins.GetNumPins());
              for (int i = 0; i < numPins; ++i) {
                std::cout << "expect = " << expectedVal
                  << ", S1 meas = " <<  Results[SITE_1][i] 
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
            }
            CHECK_CLOSE(expectedVal, Results, resolutionVal);

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);

              // change measure range 
              VI.SetMeasureVRange(measPins, vmRangesChange[forceIdx]);
              CHECK_EQUAL(MAX_VMEAS_RANGE, VI.GetMeasureVRange(measPins));

              VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
              CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
              // start and read measure
                VI.MeasureVAverage(measPins, Results, utlVoidM1D);
                CHECK_CLOSE(expectedVal, Results, resolutionVal);
              }
          VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
        }
      }
      VI.ForceV(measPins, 0.0);
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }

}
#endif

#if 1
// Test the Measure Rountines: force current and measure voltage with CPU trigger
TEST(IFVMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2, ifvmRangeSize = 2 };
  double iForces[sourceSize][ifvmRangeSize][vforceSize]  = {
    {
    { 35e-3,  20e-3,  10e-3,  -2e-3,   -2.5e-3 },
    { 35e-4,  20e-4,  10e-4,  -2e-4,   -2.5e-4 },
    /*{ 35e-5,  20e-5,  10e-5,  -2e-5,   -2.5e-5 },
    { 35e-6,  20e-6,  10e-6,  -2e-6,   -2.5e-6 },
    { 35e-7,  20e-7,  10e-7,  -2e-7,   -2.5e-7 }*/},
    {
    {-25e-3, -20e-3, -15e-3,   1e-3,    2e-3   },
    {-25e-4, -20e-4, -15e-4,   1e-4,    2e-4   },
    /*{-25e-5, -20e-5, -15e-5,   1e-5,    2e-5   },
    {-25e-6, -20e-6, -15e-6,   1e-6,    2e-6   },
    {-25e-7, -20e-7, -15e-7,   1e-7,    2e-7   }*/}
    };
  double ifRanges[ifvmRangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,   40e-3,  40e-3   },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3    },
    /*{ 400e-6, 400e-6, 400e-6,  400e-6, 400e-6  },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6   },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6    }*/};
  double resolutions[ifvmRangeSize] { // 35% of the range
    0.35 * 40e-3  * 50,
    0.35 * 4e-3   * 500,
    /*0.35 * 400e-6 * 5000,
    0.35 * 40e-6  * 50000,
    0.35 * 4e-6   * 500000*/
  };
  double resistors[ifvmRangeSize] = {
     50,
     500,
     /*5000,
     50000,
     500000*/ };
  double vmRanges[vforceSize] = 
    { 3.5,    3.5,    3.5,     3.5,    3.5    };
  const char* measPinGroups[sourceSize][ifvmRangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    /*"pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"*/},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    /*"pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"*/}};
  const bool sources[sourceSize] = { true, false };
  int measSamples[measSampleSize] = { 512, 1024 };
  int measSamplesChange[measSampleSize] = { 256, 128 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(1.0); // 1 sec

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < ifvmRangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);
      FloatM1D const & vmRefM1D(vmRefs[sourceIdx][rangeIdx]);
      FloatM1D const & resRefM1D(resRefs[sourceIdx][rangeIdx]);
      double const resistor(resistors[rangeIdx]);
      double const resolutionVal(resolutions[rangeIdx]);

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
  
      // Initialize Clamp/Force
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

      VI.Gate(measPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFVM) {
          std::cout << "\nIFVMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP 
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistor
            << std::endl;
        }
        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        delayMgr.Wait(0.1);
        FloatM1D expectedM1D(isSim() ? FloatM1D(0.0) : (vmRefM1D + (iForce * resRefM1D)));

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_V,
              VI_MEASURE_AVERAGE,
              vmRanges[forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D UnsignedResults;

            // read measure
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults );
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

            int numPins(measPins.GetNumPins());
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              double const vmRefS1Val(vmRefM1D[SITE_1][i]);
              double const vmRefS2Val(vmRefM1D[SITE_2][i]);
              double const resRefS1Val(resRefM1D[SITE_1][i]);
              double const resRefS2Val(resRefM1D[SITE_2][i]);

              // use for debugging
              if (getDebugBits() & DBG_IFVM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 vmRef = " << vmRefS1Val
                  << ", S1 resRef = " << resRefS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 vmRef = " << vmRefS2Val
                  << ", S2 resRef = " << resRefS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            CHECK_EQUAL(false, VI.Wait(measPins));

            // read measure
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              // use for debugging
              if (getDebugBits() & DBG_IFVM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            VI.MeasureVAverage(measPins, Results ,utlVoidM1D);
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              // use for debugging
              if (getDebugBits() & DBG_IFVM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }
          }
        }
        VI.Force(
          measPins,
          VI_FORCE_I,
          0.0,
          ifRanges[rangeIdx][forceIdx],
          MAX_VCLAMP,
          MIN_VCLAMP);
      }
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: force voltage and measure current with CPU trigger
TEST(VFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 8, measSampleSize = 2, measMethodSize = 2 };
  double vForces[sourceSize][rangeSize][vforceSize]  = {
    {
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 },
    { -1.0,   -0.6,   0.6,    0.8,    1.0,    1.2,    1.4,    1.8 }},
    {
    {  1.8,   1.75,   1.7,    1.65,   1.5,    1.4,    1.3,    1.2 },
    {  1.8,   1.75,   1.7,    1.65,   1.5,    1.4,    1.3,    1.2 },
    {  1.8,   1.75,   1.7,    1.65,   1.5,    1.4,    1.3,    1.2 },
    {  1.8,   1.75,   1.7,    1.65,   1.5,    1.4,    1.3,    1.2 },
    {  1.8,   1.75,   1.7,    1.65,   1.5,    1.4,    1.3,    1.2 }}
    };
  double imRanges[rangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    { 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }};
  double resolutions[rangeSize] { // 35 % of current range
    0.35 * 40e-3,
    0.35 * 4e-3,
    0.35 * 400e-6,
    0.35 * 40e-6,
    0.35 * 4e-6
  };
  double resistors[rangeSize] = {
    50,
    500,
    5000,
    50000,
    500000 };
  double vfRanges[vforceSize] =
    { 2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4,    2.4 };
  const char* measPinGroups[sourceSize][rangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    "pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    "pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"}};
  const bool sources[sourceSize] = { true, false };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(1.0); // 1 sec
  CHECK_EQUAL(1.0, VI.GetTimeout());

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < rangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);
      FloatM1D const & vmRefM1D(vmRefs[sourceIdx][rangeIdx]);
      FloatM1D const & resRefM1D(resRefs[sourceIdx][rangeIdx]);
      double const resistor(resistors[rangeIdx]);
      double const resolutionVal(resolutions[rangeIdx]);

      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID;

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
 
      VI.Gate(measPins, VI_GATE_OFF_LOZ);
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
        MEASURE_METHOD const measMethod(measMethods[methodIdx]);
        VI.SetMeasureMethod(measMethod);
        CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

        for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
          double const vForce(vForces[sourceIdx][rangeIdx][forceIdx]);
          double const imRange(imRanges[rangeIdx][forceIdx]);

          // use for debugging
          if (getDebugBits() & DBG_VFIM) {
            std::cout << "\nVFIMTest: measPins = " << measPins
              << ", vForce = " << vForce
              << ", imRange = " << imRange
              << ", source = " << source
              << ", resistor = " << resistor << std::endl;
          }
          // Clamp/Force setup
          VI.Force(measPins, VI_FORCE_V, vForce, vfRanges[forceIdx], MAX_ICLAMP, MIN_ICLAMP);
          delayMgr.Wait(0.1);
          FloatM1D expectedM1D(isSim() ? FloatM1D(0.0) : (vForce - vmRefM1D) / resRefM1D);

          VI.InitializeMeasure(measPins);

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_I,
              VI_MEASURE_AVERAGE,
              imRanges[rangeIdx][forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D ResultsUnsigned;

            // read measure
            CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(measPins));
            VI.ReadMeasureCount(measPins, ResultsUnsigned, utlVoidM1D);
            CHECK_EQUAL(1, ResultsUnsigned);
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);

            int numPins(measPins.GetNumPins());
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              // use for debugging
              if (getDebugBits() & DBG_VFIM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            CHECK_EQUAL(false, VI.Wait(measPins));
            // read measure
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              // use for debugging
              if (getDebugBits() & DBG_VFIM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }

            // change measure samples
            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            VI.MeasureIAverage(measPins, Results, utlVoidM1D);
            for (int i = 0; i < numPins; ++i) {
              double const expectedS1Val(expectedM1D[SITE_1][i]);
              double const expectedS2Val(expectedM1D[SITE_2][i]);
              // use for debugging
              if (getDebugBits() & DBG_VFIM) {
                std::cout << "S1 expect = " << expectedS1Val
                  << ", S1 meas = " <<  Results[SITE_1][i]
                  << ", S2 expect = " << expectedS2Val
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
              CHECK_CLOSE(expectedS1Val, Results[SITE_1][i], resolutionVal);
              CHECK_CLOSE(expectedS2Val, Results[SITE_2][i], resolutionVal);
            }
          }
          VI.Force(measPins, VI_FORCE_V, 0.0, vfRanges[forceIdx], MAX_ICLAMP);
        }
      }
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    }
  }
}
#endif

#if 1
// Test the Measure Rountines: force current and measure current with CPU trigger on P/N sides
TEST(IFIMTest)
{
  // run both on simulator and tester

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

  enum { vforceSize = 5, measSampleSize = 2, measMethodSize = 2, ifimRangeSize = 2 };
  double iForces[sourceSize][ifimRangeSize][vforceSize]  = {
    {
    { 35e-3,   20e-3,   10e-3,  -10e-3,  -15e-3  },
    { 35e-4,   20e-4,   10e-4,  -10e-4,  -15e-4  },
    /*{ 35e-5,   20e-5,   10e-5,  -10e-5,  -15e-5  },
    { 35e-6,   20e-6,   10e-6,  -10e-6,  -15e-6  },
    { 35e-7,   20e-7,   10e-7,  -10e-7,  -15e-7  }*/},
    {
    {-35e-3,  -20e-3,  -10e-3,   -5e-3,   3.1e-3 },
    {-35e-4,  -20e-4,  -10e-4,   -5e-4,   3.1e-4 },
    /*{-35e-5,  -20e-5,  -10e-5,   -5e-5,   3.1e-5 },
    {-35e-6,  -20e-6,  -10e-6,   -5e-6,   3.1e-6 },
    {-35e-7,  -20e-7,  -10e-7,   -5e-7,   3.1e-7 }*/}
    };
  double ifRanges[ifimRangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,   40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,    4e-3,   4e-3   },
    /*{ 400e-6, 400e-6, 400e-6,  400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,   40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,    4e-6,   4e-6   }*/};
  double imRanges[ifimRangeSize][vforceSize] = {
    { 40e-3,  40e-3,  40e-3,  40e-3,  40e-3  },
    { 4e-3,   4e-3,   4e-3,   4e-3,   4e-3   },
    /*{ 400e-6, 400e-6, 400e-6, 400e-6, 400e-6 },
    { 40e-6,  40e-6,  40e-6,  40e-6,  40e-6  },
    { 4e-6,   4e-6,   4e-6,   4e-6,   4e-6   }*/};
  double resolutions[ifimRangeSize] = { // 35% of the current range
    0.35 * 40e-3,
    0.35 * 4e-3,
    /*0.35 * 400e-6,
    0.35 * 40e-6,
    0.35 * 4e-6*/
  };
  double resistors[ifimRangeSize] = {
     50,
     500,
     /*5000,
     50000,
     500000*/ };
  const char* measPinGroups[sourceSize][ifimRangeSize] = {
    {"pgRange40mAPos", 
    "pgRange4mAPos",
    /*"pgRange400uAPos",
    "pgRange40uAPos",
    "pgRange4uAPos"*/},
    {"pgRange40mANeg", 
    "pgRange4mANeg",
    /*"pgRange400uANeg",
    "pgRange40uANeg",
    "pgRange4uANeg"*/}};
  const bool sources[sourceSize] = { true, false };

  int measSamples[measSampleSize] = { 128, 512 };
  int measSamplesChange[measSampleSize] = { 256, 1024 };
  MEASURE_METHOD measMethods[measMethodSize] = { MEASURE_SERIAL, MEASURE_PARALLEL };

  VI.SetTimeout(1.0); // 1 sec

  for (int sourceIdx = 0; sourceIdx < sourceSize; ++sourceIdx) {
    const bool source(sources[sourceIdx]);
    for (int rangeIdx = 0; rangeIdx < ifimRangeSize; ++rangeIdx) { 
      PinML const measPins(measPinGroups[sourceIdx][rangeIdx]);
      double const resolutionVal(resolutions[rangeIdx]);

      // Invalid measure value
      VI.SetInvalidMeasureValue(measPins, 2e32);
      CHECK_EQUAL(2e32, VI.GetInvalidMeasureValue(measPins));
      FloatM1D utlVoidM1D(measPins.GetNumPins());
      utlVoidM1D = UTL_VOID; 
	
      // Initialize Clamp/Force
      // Clamp/Force setup
      VI.Force(measPins, VI_FORCE_V, 0.0, MAX_VFORCE_RANGE, MAX_ICLAMP);
      VI.Force(measPins, VI_FORCE_I, 0.0, MAX_IRANGE, MAX_VCLAMP, MIN_VCLAMP);

      VI.Gate(measPins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
      VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
      VI.ConnectDZ(measPins, VI_MODE_LOCAL);
      VI.Gate(measPins, VI_GATE_ON);

      VI.InitializeMeasure(measPins);

      for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
        double const iForce(iForces[sourceIdx][rangeIdx][forceIdx]);
        double const ifRange(ifRanges[rangeIdx][forceIdx]);

        // use for debugging
        if (getDebugBits() & DBG_IFIM) {
          std::cout << "\nIFIMTest: measPins = " << measPins
            << ", iForce = " << iForce
            << ", ifRange = " << ifRange
            << ", maxVClamp = " << MAX_VCLAMP
            << ", minVClamp = " << MIN_VCLAMP
            << ", source = " << source
            << ", resistor = " << resistors[rangeIdx]
            << std::endl;
        }
        // Clamp/Force setup
        VI.Force(
          measPins,
          VI_FORCE_I,
          iForce,
          ifRange,
          MAX_VCLAMP,
          MIN_VCLAMP);
        CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(measPins));
        delayMgr.Wait(0.1);
        double const expectedVal(isSim() ? 0.0 : iForce);

        for (int methodIdx = 0; methodIdx < measMethodSize; ++ methodIdx) {
          MEASURE_METHOD const measMethod(measMethods[methodIdx]);
          VI.SetMeasureMethod(measMethod);
          CHECK_EQUAL(measMethods[methodIdx], VI.GetMeasureMethod()); 

          for (int sampleIdx = 0; sampleIdx < measSampleSize; ++sampleIdx) {
            // start measure
            VI.StartMeasure(
              measPins,
              VI_MEASURE_I,
              VI_MEASURE_AVERAGE,
              imRanges[rangeIdx][forceIdx],
              measSamples[sampleIdx],
              10e-6);
            CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(measPins));
            CHECK_EQUAL(false, VI.Wait(measPins));

            FloatM1D Results;     
            FloatM ResultsM;
            UnsignedM1D UnsignedResults;

            // read measure
            VI.ReadMeasureCount(measPins, UnsignedResults, utlVoidM1D);
            CHECK_EQUAL(1, UnsignedResults);
            VI.ReadMeasureAverage(measPins, Results,  utlVoidM1D);

            // use for debugging
            if (getDebugBits() & DBG_IFIM) {
              int numPins(measPins.GetNumPins());
              for (int i = 0; i < numPins; ++i) {
                std::cout << "expect = " << expectedVal
                  << ", S1 meas = " <<  Results[SITE_1][i] 
                  << ", S2 meas = " <<  Results[SITE_2][i] << std::endl;
              }
            }
            CHECK_CLOSE(expectedVal, Results, resolutionVal);

            // start auto measure
            VI.StartMeasure(measPins, VI_MEASURE_I, VI_MEASURE_AVERAGE);
            CHECK_EQUAL(false, VI.Wait(measPins));

            // read measure
            VI.ReadMeasureAverage(measPins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal, Results, resolutionVal);

            VI.SetMeasureSamples(measPins, measSamplesChange[sampleIdx]);
            CHECK_EQUAL(measSamplesChange[sampleIdx], VI.GetMeasureSamples(measPins));
         
            // start and read measure
            VI.MeasureIAverage(measPins, Results, utlVoidM1D);
            CHECK_CLOSE(expectedVal,Results , resolutionVal);
          }
        }
        VI.Force(
          measPins,
          VI_FORCE_I,
          0.0,
          ifRanges[rangeIdx][forceIdx],
          MAX_VCLAMP,
          MIN_VCLAMP);
      }
      VI.Disconnect(measPins);
      VI.Gate(measPins, VI_GATE_OFF_LOZ); // include force 0V
    } 
  }
}
#endif

#if 1
// Test the miscellaneous routines
TEST(Miscellaneous)
{
  // run both on simulator and tester

  // test using UnsignedM
  PinML pins("pgAll");

  VI.SetTimeout(0.001);
  CHECK_EQUAL(0.001, VI.GetTimeout());
  CHECK_EQUAL(false, VI.Wait(pins));

  VI.SetTimeout(DEFAULT_TIMEOUT);
  CHECK_EQUAL(DEFAULT_TIMEOUT, VI.GetTimeout());
}
#endif

#if 1
TEST(VFVMDCTest) 
{
  if (getDebugBits() & DBG_DC)
    printf ("\nVFVM DC Test...\n");

  PinML pins("pin1+pin2");
  int   numPins = pins.GetNumPins();
    
  // Setup an initial condition
  VI.SetMeasureIRange (pins, 40e-3);
  VI.ForceV (pins, 0.0);
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Gate (pins, VI_GATE_ON);

  double const vForce(1.75 V);
  double const resolutionVal(0.15 * MAX_VOLTAGE);
  double const highLimit(vForce + resolutionVal);
  double const lowLimit(vForce - resolutionVal);

  // Parameters: Pins, ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, 
  //             ClampMaxValue, ClampMinValue, HighLimit, LowLimit
  DCTEST.Setup (
    pins,
    VI_FORCE_V, 
    vForce,
    3 V, 
    VI_MEASURE_V,
    3 V,
    80 mA, // no error when iclamp is bigger than the max iclamp (50 mA)
    -80 mA, 
    highLimit,
    lowLimit);

  // Test parallel:
  // Parameters: Pins, MeasureMethod, OptimizationMethod, Sequence, SettlingDelay, 
  //             MeasureDelay, Average, Results, SimulatedValue
  FloatM1D measurements;
  DCTEST.Measure (
    pins,
    MEASURE_PARALLEL,
    OPTIMIZE_FOR_SPEED,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  

  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && 
  measurements < DCTEST.GetHighLimits(pins));

  // Test serial: 
  DCTEST.Measure (
    pins,
    MEASURE_SERIAL,
    OPTIMIZE_FOR_ACCURACY,
    VI_NO_BREAK, 
    0 sec,
    UTL_VOID,
    512,
    measurements,
    vForce);                  
	
  if (getDebugBits() & DBG_DC)
    IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(1.75 V), measurements);
  CHECK(measurements > DCTEST.GetLowLimits(pins) && 
        measurements < DCTEST.GetHighLimits(pins));

  VI.Gate (pins, VI_GATE_OFF_LOZ);

  VI.Disconnect (pins);
  // Test the info structure parameters:
  DCTESTInfoStruct info = DCTEST.GetInfo (pins);
  CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
  CHECK(info.ForceTypes == VI_FORCE_V);
  CHECK(info.MeasureTypes == VI_MEASURE_V);
  CHECK(info.Sequence == VI_NO_BREAK);
  CHECK_CLOSE(1.75 V, info.ForceValues, 1 uV);
  CHECK_CLOSE(3 V, info.ForceRanges, 1 uV);
  CHECK_CLOSE(3 V, info.MeasureRanges, 1 uV);
  CHECK_CLOSE(-80 mA, info.ClampMinValues, 1 uA);
  CHECK_CLOSE(-getIClampFromIRange(40e-3), VI.GetClampImin(pins), 1 uA);
  CHECK_CLOSE(80 mA, info.ClampMaxValues, 1 uA);
  CHECK_CLOSE(getIClampFromIRange(40e-3), VI.GetClampImax(pins), 1 uA);
  CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
  CHECK(info.MeasureDelays >= 0);
}
#endif

#if 1
TEST(TurnOff3p3V)
{
  //std::cout << "TurnOff3p3V" << std::endl;
  PinML pins("pgAll");
  utl_IPinML iPins(UTL_GetInternalPinML(pins));  // convert PinML to utl_IPinML
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());
    reg.write(CAL_FB_CTL, CAL_FB_CTL_CON_FB3V3);
  }
}
#endif
