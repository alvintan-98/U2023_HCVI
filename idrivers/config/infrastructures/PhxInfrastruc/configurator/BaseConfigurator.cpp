/*************************************************************************\
* (c) Copyright 2020-2022, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "BaseConfigurator.h"
#include "testerbus/manager/InstanceTable.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiBroadcastBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/ImaEventFabric.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/RemoteServerFabric.h"
#include "core/instrument_generic/pci/PlxSwitch.h"
#include "core/instrument_generic/spi/SpiEeprom.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>
#include <signal.h>
#include "stgcore/licensing/client/Licensing.h"
#include "registers/CPIN_ONLY.h"

using namespace LTXC;
using Phoenix::BaseConfigurator;

namespace {
	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());

	// This class provides a simulated configuration space for use when no hardware is present
	Phoenix::InstrumentPciFabric _defaultSlotFabric;

	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------
	COSMOS_DEFINE_EXCEPTION(HwRegSegV, Cosmos::RuntimeError)
	void hwRegSegVHandler(int) {
		COSMOS_THROW(HwRegSegV, "Phoenix::BaseConfigurator SegV detected", "");
    }

	//-----------------------------------------------------------------------------
	// Light weight objects used to help the config Process.
	class CpiBusConfig : public Core::InstrumentModule {
		class ConfigBus : public Phoenix::CpiRegBus {
			const std::string &_idxName;
		public:
			ConfigBus(const std::string &ixn, int seg, Phoenix::InstrumentPciFabric &pci):
				CpiRegBus(_nullIInfo,seg,pci, XDB::RegisterTable::nullTable()), _idxName(ixn) {}
			~ConfigBus() {}
			std::string getName(bool fullPath) const {
				if (fullPath) return _idxName+"."+CpiRegBus::getName(false);
				return CpiRegBus::getName(false);
			}
		private:
			ConfigBus(const ConfigBus&);
			ConfigBus &operator=(const ConfigBus&);
		};
					  
		// Object for CPI programming access
		// _state:  Instantiated == state in sim-mode always.
		//          NonExistent  == PCI device does not exist for CPI.
		//                           CPU needs reboot.  FPGA may or may not be loaded.
		//          NeedsFpga    == PCI device exists but FPGA not responding.
		//          ConfigError  == CPI not responding.
		//          Configured   == intermediate config state.
		//          IsAlive      == CPI is responding.
		//  State is established by the validId method.
		//       validId(..): true == IsAlive + ID eeprom info is valid.
		const std::string _indexName;
		const std::string _cfgName;
		Core::SPI_FlashX25 _codeFlash;
		Phoenix::CpiFpga _cpiFpga; // Our Fpga.
		// Items for IdEeprom access.
		Phoenix::InstrumentPciFabric _localFabric; 
		Phoenix::InstrumentPciFabric &_pciFabric; 
		ConfigBus _cpiSeg0;
		ConfigBus _cpiSeg1;
		Core::RegisterBus &_seg0Bus;
		Core::RegisterBus &_seg1Bus;
		Cosmos::Mutex _i2cMutex;
		Phoenix::CpiI2c _i2cPort;
		Core::I2C_EepromT1 _eep; // Visible via the I2cPort.
		Core::IdEeprom _idEep;
		Core::InstrumentId _id;
		int _slotId;

		bool _checkRegAccess(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(_seg0Bus); // Write/Read Seg0 diag reg common to all CPI's
			reg.write(CPIN_ONLY::SEG0::CPIN::SEG_DIAG, 0x53535353);
			unsigned int rev1 = reg.read(CPIN_ONLY::SEG0::CPIN::FPGA_REV);
			unsigned int dbg1 = reg.read(CPIN_ONLY::SEG0::CPIN::SEG_DIAG);
			reg.write(CPIN_ONLY::SEG0::CPIN::SEG_DIAG, 0xacacacac);
			unsigned int rev2 = reg.read(CPIN_ONLY::SEG0::CPIN::FPGA_REV);
			unsigned int dbg2 = reg.read(CPIN_ONLY::SEG0::CPIN::SEG_DIAG);
			if (dbg1 == dbg2) return false; // Non responsive bus.
			// Some activity is occuring for this to work.
			if (rev1 == rev2) { // assume we have a good rev read.
				unsigned int pureRev(rev1 & (CPIN_ONLY::SEG0::CPIN::FPGA_REV_MAJOR | 
											 CPIN_ONLY::SEG0::CPIN::FPGA_REV_MINOR));
				setFpgaDesignRev(_cpiFpga, rev1, pureRev);
			}
			return true;
		}
	public:
		CpiBusConfig(Phoenix::InstrumentPciFabric &instrPci, 
			     Phoenix::ClaimablePciDevice *rawPci, int slotId, const std::string &ixn="", int codeFlashSize=0x800000):
			InstrumentModule(_nullIInfo, "GenericCPI"), 
			_indexName(ixn.empty()?instrPci.getIndexName():ixn), 
			_cfgName("PhxConfig:"+_indexName),
			_codeFlash(_nullIInfo, "CodeFlash", instrPci.getCpiLoadPort().getSpiBus(), codeFlashSize, 256, 5), // Limit to 5MHz speed.
			_cpiFpga(_nullIInfo, instrPci.cpiFpgaName(), _codeFlash, instrPci.getCpiLoadPort()),
			_localFabric(rawPci), 
			_pciFabric(rawPci?_localFabric:instrPci),
			_cpiSeg0(_cfgName,0,_pciFabric),
			_cpiSeg1(_cfgName,1,_pciFabric),
			_seg0Bus(_cpiSeg0.registerToBusManager()),
			_seg1Bus(_cpiSeg1.registerToBusManager()),
			_i2cMutex(__FILE__),
			_i2cPort(_i2cMutex, 0, "I2c_0", _seg1Bus), 
			_eep(_nullIInfo, "InstrId", _i2cPort, 0, 8192, 32),
			_idEep(new Phoenix::CpiIdEep(_nullIInfo, Phoenix::CpiIdEep::InstrId, _eep)),
			_slotId(slotId)
		{
			if (!rawPci)
				registerFpga(_cpiFpga); // Register our Fpga to our module.
			
			_idEep.registerId(_id);
			// No bar space indicates no Pci entry exists. 
			//  CPU needs to be rebooted to create PCI device entry for the CPI.
			if (!_pciFabric.getCpiDevice().getBarSize(0)) {
				_state = NonExistent;
			}
		}
		~CpiBusConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Code") return &_codeFlash;
			if (_state != NonExistent) {
				if (tok == "Id")  return &_eep;
				if (nameList && name.empty()) *nameList = "Code,Id";
			}
			else if (nameList && name.empty()) *nameList = "Code"; // Id only visible if device exists.
			return 0; 
		}

		const Core::InstrumentId &getId() const { return _id; }
		Core::IdEeprom *findIdEeprom() { 
			if (_state == NonExistent) return 0;
			return &_idEep;
		}
		bool validId(Core::HWContext &hwc) { 
			if (hwc.isSimMode()) return true;
			if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.

			__sighandler_t priorHdnlr(signal(SIGSEGV, hwRegSegVHandler));
			bool accessOk(false);
			try {
				bool regOk(_checkRegAccess(hwc));
				bool reflashed(false);
				if (!regOk) { // CPIn not responsive, 
					if (_state != Instanciated) {
						// If we are not a fresh instanciation, refresh driver (which re-probes/sets-up Pci devices).
						Phoenix::ClaimablePciDevice::refreshDriver();
						regOk = _checkRegAccess(hwc);
					}
					if (!regOk && !getCodeFlash().isAvailable(hwc)) // Do not try to bring back to life,
						_state = NonExistent; // Board has been removed from system without reboot.
					else if (!regOk && (_state != NeedsFpga)) { // CPI reload from flash if not already tried.
						std::cout<<"+++PhxConfig: reflashing non-responsive CPI @ "<<*this<<std::endl;
						_pciFabric.getCpiLoadPort().triggerLoad(hwc);
						hwc.usDelay() |= _cpiFpga.getLoadDelay();
						hwc.usDelay() |= 3500000; 
						hwc.usDelay().wait(); // Wait for reload, the have driver refresh info.
						Phoenix::ClaimablePciDevice::refreshDriver();
						reflashed = true;
						regOk = _checkRegAccess(hwc);
					}
					if (!regOk && (_state != NonExistent)) 
						_state = NeedsFpga;	// Cannot talk to CPI, it needs to be reloaded.
				}
				if (regOk) {
					_state = IsAlive; // CPI module is alive.
					// Reg access ok, check for Eeprom existence.
					accessOk = _eep.isAvailable(hwc);
					if (accessOk && !reflashed) {
						try {  // Try to access eeprom to see if I2C-DMA access is usable.
							unsigned char dmyDat[8];
							_eep.read(hwc, 0, dmyDat, sizeof(dmyDat));
						}
						catch(...) {
							std::cout<<"+++PhxConfig: reflashing dma locked up CPI @ "<<*this<<std::endl;
							_pciFabric.getCpiLoadPort().triggerLoad(hwc);
							hwc.usDelay() |= _cpiFpga.getLoadDelay();
							hwc.usDelay() |= 3500000; 
							hwc.usDelay().wait(); // Wait for reload, the have driver refresh info.
							Phoenix::ClaimablePciDevice::refreshDriver();
							regOk = _checkRegAccess(hwc);
						}
					}
				}
			}
			catch (HwRegSegV &e) {
				std::cout<<"**** Cpi-Seg1 Id access error, slot"<<_slotId
						 <<": "<<e.getErrorData().getSummary()<<std::endl;
				accessOk = false;
			}
			catch (Cosmos::BaseException &e) {
				std::cout<<"**** Id access error, slot"<<_slotId
						 <<": "<<e.getErrorData().getSummary();
				if (!e.getErrorData().getDetail().empty())
					std::cout<<" "<<e.getErrorData().getDetail();
				std::cout<<std::endl;
				accessOk = false;
			}
			catch (std::exception &e) {
				std::cout<<"**** Id error, slot"<<_slotId<<": "<<e.what()<<std::endl;
				accessOk = false;
			}
			catch (...) {
				std::cout<<"**** Id error, slot"<<_slotId<<std::endl;
				accessOk = false;
			}
			Cosmos::BaseException::clearException();
			signal(SIGSEGV, priorHdnlr);
			return accessOk;
		}

		Core::SPI_FlashX25 &getCodeFlash() { return _codeFlash; }
		unsigned int getCodeDevId() { return _codeFlash.getDeviceId(); }
        void findCpiTypeName(Core::HWContext &hwc) { _cpiFpga.findOTPName(hwc); }

		int getSlotId() const { return _slotId; }
		const std::string &getIndexName() const { return _indexName; }
		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str<< "<CpiModule>"<< getName() << "</CpiModule>";
			else {
				if (!_indexName.empty()) 
					str<<getIndexName()<<":";
				if ((int)_pciFabric.getCpiDevice().getPciId() != _slotId)
					str<<"Slot["<<_slotId<<"]:";
				str<<getName();
				if ((int)_pciFabric.getCpiDevice().getPciId() == _slotId)
					str<<" PciID:"<<std::hex<<_pciFabric.getCpiDevice().getPciId()
					   <<":"<<_pciFabric.getCpiDevice().getDeviceID()<<std::dec;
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
                else
                    str<<" = "<<_cpiFpga.getName();
			}
		}
	private: // Disallow copies of any kind.
		CpiBusConfig(const CpiBusConfig&);
		CpiBusConfig &operator=(const CpiBusConfig&);
	};

	//-----------------------------------------------------------------------------
	class PlxSwitchBusConfig : public Core::InstrumentModule {
		Core::PlxSwitch _busDevice;
		Core::PlxSwitch::CfgEeprom _eep;
		Core::IdEeprom     _idEp;
		Core::InstrumentId _modId;
	public:
		PlxSwitchBusConfig(Core::PciDevice &pci):
			InstrumentModule(_nullIInfo, "PlxSwitch"),
			_busDevice(&pci),
			_eep(_nullIInfo, 16384, _busDevice),
			_idEp(new Core::EepromSection(_eep, (_eep.getName()+":Id"), 
										  _eep.getSize()-2048, 2048))
		{
			_idEp.registerId(_modId);
		}
		~PlxSwitchBusConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		const Core::InstrumentId &getId() const { return _modId; }
		Core::IdEeprom *findIdEeprom() { return &_idEp; }
		bool validId(Core::HWContext &hwc) { return !_eep.hasError(hwc); }
		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (tok == "Config") return &_eep;
			if (nameList && name.empty()) *nameList = "Config";
			return 0; 
		}

		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str << "<PciModule>"
					<< getName()
					<< "</PciModule>";
			else {
				const Core::PlxSwitch::PortDataTable &ptbl(_busDevice.getConfigPorts());
				str << getName()
					<<" PciID:"<<std::hex<<_busDevice.getPci().getPciId()
					<<", VenID:"<<_busDevice.getPci().getVendorID()
					<<_busDevice.getPci().getDeviceID()<<std::dec;
				if (ptbl.empty()) 
					str<<", no ports configured";
				else {
					str<<", PortTbl["<<ptbl.size()<<"]";
					for(Core::PlxSwitch::PortDataTable::const_iterator itr(ptbl.begin()); 
						itr != ptbl.end(); ++itr)
						str<<" P"<<itr->first<<"="<<itr->second;
				}
			}
		}
	private: // Disallow copies of any kind.
		PlxSwitchBusConfig(const PlxSwitchBusConfig&);
		PlxSwitchBusConfig &operator=(const PlxSwitchBusConfig&);
	};
}

BaseConfigurator::BaseConfigurator(Cosmos::PooledString &name1, Cosmos::PooledString &name2, const std::string &sysName) :
        Core::TesterBus::InstrConfigurator(name1, name2),
	_validConfig(false), _deviceMap(0), _eventFabric(0),
	_plugins(Cosmos::PooledString(name().c_str())), 
        _sysName(sysName), // Default system type is Diamondx.
    _dmdx(false) // Don't know yet if we found an IMA switch
{
}
BaseConfigurator::~BaseConfigurator()
{
	for(unsigned int imaIdx(0); imaIdx < _imaTable.size(); ++imaIdx)
		delete _imaTable[imaIdx];
	for(ModuleMap::const_iterator itr(_unConfiguredModules.begin()); itr != _unConfiguredModules.end(); ++itr)
		delete itr->second;
	}

bool BaseConfigurator::isValid() const
{
	// If some tables exist we are valid.
	return (_deviceMap != 0) && (!_imaTable.empty() || !_deviceMap->empty() || !_unConfiguredModules.empty());
}

bool BaseConfigurator::isSystem() const 
{ // Return true if we have a valid system config.
	return _validConfig | _dmdx; 
}

bool BaseConfigurator::inSimMode()
{
	return !CpiDevTree::Reference().isSystemDriver();
}

//----------------------------------------------------------------------------------- 
Phoenix::ImaEventFabric &BaseConfigurator::_getEventFabric()
{
	if (_eventFabric) return *_eventFabric;
	std::string detail;
	if (!isSystem()) detail= "Not system configurator";
	else             detail= "Invalid system setup";
	COSMOS_THROW(Cosmos::RuntimeError, 
				 ("Phoenix::BaseConfigurator ImaEventFabric not available."), detail);
}

Core::TesterBus::EventHandler *BaseConfigurator::createEventHandler()
{
	return &_getEventFabric().getHandler();
}

double BaseConfigurator::getMasterClockFreq()
{
	return _getEventFabric().getClkRefFreq();
}

int64_t BaseConfigurator::getMasterClockTicks()
{
	return _getEventFabric().getClkRefTicks();
}

double BaseConfigurator::establishSystemClockFreq(double reqFreq)
{
	return /* actFreq */ _getEventFabric().validateClkRefFreq(reqFreq);
}

