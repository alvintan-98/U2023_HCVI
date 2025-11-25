/*************************************************************************\
* (c) Copyright 2010-2016 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "RF32_Adapter.h" // Assure can compile standalone.
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"

// Include RF32Adapter register definitions.
#define INSTALL_REGTABLE 1
#include "registers/PHX_RF32_ADAPTER.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using Phoenix::RF32_Adapter;

namespace {
	Phoenix::InstrumentFactory<RF32_Adapter> RF32_AdapterFac("LTXC_PHX_RF32_ADAPTER", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _dfltVipId("LTXC","RF32_ADAPTER","20.AA", "979-1382");

	const Cosmos::BitMask _imaRfBrickSlots("20-27"); // Arbitrarially support upto 8 bricks @ 16 ports = RF128.

    static XDB::RegisterTable &ddsRegInfo() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("VddsBus", PHX_RF32_ADAPTER::SPIBUS::installRegTable);
        return *instance;
    }

	Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
		// Get / Register our PowerIta control unit for our instrument type.
		// We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
		static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
		return *pwrIta;
    }

    //---------------------------------------------------------------------------------------
    // FIXME maybe::  Should be Tailor global methods ??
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

    // Sole purpose is to make the RF32_AdapterID visible when the TopHat is installed.
    class ModuleId : public Core::InstrumentModule {
        Core::InstrumentId _rf32Id;  // RF32 ID, used when instrument is a TopHat
        Core::IdEeprom *_idEep;
    public:
        ModuleId(Phoenix::AdapterCPIx &cpi, const std::string &name, const Core::InstrumentId &id):
            InstrumentModule(cpi.getInstrInfo(), name),
            _rf32Id(id), _idEep(&cpi.idEeprom()) { 
            _idEep->registerId(_rf32Id); }
        ~ModuleId() {}

        const Core::InstrumentId &getId() const { return _rf32Id; }
        Core::IdEeprom *findIdEeprom()          { return _idEep; }
        bool validId(Core::HWContext &hwc)      { return true; } // We always have an ID.

    private: // Disallow copies of any kind.
        ModuleId(const ModuleId&);
        ModuleId &operator=(const ModuleId&);
    };

    bool isViperId(const Core::InstrumentId &id) {
        return ((id.getFullName() != RF32_AdapterFac.name()) // If not RF32_ADAPTER must be ViperTopHat to get here.
                || (atoi(id.variationId().c_str()) >= 20)); // RF32_ADAPTER variation >= 20 has Viper support.
    }
}

RF32_Adapter::RF32_Adapter(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci):
	TailorSupportInstrument(adapterId),
	_myBus(_instrInfo, pci),
	_interConnect(_instrInfo, _myBus.getI2cBus("CpiB1")),
	_oddBBus(_myBus.getBigXBus()),
	_evnBBus(_myBus.getBigXBus2()),
	_oddJTag(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E2, "OddRFJtag"),
	_evnJTag(_myBus.getJTagPort("JTag1"), CPIxJTag::Port1_E3, "EvenRFJtag"),
	_oddInst(0), _oddMod(0), _evnInst(0), _evnMod(0),
	_viperMod(_instrInfo, isViperId(adapterId), _myBus, ddsRegInfo()),
	_tophatID(_instrInfo, _myBus.getI2cBus("CpiB2"), "TopHatID"),
	_THMod(0), _baseID(0), _neededRsrcs(0), 
	_idMapper(&_myBus.idEeprom())
{
	_myBus.setParent(this);
    _myBus.registerJTagPort(_oddJTag);
    _myBus.registerJTagPort(_evnJTag);

	// At this point we are a RF32_Adapter Instrument.
    //  See if we are a Variant 20 or later version RF32_Adapter.
    if (_viperMod.doesExist()) { // If Viper module exists, check for the TopHat module.
        // On HW we are created via the ID of the SlotInstrument ID, as a RF32Adapter instrument.
        // In SIM we are created with the TailorInstrModule ID from the unison_config file.
        // If we have a a Viper TopHat module, we need to use its ID as the instrument Id.
        // We also need to make sure the ID in the InstrInfo object is updated to the correct value.
        // This is done with a specialized IdEeprom object.
        Core::HWContext hwc;
        if (hwc.isSimMode()) {
            Tailor::TailorFactoryItf *fac(Tailor::TailorFactoryItf::findFactory(adapterId));
            if (fac) 
                _tophatID.setSimId(adapterId);
        }
        else if (adapterId.getFullName() != RF32_AdapterFac.name())
            _tophatID.setSimId(adapterId); // Initial HW bringup mode, RF32_Adapter renamed, no viper HW yet.

        if (_tophatID.validId(hwc)) // No Id, no module can exist.
            _THMod = Tailor::TailorFactoryItf::createModule(_tophatID.getId(), _viperMod.getTopHatItf());
		
        if (_THMod) { // We have a THMod == morph our instrumet to this type 
            _idMapper = new IdMapper(_THMod->findIdEeprom());

            // Create our baseID for access.
            _baseID = new ModuleId(_myBus, "RF32_ADAPTER", (hwc.isSimMode() ? _dfltVipId : adapterId));
		}

        _neededRsrcs = _viperMod.getResourceSpaceSize();
    }
    else _neededRsrcs = 1; // Dummy resource for base board.  Allows merging with variation types.

    registerCore(_myBus, *_idMapper, _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_interConnect);

    if (_viperMod.doesExist()) 
        registerModule(_viperMod);

    if (_THMod) {
        // Register our new modules.
        registerModule(*_baseID);
        registerModule(*_THMod);

        _neededRsrcs += _THMod->getResourceSpaceSize();
    }
    else if (_viperMod.doesExist())
        registerModule(_tophatID);

    if (_viperMod.doesExist()) 
        _viperMod.finalizeConstruction();
    if (_THMod) 
        _THMod->finalizeConstruction();
}

RF32_Adapter::~RF32_Adapter()
{
}

Tailor::TailorHwInterface &RF32_Adapter::getTailorHwInterface() {
    return _viperMod.getTopHatItf();
}

const std::string &RF32_Adapter::getInstallDir() const
{
	if (_THMod) return _THMod->getInstallDir();
	return RF32_AdapterFac.findInstallDir();
}

std::string const &RF32_Adapter::getFactoryName() const
{
	if (_THMod) return _THMod->getFactoryName();
	return RF32_AdapterFac.name();
}

void RF32_Adapter::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

//-----------------------------------------------------------------------------
// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool RF32_Adapter::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat) 
{ 
	bool err(_myBus.checkAndClearStatus(estat));
	if (_viperMod.doesExist())
        err |= _viperMod.checkAndClearStatus(estat);
	if (_THMod)
        err |= _THMod->checkAndClearStatus(estat);
	return err;
}

void RF32_Adapter::displayExtra(Core::HWContext &hwc, std::ostream &ostr, 
                                Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	if (((int) flgs & Core::ConfigDisplay::Errors) && doesExist()) {
        if (!isConfigured() || _errState > NoErr) {
            ostr << offs << "Instrument ConfigError: "<<getName()<<" == "
                 <<getStateString(getBus().isAlive(hwc));
            if (_errState > NoErr) ostr << ", ErrState="<<_errState;
            ostr << std::endl;            
        }
	}
}

//-----------------------------------------------------------------------------
void RF32_Adapter::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void RF32_Adapter::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void RF32_Adapter::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//-----------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void RF32_Adapter::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo(), false); // Use our local Power ITA definition.
	if (_THMod) _THMod->instantiateDrivers();
	getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void RF32_Adapter::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int RF32_Adapter::getResourceSpaceSize() const 
{ 
    return _neededRsrcs;
}

void RF32_Adapter::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	const Cosmos::BitMask &oddMsk(Cosmos::BitMask::emptyMask());  // Odd/Even masks handled by Bricks.
	const Cosmos::BitMask &evnMsk(Cosmos::BitMask::emptyMask());
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	int jdx(getBaseRsrc());
	Cosmos::BitMask seg1Msk; // Seg1 is global only access, no resource needed.
	Cosmos::BitMask vipMsk;
	Cosmos::BitMask topMsk;
	if (_viperMod.doesExist()) {
		for(int idx(_viperMod.getResourceSpaceSize());   --idx >= 0; ++jdx) vipMsk += jdx;
		if (_THMod) 
			for(int idx(_THMod->getResourceSpaceSize()); --idx >= 0; ++jdx) topMsk += jdx;
	}
	else seg1Msk += jdx; // Assure atleast 1 resource is mapped for base board.
	_myBus.initBus(seg1Msk, oddMsk, evnMsk, hugeMsk);

    Cosmos::BitMask fullMask(seg1Msk + oddMsk + evnMsk + hugeMsk + vipMsk + topMsk);

    if (_viperMod.doesExist()) {
        _viperMod.initBus(vipMsk); // Init our bus mappings incase we have private bus's.
        if (_THMod) {
            _THMod->initBus(topMsk);
            doHwProbe(*_THMod, hwc); // Let THMod do any special HW Probing it needs.
        }
    
        typedef std::map<int, Core::RegisterBus*> BusMap;
        BusMap busMap;
        const Core::InstrumentBusSM::RegBusTable &bTbl(getBus().getRegBuses());
        for(int i(0); i<bTbl.size(); ++i)
            for(Cosmos::BitMask::iterator itr(bTbl[i]->getBaseMask().begin()); !itr.atEnd(); ++itr)
                busMap[*itr] = bTbl[i];

        // Create specialized ResourceItems for our attached bus's
        for(BusMap::iterator itr(busMap.begin()); itr != busMap.end(); ++itr) {
            fullMask += itr->first; // Our manual list must be registered completely.
            _instrRsrcs.push_back(new Core::ResourceItem(itr->first, _instrInfo, *itr->second));
        }
    }
    registerRsrcList(fullMask); // Register our full mask.

	using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX;                   // Access Seg1 bus
	Core::Register  &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBusByName("Seg1"));
	reg.write(XMISC, XMISC_ARST_WE | XMISC_CLKON_WE | XMISC_CLKON );

    /*Cosmos::CpuTickTime stag;
    int regArr[16];
    for(int tc(0); tc < 16; ++tc) {
        regArr[0] = reg.read(XMISC);
        reg.write(0x1000 + (0x140 * 4), 0x1293);
        regArr[1] = reg.read(0x1000 + (0x141 * 4));
        regArr[2] = reg.read(0x1000 + (0x141 * 4));
        regArr[3] = reg.read(0x1000 + (0x141 * 4));
        regArr[4] = reg.read(0x1000 + (0x140 * 4));
        regArr[5] = reg.read(0x1000 + (0x140 * 4));
        regArr[6] = reg.read(0x1000 + (0x140 * 4));
        reg.write(0x1000 + (0x140 * 4), 0xab5c);
        regArr[7] = reg.read(0x1000 + (0x141 * 4));
        regArr[8] = reg.read(0x1000 + (0x141 * 4));
        regArr[9] = reg.read(0x1000 + (0x141 * 4));
        regArr[10] = reg.read(0x1000 + (0x140 * 4));
        regArr[11] = reg.read(0x1000 + (0x140 * 4));
        regArr[12] = reg.read(0x1000 + (0x140 * 4));
        regArr[13] = reg.read(XMISC);
        std::cout<<"loop"<<tc<<" "<<Cosmos::SecondsValue(Cosmos::CpuTickTime().time(stag))<<std::hex;
        for(int x(0); x<14; ++x) std::cout<<" "<<regArr[x];
        std::cout<<std::dec<<std::endl;
        if (tc == 1) reg.write(XMISC, XMISC_CLKON_WE); // Turn clock off.
        if (tc == 13) reg.write(XMISC, XMISC_CLKON_WE | XMISC_CLKON); // Turn clock on.
    }

	reg.write(XMISC, XMISC_ARST_WE | XMISC_CLKON_WE | XMISC_CLKON );
    */

	_state = Instanciated;
}

