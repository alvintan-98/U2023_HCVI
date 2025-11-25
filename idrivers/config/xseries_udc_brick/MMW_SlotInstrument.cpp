/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "MMW_SlotInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include "support_lib/rf_config/RFConfigManager.h"

#include <algorithm>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/MMWBRICK.h"

using namespace LTXC;
using Xseries::MMW_SlotInstrument;

namespace {
    Xseries::InstrumentFactory<MMW_SlotInstrument> MMW_SlotInstrumentFac("LTXC_MMW_SLOT");

    XDB::RegisterTable &SlotBig() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("MMWBRICK_Big", XS_MMWBRICK::BIG::installRegTable, true);
        return *instance;
    }
}

//---------------------------------------------------------------------------------------------
MMW_SlotInstrument::MMW_SlotInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
    Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
    _myBus(_instrInfo, bigBus, 0),
    _board(_instrInfo, _myBus.getBigBus())
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_board);

    // Update / Install XDB register table(s).
    _myBus.updateRegTbl(SlotBig());

    // After all registration finalize the Construction.
    _myBus.finalizeConstruction();
    _board.finalizeConstruction();
}

MMW_SlotInstrument::~MMW_SlotInstrument()
{
}

//-----------------------------------------------------------------------
void MMW_SlotInstrument::powerOnReset(Core::HWContext &hwc)
{
    _board.powerOnReset(hwc);
}

void MMW_SlotInstrument::identifyUnisonIDrivers()
{
}

const std::string &MMW_SlotInstrument::getInstallDir() const
{
    return MMW_SlotInstrumentFac.findInstallDir();
}

const std::string &MMW_SlotInstrument::getFactoryName() const
{
    return MMW_SlotInstrumentFac.name();
}

int MMW_SlotInstrument::getResourceSpaceSize() const
{
    // System determines alignment rules within and across types.
    return _board.getResourceSpaceSize();
}

void MMW_SlotInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
    _myBus.getThreadableRsrcTable(tTbl);
}

//-----------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool MMW_SlotInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    bool err(_myBus.checkAndClearStatus(estat));
    err |= _board.checkAndClearStatus(estat);
    return err;
}

void MMW_SlotInstrument::initialize(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // XSeries BigBus instruments must initialize individually (serially).
    Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void MMW_SlotInstrument::fullReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    // XSeries BigBus instruments must reset individually (serially).
    Instrument::resetSerial(hwc);
}

//---------------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void MMW_SlotInstrument::instantiateDrivers()
{
    _board.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef MMWSLOT_PLUGIN
    std::string const &testerType("Xseries");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "mmwslot", installDir);
#endif
}

void MMW_SlotInstrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, const Core::InstrumentIDMap &simIds) 
{
    _board.instantiateDependencies(mode, simIds);
}

//---------------------------------------------------------------------------------
void MMW_SlotInstrument::hwProbe(Core::HWContext &hwc)
{
    Cosmos::BitMask brdMsk;
    int jdx(getBaseRsrc());
    for(int idx(getResourceSpaceSize()); --idx >=0; ++jdx) brdMsk += jdx;
    _myBus.initBus(brdMsk);
    registerRsrcList(brdMsk);
    _state = Instanciated;
}

//------------------------------------------------------------------------------------------
// Create the special Resource Groups for the instrument.
void MMW_SlotInstrument::createSpecialGroups()
{
    _board.createSpecialGroups();
}

void MMW_SlotInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (!_myBus.isAlive(hwc)) _state = ConfigError;
    else Instrument::configFinalize(hwc, cmode);
}
