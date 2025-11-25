/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

#include "XseriesConfigurator.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/configurator/CpiDevTree.h"

#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/InstrumentTable.h"
#include "cosmlib/string_util/EnvAccess.h"                       // for Cosmos::EnvAccess
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "config/infrastructures/XseriesInfrastruc/databus/SoftwareI2c.h"
#include "StepBus3Hss.h"

#define INSTALL_REGTABLE 1
#include "SSBARegs.h"
#undef  INSTALL_REGTABLE 

#include <iomanip>
#include <fcntl.h>

using namespace LTXC;
using namespace LTXC::Xseries;
// using LTXC::Xseries::XseriesConfigurator;

namespace /*static*/ {
	enum { SLOTS_PER_CAGE = 32,
           MaxLogicalSlotsPerCage = SLOTS_PER_CAGE,
           OEM_CAGES = 4,
           OEM_HSS_CAGES = 8,
           LastEnum };

	// Xseries translator
	// Warning: currently using the 1 to 1 default translator with all the gets() incorrect
	// May need its own translator if any of the gets() are called.

	Core::InstrumentInfo const &_nullInstrInfo(Core::InstrumentInfo::getNullInfo());
	Core::InstrumentId   const _nullInstrId;

	enum verbosity_bits {
		PRINT_RESULTS          = 0x01,
		PRINT_HEADERS          = 0x02,
		PRINT_COUNTS           = 0x04,
		PRINT_REGISTER_VALUES  = 0x08
	};
//	int configurator_verbosity = PRINT_RESULTS | PRINT_HEADERS | PRINT_COUNTS | PRINT_REGISTER_VALUES; 
	int configurator_verbosity = PRINT_RESULTS;

    //---------------------------------------------------------------
    // Xseries translator: For global access as a UserSystemTranslator
    // XSeries Hardware topology (which tester type? this is not EX):
    // 4 cages of 32 logical slots, 21 physical slots
    // slot 0: backplane of cage0, special slot representing the whole system
    // slot      1 mod 32: SSBA
    // slot      2 mod 32: OVI
    // slots  3-12 mod 32: non digital slots (any VIs, DSPs, DCTM, TMUs...)
    // slots 13-16 mod 32: FX digital slots
    // slot     17 mod 32: TMBD
    // slots 18-21 mod 32: FX digital slots
    //
    // Warning: Unison considers XSeries as one big cage
    class XseriesTranslator : public Core::TesterBus::UserSystemTranslator {
    public:
        XseriesTranslator() {}
        ~XseriesTranslator() {}

        int user2systemSlot(int slotu) const {
            return slotu;
        }
        int system2userSlot(int slots, bool allowLoadBoard = false) const {
          // return -1 for UTL unsupported boards such as backplane (0), and conditionally loadboard
          return ((!allowLoadBoard && (slots >= 240 && slots <= 255))) ? -1 : slots;
        }
        int systemSlot2physicalCageSlot(int slots, int &cage) const {
            if (slots == -1)
                cage = -1;
            else
                cage = slots / MaxLogicalSlotsPerCage;
            // SPR167159:  do not translate Xseries slots in virtual cage 6 and 7.
            if (slots >= 192)
                return slots;
            else
                return slots % MaxLogicalSlotsPerCage;
        }
        int physicalCageSlot2systemSlot(int cage, int slotp) const {
            return cage * MaxLogicalSlotsPerCage + slotp;
        }
        int getMaxPhysicalCages() const { return 4; }
        int getMaxPhysicalSlots() const { return getMaxPhysicalCages() * getMaxPhysicalSlotsPerCage(); }
        int getMaxPhysicalSlotsPerCage() const { return 21; }
        int getMaxLogicalSlotsPerCage() const { return MaxLogicalSlotsPerCage; }

    private: // Disallow copies of any kind.
        XseriesTranslator(const XseriesTranslator&);
        XseriesTranslator &operator=(const XseriesTranslator&);
    };

    //---------------------------------------------------------------
	// Light weight objects used to help the config Process.
	class XseriesBusConfig : public Core::InstrumentModule {

		Core::RegisterBus            &_bigBus;        // only used for reading the eeprom
                                                      // Therefore, doesn't need a hugeBus

