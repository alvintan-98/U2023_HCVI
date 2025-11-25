//-----------------------------------------------------------------------------
// digital TornadoLIB.cpp
//-----------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include "../../mp1_digital_levels.h"
#include <unit_test/LtxUtso.h>
#include <dev/UTLDigitalSupport.h>
#include "config/phx_mp1/MP1Globals.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

//#define DISPLAY_TIME 1
//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {

  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_DELAY_MANAGER& delayMgr(*UTLDelayManager);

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
    static int debug(debugStr == NULL ? 0 : atoi(debugStr));
    return debug;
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
      unsigned const peDrvCtl(reg.read(PE_DRV_CTL));
      if (peDrvCtl & PE_DRV_CTL_VI_CON) {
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
    if (isDebug()) {
      std::cout << "  Cache ConnectState: " << DIGITAL.GetConnectState(pins, DIGITAL_DCL_TO_DUT) << std::endl;
      std::cout << "  HW ConnectState:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const chDclCtl(reg.read(PE_DRV_CTL));
      if (chDclCtl & PE_DRV_CTL_DIG_CON) {
        *connectStateM1DItr = CONNECT_ON;
        if (isDebug())
          std::cout << " ON";
      } else {
        *connectStateM1DItr = CONNECT_OFF;
        if (isDebug())
          std::cout << " OFF";
      }
    }
    if (isDebug())
      std::cout << std::endl;
  }

  void readDclDrvMode(const PinML & pins, DigitalDrvModeM1D & drvModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter drvModeM1DItr(drvModeM1D, pinItr);
    if (isDebug()) {
      std::cout << "  Cache DrvMode: " << DIGITAL.GetDriveMode(pins) << std::endl;
      std::cout << "  HW DrvMode:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const chDaPathCtl(reg.read(PE_CH_DA_PATH_CTL));
      unsigned const chEnPathCtl(reg.read(PE_CH_EN_PATH_CTL));
      if (chEnPathCtl & PE_CH_EN_PATH_CTL_SEL_PAT_EN) {
        *drvModeM1DItr = DIGITAL_DRV_MODE_PATTERN;
        if (isDebug())
          std::cout << " PATTERN";
      } else {
        if (chEnPathCtl & PE_CH_EN_PATH_CTL_SP_EN) { // driver-on: low or high
          if (chDaPathCtl & PE_CH_DA_PATH_CTL_SP_D) {
            *drvModeM1DItr = DIGITAL_DRV_MODE_HIGH;
            if (isDebug())
              std::cout << " HIGH";
          } else {
            *drvModeM1DItr = DIGITAL_DRV_MODE_LOW;
            if (isDebug())
              std::cout << " LOW";
          }
        } else { // driver-off
          *drvModeM1DItr = DIGITAL_DRV_MODE_OFF;
          if (isDebug())
            std::cout << " OFF";
        }
      }
    }
    if (isDebug())
      std::cout << std::endl;
  }

  void readDclDrvState(const PinML & pins, DigitalDrvStateM1D & drvStateM1D)
  {
    DigitalDrvModeM1D drvModeM1D(pins.GetNumPins());
    readDclDrvMode(pins, drvModeM1D);
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter drvStateM1DItr(drvStateM1D, pinItr);
    utl_IRWEnumM1DIter drvModeM1DItr(drvModeM1D, pinItr);
    if (isDebug()) {
      std::cout << "  Cache DrvState: " << DIGITAL.GetDriveState(pins) << std::endl;
      std::cout << "  HW DrvState:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(PIN_STATE));
      DIGITAL_DRV_MODE drvMode((DIGITAL_DRV_MODE)*drvModeM1DItr);
      if (drvMode == DIGITAL_DRV_MODE_PATTERN) {
        if ((regData & PIN_STATE_DRV_EN) == PIN_STATE_DRV_EN)
        {
          if ( (regData & PIN_STATE_DRV_DAT) == PIN_STATE_DRV_DAT) {
            *drvStateM1DItr = DIGITAL_DRV_STATE_HIGH;
            if (isDebug())
              std::cout << " HIGH";
          } else {
            *drvStateM1DItr = DIGITAL_DRV_STATE_LOW;
            if (isDebug())
              std::cout << " LOW";
          }
        }
        else {
          *drvStateM1DItr = DIGITAL_DRV_STATE_OFF;
          if (isDebug())
            std::cout << " OFF";
        }
      } else {
        DIGITAL_DRV_STATE drvState(
          drvMode == DIGITAL_DRV_MODE_HIGH ? 
            DIGITAL_DRV_STATE_HIGH :
            (drvMode == DIGITAL_DRV_MODE_LOW ?
              DIGITAL_DRV_STATE_LOW :
              DIGITAL_DRV_STATE_OFF));
        *drvStateM1DItr = drvState;
        if (isDebug()) {
          if (drvState == DIGITAL_DRV_STATE_HIGH)
            std::cout << "  HIGH";
          else if (drvState == DIGITAL_DRV_STATE_LOW)
            std::cout << "  LOW";
          else
            std::cout << "  OFF";
        }
      }
    }
    if (isDebug())
      std::cout << std::endl;
  }

  void readDclLdMode(const PinML & pins, DigitalLoadModeM1D & ldModeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWEnumM1DIter ldModeM1DItr(ldModeM1D, pinItr);
    if (isDebug()) {
      std::cout << "  Cache LoadMode: " << DIGITAL.GetLoadMode(pins) << std::endl;
      std::cout << "  HW LoadMode:";
    }
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const chDaPathCtl(reg.read(PE_CH_DA_PATH_CTL));
      if (chDaPathCtl & PE_CH_DA_PATH_CTL_HIZ_MD) {
        *ldModeM1DItr = DIGITAL_LD_MODE_VTT;
        if (isDebug())
          std::cout << " VTT";
      } else {
        *ldModeM1DItr = DIGITAL_LD_MODE_OFF;
        if (isDebug())
          std::cout << " OFF";
      }
    }
    if (isDebug())
      std::cout << std::endl;
  }

  double convertToVF(int hwVal, double lsb, unsigned int usedBits, unsigned int signedBit)
  {
    bool neg(false);
    if (hwVal & signedBit) {
      hwVal = ~hwVal + 1;
      neg = true;
    }
    double fVal((hwVal & usedBits) * lsb);
    if (neg)
      fVal = -fVal;
    return fVal;
  }
  unsigned int const SIGNED_BIT_16(0x00008000);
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
      *forceM1DItr = convertToVF(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL, SIGNED_BIT_16);
    }
  }

  const double ICLAMP_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_IC_REF_VAL_LSB * 10000.0); // ICLAMP MAX LSB = 16e-9*10000=160e-6
  const double IFORCE_LSB(LTXC::PHX_MP1::SEG1::PAT::PMU_FI_REF_VAL_LSB * 10000.0); // IFORCE MAX LSB = 0.125e-9*10000=1.25e-6

  const double MAX_ICLAMP(40.96e-3-ICLAMP_LSB);    // +40.96 mA - 160e-6 = +40.8 mA
  const double MIN_ICLAMP(-40.96e-3+ICLAMP_LSB);   // -40.96 mA + 160e-6 = -40.8 mA

  const double IRANGE_4p096uA(4.096e-6);           // 4.096 uA
  const double IRANGE_40p96uA(40.96e-6);           // 40.96 uA
  const double IRANGE_409p6uA(409.6e-6);           // 409.6 uA
  const double IRANGE_4p096mA(4.096e-3);           // 4.096 mA
  const double IRANGE_40p96mA(MAX_ICLAMP);         // limit to the max iclamp (40.8 mA)

  double getILsbWeight(double lsbVal, double iRange)
  {
    double lsb = lsbVal;
    if (iRange <= IRANGE_4p096uA)
      lsb *= 1.0;
    else if (iRange <= IRANGE_40p96uA)
      lsb *= 10.0;
    else if (iRange <= IRANGE_409p6uA)
      lsb *= 100.0;
    else if (iRange <= IRANGE_4p096mA)
      lsb *= 1000.0;
    else if (iRange <= IRANGE_40p96mA)
      lsb *= 10000.0;

    return lsb;
  }

  double convertToIF(int hwVal, double lsb, int usedBits)
  {
    double lvl(0.0);
    if (hwVal > 0x8000) {
      lvl = -(0x10000 - hwVal) * (lsb * usedBits) / 65536; 
    } else {
      hwVal &= usedBits;
      lvl = hwVal * (lsb * usedBits) / 65536;
    }

    return lvl;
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
      double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, range));
      *forceM1DItr = convertToIF(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL);
    }
  }

  void setDUTSafeMode(const PinML & pins, bool value) {
    UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
    if (pins.Valid()) {
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML iPins = UTL_GetInternalPinML(pins);
      const Core::Resource& allRsrcs = iPins.GetFilteredTesterBusResource();
      unsigned int data = PE_DRV_CTL_SAFE_EN_WE;
      if(value) {
        data |= PE_DRV_CTL_SAFE_EN;
      }
      for (Core::SegmentRsrcIter segItr(allRsrcs); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(PE_DRV_CTL, data);
      }
    }
  }

  void readDUTSafeMode(const PinML & pins, BoolM1D & modeM1D)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    ipins.DisableInvalidPins();
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource rsrc;
    utl_IPinMLIter pinItr;
    utl_IRWBoolM1DIter modeM1DItr(modeM1D, pinItr);
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      rsrc = pinItr->GetTesterBusResourceItem();
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());
      unsigned const regData(reg.read(PE_DRV_CTL));
      if (regData & PE_DRV_CTL_SAFE_EN)
        *modeM1DItr = true;
      else
        *modeM1DItr = false;
    }
  }

} // end of namespace

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