void BaseConfigurator::setMasterClockFreq(double freq, int64_t ticks)
{
	_getEventFabric().setClkRefFreq(freq, ticks);
}

void BaseConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr)
			instr->getBus().busConfig(cmode);
		else
			COSMOS_THROW(Cosmos::RuntimeError, 
						 "Phoenix::BaseConfigurator::config Managed Instr not available", "");
	}
}

void BaseConfigurator::init()
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) instr->getBus().busInit();
	}

	Core::Instrument *inst ( iTbl.getInstrument(31));
	if (inst) {
		_sysId = inst->getId().serialNum(); 
		if (!inst->getId().swDriver().empty())
			_sysName = inst->getId().swDriver();
	}
}

//------------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------------
namespace {
    // RegisterBus Broadcast support to setup PCIe Multicast on the THCTL/Backplane PCIe-Switch(s)
    typedef std::vector<Phoenix::ClaimablePciDevice*> DevList; // front is root, back is leaf-Slot PciDevice.
    const DevList &getDevList(Phoenix::ClaimablePciDevice &cpiDev, DevList &dList) {
        DevList buildList;
        const Phoenix::ClaimablePciDevice::PciMap &pciMap(Phoenix::CpiDevTree::Reference().getSystemMap());
        for(Phoenix::ClaimablePciDevice *curDev(&cpiDev), *nxtDev(0); curDev != 0; curDev = nxtDev, nxtDev = 0) {
            buildList.push_back(curDev);
            for(auto const &elem : pciMap)
                if (elem.second->getSBus() == curDev->getBus()) {
                    nxtDev = elem.second;
                    break;
                }
        }
        dList.clear();
        while(!buildList.empty()) {
            dList.push_back(buildList.back());
            buildList.pop_back();
        }
        return dList;
    }