void RF32_Adapter::createSpecialGroups()
{
	if (_oddMod) _myBus.assignBigXBus(*_oddMod, false); // Assign and setup the bus resource mapping.
	if (_evnMod) _myBus.assignBigXBus(*_evnMod,  true);

    if (_viperMod.doesExist())
        _viperMod.createSpecialGroups();

    if (_THMod) 
        _THMod->createSpecialGroups();

    // Assure we have a RF32 adapter resource group matching our instrument name.
    Core::ResourceManager::Reference().growResourceGroup("PHX_RF32_ADAPTER", 
                                                         getInstrInfo().getManagedResources().getMask());
}

void RF32_Adapter::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, true); // All our FPGA's are setup, start the statusMirror/Poller.
}

namespace {
	class SBClkOnOff_Adapter : public Xseries::RF_ModuleSupportBoard::SBC_Control {
		Core::RegisterBus &_myBus;
		Cosmos::BitMask _mySlots;
	public:
		SBClkOnOff_Adapter(const Core::InstrumentInfo &i, Core::RegisterBus &b, const Cosmos::BitMask &s):
			SBC_Control(i), _myBus(b), _mySlots(s) {
		}
		~SBClkOnOff_Adapter() {
		}
				
		bool isSupportedSlot(int slot) const {
			return _mySlots[slot];
		}
		void enableDataBusClock(Core::HWContext &hwc, bool on1_Off0) {
			using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX; // Access Seg1 bus
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
            reg.write(XMISC, XMISC_CLKON_WE | (on1_Off0 ? XMISC_CLKON : 0));
		}
		unsigned doDummyRead(Core::HWContext &hwc) {
			using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX; // Access Seg1 bus
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_myBus);
			return reg.read(XMISC); // Simple interlock read to assure all data between CPU and instrument is processed.
		}