		Cosmos::Mutex                 _IdEepromMutex; // locks the i2c bus
		Xseries::SoftwareI2c          _i2c_bus;       // used in I2C_EepromT0
		Core::I2C_EepromT0            _idI2C_Eeprom;  // used in _idSection
		Core::EepromSection          *_idSection;     // use in _idTranslater
		Xseries::XseriesIdTranslator  _idTranslator;  // Convert InstrId to/from eeprom
		Core::InstrumentId            _boardId;       // Convert InstrId to/from eeprom
		std::string                   _indexName; // Index name, used in unconfig module info display
		int _slotId;  // Slot id, used in unconfig module info display

	public:
		// XseriesBusConfig constructor
		XseriesBusConfig(Core::RegisterBus &bigBus, int sid, const std::string &ixn="")
			: InstrumentModule(_nullInstrInfo, "XseriesModule")
			, _bigBus(bigBus)
			, _i2c_bus(_IdEepromMutex, EEPROM_REG, "i2c_bus", bigBus)
			, _idI2C_Eeprom(_nullInstrInfo, ("XCfg"+ixn+"_IdEeprom"), _i2c_bus, /*chipId*/0, 2048, LTXC::Core::I2C_Bus::S100k)
			, _idSection(new Core::EepromSection(_idI2C_Eeprom, "XseriesId", 0, 256))
			, _idTranslator(_idSection, /*simParentId*/_nullInstrId)
			, _indexName(ixn), _slotId(sid)
		{
			_idTranslator.registerId(_boardId);
		}
		~XseriesBusConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Id") return &_idI2C_Eeprom;
			if (nameList && name.empty()) *nameList = "Id";
			return 0; 
		}

		const Core::InstrumentId &getId() const { return _boardId; }
		Core::IdEeprom *findIdEeprom() { return &_idTranslator; }
		bool validId(Core::HWContext &hwc) {
			if (hwc.isSimMode()) return true;
			if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
			// Alive = we have access to the eeprom i2c bus
			_state = IsAlive;
			return true;
		}

		int getSlotId() const { return _slotId; }
		const std::string &getIndexName() const { return _indexName; }
		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str << "<XseriesModule>" << getName() << "</XseriesModule>";
			else {
				if (!_indexName.empty()) 
					str<<getIndexName()<<":";
				str << getName();
				if (_state == IsAlive) {
					str<<" = "<<getId().getFullName() 
					   <<", PN# "<<getId().partNum()
					   <<", SN# "<<getId().serialNum()
					   <<", VRev "<<getId().getFullVRev();
					if (!getId().swDriver().empty()) 
						str<<", SwDvr:"<<getId().swDriver();
					if (!getId().comment().empty())
						str<<", Comment \""<<getId().comment()<<"\"";
				}
			}
		}

	private: // Disallow copies of any kind.
		XseriesBusConfig(const XseriesBusConfig&);
		XseriesBusConfig &operator=(const XseriesBusConfig&);
	};

	XseriesConfigurator _singletonSelf;
    XseriesTranslator   _xsTranslator;
    bool doSpeedCheck (Cosmos::EnvAccess::getInt("XCONFIG_BIGBUS_SPEED_CHECK",0));
	std::string _dfltName(Xseries::InstrFactoryItf::configAreaName().cString());

    static XDB::RegisterTable &ssbaBigRTbl() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("SSBA_Big", XSeries_SSBA::BIG::installRegTable, true);
        return *instance;
    }
}

// XseriesConfigurator::XseriesConfigurator() is derived from function
//    InitializeAndInventory()
// in file
//   /vobs/testscape/Source/IDrivers/InitTester.cpp
//
// This constructor decides if there is _realHW, or not,
// but does not read the eeproms.
////////////////////////////////////////////////////////

enum 
{
    CX_SBC_SLOT         = 225,
	SBC_CLOCK_CTRL_REG	= 0x09,
	SBC_CLOCK_ENABLE	= 0x00,
	SBC_CLOCK_DISABLE	= 0x0F
};

XseriesConfigurator::XseriesConfigurator()
	: Core::TesterBus::InstrConfigurator(InstrFactoryItf::configAreaName(), InstrFactoryItf::configAreaName())
	, _realHW(false)
	, _validConfig(false)
	, _backplaneCount(0)
	, _rawHugeBus(0)
	, _systemHugeBus(&Core::RegisterBus::getNullBus())
	, _plugins(InstrFactoryItf::configAreaName())
	, _eventHandler(NULL)
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, "Xseries::XseriesConfigurator multiple copies not allowed", "");
    
    // Simply check whether we are on real HW or Not. (Kernel Driver has detected HW).
    //  We cannot probe hw until after real/sim mode has been determined.
	_realHW = !Phoenix::CpiDevTree::Reference().isSystemDriver() &&
        (Phoenix::CpiDevTree::Reference().hasDriver() ||
         hssinterface::get().hwIsAvailable());
}

