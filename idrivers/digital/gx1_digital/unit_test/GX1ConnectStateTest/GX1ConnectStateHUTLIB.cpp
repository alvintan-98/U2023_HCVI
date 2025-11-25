//-----------------------------------------------------------------------------
// digital TornadoLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLDigitalSupport.h>
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;

//#define DISPLAY_TIME 1
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  const double IRANGE_2uA(2.0e-6);           //  2 uA
  const double IRANGE_20uA(20.0e-6);         //  20 uA
  const double IRANGE_200uA(200.0e-6);       //  200 uA
  const double IRANGE_2mA(2.0e-3);           //  2 mA
  const double IRANGE_50mA(50.0e-3);         //  50 mA

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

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

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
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

  int isDebug() {
    static char * debugStr(::getenv("DEBUG_CONNECT_STATE"));
    int debug = 0;
    if (debugStr != NULL) {
      debug = atoi(debugStr);
    }
    if (debug == 0) {
      // Check enaDebugLog OpVar to identify whether to enable debug or not
      OpVar OpVar = OpVar::Find("enaDebugLog");
      if (OpVar.Valid()) {
        const Expression expr = OpVar.GetContent();
        if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
          debug = 1;
        }
      }
    }
    return debug;
  }

  bool IsBetaSpears(PinML pins)
  {
    bool betaSpears(false);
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
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
    for (LTXC::Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
      int slot = slotItr.getSlotId();
      BoolS SlotValid(false);
      BoardInfoStruct SlotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, SlotValid);
      if ((SlotValid) && ((strcmp(SlotInfo.PartName, "PHX_GX1") == 0) || (strcmp(SlotInfo.PartName, "PHX_GX1_256") == 0))) {
        if (isDebug())
          std::cout << "    Variation = " << SlotInfo.Variation << std::endl;
        if ((SlotInfo.Variation < 2) || ((SlotInfo.Variation >= 10) && (SlotInfo.Variation < 12))) {
          betaSpears |= true;
        }
      }
    }
    if (isDebug())
      std::cout << "    betaSpears: " << betaSpears << std::endl;
    return betaSpears;
  }

  bool IsExec16pins() {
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

  void readPmuConnectPath(const PinML & pins, VIConnectPathM1D & connectPathM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectPathM1DItr(connectPathM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const chPmuCtl(reg.read(DUT_CONNECT));
      if (chPmuCtl & DUT_CONNECT_PMU_CON) {
        *connectPathM1DItr = VI_TO_DUT;
      } else {
        *connectPathM1DItr = VI_DISCONNECTED;
      }
    }
  }

  void readDclConnectState(const PinML & pins, ConnectStateM1D & connectStateM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter connectStateM1DItr(connectStateM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const chDclCtl(reg.read(DUT_CONNECT));
      if (chDclCtl & DUT_CONNECT_DCL_CON) {
        *connectStateM1DItr = CONNECT_ON;
      } else {
        *connectStateM1DItr = CONNECT_OFF;
      }
    }
  }

  void readPmuClamps(const PinML & pins, BoolM1D & vclEnM1D, BoolM1D & vchEnM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter vclEnM1DItr(vclEnM1D, pinItr);
    utl_IRWBoolM1DIter vchEnM1DItr(vchEnM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const vclData(reg.read(PE::PMU_FI_VCL));
      unsigned const vchData(reg.read(PE::PMU_FI_VCH));
      if (vclData & PE::PMU_FI_VCL_CLL_DIS) {
        *vclEnM1DItr = false;
      } else {
        *vclEnM1DItr = true;
      }
      if (vchData & PE::PMU_FI_VCH_CLH_DIS) {
        *vchEnM1DItr = false;
      } else {
        *vchEnM1DItr = true;
      }
    }
  }

  static const unsigned int TG_PEFMT_FIOE_OFF =     0x00004000;
  static const unsigned int TG_PEFMT_FIOE_ON =      0x00006000;
  static const unsigned int TG_PEFMT_FDAT_LO =      0x00000800;
  static const unsigned int TG_PEFMT_FDAT_HI =      0x00000C00;

  void readDclDrvMode(const PinML & pins, DigitalDrvModeM1D & drvModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter drvModeM1DItr(drvModeM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(TG_PEFMT));
      if ((regData & TG_PEFMT_FIOE) == TG_PEFMT_FIOE_ON)
      {
        if ( (regData & TG_PEFMT_FDAT) == TG_PEFMT_FDAT_HI)
          *drvModeM1DItr = DIGITAL_DRV_MODE_HIGH;
        else if ((regData & TG_PEFMT_FDAT) == TG_PEFMT_FDAT_LO)
          *drvModeM1DItr = DIGITAL_DRV_MODE_LOW;
        else
          *drvModeM1DItr = DIGITAL_DRV_MODE_ON;
      }
      else if ((regData & TG_PEFMT_FIOE) == TG_PEFMT_FIOE_OFF)
        *drvModeM1DItr = DIGITAL_DRV_MODE_OFF;
      else
        *drvModeM1DItr = DIGITAL_DRV_MODE_PATTERN;
    }
  }

  void readDclDrvState(const PinML & pins, DigitalDrvStateM1D & drvStateM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter drvStateM1DItr(drvStateM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(TG_PEFMT));
      if ((regData & TG_PEFMT_SIOE) == TG_PEFMT_SIOE)
      {
        if ( (regData & TG_PEFMT_SDAT) == TG_PEFMT_SDAT)
          *drvStateM1DItr = DIGITAL_DRV_STATE_HIGH;
        else
          *drvStateM1DItr = DIGITAL_DRV_STATE_LOW;
      }
      else {
        *drvStateM1DItr = DIGITAL_DRV_STATE_OFF;
      }
    }
  }

  void readDclLdMode(const PinML & pins, DigitalLoadModeM1D & ldModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter ldModeM1DItr(ldModeM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(TG_MODE_DRV));
      if (regData & TG_MODE_DRV_TERM_VTT) {
        *ldModeM1DItr = DIGITAL_LD_MODE_VTT;
      } else if (regData & TG_MODE_DRV_TERM_RLOAD) {
        *ldModeM1DItr = DIGITAL_LD_MODE_RLOAD;
      } else {
        *ldModeM1DItr = DIGITAL_LD_MODE_OFF;
      }
    }
  }

  const double voltageOffsetForZero = -1.4;
  void readPmuVForce(const PinML & pins, FloatM1D & forceM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(PMU_FV_REF) & PMU_FV_REF_VAL);
      *forceM1DItr = regData * PMU_FV_REF_VAL_LSB + voltageOffsetForZero;
    }
  }

  double getFILsbWeightFrArr(const double & range)
  {
    double lsb;
    if (range <= IRANGE_200uA)
      lsb = PMU_FI_REF_VAL_LSB_arr[0];  // 6.25 e-9
    else if (range <= IRANGE_2mA)
      lsb = PMU_FI_REF_VAL_LSB_arr[1]; // 62.5 e-9
    else //  (range <= IRANGE_50mA)
      lsb = PMU_FI_REF_VAL_LSB_arr[2]; // 1.563e-6
    return lsb;
  }

  void readPmuIForce(const PinML & pins, FloatM1D & forceM1D, double range)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter forceM1DItr(forceM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      double const & rangeLsb(getFILsbWeightFrArr(range));
      unsigned const regData(reg.read(PMU_FI_REF) & PMU_FI_REF_VAL);
      *forceM1DItr = regData * rangeLsb;
    }
  }

  void setDUTSafeMode(const PinML & pins, bool value) {
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    if (pins.Valid()) {
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML iPins = UTL_GetInternalPinML(pins);
      const Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
      unsigned int data = DUT_CONNECT_SAFE_EN_WE;
      if(value) {
        data |= DUT_CONNECT_SAFE_EN;
      }
      for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DUT_CONNECT, data);
      }
    }
  }

  void displayDutConnect(const PinML & pins)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(DUT_CONNECT));
      if (isDebug()) {
        if (regData & DUT_CONNECT_DCL_CON)
          std::cout << "  DUT_CONNECT: DCL_CON = On" << std::endl;
        else
          std::cout << "  DUT_CONNECT: DCL_CON = Off" << std::endl;

        if (regData & DUT_CONNECT_PMU_CON)
          std::cout << "  DUT_CONNECT: PMU_CON = On" << std::endl;
        else
          std::cout << "  DUT_CONNECT: PMU_CON = Off" << std::endl;

        if (regData & DUT_CONNECT_SAFE_EN)
          std::cout << "  DUT_CONNECT: SAFE_EN = On" << std::endl;
        else
          std::cout << "  DUT_CONNECT: SAFE_EN = Off" << std::endl;
      }
    }
  }

  bool CheckLS(const UTL::PinML &pins, unsigned int dac_pwrctl, unsigned int dac_pwrctl_mask = 0xFFFFFFFF, int site_mask = 0xFFFF)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    bool status = true;
    for (utl_IPinMLIter it1 = ipins.Begin(); !it1.End(); ++it1) {
      if ((site_mask & (1 << (*it1).GetSite())) == 0) continue;
      reg.setResource((*it1).GetTesterBusResourceItem());
      unsigned int dac_pwrctl_val = reg.read(PE::DAC_PWRCTL) & dac_pwrctl_mask;
      bool local_status = true;
      if (dac_pwrctl_val != dac_pwrctl)
        local_status = false;
      if (local_status == false) {
        status = false;
        fprintf(stdout, "Pin %4s, Channel %4d: DAC_PWRCTL = 0x%08X (Expected: 0x%08X)\n",
                (const char *)pins[(*it1).GetPinIndex()].GetName(), (*it1).GetInstance(),
                dac_pwrctl_val, dac_pwrctl);
      }
    }
    return status;
  }

} // end of namespace

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// This must be 2nd test within this unit test, so it can configure based on OpVars settings
TEST(InitBeforeRunnig)
{
  std::cout << "Running InitBeforeRunnig Test ..." << std::endl;
  bool exec16pins = IsExec16pins();
  if (exec16pins == true) {
    RunTime.SetActiveSites(SITE_1);
    std::cout << "    WARNING: Reducing ActiveSites to SITE_1 (due to exec16pins setting)" << std::endl;
  }
  else {
    RunTime.SetActiveSites(SITE_1+SITE_2+SITE_3);
  }
}

