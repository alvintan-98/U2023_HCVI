/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include <math.h>
#include "HSI2xInstrument.h" // 1st include to assure can compile standalone.
#include "HeliosGlobals.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "SV3D_RegDefinition.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#undef INSTALL_REGTABLE

#include "support_lib/hsix/cal_data/HSI1xCalData.h"

#include <boost/lexical_cast.hpp>
#include "HSIEvents.h"

using namespace LTXC;
using LTXC::Phoenix::CpiRegBus;
using Helios::HSI2xBoard;
using Helios::PmuModule;
using Helios::HSI2xInstrument;
using Phoenix::PHXResourceHelper;

namespace {
  bool useCalfile() {
    static bool cal = !!::getenv("CAL_DONT_USE_EEPROM");
    return cal;
  }

  LTXC::Phoenix::InstrumentFactory<HSI2xInstrument> hsi2xFac("LTXC_PHX_HSI2x");

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
    // Get / Register our PowerIta control unit for our instrument type.
    // We use a type 4 setup (2000kHz to 3000kHz program range with system default of 2500kHz).
    double min = 2000e3, max = 3000e3, dflt = 2500e3;
    static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, min, max, dflt); // Compiler will make this thread safe 1-time execution.
    return *pwrIta;
  }

  const XDB::RegisterTable &hs2Regs() {
    static XDB::RegisterTable *instance = new XDB::RegisterTable("HSI2xBase_Seg1", PHX_HSI2x::SEG1::installRegTable);
    return *instance;
  }

  // HSI2x only support action request based on events.
    //  Phoenix::CpiBasicUserEvent::BasicAcc hsi2xEvents(Phoenix::CpiBasicUserEvent::ActMask);
}

//----------------------------------------------------------------------------
// HSI2x main board
HSI2xBoard::HSI2xBoard(
  const Core::InstrumentInfo &instrInfo,
  const std::string &boardName,
  Core::RegisterBus &regBus,
  Core::SPI_Bus &spiBus,
  Core::JTagPort &jtagPort0,
  Core::JTagPort &seFpgaChain)
  :
  InstrumentModule(instrInfo, boardName),
  _hs2Fpga(instrInfo, UTL_HSI2x_FPGA_NAME),
  _regBus(regBus),
  _rawA(instrInfo, regBus, spiBus, true),
  _rawB(instrInfo, regBus, spiBus, false),
  _seFpga1(instrInfo, "SE_G1", "SE"),
  _seFpga2(instrInfo, "SE_G2", "SE"),
  _seFpga3(instrInfo, "SE_G3", "SE"),
  _seFpga4(instrInfo, "SE_G4", "SE")
{
  registerFpga(_hs2Fpga);
  registerFpga(_seFpga1);
  registerFpga(_seFpga2);
  registerFpga(_seFpga3);
  registerFpga(_seFpga4);

  _hs2Fpga.setJTagDevice(*new Core::JTagDevice(jtagPort0, _hs2Fpga.getName(), 1, Core::JTagDevice::getControl("XC6S")));

  _seFpga1.setJTagDevice(*new Core::JTagDevice(seFpgaChain, _seFpga1.getName(), 1, Core::JTagDevice::getControl("XC6S")));
  _seFpga2.setJTagDevice(*new Core::JTagDevice(seFpgaChain, _seFpga2.getName(), 2, Core::JTagDevice::getControl("XC6S")));
  _seFpga3.setJTagDevice(*new Core::JTagDevice(seFpgaChain, _seFpga3.getName(), 3, Core::JTagDevice::getControl("XC6S")));
  _seFpga4.setJTagDevice(*new Core::JTagDevice(seFpgaChain, _seFpga4.getName(), 4, Core::JTagDevice::getControl("XC6S")));
    
  Phoenix::CpiRegBus &cpiBus(static_cast<Phoenix::CpiRegBus&>(_regBus.wrappedBus()));
  using namespace PHX_HSI2x::SEG1::HS2;
  cpiBus.registerStatusItem("SV3D_BUSY", Core::HwStatus::Busy, 
                            STATUS, STATUS_SV_CSR_SV_BSY, 0, true);
  Core::HwStatus::ItemPtr svBusyA(cpiBus.registerStatusItem("BUSA_BUSY", Core::HwStatus::Busy, 
                                                            STATUS, STATUS_SV_CSR_DB_RDYA, 0, false));
  Core::HwStatus::ItemPtr svBusyB(cpiBus.registerStatusItem("BUSB_BUSY", Core::HwStatus::Busy, 
                                                            STATUS, STATUS_SV_CSR_DB_RDYB, 0, false));
  cpiBus.registerStatusItem("LVLBSY", Core::HwStatus::Busy,
                            STATUS, STATUS_LVL_BUSY | STATUS_ADC_BUSY, 0, true);
  _rawA.finalizeConstruction(svBusyA);
  _rawB.finalizeConstruction(svBusyB);
}

HSI2xBoard::~HSI2xBoard()
{
}

void HSI2xBoard::finalizeConstruction()
{
}

//-----------------------------------------------------------------------------
bool HSI2xBoard::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_HSI2x::SEG1::CPIN;
    reg.setRegisterBus(_regBus);
    reg.write(FPGA_DIAG, 0xa382);  // Try to talk to fpga regs.
    unsigned int hwr1 = reg.read(FPGA_REV);
    unsigned int dbg1 = reg.read(FPGA_DIAG);
    reg.write(FPGA_DIAG, 0xdb91);
    unsigned int hwr2 = reg.read(FPGA_REV);
    unsigned int dbg2 = reg.read(FPGA_DIAG);
    alive = ((hwr1 == hwr2) &&
             ((dbg1 & 0xffff) == 0xa382) &&
             ((dbg2 & 0xffff) == 0xdb91));
    alive |= hwc.isSimMode();
  }
  if (str) *str << getStateString(alive);
  return alive;
}