bool XseriesConfigurator::isSystem() const 
{   // Return true if we have a valid system config.
    return _validConfig || hssinterface::get().hwIsAvailable() || StepBus3Hss::checkForStepBus3();
}

void XseriesConfigurator::hwDetect() 
{
	bool isSB3(StepBus3Hss::checkForStepBus3());
    if (isSB3) _DetectedSlots += 1; // SB3 bus indicates SB# is available whether ths BigBus is working or not.

	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
    Cosmos::Mutex   lclEepMutex;

	// Using OEM_HSS_CAGES (8) to detect RF (slots 225, 228, etc)
	_backplaneCount = 0;
	for (int cageNum = 0; cageNum < OEM_HSS_CAGES; cageNum++)
	{
		int slot = (32 * cageNum); // backplane

		// Is there a backplane in this cage?
		// RF pseudo-cage (7) has no backplane
		if ( cageNum < 7 )
		{
			// bigBus 0 is for reading the backplane ID register
			std::stringstream busName;
			busName<<"Xdetect_Cage"<<cageNum<<"_BigBus";
			XseriesRegisterBus rawBus0(_nullInstrInfo, busName.str(), slot);
			Core::RegisterBus &bigBus0(rawBus0.registerToBusManager());
			reg.setRegisterBus(bigBus0);

			unsigned short idReg = reg.read(BOARD_ID_REG);
            if (slot == 0 && idReg != 0x7a) // re-read on first slot to flush any power-cycle issues.
                idReg = reg.read(BOARD_ID_REG);

			if (isSB3 && idReg == 0xbad1)
			{
				StepBus3Hss::recoverBus();
				idReg = reg.read(BOARD_ID_REG);
			}
			if (configurator_verbosity & PRINT_REGISTER_VALUES) {
				printf("### Cage %-4d Backplane (slot %d) BoardId register = %4d (0x%04x)\n",
					cageNum, slot, idReg, idReg);
			}

			// The board ID is 0x007A for all Xseries backplanes (including ASLX)
			if (idReg != 0x007A) {
				continue; // to next cageNum
			}
			_DetectedSlots += slot; // This is the "TESTHEAD" entry
			_backplaneCount++;
		}

		////////////////////////////////////////////////////////
		// Check if the board ID eeprom is responding
		int perCageDetected = 0;

		// Cage 7 (last cage) is the RF "pseudo-cage" for RF brick connectors.
		// The CX_SBC in slot 225 acts as the "connector backplane".
		// There are 4 brick connectors (slots 228-231).
		// In cage 7, the slot loop runs from 225 (224+1) to 231 (224+7).

		int lastSlot = (cageNum == 7) ? 7 : 22;
		for (int cageSlot = 1; cageSlot <= lastSlot; cageSlot++)
		{
			slot = cageSlot + (32 * cageNum);

			std::stringstream busName;
			busName<<"Xid_Slot"<<slot<<"_BigBus";
			XseriesSB1Bus rawBig(_nullInstrInfo, busName.str(), slot); // Use SB1 for RF area.
			Core::RegisterBus    &bigBus(rawBig.registerToBusManager());
			Xseries::SoftwareI2c  i2c_bus(lclEepMutex, EEPROM_REG, "i2c_bus", bigBus);

			if (!isSB3 || (slot != CX_SBC_SLOT)) {  // SB3 includes SBC (without I2C / IdEeprom) so always stuff.

                // Skip empty slots, where the i2c bus is stuck low
                i2c_bus.init(hwc, LTXC::Core::I2C_Bus::S100k);
                std::string errString;
                bool busFail = i2c_bus.hasError(hwc, &errString);
                if (busFail) 
                    continue; // to next cageSlot (this one is empty)
			
                // Skip slots with dead eeprom's (not responding with ACK).
                Core::I2C_EepromT0    idI2C_Eeprom(_nullInstrInfo, "IdEeprom", i2c_bus, /*chipId*/0, 2048, LTXC::Core::I2C_Bus::S100k);
                bool eepromIsAlive = idI2C_Eeprom.isAvailable(hwc);
                if (!eepromIsAlive)
                    continue; // to next cageSlot (this eeprom is dead)

                // EEprom is responding (but we have not read it yet)
            }
			_DetectedSlots += slot;
			perCageDetected++;

			//	if 225 has a board detected then this is the SBC
			//	SBC clocks must be enabled so that the RF bricks can be detected in subsequent slots
			//
			if ( CX_SBC_SLOT == slot )
			{
				reg.setRegisterBus(bigBus);
				reg.write( SBC_CLOCK_CTRL_REG, SBC_CLOCK_ENABLE );			//	make sure the clock for the RF Bricks is enabled
				if (configurator_verbosity & PRINT_REGISTER_VALUES) 
				{
					printf( "### CX_SBC slot %d  : read %#04X\n", slot, reg.read( SBC_CLOCK_CTRL_REG ) );
				}
			}
		}
		if (configurator_verbosity & PRINT_COUNTS) {
			printf("### Cage %-4d Detected: %3d\n", cageNum, perCageDetected);
		}
	}

	if (configurator_verbosity & PRINT_COUNTS) {
		std::cout << "### XseriesConfigurator detected: " << _backplaneCount << " backplanes, " << _DetectedSlots.numBits() << " instruments" << std::endl;
	}
	if ((configurator_verbosity & PRINT_REGISTER_VALUES) || 
		(configurator_verbosity & PRINT_COUNTS)) 
		printf("\n");
}