TEST(GXSystemCheckTest)
{
  systemFail = false;
  DLOG.Functional("AllPins", TM_PASS, UTL_VOID, "PassAll", UTL_VOID, 10, ER_FAIL);

  OpVar var("Enable_GXSystemCheckTest");
  if (var.Valid() && (var.GetContent().GetBoolValue() == false)) {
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

#if 1
TEST(SotEotTest)
{
  OpVar var("Enable_SotEotTest");
  if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
    cout << endl << "Skipping TEST(SotEotTest)" << endl << endl;
    return;
  }
  cout << endl << "Start of TEST(SotEotTest)" << endl;

  PinML pins("PMUEvPinsAll+PMUOdPinsAll");
  if (IsExec16pins()) {
    pins = PinML("PMUEvPins+PMUOdPinsAll");
  }

  static bool firstRun(true);

  for (int i = 0; i < 2; ++i) {
    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);

    FloatM1D forceM1D(pins.GetNumPins());
    readPmuVForce(pins, forceM1D);
    if (isDebug()) {
      std::cout << "loop " << (i+1) << ", caches: " << VI.GetForceV(pins) << std::endl;
      std::cout << "loop " << (i+1) << ", hwValues: " << forceM1D << std::endl;
    }
    if (firstRun)
      CHECK_CLOSE(0.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(VI.GetForceV(pins), forceM1D, 0.01);

   VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
   VI.SetMeasureIRange(pins, 2e-3);

    VI.ForceV(pins, 0.0);
    readPmuVForce(pins, forceM1D);
    if (isDebug()) {
      std::cout << "loop " << (i+1) << ", force = 0.0V, caches: " << VI.GetForceV(pins) << std::endl;
      std::cout << "loop " << (i+1) << ", force = 0.0V, hwValues: " << forceM1D << std::endl;
    }
    CHECK_CLOSE(0.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(0.0, forceM1D, 0.01);

    VI.ForceV(pins, 2.0);
    readPmuVForce(pins, forceM1D);
    if (isDebug()) {
      std::cout << "loop " << (i+1) << ", force = 2.0V, caches: " << VI.GetForceV(pins) << std::endl;
      std::cout << "loop " << (i+1) << ", force = 2.0V, hwValues: " << forceM1D << std::endl;
    }
    CHECK_CLOSE(2.0, VI.GetForceV(pins), 1e-9);
    CHECK_CLOSE(2.0, forceM1D, 0.01);

    VI.SetMeasureIRange(pins, 50e-3);
    VI.Disconnect(pins);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    firstRun = false;
  }
  cout << "End of TEST(SotEotTest)" << endl << endl;
}
#endif

#if 1
TEST(ClampsStateTest)
{
  OpVar var("Enable_ClampsStateTest");
  if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
    cout << endl << "Skipping TEST(ClampsStateTest)" << endl << endl;
    return;
  }
  cout << endl << "Start of TEST(ClampsStateTest)" << endl;

  PinML pins("PMUEvPinsAll+PMUOdPinsAll");
  bool exec16pins = IsExec16pins();
  if (exec16pins == true) {
    pins = PinML("PMUEvPins+PMUOdPins");
  }
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  const LTXC::Core::Resource rsrc(ipins.GetFilteredTesterBusResource());
  int const slot(rsrc.getSlotId());
  bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));

  const int numPins(pins.GetNumPins());
  BoolM1D vclEnM1D(numPins);
  BoolM1D vchEnM1D(numPins);
  double const vClampHigh(3.65);
  double const vClampLow(-1.0);

  // 1. Test connecting in Force I: High Clamp Enable, Low Clamp Disable)
  //  Rev A/B/C: High Clamp Enable, Low Clamp Disable
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 40.75e-3, vClampHigh, vClampLow);
  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  }
  VI.Disconnect(pins); 

  // 2.1 Test connecting in Force V with irange (2uA, 20uA or 200uA): 
  //  Rev A/B/C: High Clamp Enable, Low Clamp Disable
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 2e-6, vClampHigh, vClampLow); // 2 uA irange
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3); 
  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(false, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  }
  VI.Disconnect(pins);

  // 2.2 Test connecting in Force V with irange (2mA or 50mA):
  //  Rev A/B/C: High and Low Clamps Enable
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 50e-3, vClampHigh, vClampLow); // 50 mA irange
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3); 
  VI.Gate(pins, VI_GATE_OFF_LOZ); // force voltage to 0 V also
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 3.1 Test changing I Measure range in Force V with new irange (2uA, 20uA or 200uA):
  //  Rev A/B/C: High and Low Clamps Disable 
  //  Red D:     High and Low Clamps Enable
  VI.SetMeasureIRange(pins, 20e-6);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(false, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 3.2 Test changing I Measure range in Force V with new irange (2mA or 50mA):
  //  Rev A/B/C: High and Low Clamps Enable
  //  Red D:     High and Low Clamps Enable
  VI.SetMeasureIRange(pins, 2e-3);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 3.3 Test changing I Measure range in Force I with new irange (2uA, 20uA or 200uA):
  //  Rev A/B/C: High and Low Clamps Disable 
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 20e-6, vClampHigh, vClampLow); // 200 uA irange
  VI.SetMeasureIRange(pins, 20e-6);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 3.4 Test changing I Measure range in Force I with new irange (2mA or 50mA):
  //  Rev A/B/C: High and Low Clamps Enable
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 2e-3, vClampHigh, vClampLow); // 200 uA irange
  VI.SetMeasureIRange(pins, 2e-3);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  }

  // 4.1 Test changing I Force range in Force I with new irange (2uA, 20uA or 200uA):
  //  Rev A/B/C: High Clamp Enable and Low Clamp Disable 
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
  VI.Force(pins, VI_FORCE_I, 0.0, 200e-6, vClampHigh, vClampLow); // 200 uA irange
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 4.2 Test changing I Force range in Force I with new irange (2mA or 50mA):
  //  Rev A/B/C: High Clamp Enable and Low Clamp Disable
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
  VI.Force(pins, VI_FORCE_I, 0.0, 50e-3, vClampHigh, vClampLow); // 50 mA irange
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 5. Test changing mode to I Force (2uA, 20uA, 200uA, 2mA, 50mA):
  //  Rev A/B/C: High Clamp Enable and Low Clamp Disable 
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
  VI.Force(pins, VI_FORCE_I, 0.0, 50e-3, vClampHigh, vClampLow); // 50 mA irange
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 6.1 Test changing I Force range in Force I with new irange (2uA, 20uA or 200uA):
  //  Rev A/B/C: High and Low Clamps Disable 
  //  Red D:     High and Low Clamps Enable
  VI.Force(pins, VI_FORCE_I, 0.0, 20e-6, vClampHigh, vClampLow); // 50 mA irange
  VI.SetMeasureIRange(pins, 20e-6);
  VI.Force(pins, VI_FORCE_V, 0.01, 3.5, 40.75e-3);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(false, vchEnM1D);
    CHECK_EQUAL(false, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } 

  // 6.2 Test changing I Force range in Force I with new irange (2mA or 50mA):
  //  Rev A/B/C: High and Low Clamps Enable
  //  Red D:     High and Low Clamps Enable
  VI.SetMeasureIRange(pins, 50e-3);
  VI.Force(pins, VI_FORCE_V, 0.0, 3.5, 40.75e-3);
  readPmuClamps(pins, vclEnM1D, vchEnM1D);
  if (isSpearRevABorC) {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  } else {
    CHECK_EQUAL(true, vchEnM1D);
    CHECK_EQUAL(true, vclEnM1D);
  }

  VI.Disconnect(pins);
    
  cout << "End of TEST(ClampsStateTest)" << endl << endl;
}
#endif