void HSI2xBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do no redo other than first time.

  // Issue a reset on our external interface, Not the HW / Instrument itself.
  static_cast<Phoenix::CpiRegBus&>(_regBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    using namespace PHX_HSI2x::SEG1::CPIN;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    unsigned int designRev(reg.read(FPGA_REV));
    unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
    setFpgaDesignRev(_hs2Fpga, designRev, pureRev);

    {
      unsigned int designRev(_seFpga1.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_seFpga1,designRev, pureRev);
    }
    {
      unsigned int designRev(_seFpga2.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_seFpga2,designRev, pureRev);
    }

    {
      unsigned int designRev(_seFpga3.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_seFpga3,designRev, pureRev);
    }
    {
      unsigned int designRev(_seFpga4.jTagDevice()->userCode());
      unsigned int pureRev(designRev & 0xffffffff);
      setFpgaDesignRev(_seFpga4,designRev, pureRev);
    }

  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

void HSI2xBoard::selfReset(Core::HWContext &hwc)
{
  if (!isAlive(hwc))
    return; // Do not try to reset if FPGA is not loaded.

  Core::Register &reg(hwc.getRegister());
  std::string  thisRegSegName("Seg1");

  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
      continue;

    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    using namespace PHX_HSI2x::SEG1::HS2;

    //Temporary fix for issue in which the calbus switches are not synchronized
    //to the default state of the cal_rly_cal register when fpga image is loaded
    //to the instrument. This may lead to calbus switches being closed unexpectedly
    //causing diag tests to fail.
    //Note: no plan to fix firmware at this point.
    reg.write(CAL_RLY_CAL_0, CAL_RLY_CAL_0_SPARE1 | CAL_RLY_CAL_0_SPARE1_WE);
    reg.write(CAL_RLY_CAL_1B, CAL_RLY_CAL_1B_R953K_S | CAL_RLY_CAL_1B_R953K_S_WE);
    reg.write(CAL_RLY_CTL, CAL_RLY_CTL_CAL_1_UPD_INV | CAL_RLY_CTL_CAL_0_UPD_INV);
    hwc.usDelay().wait(reg.getTag(500).get());
    reg.write(CAL_RLY_CAL_0, CAL_RLY_CAL_0_SPARE1_WE);
    reg.write(CAL_RLY_CAL_1B, CAL_RLY_CAL_1B_R953K_S_WE);
    reg.write(CAL_RLY_CTL, CAL_RLY_CTL_CAL_1_UPD_INV | CAL_RLY_CTL_CAL_0_UPD_INV);
    hwc.usDelay().wait(reg.getTag(500).get());

    // Central-Bias-On: central pwr up MV,MI,FV,FI, not sure if needed for monitor buffers
    reg.write(PE_CEN_PWR_CTL, PE_CEN_PWR_CTL_CEN_BIAS_ON_WE | PE_CEN_PWR_CTL_CEN_BIAS_ON);
    // Aux-Mon-On: central pwr up MV,MI
    // Aux-Mon-OE: central pwr up MV,MI, connect monitor output through buffers
    reg.write(PE_CEN_MON_CTL,
      PE_CEN_MON_CTL_AUX_MON_ON_WE | PE_CEN_MON_CTL_AUX_MON_ON  |
      PE_CEN_MON_CTL_AUX_MON_OE_WE | PE_CEN_MON_CTL_AUX_MON_OE);
    // Central-TJ-On: central pwr up Tj, needed for Central-Tj meas (latches alarm)
    // V-Ref-On: central pwr up MV,MI,FV,FI
    reg.write(PE_CEN_PWR_DN1, 
      PE_CEN_PWR_DN1_CEN_TJ_ON_WE | PE_CEN_PWR_DN1_CEN_TJ_ON |
      PE_CEN_PWR_DN1_V_REF_ON_WE  | PE_CEN_PWR_DN1_V_REF_ON);
    // Sel-F-Gnd: all channels pwr up FV, set DUT gnd for F1 (and F0)
    reg.write(PE_CH_ANALOG_CTL, PE_CH_ANALOG_CTL_SEL_F_GND_WE | PE_CH_ANALOG_CTL_SEL_F_GND);
    // Con-PMU-Comp-Cap: all channels pwr up FV,FI, output stage compensation
    // Sel-MI-ICl: all channels pwr up FV,FI, set current clamp to use range resistor
    reg.write(PE_CH_LVL_SEL_PMU_CTL,
      PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE | PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP  |
      PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE       | PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL);

    // TJ-On: all channels  pwr up Tj, needed for channel Tj meas (latches alarm)
    // S-Gnd-On: all channels pwr up FI, needed for F2 DAC
    // F-Gnd-On: all channels pwr up FV
    // F2-Level-On: all channels pwr up FI, turn on F2 DAC
    // Clamp-Level-On: all channels pwr up FV,FI, turn on Clamp DAC
    // F1-Level-On: all channels pwr up FI, turn on F1 DAC
    // F0-Level-On: all channels pwr up FV, turn on F0 DAC
    // MI-FI-ICl-On: all channels pwr up FV,FI
    // ICl-On: all channels pwr up FV,FI, enable current clamps (can user disable current clamps?)
    // PMU-On: all channels pwr up FV,FI, turn on PMU
    // Channel-Bias-On: all channels pwr up FV,FI, turn on channel bias
    // DAC-Central-On: all channels pwr up FV,FI, turn on channel DACs
    reg.write(PE_CH_PWR_DN1,
      PE_CH_PWR_DN1_TJ_ON_WE        | PE_CH_PWR_DN1_TJ_ON        |
      PE_CH_PWR_DN1_S_GND_ON_WE     | PE_CH_PWR_DN1_S_GND_ON     |
      PE_CH_PWR_DN1_F_GND_ON_WE     | PE_CH_PWR_DN1_F_GND_ON     |
      PE_CH_PWR_DN1_F2_LVL_ON_WE    | PE_CH_PWR_DN1_F2_LVL_ON    |
      PE_CH_PWR_DN1_CLMP_LVL_ON_WE  | PE_CH_PWR_DN1_CLMP_LVL_ON  |
      PE_CH_PWR_DN1_F1_LVL_ON_WE    | PE_CH_PWR_DN1_F1_LVL_ON    |
      PE_CH_PWR_DN1_F0_LVL_ON_WE    | PE_CH_PWR_DN1_F0_LVL_ON    |
      PE_CH_PWR_DN1_MI_FI_ICI_ON_WE | PE_CH_PWR_DN1_MI_FI_ICI_ON |
      PE_CH_PWR_DN1_ICL_ON_WE       | PE_CH_PWR_DN1_ICL_ON       |
      PE_CH_PWR_DN1_PMU_ON_WE       | PE_CH_PWR_DN1_PMU_ON       |
      PE_CH_PWR_DN1_CH_BIAS_ON_WE   | PE_CH_PWR_DN1_CH_BIAS_ON   |
      PE_CH_PWR_DN1_DAC_CEN_ON_WE   | PE_CH_PWR_DN1_DAC_CEN_ON);
    // VLOW_GND switch: FPGA pwr up cal, prevent floating op-amp input
    reg.write(CAL_RLY_CAL_1B, CAL_RLY_CAL_1B_VLOW_GND_WE | CAL_RLY_CAL_1B_VLOW_GND);

    // IForce range follows IMeas range
    reg.write(PE_CH_ANALOG_CTL,
      PE_CH_ANALOG_CTL_IM_WE | (8 << PE_CH_ANALOG_CTL_IM_OFFSET) |  // default to 4 mA imeas range
      PE_CH_ANALOG_CTL_SEL_MI_0_4_WE | (3 << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) | // default to 4 mA iforce range
      PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x0 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET));

    // Config/Connect Section
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE | 0);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_CON_PMU_FS_WE | 0);
    reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | (0 << DUT_CONNECT_PMU_CON_OFFSET));

    // Clamp/Force Section

    // force 0A and max vclamp
    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

    // default clamp max (3.65 V) and clamp min (-1.5 V)
    unsigned int vClampMaxHwVal(round(fabs(3.65)/PMU_VC_REF_VCH_LSB));
    vClampMaxHwVal &= (PMU_VC_REF_VCH >> PMU_VC_REF_VCH_OFFSET);
    unsigned int vClampMinHwVal(round(fabs(-1.5)/PMU_VC_REF_VCL_LSB));
    vClampMinHwVal = (~vClampMinHwVal + 1) & (PMU_VC_REF_VCL >> PMU_VC_REF_VCL_OFFSET);
    reg.write(PMU_VC_REF, 
      PMU_VC_REF_VCH_WE | (vClampMaxHwVal << PMU_VC_REF_VCH_OFFSET) |
      PMU_VC_REF_VCL_WE | (vClampMinHwVal << PMU_VC_REF_VCL_OFFSET));

    // for 4 mA default iforce range, convert default iForce (102.4 uA) to a hex value
    unsigned int iForceHwVal((static_cast<unsigned int>(static_cast<int>(round(102.4e-6/PMU_FI_REF_VAL_LSB_arr[3])))) & PMU_FI_REF_VAL);
    reg.write(PMU_FI_REF, iForceHwVal);

    // force 0V and max iclamp
    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
    reg.write(PMU_CFG, PMU_CFG_MVMI_WE | PMU_CFG_MVMI);
    // convert iClamp to a hex value
    unsigned int icHwVal((static_cast<unsigned int>(static_cast<int>(round(31.25e-3/PMU_IC_REF_VAL_LSB_arr[4])))) & PMU_IC_REF_VAL);
    reg.write(PMU_IC_REF, icHwVal); // default to 31.25 mA current clamp
    reg.write(PMU_CFG, PMU_CFG_MVMI_WE | PMU_CFG_MVMI);
    // default vForce (0 V) to a hex value
    reg.write(PMU_FV_REF, 0); 

    // Measure Section

    // default to force voltage and measure current
    reg.write(PMU_CFG, PMU_CFG_MVMI_WE | PMU_CFG_MVMI);

    // Con-FS-S: all channels pwr up MV,MI,FV,FI, connect sense to DUT
    // PMU-Gm<1:0>: all channels pwr up FV,FI, set PMU gm
    // PMU-Av<1:0>: all channels pwr up FV,FI, set PMU gain
    reg.write(PE_CH_PMU_CTL,
      PE_CH_PMU_CTL_CON_FS_S_WE | PE_CH_PMU_CTL_CON_FS_S |
      PE_CH_PMU_CTL_PMU_GM_WE   | (0x0 << PE_CH_PMU_CTL_PMU_GM_OFFSET) |
      PE_CH_PMU_CTL_PMU_AV_WE   | 0);

    // set default measure samples (1)
    reg.write(ADC_CSR, ADC_CSR_SMPL_WE | 0);

    // set ADC measure settling time to 200 us delay.
    // It is used when switching ADC channels on AUX_MON bus.
    reg.write(ADC_MEAS_STIME, 0xC8);

    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // set Vcom to 650mV (override FW default of 675mV)
    unsigned int vcomNomHwVal(round(fabs(0.65)/CM_DAC_NOM_VAL_LSB));
    reg.write(CM_DAC_NOM, (vcomNomHwVal & CM_DAC_NOM_VAL));
    unsigned int vcomRefHwVal(round(fabs(0.65)/CM_DAC_REF_VAL_LSB));
    reg.write(CM_DAC_REF, (vcomRefHwVal & CM_DAC_REF_VAL));
  }
}