XseriesConfigurator::~XseriesConfigurator()
{
	std::map<int, XseriesRegisterBus *>::iterator it1;
	for (it1 = bigBusMap.begin(); it1 != bigBusMap.end(); ++it1)
		delete it1->second;
	delete _rawHugeBus;
    delete _eventHandler;
}

const Core::TesterBus::UserSystemTranslator &XseriesConfigurator::getUserSystemTranslator() const
{
	return _xsTranslator;
}

const std::string &XseriesConfigurator::getSystemTypeName() const
{
	// systemTypeName is empty before probe(), use Xseries
	if ( !_systemTypeName.empty())
		return _systemTypeName; // EX, MX, LX, CX, DX, MX20C
	return _dfltName;              // Xseries
}

bool XseriesConfigurator::isValid() const
{   // If some boards were recognized, we are valid.
	return !_recognizedMap.empty();
}

// In real mode, simMode is false and simRef[] is empty
bool XseriesConfigurator::probe(bool simMode, Core::TesterBusIf::InstrumentIDMap const &simRef)
{
	if (!_recognizedMap.empty()) // Already processed, do not re-do.
		return _validConfig;

	// Read the eeproms for all  instruments in the set of _DetectedSlots.
	// Create instruments for the recognized boards.
	// The configurator fills the TesterBus InstrumentTable. 
	// UTL then depends on TesterBus for access to this information.
	_validConfig = false;
	SimIdTable simIds;

    if (_realHW) 
        hwDetect();

    else if (simMode && !simRef.empty()) {
		// In simulation mode, 
		// Extract the slot numbers from the simulation table into the _DetectedSlot (set),
		// and put the correspnding simID in the simIds[] map.

		// in sim, fill in legacy Xseries offline config with passed in sim boards
		// but only include Xseries type instruments.

		// First compute _backplaneCount in order to identify the backplane name
		for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()); itr != simRef.end(); ++itr)
		{
			int slot(getUserSystemTranslator().user2systemSlot(itr->first));
			// Do not include any simulated boards which don't have X-series plugins
			Core::InstrumentId instrID(itr->second);

			// Get the part number from the user_config file, convert to Xseries instrument name
			// (the instrument name in the user_config file is overridden)
			// std::cout << "XseriesConfigurator: SimId = " << instrID << std::endl;
			// The simRef instrId should already be in the standard format:
			// PN: "974-1005-02"  Rev: "AA" SubRev: ""

			std::string translatedFullName(XseriesIdTranslator::lookupTypeName(instrID));
			if (translatedFullName.empty() // Not a recognized Xseries part number
				|| itr->first >= 240) { // Exclude load boards. Handled by Xseries::LoadBoardHandler
				continue; // to next simRef[]
			}

			Cosmos::PooledString dName(translatedFullName.c_str());
			if (slot >= 0 && 
				(InstrFactoryItf::getSilo().find(dName) || _plugins.find(dName, false))) {
				unsigned int cageNum = slot / MaxLogicalSlotsPerCage;
				if (cageNum < OEM_CAGES) {
					int count((slot + MaxLogicalSlotsPerCage - 1) / MaxLogicalSlotsPerCage);
					_backplaneCount = count > _backplaneCount ? count : _backplaneCount;
				}
			}
		}

		// Make the list of Xseries board types
		for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()); itr != simRef.end(); ++itr)
		{
			int slot(getUserSystemTranslator().user2systemSlot(itr->first));
			// Do not include any simulated boards which don't have X-series plugins
			Core::InstrumentId instrID(itr->second);

			// Get the part number from the user_config file, convert to Xseries instrument name
			// (the instrument name in the user_config file is overridden)
			// The simRef instrId should already be in the standard format:
			// PN: "974-1005-02"  Rev: "AA" SubRev: ""
			std::string userConfigFullName = instrID.getSystemDriverName();
//			std::string userConfigPartNum  = instrID.partNum();
//			std::cout << "UserConfig partNum= " << '"' << userConfigPartNum << '"' << std::endl;

			std::string translatedFullName(XseriesIdTranslator::lookupTypeName(instrID, _backplaneCount));
			if (translatedFullName.empty() // Not a recognized Xseries part number
				|| itr->first >= 240) { // Exclude load boards. Handled by Xseries::LoadBoardHandler
				continue; // to next simRef[]
			}

			if (userConfigFullName.rfind("BACKPLANE") != std::string::npos) {
				// std::cout << "XseriesConfigurator: Found user_config entry for Testhead " << instrID << std::endl;
				if ( _systemTypeName.empty()) {
					_systemTypeName = XseriesIdTranslator::systemTypeName(instrID, _backplaneCount);
					// std::cout << "XseriesConfigurator: Simulating System Type " << '"' << _systemTypeName << '"' << std::endl;
				}
				// Keep going, instantiate the TESTHEAD instrument
				// TODO: get the system type name from the TESTHEAD instrument
			}

			// std::cout << "Translated fullName= " << '"' << translatedFullName << '"' << std::endl;
			if (userConfigFullName != translatedFullName)
			{
#if 0
				// TBD: delete this message if/when someone gets tired of seeing it.
				// Commented-out because Instrument name RF16D_BRICK
				// (in /vobs/testscape/Extm/extm_configurator_rules)
				// does not match the user_config syntax: RF16D_4PORT_BRICK
				// (e.g. /vobs/ltx_ui/launcher/CX_RF_sim/pwrup/user_config)
				std::cout 
					<< " XseriesConfigurator:"
					<< " Ignoring user_config name"
					<< " for slot " << std::setw(2) << slot
					<< " (" << '"' << userConfigFullName << '"' << ")"
					<< " using name " << '"' << translatedFullName << '"'
					<< " for " << '"' << instrID.partNum() << '"' << std::endl;
#endif /* 0 */

				// Update the instrID with the corrected name.
				// Extract the rest of the name, after the vendor
				size_t pos = translatedFullName.find_first_of('_');
				std::string instrumentName = translatedFullName.substr(pos+1);

				Core::InstrumentId::Updater updater(instrID);
				updater.setPartName(instrumentName);
			}

			Cosmos::PooledString dName(translatedFullName.c_str());
			if (slot >= 0 && 
				(InstrFactoryItf::getSilo().find(dName) || _plugins.find(dName, false))) {
				//std::cout << "XseriesConfigurator: " << slot << ": " << instrID << std::endl;
				if (simIds.count(slot)) {
					std::ostringstream msg;
					msg << " Slot " << slot << " cannot contain both " << simIds[slot] << " and " << instrID << std::endl;
					COSMOS_THROW(Cosmos::RuntimeError, "XseriesConfig::probe() Multiple board on a single slot not allowed", msg.str());
				}
				simIds[slot] = instrID;
				_DetectedSlots += slot;
				unsigned int cageNum = slot / MaxLogicalSlotsPerCage;
				if (cageNum < OEM_CAGES) {
					_backplaneCount = (slot + MaxLogicalSlotsPerCage - 1) / MaxLogicalSlotsPerCage;
				}
			}

		} // for each simRef[]

		// Not a valid X configurator if system type is not recognized as X system
		// _systemTypeName is set only on sim X tester, do not check on real X tester
		if (_systemTypeName.empty())
			_DetectedSlots.clear();
	} // end if (simMode)

    if (!_DetectedSlots.empty()) {
        _rawHugeBus    = new XseriesHugeBus();
        _systemHugeBus = &_rawHugeBus->registerToBusManager();
    }

	// Try to create an instrument.
	// if it fails, "install" will add the ID to _unConfiguredModules[]
	for(Cosmos::BitMask::iterator sitr(_DetectedSlots.begin()); !sitr.atEnd(); ++sitr) {
		unsigned int slot(*sitr);
		_installXseriesInstr(slot, simIds);
	}
	if (_managedInstrs.any()) {
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(_managedInstrs.first()));
		if (instr != 0) { // Register raw bus to first installed instrument for debug access.
			hssinterface &hsi(hssinterface::get());
			if (hsi.getBigBox().rawBus())  instr->getBus().registerRegBus(*hsi.getBigBox().rawBus());
			if (hsi.getHugeBox().rawBus()) instr->getBus().registerRegBus(*hsi.getHugeBox().rawBus());
		}
	}
	_validConfig = ! _DetectedSlots.empty();

	return _validConfig;
}

void XseriesConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{
  Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
  for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
    Core::Instrument *instr(iTbl.getInstrument(*sItr));
    if (!instr)
      COSMOS_THROW(Cosmos::RuntimeError, "Xseries::XseriesConfigurator::config Managed Instr not available", "");
    instr->getBus().busConfig(cmode);
  }
}

void XseriesConfigurator::init()
{
  Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
  for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
    Core::Instrument *instr(iTbl.getInstrument(*sItr));
    if (instr) instr->getBus().busInit();
  }
  Core::Instrument *inst (iTbl.getInstrument(0));
  if (inst)
	  _sysId = inst->getId().serialNum(); 
}

void XseriesConfigurator::powerOnReset(Core::HWContext &hwc)
{
    if (doSpeedCheck) {
        std::stringstream ostr;
        Core::Register &reg(hwc.getRegister());
        Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
        for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
            Core::Instrument *instr(iTbl.getInstrument(*sItr));
            if (instr) {
                reg.setRegisterBus(instr->getRegisterBusByName("BigBus"));
                reg.read(0); 
                reg.read(1); 
                Cosmos::CpuTickTime sT0;
                unsigned int brdId1(reg.read(0)); 
                Cosmos::CpuTickTime sT1;
                reg.write(1,0xff); 
                unsigned int lbrd1(reg.read(1)); 
                Cosmos::CpuTickTime sT2;
                unsigned int brdId2(reg.read(0));         
                Cosmos::CpuTickTime sT3;
                reg.write(1,0); 
                unsigned int lbrd2(reg.read(1)); 
                Cosmos::CpuTickTime sT4;

                ostr<<" "<<Cosmos::SecondsValue(sT1.time(sT0))
                    <<","<<Cosmos::SecondsValue(sT2.time(sT1))
                    <<","<<Cosmos::SecondsValue(sT3.time(sT2))
                    <<","<<Cosmos::SecondsValue(sT4.time(sT3))
                    <<" ReadVals:"<<std::hex<<brdId1<<" "<<brdId2<<" "<<lbrd1<<" "<<lbrd2<<std::dec
                    <<"  \t"<<*instr
                    <<std::endl;
            }
        }
        std::cout<<"BigBus Speed test to BrdId(0) and IdEep(1):"<<std::endl
                 <<ostr.str()
                 <<std::endl;
    }

	Cosmos::MicroSecDelay accumDelay(hwc.usDelay());
	//HssBox::refreshDriver(); // Refresh driver (which re-probes/sets-up HssBox Pci device).
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) {
			Core::HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay); // Each instr runs with initialized delay.
			instr->powerOnReset(hwc);
		}
	}
	hwc.usDelay() |= accumDelay;	// Return with accumulated delay from (longest) instrument.
}