    void printDevList(std::ostream &str, const DevList &dList) {
        const char *sep="";
        str<<std::hex;
        for(auto dev : dList) {
            str<<sep<<dev->getBus();
            if (dev->getSlot())
                str<<"."<<std::setw(2)<<std::left<<dev->getSlot()<<std::right;
            if (dev->getBarSize(0)) {
                str<<" "<<dev->getName()<<":[";
                const char *sep1="";
                for(int i(0); i < 6; ++i, sep1=",") {
                    if ((i == 1) && (dev->getBarSize(1) == 0)) break;
                    str<<sep1<<dev->getConfigSpace().rd32(0x10+i*4)<<":"<<dev->getBarSize(i);
                }
                str<<"]";
            }
            sep=" / ";
        }
        str<<std::dec<<std::endl;
    }

    //--------------------------------------------------------------------
    typedef std::map<int, DevList> SlotDevList;
    struct MultiCastSection {
        Phoenix::CPInativeModule *_parCpi;    // Parent CPI for this space.
        Phoenix::PciFabric       *_pciFabric; // Parent Fabric module for this space.
        Cosmos::ulong64   _mcastBase;  // Multicast Base address and (bits 0:5) McIndex position
        int               _pciId;      // Parent PCI:Bus.Slot.Func:ID
        int               _mcastSpace; // Multicast space available to use.
        int               _maxElem;    // Max element size, starts with min MC GroupIndex size = 256kBytes.
        Cosmos::BitMask   _mcSlots;    // MultiCast mapped slots.
        Cosmos::BitMask   _cfgSlots;   // All configured slots in this PciID Tree.
        std::vector<Cosmos::BitMask> _multiCast; // multiCast[grpId] = Slots for MultiCast group

        MultiCastSection(): _parCpi(0), _pciFabric(0), _mcastSpace(-1), _pciId(0), _mcastBase(0), _maxElem(0x40000) {}

        //--------------------------------------------------------------------
        union u64Splitter {
            Cosmos::ulong64 whole;
            unsigned        ival[2];
            u64Splitter(Cosmos::ulong64 i=0): whole(i) {}
        };
        
        //--------------------------------------------------------------------
        struct McCtlNode { // MulticastControlNode: program information.
			friend std::ostream &operator<<(std::ostream &os, const McCtlNode &rhs) {
                os<<"PciId:"<<std::hex<<rhs.pciId<<":"<<rhs.rBus->getName()
                  <<"["<<rhs.mcOffs<<"]:"<<(rhs.active==None?"None":rhs.active==UpStm?"UpStrm":"DnStrm")
                  <<":Overlay="<<rhs.ovBase<<":GroupIds="<<std::dec<<rhs.grpIds;
                return os;
            }
            Core::RegisterBus *rBus; // Bus access object to the data.
            int pciId;               // PciBus id data belongs to.
            enum { None, UpStm, DwStm} active; // Activate mode: none = notactive, 
            unsigned mcOffs;         // Address offset to MultiCast data in regBus.
            Cosmos::ulong64 ovBase;  // Overlay base address and (bits 0:6) pass-thru window size.
            Cosmos::BitMask grpIds;  // What groupIds to recieve MCast data on this PciBusId.
            McCtlNode(): rBus(&Core::RegisterBus::getNullBus()), pciId(0), active(None), mcOffs(0xe00), ovBase(0) { }

            enum { // PCIe Multicast registers address from mcOffs position in PCI extended config space.
                MCST_CAPID = 0x00,
                MCST_CSR   = 0x04,
                MCST_BAR0  = 0x08,
                MCST_BAR1  = 0x0C,
                MCST_RCV0  = 0x10,
                MCST_RCV1  = 0x14,
                MCST_BLKA0 = 0x18,
                MCST_BLKA1 = 0x1C,
                MCST_BLKU0 = 0x20,
                MCST_BLKU1 = 0x24,
                MCST_OVBAR0= 0x28,
                MCST_OVBAR1= 0x2C 
            };

            void disable(Core::Register &reg) const {
                reg.setRegisterBus(*rBus);
                reg.setOffs(mcOffs);
                reg.write(MCST_CSR, 0); // Disable MCast 
            }
            void enable(Core::Register &reg, unsigned numGrps) const {
                if ((active == None) || (numGrps == 0)) return;
                reg.setRegisterBus(*rBus);
                reg.setOffs(mcOffs);
                reg.write(MCST_CSR, 0x80000000 | (((numGrps-1) << 16) & 0x3f0000)); // Enable MCast 
            }
            void setup(Core::Register &reg, Cosmos::ulong64 mcBas) const {
                if (active == None) return;
                reg.setRegisterBus(*rBus);
                reg.setOffs(mcOffs);
                u64Splitter split(mcBas);
                reg.write(MCST_BAR0, split.ival[0]); // Set multiCast base addr
                reg.write(MCST_BAR1, split.ival[1]);
                if (active == UpStm) {
                    reg.write(MCST_RCV0,  0); // No recieve on upstream port.
                    reg.write(MCST_RCV1,  0);
                    reg.write(MCST_BLKA0, 0); // No block All on upstream port.
                    reg.write(MCST_BLKA1, 0);
                    reg.write(MCST_BLKU0, 0); // No block Untrans on upstream port.
                    reg.write(MCST_BLKU1, 0);
                }
                else { // Downstream
                    u64Splitter split(grpIds.extract(0));
                    reg.write(MCST_RCV0, split.ival[0]); // Set recieve groupIds.
                    reg.write(MCST_RCV1, split.ival[1]);
                    split.whole = ovBase;
                    reg.write(MCST_OVBAR0, split.ival[0]); // Set overlay base addr
                    reg.write(MCST_OVBAR1, split.ival[1]);
                }
            }
            bool check(Core::Register &reg, Cosmos::ulong64 mcBas, unsigned numGrps) const {
                reg.setRegisterBus(*rBus);
                reg.setOffs(mcOffs);
                unsigned mcCsr(reg.read(MCST_CSR));
                if ((mcCsr & 0x80000000) != 0) { //HW has mcast activated for this node.
                    if (active == None) return false; // Node not expected to be active.
                    if ((((mcCsr >> 16) & 0x3f)+1) != numGrps) return false;
                    u64Splitter split;
                    split.ival[0] = reg.read(MCST_BAR0); // Read multiCast base addr
                    split.ival[1] = reg.read(MCST_BAR1);
                    if (split.whole != mcBas) return false;
                    if (active == UpStm) {
                        split.ival[0] = reg.read(MCST_BLKA0); // Read BlockAll mask (upStream).
                        split.ival[1] = reg.read(MCST_BLKA1);
                        if (split.whole != 0) return false; // Block all not used.
                        split.ival[0] = reg.read(MCST_BLKU0); // Read BlockUntranslated (upStream).
                        split.ival[1] = reg.read(MCST_BLKU1);
                        if (split.whole != 0) return false; // Block untranslated not used.
                    }
                    else {
                        split.ival[0] = reg.read(MCST_RCV0); // Read Recieve idMask
                        split.ival[1] = reg.read(MCST_RCV1);
                        if (split.whole != grpIds.extract(0)) return false;                    
                        split.ival[0] = reg.read(MCST_OVBAR0); // Read Overlay setup.
                        split.ival[1] = reg.read(MCST_OVBAR1);
                        if (split.whole != ovBase) return false;
                    }
                }
                else if (active != None) return false; // Not active but expected to be active.

                return true; // Data matches.
            }
            void dumpHw(std::ostream &ost, Core::Register &reg) const {
                reg.setRegisterBus(*rBus);
                reg.setOffs(mcOffs);
                unsigned mcCap(reg.read(MCST_CAPID));
                unsigned mcCsr(reg.read(MCST_CSR));
                u64Splitter mcBar;
                u64Splitter mcRcv;
                u64Splitter mcBkA;
                u64Splitter mcBkU;
                u64Splitter mcOvy;
                mcBar.ival[0] = reg.read(MCST_BAR0);
                mcBar.ival[1] = reg.read(MCST_BAR1);
                mcRcv.ival[0] = reg.read(MCST_RCV0);
                mcRcv.ival[1] = reg.read(MCST_RCV1);
                mcBkA.ival[0] = reg.read(MCST_BLKA0);
                mcBkA.ival[1] = reg.read(MCST_BLKA1);
                mcBkU.ival[0] = reg.read(MCST_BLKU0);
                mcBkU.ival[1] = reg.read(MCST_BLKU1);
                mcOvy.ival[0] = reg.read(MCST_OVBAR0);
                mcOvy.ival[1] = reg.read(MCST_OVBAR1);

                ost<<" MCSetup:PciId"<<std::hex<<pciId<<"["<<mcOffs<<"]"
                   <<(active==UpStm?"U":"D")
                   <<"="<<mcCap<<","<<mcCsr<<","<<mcBar.whole
                   <<","<<mcRcv.whole<<","<<mcBkA.whole<<","<<mcBkU.whole
                   <<"="<<mcOvy.whole<<std::dec<<std::endl;
            }
        };
        std::map<int, McCtlNode> _mcSetupTbl; // Table of what to program for each PCI Id.
        //--------------------------------------------------------------------