// Adds IP defined registers to test set.
void HSI2xBoard::addTestRegisters(Core::TestSupport::RegisterSet &regSet, const std::string &modName) const
{
}

void HSI2xBoard::addTestHydrants(Core::TestSupport::HydrantSet &hydSet, const std::string &modName) const
{
}

//----------------------------------------------------------------------------
// PmuModule instrument
PmuModule::PmuModule(Core::InstrumentInfo &iInfo, Core::I2C_Bus &i2c) :
  InstrumentModule(iInfo, "PmuModule"),
  _eep(iInfo, "PmuModule", i2c, 0, 8192, 32, Core::I2C_Bus::S100k), // Bus is shared with H3module so go slow.
  _idEp(new Core::EepromSection(_eep, "PmuId", IdStart, IdSize))
{ 
  _idEp.registerId(_modId);

  iInfo.getInstr().registerEeprom
    (*new Core::EepromSection(_eep, "PmuMod-Scratch", ScratchStart, ScratchSize));
  iInfo.getInstr().registerEeprom
    (*new Core::EepromSection(_eep, "PmuMod-Spare", SpareStart, _eep.getSize()-SpareStart));
}

PmuModule::~PmuModule()
{
}

bool PmuModule::isAlive(Core::HWContext &hwc, std::ostream *) const
{
  return _eep.isAvailable(hwc);
}

void PmuModule::setExistence(bool doesExist)
{
  if (_state == Instanciated)
    _state = doesExist ? Configured : NonExistent;
}

Core::Eeprom *PmuModule::findEeprom(const std::string &name, std::string *nameList)
{
  Cosmos::Token tok(name.c_str());
  if (tok == "Id") return &_eep;
  if (nameList && name.empty()) *nameList = "Id";
  return 0; 
}

void PmuModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do not redo if not existent first time.
  if (_eep.isAvailable(hwc)) {
    _state = IsAlive;
    if (_idEp.updateInstrId(hwc)) return;
  }
  _state = ConfigError; // No Clock Module / ID, is an error for a valid THCTL.
}