void XseriesConfigurator::identifyInstrumentDrivers()
{
	// Load all instrumentDrivers for everything assure everything is identified.
	// Once the lists are emtpy (first pass) this part is a no-op.
	_plugins.loadAll();

	for(Cosmos::Silo::Map::const_iterator itr(InstrFactoryItf::getSilo().begin()),
			etr(InstrFactoryItf::getSilo().end()); itr != etr; ++itr) {
		InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(itr->second));
		if (factory)
			factory->identifyUnisonIDrivers();
	}
}

void XseriesConfigurator::_installXseriesInstr(int slot, const SimIdTable simIds)
{
	if (configurator_verbosity & PRINT_HEADERS) {
		std::cout << "   XseriesConfigurator::_installXseriesInstr(slot=" << slot << ")" << std::endl;
	}
	const Core::InstrumentInfo &nullInfo(Core::InstrumentInfo::getNullInfo());
	// This bigBus will be owned by the instrument.
	XseriesRegisterBus *rawBigBus(0);
	std::stringstream busName;
	busName<<"Xcfg_Slot"<<slot<<"_BigBus";
	if (slot< 7*32) rawBigBus= new XseriesRegisterBus(nullInfo, busName.str(), slot);
	else            rawBigBus= new XseriesSB1Bus(nullInfo, busName.str(), slot);
    Core::RegisterBus  &bigBus (rawBigBus->registerToBusManager());

	// Add each new bus object to the appropriate map upon creation.
	bigBusMap[slot]  = rawBigBus;

	const Core::InstrumentId *simId(0);
	const SimIdTable::const_iterator sItr(simIds.find(slot));
	if (sItr != simIds.end()) simId = &(sItr->second);
    else if ((slot == 1) && StepBus3Hss::checkForStepBus3()) {
        static Core::InstrumentId sb3FixedId("LTXC", "STEPBUSIII", "00", "974-1674", "", "AA");
        simId = &sb3FixedId;
    }

	// Create a XseriesBusConfig'er to read the IdEeprom.
	std::ostringstream idxName;
	idxName << "Slot" << slot;
	XseriesBusConfig *cfgr(new XseriesBusConfig(bigBus, slot, idxName.str())); 
	Core::Instrument *instr = 0;

	// The instrument in each slot can use or ignore the hugeBus object as it
	// needs.  The physical backplane has no knowledge of the instrument, and
	// the configurator supplied capability to the slot should have no
	// knowledge of this either.
	instr = _createInstrument(*cfgr, bigBus, *_systemHugeBus, simId);

	if (instr) {
		// Give the bigBus its parent Instrument info
		rawBigBus->updateInstrInfo(instr->getInstrInfo());
		// Create the singleton RegisterBuses for the TESTHEAD instrument in slot 0.
		if (slot == 0) {
			XseriesSsbiBus *ssbiBus(new XseriesSsbiBus(instr->getInstrInfo()));
			instr->getBus().registerRegBus(*ssbiBus);
			// Update / Install XDB register table(s).
			ssbiBus -> wrappedBus().updateRegTable(ssbaBigRTbl());
        }
		// Configer no longer needed, let instrument take over.
		delete cfgr;
		// const std::string name = instr->accessInstrInfo().getName();
		// std::cout << "DEBUG: " << '"' << name << '"' << std::endl;
		// _recognizedMap[slot] = name;
		instr->registerIndexName(idxName.str());
		Core::TesterBus::InstrumentTable::getInstrumentTable().add(slot, instr);
		_managedInstrs += slot;
		if (configurator_verbosity & PRINT_RESULTS) {
			std::cout << "  Created Instrument: " << *instr << std::endl;
		}
	}
	else {
		// Unknown instrument, add to unconfigured table so CMI can see it to program eeprom.
		_unConfiguredModules[slot] = cfgr;
		std::cout << "  Slot[" << slot << "] not configured: unrecognized " << *cfgr << std::endl;
	}
}

