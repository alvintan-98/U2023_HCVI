/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DmdConfigurator.h" // 1st include to assure can compile standalone.
#include "cosmlib/autolog/AutoLog.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdCfgEep.h"
#include "config/infrastructures/DmdInfrastruc/databus/DmdIdTranslator.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/pci/Plx9656.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

#include <fcntl.h>

// StarGen include requires these defines.
typedef unsigned char      U8;
typedef unsigned short     U16;
typedef unsigned int       U32;
#include "userlib.h" // StarGen access to ul_sfgetBusSeg to re-init after power-cycle.

using namespace LTXC;
using Diamond::DmdConfigurator;

namespace {
	// Null reference for all to use when needed.
	Core::InstrumentInfo const &_nullIInfo(Core::InstrumentInfo::getNullInfo());

	const std::string _sysName("Diamond10");

	// Diamond translator
	class DiamondTranslator : public Core::TesterBus::UserSystemTranslator {
		enum { MaxSlotsPerCage = 10 };
	public:
		DiamondTranslator() {}
		~DiamondTranslator() {}
		int user2systemSlot(int slotu) const { return slotu; }
		int system2userSlot(int slots, bool) const { return slots; }
		int systemSlot2physicalCageSlot(int slots, int &cage) const {
			cage = slots / MaxSlotsPerCage;
			// SPR167159:  do not translate DMD slots in virtual cage 6 and 7.
			if (slots >= 192)
				return slots;
			else
				return slots % MaxSlotsPerCage;
		}
		int physicalCageSlot2systemSlot(int cage, int slotp) const {
			return cage * MaxSlotsPerCage + slotp;
		}
		int getMaxPhysicalCages() const { return 5; }
		int getMaxPhysicalSlots() const { return getMaxPhysicalCages() * getMaxPhysicalSlotsPerCage(); }
		int getMaxPhysicalSlotsPerCage() const { return MaxSlotsPerCage; }
		int getMaxLogicalSlotsPerCage() const { return MaxSlotsPerCage; }

	private: // Disallow copies of any kind.
		DiamondTranslator(const DiamondTranslator&);
		DiamondTranslator &operator=(const DiamondTranslator&);
	};
	DiamondTranslator _dmdTranslator;

	void _debugDumpTbl(std::ostream &ostr, const std::vector<Diamond::DmdPciDevice::PciInfo> &tbl) {
		ostr<<"  PciInfoTable["<<tbl.size()<<"]:"<<std::endl;
		for(unsigned int i(0); i < tbl.size(); ++i) {
			const Diamond::DmdPciDevice::PciInfo &dmd(tbl[i]);
			ostr<<"   ImaSlot["<<dmd.imaSlot<<"]:DevID="<<std::hex<<std::setfill('0')
				<<std::setw(4)<<dmd.id.ven<<"/"
				<<std::setw(4)<<dmd.id.dev<<", Addr="
				<<std::setw(4)<<dmd.pci.bus<<"."
				<<std::setw(2)<<dmd.pci.slot<<"."
				<<std::setw(2)<<dmd.pci.func;
			for(unsigned int b(0); b < 6; ++b)
				if (dmd.bar[b].size > 0)
					ostr<<" Bar["<<b<<"]"<<std::hex<<dmd.bar[b].addr
						<<":"<<dmd.bar[b].size<<std::dec;
			ostr<<std::dec<<std::setfill(' ')<<std::endl;
		}
	}

	//---------------------------------------------------------------------------
	// Flag to indicate if initialPwrOnState is ok to Save.
	bool _initialPwrOnState(true);

	// Light weight objects used to help the config Process.
	class DmdBusConfig : public Core::InstrumentModule {
		// Object for Dmd IdEeprom access

		class DmdCfgEeprom : public Core::Plx9656::CfgEeprom {
			Core::Plx9656 &_9656Dev;
			//*******************************************************
			class EepUnlock {
				Core::Register &_reg;
				unsigned int _elock;
			public:
				EepUnlock(Core::Register &reg, int addr): _reg(reg), _elock(0) {
					if (addr < 0x3f) {
						_elock = _reg.read(0xc);
						if ((_elock & 0xff0000) != 0) // Enable access to all memory
							_reg.write(0xc, (_elock & 0xff00ffff));
					}
				}
				~EepUnlock() {
					if ((_elock & 0xff0000) != 0) // Re-lock memory if needed.
						_reg.write(0xc, _elock);
				}
			private: // Disallow copies of any kind.
				EepUnlock(const EepUnlock&);
				EepUnlock &operator=(const EepUnlock&);
			};

