/*************************************************************************\
* (c) Copyright 2017-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VI1Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "utl_support/UTLDMDGlobals.h"
#include "VI1_MatrixDefines.h"
#include "boost/lexical_cast.hpp"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_VI1.h"

using namespace LTXC;
using Phoenix::VI1Instrument;

namespace {
  Phoenix::InstrumentFactory<VI1Instrument> VI1InstrumentFac("LTXC_PHX_VI1x", Phoenix::InstrumentPciFabric::DAdapter);
  Core::InstrumentId _id("LTXC", "DMD_VIS16", "00.AA", "672-6194");

  int const MAX_RESOURCES_PER_BOARD_VI1(Phoenix::VI1_MatrixDefines::ChanSize * Phoenix::VI1_MatrixDefines::PortSize); // 16 channels * 5 ports

  // Get Diamond instrument factory.  This will load the DLL, resolving all outstanding Diamond symbols.
  Diamond::InstrFactoryItf *_dmdFac(Diamond::InstrFactoryItf::findFactory(_id,true));

  // VIS16 only support action request based on events.
  Phoenix::CpiBasicUserEvent::BasicAcc _vis16Events(Phoenix::CpiBasicUserEvent::ActMask);
}

static XDB::RegisterTable &VI1Seg0()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("VI1_Seg0", PHX_VI1x::SEG0::installRegTable);
  return *instance;
}

static XDB::RegisterTable &VI1Seg1()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("VI1_Seg1", PHX_VI1x::SEG1::installRegTable);
  return *instance;
}

static XDB::RegisterTable &VI1Smtx()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("VI1_Smtx", PHX_VI1x::SPIBUS::installRegTable);
  return *instance;
}

static XDB::RegisterTable &VI1Dmd()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("VIS16_Dmd", PHX_VI1x::DMD::installRegTable);
  return *instance;
}

VI1Instrument::VI1Instrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
  Instrument(id),
  _brdId(_id),
  _dmdAccess(pci.getDmdDevice(), Diamond::VIS16BIModule::getSimMapper()),
  _myBus(_instrInfo, pci, _dmdAccess.getBus()),
  _BIFpga(_instrInfo, "VIS16_BI"),
  _BI(_instrInfo, pci.getDmdDevice(), _BIFpga, _myBus.getDmdBus(), &_brdId),
  _board(_instrInfo, _myBus.getDmdBus(), pci.getDmdDevice(), pci.initAdapterIdEeprom(_BI, _brdId, _id)),
  _matrix(_instrInfo, _myBus.allocateSpiPort(1), _myBus.getJTagPort("JTagA1"), _myBus.getRegisterBus("Seg1"), VI1Smtx()),
  _mezzMod(_instrInfo, _myBus.getI2cBus("CpiId"))
{
  _myBus.establishDBusSM(_BI);

  registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
  registerModule(_BI);
  registerModule(_board);
  registerModule(_matrix);
  registerModule(_mezzMod);

  // Update / Install XDB register table(s).
  _myBus.updateSegRegTbl(0, VI1Seg0());
  _myBus.updateSegRegTbl(1, VI1Seg1());
//  _myBus.updateSegRegTbl(1, VI1Smtx());

  _myBus.updateDmdRegTbl(VI1Dmd());

  // Set the load assist
  _BIFpga.setLoadPort(_myBus.getLoadPort());

  // Establish the VIS16 Event capabilities.
  _vis16Events.registerToLink(_myBus.getEventLink());

  // Fill in the JTag umbillical chains and then finalize the Construction.
  _BI.constructJtagChain(_myBus.getJTagPort("JTagB0"));
  _board.constructJtagChain(_myBus.getJTagPort("JTagB1"));
  _myBus.finalizeConstruction();
  _BI.finalizeConstruction();
  _matrix.finalizeConstruction();
}

VI1Instrument::~VI1Instrument()
{
}

const std::string &VI1Instrument::getInstallDir() const
{
  return VI1InstrumentFac.findInstallDir();
}

std::string const &VI1Instrument::getFactoryName() const
{
  return VI1InstrumentFac.name();
}

void VI1Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool VI1Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(_myBus.checkAndClearStatus(estat));
  err |= _board.checkAndClearStatus(estat);
  err |= _matrix.checkAndClearStatus(estat);
  return err;
}

void VI1Instrument::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // Must do serial initialization for each module / segBus section.
  Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void VI1Instrument::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // Must do serial reset for each module / segBus section.
  Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void VI1Instrument::fastReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void VI1Instrument::instantiateDrivers()
{
  _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
  _board.instantiateDrivers(_instrInfo.accessTypeInfo());

  // directly load associated PhysicalDriver.
  // NOTE (N.B.) : Due to latent problem in silo mechanism w.r.t. packaging schemes, if driver A has a dependency on driver B,
  // then driver B must be loaded before driver A. Otherwise, the install location of driver B will incorrectly think it came
  // from location of driver A. While the actual loading of drivers A and B will succeed, downstream things that need to know
  // the install location of driver B will get the wrong location (it will think it came from location of driver A).
  // THUS - Need to load the vi1 matrix driver first because it has no dependencies whereas the vi1 driver depends on the matrix driver.
  // E.g. If the order was reversed, attempts to load the GDT xml file for the vi1 matrix driver will fail because it is not in
  // the vi1 driver installation location.
  CommonSys::PluginFinder::loadIDriver("PHX", "vi1_mtx", getInstallDir());
  CommonSys::PluginFinder::loadIDriver("PHX", "vi1_tmu", getInstallDir());
  CommonSys::PluginFinder::loadIDriver("PHX", "vi1", getInstallDir());
}

void VI1Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int VI1Instrument::getResourceSpaceSize() const
{
  return MAX_RESOURCES_PER_BOARD_VI1;
}

void VI1Instrument::hwProbe(Core::HWContext &hwc)
{
  _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.
  const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
  Cosmos::BitMask dmdMsk("0-15"); // vis16 (BI) DMD register bus
  dmdMsk.shift(getBaseRsrc());
  Cosmos::BitMask mtxMsk("16-47"); // The 32 Matrix resources are overlayed on non DMD regbus resources.
  mtxMsk.shift(getBaseRsrc());
  Cosmos::BitMask viMsk("0-79"); // vi1 resources (16 channels * 5 ports), includes dmd (portA) and matrix rsrcs
  viMsk.shift(getBaseRsrc());

  _BI.initBus(dmdMsk);
  _myBus.initBus(seg1Msk, dmdMsk);
  _matrix.initBus(mtxMsk);
  registerRsrcList(seg1Msk + viMsk);

  // We need to manually create the Matrix resources for now.
  //  The CPId driver does not look at any other bus other than its own.
  Core::RegisterBus &mBus(getBus().getRegisterBus("MatrixBus")); // Get registered bus object. (could be shadowed).
  for (Cosmos::BitMask::iterator bitr(mtxMsk.begin()); !bitr.atEnd(); ++bitr)
    _instrRsrcs.push_back(new Core::ResourceItem(*bitr, _instrInfo, mBus));

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void VI1Instrument::createSpecialGroups()
{
  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  //     Then do the groups.
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk, bMsk;
  std::string chnName;
  std::string slotName("Slot");
  slotName += boost::lexical_cast<std::string>(getSlotId());
  std::string const viBase(slotName + ".VI_");
  const char* port[] = { "_A", "_B", "_C", "_D", "_Alt" };
  for (int idx = 0; idx < MAX_RESOURCES_PER_BOARD_VI1; ++idx) {
    tMsk = 0;
    tMsk += idx + getBaseRsrc();
    bMsk += tMsk;

    int chanId(VI1_MatrixDefines::calcChanId(idx));
    int portId(VI1_MatrixDefines::calcPortId(idx));

    chnName  = viBase;
    chnName += boost::lexical_cast<std::string>(chanId + 1);
    chnName += port[portId];
    rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
  }
  rMgr.growResourceGroup(UTL_DMD_HWTYPE_VI1, bMsk);

  _myBus.assignDmdBus(_board); // Assign and setup the DmdBus resource mapping to the board.
  _matrix.createMatrixHwResources();
  updateManagedRsrcs(_board.getRsrcId()); // assign dmdbus rsrcs as managed rsrcs of instrument
}

// Handle powerOn reset special to add delay to allow BI/IC flash reload before JTAG probing
void VI1Instrument::powerOnReset(Core::HWContext &hwc)
{
  hwc.usDelay() |= 3000000;  // Wait until onboard FPGA's reload from flash to avoid getting them in a bad state (3 S)
  _myBus.powerOnReset(hwc);  // Then do normal powerOnReset
}

void VI1Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!_myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;
  _myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

void VI1Instrument::selfFinalReset(Core::HWContext& hwc)
{
  Core::Register &reg(hwc.getRegister());
  using namespace PHX_VI1x::DMD;
  reg.setRegisterBus(getRegisterBusByName("DmdBus")); // For Phx usage, Event bus must be driven lo.  DMD default is tri-state.
  reg.write(VIS16_BI::BI_TRIG_EXT_EN, VIS16_BI::BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER);
}