// Given a module (light-weight) BusConfig object, read Id and create the instrument.
Core::Instrument *XseriesConfigurator::_createInstrument(Core::InstrumentModule &mod, 
													 Core::RegisterBus &bigBus,
													 Core::RegisterBus &hugeBus,
													 const Core::InstrumentId *simId)
{
    const Core::InstrumentId *instId(simId);

    if ((mod.getSlotId() == CX_SBC_SLOT) && StepBus3Hss::checkForStepBus3()) {
        static Core::InstrumentId sbc_sb3FixedId("LTXC", "CX_SBC", "00", "956-0227", "", "AA");
        instId = &sbc_sb3FixedId;
    }
    else {
        Core::HWContext hwc;
        if (!mod.validId(hwc)) {
            mod.isAlive(hwc, &std::cout); // Print stateName to output.
            std::cout << std::endl;
            return 0;
        }
        Core::IdEeprom *idEep(mod.findIdEeprom());
        if (!idEep) { // Not expected but handle anyway.
            std::cout<<" XseriesConfigurator: "<<mod.getName()<<", Null IdEeprom"<<std::endl;
            return 0;
        }

        // Read the eeprom and convert the contents to an InstrumentId
        if (!idEep->updateInstrId(hwc)) {
            if (!simId) {
                std::cout<<" XseriesConfigurator: "<<mod.getName()<<", Empty IdEeprom"<<std::endl;
                return 0;
            }
            if (!hwc.isSimMode()) {
                std::cout<<" XseriesConfigurator: "<<mod.getName()<<", using simId: "<<simId<<std::endl;				
            }
        }
        else instId = &idEep->getId();
    }
	// Valid IdEeprom detected (or simulated).

	std::string instrumentName = instId->getSystemDriverName();
	std::string idName(instId->getSystemDriverName());
	if (instId->getSystemDriverName() != instId->getFullName()) 
		idName += ", Id="+instId->getFullName();

	if (strstr(instrumentName.c_str(), "BACKPLANE")) {
		if ( _systemTypeName.empty()) {
			_systemTypeName = XseriesIdTranslator::systemTypeName(*instId, _backplaneCount);
			std::cout << "XseriesConfigurator: System Type " << '"' << _systemTypeName << '"' << std::endl;
		}
	}

	if (configurator_verbosity & PRINT_HEADERS) {
		std::cout << "     XseriesConfigurator::_createInstrument("
				  << instrumentName << ")" << std::endl;
	}

	//  Try to create the instrument instance 
	//  First, see if we have an instrument factory for this instrument name
	Cosmos::PooledString dName(instrumentName.c_str());
	InstrFactoryItf
		*factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName)));

	Core::Instrument *instr(0);
	if (!factory || factory->pluginPath().empty()) // Try loading plugin if factory not already available.
	{
		if (configurator_verbosity & PRINT_HEADERS) {
			std::cout << "       XseriesConfigurator::loading plugin: lib"
					  << instrumentName << ".so" << std::endl;
		}
		bool err(true);
		try {
			// Loaded instrument plugin, try finding instrument instance again
			if (_plugins.find(dName, true))
				factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName));
			err = false;
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***       XseriesConfigurator: Exception detected loading factory "
					 << idName <<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***       XseriesConfigurator: Std::Exception detected loading factory "
					 << idName <<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***       XseriesConfigurator: Unknown-Exception detected loading factory "
					 << idName <<std::endl;
		}
		Cosmos::BaseException::clearException();
		if (err) 
			return 0;
	}

	// Finally return the created instrument.
	if (factory) {
		if (configurator_verbosity & PRINT_HEADERS) {
			std::cout << "       XseriesConfigurator::start factory->create("
					  << instrumentName << ")" << std::endl;
		}
		try {
			instr = factory->create(*instId, bigBus, &hugeBus);
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***        XseriesConfigurator: Exception detected creating instrument "
					 << idName <<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***        XseriesConfigurator: Std::Exception detected creating instrument "
					 << idName <<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***        XseriesConfigurator: Unknown-Exception detected creating instrument "
					 << idName <<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	else
	{
		std::cout <<   "***        Error: Could not load instrument plugin, unknown instrument name : "
				  << idName  << std::endl;
	}
	if (configurator_verbosity & PRINT_HEADERS) {
		std::cout << "       XseriesConfigurator::end   factory->create();" << std::endl;
	}
	return instr;
}

void XseriesConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, std::string const &offsIn)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str << offsIn << "<Configurator>";
		if ((int) flgs & Core::ConfigDisplay::Id) {
			str << name() << "<Mode>";
			str << ((inSimMode()) ? "Sim" : "Real");
			str << "</Mode>" << std::endl << offsIn;
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
			str << name() << std::endl << offsIn;
		str << "</Configurator>" <<std::endl;
		return;
	}
	std::string offs(offsIn);
	if ((int) flgs & Core::ConfigDisplay::Id) {
		str << offs << name() << "  ";
		str << ((inSimMode()) ? "Sim" : "Real");
		str << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & Core::ConfigDisplay::Name) {
		str << offs << name() << std::endl;
		offs += "  ";
	}

	if ((int) flgs & Core::ConfigDisplay::Extra) {
		str << offs << "List of instruments.\n"
			<< offs << "Slot  BrdID\n"
			<< offs << "-----------\n";
		//
		for(RecognizedMap::const_iterator itr(_recognizedMap.begin()); itr != _recognizedMap.end(); ++itr) {
			int         slot(itr->first);
			std::string brdId(itr->second);
			str << offs << std::setw(5) << slot << "  " << brdId << std::endl;
		}
	}
}

// Create / return the system eventHandler (singleton).
Core::TesterBus::EventHandler *XseriesConfigurator::createEventHandler()
{
    if (_eventHandler == NULL)
        _eventHandler = new XseriesEventHandler();

    return _eventHandler;
}
//----------------------------------------------------------------------------------- 