			// over load eWrite to allow access to lower Plx config space on unconfigured modules.
			//  This is needed because the Dmdx DMD config for DPIN and HDVI put the board 
			//   (BAR2) in prefetchable space with is incompatible with the stargen bus.
			//   In this condition, the Dpin board is non-responsive but can be detected 
			//    from the lspci and this config object.
			int eWrite(Core::HWContext &hwc, int addr, const unsigned char data[], int size, bool pClr, bool byPg) {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(_parent.getRegisterBus(false));
				EepUnlock unlocker(reg, addr);
				return CfgEeprom::eWrite(hwc, addr, data, size, pClr,byPg);
			}

		public:
			DmdCfgEeprom(Core::Plx9656 &par):
				CfgEeprom(_nullIInfo, Diamond::DmdCfgEep::rawSize(), par), _9656Dev(par) { }
			~DmdCfgEeprom() {}

		private: // Disallow copies of any kind.
			DmdCfgEeprom(const DmdCfgEeprom&);
			DmdCfgEeprom &operator=(const DmdCfgEeprom&);
		};
		//************************************************************
		Core::Plx9656 _plxFrontEnd;
		DmdCfgEeprom  _eep; // Contains Plx setup and BoardId info.
		Diamond::DmdIdTranslator _idEp; // Translator TesterBus(SW) <-> Diamond(HW) format.
		Core::InstrumentId       _id; // The module Id.
		std::string _indexName; // Index name, used in unconfig module info display
		int _slotId;  // Slot id, used in unconfig module info display
		enum { AllOk, PlxAccess, NeedReboot } _errMode;

		bool _checkRegAccess(Core::HWContext &hwc) {
			// All a Dmd board needs to determine ID is the configSpace, so try to read venId and Bar0.
			unsigned int vdId(_plxFrontEnd.getPci().getConfigSpace().rd32(0x00));
			unsigned int bar0(_plxFrontEnd.getPci().getConfigSpace().rd32(0x10));
			return vdId != bar0; // Some activity is occuring for this to work.
		}
	public:
		DmdBusConfig(Diamond::DmdPciDevice &pci, int sid, const std::string &ixn=""):
			InstrumentModule(_nullIInfo, "GenericDmd"),
			_plxFrontEnd(&pci),
			_eep(_plxFrontEnd),
			_idEp(pci, new Diamond::DmdCfgEep(Diamond::DmdCfgEep::Config, _eep)),
			_indexName(ixn), _slotId(sid), _errMode(AllOk)
		{
			_idEp.registerId(_id);
		}
		~DmdBusConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Id")   return &_eep;
			if (nameList && name.empty()) *nameList = "Id";
			return 0; 
		}

		const Core::InstrumentId &getId() const { return _id; }
		Core::IdEeprom *findIdEeprom() { return &_idEp; }
		bool validId(Core::HWContext &hwc) {
			if (hwc.isSimMode()) return true;
			if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
			if (!_checkRegAccess(hwc)) { // 9656 not responsive, 
				_initialPwrOnState = false; // Cannot be initialPwrOnState.

				// Reload driver the last saved powerOn state.
				_plxFrontEnd.getPci().reloadPwrOnState(hwc);

				bool regOk = _checkRegAccess(hwc);
				if (!regOk) {
					_state = ConfigError;	// Cannot talk to 9656. We have a problem.
					_errMode = PlxAccess;
					return false;
				}
			}
			unsigned int bar2(_plxFrontEnd.getPci().getConfigSpace().rd32(0x18));
			if ((bar2 & 0xf) != 0) { // Board in prefetchable space, mark as a bad config.
				_state = ConfigError;
				_errMode = NeedReboot;
				unsigned char bar2Mode;
				_eep.read(hwc, 20, &bar2Mode, 1);
				if ((bar2Mode & 0xf) != 0) {
					bar2Mode &= ~0xf;	// Set back to 32bit non-prefetchable MemMapped space (0).
					_eep.write(hwc, 20, &bar2Mode, 1);
				}				// System needs to be rebooted to recover mode.
				return false; // Can not allow board to be detected otherwise system may hang.
			}
			_state = IsAlive; // Bus access is available the eeprom must exist.
			_errMode = AllOk;
			return true;
		}