#if 1
TEST(SotEotTest)
{
  std::cout << "Running SotEotTest ..." << std::endl;

  PinML d0Pins("P0D0 + P1D0 + P2D0 + P3D0");
  PinML d1Pins("P0D1 + P1D1 + P2D1 + P3D1");
  PinML d2Pins("P0D2 + P1D2 + P2D2 + P3D2");
  PinML d3Pins("P0D3 + P1D3 + P2D3 + P3D3");
  PinML pins(d0Pins + d1Pins + d2Pins + d3Pins);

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
    VI.SetMeasureIRange(pins, 4e-3); 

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

    VI.SetMeasureIRange(pins, 40e-3);
    VI.Disconnect(pins);

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);

    firstRun = false;
  }
}
#endif

#if 1
TEST(DriveState)
{
  // run on HW only
  if (isSim())
    return;

  cout << "Running Drive State Test..." << endl;

//#if 0
    PinML d0Pins("P0D0 + P1D0 + P2D0 + P3D0");
    PinML d1Pins("P0D1 + P1D1 + P2D1 + P3D1");
    PinML d2Pins("P0D2 + P1D2 + P2D2 + P3D2");
    PinML d3Pins("P0D3 + P1D3 + P2D3 + P3D3");
//#endif

   // use for debug purpose
#if 0
    PinML d0Pins("P0D0");
    PinML d1Pins("P0D1");
    PinML d2Pins("P0D2");
    PinML d3Pins("P0D3");
#endif
    PinML allPins(d0Pins + d1Pins + d2Pins + d3Pins);

    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_PATTERN);

    DIGITAL.SetDriveState(d3Pins, DIGITAL_DRV_STATE_LOW);
    DIGITAL.SetDriveState(d0Pins, DIGITAL_DRV_STATE_LOW);
    DIGITAL.SetDriveState(d2Pins, DIGITAL_DRV_STATE_HIGH);
    DIGITAL.SetDriveState(d1Pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d0Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));

    DIGITAL.SetDriveState(d3Pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d0Pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d1Pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d3Pins, DIGITAL_DRV_STATE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d3Pins, DIGITAL_DRV_STATE_OFF);
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_OFF, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d0Pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d3Pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d2Pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d0Pins));

    DIGITAL.SetDriveState(d1Pins, DIGITAL_DRV_STATE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d3Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d2Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d1Pins));
    CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(d0Pins));
   
    DIGITAL.SetDriveState(allPins, DIGITAL_DRV_STATE_OFF);
    DIGITAL.SetDriveMode(allPins, DIGITAL_DRV_MODE_OFF);
}
#endif

