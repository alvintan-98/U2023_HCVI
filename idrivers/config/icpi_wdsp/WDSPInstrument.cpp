/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSP_DIG
#include "WDSPInstrument.h"
#include "WDSPGlobals.h"

// config
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "config/infrastructures/InfrastrucSupport/caldata/No_calCalData.h"
#include "support_lib/rf_config/RFConfigManager.h"

// boost
#include <boost/lexical_cast.hpp>

// registers
#define INSTALL_REGTABLE
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#undef INSTALL_REGTABLE


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace LTXC::WDSP_DIG;


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace LTXC
{
  namespace WDSP_DIG
  {
    Phoenix::ICpi::InstrumentFactory<WDSPInstrument> WDSPDIGIFac(UTL_INSTRUMENT_FAC_WDSP_DIG);
    Phoenix::ICpi::InstrumentFactory<WDSPInstrument> WDSPIFac(UTL_INSTRUMENT_FAC_WDSP);
  }
}

static XDB::RegisterTable &WDSP_DIGSeg1()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("WDSP_DIGSeg1", WDSP_DIG::SEG1::SAIL::installRegTable);

  return *instance;
}

static XDB::RegisterTable &WDSP_DIGSeg2()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("WDSP_DIGSeg2", WDSP_DIG::SEG2::SAIL::installRegTable);

  return *instance;
}

static XDB::RegisterTable &kayakRegs()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("Kayak", WDSP_DIG::SPIBUS::KAYAK::installRegTable);

  return *instance;
}