		int getSlotId() const { return _slotId; }
		const std::string &getIndexName() const { return _indexName; }
		std::string getStateString(bool hwAccessOk) const {
			std::string str(InstrumentModule::getStateString(hwAccessOk));
			if (_errMode != AllOk)
				str+=((_errMode == NeedReboot)?", System needs reboot":", Instr not responding");
			return str;
		}

		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str<< "<DmdModule>"<< getName() << "</DmdModule>";
			else {
				if (!_indexName.empty()) 
					str<<getIndexName()<<":";
				str<<getName()
				   <<" PciID:"<<std::hex<<_plxFrontEnd.getPci().getPciId()
				   <<":"<<_plxFrontEnd.getPci().getDeviceID()<<std::dec;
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
		DmdBusConfig(const DmdBusConfig&);
		DmdBusConfig &operator=(const DmdBusConfig&);
	};

	DmdConfigurator _singletonSelf;
}


//---------------------------------------------------------------------------------
DmdConfigurator::DmdConfigurator() :
  Core::TesterBus::InstrConfigurator(InstrFactoryItf::configAreaName(), InstrFactoryItf::configAreaName()), 
	_realHW(false), _validConfig(false), imaSlotOffset( 0 ),
	_plugins(InstrFactoryItf::configAreaName()),
	_eventHandler(NULL)
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, "Diamond::DmdConfigurator multiple copies not allowed", "");

	// Load / get for the StarGen fabric. 
	// This will reload the fabric config after power-cycle when needed.
	// Assure DMD is set to a valid location if not already set.
	if (Cosmos::EnvAccess::getStr("DMD").empty())
		Cosmos::EnvAccess::putStr("/ltx/SiteConfig","DMD");
	const int STblSize(10);
	unsigned int preSTbl[STblSize], busSTbl[STblSize];
	memset(preSTbl,0,sizeof(preSTbl));
	memset(busSTbl,0,sizeof(busSTbl));
	unsigned int preSfType(ul_sfgetBusSeg(preSTbl)); // Must call twice incase power-reload needed.
	unsigned int dmdSfType(ul_sfgetBusSeg(busSTbl)); //  Second call results are valid for all situations.

	// If diff in two calls detected, cannot be initial system state. (When to save trigger).
	if ((dmdSfType == sf_error) || (preSfType != dmdSfType))
		_initialPwrOnState = false; // Cannot be initialPwrOnState.
	else 
		for(int i(0); i<STblSize; ++i) 
			if (preSTbl[i] != busSTbl[i]) {
				_initialPwrOnState = false; // Cannot be initialPwrOnState.
				break;
			}

	if (dmdSfType == sf_error) 
		return;					// No StarFabric, No diamond HW.

	int lowerBus((busSTbl[0]>>8) & 0xff);

	if (Cosmos::AutoLog::isActivated()) {
		std::cout<<" Diamond:";
		switch (dmdSfType) {
		case 1:  std::cout<<"D40"; break;
		case 2:  std::cout<<"Personal_L0"; break;
		case 3:  std::cout<<"Personal_L1"; break;
		case 4:  std::cout<<"D20"; break;
		case 5:  std::cout<<"D10"; break;
		case 6:  std::cout<<"D20-Bridge"; break;
		default: std::cout<<"**UnKnown("<<dmdSfType<<")**"; break;
		}
		if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
			std::cout<<" Tbl: {"<<std::hex;
			for(int i(0); i<STblSize; ++i)
				std::cout<<" "<<busSTbl[i];
			std::cout<<" };"<<std::dec;
		}
		std::cout<<" LowerBus="<<lowerBus<<std::endl;
	}

	std::ifstream dmdReader("/proc/pci_access");
	if (!dmdReader) return; // No reader, skip deviceMap build, we are on another system type or in Sim mode.

	int parseErr(0), tmpi(0);
	char buf[256];
	buf[0] = 0;
	while(true) { // Scan pci_access info for Diamond board and memory address info.
		if (!buf[0]) // Read next line.
			if (!dmdReader.getline(buf, sizeof(buf)))
				break;			// Done with input.

		DmdPciDevice::PciInfo rawPci;
		memset(&rawPci,0,sizeof(rawPci));
		if (sscanf(buf, "%d) %02x:%02x.%d %04x:%04x",
				   &tmpi,
				   (unsigned*)&rawPci.pci.bus,
				   (unsigned*)&rawPci.pci.slot,
				   &rawPci.pci.func,
				   (unsigned*)&rawPci.id.ven,
				   (unsigned*)&rawPci.id.dev) == 6) {
			rawPci.imaSlot = -(rawPci.pci.slot-15);
			if (rawPci.pci.bus != lowerBus) rawPci.imaSlot += 5;
			rawPci.imaSlot += imaSlotOffset;
			rawPci.parseIdx = _pciInfo.size();
			while(dmdReader.getline(buf, sizeof(buf))) {
				int bNum;
				unsigned int bAddr, bEnd;
				if (sscanf(buf, "%d: %x %x", &bNum, &bAddr, &bEnd) != 3) 
					break;		// Let outer loop pick it up.
				if(bNum < 0 || bNum > 5) { // Bad parse
					parseErr++;
					break;
				}
				rawPci.bar[bNum].addr = bAddr;
				rawPci.bar[bNum].size = bEnd-bAddr+1;
			}
			_pciInfo.push_back(rawPci);
		}
		else {
			parseErr++;
			buf[0] = 0; // Skip to next line.
		}
	}
	_realHW = !_pciInfo.empty(); // See if we are in a realHW mode.
}