#if 1
TEST(ConnectState)
{
  // run on HW only
  if (isSim())
    return;

  cout << "Running Connect State Test..." << endl;

  enum { groupSize = 2, testSize = 49 };

  // use for debugging the small number of channels
#if 0
  const char* testPinGroups[groupSize] = { "Port0_Data", "Port1_Data" };
  const char* refPinGroups[groupSize]  = { "Port1_Data", "Port0_Data" };
#endif
  const char* testPinGroups[groupSize] = { "Port0_Data + Port2_Data", "Port1_Data + Port3_Data" };
  const char* refPinGroups[groupSize]  = { "Port1_Data + Port3_Data", "Port0_Data + Port2_Data" };

  double const resolution(200e-3); // 200 mV
  double const iForce(5e-3);
  double const vForceDutSafe(0.39); // 0.39 V / 100 KOhm = 3.9 uA for Dut Safe
  double const iMeasDutSafe(3.9e-6);
  double const iRange(40e-3);
  double const iRangeDutSafe(IRANGE_4p096uA);
  double const vClamp(3.0);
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
    {DCL_VIL_S,          dclVil,              vClamp,                 dclVil+dclVDrop        },
    {DCL_VIL_S,          dclVil+vDelta,       dclVil+vDelta+dclVDrop, dclVil+vDelta+dclVDrop },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
    {DCL_VIL_M,          dclVil,              vClamp,                 dclVil+dclVDrop        },
    {DCL_VIL_M,          dclVil+vDelta,       dclVil+vDelta+dclVDrop, dclVil+vDelta+dclVDrop },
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
    {DUT_SAFE,           defaultVoltage,      vClamp,                 iMeasDutSafe           },
    {NONE,               defaultVoltage,      vClamp,                 vClamp                 },
    {PMU_FV,             pmuVForce,           vClamp,                 pmuVForce              },
    {PMU_FV,             pmuVForce+vDelta,    pmuVForce+vDelta,       pmuVForce+vDelta       },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE|PMU_FV,    pmuVForce,           vClamp,                 pmuVForce              },
    {NONE,               defaultVoltage,      defaultVoltage,         vClamp                 },
    {DUT_SAFE|DCL_VIH_M, dclVih,              vClamp,                 dclVih+dclVDrop        },
    {NONE,               defaultVoltage,      dclVDrop,               vClamp                 },
  };

  for (int groupIdx = 0; groupIdx < groupSize; ++groupIdx) {
    PinML const testPins(testPinGroups[groupIdx]);
    PinML const refPins(refPinGroups[groupIdx]);
    FloatM1D result;
    const int numPins(testPins.GetNumPins());
    VIConnectPathM1D connectPathM1D(numPins);
    FloatM1D forceM1D(numPins);
    ConnectStateM1D connectStateM1D(numPins);
    DigitalDrvModeM1D drvModeM1D(numPins);
    DigitalDrvStateM1D drvStateM1D(numPins);
    DigitalLoadModeM1D ldModeM1D(numPins);
    BoolM1D dutSafeM1D(numPins);

    VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
    DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
    readPmuConnectPath(testPins, connectPathM1D);
    CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
    readDclConnectState(testPins, connectStateM1D);
    CHECK_EQUAL(CONNECT_ON, connectStateM1D);
    setDUTSafeMode(testPins, false);
    readDUTSafeMode(testPins, dutSafeM1D);
    CHECK_EQUAL(false, dutSafeM1D);
    
    UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    readPmuConnectPath(testPins, connectPathM1D);
    CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
    readDclConnectState(testPins, connectStateM1D);
    CHECK_EQUAL(CONNECT_OFF, connectStateM1D);
    readDUTSafeMode(testPins, dutSafeM1D);
    CHECK_EQUAL(true, dutSafeM1D);

    // Initialize ref (or measure) pins
    VI.Initialize(refPins);
    VI.Disconnect(refPins);
    VI.ConnectDZ(refPins, VI_MODE_LOCAL);
    VI.Gate(refPins, VI_GATE_ON);
    VI.Connect(refPins, VI_TO_DUT, VI_MODE_LOCAL);
    VI.InitializeMeasure(refPins);
    VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
    if (isDebug())
      std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
    VI.ClearMeasurements(refPins);
    VI.SetMeasureMethod(MEASURE_SERIAL);

    // Initialize to force 0V and 0A for test pins
    DIGITAL.Disconnect(testPins, DIGITAL_DCL_TO_DUT);

    VI.Initialize(testPins);
    VI.Force(testPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
    if (isDebug())
      std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
    VI.Force(testPins, VI_FORCE_I, defaultCurrent, 40.75e-3, 3.65, -1.5);
    if (isDebug())
      std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
    VI.Disconnect(testPins);
    VI.ConnectDZ(testPins, VI_MODE_LOCAL);
    VI.Gate(testPins, VI_GATE_ON);

    int prevState(NONE);
    int prevPrevState(NONE);
    //double prevExpect(vClamp);

    readDclDrvMode(testPins, drvModeM1D);
    readDclDrvState(testPins, drvStateM1D);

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
          VI.Force(testPins, VI_FORCE_I, defaultCurrent, 40.75e-3, 3.65, -1.5);
          if (isDebug())
            std::cout << "  testPins, ForceI = " << VI.GetForceI(testPins) << std::endl;
          VI.ForceV(testPins, forceVal);
          if (isDebug())
            std::cout << "  testPins, ForceV = " << VI.GetForceV(testPins) << std::endl;
          delayMgr.Wait(0.005);
          CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 0.01); // cannot force exactly 0.0 A for MP1
          readPmuIForce(testPins, forceM1D, IRANGE_40p96mA);
          CHECK_CLOSE(forceVal, forceM1D, 0.01);
        }
      }

      if ((state & DCL_VIH_M) == DCL_VIH_M) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vih, M" << std::endl;
        readDclDrvMode(testPins, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_HIGH);
        readDclDrvState(testPins, drvStateM1D);
        DIGITAL.SetVih(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        CHECK_CLOSE(forceVal, DIGITAL.GetVih(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, drvStateM1D);
        readDclLdMode(testPins, ldModeM1D);
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, ldModeM1D);
      }
      if ((state & DCL_VIH_S) == DCL_VIH_S) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vih, S" << std::endl;

        readDclDrvState(testPins, drvStateM1D);
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_PATTERN);

        readDclDrvState(testPins, drvStateM1D);

        DIGITAL.SetVih(testPins, forceVal);
        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_LOW);
        CHECK_CLOSE(forceVal, DIGITAL.GetVih(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, drvStateM1D);

        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_HIGH);
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(testPins));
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

        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(testPins));
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, drvStateM1D);
      }
      if ((state & DCL_VIL_S) == DCL_VIL_S) {
        if (isDebug())
          std::cout << "STATE (pre): DCL = vil, S" << std::endl;
        DIGITAL.SetDriveMode(testPins, DIGITAL_DRV_MODE_PATTERN);
        DIGITAL.SetVil(testPins, forceVal);
        DIGITAL.SetLoadMode(testPins, DIGITAL_LD_MODE_OFF);
        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_HIGH);
        CHECK_CLOSE(forceVal, DIGITAL.GetVil(testPins), 0.01);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, DIGITAL.GetDriveMode(testPins));
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, DIGITAL.GetDriveState(testPins));
        CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(testPins));
        readDclDrvMode(testPins, drvModeM1D);
        CHECK_EQUAL(DIGITAL_DRV_MODE_PATTERN, drvModeM1D);
        readDclDrvState(testPins, drvStateM1D);
        CHECK_EQUAL(DIGITAL_DRV_STATE_HIGH, drvStateM1D);
        
        DIGITAL.SetDriveState(testPins, DIGITAL_DRV_STATE_LOW);
        CHECK_EQUAL(DIGITAL_DRV_STATE_LOW, DIGITAL.GetDriveState(testPins));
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
        CHECK_CLOSE(forceVal, VI.GetForceI(testPins), 0.01); // cannot force exactly 0.0 A for MP1
        readPmuIForce(testPins, forceM1D, IRANGE_40p96mA);
        CHECK_CLOSE(forceVal, forceM1D, 0.01);
      }

      //displayDutConnect(testPins);
 
      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        if ((prevState & PMU_FI) == PMU_FI) {
          VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
          if (isDebug())
            std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_40p96mA, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        } else {
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
          if (isDebug())
            std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
          delayMgr.Wait(0.005);
          VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
          if (isDebug())
            std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
        }
      } else {
        VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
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

        VI.Disconnect(testPins);
        CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testPins));
        readPmuConnectPath(testPins, connectPathM1D);
        CHECK_EQUAL(VI_DISCONNECTED, connectPathM1D);
      }

      if ((state & DCL_VIH_M) == DCL_VIH_M) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vih, M" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
      }
      if ((state & DCL_VIH_S) == DCL_VIH_S) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vih, S" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
      }
      if ((state & DCL_VIL_M) == DCL_VIL_M) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vil" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
      }
      if ((state & DCL_VIL_S) == DCL_VIL_S) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vil, S" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
      }
      if ((state & DCL_VTT) == DCL_VTT) {
        if (isDebug())
          std::cout << "STATE (post): DCL = vtt" << std::endl;
        DIGITAL.Connect(testPins, DIGITAL_DCL_TO_DUT);
        CHECK_EQUAL(CONNECT_ON, DIGITAL.GetConnectState(testPins, DIGITAL_DCL_TO_DUT));
        readDclConnectState(testPins, connectStateM1D);
        CHECK_EQUAL(CONNECT_ON, connectStateM1D);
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
      }
      if ((state & PMU_FI) == PMU_FI) {
        if (isDebug())
          std::cout << "STATE (post): PMU = FI" << std::endl;
        VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL);
        CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testPins));
        CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(testPins));
        readPmuConnectPath(testPins, connectPathM1D);
        CHECK_EQUAL(VI_TO_DUT, connectPathM1D);
      }

      //displayDutConnect(testPins);
 
      // do the current or voltage measure on the ref pins and compare the results with expect values
      if ((state & PMU_FI) == PMU_FI) {
        VI.Force(refPins, VI_FORCE_V, defaultVoltage, 3.5, 40.75e-3);
        if (isDebug())
          std::cout << "  refPins, ForceV = " << VI.GetForceV(refPins) << std::endl;
        delayMgr.Wait(0.005);
        VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_40p96mA, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      } else {
        if (state == DUT_SAFE)
          VI.Force(refPins, VI_FORCE_V, vForceDutSafe, 3.5, 40.75e-3);
        else
          VI.Force(refPins, VI_FORCE_I, iForce, iRange, vClamp, -1.5);
        if (isDebug())
          std::cout << "  refPins, ForceI = " << VI.GetForceI(refPins) << std::endl;
        delayMgr.Wait(0.005);
        if (state == DUT_SAFE)
          VI.StartMeasure(refPins, VI_MEASURE_I, VI_MEASURE_AVERAGE, IRANGE_4p096uA, 256, 10e-6);
        else
          VI.StartMeasure(refPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, 3.5, 256, 10e-6);
        if (isDebug())
          std::cout << "  refPins, MeasType = " << VI.GetMeasureType(refPins) << std::endl;
      }
      VI.ReadMeasureAverage(refPins, result, postExpect);
      if (isDebug()) {
        std::cout << "  expect = " << postExpect << ", result = " << result << std::endl;
        std::cout << "  testPins = " << testPins << std::endl;
        std::cout << "  refPins  = " << refPins << std::endl;
        for (int i = 0; i < numPins; ++i) {
          std::cout << "  expect = " << postExpect
            << ", meas = " <<  result[SITE_1][i] << std::endl;
        }
      }
      Breakpoint("Post Test");
      CHECK_CLOSE(postExpect, result, resolution);

      prevPrevState = prevState;
      prevState = state;
      //prevExpect = postExpect;
    }
  }
}
#endif