        void processSection(Core::Register &reg, const SlotDevList &slotList) {
            { // Set mcastBase
                reg.setRegisterBus(_parCpi->getRegisterBus("CpiCfgBus"));
                _mcastBase = reg.read(0x24); // Read Bar5 assigned address space.
                Cosmos::BitMask pwrCvt;
                pwrCvt=_maxElem;
                if (pwrCvt.isSingle()) _mcastBase |= (pwrCvt.first() & 0x3f);
            }
            // Build _mcSetupTbl for all our multicast slots.
            for(unsigned grpId(0); grpId < _multiCast.size(); ++grpId)
                for(auto bItr(_multiCast[grpId].begin()); !bItr.atEnd(); ++bItr) {
                    auto dList(slotList.find(*bItr));
                    if (dList == slotList.end()) continue; // Crash protect. Should never happen.

                    { // Look at topNode in list.  This will always be the UpStream port for the Fabric section we are in.
                        Phoenix::ClaimablePciDevice *dev(dList->second.front());
                        McCtlNode &mcNode(_mcSetupTbl[dev->getPciId()]); // Assure top node is UpStream
                        mcNode.grpIds += grpId;
                        if (!mcNode.pciId) { // First access, fill in data.
                            mcNode.pciId  = dev->getPciId();
                            mcNode.active = McCtlNode::UpStm; 
                            Phoenix::PciFabric::ConfigSpaceAccess cfgAccess(_pciFabric->locateConfigSpace(*dev));
                            if ((cfgAccess.rBus == 0) || (cfgAccess.mcOffs == 0)) continue; // Crash protect, should never happen.
                            mcNode.rBus   = cfgAccess.rBus;
                            mcNode.mcOffs = cfgAccess.mcOffs;
                        }
                    }

                    Cosmos::ulong64 mcOverlay(0); // Establish the overlay address / range.
                    { // Look at CPI device. This will always be the last device in the list.
                        Phoenix::ClaimablePciDevice *dev(dList->second.back());
                        if (!dev->isCPI()) continue; // Crash protect, should never happen.
                        Phoenix::PciFabric::ConfigSpaceAccess cfgAccess(_pciFabric->locateConfigSpace(*dev));
                        if (cfgAccess.rBus == 0) continue; // Crash protect, should never happen.

                        // Read the Base address of the broadcast space.
                        reg.setRegisterBus(*cfgAccess.rBus);
                        reg.setOffs(cfgAccess.offs);
                        Cosmos::ulong64 mcBase(0);
                        unsigned barSize(dev->getBarSize(5));
                        if (barSize != 0) mcBase = reg.read(0x24); // Read BAR5 base address from the HW.
                        else {
                            barSize = dev->getBarSize(1);
                            mcBase  = reg.read(0x14); // Read BAR1 base address from the HW.
                        }
                        if (reg.isSimMode()) mcBase = 0xff800000;
                        Cosmos::BitMask overlaySize;
                        overlaySize = barSize; // Use bitMask to convert to powerOf2 (bit position).
                        if (overlaySize.isSingle() && ((mcBase & 0xfff) == 0) && (mcBase != 0))
                            mcOverlay = mcBase | (overlaySize.first() & 0x3f); // Set overlaySize as a power of 2.
                        else continue; // Crash protect, should never happen.
                    }

                    for(int i(dList->second.size()-1); --i >= 1; ) { // Walk from CPI to UpStream node, skipping CPI & Top.
                        Phoenix::ClaimablePciDevice *dev(dList->second[i]);
                        Phoenix::PciFabric::ConfigSpaceAccess cfgAccess(_pciFabric->locateConfigSpace(*dev));
                        if (!cfgAccess.rBus || !cfgAccess.mcOffs)
                            continue; // Not a device we can update, skip to next.

                        McCtlNode &mcNode(_mcSetupTbl[dev->getPciId()]);
                        if (!mcNode.pciId) { // First access, fill in data.
                            mcNode.pciId  = dev->getPciId();
                            mcNode.active = dev->getBarSize(0)?McCtlNode::UpStm:McCtlNode::DwStm;
                            mcNode.rBus   = cfgAccess.rBus;
                            mcNode.mcOffs = cfgAccess.mcOffs;
                            mcNode.ovBase = mcOverlay;
                        }
                        mcNode.grpIds += grpId;
                        mcOverlay = 0; // Only bottom node in list can do the overlay mapping.
                    }
                }
        }

        bool checkSectionData(Core::Register &reg) const {
            // Check mcSetup HWdata: Order does not matter, do in mcSetupTable order.
            for(auto const &mcElem : _mcSetupTbl) 
                if (!mcElem.second.check(reg, _mcastBase, _multiCast.size()))
                    return false;
            return true; // Data matches to get here.
        }

        void clearSectionData(Core::Register &reg) const {
            // Clear top ID first. Then do all others.
            auto fItr(_mcSetupTbl.find(_pciId));
            if (fItr != _mcSetupTbl.end())
                fItr->second.disable(reg); // Disable top _pciId first so Broadcast is not possible.

            for(auto const &mcElem : _mcSetupTbl) 
                if (mcElem.first != _pciId) // Skip top _pciId it was disabled first.
                    mcElem.second.disable(reg);
        }

        void setupSectionData(Core::Register &reg) const {
            // Setup (no-enable) HWdata: Order does not matter, do in mcSetupTable order.
            for(auto const &mcElem : _mcSetupTbl) 
                mcElem.second.setup(reg, _mcastBase);
        }
        
        void enableSectionData(Core::Register &reg) const {
            // Setup all nodes except top.
            unsigned numGrps(_multiCast.size());
            if (numGrps == 0) return;
            for(auto const &mcElem : _mcSetupTbl) 
                if (mcElem.first != _pciId) // Skip top _pciId it will be enabled last.
                    mcElem.second.enable(reg, numGrps);

            // Enable tree top.
            auto fItr(_mcSetupTbl.find(_pciId));
            if (fItr != _mcSetupTbl.end())
                fItr->second.enable(reg, numGrps); // Enable top _pciId last so Broadcast is now possible.
        }

        void dumpHw(std::ostream &ost, Core::Register &reg) const {
            for(auto const &mcElem : _mcSetupTbl) 
                mcElem.second.dumpHw(ost, reg);
        }
    };
    //--------------------------------------------------------------------
    void growCpiBusTable(Phoenix::CpiBusTable &busTbl, Core::Instrument *instr) {
        if (!instr) return;

        Phoenix::CPInativeModule *cpiMod(dynamic_cast<Phoenix::CPInativeModule*>(&instr->getBus()));
        if (cpiMod) {
            Phoenix::ClaimablePciDevice &pciDev(static_cast<Phoenix::ClaimablePciDevice&>(cpiMod->getPciFabric().getCpiDevice()));
            for(int bar(1); bar < 5; ++bar) 
                if (pciDev.getBarSize(bar) == pciDev.getBarSize(1)) { // look for bar's matching Bar1 size.
                    Phoenix::CpiRegBus *rBus(dynamic_cast<Phoenix::CpiRegBus*>(cpiMod->findRegisterBus("Seg"+std::to_string(bar))));
                    if (rBus) busTbl.push_back(rBus);
                }
        }
    }
}