TEST(ForceVForceIConnectTest)
{
  OpVar var("Enable_ForceVForceIConnectTest");
  if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
    cout << endl << "Skipping TEST(ForceVForceIConnectTest)" << endl << endl;
    return;
  }
  cout << endl << "Start of TEST(ForceVForceIConnectTest)" << endl;

  PinML allPins("PMUEvPinsAll+PMUOdPinsAll");
  PinML forcePins("PMUEvPinsAll");
  PinML measPins("PMUOdPinsAll");
  FloatM1D vAllForceM1D(allPins.GetNumPins());
  FloatM1D vForceM1D(forcePins.GetNumPins());
  FloatM1D iForceM1D(forcePins.GetNumPins());
  FloatM1D vMeasM1D(forcePins.GetNumPins());
  FloatM1D vMeasSimM1D(measPins.GetNumPins());
  double vforce(0.0);
  double iforce(0.0);
  double const measPercent(0.15); // 15% of the expect measure value
  double const readPercent(0.05); // 5% of the expect read value

  VI.Disconnect(allPins);
  VI.Gate(allPins, VI_GATE_ON);
  VI.SetClampsI(allPins, 75e-3, -75e-3);

  // Test force 0V for all allPins
  vforce = 0.0;
  VI.ForceV(allPins, vforce);
  readPmuVForce(allPins, vAllForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(allPins), 1e-9);
  CHECK_CLOSE(vforce, vAllForceM1D, 0.005);

  VI.Connect(measPins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.Force(measPins, VI_FORCE_I, 5e-6, 200e-6, 5.0, -1.6); // force a small current for measure voltage
  
  // Test force 1V for force pins
  vforce = 1.0;
  VI.ForceV(forcePins, vforce);
  readPmuVForce(forcePins, vForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(forcePins), 1e-9);
  CHECK_CLOSE(vforce, vForceM1D, vforce * readPercent);

  // Test force 190uA for force pins
  iforce = 190e-6;
  VI.Force(forcePins, VI_FORCE_I, iforce, 200e-6, 5.0, -1.6);
  readPmuIForce(forcePins, iForceM1D, 200e-6);
#if 0
  // use for debugging
  int const numPins(measPins.GetNumPins());
  for (int i = 0; i < numPins; ++i) {
    std::cout << "expect = " << iforce
      << " A, resolution = " << (iforce * readPercent) 
      << " A, S1 Meas = " << iForceM1D[SITE_1][i]
      << " A, S2 Meas = " << iForceM1D[SITE_2][i]
      << " A" << std::endl;
  }
#endif
  CHECK_CLOSE(iforce, VI.GetForceI(forcePins), 1e-9);
  CHECK_CLOSE(iforce, iForceM1D, iforce * readPercent);

  // Do a connect and make sure the iforce is still correct
  VI.Connect(forcePins, VI_TO_DUT, VI_MODE_LOCAL);
  readPmuIForce(forcePins, iForceM1D, 200e-6);
  CHECK_CLOSE(iforce, VI.GetForceI(forcePins), 1e-9);
  CHECK_CLOSE(iforce, iForceM1D, iforce * readPercent);

  // Switch back to force 1V and the vforce should be programmed correctly
  VI.ForceV(forcePins, vforce);
  readPmuVForce(forcePins, vForceM1D);
#if 0
  // use for debugging
  std::cout << std::endl;
  for (int i = 0; i < numPins; ++i) {
    std::cout << "expect = " << vforce
      << " V, resolution = " << (vforce * readPercent)
      << " V, S1 Meas = " << vForceM1D[SITE_1][i]
      << " V, S2 Meas = " << vForceM1D[SITE_2][i]
      << " V" << std::endl;
  }
#endif
  CHECK_CLOSE(vforce, VI.GetForceV(forcePins), 1e-9);
  CHECK_CLOSE(vforce, vForceM1D, vforce * readPercent);

  VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.0, 256, 10e-6);
  vMeasSimM1D = vforce;
  VI.ReadMeasureAverage(measPins, vMeasM1D, vMeasSimM1D);
  CHECK_CLOSE(vforce, vMeasM1D, vforce * measPercent);

  // Test force 0V for force pins
  vforce = 0.0;
  VI.ForceV(forcePins, vforce);
  readPmuVForce(forcePins, vForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(forcePins), 1e-9);
  CHECK_CLOSE(vforce, vForceM1D, 0.005);

  VI.Disconnect(allPins);

  // Test force 1.5V for force pins
  vforce = 1.5;
  VI.ForceV(forcePins, vforce);
  readPmuVForce(forcePins, vForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(forcePins), 1e-9);
  CHECK_CLOSE(vforce, vForceM1D, vforce * readPercent);
  VI.Force(measPins, VI_FORCE_I, 5e-6, 200e-6, 5.0, -1.6);

  // Do a connect and make the vforce is still correct
  VI.Connect(allPins, VI_TO_DUT, VI_MODE_LOCAL);
  readPmuVForce(forcePins, vForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(forcePins), 1e-9);
  CHECK_CLOSE(vforce, vForceM1D, vforce * readPercent);
  VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 5.0, 256, 10e-6);
  vMeasSimM1D = vforce;
  VI.ReadMeasureAverage(measPins, vMeasM1D, vMeasSimM1D);