//----------------------------------------------------------------------------
// HSI2x instrument
HSI2xInstrument::HSI2xInstrument(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci):
  _pmuExists(true),
  _sv3dExists(true),
  Instrument(id),
  _myBus(_instrInfo, pci),
  _hsi2xBoard(
    _instrInfo,
    UTL_HELIOS2_BOARD,
    _myBus.getRegisterBus("Seg1"),
    _myBus.allocateSpiPort(1),
    _myBus.getJTagPort("JTag1_1"),
    _myBus.getJTagPort("JTag4_0")),
  _pmuMod(_instrInfo, _myBus.getI2cBus("CpiB1")),
  _sv3d(_instrInfo, *this, _myBus.getJTagPort("JTag2_0"))
{
  registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
  registerModule(_hsi2xBoard);
  registerModule(_pmuMod);
  registerModule(_sv3d);
    
  Core::Eeprom &eep(_myBus.allocateIdSection(Phoenix::CpiIdEep::FlyoverId));
  registerEeprom(*new Core::EepromSection(eep, "SV3_CALINFO", 0, eep.getSize()));

  // Setup our SegBus segments.
  // The register table provide simulation support and named register debug / display support.
  _myBus.mergeSegRegTbl(1, hs2Regs());

  // *** Disabling bus when not used eliminates Status error due to no connection status.
  static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);
  static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg3").wrappedBus()).setSegBusActive(false);
  static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg4").wrappedBus()).setSegBusActive(false);

  // Establish the Instrument Event capabilities.
  PHX_HSI2x::HSIEvent::registerToLink(_myBus.getEventLink());
  //hsi2xEvents.registerToLink(_myBus.getEventLink());

  _myBus.finalizeConstruction // Includes definition of the CPIq JTag device.
    (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIq", 1, _myBus.getJTagDevControl()));
  _hsi2xBoard.finalizeConstruction();
}

HSI2xInstrument::~HSI2xInstrument()
{
}

void HSI2xInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  _myBus.getThreadableRsrcTable(tTbl);
}

void HSI2xInstrument::identifyUnisonIDrivers()
{
}

void HSI2xInstrument::instantiateDrivers()
{
  _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

  // directly load associated PhysicalDrivers.
  std::string const &testerType("PHX");
  std::string const &installDir(getInstallDir());
  CommonSys::PluginFinder::loadIDriver(testerType, "hsi2x", installDir);
  CommonSys::PluginFinder::loadIDriver(testerType, "hsi2x_ppmu", installDir);
}

const std::string &HSI2xInstrument::getInstallDir() const
{
  return hsi2xFac.findInstallDir();
}

const std::string &HSI2xInstrument::getFactoryName() const
{
  return hsi2xFac.name();
}

//-----------------------------------------------------------------------------
int HSI2xInstrument::getResourceSpaceSize() const
{
  // Total 160 resource.
  //  128 for user pogo pins wired to Segbus1 (provides relay control and ppmuPP access on HSI2x) basically not used on HSI1x.
  //    == 0-31 TXp, 32-63 RXp, 64-95 TXn, 96-127 RXn
  //   16 == SV3BusA 
  //   16 == SV3BusB
  return MAX_DUTCHANNELS_PER_BOARD + MAX_SERDES_LANES_PER_BOARD;
}

void HSI2xInstrument::hwProbe(Core::HWContext &hwc)
{
  _pmuExists = true; // Default to full board config.
  _sv3dExists = true;
  std::string const &partNumber(getInstrInfo().getId().partNum());
  if (hwc.isSimMode() && (partNumber.size() == 8)) {
    unsigned short const variation(atoi(getInstrInfo().getId().variationId().c_str()));
    _sv3dExists = ((variation & 1) == 0);  // bit 1 used to turn off the sv3d module
    _pmuExists  = ((variation & 2) == 0);  // bit 2 used to turn off the pmu module
  }
  else {
    Core::JTagPort &sv3Port(_myBus.getJTagPort("JTag2_0"));
    _sv3dExists = (sv3Port.master().scanVisible(hwc, sv3Port)).numDevs > 0; // No device (0 size), sv3d does not exist.
    _pmuExists = _pmuMod.isAlive(hwc); // For PMU module see if I2c Id-Eeprom is visible.
  }
  _sv3d.setExistence(_sv3dExists, _hsi2xBoard.getRawA(), _hsi2xBoard.getRawB());
  _pmuMod.setExistence(_pmuExists);

  _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

  // Allocate all channel resources's as they all exist when the HSI2x instrument exists.
  // Establish BusMasks for SV3 Bus's and Seg1.  Seg1= 0..127 resources, sv3A= 128..143, sv3B= 144..159
  Cosmos::BitMask seg1Msk, sv3MskA, sv3MskB;

  int jdx(getBaseRsrc());
  for (int idx(MAX_DUTCHANNELS_PER_BOARD);    --idx >= 0; ++jdx) seg1Msk += jdx;
  for (int idx(MAX_SERDES_LANES_PER_BOARD/2); --idx >= 0; ++jdx) sv3MskA += jdx;
  for (int idx(MAX_SERDES_LANES_PER_BOARD/2); --idx >= 0; ++jdx) sv3MskB += jdx;

  // Let the bus and base-class know the what resources we need.
  _myBus.initBus(0, Cosmos::BitMask::emptyMask());
  _myBus.initBus(1, seg1Msk);
  _myBus.initBus(2, Cosmos::BitMask::emptyMask());
  _myBus.initBus(3, Cosmos::BitMask::emptyMask());
  _myBus.initBus(4, Cosmos::BitMask::emptyMask());

  _hsi2xBoard.getRawA().setupBusInfo(sv3MskA); // Establish the Sv3BusA/B rsrcMask
  _hsi2xBoard.getRawB().setupBusInfo(sv3MskB);

  // Create specialized ResourceItems for digital pins
  int slot = getSlotId();

  // Rsrcs: 0-127, TX_P= 0-31, RX_P= 32-63, TX_N= 64-95, RX_N=96-127
  // add all the TX P pins
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    int rsrcIdx = idx + getBaseRsrc();
    LTXC::Core::AttributeMap atMap;
    atMap["pinIsPrimary"].insert("true"); 
    atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx+1, slot, UTL_PHX_CHDESIG_TX, "N"));
    _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
  }

  // add all the TX N pins
  int nRcsOffset = 64;
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    int rsrcIdx = nRcsOffset + idx + getBaseRsrc();
    LTXC::Core::AttributeMap atMap;
    atMap["pinIsPrimary"].insert("false"); 
    atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx+1, slot, UTL_PHX_CHDESIG_TX, "P"));
    _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
  }

  // add all the RX P pins
  nRcsOffset = 32;
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    int rsrcIdx = nRcsOffset + idx + getBaseRsrc();
    LTXC::Core::AttributeMap atMap;
    atMap["pinIsPrimary"].insert("true"); 
    atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx+1, slot, UTL_PHX_CHDESIG_RX, "N"));
    _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
  }

  // add all the RX N pins
  nRcsOffset = 96;
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    int rsrcIdx = nRcsOffset + idx + getBaseRsrc();
    LTXC::Core::AttributeMap atMap;
    atMap["pinIsPrimary"].insert("false"); 
    atMap["partnerPin"].insert(PHXResourceHelper::getSlotChannelSyntax(idx+1, slot, UTL_PHX_CHDESIG_RX, "P"));
    _instrRsrcs.push_back(new Core::ResourceItem(rsrcIdx, _instrInfo, _myBus.getAssignedRegBus(rsrcIdx), atMap));
  }

  registerRsrcList(seg1Msk | sv3MskA | sv3MskB); // Register all 160 resources.

  _state = Instanciated;
}