void BaseConfigurator::setupRegisterBroadcast()
{
    // Called at end of Resource setup after the AllSystemResource and InstrumentType groups are established.

    // Determine broadcastable instruments using instrument type iterator.
    //  Broadcast is handled at 2 levels. 
    //   A. Within instrument across segments.  Indicated by Bar5 space on instrument.
    //   B. Across system, on common instrument types (as defined by InstrTypeGroups).
    //      The THCTL defines a common PCIe Bar5 space that can be setup for PCIe-Multicast
    //
    //  If dualIMA find top Multi-cast capable bus. If this maps both IMA's, setup common broadcast.
    //   Otherwise setup broadcast per IMA.
    //  If THCTL does not have broadcast seg5 space defined, disable system-level broadcast for this IMA.

    std::map<unsigned int, MultiCastSection> mcGroups;
    Cosmos::BitMask allCfgSlots;
    SlotDevList slotDevList;
    Core::TesterBus::InstrumentTable &instTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    for(auto fab : _imaTable) { // First find Mutlicast PCI device(s), based on THCTL-CPI PCI tree root.
        Cosmos::BitMask cfgSlots(fab->getSystemSlots());
        allCfgSlots += cfgSlots;

        Phoenix::CPInativeModule *cpiModule(dynamic_cast<Phoenix::CPInativeModule*>(&fab->getInstrInfo().getInstr().getBus()));
        if (!cpiModule) continue; // Should never happen but crash protect.
        ClaimablePciDevice &cpiDev(static_cast<ClaimablePciDevice&>(cpiModule->getPciFabric().getCpiDevice()));
        const DevList &dList(getDevList(cpiDev, slotDevList[cpiModule->getSlotId()])); // Establish PCIe parent device list.
        int mcBar5Size(cpiDev.getBarSize(5));
        if (!mcBar5Size) { // FIXME: Remove this SDU section once THCTL-CPI mechanism is standard.
            Core::Resource sduRsrc("_PHX_SDU"); // Get SDU resource, including slots.
            Cosmos::BitMask sduSlots(sduRsrc.constructMask(false));
            sduSlots &= cfgSlots; // Mask to the slots of current fabric object.
            if (sduSlots.any()) { // See if first section SDU defines the large MultiCast space.
                Core::Instrument *sduInst(instTbl.getInstrument(sduSlots.first()));
                Phoenix::CPInativeModule *sduCpi(0);
                if (sduInst != 0) sduCpi = dynamic_cast<Phoenix::CPInativeModule*>(&sduInst->getBus());
                if (sduCpi) {
                    mcBar5Size = sduCpi->getPciFabric().getCpiDevice().getBarSize(5);
                    if (mcBar5Size > 0) cpiModule = sduCpi;
                }
            }
        }
        if (!mcBar5Size) continue; // If no bar5 space at fabric level, no multiCast space to define.
        MultiCastSection &mcInfo(mcGroups[dList.front()->getPciId()]); // Using PCI root device, make Multicast object.
        if (!mcInfo._pciId)
            mcInfo._pciId = dList.front()->getPciId();
        if (!mcInfo._pciFabric)
            mcInfo._pciFabric = fab;
        if (mcBar5Size > mcInfo._mcastSpace) {
            mcInfo._mcastSpace = mcBar5Size; // Set multiCast space to largest of group
            mcInfo._parCpi = cpiModule;      //  and save the CPI device defining this space.
        }
        mcInfo._cfgSlots += cfgSlots;
    }

    Core::HWContext hwc; // Need to talk to HW for Multicast setup.
    Core::Register &reg(hwc.getRegister());
    Cosmos::BitMask lclSlotBcast; // Slots that need local Broadcast.
    Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
    const Core::ResourceManager::InstrTypeGroups &iTypeGrps(rMgr.getInstrTypeGroups());
    for(auto const &itype : iTypeGrps) {
        const Core::InstrumentTypeInfo *tInfo(itype.second.first);
        Phoenix::CPInativeModule *cpiModule(0);
        unsigned broadcastCap(0);
        for(auto inst : tInfo->getInstrumentList()) {
            cpiModule = dynamic_cast<Phoenix::CPInativeModule*>(&inst->getBus());
            if (!cpiModule) break;

            bool isFabric(false); // See if fabric device: THCTL of some type.
            for(auto fab : _imaTable) 
                isFabric |= (inst->getSlotId() == fab->getSlotId());
            if (isFabric) break; // Fabric device (THCTL), skip to next type.

            ClaimablePciDevice &cpiDev(static_cast<ClaimablePciDevice&>(cpiModule->getPciFabric().getCpiDevice()));
            getDevList(cpiDev, slotDevList[inst->getSlotId()]); // Establish PCIe parent device list.

            if (rMgr.isSimMode() && !cpiDev.getBarSize(5) && // In simMode
                (cpiDev.getBarSize(1) == cpiDev.getBarSize(2)) &&  // Simulate internal broadcast across segments.
                (cpiDev.getBarSize(1) != cpiDev.getBarSize(0))) cpiDev.setBarSize(5, cpiDev.getBarSize(2));

//            CpiRegBus *seg1(static_cast<CpiRegBus*>(cpiModule->findRegisterBus("Seg1"))); 
//            if (seg1) broadcastCap = CpiRegBus::SegBusRsrcWriter::getWriter(*seg1).getBroadcastCapacity(*seg1, reg);
            if ((cpiDev.getBarSize(5) != 0) && (broadcastCap != 0))
                lclSlotBcast += cpiModule->getSlotId();
        }
        if (!broadcastCap) continue; // No broadcast capability on instrument type, skip bcast setup.

        for(auto &mcSec : mcGroups) {
            Cosmos::BitMask slots(mcSec.second._cfgSlots);
            slots &= tInfo->getSlotList();
            //if (slots.empty()) break;
            if (!slots.isMulti()) break; // Only need broadcast if multiple slots in mcastSection.

            lclSlotBcast -= slots; // Slots will be added to multCast. Remove from lclSlotBcast.
            ClaimablePciDevice &pciDev(static_cast<ClaimablePciDevice&>(cpiModule->getPciFabric().getCpiDevice()));
            if (pciDev.getBarSize(1) > pciDev.getBarSize(0)) { // look for resourced bar1 space.
                mcSec.second._multiCast.push_back(slots);
                mcSec.second._mcSlots += slots;
                if (pciDev.getBarSize(1) > mcSec.second._maxElem)
                    mcSec.second._maxElem = pciDev.getBarSize(1);
            }
        }
    }
    for(auto &mcSection : mcGroups) {
        mcSection.second.processSection(reg, slotDevList); // Fill in mcSetup table
        //mcSection.second.dumpHw(std::cout, reg);
        if (!mcSection.second.checkSectionData(reg)) { // Check mcSetup HWdata
            //std::cout<<"Reprogramming section:"<<std::hex<<mcSection.second._pciId<<std::dec<<std::endl;
            mcSection.second.clearSectionData(reg); // Clear curr HWsetup
            mcSection.second.setupSectionData(reg); // Program new HWsetup
            mcSection.second.enableSectionData(reg); // Enable HWsetup
        }
        //else std::cout<<"Section data matches, not reprogram."<<std::hex<<mcSection.second._pciId<<std::dec<<std::endl;
        // mcSection.second.dumpHw(std::cout, reg);
    }
    
    std::vector<Phoenix::CpiBroadcastBus*> bcastTbl; // For possible display of setup.
    Cosmos::BitMask broadcastGroup;
    // All setup in HW. Now build Broadcast RegisterBus objects and register to mcBase defining instrument.
    for(auto &mcSec : mcGroups) {
        void *mcMapSpace(mcSec.second._parCpi->getPciFabric().getCpiDevice().getBar(5)); // Get the CPU mapped multiCast address.
        for(unsigned grpId(0); grpId < mcSec.second._multiCast.size(); ++grpId) {
            Phoenix::CpiBusTable busTbl;
            for(auto sItr(mcSec.second._multiCast[grpId].begin()); !sItr.atEnd(); ++sItr)
                growCpiBusTable(busTbl, instTbl.getInstrument(*sItr));

            if (busTbl.size() > 1) {
                unsigned bcstCap(CpiRegBus::SegBusRsrcWriter::getWriter(*busTbl.front()).getBroadcastCapacity(*busTbl.front(), reg));
                if (bcstCap == 0) continue;  // Broadcast::SegIP not available, Broadcast not available.
                void *memMap(((char *)mcMapSpace) + (mcSec.second._maxElem * grpId));
                Phoenix::CpiBroadcastBus *bcRaw(hwc.isSimMode() ? new Phoenix::CpiSimBroadcast(mcSec.second._parCpi->getInstrInfo(), busTbl, bcstCap)
                                                : new Phoenix::CpiBroadcastBus(mcSec.second._parCpi->getInstrInfo(), busTbl, memMap, bcstCap));
                Core::RegisterBus &bcBus(bcRaw->registerToBusManager());
                mcSec.second._parCpi->registerRegBus(bcBus); 
                rMgr.setBroadcastGroup(bcBus, static_cast<const Core::ResourceGroup&>(bcBus.getRsrcId()));
                bcastTbl.push_back(bcRaw);
                broadcastGroup |= bcBus.getRsrcId().getMask();
            }
        }
    }
    for(auto bItr(lclSlotBcast.begin()); !bItr.atEnd(); ++bItr) {
        Phoenix::CpiBusTable busTbl;
        growCpiBusTable(busTbl, instTbl.getInstrument(*bItr));

        if (busTbl.size() > 1) {
            unsigned bcstCap(CpiRegBus::SegBusRsrcWriter::getWriter(*busTbl.front()).getBroadcastCapacity(*busTbl.front(), reg));
            if (bcstCap == 0) continue; // Broadcast::SegIP not available, Broadcast not available.
            void *memMap(busTbl.front()->getInstrPci().getCpiDevice().getBar(5));
            if (memMap == 0) continue; // No Bar5 memSpace mapped.
            Phoenix::CpiBroadcastBus *bcRaw(hwc.isSimMode() ? new Phoenix::CpiSimBroadcast(busTbl.front()->getInstrInfo(), busTbl, bcstCap)
                                            : new Phoenix::CpiBroadcastBus(busTbl.front()->getInstrInfo(), busTbl, memMap, bcstCap));
            Core::RegisterBus &bcBus(bcRaw->registerToBusManager());
            busTbl.front()->getInstrInfo().getInstr().getBus().registerRegBus(bcBus); 
            rMgr.setBroadcastGroup(bcBus, static_cast<const Core::ResourceGroup&>(bcBus.getRsrcId()));
            bcastTbl.push_back(bcRaw);
            broadcastGroup |= bcBus.getRsrcId().getMask();
        }
    }
    const Core::ResourceId &bcstAll(rMgr.createResourceGroup("AllCpiBroadcast", broadcastGroup));
    
    // Debug: Print multicast structures
    std::cout<<"setupRegisterBroadcast: MulticastGroups="<<mcGroups.size()
             <<" LocalBroadcastSlots=";
    if (lclSlotBcast.empty()) std::cout<<"none";
    else std::cout<<lclSlotBcast;
    std::cout<<" ConfiguredSlots="<<allCfgSlots<<"\n "<<bcstAll
             <<std::endl;
    Core::TesterBus::InstrumentTable &instrTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
    for(auto const &mcSec : mcGroups) {
        std::cout<<"MCastID:"<<std::hex<<mcSec.first
                 <<", BAR="<<mcSec.second._mcastBase
                 <<" ["<<mcSec.second._mcastSpace
                 <<"], MaxElem="<<mcSec.second._maxElem<<std::dec;
        if (mcSec.second._maxElem != 0) {
            Cosmos::BitMask bMsk;
            bMsk = mcSec.second._maxElem;
            if (!bMsk.isSingle()) std::cout<<" *badVal*";
            else std::cout<<" ("<<bMsk.first()<<")";
        }
        std::cout<<" ParCpi="<<mcSec.second._parCpi->getIndexName();
        std::cout<<" NumGroups="<<mcSec.second._multiCast.size()
                 <<" mcSlots="<<mcSec.second._mcSlots
                 <<std::endl;
        for(unsigned grpId(0); grpId < mcSec.second._multiCast.size(); ++grpId)
            std::cout<<"   Grp["<<grpId<<"]:"<<std::setw(16)<<std::left
                     <<instrTbl.getInstrument(mcSec.second._multiCast[grpId].first())->getInstrTypeInfo().getTypeName()
                     <<std::right<<" == Slots:"<<mcSec.second._multiCast[grpId]
                     <<std::endl;

        for(auto const &mcNode : mcSec.second._mcSetupTbl) // Table of what to program for each PCI Id.
            std::cout<<"   "<<mcNode.second<<std::endl;
    }
    std::cout<<"Slot-PCIBus parent table:\n";
    for(auto const &slotDev : slotDevList) {
        std::cout<<" Slot["<<std::setw(2)<<slotDev.first<<"]:"<<std::setw(16)<<std::left
                 <<instrTbl.getInstrument(slotDev.first)->getInstrTypeInfo().getTypeName()
                 <<std::right<<" == ";
        printDevList(std::cout, slotDev.second);
    }
    std::cout<<"BroadcastBus table:\n";
    for(auto bcRaw : bcastTbl)
        bcRaw->display(std::cout, false, " ");
}