#if 0
  // use for debugging
  std::cout << std::endl;
  for (int i = 0; i < numPins; ++i) {
    std::cout << "expect = " << vforce
      << " V, resolution = " << vforce * measPercent
      << " V, S1 Meas = " << vMeasM1D[SITE_1][i]
      << " V, S2 Meas = " << vMeasM1D[SITE_2][i]
      << " V" << std::endl;
  }
#endif
  CHECK_CLOSE(vforce, vMeasM1D, vforce * measPercent);

  // Test force 0V for all pins
  vforce = 0.0;
  VI.ForceV(allPins, vforce);
  readPmuVForce(allPins, vAllForceM1D);
  CHECK_CLOSE(vforce, VI.GetForceV(allPins), 1e-9);
  CHECK_CLOSE(vforce, vAllForceM1D, 0.005);

  VI.Disconnect(allPins);

  cout << "End of TEST(ForceVForceIConnectTest)" << endl << endl;
}

#if 1
enum { groupSize = 2, testSize = 49 };
enum pin_type_enum { TestPinGroup = 0, RefPinGroup = 1 };

const char *GetPinGroup(pin_type_enum pin_type, int groupIdx)
{
  bool exec16pins = IsExec16pins();
  if (exec16pins == true) {
    // use for debug the small number of pins
    const char* testPinGroups[groupSize] = { "PMUEvPins", "PMUOdPins" };
    const char* refPinGroups[groupSize]  = { "PMUOdPins", "PMUEvPins" };
    if (pin_type == TestPinGroup) {
      return (testPinGroups[groupIdx]);
    }
    else if (pin_type == RefPinGroup) {
      return (refPinGroups[groupIdx]);
    }
  }
  else {
    const char* testPinGroups[groupSize] = { "PMUEvPinsAll", "PMUOdPinsAll" };
    const char* refPinGroups[groupSize]  = { "PMUOdPinsAll", "PMUEvPinsAll" };
    if (pin_type == TestPinGroup) {
      return (testPinGroups[groupIdx]);
    }
    else if (pin_type == RefPinGroup) {
      return (refPinGroups[groupIdx]);
    }
  }
  return NULL;
}