// Called after Resource Manager setup to create the special Resource Groups for the instrument.
void HSI2xInstrument::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk, txMsk, rxMsk, pMsk, nMsk, aMsk, bMsk;

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  std::string slotName = "Slot";
  slotName += boost::lexical_cast<std::string>(getSlotId());
  std::string txBase = slotName + ".TX_";
  std::string rxBase = slotName + ".RX_";
  std::string laneBase = slotName + ".Lane_";
  // Rsrcs: 0-127, TX_P= 0-31, RX_P= 32-63, TX_N= 64-95, RX_N=96-127
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    tMsk = 0; tMsk += idx + getBaseRsrc(); // First name is the User AdapterBoard channel ID.
    txMsk += tMsk; // add to tx channel list
    pMsk += tMsk; // Add to positive Mask.
    rMgr.createResourceGroup(txBase+boost::lexical_cast<std::string>(idx+1)+"_P", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_P position
    pMsk += tMsk; // Add to positive Mask.
    rxMsk += tMsk; // add to rx channel list
    rMgr.createResourceGroup(rxBase+boost::lexical_cast<std::string>(idx+1)+"_P", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to TX_N position
    txMsk += tMsk; // add to tx channel list
    nMsk += tMsk;
    rMgr.createResourceGroup(txBase+boost::lexical_cast<std::string>(idx+1)+"_N", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_N position
    nMsk += tMsk;
    rxMsk += tMsk; // add to rx channel list
    rMgr.createResourceGroup(rxBase+boost::lexical_cast<std::string>(idx+1)+"_N", tMsk);
  }
  if (_pmuExists) {
    tMsk = Cosmos::BitMask("0,64,1,65,2,66,3,67,4,68,5,69"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc0", tMsk);
    tMsk = Cosmos::BitMask("6,70,7,71,8,72,9,73,10,74,11,75"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc1", tMsk);
    tMsk = Cosmos::BitMask("12,76,13,77,14,78,15,79,16,80,17,81"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc2", tMsk);
    tMsk = Cosmos::BitMask("18,82,19,83,20,84,21,85,22,86,23,87"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc3", tMsk);
    tMsk = Cosmos::BitMask("24,88,25,89,26,90,27,91,28,92,29,93"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc4", tMsk);
    tMsk = Cosmos::BitMask("30,94,31,95"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc5", tMsk);
    tMsk = Cosmos::BitMask("32,96,33,97,34,98,37,101,38,102,39,103"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc6", tMsk);
    tMsk = Cosmos::BitMask("40,104,41,105,42,106,43,107,45,109,46,110"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc7", tMsk);
    tMsk = Cosmos::BitMask("48,112,49,113,51,115,52,116,54,118,55,119"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc8", tMsk);
    tMsk = Cosmos::BitMask("56,120,57,121,58,122,59,123,60,124,62,126"); tMsk.shift(getBaseRsrc()); // Group1
    rMgr.growResourceGroup("HSI2x_Adc9", tMsk);
  }

  int sv3Base(getBaseRsrc()+MAX_DUTCHANNELS_PER_BOARD);
  // SV3BUSA= Lane1-16, SV3BUSB= Lane17-32
  for (int idx(0); idx < MAX_SERDES_LANES_PER_BOARD; ++idx) { // Process user resources.
    tMsk = 0; tMsk += idx + sv3Base; 
    rMgr.createResourceGroup(laneBase+boost::lexical_cast<std::string>(idx+1), tMsk); 
    if (idx < MAX_SERDES_LANES_PER_BOARD/2) aMsk += tMsk; // add to ABus 
    else                                    bMsk += tMsk; // add to ABus 
  }
  rMgr.createResourceGroup(slotName+"_SV3BusA", aMsk); 
  rMgr.createResourceGroup(slotName+"_SV3BusB", bMsk); 

  tMsk  = txMsk;
  tMsk |= rxMsk;
  if (_sv3dExists) {
    rMgr.growResourceGroup(Helios::UTL_INSTR_NAME_HSI_COMMON, tMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_RX, rxMsk);
    rMgr.growResourceGroup("HSI2x_TXP", txMsk & pMsk); // Make a Group of all HSI2x TXP channels.
    rMgr.growResourceGroup("HSI2x_RXP", rxMsk & pMsk); // Make a Group of all HSI2x RXP channels.
    rMgr.growResourceGroup("HSI2x_TXN", txMsk & nMsk); 
    rMgr.growResourceGroup("HSI2x_RXN", rxMsk & nMsk);     
    rMgr.growResourceGroup("UTL_MoonAlign_Needed", txMsk & pMsk);
    rMgr.growResourceGroup("UTL_PATBURST_CAPABLE", txMsk & pMsk);

  }

  rMgr.growResourceGroup(Helios::UTL_INSTR_NAME_HSI2x, tMsk);
  if (_sv3dExists && _pmuExists) { // both SV3D and PMU modules exist
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_RX, rxMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_RX, rxMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PMU_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PMU_RX, rxMsk);

  } else if (_sv3dExists) { // only SV3D module exist
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PGEN_RX, rxMsk);
  } else if (_pmuExists) { // only PMU module exist
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PMU_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_PMU_RX, rxMsk);
  } else { // only main board exist (no module exist)
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_MBD_TX, txMsk);
    rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI2x_MBD_RX, rxMsk);
  }

  if (_sv3dExists) {
    tMsk  = aMsk;
    tMsk |= bMsk;
    rMgr.growResourceGroup("Helios_SV3D", tMsk); 

    // 
    // Define Tx groups: used for Jitter and Fine timing control, based on SV3D lane resource
    tMsk = Cosmos::BitMask("0-3,16-18,20"); tMsk.shift(sv3Base); // Group1
    rMgr.growResourceGroup("HSI_TxGrp1", tMsk);
    tMsk = Cosmos::BitMask("4-7,19,21-23"); tMsk.shift(sv3Base); // Group2
    rMgr.growResourceGroup("HSI_TxGrp2", tMsk);
    tMsk = Cosmos::BitMask("8,9,12,13,24,25,28,29"); tMsk.shift(sv3Base); // Group3
    rMgr.growResourceGroup("HSI_TxGrp3", tMsk);
    tMsk = Cosmos::BitMask("10,11,14,15,26,27,30,31"); tMsk.shift(sv3Base); // Group4
    rMgr.growResourceGroup("HSI_TxGrp4", tMsk);

    // Define FanOut groups, used for User TxPattern, based on SV3D lane resource
    tMsk = Cosmos::BitMask("0,4"); tMsk.shift(sv3Base); // Group1
    rMgr.growResourceGroup("FanOutModeX2Stream1", tMsk); 
    tMsk = Cosmos::BitMask("1,5"); tMsk.shift(sv3Base); // Group2
    rMgr.growResourceGroup("FanOutModeX2Stream2", tMsk); 
    tMsk = Cosmos::BitMask("2,6"); tMsk.shift(sv3Base); // Group3
    rMgr.growResourceGroup("FanOutModeX2Stream3", tMsk); 
    tMsk = Cosmos::BitMask("3,7"); tMsk.shift(sv3Base); // Group4
    rMgr.growResourceGroup("FanOutModeX2Stream4", tMsk); 
    tMsk = Cosmos::BitMask("8,10"); tMsk.shift(sv3Base); // Group5
    rMgr.growResourceGroup("FanOutModeX2Stream5", tMsk); 
    tMsk = Cosmos::BitMask("9,11"); tMsk.shift(sv3Base); // Group6
    rMgr.growResourceGroup("FanOutModeX2Stream6", tMsk); 
    tMsk = Cosmos::BitMask("12,14"); tMsk.shift(sv3Base); // Group7
    rMgr.growResourceGroup("FanOutModeX2Stream7", tMsk); 
    tMsk = Cosmos::BitMask("13,15"); tMsk.shift(sv3Base); // Group8
    rMgr.growResourceGroup("FanOutModeX2Stream8", tMsk); 
    tMsk = Cosmos::BitMask("16,19"); tMsk.shift(sv3Base); // Group9
    rMgr.growResourceGroup("FanOutModeX2Stream9", tMsk); 
    tMsk = Cosmos::BitMask("17,21"); tMsk.shift(sv3Base); // Group10
    rMgr.growResourceGroup("FanOutModeX2Stream10", tMsk); 
    tMsk = Cosmos::BitMask("18,22"); tMsk.shift(sv3Base); // Group11
    rMgr.growResourceGroup("FanOutModeX2Stream11", tMsk); 
    tMsk = Cosmos::BitMask("20,23"); tMsk.shift(sv3Base); // Group12
    rMgr.growResourceGroup("FanOutModeX2Stream12", tMsk); 
    tMsk = Cosmos::BitMask("24,26"); tMsk.shift(sv3Base); // Group13
    rMgr.growResourceGroup("FanOutModeX2Stream13", tMsk); 
    tMsk = Cosmos::BitMask("25,27"); tMsk.shift(sv3Base); // Group14
    rMgr.growResourceGroup("FanOutModeX2Stream14", tMsk); 
    tMsk = Cosmos::BitMask("28,30"); tMsk.shift(sv3Base); // Group15
    rMgr.growResourceGroup("FanOutModeX2Stream15", tMsk); 
    tMsk = Cosmos::BitMask("29,31"); tMsk.shift(sv3Base); // Group16
    rMgr.growResourceGroup("FanOutModeX2Stream16", tMsk); 

    tMsk = Cosmos::BitMask("0,4,8,10"); tMsk.shift(sv3Base); // Group1
    rMgr.growResourceGroup("FanOutModeX4Stream1", tMsk); 
    tMsk = Cosmos::BitMask("1,5,9,11"); tMsk.shift(sv3Base); // Group2
    rMgr.growResourceGroup("FanOutModeX4Stream2", tMsk); 
    tMsk = Cosmos::BitMask("2,6,12,14"); tMsk.shift(sv3Base); // Group3
    rMgr.growResourceGroup("FanOutModeX4Stream3", tMsk); 
    tMsk = Cosmos::BitMask("3,7,13,15"); tMsk.shift(sv3Base); // Group4
    rMgr.growResourceGroup("FanOutModeX4Stream4", tMsk); 
    tMsk = Cosmos::BitMask("16,19,24,26"); tMsk.shift(sv3Base); // Group5
    rMgr.growResourceGroup("FanOutModeX4Stream5", tMsk); 
    tMsk = Cosmos::BitMask("17,21,25,27"); tMsk.shift(sv3Base); // Group6
    rMgr.growResourceGroup("FanOutModeX4Stream6", tMsk); 
    tMsk = Cosmos::BitMask("18,22,28,30"); tMsk.shift(sv3Base); // Group7
    rMgr.growResourceGroup("FanOutModeX4Stream7", tMsk); 
    tMsk = Cosmos::BitMask("20,23,29,31"); tMsk.shift(sv3Base); // Group8
    rMgr.growResourceGroup("FanOutModeX4Stream8", tMsk); 

    tMsk = Cosmos::BitMask("0,4,8,10,16,19,24,26"); tMsk.shift(sv3Base); // Group1
    rMgr.growResourceGroup("FanOutModeX8Stream1", tMsk); 
    tMsk = Cosmos::BitMask("1,5,9,11,17,21,25,27"); tMsk.shift(sv3Base); // Group2
    rMgr.growResourceGroup("FanOutModeX8Stream2", tMsk); 
    tMsk = Cosmos::BitMask("2,6,12,14,18,22,28,30"); tMsk.shift(sv3Base); // Group3
    rMgr.growResourceGroup("FanOutModeX8Stream3", tMsk); 
    tMsk = Cosmos::BitMask("3,7,13,15,20,23,29,31"); tMsk.shift(sv3Base); // Group4
    rMgr.growResourceGroup("FanOutModeX8Stream4", tMsk); 
  }

  _hsi2xBoard.setRsrcList(_myBus.getRegisterBus("Seg1").getBaseMask());
  _sv3d.setRsrcList(_hsi2xBoard.getRawA().getBaseMask() + _hsi2xBoard.getRawB().getBaseMask());
}

//-----------------------------------------------------------------------------
bool HSI2xInstrument::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  return _hsi2xBoard.isAlive(hwc, str);
}

void HSI2xInstrument::configInitialize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  // This runs before all instrument modules are initialized to check for FPGAs that need loaded
  Core::Instrument::configInitialize(hwc, cmode);
  
  {
    // Write to EV1RATE0_EN_WE to deliver the MSYNC from the CPIQ to the HS2 FPGA over a  spare segbus connection
    //  Write SBUS_CTL_REFRATE to run the segbus at 100MHz, based on the variable clock
    using namespace PHX_HSI2x;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));
    reg.write(SEG0::CPIN::EV1RATE0, SEG0::CPIN::EV1RATE0_EN_WE | SEG0::CPIN::EV1RATE0_EN | SEG0::CPIN::EV1RATE0_MSYNC_WE | SEG0::CPIN::EV1RATE0_MSYNC);
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
    reg.write(SEG1::CPIN::SBUS_CTL, SEG1::CPIN::SBUS_CTL_REFRATE_WE | SEG1::CPIN::SBUS_CTL_REFRATE);
  }

  // Power-down MEMs
  /*
  1. Program swing to min (20mV)
  2. Disconnect PMUs (PE_CH_PMU_CTL/CON_PMU_FS)
  3. set Vcm to nom (CM_DAC_NOM --> CM_DAC_REF)
  4. Disconnect all MEMs (DUT_CONNECT/DUT_SAFE,VCOM_MODE,PMU_CON,DRV_CON)
  5. clear UPD_INV (write 1 to DUT_CONNECT/UPD_INV)
  6. pwr down MEMs (SE_RLY_PWR)
  7. config FPGAs << is this step done somewhere else?
  */

  // Check to see if Helios FPGA is alive before trying to talk.
  if (!isAlive(hwc))
    return;
 
  // 1. Program swing to min (20mV)
  //    This step is done in SV3DModule::configInitialize() to avoid AckError

  if (_pmuExists) {
    Core::Register &reg(hwc.getRegister());
    std::string  thisRegSegName("Seg1");

    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
      if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
        continue;
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      reg.setResource(hwc.getResource());

      using namespace PHX_HSI2x::SEG1::HS2;
      // 2. Disconnect PMUs (PE_CH_PMU_CTL/CON_PMU_FS)
      reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_CON_PMU_FS_WE | 0);

      // 3. Set Vcom to 650mV (override FW default of 675mV)
      unsigned int vcomNomHwVal(round(fabs(0.65)/CM_DAC_NOM_VAL_LSB));
      reg.write(CM_DAC_NOM, (vcomNomHwVal & CM_DAC_NOM_VAL));
      unsigned int vcomRefHwVal(round(fabs(0.65)/CM_DAC_REF_VAL_LSB));
      reg.write(CM_DAC_REF, (vcomRefHwVal & CM_DAC_REF_VAL));

      // 4. Disconnect all MEMs (DUT_CONNECT/DUT_SAFE,VCOM_MODE,PMU_CON,DRV_CON)
      reg.write(DUT_CONNECT, DUT_CONNECT_DUT_SAFE_WE|DUT_CONNECT_VCOM_MODE_WE|DUT_CONNECT_PMU_CON_WE|DUT_CONNECT_DRV_CON_WE);
      // 5. clear UPD_INV (write 1 to DUT_CONNECT/UPD_INV)
      reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);
      // 6. pwr down MEMs (SE_RLY_PWR)
      reg.write(SE_RLY_PWR, SE_RLY_PWR_RX_DIS | SE_RLY_PWR_TX_DIS);
      // need to wait 10 usec after power down MEMs
      // Since there are many activities after this before MEMs will be powered up, no need to wait here
    }
  }
}