//------------------------------------------------------------------------------------------------------------
void BaseConfigurator::powerOnReset(Core::HWContext &hwc)
{
	Cosmos::MicroSecDelay accumDelay(hwc.usDelay());
	ClaimablePciDevice::refreshDriver(); // Assure driver info is reloaded so access is viable.
	std::set<int> imaInstr;
	for(unsigned int imaIdx(0); imaIdx < _imaTable.size(); ++imaIdx) {
		PciFabric *ima(_imaTable[imaIdx]);
		if (ima && ima->isValid()) {
			Core::HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay); // Each instr runs with initialized delay.
			imaInstr.insert(ima->getSlotId());
			ima->getInstrInfo().getInstr().powerOnReset(hwc);
		}
	}
	accumDelay.wait();		// Let the Ima fabric instruments power on reset prior to other instruments.

	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) 
		if (!imaInstr.count(*sItr)) {
			Core::Instrument *instr(iTbl.getInstrument(*sItr));
			if (instr) {
				Core::HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay); // Each instr runs with initialized delay.
				instr->powerOnReset(hwc);
			}
		}
	ClaimablePciDevice::refreshDriver(); // Finally have driver reload Instrument level info.
	hwc.usDelay() |= accumDelay;	// Return with accumulated delay from (longest) instrument.
}

void BaseConfigurator::identifyInstrumentDrivers()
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
Core::Instrument *BaseConfigurator::_installImaInstr(Phoenix::PciFabric &ima, int imaSlot,
						     const CpiDevTree::SimIDTable &simTbl,
						     const std::string &imaName)
{
	int systemSlotId = imaSlot + ima.imaId() * MaxLogicalSlotsPerCage;		
	InstrumentPciFabric &instrPci(ima.getSlotFabric(imaSlot));
	CpiDevTree::SimIDTable::const_iterator simId(simTbl.find(systemSlotId));

	// Create a CpiConfiger to read the IdEeprom.
	std::string idxName(instrPci.getIndexName());
	if (imaSlot == 30) idxName += imaName;
	CpiBusConfig *cpiCfgr(new CpiBusConfig(instrPci, 0, systemSlotId, idxName)); 
	Core::Instrument *instr(_createInstrument(*cpiCfgr, instrPci, (simId!=simTbl.end()?simId->second:0)));
	if (instr) {
		delete cpiCfgr; // Configer no longer needed, let instrument take over.
		Core::TesterBus::InstrumentTable::getInstrumentTable().add(systemSlotId, instr);
		_managedInstrs += systemSlotId;
		std::cout << "  Created Instrument:" << *instr << std::endl;
		return instr;
	}
	instrPci.releaseConfig();	// Assure config references are cleared out.

	// Unknown instrument, add cpi module to the unconfigured table.
	Core::HWContext hwc;
	cpiCfgr->findCpiTypeName(hwc);
	_unConfiguredModules[systemSlotId] = cpiCfgr;
	std::cout<<"  Created unconfigured module for "<<*cpiCfgr<<std::endl;
	return 0;
}

Core::Instrument *BaseConfigurator::_installTestInstr(Phoenix::ClaimablePciDevice &pci, 
						      const Core::InstrumentId *simId)
{
	if (pci.isValid() || pci.isClaimed()) return 0;

	Cosmos::BitMask testSlots("192-239"); // Keep test slots away from IMA area.
	int base = testSlots.first();
	testSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	if (!testSlots.any()) {
		std::cout << "**Error: No Available test slots available." << std::endl;
		return 0;
	}

	if (pci.isSwitch() || simId) {
		// For testing purposes:
		//  Create a Plx86xx BusConfig device that can check for an IdEeprom.

		PlxSwitchBusConfig tmpDev(pci);
		InstrumentPciFabric *instrPci(new InstrumentPciFabric(&pci));
		Core::Instrument *instr(_createInstrument(tmpDev, *instrPci, simId));
		if (instr) {
			std::stringstream indexName;
			indexName <<"GENERIC_ITEM"<<testSlots.first()-base;
			instr->registerIndexName(indexName.str());
			Core::TesterBus::InstrumentTable::getInstrumentTable().add(testSlots.first(), instr);
			std::cout << "  Created Instrument:" << *instr << std::endl;
			return instr;
		}
		else delete instrPci; // This also clears claims.
	}
	return 0;
}

