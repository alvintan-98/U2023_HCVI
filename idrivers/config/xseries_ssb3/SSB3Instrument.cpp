/*************************************************************************\
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SSB3Instrument.h" // insure can compile stand-alone
#include "SSB3Globals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Xseries::SSB3Instrument;

namespace {
	LTXC::Xseries::InstrumentFactory<SSB3Instrument>    SSB3InstrumentFac   ("LTXC_STEPBUSIII" );

    class Ssb3PciFinder {
        Phoenix::ClaimablePciDevice::PciMap  _simMap;
        const Phoenix::ClaimablePciDevice::PciMap *_pciMap;
        Phoenix::ClaimablePciDevice *_pciDev;

        Ssb3PciFinder(): _pciMap(&_simMap), _pciDev(0) {
            Phoenix::CpiDevTree &devTree = Phoenix::CpiDevTree::Reference();
            const Phoenix::ClaimablePciDevice::PciMap &sb3Map(devTree.getStepBus3Map());
            if (!sb3Map.empty()) 
                for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(sb3Map.begin()); itr != sb3Map.end(); ++itr)
                    if (itr->second->getType() == Phoenix::ClaimablePciDevice::StepBus3CPI) {
                        _pciDev = itr->second;
                        break;
                    }

            if (!_pciDev) { // If no StepBus3 dev we must make a simulated dev to instantiate.
                struct _PHX_ENUM_PARMS simParms;
                memset(reinterpret_cast<void*>(&simParms), 0, sizeof simParms);
                int busId8604 = 3<<5;
                int busIdSb3  = 4<<5;

                Phoenix::ClaimablePciDevice::fillParms(&simParms, Phoenix::ClaimablePciDevice::GenSwitch, busId8604);
                simParms.numBars = 1;
                simParms.barSize[0] = 0x20000;
                simParms.deviceID = 0x8604;
                simParms.sbus = busIdSb3>>5;
                _simMap[simParms.bus] = new Phoenix::ClaimablePciDevice(simParms, 0); //Plx8604 switch

                memset(reinterpret_cast<void*>(&simParms), 0, sizeof(simParms));
                Phoenix::ClaimablePciDevice::fillParms(&simParms, Phoenix::ClaimablePciDevice::StepBus3CPI, busIdSb3);
                _pciDev = new Phoenix::ClaimablePciDevice(simParms, 0); //StepBus3 device
                _simMap[simParms.bus] = _pciDev;
            }

            // In real mode, switched devices stay on independent map so they can support non-responsive recovery.
            if (!Core::TesterBusIf::isSimMode())
                _pciMap = &devTree.getIndependentMap();
        }
    public:
        static Ssb3PciFinder &get() {
            static Ssb3PciFinder *self(new Ssb3PciFinder); // Compiler assures one time thread-safe initialization.
            return *self;
        }
        Phoenix::ClaimablePciDevice               &pciDev() const { return *_pciDev; }
        const Phoenix::ClaimablePciDevice::PciMap &pciMap() const { return *_pciMap; }
        
        Ssb3PciFinder(const Ssb3PciFinder&) = delete;
        Ssb3PciFinder &operator=(const Ssb3PciFinder&) = delete;
    };
}

SSB3Instrument::SSB3Instrument(const LTXC::Core::InstrumentId& id, Core::RegisterBus& slotOneBigBus, Core::RegisterBus*&) :
	Instrument(id)
	,_pciFrontEnd(_instrInfo, Ssb3PciFinder::get().pciDev(), Ssb3PciFinder::get().pciMap())
	,_myBus(_instrInfo, _pciFrontEnd.getFabric(), slotOneBigBus)
	,_sbaModule(_instrInfo, slotOneBigBus)
{
    registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
    registerModule(_pciFrontEnd);
    registerModule(_sbaModule);

    //Fill in the JTag device chain objects of the PCB.
    Core::JTagPort &jtag1(_myBus.getJTagPort("JTag1"));

    // After all completion of all sections/segments finalize the Construction.
    _pciFrontEnd.finalizeConstruction();
    _myBus.finalizeConstruction(); // Proto setup uses nativeCPIx without a XBusSM module.
}

SSB3Instrument::~SSB3Instrument()
{
}

const std::string &SSB3Instrument::getFactoryName() const
{
	return SSB3InstrumentFac.name();
}

const std::string &SSB3Instrument::getInstallDir() const
{
    return SSB3InstrumentFac.findInstallDir();
}

void SSB3Instrument::instantiateDrivers()
{
    _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void SSB3Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

int SSB3Instrument::getResourceSpaceSize() const
{
    return NUM_SSB3_RESOURCES; // ABUS, SYNC, SysTrig
}

void SSB3Instrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateSB3(hwc); // First validate JTag, this may determine Hw module existence.

    Cosmos::BitMask brdMsk;
    int jdx(getBaseRsrc());
    for(int idx(NUM_SSB3_RESOURCES); --idx >= 0; ++jdx) brdMsk += jdx;

    registerRsrcList(brdMsk);
    _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void SSB3Instrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk, bMsk;
	int slot = getSlotId();
	std::string chnName;
	int idx(0);
	Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

	for (int i = 0; i < NUM_SSB3_RELAYS; ++i, ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
        chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(idx + 1, slot, UTL_XS_CHDESIG_ABUS);
        rsrcMgr.createResourceGroup(chnName, tMsk);
    }
	Xseries::XSResourceHelper::growResourceGroup(slot, UTL_XS_CHDESIG_ABUS, bMsk);
	//SPR 165983 - Added growResourceGroup 'ABUS'.
	//NOTE: This is the system ABUS - do not use for other instruments!
	rsrcMgr.growResourceGroup("ABUS", bMsk);

    // Add SYNC resources
    bMsk = 0;
    for (int i = 0; i < NUM_SSB3_SYNC; ++i, ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
        chnName = Xseries::XSResourceHelper::getSlotChannelSyntax(i+1, 1, UTL_XS_CHDESIG_SYNC);
        rsrcMgr.createResourceGroup(chnName, tMsk);
    }
    Xseries::XSResourceHelper::growResourceGroup(1, UTL_XS_CHDESIG_SYNC, bMsk); // resource group which contains all sync
    rsrcMgr.growResourceGroup("SSBASYNC", bMsk);

    // Add SYSTRIG resources
    bMsk = 0;
    for (int i = 0; i < NUM_SSB3_SYSTRIG; ++i, ++idx) {
        tMsk = 0; tMsk += idx + getBaseRsrc(); bMsk += tMsk;
		std::ostringstream chnName;
		chnName << "SYSTRIG" << ((i >= 8) ? "OUT" : "IN") << "_" << ((i % 8)+1);
		rsrcMgr.createResourceGroup(chnName.str(), tMsk);
    }
    rsrcMgr.growResourceGroup("SYSTRIG", bMsk); // resource group which contains all systrig
}

void SSB3Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else {
	  Instrument::configFinalize(hwc, cmode);
	  setState(_sbaModule, IsAlive); // Make sure the SSBA module shows alive as well
      _myBus.initializeMirror(hwc, true); // Startup mirror for reg.getTag to work on the bus.
	}
}

void SSB3Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

void SSB3Instrument::identifyUnisonIDrivers() 
{
}


void SSB3Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

bool SSB3Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
    bool err(_pciFrontEnd.checkAndClearStatus(estat));
    err |= _myBus.checkAndClearStatus(estat);
    err |= _sbaModule.checkAndClearStatus(estat);
    return err;
}

void SSB3Instrument::fastReset(Core::HWContext&)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