namespace {
    Phoenix::CpiDcSync_Control2 &getPowerIta(Core::InstrumentTypeInfo &tinfo, const std::string &clkModRev) {
        // Get / Register our PowerIta control unit for our instrument type.
        // We use a type 2 setup (400kHz to 780kHz program range with system default of 500kHz).
        double min= 2000e3,  max = 3000e3,  dflt= 2500e3, nmin = 1000e3, nmax = 1500e3, ndflt = 1250e3;
	if (clkModRev.compare(0, 2, "00", 2) > 0) { // -01 and later clock module use higher frequency
	    nmin = 2000e3;
	    nmax = 3000e3;
	    ndflt = 2500e3;
	}
        static Phoenix::CpiDcSync_Control2 *pwrIta = new Phoenix::CpiDcSync_Control2(tinfo,  Phoenix::CpiDcSync_Control2::phase0, min,  max,  dflt, Phoenix::CpiDcSync_Control2::phase0, nmin, nmax, ndflt); // Compiler will make this thread safe 1-time execution.
        return *pwrIta;
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::WDSPInstrument()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
WDSPInstrument::WDSPInstrument(Core::InstrumentId const& instrument_id, Phoenix::ClaimablePciDevice& pci, const Phoenix::ClaimablePciDevice::PciMap& pci_map) :
    Instrument(instrument_id),
    _pci(_instrInfo, &pci, &pci_map),
    _cpin(_instrInfo, _pci),
    _clkMod(_instrInfo, _cpin.getI2cBus("CpiB1")),
    _seg1(_instrInfo, _cpin.getRegisterBus("Seg1"), Core::RegisterBus::getNullBus()),// For WDSP, use NULL bus for seg1, so it doesn't trigger FPGA reload from flash
    _seg2(_instrInfo, _cpin.getRegisterBus("Seg2"), _cpin.getRegisterBus("Seg1")),
    _spiBus(_cpin.allocateSpiPort(1), _cpin.getRegisterBus("Seg1"), "Kayak", 10, true, kayakRegs()),
    _kayakBus(_spiBus.registerToBusManager()),
    _kayak(_instrInfo, _cpin.allocateSpiPort(2), _cpin.getRegisterBus("Seg1"), _kayakBus)
{
  registerCore(_cpin, _cpin.idEeprom(), _cpin.instrHistory(), _cpin.calDataStore());
  registerModule(_pci);
  registerModule(_clkMod);
  registerModule(_kayak);
  registerModule(_seg1);
  registerModule(_seg2);
  _cpin.mergeSegRegTbl(1, WDSP_DIGSeg1());
  _cpin.mergeSegRegTbl(2, WDSP_DIGSeg2());

  Core::JTagDevice *jtagSec1Ptr(new Core::JTagDevice(_cpin.getJTagPort("JTag2_0"), _seg1.getName(), 1, _seg1.getJTagDevControl()));
  Core::JTagDevice *jtagSec2Ptr(new Core::JTagDevice(_cpin.getJTagPort("JTag2_1"), _seg2.getName(), 1, _seg2.getJTagDevControl()));

  _pci.finalizeConstruction();
  _seg1.finalizeConstruction(jtagSec1Ptr);
  _seg2.finalizeConstruction(jtagSec2Ptr);
  _cpin.registerRegBus(_kayakBus);
  _kayak.finalizeConstruction(_cpin.getJTagPort("JTag1_1"));
  _cpin.setSlotOwner(_kayak); // Kayak owns the access to the SlotId on PAx system.
  _cpin.finalizeConstruction(new Core::JTagDevice(_cpin.getJTagPort("JTag1_0"), "CPIn", 1, _cpin.getJTagDevControl()));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getFactoryName()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string const& WDSPInstrument::getFactoryName() const
{
    return (getId().getFullName());
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getInstallDir()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const std::string& WDSPInstrument::getInstallDir() const
{
  return 
      WDSPDIGIFac.findInstallDir();
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getResourceSpaceSize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
int WDSPInstrument::getResourceSpaceSize() const
{
  int actRsrcs(WDSP_DIG::MAX_RESOURCES_PER_BOARD);
  int adcRsrcs(4);
  int dfaRsrcs(4);
  return actRsrcs+adcRsrcs+dfaRsrcs;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::initialize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::initialize(Core::HWContext& hwc)
{
  if (isConfigured())
    Instrument::initSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::checkAndClearStatus()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool WDSPInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
    return  _pci.checkAndClearStatus(estat) | _cpin.checkAndClearStatus(estat) | _seg1.checkAndClearStatus(estat) | _seg2.checkAndClearStatus(estat) | _kayak.checkAndClearStatus(estat);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::fullReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::fullReset(Core::HWContext& hwc)
{
  if (isConfigured())
    Instrument::resetSerial(hwc);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::fastReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::fastReset(Core::HWContext& hwc)
{
#if 0
  if (_state >= Configured) {
    // Make sure the cal data object has been instantiated before cal expired
    // checking occurs.  This code should usually go in the selfInit() method,
    // but WDSP doesn't have one.
    No_calCalData &caldata(No_calCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    // No hardware cal to load.
  }
#endif
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::instantiateDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::instantiateDrivers()
{
  _cpin.instantiateDrivers(_instrInfo.accessTypeInfo());

  // directly load associated PhysicalDrivers.
  // - both the wdspswg and wdspdig physical driver are contained in the same shared library.
  // - each of those physical drivers supports its own hardware type.
  std::string const testerType("Xseries");
  std::string const &installDir(getInstallDir());
  CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_WDSP_DIG, installDir);
  getPowerIta(_instrInfo.accessTypeInfo(), _clkMod.getVRev()); // Register ITA power driver.
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::identifyUnisonIDrivers()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::identifyUnisonIDrivers()
{
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::getThreadableRsrcTable()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable& tTbl)
{
  _cpin.getThreadableRsrcTable(tTbl);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::createSpecialGroups()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::createSpecialGroups()
{
  int const slot(getSlotId());
  int const base(getBaseRsrc());
  int index(0);
  std::string slotStr(std::to_string(slot));
  Cosmos::BitMask mask, bMskDig;
  Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

  // WDSP_DIG (2 segments), 'nn' is slot number
  // TB FW   pin Rsrc  RF JConnector
  //  0  0   DIG_1_A   WDSPDIGnn_J_DIG_1_A
  //  1  1   DIG_1_B   WDSPDIGnn_J_DIG_1_B
  //  2  2   DIG_2_A   WDSPDIGnn_J_DIG_2_A
  //  3  3   DIG_2_B   WDSPDIGnn_J_DIG_2_B    <-- one segment  = 4 resources

  //  4  0   DIG_3_A   WDSPDIGnn_J_DIG_3_A
  //  5  1   DIG_3_B   WDSPDIGnn_J_DIG_3_B
  //  6  2   DIG_4_A   WDSPDIGnn_J_DIG_4_A
  //  7  3   DIG_4_B   WDSPDIGnn_J_DIG_4_B

  // WDSP (2 segments), 'nn' is slot number
  // TB FW   pin Rsrc  RF JConnector
  //  0  0   DIG_1_A   WDSPnn_J_DIG_1_A
  //  1  1   DIG_1_B   WDSPnn_J_DIG_1_B
  //  2  2   DIG_2_A   WDSPnn_J_DIG_2_A
  //  3  3   DIG_2_B   WDSPnn_J_DIG_2_B    <-- one segment  = 4 resources

  //  4  0   DIG_3_A   WDSPnn_J_DIG_3_A
  //  5  1   DIG_3_B   WDSPnn_J_DIG_3_B
  //  6  2   DIG_4_A   WDSPnn_J_DIG_4_A
  //  7  3   DIG_4_B   WDSPnn_J_DIG_4_B

  unsigned short const numChanRsrc(MAX_RESOURCES_PER_CHANNEL);

  unsigned short const numSegRsrc(MAX_RESOURCES_PER_SEGMENT);

  unsigned short const numSeg(MAX_SEGMENTS_PER_BOARD);

  for (int segIdx(0); segIdx < numSeg; ++segIdx) {
    for (int rdx(0); rdx < numSegRsrc; ++rdx, ++index) {
      mask = 0; 
      mask += index + base;
      bMskDig += mask;
      std::string name(Xseries::XSResourceHelper::getSlotChannelSyntax(1 + index / numChanRsrc, slot, "DIG", (rdx % 2) ? "B" : "A"));
      rsrcMgr.createResourceGroup(name, mask);
      // for usage in RFConnectionMap
      std::string nameJ((getId().getFullName() == UTL_INSTRUMENT_FAC_WDSP) ? UTL_BOARD_NAME_WDSP : UTL_HWTYPE_WDSP_DIG); // BOARD_NAME_WDSP is "WDSP" and UTL_HWTYPE_WDSP_DIG is "WDSPDIG"
      nameJ += slotStr + "_J_" + name.substr(name.find("DIG"));
      rsrcMgr.createResourceGroup(nameJ, mask);
    }
  }
  Xseries::XSResourceHelper::growResourceGroup(UTL_BOARD_NAME_WDSP, bMskDig);
  Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_WDSP_DIG, bMskDig); // Need both if we want to support original WDSP inhouse

  _cpin.assignBusToModule(1, _seg1);
  _cpin.assignBusToModule(2, _seg2);

  // for usage in RFConnectionMap
  rsrcMgr.growResourceGroup("RF_CONTROL_DIG", bMskDig);
  rsrcMgr.growResourceGroup("RF_CONTROLABLE", bMskDig);
  rsrcMgr.growResourceGroup("RF_CONNMAP_DRAGON", bMskDig);

  // Create our rfConfigHelper. It self registers upon instantiation.
  new RFSystem::HwConfigTable::InstrHelper(getInstrInfo(), Cosmos::PooledString("DIG"));

  int count(0);
  for (int segIdx(0); segIdx < numSeg; ++segIdx) {
    for (int rdx(0); rdx < MAX_CHANNELS_PER_SEGMENT; ++rdx, ++index, ++count) {
      mask = 0; 
      mask += index + base;
      bMskDig += mask;
      std::string name(Xseries::XSResourceHelper::getSlotChannelSyntax(1 + count, slot, "DIGADC"));
      rsrcMgr.createResourceGroup(name, mask);
    }
  }
  count = 0;
  for (int segIdx(0); segIdx < numSeg; ++segIdx) {
    for (int rdx(0); rdx < MAX_CHANNELS_PER_SEGMENT; ++rdx, ++index, ++count) {
      mask = 0; 
      mask += index + base;
      bMskDig += mask;
      std::string name(Xseries::XSResourceHelper::getSlotChannelSyntax(1 + count, slot, "DIGDFA"));
      rsrcMgr.createResourceGroup(name, mask);
    }
  }
//  Xseries::XSResourceHelper::growResourceGroup(UTL_HWTYPE_WDSP_DIG, bMskDig);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::hwProbe()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::hwProbe(Core::HWContext& hwc)
{
  _cpin.validateJTag(hwc);
  Cosmos::BitMask seg1, seg2, adc1, adc2, dfa1, dfa2;
  int index(getBaseRsrc());

  // Segment resources
  for (int idx(0); idx < MAX_RESOURCES_PER_SEGMENT; ++idx)
      seg1 += index++; // Resource (Channel DIG 1A,1B,2A,2B) on Seg1
  for (int idx(0); idx < MAX_RESOURCES_PER_SEGMENT; ++idx)
      seg2 += index++; // Resource (Channel DIG 3A,3B,4A,4B) on Seg2
  _cpin.initBus(0, Cosmos::BitMask::emptyMask());
  _cpin.initBus(1, seg1);
  _cpin.initBus(2, seg2);

  // ADC resources
  for (int idx(0); idx < 2; ++idx)
      adc1 += index++; // Resource (Channel DIG 1,2) on Seg1
  for (int idx(0); idx < 2; ++idx)
      adc2 += index++; // Resource (Channel DIG 1,2) on Seg2
  _seg1.getRawADCBus().setupBusInfo(adc1);
  _seg2.getRawADCBus().setupBusInfo(adc2);

  // DFA resources
  for (int idx(0); idx < 2; ++idx)
      dfa1 += index++; // Resource (Channel DIG 1,2) on Seg1
  for (int idx(0); idx < 2; ++idx)
      dfa2 += index++; // Resource (Channel DIG 1,2) on Seg2
  _seg1.getDFABus().setupBusInfo(dfa1);
  _seg2.getDFABus().setupBusInfo(dfa2);

  registerRsrcList(seg1 + seg2 + adc1 + adc2 + dfa1 + dfa2);
  _state = Instanciated;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::configFinalize()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::configFinalize(Core::HWContext& hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!_cpin.isAlive(hwc))
    _state = ConfigError;
  else
    Instrument::configFinalize(hwc, cmode);
  if (isConfigured())
  {
    Cosmos::BitMask pollerSegments;
    if (_seg1.isConfigured()) pollerSegments += 1;
    if (_seg2.isConfigured()) pollerSegments += 2;
    _cpin.initializeMirror(hwc, pollerSegments);
    getPowerIta(_instrInfo.accessTypeInfo(), _clkMod.getVRev()).initSwitcherFreq(hwc);
  }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// WDSPInstrument::powerOnReset()
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void WDSPInstrument::powerOnReset(Core::HWContext& hwc)
{
  _cpin.powerOnReset(hwc);
}

// Reset from any condition.
void WDSPInstrument::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;
    // Resets the SAILBOAT fpga's
    _cpin.issueLocalReset(hwc);
    // The below section is for supporting the new direct trigger scheme. Customer requirements to reduce variability of trigger timing on PAx systems.
    // See SPR187517
    if (_kayak.isAlive(hwc) && _seg1.isAlive(hwc) && _seg2.isAlive(hwc)) { // Only if all modules are alive.
        bool directTrigger(true);
        // Local reset sets both Kayak and Sailboat back to legacy trigger mode. Must check and re-enable it here
        // Check if the new trigger is supported in the FW. Kayak and Sailboat have a bit in their status register
        // that is set to 1 when it supports the new trigger mode. Flag directTrigger will end up being true if all FW supports it.
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_kayakBus);
        if (!(reg.read(SPIBUS::KAYAK::KAYAK_STATUS_Kayak) & SPIBUS::KAYAK::KAYAK_STATUS_Kayak_TRG_SYNC_NEW))
            directTrigger = false;
        reg.setRegisterBus(_cpin.getRegisterBus("Seg1"));
        if (!(reg.read(SEG1::SAIL::SAIL_STATUS) & SEG1::SAIL::SAIL_STATUS_TRG_SYNC_NEW))
            directTrigger = false;
        reg.setRegisterBus(_cpin.getRegisterBus("Seg2"));
        if (!(reg.read(SEG1::SAIL::SAIL_STATUS) & SEG1::SAIL::SAIL_STATUS_TRG_SYNC_NEW))
            directTrigger = false;
        if (directTrigger) { // If all FPGA's support the new direct trigger, then enable it on all of them via the control register.
            Core::Register &reg(hwc.getRegister());
            reg.setRegisterBus(_kayakBus);
            reg.write(SPIBUS::KAYAK::KAYAK_CONTROL_Kayak, SPIBUS::KAYAK::KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_WE |  SPIBUS::KAYAK::KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN);
            reg.setRegisterBus(_cpin.getRegisterBus("Seg1"));
            reg.write(SEG1::SAIL::SAIL_CONTROL, SEG1::SAIL::SAIL_CONTROL_TRG_SYNC_NEW_EN_WE |  SEG1::SAIL::SAIL_CONTROL_TRG_SYNC_NEW_EN);
            reg.setRegisterBus(_cpin.getRegisterBus("Seg2"));
            reg.write(SEG1::SAIL::SAIL_CONTROL, SEG1::SAIL::SAIL_CONTROL_TRG_SYNC_NEW_EN_WE |  SEG1::SAIL::SAIL_CONTROL_TRG_SYNC_NEW_EN);
        }
    }
}
