/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
#include "TailorInstrument.h" // 1st include to assure can compile standalone.
#include <vector>
#include <string>
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "boost/lexical_cast.hpp"
#include "cosmlib/silo/Silo.h"
//#define CREATE_CODEFLASH_TESTHARNESS 1
//#define SELFLOAD_CPI_TESTHARNESS 1

using namespace LTXC;
using Tailor::TailorInstrument;
using Tailor::TailorCPInEvents;
using Tailor::TailorCPInModule;

//-----------------------------------------------------------------------------
namespace {
	const int MaxNumRsrcs     = 512; // Limit of hardwired strapping on Tuxedo-CPI.
	const int DefaultNumRsrcs = 16;

	Core::InstrumentId _tuxedoId("LTXC","PHX_TUXEDO","00.AA","974-1640","0");
	Core::InstrumentId _cliponId("LTXC","PHX_CLIPON","00.AA","974-1641","0");

	// Tailor supports both Actor/Generator events.
	Phoenix::CpiBasicUserEvent::BasicAcc tailorEvents(Phoenix::CpiBasicUserEvent::ActMask |
                                                      Phoenix::CpiBasicUserEvent::GenMask);

	Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
		// Get / Register our PowerIta control unit for our instrument type.
		// We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
		static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
		return *pwrIta;
    }

	class IdMapper : public Core::IdEeprom {
		Core::IdEeprom *_mapped;
	public:
		IdMapper(Core::IdEeprom *r): // The reference IdEeprom to map.
			IdEeprom(&Core::Eeprom::getNullEeprom()), _mapped(r) {
		}
		~IdMapper() {}

		void registerId(Core::InstrumentId &id) {
			id = _mapped->getId(); // Copy our reference ID value into the id.
			Core::IdEeprom::registerId(id); // Then let our baseclass manage the id.
		}
		bool updateInstrId(Core::HWContext &hwc) {
			bool stat(_mapped->updateInstrId(hwc)); // Read eeprom info.
			getParentId() = _mapped->getId(); // Copy into our Id also.
			return stat;
		}

		void updateEepromInfo(Core::HWContext &hwc, const Core::InstrumentId &id) {
			_mapped->updateEepromInfo(hwc, id); // Read eeprom info.
			getParentId() = id; // Copy into our Id also.
		}

	private: //! Disallow copies of any kind.
		IdMapper(const IdMapper&)=delete;
		IdMapper &operator=(const IdMapper&)=delete;
	};
}

//-----------------------------------------------------------------------------
// Static interface exported to 3pdi in TailorHwInterface to support access from diag/runtime 3pdi developed drivers.
Tailor::TailorHwInterface *Tailor::TailorHwInterface::getInterface(Core::Instrument *instr) 
{
    TailorSupportInstrument *tSupp(dynamic_cast<TailorSupportInstrument*>(instr));
    if (tSupp) return &tSupp->getTailorHwInterface();
    return 0;
}

//-----------------------------------------------------------------------------
Tailor::TailorSupportInstrument::TailorSupportInstrument(const Core::InstrumentId &id): 
    Core::Instrument(id) 
{
}

Tailor::TailorSupportInstrument::~TailorSupportInstrument() 
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
TailorCPInEvents::TailorCPInEvents(const Core::InstrumentInfo& iInfo, Phoenix::InstrumentPciFabric &instrPci,
                                   Core::RegisterBus& bus0,
                                   Core::RegisterBus& bus1,
                                   Core::RegisterBus& bus2):
    CPInEvents(iInfo, instrPci, bus0, bus1, bus2),
    _timEvExt(0)
{
    // Intentionally left blanka
}

TailorCPInEvents::~TailorCPInEvents()
{
    // Intentionally left blank
}

