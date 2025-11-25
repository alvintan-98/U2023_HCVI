/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HSI1xInstrument.h" // 1st include to assure can compile standalone.
#include "HeliosGlobals.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_HSI1X.h"
#undef INSTALL_REGTABLE

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using LTXC::Phoenix::CpiRegBus;
using Helios::HSI1xInstrument;

namespace {
  Tailor::TailorFactory<HSI1xInstrument> hsi1xFac("LTXC_PHX_HSI1x");

  const XDB::RegisterTable &heliosRegs() {
    static XDB::RegisterTable *instance = new XDB::RegisterTable("HELIOS_Seg1", PHX_HSI1X::SEG1::HELIOS::installRegTable);
    return *instance;
  }
}

//----------------------------------------------------------------------------
// HSI1x instrument
HSI1xInstrument::HSI1xInstrument(const Core::InstrumentId &id, Tailor::TailorHwInterface &hwif):
  TailorInstrModule(id, hwif),
  _heliosFpga(getInstrInfo(), UTL_HSI1x_FPGA_NAME),
  _regBus(hwif.getRegisterBus()),
  _rawA(getInstrInfo(), _regBus, hwif.getSpiBus(0), true),
  _rawB(getInstrInfo(), _regBus, hwif.getSpiBus(0), false),
  _sv3d(getInstrInfo(), *this, hwif.getJTagPort(1))
{
  registerFpga(_heliosFpga);
  registerModule(_sv3d);

  _heliosFpga.setJTagDevice(*new Core::JTagDevice(hwif.getJTagPort(0), _heliosFpga.getName(), 
                                                  1, Core::JTagDevice::getControl("XC6S")));
    
  Phoenix::CpiRegBus &cpiBus(static_cast<Phoenix::CpiRegBus&>(_regBus.wrappedBus()));
  cpiBus.mergeRegTable(heliosRegs());
  using namespace PHX_HSI1X::SEG1::HELIOS;
  cpiBus.registerStatusItem("SV3D_BUSY", Core::HwStatus::Busy, 
                            STATUS, STATUS_SV_CSR_SV_BSY, 0, true);
  Core::HwStatus::ItemPtr svBusyA(cpiBus.registerStatusItem("BUSA_BUSY", Core::HwStatus::Busy, 
                                                            STATUS, STATUS_SV_CSR_DB_RDYA, 0, false));
  Core::HwStatus::ItemPtr svBusyB(cpiBus.registerStatusItem("BUSB_BUSY", Core::HwStatus::Busy, 
                                                            STATUS, STATUS_SV_CSR_DB_RDYB, 0, false));
  _rawA.finalizeConstruction(svBusyA);
  _rawB.finalizeConstruction(svBusyB);

  Core::Eeprom &eep(getSpareEepromSpace());
  registerEeprom(*new Core::EepromSection(eep, "SV3_CALINFO", 0, eep.getSize()));
}

HSI1xInstrument::~HSI1xInstrument()
{
}

void HSI1xInstrument::finalizeConstruction()
{
  _sv3d.setExistence(true, _rawA, _rawB);
}

void HSI1xInstrument::identifyUnisonIDrivers()
{
}

void HSI1xInstrument::instantiateDrivers()
{
  CommonSys::PluginFinder::loadIDriver("PHX", "hsi1x", getInstallDir());
}

const std::string &HSI1xInstrument::getInstallDir() const
{
  return hsi1xFac.findInstallDir();
}

const std::string &HSI1xInstrument::getFactoryName() const
{
  return hsi1xFac.name();
}

//-----------------------------------------------------------------------------
int HSI1xInstrument::getResourceSpaceSize() const
{
  // Total 160 resource.
  //  128 for user pogo pins wired to Segbus1 (provides relay control and ppmuPP access on HSI2x) basically not used on HSI1x.
  //    == 0-31 TXp, 32-63 RXp, 64-95 TXn, 96-127 RXn
  //   16 == SV3BusA 
  //   16 == SV3BusB
  return MAX_DUTCHANNELS_PER_BOARD + MAX_SERDES_LANES_PER_BOARD;
}