DmdConfigurator::~DmdConfigurator()
{
	for(DeviceMap::iterator itr(_deviceMap.begin()), iEnd(_deviceMap.end()); itr != iEnd; ++itr)
		delete itr->second;

	for(auto itr(_unConfiguredModules.begin()), etr(_unConfiguredModules.end()); itr != etr; ++itr)
		delete itr->second;

	delete _eventHandler;
}

const Core::TesterBus::UserSystemTranslator &DmdConfigurator::getUserSystemTranslator() const
{
	return _dmdTranslator;
}

const std::string &DmdConfigurator::getSystemTypeName() const
{
	return _sysName;
}

bool DmdConfigurator::isValid() const
{   // If some tables exist we are valid.
	return !_deviceMap.empty();
}

bool DmdConfigurator::probe(bool simMode, Core::TesterBusIf::InstrumentIDMap const &simRef)
{
	if (!_deviceMap.empty()) // Already processed, do not re-do.
		return _validConfig;

	// The configurator runs with NO dependency on any DMD / UTL code. 
	//  The configurator fills the TesterBus InstrumentTable. 
	//  DMD/UTL then depend on TesterBus for access to this information.
	_validConfig = false;
	SimIdTable simIds;
	if (simMode && !simRef.empty() && _pciInfo.empty()) {
		// in sim, fill in legacy DMD offline config with passed in sim boards
		// but only include Diamond type instruments.
		for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()), iEnd(simRef.end()); itr != iEnd; ++itr) {
			int slot(_dmdTranslator.user2systemSlot(itr->first));
			// Do not include any null instrument info (negSlots) nor non Phoenix boards
			Core::InstrumentId const &instrID(itr->second);
			Cosmos::PooledString dName(instrID.getSystemDriverName().c_str());
			if (slot >= 0 && 
			    (InstrFactoryItf::getSilo().find(dName) || _plugins.find(dName, false))) {
				if (simIds.count(slot)) {
					std::ostringstream msg;
					msg << " Slot " << slot << " cannot contain both " << simIds[slot] << " and " << instrID << std::endl;
					COSMOS_THROW(Cosmos::RuntimeError, "DmdConfig::probe() Multiple board on a single slot not allowed", msg.str());
				}
				//std::cout << "DmdConfig: " << slot << ": " << instrID << std::endl;
				_pciInfo.push_back(DmdIdTranslator::convertToDmdPci(instrID, slot));
				simIds[slot] = &instrID;
			}
		}
	}
	if (_pciInfo.empty())	// No PciInfo = nothing to do.
		return false;

	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		_debugDumpTbl(log, _pciInfo);
	}

	// *First convert the PciTable to a list ordered by bus/slot/func address.
	for(unsigned int i(0); i < _pciInfo.size(); i++) {
		DmdPciDevice *dev(new DmdPciDevice(_pciInfo[i]));
		_deviceMap[dev->getPciId()] = dev;
	}
	std::string hdrName;
	if (!_realHW || simMode) hdrName="##DmdConfigurator-SimMode";
	else hdrName="**DmdConfigurator";
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log<<hdrName<<": NumInstr="<<_pciInfo.size()<<", processed="<<_deviceMap.size()
		   <<std::endl;
		for(DeviceMap::const_iterator itr(_deviceMap.begin()); itr != _deviceMap.end(); ++itr)
			if (itr->second->isValid())
				log<<"   "<<*itr->second<<std::endl;
	}

	if (_realHW) // Read powerOn restore conditions if they exist.
		Diamond::DmdPciDevice::initPowerOnState();

	// *Then create an instrument for each valid device.
	for(DeviceMap::const_iterator itr(_deviceMap.begin()); itr != _deviceMap.end(); ++itr)
		if (itr->second->isValid()) {
			_validConfig = true; // With at least one valid device, we have a valid config.
			_installDmdInstr(*itr->second, simIds);
		}

	if (_initialPwrOnState) { // If initialPowerOn state, save the current state for later restore.
		Core::HWContext hwc;
		std::ofstream outFile;
		DmdPciDevice::initPowerOnState(&outFile); // File given to open & truncate for save
		for(DeviceMap::const_iterator itr(_deviceMap.begin()); itr != _deviceMap.end(); ++itr)
			if (itr->second->isValid())
				itr->second->savePwrOnState(hwc, outFile);
	}

	return _validConfig;
}

void DmdConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (!instr)
			COSMOS_THROW(Cosmos::RuntimeError, "Diamond::DmdConfigurator::config Managed Instr not available", "");
		instr->getBus().busConfig(cmode);
	}
}

void DmdConfigurator::init()
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) instr->getBus().busInit();
	}
	Core::Instrument *inst (iTbl.getInstrument(9));
	if (inst)
		_sysId = inst->getId().serialNum(); 
}

void DmdConfigurator::powerOnReset(Core::HWContext &hwc)
{
	Cosmos::MicroSecDelay accumDelay(hwc.usDelay());
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) {
			Core::HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay); // Each instr runs with initialized delay.
			instr->getBus().validId(hwc); // Refresh driver (which re-probes/sets-up Pci devices).
			instr->powerOnReset(hwc);
		}
	}
	hwc.usDelay() |= accumDelay;	// Return with accumulated delay from (longest) instrument.
}

void DmdConfigurator::identifyInstrumentDrivers()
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

//----------------------------------------------------------------------------------- 
//----------------------------------------------------------------------------------- 
void DmdConfigurator::_installDmdInstr(Diamond::DmdPciDevice &instrPci, const SimIdTable simIds)
{
	int slot(instrPci.getImaSlot());
	const Core::InstrumentId *simId(0);
	const SimIdTable::const_iterator sItr(simIds.find(slot));
	if (sItr != simIds.end()) simId = sItr->second;

	// Create a DmdConfiger to read the IdEeprom.
	std::stringstream idxName;
	idxName<<"Slot"<<slot;
	DmdBusConfig *cfgr(new DmdBusConfig(instrPci,slot,idxName.str())); 
	Core::Instrument *instr(_createInstrument(*cfgr, instrPci, simId));
	if (instr) {
		delete cfgr; // Configer no longer needed, let instrument take over.
		instr->registerIndexName(idxName.str());
		Core::TesterBus::InstrumentTable::getInstrumentTable().add(slot, instr);
		_managedInstrs += slot;
		std::cout << "  Created Instrument:" << *instr << std::endl;
	}
	else {
		// Unknown instrument, add to unconfigured table so CMI can see it to program eeprom.
		_initialPwrOnState = false; // Cannot be initialPwrOnState.
		_unConfiguredModules[slot] = cfgr;
		std::cout<<"  Created unconfigured module for Slot["<<slot<<"]: "<<*cfgr<<std::endl;
	}
}