bool TailorCPInEvents::_downStreamSegAlign(Core::HWContext &hwc, int segNum, std::ostream *ostr)
{
    if ((segNum == 1) && _timEvExt) {
        return _timEvExt->evEventAlign(hwc, ostr);
    }
    return false;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
TailorCPInModule::TailorCPInModule(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci):
    CPInModule(iInfo, instrPci),
    _eventLink(iInfo, instrPci, *getRegBuses()[0], *getRegBuses()[1], *getRegBuses()[2]) // As derived from CPIn, its guranteed to have 3 buses
{
    // Intentionally left blank
}

TailorCPInModule::~TailorCPInModule()
{
    // Intentionally left blank
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
TailorInstrument::TailorInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci):
	TailorSupportInstrument(id),
	_myBus(_instrInfo, pci),
	_tuxedo(_instrInfo, pci, _myBus),
	_bowtieID(_instrInfo, _myBus.getI2cBus("CpiB1"), "BowTieID"),
	_tophatID(_instrInfo, _myBus.getI2cBus("CpiB2"), "TopHatID"),
	_BTMod(0), _THMod(0), 
	_idMapper(&_myBus.idEeprom()),
    _neededRsrcs(0)
{
	// At this point we are a TailorInstrument.
	//  On HW we are created via the ID of the Tuxedo adapterBoard ID, as a TailorInstrument.
	//  In SIM we are created with the TailorInstrModule ID from the unison_config file.
	// In both cases, the ID we have is in the InstrInfo object.
	//
	// Before we register the CORE we need to figure out our real name and where the IdEeprom is.
	// We also need to make sure the ID in the InstrInfo object is updated to the correct value.
	// This is done with a specialized IdEeprom object.
	Core::HWContext hwc;
	if (hwc.isSimMode()) {
		TailorFactoryItf *fac(TailorFactoryItf::findFactory(id));
		if (fac) {
			if (fac->isTopHat()) {
				_bowtieID.setSimId(_cliponId);
				_tophatID.setSimId(id);
			}
			else 
				_bowtieID.setSimId(id);
		}
	}
	TailorHwInterface &hwif(_tuxedo.getBowTieHwItf());
	if (_bowtieID.validId(hwc))
		_BTMod = TailorFactoryItf::createModule(_bowtieID.getId(), hwif);
	if (_tophatID.validId(hwc))
		_THMod = TailorFactoryItf::createModule(_tophatID.getId(), hwif.getLayeredInterface());

	// With a TopHat without a BowTie is a config error.
	if (_THMod && !_BTMod) setState(_bowtieID, ConfigError);

	// Update IdMapper to treat the TopHat/BowTie id as the InstrumentID.
	if      (_THMod) _idMapper = new IdMapper(_THMod->findIdEeprom());
	else if (_BTMod) _idMapper = new IdMapper(_BTMod->findIdEeprom());

	registerCore(_myBus, *_idMapper, _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_tuxedo);

	// Register the modules, which will always exist.
	//  The Id modules config-state controls how it shows up in the display.
	if (_BTMod) registerModule(*_BTMod);
	else        registerModule(_bowtieID);
	if (_THMod) registerModule(*_THMod);
	else        registerModule(_tophatID);

    // Establish the Instrument Event capabilities only if we have a module.
	if (_BTMod || _THMod) // Otherwise we have no event support.
        tailorEvents.registerToLink(_myBus.getEventLink());

	Core::JTagPort &jtagA0(_myBus.getJTagPort("JTag1_0"));
	Phoenix::CpiRegBus &seg1(static_cast<Phoenix::CpiRegBus&>(_myBus.getRegBuses()[1]->wrappedBus()));
	Phoenix::CpiRegBus &seg2(static_cast<Phoenix::CpiRegBus&>(_myBus.getRegBuses()[2]->wrappedBus()));

	seg1.setSegBusActive((_BTMod != 0) || (_THMod != 0) || _bowtieID.validId(hwc));
	seg1.setSegEventActive((_BTMod != 0) || (_THMod != 0)); // Without module we have no event support.
	seg2.setSegBusActive(false); // Nothing connected to Seg2 bus.

	// After all completion of all sections/segments finalize the Construction.
	_myBus.finalizeConstruction(new Core::JTagDevice(jtagA0, "CPIn", 1, _myBus.getJTagDevControl()));
	if (_idMapper != &_myBus.idEeprom()) 
		_tuxedo.finalizeConstruction(&_myBus.idEeprom(), (hwc.isSimMode() ? _tuxedoId : id));
	else 
		_tuxedo.finalizeConstruction(0, _tuxedoId);

	if (_THMod) 
		_neededRsrcs = _THMod->getResourceSpaceSize();
	if (_BTMod && (_BTMod->getResourceSpaceSize() > _neededRsrcs))
		_neededRsrcs = _BTMod->getResourceSpaceSize();
	if (_neededRsrcs < 1)
		_neededRsrcs = 1;

	if (_BTMod) _BTMod->finalizeConstruction();
	if (_THMod) _THMod->finalizeConstruction();
}

//-----------------------------------------------------------------------------
TailorInstrument::~TailorInstrument() 
{
}

//-----------------------------------------------------------------------------
const Core::InstrumentId &TailorInstrument::simTuxedoId()
{
	return _tuxedoId;
}

const Core::InstrumentId &TailorInstrument::simClipOnId()
{
	return _cliponId;
}

const std::string &TailorInstrument::getInstallDir() const
{
	if (_THMod) return _THMod->getInstallDir();
	if (_BTMod) return _BTMod->getInstallDir();
	// The following changed to address SPR 170787.
	// With U1709, the plugin install directory changed. Normally we get it directly from the
	// instrument factory, but that exists in a private namespace in a separate file, so we have
	// no access to it here. Instead look it up from the instrument factory silo.
	const Cosmos::PooledString tuxName(getInstrName().c_str());
	Phoenix::InstrFactoryItf *instFac(dynamic_cast<Phoenix::InstrFactoryItf *>(Phoenix::InstrFactoryItf::getSilo().find(tuxName)));
	static std::string installDir;
	if (instFac)
	  installDir = instFac -> findInstallDir();
	else
	  installDir = Cosmos::FileUtil::getArchPath(); // Really shouldn't get here, but for safety's sake
	return installDir;
}

const std::string &TailorInstrument::getFactoryName() const
{
	if (_THMod) return _THMod->getFactoryName();
	if (_BTMod) return _BTMod->getFactoryName();
	return _tuxedoId.getFullName();
}

int TailorInstrument::getResourceSpaceSize() const 
{ 
    // If needed to large, return Max. This also triggers a configError.
    if (_neededRsrcs < DefaultNumRsrcs) return DefaultNumRsrcs; // Do not allocate smaller than the DefaultMin.
    return _neededRsrcs > MaxNumRsrcs ? MaxNumRsrcs : _neededRsrcs;
}

//-----------------------------------------------------------------------------
void TailorInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
//
bool TailorInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat) 
{ 
	bool err;
	err  = _myBus.checkAndClearStatus(estat);
	err |= _tuxedo.checkAndClearStatus(estat);
	if (_BTMod) err |= _BTMod->checkAndClearStatus(estat);
	if (_THMod) err |= _THMod->checkAndClearStatus(estat);
	return err;
}

