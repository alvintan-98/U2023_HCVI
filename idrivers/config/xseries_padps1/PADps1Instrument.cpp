/*************************************************************************\
* (c) Copyright 2016-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PADps1Instrument.h" // 1st include to assure can compile standalone.
#include <algorithm>
#include "boost/lexical_cast.hpp"
#include "support_lib/padps1/PADps1CalData.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

// Include HHog register definitions.
#define INSTALL_REGTABLE 1
#include "XDB/Xseries/derived/registers/PADPS1.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Xseries::PADps1Instrument;

namespace {
  // = the number of resources used by the board rounded up to an integral multiple of 32.
  int const MAX_RESOURCES_SPACE_PER_BOARD_PADPS1 = ((MAX_RESOURCES_PER_BOARD_PADPS1 + 31) & ~0x1F);

  Xseries::InstrumentFactory<PADps1Instrument> PADps1InstrumentFac("LTXC_PADPS1");

  XDB::RegisterTable const regBig("PADPS1", XSeries_PADPS1::BIG::installRegTable, true);
  /*XDB::RegisterTable &regBig() {
    static XDB::RegisterTable *instance(new XDB::RegisterTable("PADPS1", XSeries_PADPS1::BIG::installRegTable));
    return *instance;
  }*/
}

PADps1Instrument::PADps1Instrument(Core::InstrumentId const &id, Core::RegisterBus &bigBus, Core::RegisterBus *) :
  Instrument(id),
  // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
  myBus(_instrInfo, bigBus, 0),
  board(_instrInfo, myBus.getBigBus())
{
  registerCore(myBus, myBus.idEeprom(), myBus.instrHistory(), myBus.calDataStore());
  registerModule(board);

  // Update / Install XDB register table(s).
  //myBus.mergeSegRegTbl(1, regBig()); // PADPS1 registers only on BigBus.
  myBus.updateRegTbl(regBig);

  // After all registration finalize the Construction.
  myBus.finalizeConstruction();
}

PADps1Instrument::~PADps1Instrument()
{
}

const std::string &PADps1Instrument::getInstallDir() const
{
  return PADps1InstrumentFac.findInstallDir();
}

const std::string &PADps1Instrument::getFactoryName() const
{
  return PADps1InstrumentFac.name();
}

void PADps1Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool PADps1Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(myBus.checkAndClearStatus(estat));
  err |= board.checkAndClearStatus(estat);
  return err;
}

void PADps1Instrument::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

#ifndef RELEASE_U5X
  // XSeries BigBus instruments must initialize individually (serially).
  Instrument::initSerial(hwc);
#else
  // Do parallel initialization across all boards / modules.
  paraInit(hwc); // First instr top level, then
  doParaInit(board, hwc);
  doParaInit(myBus, hwc);
#endif
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void PADps1Instrument::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

#ifndef RELEASE_U5X
  // XSeries BigBus instruments must reset individually (serially).
  Instrument::resetSerial(hwc);
#else
  // Do parallel full reset across all boards / modules.
  paraFullReset(hwc); // First instr top level, then
  doParaFullReset(_board, hwc);
  doParaFullReset(_myBus, hwc);
#endif
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void PADps1Instrument::fastReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

#ifndef RELEASE_U5X
  // With serial Initialization required, leave fast Reset to the registered drivers.
#else
  // Do parallel fast reset across all boards / modules.
  paraFastReset(hwc); // First instr top level, then
  doParaFastReset(_board, hwc);
  doParaFastReset(_myBus, hwc);
#endif
}

//---------------------------------------------------------------------------
// This method instantiates drivers.
// call Board to initialize legacy drivers.
void PADps1Instrument::instantiateDrivers()
{
  board.instantiateDrivers(_instrInfo.accessTypeInfo());

  // directly load associated PhysicalDrivers.
  CommonSys::PluginFinder::loadIDriver("XSeries", "padps1", getInstallDir());
}

void PADps1Instrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int PADps1Instrument::getResourceSpaceSize() const
{
  // System determines alignment rules within and across types.
  // Include max count possible for instrument including internal resources if any.
  return MAX_RESOURCES_SPACE_PER_BOARD_PADPS1;
}

void PADps1Instrument::hwProbe(Core::HWContext &hwc)
{
  Cosmos::BitMask xMsk; // The PADps1 is on the XSeries register bus.
  for (int idx(MAX_RESOURCES_PER_BOARD_PADPS1), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
    xMsk += jdx;
  myBus.initBus(xMsk);
  registerRsrcList(xMsk);

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void PADps1Instrument::createSpecialGroups()
{
  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  //     Then do the groups.
  Cosmos::BitMask tMsk;
  int const slot(getSlotId());
  char const *const viBase("VI");
  for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_PADPS1; ++idx) {
    tMsk = 0; tMsk += idx + getBaseRsrc();

    // create numbered resourceGroup
    bool const isBside(idx % 2);
    std::string chnName(Xseries::XSResourceHelper::getSlotChannelSyntax((idx >> 1) + 1, slot, viBase));

    // create two versions of resource name aliases:
    // VI_[1-4] for apps (4 channels)
    // VI_[1-4]_[AB] for diags (8 resources)
    Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());
    if (!isBside)
      rsrcMgr.createResourceGroup(chnName, tMsk);
    chnName += (isBside) ? "_B" : "_A";
    rsrcMgr.createResourceGroup(chnName, tMsk);
  }

/*  tMsk = 0;
  for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_PADPS1; ++idx)
    tMsk += idx + getBaseRsrc();
  Xseries::XSResourceHelper::growResourceGroup(slot, UTL_HWTYPE_PADPS1, tMsk);
*/
}

void PADps1Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
}

// Init instrument.
void PADps1Instrument::selfInit(Core::HWContext &hwc)
{
}

// Reset from any condition.
void PADps1Instrument::selfReset(Core::HWContext &hwc)
{
  if (_state >= Configured) {// Don't want to do it unless the instrument is configured and Fpga is loaded.
    PADPS1::PADps1CalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
      calData = &(PADPS1::PADps1CalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      calData = 0;
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

    if (calData) {
      try { // catch the exception in case of bad calData from file and output the error message
        calData->writeDataToHw(hwc);
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Failed writing calData to hardware."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
  }
}