		SBClkOnOff_Adapter(const SBClkOnOff_Adapter&) = delete; // No copies
		SBClkOnOff_Adapter &operator=(const SBClkOnOff_Adapter&) = delete; // No assignment
	};
}

void RF32_Adapter::instantiateDependencies(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs)
{
	Cosmos::BitMask rfSlots(_imaRfBrickSlots);
	int imaId(_myBus.getPciFabric().getImaId());
	rfSlots.shift(imaId*32);
	rfSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	int baseSlot(rfSlots.first());
	if (baseSlot & 1) baseSlot += 1; // Assure baseSlot is even.
	while (baseSlot < rfSlots.last() &&
	       (!rfSlots[baseSlot] ||
	        !rfSlots[baseSlot+1])) baseSlot += 2; // Skip to next pair.
	if (baseSlot > rfSlots.last()) {
		std::ostringstream detail;
		detail<<"Adapter: "<<getIndexName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Phx_RF32_Adapter, Out of available RF-Brick positions in ImaModule", detail.str());
	}

	Cosmos::BitMask sbcSlots;
	sbcSlots += baseSlot;  
	sbcSlots += baseSlot+1; // Create & register SBClock controller prior to creating bricks.
	new SBClkOnOff_Adapter(getInstrInfo(), getRegisterBusByName("Seg1"), sbcSlots);

	_oddMod = _createBrick(baseSlot,   simInstrIDs, "OddId",  _oddBBus, _oddJTag, _oddInst); 
	_evnMod = _createBrick(baseSlot+1, simInstrIDs, "EvenId", _evnBBus, _evnJTag, _evnInst); 

	_myBus.finalizeConstruction(false); // wrap up our construction process.
}