// Given a module (light-weight) BusConfig object, read Id and create the instrument.
Core::Instrument *DmdConfigurator::_createInstrument(Core::InstrumentModule &mod, 
													 Diamond::DmdPciDevice &instrPci,
													 const Core::InstrumentId *simId)
{
	Core::HWContext hwc;
	if (!mod.validId(hwc)) { // Dmd Id not accessable.
		std::cout<<" DmdConfig: "<<mod.getName()<<" not communicating: ";
		mod.isAlive(hwc, &std::cout); // Print stateName to output.
		std::cout<<std::endl;
		return 0;
	}
	Core::IdEeprom *idEep(mod.findIdEeprom());
	if (!idEep) { // Not expected but handle anyway.
		std::cout<<" DmdConfig: "<<mod.getName()<<", Null IdEeprom"<<std::endl;
		return 0;
	}
	const Core::InstrumentId *instId(simId);
	if (!mod.findIdEeprom()->updateInstrId(hwc)) {
		if (!simId) {
			std::cout<<" DmdConfig: "<<mod.getName()<<", Empty IdEeprom"<<std::endl;
			return 0;
		}
		if (!hwc.isSimMode())
			std::cout<<" DmdConfig: "<<mod.getName()<<", using simId: "<<simId<<std::endl;				

	}
	else instId = &mod.findIdEeprom()->getId();

	std::string idName(instId->getSystemDriverName());
	if (instId->getSystemDriverName() != instId->getFullName()) 
		idName += ", Id="+instId->getFullName();

	// Valid IdEeprom detected.
	//  Try to create the instrument instance 
	//  First, see if we have an instrument factory for this instrument name
	Cosmos::PooledString dName(instId->getSystemDriverName().c_str());
	InstrFactoryItf *factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName)));

	if (!factory || factory->pluginPath().empty()) { // Try loading plugin if factory not already available.
		bool err(true);
		try { // Also if no pluginPath, re-dlload the pluging.
			// Loaded instrument plugin, try finding instrument instance again
			if (_plugins.find(dName, true))
				factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(dName));
			err = false;
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***DmdConfig: Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***DmdConfig: Std::Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***DmdConfig: Unknown-Exception detected loading factory "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();
		if (err) 
			return 0;
	}
	// Finally return the created instrument.
	Core::Instrument *instr(0);
	if (factory) {
		try {
			instr = factory->create(*instId, instrPci);
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***DmdConfig: Exception detected creating instrument "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***DmdConfig: Std::Exception detected creating instrument "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***DmdConfig: Unknown-Exception detected creating instrument "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	else
		std::cout <<"**Error: Could not load instrument plugin, unknown instrument name : "
				  <<idName<<std::endl;
	return instr;
}

void DmdConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, std::string const &offsIn)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str << offsIn << "<Configurator>";
		if ((int) flgs & Core::ConfigDisplay::Id) {
			str << name() << "<Mode>" << ((inSimMode()) ? "Sim" : "Real") << "</Mode>" << std::endl << offsIn;
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
			str << name() << std::endl << offsIn << "</Configurator>" <<std::endl;
		return;
	}
	std::string offs(offsIn);
	if ((int) flgs & Core::ConfigDisplay::Id) {
		str << offs << name() << "  " << ((inSimMode()) ? "Sim" : "Real") << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & Core::ConfigDisplay::Name) {
		str << offs << name() << std::endl;
		offs += "  ";
	}

	if ((int) flgs & Core::ConfigDisplay::Extra) {
		str << offs << "List of instruments.\n"
			<< offs << " VenID   DevID Bus Slot Sbus\n"
			<< offs << "----------------------------\n";
		for(DeviceMap::const_iterator itr(_deviceMap.begin()); itr != _deviceMap.end(); ++itr) {
			DmdPciDevice const *const pci(itr->second);
			str << offs << std::hex << std::setfill('0')
				<<   "0x" <<std::setw(4) << pci->getVendorID()
				<< "  0x" <<std::setw(4) << pci->getDeviceID() << std::setfill(' ') << std::dec
				<< std::setw(4) << pci->getBus()
				<< std::setw(5) << pci->getSlot() << std::endl;
		}
	}
}


// Create / return the system eventHandler (singleton).
Core::TesterBus::EventHandler *DmdConfigurator::createEventHandler()
{
    if (_eventHandler == NULL)
        _eventHandler = new DmdEventHandler();

    return _eventHandler;
}