void HSI1xInstrument::initBus(const Cosmos::BitMask &baseMsk)
{
  // Runs in hwProbe, before ResourceManager setup.
  // Establish BusMasks for SV3 Bus's.   Tailor base class will assign the 128 resources to seg1.
  Cosmos::BitMask sv3MskA, sv3MskB;
  int jdx(baseMsk.first() + MAX_DUTCHANNELS_PER_BOARD);
  for (int idx(MAX_SERDES_LANES_PER_BOARD/2); --idx >= 0; ++jdx) sv3MskA += jdx;
  for (int idx(MAX_SERDES_LANES_PER_BOARD/2); --idx >= 0; ++jdx) sv3MskB += jdx;

  // Assure baseMask (getResourceSpaceSize) fully contains our needed resources.
  sv3MskA &= baseMsk;
  sv3MskB &= baseMsk;

  _rawA.setupBusInfo(sv3MskA); // Establish the Sv3BusA/B rsrcMask
  _rawB.setupBusInfo(sv3MskB);
}

//-----------------------------------------------------------------------------
// Called after Resource Manager setup to create the special Resource Groups for the instrument.
void HSI1xInstrument::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk, txMsk, rxMsk, pMsk, aMsk, bMsk;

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
    rMgr.createResourceGroup(txBase+boost::lexical_cast<std::string>(idx+1)+"_N", tMsk);
    tMsk.shift(MAX_SERDES_LANES_PER_BOARD); // Shift to RX_N position
    rxMsk += tMsk; // add to rx channel list
    rMgr.createResourceGroup(rxBase+boost::lexical_cast<std::string>(idx+1)+"_N", tMsk);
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
  rMgr.growResourceGroup(Helios::UTL_INSTR_NAME_HSI_COMMON, tMsk);
  rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_TX, txMsk);
  rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI_COMMON_RX, rxMsk);
  rMgr.growResourceGroup(Helios::UTL_INSTR_NAME_HSI1x, tMsk);
  rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI1x_TX, txMsk);
  rMgr.growResourceGroup(Helios::UTL_HWTYPE_HSI1x_RX, rxMsk);
  rMgr.growResourceGroup("HSI1x_TXP", txMsk & pMsk); // Make a Group of all HSI1x TXP channels.
  rMgr.growResourceGroup("HSI1x_RXP", rxMsk & pMsk); // Make a Group of all HSI1x RXP channels.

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

  setRsrcList(_regBus.getBaseMask());
  _sv3d.setRsrcList(_rawA.getBaseMask() + _rawB.getBaseMask());
}

//-----------------------------------------------------------------------------
bool HSI1xInstrument::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_HSI1X::SEG1::HELIOS; // Set to Segment1 fpga rev info..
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

void HSI1xInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do no redo other than first time.

  // Issue a reset on our external interface, Not the HW / Instrument itself.
  static_cast<Phoenix::CpiRegBus&>(_regBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    using namespace PHX_HSI1X::SEG1::HELIOS; // Set to Segment1 fpga rev info..
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_regBus);
    unsigned int designRev(reg.read(FPGA_REV));
    unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
    setFpgaDesignRev(_heliosFpga, designRev, pureRev);
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HSI1xInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(_sv3d.checkAndClearStatus(estat));
  // Nothing on Helios FPGA to trigger an error.
  return err;
}

void HSI1xInstrument::selfReset(Core::HWContext &hwc)
{
}

// Adds IP defined registers to test set.
void HSI1xInstrument::addTestRegisters(Core::TestSupport::RegisterSet &regSet, const std::string &modName) const
{
}

void HSI1xInstrument::addTestHydrants(Core::TestSupport::HydrantSet &hydSet, const std::string &modName) const
{
}