//----------------------------------------------------------------------------------------------------------
namespace {
	//--------------------------------------------------------------
	// Temporary helper object to identify an XBus instrument.
	//  If brick is created, this object is deleted.
	//  If brick is not created, this object is registered to the adapter, 
	//    maintaining an interface to support ID update within the adapter.
	Core::InstrumentId   const _nullInstrId;
	class XIdAccess : public Core::InstrumentModule {
		Core::RegisterBus            &_bigBus;        // only used for reading the eeprom
		Cosmos::Mutex                 _IdEepromMutex; // locks the i2c bus
		Xseries::SoftwareI2c          _i2c_bus;       // used in I2C_EepromT0
		Core::I2C_EepromT0            _idI2C_Eeprom;  // used in _idSection
		Core::EepromSection          *_idSection;     // use in _idTranslater
		Xseries::XseriesIdTranslator  _idTranslator;  // Convert InstrId to/from eeprom
		Core::InstrumentId            _xId;

	public:
		XIdAccess(const Core::InstrumentInfo &iInfo, const std::string &mname, Core::RegisterBus &rbus)
			: InstrumentModule(iInfo, mname)
			, _bigBus(rbus)
			, _IdEepromMutex("i2c_Mutex")
			, _i2c_bus(_IdEepromMutex, Xseries::EEPROM_REG, "i2c_bus", rbus)
			, _idI2C_Eeprom(iInfo, "IdEeprom", _i2c_bus, /*chipId*/0, 2048, LTXC::Core::I2C_Bus::S100k)
			, _idSection(new Core::EepromSection(_idI2C_Eeprom, "XseriesId", 0, 256))
			, _idTranslator(_idSection, _nullInstrId) {
			_idTranslator.registerId(_xId);
			_state = Instanciated;
		}
		~XIdAccess() { 
		}

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Core::IdEeprom *findIdEeprom() { 
			return &_idTranslator; 
		}
		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Id") return &_idI2C_Eeprom;
			if (nameList && name.empty()) *nameList = "Id";
			return 0; 
		}
		const Core::InstrumentId &getId() const { 
			return _xId;
		}