//-----------------------------------------------------------------------------
void TailorInstrument::initialize(Core::HWContext& hwc) 
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void TailorInstrument::fullReset (Core::HWContext& hwc) 
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

//-----------------------------------------------------------------------------
// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void TailorInstrument::fastReset (Core::HWContext& hwc) 
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// Leave as a no-op for now.
void TailorInstrument::instantiateDrivers() 
{
	if (_THMod) _THMod->instantiateDrivers();
	if (_BTMod) _BTMod->instantiateDrivers();
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

	getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void TailorInstrument::identifyUnisonIDrivers() 
{ // Static method, factory handles BowTie/TopHat
}

//-----------------------------------------------------------------------------
void TailorInstrument::hwProbe (Core::HWContext & hwc) 
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	int allocRsrcs(_neededRsrcs);
	if (allocRsrcs < 1) allocRsrcs = 1;
	else if (allocRsrcs > MaxNumRsrcs) allocRsrcs = MaxNumRsrcs;

	Cosmos::BitMask rsrcMsk;
	int jdx(getBaseRsrc());
	for (int idx(allocRsrcs); --idx >= 0; ++jdx) rsrcMsk += jdx;

	if (_THMod) _THMod->initBus(rsrcMsk); // Let modules assign bus rsrcs.
	if (_BTMod) _BTMod->initBus(rsrcMsk);

	// Seg1 Mask defaults to all rsrcs except the ones assigned to others.
	Cosmos::BitMask seg1Msk(rsrcMsk); 
	const Core::InstrumentBusSM::RegBusTable &rtbl(getBus().getRegBuses());
	for(int i(3); i < rtbl.size(); i++) // Skip seg0/1/2 for exclusion.
		seg1Msk -= rtbl[i]->getBaseMask(); 

	_myBus.initBus(0, Cosmos::BitMask::emptyMask());
	_myBus.initBus(1, seg1Msk);
	_myBus.initBus(2, Cosmos::BitMask::emptyMask());
	registerRsrcList(rsrcMsk);

	_state = Instanciated;
}