void HSI2xInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  // This runs after all instrument module FPGAs are loaded and the module finalization has been called.
  if (!_myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);

  if (!isConfigured()) return;

  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc); 

  // All our FPGA's are setup, start the statusMirror/Poller.
  Cosmos::BitMask pollerSegments;
  if (_hsi2xBoard.isConfigured()) pollerSegments += 1;
  _myBus.initializeMirror(hwc, pollerSegments);

  // Power-up MEMs
  /*
  1. Program swing to min (20mV)
  2. Disconnect PMUs (PE_CH_PMU_CTL/CON_PMU_FS)
  3. set Vcm to nom (CM_DAC_NOM --> CM_DAC_REF)
  4. Disconnect all MEMs (DUT_CONNECT/DUT_SAFE,VCOM_MODE,PMU_CON,DRV_CON)
  5. clear UPD_INV (write 1 to DUT_CONNECT/UPD_INV)
  6. pwr up MEMs (SE_RLY_PWR)
  */
  if (!isAlive(hwc)) return;

  // 1. Program swing to min (20mV)
  if (_sv3dExists)
    _sv3d.writeABreg(hwc, HELIOS::SV3D::TX_VSWING, (int) (UTL_HELIOS_VSWING_MIN/UTL_HELIOS_LEVEL_RESOLUTION));

  if (_pmuExists) {
    Core::Register &reg(hwc.getRegister());
    std::string  thisRegSegName("Seg1");
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
      std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
      if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
        continue;
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      reg.setResource(hwc.getResource());
      using namespace PHX_HSI2x::SEG1::HS2;

      // 2. Disconnect PMUs (PE_CH_PMU_CTL/CON_PMU_FS)
      reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_CON_PMU_FS_WE | 0);
      // 3. Set Vcom to 650mV (override FW default of 675mV)
      unsigned int vcomNomHwVal(round(fabs(0.65)/CM_DAC_NOM_VAL_LSB));
      reg.write(CM_DAC_NOM, (vcomNomHwVal & CM_DAC_NOM_VAL));
      unsigned int vcomRefHwVal(round(fabs(0.65)/CM_DAC_REF_VAL_LSB));
      reg.write(CM_DAC_REF, (vcomRefHwVal & CM_DAC_REF_VAL));
      // 4. Disconnect all MEMs (DUT_CONNECT/DUT_SAFE,VCOM_MODE,PMU_CON,DRV_CON)
      reg.write(DUT_CONNECT, DUT_CONNECT_DUT_SAFE_WE|DUT_CONNECT_VCOM_MODE_WE|DUT_CONNECT_PMU_CON_WE|DUT_CONNECT_DRV_CON_WE);
      // 5. clear UPD_INV (write 1 to DUT_CONNECT/UPD_INV)
      reg.write(DUT_CONNECT, DUT_CONNECT_UPD_INV);
      // 6. pwr up MEMs (SE_RLY_PWR)
      reg.write(SE_RLY_PWR, 0);
      // need to wait 650 usec after power up
      // Since there are many activities after this before MEMs will be used, no need to wait here
    }
  }

  // Set Pwr Sequencer IC RTC
  {
    const double ADM1266_RTC_LSB = 1.0/(32768*2);
    const unsigned char ADM1266_RTC_REG = 0xDF;
    const int NUM_PWR_SEQ_IC = 2;
    const unsigned char addrPwrSeq[2] = {0x80, 0x81};

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getRegisterBus("Seg0"));

    for (int icIdx = 0; icIdx < NUM_PWR_SEQ_IC; icIdx++) {
      unsigned char wcmd[2] = {addrPwrSeq[icIdx], ADM1266_RTC_REG};
      unsigned char time2Byte[7] = {0x6, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}; //data to write
    
      Core::I2C_Bus &i2c = getInstrInfo().getInstr().getBus().getI2cBus("CpiB2");
            
      Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
      i2c.init(hwc,Core::I2C_Bus::S400k);  // Select port and set scan speed.
    
      time_t t = std::time(0); // get unix time
      unsigned long long int unixTime = t; //save unix time as int
      unsigned long long int unixTimeRTC = unixTime/ADM1266_RTC_LSB; //convert to RTC lsb

      for (int _i = 1; _i < 7; _i++) {
        time2Byte[_i] = (unixTimeRTC >> 8*(_i-1)) & 0xFF;
      }

      //write unix time
      i2c.blockWrite(hwc, wcmd, 2, &time2Byte[0], 7);

      hwc.usDelay().wait(reg.getTag(500).get());

      i2c.disable(hwc);   // Done, disable access.
    }
  }
  
  {    
    using namespace PHX_HSI2x;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
    
    reg.read(SEG1::CPIN::SBUS_CTL);    
    reg.write(SEG1::CPIN::EVRATE0, SEG1::CPIN::EVRATE0_EN_WE | SEG1::CPIN::EVRATE0_EN | SEG1::CPIN::EVRATE0_MSYNC_WE | SEG1::CPIN::EVRATE0_MSYNC);
    
  }
  
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HSI2xInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(_sv3d.checkAndClearStatus(estat));
  // Nothing on Helios FPGA to trigger an error.
  return err;
}