		bool isAlive(Core::HWContext &hwc, std::ostream *str=0) const {
			bool alive(false);
			if (_state >= Instanciated) {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(_bigBus);
				reg.write(1,0); // Write the I2C register some data.
				unsigned int rev1 = reg.read(0);
				unsigned int dbg1 = reg.read(1);
				reg.write(1,1); // Write the I2C register changed data.
				unsigned int rev2 = reg.read(0);
				unsigned int dbg2 = reg.read(1);
				alive = ((rev1 == rev2) &&
						 (dbg1 != dbg2));
			}
			if (str) *str << getStateString(alive);
			return alive || hwc.isSimMode();
		}

		bool validId(Core::HWContext &hwc) {
			if (hwc.isSimMode()) return true;
			// We have bus access to the eeprom control register
			if (!isAlive(hwc)) {
				_state = NonExistent;	// Nothing responsive, the module is nonexistent.
				return false;
			}
			if (_state < IsAlive) _state = Configured; // Some activity is occuring for this to work.
			return true;
		}

		void configInitialize(Core::HWContext &hwc, ConfigMode cmode) {
			if (_state != NonExistent)
				_state = Configured;
			configFinalize(hwc, cmode);
		}

		void configFinalize(Core::HWContext &hwc, ConfigMode cmode) {
			if (_state == Configured) {
				if (!isAlive(hwc)) _state = ConfigError;
				else {
					_state = IsAlive;
					_idTranslator.updateInstrId(hwc);
				}
			}
		}

	private: // Disallow copies of any kind.
		XIdAccess(const XIdAccess&);
		XIdAccess &operator=(const XIdAccess&);
	};
}

Core::InstrumentModule *RF32_Adapter::_createBrick(int slot, const Core::InstrumentIDMap &simIDs, const std::string &idName, 
												   AssignableBigBus &bigBus, Core::JTagPort &jtag, Core::Instrument *&binst)
{
	XIdAccess *idMod(new XIdAccess(getInstrInfo(), idName, bigBus));
	Core::HWContext hwc;
	if (idMod->validId(hwc)) {
		Core::IdEeprom *idEep(idMod->findIdEeprom());
		if (idEep) {
			// Read the eeprom and convert the contents to an InstrumentId
			const Core::InstrumentId *instrId(&idEep->getId());
			bool idOk(idEep->updateInstrId(hwc));
			if (!idOk) { // No ID, check the simIDs for an over-ride.
				const Core::InstrumentIDMap::const_iterator sItr
					(simIDs.find(Core::TesterBusIf().getUserSystemTranslator().system2userSlot(slot)));
				if (sItr != simIDs.end()) {
					instrId = &sItr->second;
					idOk = true;
					if (!hwc.isSimMode())
						std::cout<<" RF32Adapter: "<<idName<<", using simId: "<<sItr->second<<std::endl;
				}
			}
			if (idOk) {
				// Create the instrument and register to the Instument Table
                Xseries::InstrFactoryItf *xFac(Xseries::InstrFactoryItf::findFactory(*instrId, false));
                Xseries::RF_ModuleSupportBoard *msbBoard(0);
                Core::Instrument *instr(0);
                if (xFac) {
                    instr = xFac->create(*instrId, bigBus.registerToBusManager());
                    if (instr) {
                        // Look for RF_ModuleSupportBoard all RF Bricks are built using.
                        //  This can be subclassed by instrument as needed.
                        Core::Instrument::InstrModList mList(instr->listModules(false)); // Get instrument modules.
                        for(unsigned int i(0); !msbBoard && i<mList.size(); ++i)
                            msbBoard = dynamic_cast<Xseries::RF_ModuleSupportBoard*>(mList[i]);
                    }
                }
				if (msbBoard) {
					std::ostringstream indexName; // Index name= IMA#_BRICK# regardless of instrument name.
					indexName << "IMA" << _myBus.getPciFabric().getImaId() << "_BRICK" << ((slot % 32)-20);
					instr->registerIndexName(indexName.str());
					Core::TesterBus::InstrumentTable::getInstrumentTable().add(slot, instr);
					bigBus.assignInstr(instr->getInstrInfo());
					std::cout << "  Created Instrument:" << *instr << std::endl;
					
					delete idMod; // RFBrick has taken over, delete the idReader, it is not needed.

					msbBoard->constructJtagChain(jtag); // Then link the brick JTag chain.
					binst = instr; // Save and return reference for updating bus / resource info.
                    return msbBoard;
				}

                std::ostringstream detail;
                if (instr) {
                    detail<<"Instrument: "<<*instr;
                    delete instr; 
                }
                else 
                    detail<<"Unknown Instrument type: "<<*instrId;

                COSMOS_THROW(Cosmos::RuntimeError, 
                             "Phx_RF32_Adapter, Invalid RF instrument, RF32_Brick not found.", detail.str());
			}
		}
	}
	if (idMod->doesExist()) registerModule(*idMod);	// No brick, register Id eeprom access. // Only register if exists.
	return idMod;
}