//-----------------------------------------------------------------------------
void TailorInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;

    Cosmos::BitMask segMask; // All our FPGA's are setup, start the statusMirror/Poller.
    if (_neededRsrcs > MaxNumRsrcs)
        _state = ConfigError;
    else {
        if (_THMod) {
            if (_THMod->isConfigured()) segMask += 1;
        }
        else if (_BTMod && _BTMod->isConfigured()) segMask += 1;
    }
    _myBus.initializeMirror(hwc, segMask);

    if (_myBus.getPciFabric().numOtherDevs() > 0)  // Clear PCI errors that can occur during intialization / probing.
        _myBus.getPciFabric().getOtherDevice().getConfigSpace().wr8(0x7A, 0xf);
}

Tailor::TailorHwInterface &TailorInstrument::getTailorHwInterface()
{
	// Returns top-most interface for the instrument.
	if (_THMod) return _THMod->getTailorHwInterface();
	if (_BTMod) return _BTMod->getTailorHwInterface();
	return _tuxedo.getBowTieHwItf();
}

// Create the special Resource Groups for the instrument.
void TailorInstrument::createSpecialGroups()
{
	if (_THMod) _THMod->createSpecialGroups();
	else if (_BTMod) _BTMod->createSpecialGroups();

	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk;

	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	std::string tailorBase("Slot");
	std::string hwtypeName(getName());
	if (std::string::npos != hwtypeName.find("PHX_"))
		hwtypeName.erase(0, 4);

	tailorBase += boost::lexical_cast<std::string>(getSlotId()) + "." + hwtypeName + "_";
	tMsk = "0";
	tMsk.shift(getBaseRsrc()); // Shift into proper position.
	rMgr.createResourceGroup(tailorBase+boost::lexical_cast<std::string>(1), tMsk);
	rMgr.growResourceGroup(hwtypeName, tMsk);
	if (_THMod) rMgr.growResourceGroup("LTXC_TAILOR_TOPHAT", tMsk);
}

//-----------------------------------------------------------------------------
void TailorInstrument::displayExtra(Core::HWContext &hwc, std::ostream &ostr, 
                                    Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (((int) flgs & Core::ConfigDisplay::Errors) && doesExist()) {
        if (_neededRsrcs > MaxNumRsrcs)
            ostr << offs << "Instrument ConfigError: "<<getName()<<" == MaxRsrcSize exceeded" << std::endl;
        else if (!isConfigured() || _errState > NoErr) {
            ostr << offs << "Instrument ConfigError: "<<getName()<<" == "
                 <<getStateString(_myBus.isAlive(hwc));
            if (_errState > NoErr) ostr << ", ErrState="<<_errState;
            ostr << std::endl;            
        }
	}
}

//-----------------------------------------------------------------------------