void HSI2xInstrument::selfReset(Core::HWContext &hwc)
{
}

// Adds IP defined registers to test set.
void HSI2xInstrument::addTestRegisters(Core::TestSupport::RegisterSet &regSet, const std::string &modName) const
{
  _hsi2xBoard.addTestRegisters(regSet, modName);
}

void HSI2xInstrument::addTestHydrants(Core::TestSupport::HydrantSet &hydSet, const std::string &modName) const
{
  _hsi2xBoard.addTestHydrants(hydSet, modName);
}

void HSI2xInstrument::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // must do serial initialization for each module / segBus section.
  Instrument::initSerial(hwc);
  // Calls selfInit in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

void HSI2xInstrument::selfInit(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  bool validCal = true;

  if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
    HSI2xCalData *calData(0);

    if(!useCalfile()){
      try { // catch the exception in case of bad calData reference and output the error message
        calData = &HSI2xCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL, true, false, true);
      }
      catch (Cosmos::BaseException &exc) {
        calData = 0;
        std::cout<<std::endl
          <<"**** Warning: Error referencing calData."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    } else {
      try { // catch the exception in case of bad calData reference and output the error message
        calData = &HSI2xCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL, true, true); //will fill cal struct with contents from xml
      }
      catch (Cosmos::BaseException &exc) {
        calData = 0;
        std::cout<<std::endl
          <<"**** Warning: Error referencing calData."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();

      if (calData)
        validCal &= calData->isValid();

      if (!validCal){
        try { // catch the exception in case of bad calData reference and output the error message
          calData = &HSI2xCalData::reference(getInstrInfo(), Core::InstrCal::FIELD_CAL, false, false, true); //will fill cal struct with contents from eeprom
        }
        catch (Cosmos::BaseException &exc) {
          calData = 0;
          std::cout<<std::endl
            <<"**** Warning: Error referencing calData."<<std::endl
            <<" Instrument="<<getInstrInfo().getName()
            <<" Slot="<<getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
        }
        Cosmos::BaseException::clearException();

        if (calData)
          calData->save(); // overwrite old xml and fill with cal from eeprom

        try { // catch the exception in case of bad calData reference and output the error message
          calData = &HSI2xCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL, true, true);
        }
        catch (Cosmos::BaseException &exc) {
          calData = 0;
          std::cout<<std::endl
            <<"**** Warning: Error referencing calData."<<std::endl
            <<" Instrument="<<getInstrInfo().getName()
            <<" Slot="<<getInstrInfo().getSlotId()
            <<", error:"<<exc.getErrorData().getDetail()
            <<std::endl;
        }
        Cosmos::BaseException::clearException();
      }
    }
    if (calData) {
      try { // catch the exception in case of bad calData from EPROM or file and output the error message
        calData->writeDataToHw(hwc);
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Error writing calData to hardware."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
  }
  using namespace LTXC::PHX_HSI2x::SEG1::HS2;
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_myBus.getRegisterBus("Seg1"));
  unsigned const HSI_PRE_MOON_LATENCY = 14;
  reg.write(PAT_START_PM, HSI_PRE_MOON_LATENCY);
  reg.write(PAT_START_INST_T0, 0x10100);       // HELP: Calibration needs to define this value
  reg.write(MOON_REF50_CNT, MOON_REF50_CNT_CVAL_WE | ((1000 / 2) - 1) << MOON_REF50_CNT_CVAL_OFFSET);  // default Moon period to 1us
  reg.write(PAT_START_CSR, PAT_START_CSR_MOON_WE | PAT_START_CSR_MOON); // enable moon alignment
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HSI2xInstrument::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // Instrument::resetSerial(hwc) calls selfReset in order of:
  // instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
  Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HSI2xInstrument::fastReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // With serial Initialization required, leave fast Reset to the IDrivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
bool HSI2xInstrument::dutSafe (Core::HWContext &hwc)
{
  if (!isConfigured()) return false;

  // With serial Initialization required, leave fast Reset to the IDrivers.
  return true;
}