TEST(ConnectStateTest)
{
  // run on HW only
  if (isSim())
    return;

  OpVar var("Enable_ConnectStateTest");
  if ((var.Valid() && (var.GetContent().GetBoolValue() == false)) || (systemFail)) {
    cout << endl << "Skipping TEST(ConnectStateTest)" << endl << endl;
    return;
  }
  cout << endl << "Start of TEST(ConnectStateTest)" << endl;

  std::cout << "Running Connect State Test (taking about 60 sec) ..." << std::endl;

  double const resolution(200e-3); // 200 mV
  double const dutSafeResolution(1.2); // 1.2 V
  double const iForce(5e-3);
  double const iForceDutSafe(18e-6); // 250 KOhm * 18 uA = 4.5 V for Dut Safe
  double const vMeasDutSafe(4.5);
  double const iRange(IRANGE_50mA);
  double const iRangeDutSafe(IRANGE_200uA);
  double const vClamp(3.0);
  double const vClampHigh(3.65);
  double const vClampHighDutSafe(5.8);
  double const vClampLow(-1.0);
  double const pmuVForce(2.5);
  double const pmuIForce(10e-3);
  double const dclVih(2.0);
  double const dclVil(0.5);
  double const dclVtt(1.0);
  double const vDelta(0.2);
  double const iDelta(2e-3);
  double const resistance(50.0);
  double const defaultVoltage(0.0);
  double const defaultCurrent(0.0);
  double const dclVDrop(iForce*resistance);

  enum {
    NONE       = 0x00, // both PMU and DCL disconnected
    PMU_FV     = 0x01, // PMU force voltage
    PMU_FI     = 0x02, // PMU force current
    DCL_VIH_M  = 0x04, // DCL VIH drive mode
    DCL_VIH_S  = 0x08, // DCL VIH drive state
    DCL_VIL_M  = 0x10, // DCL VIL drive mode
    DCL_VIL_S  = 0x20, // DCL VIL drive state
    DCL_VTT    = 0x40, // DCL VTT load mode
    DUT_SAFE   = 0x80, // DUT Safe
  };
  struct TestState {
    int    state;
    double forceVal;   // force voltage or current
    double preExpect;  // pre expect voltage or current
    double postExpect; // post expect voltage or current

  } testStates[testSize] {
    {NONE,               defaultVoltage,      vClamp,                 vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FI,             pmuIForce,           vClamp,                -pmuIForce              },
    {PMU_FI,             pmuIForce+iDelta,   -(pmuIForce+iDelta),    -(pmuIForce+iDelta)     },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DCL_VIH_M,          dclVih,              vClamp,                 dclVih+dclVDrop        },
    {DCL_VIH_M,          dclVih+vDelta,       dclVih+vDelta+dclVDrop, dclVih+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {DCL_VIH_S,          dclVih,              vClamp,                 dclVih+dclVDrop        },
    {DCL_VIH_S,          dclVih+vDelta,       dclVih+vDelta+dclVDrop, dclVih+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {DCL_VIL_M,          dclVil,              vClamp,                 dclVil+dclVDrop        },
    {DCL_VIL_M,          dclVil+vDelta,       dclVil+vDelta+dclVDrop, dclVil+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {DCL_VIL_S,          dclVil,              vClamp,                 dclVil+dclVDrop        },
    {DCL_VIL_S,          dclVil+vDelta,       dclVil+vDelta+dclVDrop, dclVil+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {DCL_VTT,            dclVtt,              vClamp,                 dclVtt+dclVDrop        },
    {DCL_VTT,            dclVtt+vDelta,       dclVtt+vDelta+dclVDrop, dclVtt+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {PMU_FV|DCL_VIH_M,   dclVih,              vClamp,                 dclVih                 },
    {PMU_FV|DCL_VIH_M,   dclVih+vDelta,       dclVih+vDelta,          dclVih+vDelta          },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV|DCL_VIL_M,   dclVil,              vClamp,                 dclVil                 },
    {PMU_FV|DCL_VIL_M,   dclVil+vDelta,       dclVil+vDelta,          dclVil+vDelta          },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV|DCL_VTT,     dclVtt,              vClamp,                 dclVtt                 },
    {PMU_FV|DCL_VTT,     dclVtt+vDelta,       dclVtt+vDelta,          dclVtt+vDelta          },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DCL_VIH_M,          dclVih,              vClamp,                 dclVih+dclVDrop        },
    {PMU_FV,             pmuVForce,           dclVih+dclVDrop,        pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {DCL_VIH_M,          dclVih,              pmuVForce,              pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE,           defaultVoltage,      vClamp,                 vMeasDutSafe           },
    {NONE,               defaultVoltage,      vClamp,                 vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE|PMU_FV,    pmuVForce,           vClamp,                 pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE|DCL_VIH_M, dclVih,              vClamp,                 dclVih+dclVDrop        },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
  };

  PinML const pins("PMUEvPinsAll+PMUOdPinsAll");
  bool betaSpears(IsBetaSpears(pins));

  for (int groupIdx = 0; groupIdx < groupSize; ++groupIdx) {
    if (isDebug())
      std::cout << "Testing groupIdx: " << groupIdx << ", GetPinGroup(TestPinGroup, groupIdx): " << GetPinGroup(TestPinGroup, groupIdx) << ", GetPinGroup(RefPinGroup, groupIdx): " << GetPinGroup(RefPinGroup, groupIdx) << std::endl;
    PinML const testPins(GetPinGroup(TestPinGroup, groupIdx));
    PinML const refPins(GetPinGroup(RefPinGroup, groupIdx));
    FloatM1D result;
    const int numPins(testPins.GetNumPins());
    VIConnectPathM1D connectPathM1D(numPins);
    FloatM1D forceM1D(numPins);
    ConnectStateM1D connectStateM1D(numPins);
    DigitalDrvModeM1D drvModeM1D(numPins);
    DigitalDrvStateM1D drvStateM1D(numPins);
    DigitalLoadModeM1D ldModeM1D(numPins);

    // Initialize to force 0V and 0A for test pins
    DIGITAL.Disconnect(testPins, DIGITAL_DCL_TO_DUT);
    VI.Initialize(testPins);
    VI.Force(testPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
    if (isDebug())
      std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
    VI.Force(testPins, VI_FORCE_I, defaultCurrent, 40.75e-3, vClampHigh, vClampLow);
    if (isDebug())
      std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
    VI.Disconnect(testPins);
    VI.ConnectDZ(testPins, VI_MODE_LOCAL);
    VI.Gate(testPins, VI_GATE_ON);

    // Initialize ref (or measure) pins
    VI.Initialize(refPins);
    VI.Disconnect(refPins);
    VI.ConnectDZ(refPins, VI_MODE_LOCAL);
    VI.Gate(refPins, VI_GATE_ON);
    VI.Connect(refPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.InitializeMeasure(refPins);
    VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, vClampLow);
    if (isDebug())
      std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
    VI.ClearMeasurements(refPins);
    VI.SetMeasureMethod(MEASURE_SERIAL);

    int prevState(NONE);
    int prevPrevState(NONE);
    //double prevExpect(vClamp);

    for (int testIdx = 0; testIdx < testSize; ++testIdx) {
      TestState const &testState(testStates[testIdx]);
      int state(testState.state);
      double const forceVal(testState.forceVal);
      double const preExpect(testState.preExpect);
      double const postExpect(testState.postExpect);

      // I. Test set up state
      if (state == NONE) { // both PMU and DCL disconnet
        if (isDebug()) 
          std::cout << std::endl << "STATE (pre): PMU = off, DCL = off" << std::endl;

        if ((prevPrevState & DCL_VIH_M) == DCL_VIH_M) {
          DIGITAL.SetVih(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVih(testPins), 0.01);
        }
        if ((prevPrevState & DCL_VIH_S) == DCL_VIH_S) {
          DIGITAL.SetVih(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVih(testPins), 0.01);

        }
        if ((prevPrevState & DCL_VIL_M) == DCL_VIL_M) {
          DIGITAL.SetVil(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVil(testPins), 0.01);
        }
        if ((prevPrevState & DCL_VIL_S) == DCL_VIL_S) {
          DIGITAL.SetVil(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVil(testPins), 0.01);
        }
        if ((prevPrevState & DCL_VTT) == DCL_VTT) {
          DIGITAL.SetVref(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVref(testPins), 0.01);
        }
        if ((prevPrevState & PMU_FV) == PMU_FV) {
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
          readPmuVForce(testPins, forceM1D);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }

        if ((prevState & DCL_VIH_M) == DCL_VIH_M) {
          DIGITAL.SetVih(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVih(testPins), 0.01);
        }
        if ((prevState & DCL_VIH_S) == DCL_VIH_S) {
          DIGITAL.SetVih(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVih(testPins), 0.01);
          
        }
        if ((prevState & DCL_VIL_M) == DCL_VIL_M) {
          DIGITAL.SetVil(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVil(testPins), 0.01);
        }
        if ((prevState & DCL_VIL_S) == DCL_VIL_S) {
          DIGITAL.SetVil(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVil(testPins), 0.01);
        }
        if ((prevState & DCL_VTT) == DCL_VTT) {
          DIGITAL.SetVref(testPins, 0.0);
          CHECK_CLOSE(0.0, DIGITAL.GetVref(testPins), 0.01);
        }
        if ((prevState & PMU_FV) == PMU_FV) {
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
          readPmuVForce(testPins, forceM1D);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }
        if ((prevState & PMU_FI) == PMU_FI) {
          VI.Force(testPins, VI_FORCE_I, defaultCurrent, 40.75e-3, vClampHigh, vClampLow);
          if (isDebug())
            std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 1e-9);
          readPmuIForce(testPins, forceM1D, IRANGE_50mA);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }
      }

      if ((state & DCL_VIH_M) == DCL_VIH_M) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vih, M" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);
        DIGITAL.SetVih(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        CHECK_CLOSE(forceVal, DIGITAL.GetVih(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, drvModeM1D);
      }
      if ((state & DCL_VIH_S) == DCL_VIH_S) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vih, S" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetVih(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_HIGH);
        CHECK_CLOSE(forceVal, DIGITAL.GetVih(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, drvStateM1D);
      }
      if ((state & DCL_VIL_M) == DCL_VIL_M) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vil, M" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_LOW);
        DIGITAL.SetVil(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        CHECK_CLOSE(forceVal, DIGITAL.GetVil(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_LOW, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_LOW, drvModeM1D);
      }
      if ((state & DCL_VIL_S) == DCL_VIL_S) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vil, S" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetVil(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_LOW);
        CHECK_CLOSE(forceVal, DIGITAL.GetVil(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, drvStateM1D);
      }
      if ((state & DCL_VTT) == DCL_VTT) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vtt" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_OFF);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_VTT);
        DIGITAL.SetVref(testPins, forceVal);
        CHECK_CLOSE(forceVal, DIGITAL.GetVref(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_LD_MODE_VTT, DIGITAL.GetLoadMode(testPins));
        CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, DIGITAL.GetDriveMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_OFF, drvModeM1D);
        readDclLdMode(testPins, ldModeM1D);
        CHECK_EQUAL(DIGITAL_LD_MODE_VTT, ldModeM1D);
      }
      if ((state & DUT_SAFE) == DUT_SAFE) {
        if (isDebug())
          std::cout << "STATE (pre): DUT_SAVE = on" << std::endl;
      } else {
        setDUTSafeMode(testPins, false);
      }
      if ((state & PMU_FV) == PMU_FV) {
        if (isDebug())
          std::cout << "STATE (pre): PMU = FV" << std::endl;
        VI.ForceV(testPins, forceVal);
        if (isDebug())
          std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
        delayMgr.Wait(0.005);
        CHECK_CLOSE(forceVal, VI.GetForceV(testPins), 1e-9);
        readPmuVForce(testPins, forceM1D);
        CHECK_CLOSE(forceVal, forceM1D, 0.01);
      }
      if ((state & PMU_FI) == PMU_FI) {
        if (isDebug())
          std::cout << "STATE (pre): PMU = FI" << std::endl;
        VI.ForceI (testPins, forceVal);
        if (isDebug())
          std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
        delayMgr.Wait(0.005);
        CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 1e-9);
        readPmuIForce(testPins, forceM1D, IRANGE_50mA);
        CHECK_CLOSE(forceVal, forceM1D, 0.01);
      }

      displayDutConnect(testPins);
 
      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        if ((prevState & PMU_FI) == PMU_FI) {
          VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
          if (isDebug())
            std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_50mA, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        } else {
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, vClampLow);
          if (isDebug())
            std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        }
      } else {
        VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, vClampLow);
        if (isDebug())
          std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      }

      VI.ReadMeasureAverage(refPins, result, preExpect);
      if (isDebug()) {
        std::cout << "  expect = " << preExpect << ", result = " << result << std::endl;
        std::cout << "  testPins = " << testPins << std::endl;
        std::cout << "  refPins  = " << refPins << std::endl;
        for (int i = 0; i < numPins; ++i) {
          std::cout << "  expect = " << preExpect
            << ", meas = " <<  result[SITE_1][i] << std::endl;
        }
        if (isDebug()) {
          std::cout << "  GetConnectPath: " << VI.GetConnectPath(testPins) << std::endl;
          readPmuConnectPath(testPins, connectPathM1D);
          std::cout << "  readPmuConnectPath: " << connectPathM1D << std::endl;
          std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          std::cout << "  testPins, FirceI = " << VI.GetForceI(testPins) << std::endl;
          std::cout << "  testPins, ForceType = " << VI.GetForceType(testPins) << std::endl;
          std::cout << "  testPins, MeasureType = " << VI.GetMeasureType(testPins) << std::endl;
        }
      }
      CHECK_CLOSE(preExpect, result, resolution);

      // II. Test final state (Connect or Disconnect)
      if (state == NONE) { // both PMU and DCL disconnet
        if (isDebug())
          std::cout << "STATE (post): PMU = off, DCL = off" << std::endl;
        DIGITAL.Disconnect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_OFF, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_OFF, connectStateM1D);
        CHECK(CheckLS(testPins, 0x000, 0x155));

        VI.Disconnect(testPins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testPins));
        readPmuConnectPath(testPins, connectPathM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
        CHECK(CheckLS(testPins, 0x0000, 0x1400));
      }

      if ((state & DCL_VIH_M) == DCL_VIH_M) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vih, M" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
        CHECK(CheckLS(testPins, 0x155, 0x155));
      }
      if ((state & DCL_VIH_S) == DCL_VIH_S) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vih, S" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
        CHECK(CheckLS(testPins, 0x155, 0x155));
      }
      if ((state & DCL_VIL_M) == DCL_VIL_M) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vil" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
        CHECK(CheckLS(testPins, 0x155, 0x155));
      }
      if ((state & DCL_VIL_S) == DCL_VIL_S) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vil, S" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
        CHECK(CheckLS(testPins, 0x155, 0x155));
      }
      if ((state & DCL_VTT) == DCL_VTT) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vtt" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
        CHECK(CheckLS(testPins, 0x155, 0x155));
      }
      if ((state & DUT_SAFE) == DUT_SAFE) {
        if (isDebug())
          std::cout << "STATE (post): DUT_SAFE = on" << std::endl;
        setDUTSafeMode(testPins, true);
      } else {
        if ((prevState & DUT_SAFE) == DUT_SAFE) {
          setDUTSafeMode(testPins, false);
        }
      }
      if ((state & PMU_FV) == PMU_FV) {
        if (isDebug())
          std::cout << "STATE (post): PMU = FV" << std::endl;
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testPins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(testPins));
        readPmuConnectPath(testPins, connectPathM1D);
        CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
        CHECK(CheckLS(testPins, 0x1400, 0x1400));
      }
      if ((state & PMU_FI) == PMU_FI) {
        if (isDebug())
          std::cout << "STATE (post): PMU = FI" << std::endl;
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testPins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(testPins));
        readPmuConnectPath(testPins, connectPathM1D);
        CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
        CHECK(CheckLS(testPins, 0x1400, 0x1400));
      }

      displayDutConnect(testPins);
 
      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
        if (isDebug())
          std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_50mA, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      } else {
        if (state == DUT_SAFE)
          VI.Force(refPins, VI_FORCE_I, iForceDutSafe, iRangeDutSafe, vClampHighDutSafe, vClampLow);
        else
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, vClampLow);
        if (isDebug())
          std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      }
      VI.ReadMeasureAverage(refPins, result, postExpect);
      if (isDebug()) {
        std::cout << "  expect = " << postExpect << ", result = " << result << std::endl;
        std::cout << "  testPins = " << testPins << std::endl;
        std::cout << "  refPins  = " << refPins << std::endl;
        utl_IPinML iRefPins = UTL_GetInternalPinML(refPins);
        iRefPins.DisableInvalidPins();
        utl_IPinML iTestPins = UTL_GetInternalPinML(testPins);
        iTestPins.DisableInvalidPins();
        utl_IPinMLIter refPinItr = iRefPins.Begin();
        utl_IPinMLIter testPinItr = iTestPins.Begin();
        for (int i = 0; i < numPins && !refPinItr.End() && !testPinItr.End(); ++i, ++refPinItr, ++testPinItr) {
          std::cout
            << "  test-chan: " << testPinItr->GetInstance()
            << ", ref-chan: " << refPinItr->GetInstance()
            << ", expect = " << postExpect
            << ", meas = " <<  result[SITE_1][i] << std::endl;
        }
      }
      Breakpoint("Post Test");
      if (state == DUT_SAFE) {
        if (!betaSpears)
          CHECK_CLOSE(postExpect, result, dutSafeResolution);
      } else {
        CHECK_CLOSE(postExpect, result, resolution);
      }

      prevPrevState = prevState;
      prevState = state;
      //prevExpect = postExpect;
    }
  }

  cout << "End of TEST(ConnectStateTest)" << endl << endl;
}
#endif