//----------------------------------------------------------------------------------- 
// Given a module (light-weight) BusConfig object, read Id and create the instrument.
Core::Instrument *BaseConfigurator::_createInstrument(Core::InstrumentModule &mod, 
													 Phoenix::InstrumentPciFabric &instrFabric,
													 const Core::InstrumentId *simId)
{
	Core::HWContext hwc;
	if (!mod.validId(hwc)) { // CPI Id not accessable, treat as an unprogrammed CPI module.
		std::cout<<"***PhxConfig: "<<mod.getName()<<" not communicating: ";
		mod.isAlive(hwc, &std::cout); // Print stateName to output.
		std::cout<<std::endl;
		return 0;
	}
	Core::IdEeprom *idEep(mod.findIdEeprom());
	if (!idEep) { // Not expected but handle anyway.
		std::cout<<"***PhxConfig: "<<mod.getName()<<", Null IdEeprom"<<std::endl;
		return 0;
	}
	const Core::InstrumentId *instId(simId);
	if (!idEep->updateInstrId(hwc)) {
		if (!simId) {
			std::cout<<"***PhxConfig: "<<mod.getName()<<", Empty IdEeprom"<<std::endl;
			return 0;
		}
		if (!hwc.isSimMode())
			std::cout<<"---PhxConfig: "<<mod.getName()<<", using simId: "<<simId<<std::endl;				
	}
	else instId = &idEep->getId();

	std::string idName(instId->getSystemDriverName());
	Cosmos::PooledString driver_name(idName.c_str());
	if (idName != instId->getFullName()) 
		idName += ", Id="+instId->getFullName();
	// Valid IdEeprom detected.
	//  Try to create the instrument instance 
	//  First, see if we have an instrument factory for this instrument name
	InstrFactoryItf
		*factory(dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(driver_name)));

	if (!factory || factory->pluginPath().empty()) { // Try loading plugin if factory not already available.
		bool err(true);
		try { // Also re-dlopen if plugin path not set (which indicates a dll dependency load), so not unloaded.
			// Loaded instrument plugin, try finding instrument instance again
			if (_plugins.find(driver_name, true))
				factory = dynamic_cast<InstrFactoryItf*>(InstrFactoryItf::getSilo().find(driver_name));
			err = false;
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***PhxConfig: Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***PhxConfig: Std::Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***PhxConfig: Unknown-Exception detected loading factory "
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
			instr = factory->create(*instId, instrFabric);
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***PhxConfig: Exception detected creating instrument "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***PhxConfig: Std::Exception detected creating instrument "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***PhxConfig: Unknown-Exception detected creating instrument "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	else
		std::cout <<"**Error: Could not load instrument plugin, unknown instrument name : "
				  <<idName<< std::endl;
	return instr;
}
  
//----------------------------------------------------------------------------------- 
bool BaseConfigurator::_registerUnprogrammedCpi(PciFabric &ima, int imaSlot)
{
	Core::HWContext hwc; // Create a cpiProgrammer to put it into the table
	int systemSlotId = imaSlot + ima.imaId() * MaxLogicalSlotsPerCage;
	CpiBusConfig *cpiProg(new CpiBusConfig(ima.getSlotFabric(imaSlot), 0, systemSlotId));
	if (cpiProg->getCodeFlash().isAvailable(hwc)) {
        cpiProg->findCpiTypeName(hwc);
		_unConfiguredModules[systemSlotId] = cpiProg;
		unsigned int cid(cpiProg->getCodeDevId());
		std::cout<<"***PhxConfig: Unprogrammed CPI detected: "<<*cpiProg;
		if (cid != 0)
			std::cout<<" CodeFlash DevId= 0x"<<std::hex<<cpiProg->getCodeDevId()<<std::dec;
		std::cout<<std::endl;
		// Cpi exists but is not programmed, this is an error.
		return true;
	}
	delete cpiProg;
	return false;		// No error detected.
}

bool BaseConfigurator::registerUnclaimedPciDevice(Phoenix::ClaimablePciDevice &pci, Core::InstrumentModule *module)
{
    if (!module) {
	if (pci.isSwitch()) module = new PlxSwitchBusConfig(pci);
	if (pci.isCPI())    module = new CpiBusConfig(_defaultSlotFabric, &pci, pci.getPciId());
    }
	if (module) {
		_unConfiguredModules[0x40000000 | pci.getPciId()] = module;
		if (!pci.isClaimed()) pci.claim();
		std::cout<<"***PhxConfig: Unclaimed module: "<<*module<<std::endl;
	}
	else std::cout<<"***PhxConfig: Unclaimed PCI device: "<<pci<<std::endl;
	return pci.isCPI();
}

//-----------------------------------------------------------------------------
void BaseConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offsIn)
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offsIn<<"<Configurator>";
		if ((int) flgs & Core::ConfigDisplay::Id) {
			str << name() << "<Mode>";
			str << ((inSimMode()) ? "Sim" : "Real");
			str<<"</Mode>"<<std::endl<<offsIn;
		}
		else if ((int) flgs & Core::ConfigDisplay::Name)
			str << name() << std::endl << offsIn;
		str <<"</Configurator>"<<std::endl;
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

	if (((int) flgs & Core::ConfigDisplay::Extra) && (_deviceMap != 0)) {
		str << offs << "List of instruments." << std::endl;
		str << offs << " VID     DID   PBus Bus Slot SBus Func BAR   Size        Name" << std::endl;
		str << offs << "---------------------------------------------------------------------------" << std::endl;
		for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr) {
			ClaimablePciDevice &pci(*itr->second);
			if (pci.getNumBars() == 0) {
				str <<offs<<std::hex<<std::setfill('0')
					<<  "0x"<<std::setw(4)<<pci.getVendorID()
					<<"  0x"<<std::setw(4)<<pci.getDeviceID() <<std::setfill(' ')<<std::dec
					<<std::setw(5)<<pci.getPBus()
					<<std::setw(4)<<pci.getBus()
					<<std::setw(5)<<pci.getSlot()
					<<std::setw(5)<<pci.getSBus()
					<<std::endl;
			}
			else {
				for(unsigned int j(0); j < pci.getNumBars(); j++)
					str <<offs<<std::hex<<std::setfill('0')
						<<  "0x"<<std::setw(4)<<pci.getVendorID()
						<<"  0x"<<std::setw(4)<<pci.getDeviceID() <<std::setfill(' ')<<std::dec
						<<std::setw(5)<<pci.getPBus()
						<<std::setw(4)<<pci.getBus()
						<<std::setw(5)<<pci.getSlot()
						<<std::setw(10)<<pci.getFunc()
						<<std::setw(4)<<j<<std::setw(10)<<pci.getBarSize(j)
						<<"  "<<pci.getName()
						<<std::endl;
			}
		}
		str << offs << "Unallocated PCI bus modules" << std::endl;
		str << offs << "Bus Slot Func Name" << std::endl;
		for(ModuleMap::const_iterator itr(_unConfiguredModules.begin()); itr != _unConfiguredModules.end(); ++itr) {
			int func = itr->first;
			if (func & 0x40000000) {
				str <<offs
					<<std::setw(3)<<((func>>12)&0xFF)
					<<std::setw(5)<<((func>>4)&0x1F)
					<<std::setw(5)<<(func&0x7)
					<<std::setw(24)<<itr->second->getName()
					<<std::endl;
			}
		}
		str << offs << "Unallocated tester slot modules" << std::endl;
		str << offs << "Slot Name" << std::endl;
		for(ModuleMap::const_iterator itr(_unConfiguredModules.begin()); itr != _unConfiguredModules.end(); ++itr) {
			int func = itr->first;
			if (!(func & 0x40000000))
				str <<offs<<(func & 0xfff)
					<<std::setw(24)<<itr->second->getName()
					<<std::endl;
		}
	}
}

