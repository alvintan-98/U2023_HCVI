/*************************************************************************\
* (c) Copyright 2010-2022, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/ 
#include "MMW_SlotInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/MMWBRICK.h"
#include "config/phx_sdu/SDUGlobals.h"

using namespace LTXC;
using Phoenix::MMW_SlotInstrument;

namespace {
        Phoenix::InstrumentFactory<MMW_SlotInstrument> MMW_SlotInstrumentFac("LTXC_PHX_MMW_SLOT", Phoenix::InstrumentPciFabric::XAdapter);
        Core::InstrumentId _adaptedIdA("LTXC", "MMW_SLOT", "00.AA", "982-1844"); // This must refer to the X-series version of the MMW_SLOT instrument

        // Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
        Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

        // Define the PHX_MMW_SLOT as an actor/generator of events.
        Phoenix::CPIxBasicUserEvent::ActionCtr _mmwEvents(Phoenix::CpiBasicUserEvent::ActMask |
                                                         Phoenix::CpiBasicUserEvent::GenMask, true); // enable generator sync for mmw

        XDB::RegisterTable &SlotBig() {
            static XDB::RegisterTable *instance = new XDB::RegisterTable("MMWBRICK_Big", XS_MMWBRICK::BIG::installRegTable, true);
            return *instance;
        }
}

//----------------------------------------------------------------------------------------------
MMW_SlotInstrument::MMW_SlotInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci)
        : Instrument(adapterId)
        , _myBus(_instrInfo, pci, CPIxRegisterMapper::BigOnly)
        , _xBus(_instrInfo, _myBus.getBigXBus())
        , _board(_instrInfo, _xBus.getBigBus(), pci.initAdapterIdEeprom(_xBus, _brdId, _adaptedIdA))
{
        _myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

        registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
        registerModule(_board);

        // Establish the Instrument Event capabilities.
        _mmwEvents.registerToLink(_myBus.getEventLink());

        // Update / Install XDB register table(s).
        _myBus.updateXRegTbl(SlotBig());

        // Fill in the JTag umbillical chain and then finalize the Construction.
        _board.constructJtagChain(_myBus.getJTagPort("JTag1"));
        _myBus.finalizeConstruction();
}

MMW_SlotInstrument::~MMW_SlotInstrument()
{
}

//----------------------------------------------------------------------------------------------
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
        _xFacA->name(); // Junk call to force usage of xFacA for no compilation errors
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

        // Must do serial initialization for each module / segBus section.
        Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void MMW_SlotInstrument::fullReset(Core::HWContext &hwc)
{
        if (!isConfigured()) return;

        // Must do serial reset for each module / segBus section.
        Instrument::resetSerial(hwc);
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void MMW_SlotInstrument::instantiateDrivers()
{
        _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
        _board.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef MMWSLOT_PLUGIN
        // directly load associated PhysicalDrivers.
        std::string const &testerType("PHX");
        std::string const &installDir(getInstallDir());
        CommonSys::PluginFinder::loadIDriver(testerType, "mmwslot",       installDir);
        CommonSys::PluginFinder::loadIDriver(testerType, "mmwslot_clock", installDir);
#endif
}

void MMW_SlotInstrument::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, const Core::InstrumentIDMap &simIds) 
{
        _board.instantiateDependencies(mode, simIds);
}

//---------------------------------------------------------------------------------
void MMW_SlotInstrument::hwProbe(Core::HWContext &hwc)
{
        _myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

        // Fill in our resourceMasks and then establish our bus/resource assignment.
        Cosmos::BitMask big1Msk;
        const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
        const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
        const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

        // The AWGHSB is on the XSeries Big register bus.
        for (int idx(getResourceSpaceSize()), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
                big1Msk += jdx;

        // Set the Xseries BusSM resource mask incase it is needed.
        _xBus.initBus(big1Msk);

        _myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
        registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

        _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void MMW_SlotInstrument::createSpecialGroups()
{
        _board.createSpecialGroups();
}

void MMW_SlotInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
        if (!_myBus.isAlive(hwc)) _state = ConfigError;
        else Instrument::configFinalize(hwc, cmode);
        if (!isConfigured()) return;
        _myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}