//----------------------------------------------------------------------------------------------------------
//----------------------------------------------------------------------------------------------------------
RF32_Adapter::SBC_BusSm::SBC_BusSm(const Core::InstrumentInfo &i, Phoenix::InstrumentPciFabric &p):
	NativeCPIx(i,p,CPIxRegisterMapper::CableMode), _par(0)
{
}

RF32_Adapter::SBC_BusSm::~SBC_BusSm()
{
}

void RF32_Adapter::SBC_BusSm::busConfig(Core::InstrumentConfig::ConfigMode m)
{
	Core::HWContext hwc;

	using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX;                   // Access Seg1 bus
	Core::Register  &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus("Seg1"));
	reg.write(XMISC, XMISC_ARST_WE | XMISC_CLKON_WE | XMISC_CLKON );

	AdapterCPIx::busConfig(m);
	if (_par->_oddInst) _par->_oddInst->getBus().busConfig(m);
	if (_par->_evnInst) _par->_evnInst->getBus().busConfig(m);
}

void RF32_Adapter::SBC_BusSm::busInit()
{
	AdapterCPIx::busInit();
	if (_par->_oddInst) _par->_oddInst->getBus().busInit();
	if (_par->_evnInst) _par->_evnInst->getBus().busInit();
}

void RF32_Adapter::SBC_BusSm::enableMultiSite(int s)
{
	AdapterCPIx::enableMultiSite(s);
	if (_par->_oddInst) _par->_oddInst->getBus().enableMultiSite(s);
	if (_par->_evnInst) _par->_evnInst->getBus().enableMultiSite(s);
}

void RF32_Adapter::SBC_BusSm::setupSiteMapping(int s, const Cosmos::BitMask &m)
{
	AdapterCPIx::setupSiteMapping(s,m);
	if (_par->_oddInst) _par->_oddInst->getBus().setupSiteMapping(s,m);
	if (_par->_evnInst) _par->_evnInst->getBus().setupSiteMapping(s,m);
}

void RF32_Adapter::SBC_BusSm::powerOnReset(Core::HWContext &hwc)
{
	AdapterCPIx::powerOnReset(hwc);

	using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX;                   // Access Seg1 bus
	Core::Register  &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus("Seg1"));
	reg.write(XMISC, XMISC_ARST_WE | XMISC_CLKON_WE | XMISC_CLKON );

	if (_par->_oddInst) _par->_oddInst->powerOnReset(hwc);
	if (_par->_evnInst) _par->_evnInst->powerOnReset(hwc);
}

void RF32_Adapter::SBC_BusSm::selfReset(Core::HWContext &hwc)
{
	AdapterCPIx::selfReset(hwc);

	using namespace LTXC::PHX_RF32_ADAPTER::SEG1::CPIX;                   // Access Seg1 bus
	Core::Register  &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus("Seg1"));
	reg.write(XMISC, XMISC_CLKON_WE | XMISC_CLKON );  // assure module clock is on
}

//----------------------------------------------------------------------------------------------------------