//----------------------------------------------------------------------------------- 
bool BaseConfigurator::probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef)
{
    if (_deviceMap != 0)	// Already processed, do not re-do.
        return _validConfig;

    _deviceMap = &CpiDevTree::Reference().getSystemMap();
    _validConfig = false;

    int baseImaId(0);
    CpiDevTree::SimIDTable simTbl;
    if (_deviceMap->empty() && simMode && !simRef.empty()) {

        // Sim mode:  build a Phx_Parms table from the given simRef table.
        //  but only include Phoenix type instruments.
        int maxSlot(MaxLogicalSlotsPerCage*getUserSystemTranslator().getMaxPhysicalCages());
        Cosmos::BitMask imaMap; // Support multiple IMA's and non-0 IMA's in simulation.
        CpiDevTree::SimIDTable errTbl;
        for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()); itr != simRef.end(); ++itr) {
            int slot(getUserSystemTranslator().user2systemSlot(itr->first));
            if (slot < 0 || slot >= maxSlot) continue;

            // Do not include any null instrument info (negSlots) nor non Phoenix boards
            Core::InstrumentId const &instrID(itr->second);
            Cosmos::PooledString dName(instrID.getSystemDriverName().c_str());
            // support UT where there is no lib so file but preloaded dummy plugins
            if (InstrFactoryItf::getSilo().find(dName) || _plugins.find(dName, false)) {
                if (simTbl.count(slot)) {
                    std::ostringstream msg;
                    msg << " Slot " << slot << " cannot contain both " << simTbl[slot] << " and " << instrID << std::endl;
                    COSMOS_THROW(Cosmos::RuntimeError, _sysName+"Config::probe() Multiple boards on a single slot not allowed", msg.str());
                }
                simTbl[slot] = &instrID;
                imaMap += (slot / MaxLogicalSlotsPerCage); // Mark which IMA modules exist.
            }
            else // Unidentified boards need to be handled as Unconfig Module errors.
                errTbl[slot] = &instrID;
        }
        if (simTbl.empty())
            return false; //  No Phoenix board = nothing to do.
        if (!hasSimFabric(simTbl, imaMap))
            return false; //  No Phoenix board = nothing to do.

        for(CpiDevTree::SimIDTable::const_iterator itr(errTbl.begin()), etr(errTbl.end()); itr != etr; ++itr) 
            if (simTbl.find(itr->first) == simTbl.end())
                simTbl[itr->first] = itr->second; // Phoenix architecture un-identified module is a config error.

        stuffSimSystemInfo(simTbl, imaMap);
        baseImaId = imaMap.first();
    }
    if (!_deviceMap->empty()) { // On real HW, some kind of Diamondx. 
        _dmdx = hasFabricDevice(*_deviceMap); // Check for the fabric device.
        if (!_dmdx)
            return false;
	}
    bool configErr(false);
    std::string hdrName;
    if (!CpiDevTree::Reference().isSystemDriver()||simMode) hdrName="##"+_sysName+"Configurator-SimMode";
    else hdrName="**"+_sysName+"Configurator";
    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
        Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
        log<<hdrName<<": NumDevices=" <<_deviceMap->size()
           <<std::endl;
        for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
            if (itr->second->isValid())
                log<<"   "<<*itr->second<<std::endl;
    }
    // Step1:
    //  Validate the switch topology, looking for up to two PciFabric devices.
    //  The device table is ordered in PCI:Bus.Slot.Function order.
    //    This assures IMA0 is processed first (by PCI enumeration rules).
    //    REM the Root complex is the smallest bus#(0), each level then increases the #.
    //     This means the Top-level switch in a PciFabric will be seen first.
    int unclaimedImaSwitch(1);
    std::vector<PciFabric*> fabricTable;
    while (unclaimedImaSwitch > 0) {
        PciFabric *ima(newFabric());
        unclaimedImaSwitch = 0;
        for(ClaimablePciDevice::PciMap::const_iterator sItr(_deviceMap->begin()); sItr != _deviceMap->end(); ++sItr)
            if (ima->claimFabric(*sItr->second) == PciFabric::FreeImaSwitch) ++unclaimedImaSwitch;

        fabricTable.push_back(ima);
        for(PciFabric *link(ima->linkedIma()); link != 0; link=ima->linkedIma())
            fabricTable.push_back(ima = link); // Push linked Ima into table.
    }
    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
        Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
        int ucDev(0), ivIma(0);
        for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
            if (itr->second->isValid() && !itr->second->isClaimed()) ++ucDev;
        for(unsigned int i(0); i < fabricTable.size(); ++i)
            if (!fabricTable[i]->validFabric()) ++ivIma;
        log<<hdrName<<".1: RawImas="<<fabricTable.size()
           <<", invalid Imas="<<ivIma<<", unclaimed devices="<<ucDev
           <<std::endl;
        for(unsigned int i(0); i < fabricTable.size(); ++i)
            fabricTable[i]->displayConfig(log, Core::ConfigDisplay::Normal, "   ");
    }
    // Step2: For each detected Ima, validate it.
    PciFabric *priorIma(0);
    for(unsigned int idx(0); idx < fabricTable.size(); ++idx) {
        PciFabric *ima(fabricTable[idx]);
        if (ima->validFabric()) {
            if (!priorIma && ((_imaTable.size() & 1) != 0))
                _imaTable.push_back(0); // Assure root Ima's are located at even locations.
            _imaTable.push_back(ima); // Valid fabric, add to main table.
            priorIma = (ima->linkedIma() != 0) ? ima : 0;
        }
        else { // We have a bad Ima module.
            if (ima->displayFabricError(std::cout, false)) configErr = true;
            delete ima;	// Delete the module which clears the claim marks.
            if (priorIma) priorIma->clearLinkedIMA();
            priorIma= 0;
        }
    }
    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
        Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
        int ucDev2(0);
        for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
            if (itr->second->isValid() && !itr->second->isClaimed()) ++ucDev2;
        log<<hdrName<<".2: ImaTable size="<<_imaTable.size()
           <<", unclaimed devices="<<ucDev2
           <<std::endl;
    }

    int mimaModuleOffset(baseImaId);

    // Step3: For each detected Ima, have it configure itself.
    Core::TesterBus::InstanceTable &instanceTbl(Core::TesterBus::InstanceTable::Reference());
    for(unsigned int imaIdx(0); imaIdx < _imaTable.size(); ++imaIdx) {
        PciFabric *ima(_imaTable[imaIdx]);
        if (!ima) continue;		// Empty slots may exist in table.
        //3A: Reset the index to match the true system structure.
        ima->setBucketId(imaIdx + mimaModuleOffset, (mimaModuleOffset > 0) ? true : (imaIdx == 0) ? true : false);

        //3B: Claim the connected devices by bus/slot #'s.
        for(ClaimablePciDevice::PciMap::const_iterator sItr(_deviceMap->begin()); sItr != _deviceMap->end(); ++sItr)
            ima->claimDevice(*sItr->second);

        //3C: Create the instruments (claiming the associated PciDevices).
        //   Do the THCTL first so the other slots are can be accessed by the SPI.
        int thctlSlot(ima->getSlotFabric(ima->getFabricInstrSlot()).getImaSlot());
        const std::string modName(":"+ima->getFabricInstrName());
        configErr |= ima->registerToParent(_installImaInstr(*ima, thctlSlot, simTbl, modName));

        //3D: Then do all the slots.
        if (ima->isValid()) {
            _validConfig = true; // If we get here we have a valid config.
 
			if (!_eventFabric) { // First ima always provides the eventFabric for this process.
                if (instanceTbl.isActive()) 
                    _eventFabric = new RemoteServerFabric(ima->getEventFabric());
                else
				_eventFabric = &ima->getEventFabric();
            }

            int imaOffs(ima->imaId() * MaxLogicalSlotsPerCage);
            Cosmos::BitMask sList(ima->getDetectedSlots());
			for(Cosmos::BitMask::iterator sItr(sList.begin()); !sItr.atEnd(); ++sItr)
                if (!instanceTbl.isActive() || (instanceTbl.getBusMask(imaOffs+*sItr) != 0))
                    _installImaInstr(*ima, *sItr, simTbl, modName);

            configErr |= ima->finalizeFabric();
        }

        //3E: Find any unprogrammed CPI.  If found indicate a general system config error.
        Cosmos::BitMask sList(ima->getUnusedSlots());
        for(Cosmos::BitMask::iterator sItr(sList.begin()); !sItr.atEnd(); ++sItr)
            configErr |= _registerUnprogrammedCpi(*ima, *sItr);
    }
    for(unsigned int i(0); i < _imaTable.size(); ++i) {
        PciFabric *ima(_imaTable[i]); // Clear invalid link cross-references 
        if (!ima) continue;
        if (!ima->isValid())
            ima->displayFabricError(std::cout,true);
        if  (!ima->isValid() ||
             (ima->linkedIma() && !ima->linkedIma()->isValid()))
            ima->clearLinkedIMA();
    }
    if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
        Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
        int ucDev3(0);
        for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
            if (itr->second->isValid() && !itr->second->isClaimed()) ++ucDev3;
        log<<hdrName<<".3: ImaTable size="<<_imaTable.size()
           <<", unclaimed devices="<<ucDev3
           <<std::endl;
        for(unsigned int i(0); i < _imaTable.size(); ++i)
            if (_imaTable[i])	// Empty slots may exist in table.
                _imaTable[i]->displayConfig(log, Core::ConfigDisplay::Extra, "   ");
    }

    // Step4: Try to create isolated instruments for the un-claimed PCI devices.
    for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
        if (itr->second->isValid() && !itr->second->isClaimed()) 
            _installTestInstr(*itr->second, 0);

    // Step5: Create InstrModules for all un-processed items so CMI configurator can see them.
    for(ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
        if (itr->second->isValid() && !itr->second->isClaimed()) // These may indicate an error. 
            configErr |= registerUnclaimedPciDevice(*itr->second);

    return _validConfig;
}

//-----------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------
BaseConfigurator::PhoenixTranslator::PhoenixTranslator(int maxPhysSlot)
    : _maxPhysicalSlotsPerCage(maxPhysSlot)
{
}

BaseConfigurator::PhoenixTranslator::~PhoenixTranslator()
{
}

int BaseConfigurator::PhoenixTranslator::getMaxPhysicalCages() const
{
    return 2; //Core::HWContext::isSimMode() ? 4 : 2; // In sim Mode allow 4 crates to support Mima x4 controller.
}

//----------------------------------------------------------------------------------- 
