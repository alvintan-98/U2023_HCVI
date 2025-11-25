/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ICpiConfigurator.h" // 1st include to assure can compile standalone
#include "cosmos/cosmlib/autolog/AutoLog.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/instrument_generic/pci/PlxSwitch.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInModule.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiFabric.h"
#include "config/infrastructures/PhxInfrastruc/independent/ICpiInstFactory.h"
#include "cosmos/cosmlib/silo/Silo.h"
#include "cosmos/cosmlib/string_util/EnvAccess.h"
#include "cosmos/cosmlib/string_util/OStreamFlags.h"
#include "XDB/Phoenix/derived/registers/CPIN_ONLY.h"

#include <iomanip>
#include <signal.h>


#include <linux/ioctl.h>

using namespace LTXC;
using ICpiSupport::ICpiConfigurator;

namespace {
	// Null reference for all to use when needed.
	const Core::InstrumentInfo &_nullIInfo(Core::InstrumentInfo::getNullInfo());

	const Cosmos::BitMask _icpiSlotMask("216-223"); // Bucket #6, assigned to icpis

	const unsigned int GPIO_00_09_CTL     = 0x600;
	const unsigned int GPIO_10_11_CTL     = 0x604;
	const unsigned int GPIO_00_11_INP     = 0x61C;
	const unsigned int GPIO_00_11_OUT     = 0x624;
	const unsigned int PORT_LINK_CAP  = 0x0074;
	// CPI Support translator
	class ICpiSupTranslator : public Core::TesterBus::UserSystemTranslator {
	public:
		ICpiSupTranslator() {}
		~ICpiSupTranslator() {}

		// slotTB starting at 32 * 6: RF support boards stored in virtual bucket 6; UTL 1 based, TB 0 based
		int user2systemSlot(int slotu) const { return slotu; }
		int system2userSlot(int slots, bool) const { return slots; }
		int systemSlot2physicalCageSlot(int slots, int &cage) const {
			int const icpiSlotMaskFirst(_icpiSlotMask.first());
			cage = (slots - icpiSlotMaskFirst) >> 1;
			if (slots >= icpiSlotMaskFirst + 6)
				cage = 0; // not per IMA
			return slots;
		}
		int physicalCageSlot2systemSlot(int, int slotp) const { return slotp; }
		// What to return for the following? should be invalid (error)?
		// ok for now as long as gets() are not called
		int getMaxPhysicalCages() const { return 0; }
		int getMaxPhysicalSlots() const { return 0; }
		int getMaxPhysicalSlotsPerCage() const { return 0; }
		int getMaxLogicalSlotsPerCage() const { return 0; }

	private: // Disallow copies of any kind.
		ICpiSupTranslator(const ICpiSupTranslator&);
		ICpiSupTranslator &operator=(const ICpiSupTranslator&);
	};
	ICpiSupTranslator _icpiTranslator;

	COSMOS_DEFINE_EXCEPTION(ICpiRegSegV, Cosmos::RuntimeError)
	void icpiRegSegVHandler(int) {
		COSMOS_THROW(ICpiRegSegV, "ICpiSupport::Configurator SegV detected", "");
    }

	std::string htostr(unsigned int hval) {
		std::stringstream sstr;
		sstr<<std::hex<<hval<<std::dec;
		return sstr.str();
	}
	//-----------------------------------------------------------------------------
	// Light weight objects used to help the config Process.
	class ICpiDevConfig : public Core::InstrumentModule {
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
		Phoenix::ClaimablePciDevice &_pdev;
		Phoenix::ICpi::SupportFabric _fabric; 
		ConfigBus _cpiSeg0;
		ConfigBus _cpiSeg1;
		Core::RegisterBus &_seg0Bus;
		Core::RegisterBus &_seg1Bus;
		Cosmos::Mutex _serMutex; // Serial interface mutex.  I2c/Spi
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
			return true;
		}
	public:
		ICpiDevConfig(Phoenix::ClaimablePciDevice &pci, int slotId, const std::string &ixn):
			InstrumentModule(_nullIInfo, "GenericCPI"),
			_indexName(ixn),
			_cfgName("ICpiConfig:PCI"+htostr(pci.getPciId())),
			_pdev(pci), 
			_fabric(pci), 
			_cpiSeg0(_cfgName, 0, _fabric),
			_cpiSeg1(_cfgName, 1, _fabric),
			_seg0Bus(_cpiSeg0.registerToBusManager()),
			_seg1Bus(_cpiSeg1.registerToBusManager()),
			_serMutex(__FILE__),
			_i2cPort(_serMutex, 0, "I2c_0", _seg1Bus), 
			_eep(_nullIInfo, "InstrId", _i2cPort, 0, 8192, 32),
			_idEep(new Phoenix::CpiIdEep(_nullIInfo, Phoenix::CpiIdEep::InstrId, _eep)),
			_slotId(slotId)
		{
			_idEep.registerId(_id);
			// No bar space indicates no Pci entry exists. 
			//  CPU needs to be rebooted to create PCI device entry for the CPI.
			if (!_fabric.getCpiDevice().getBarSize(0))
				_state = NonExistent;
		}
		~ICpiDevConfig() { }

		// Provide dummy data to allow operation as a InstrumentModule in the Cap interface.
		const Core::ResourceId  &getRsrcId() const { return Core::ResourceManager::Reference().getNullResourceItem(); }
		const Cosmos::BitMask &getRsrcList() const { return Cosmos::BitMask::emptyMask(); }
		int                    getBaseRsrc() const { return -1; }

		Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
			Cosmos::Token tok(name.c_str());
			if (_state != NonExistent) { // Id only visible if device exists.
				if (tok == "Id")  return &_eep;
				if (nameList && name.empty()) *nameList = "Id";
			}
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

			__sighandler_t priorHdnlr(signal(SIGSEGV, icpiRegSegVHandler));
			bool accessOk(false);
			try {
				bool regOk(_checkRegAccess(hwc));
				if (!regOk) { // CPIn not responsive, 
					if (_state != Instanciated) {
						// If we are not a fresh instanciation, refresh driver (which re-probes/sets-up Pci devices).
						Phoenix::ClaimablePciDevice::refreshDriver();
						regOk = _checkRegAccess(hwc);
					}
					if (!regOk) // Do not try to bring back to life,
						_state = NonExistent; // Board has been removed from system without reboot.
					if (!regOk && (_state != NonExistent)) 
						_state = NeedsFpga;	// Cannot talk to CPI, it needs to be reloaded.
				}
				if (regOk) {
					_state = IsAlive; // CPI module is alive.
					// Reg access ok, check for Eeprom existence.
					accessOk = _eep.isAvailable(hwc);
				}
			}
			catch (ICpiRegSegV &e) {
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

		int getSlotId() const { return _slotId; }
		const std::string &getIndexName() const { return _indexName; }
		void print(std::ostream &str) const {
			if(Cosmos::OStreamFlags::isXml(str))
				str<< "<CpiModule>"<< getName() << "</CpiModule>";
			else {
				if (!_indexName.empty()) 
					str<<getIndexName()<<":";
				if (_fabric.getCpiDevice().getPciId() != _slotId)
					str<<"Slot["<<_slotId<<"]:";
				str<<getName();
				if (_fabric.getCpiDevice().getPciId() == _slotId)
					str<<" PciID:"<<std::hex<<_fabric.getCpiDevice().getPciId()
					   <<":"<<_fabric.getCpiDevice().getDeviceID()<<std::dec;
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

		//---------------------------------------------------------------------------------------
		// Read Id and create the instrument.
		Core::Instrument *createInstrument(const std::string &cfgName, const Core::InstrumentId *simId,
										   const Phoenix::ClaimablePciDevice::PciMap &pciMap,
										   CommonSys::PluginFinder &plugins) {
			Core::HWContext hwc;
			if (!validId(hwc)) { // CPI Id not accessable, treat as an unprogrammed CPI module.
				std::cout<<"***ICpiConfig: "<<getName()<<" not communicating: ";
				isAlive(hwc, &std::cout); // Print stateName to output.
				std::cout<<std::endl;
				return 0;
			}
			Core::IdEeprom *idEep(findIdEeprom());
			if (!idEep) { // Not expected but handle anyway.
				std::cout<<"***ICpiConfig: "<<getName()<<", Null IdEeprom"<<std::endl;
				return 0;
			}
			const Core::InstrumentId *instId(simId);
			if (!findIdEeprom()->updateInstrId(hwc)) {
				if (!simId) {
					std::cout<<"***ICpiConfig: "<<getName()<<", Empty IdEeprom"<<std::endl;
					return 0;
				}
				if (!hwc.isSimMode())
					std::cout<<"---ICpiConfig: "<<getName()<<", using simId: "<<simId<<std::endl;
			}
			else 
				instId = &findIdEeprom()->getId();

			std::string idName(instId->getSystemDriverName());
			if (instId->getSystemDriverName() != instId->getFullName()) 
				idName += ", Id="+instId->getFullName();
			// Valid IdEeprom detected.
			//  Try to create the instrument instance 
			//  First, see if we have an instrument factory for this instrument name
			Cosmos::PooledString dName(instId->getSystemDriverName().c_str());
			Phoenix::ICpi::InstrFactoryItf
				*factory(dynamic_cast<Phoenix::ICpi::InstrFactoryItf*> 
						 (Phoenix::ICpi::InstrFactoryItf::getSilo().find(dName)));

			if (!factory || factory->pluginPath().empty()) { // Try loading plugin if factory not already available.
				bool err(true);
				try {
					// Loaded instrument plugin, try finding instrument instance again
					if (plugins.find(dName, true))
						factory = (dynamic_cast<Phoenix::ICpi::InstrFactoryItf*>
								   (Phoenix::ICpi::InstrFactoryItf::getSilo().find(dName)));
					err = false;
				}
				catch (Cosmos::BaseException &e) { 
					std::cout<<"***ICpiConfig: Exception detected loading factory "
							 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
				}
				catch (std::exception &e) { 
					std::cout<<"***ICpiConfig: Std::Exception detected loading factory "
							 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
				}
				catch (...) { 
					std::cout<<"***ICpiConfig: Unknown-Exception detected loading factory "
							 <<idName<<std::endl;
				}
				Cosmos::BaseException::clearException();
				if (err)
					return 0;
			}
			// Finally return the created instrument.
			if (factory) {
				try {
					_fabric.clearClaims(); // Clear pciDevice claims for instrument to take ownership.
					return factory->create(*instId, _pdev, pciMap);
				}
				catch (Cosmos::BaseException &e) { 
					std::cout<<"***ICpiConfig: Exception detected creating instrument "
							 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
				}
				catch (std::exception &e) { 
					std::cout<<"***ICpiConfig: Std::Exception detected creating instrument "
							 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
				}
				catch (...) { 
					std::cout<<"***ICpiConfig: Unknown-Exception detected creating instrument "
							 <<idName<<std::endl;
				}
				Cosmos::BaseException::clearException();
				// Reclaim device for unconfig module access.
				_fabric.claimDevice(_pdev, true);
			}
			else
				std::cout <<"**Error: Could not load instrument plugin, unknown instrument name : "
						  <<idName<< std::endl;
			return 0;
		}

	private: // Disallow copies of any kind.
		ICpiDevConfig(const ICpiDevConfig&);
		ICpiDevConfig &operator=(const ICpiDevConfig&);
	};

	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------

	Core::InstrumentId makeId(Core::PciDevice &pci) {
		std::stringstream id;
		id<<"PLX"<<std::hex<<pci.getDeviceID();
		std::stringstream pnum;
		pnum<<std::hex<<pci.getVendorID()<<"-"<<pci.getDeviceID()<<std::dec;
		return Core::InstrumentId("ICPI",id.str(),"0",pnum.str());
	}

	const std::string _dmyPlxFactoryName("ICPI_PLXSWITCH");
	class DmyPlxInstrument : public Core::Instrument {

		// PLX 8604 register addresses.
		enum { PLX_GPIO_DIR = 0x62C, 
			   PLX_GPIO_IN  = 0x63C,
			   PLX_GPIO_OUT = 0x644 };

		class PlxSpi : public Core::SPI_Bus {
		    Core::PlxSwitch   &_plxSwitch;
		    Cosmos::Mutex      _mutex;
		    unsigned int _switchID;
		protected:
		    bool _okToUse;
		    int _mode;
		public:
		    PlxSpi(const std::string &spiName, Core::PlxSwitch &p):
			SPI_Bus(spiName), _plxSwitch(p), _mutex(__FILE__), _okToUse(false), _mode(0) {
		    }
		    Core::RegisterBus &getBus() { 
			return _plxSwitch.getRegisterBus();
		    }

		    ~PlxSpi() {}
		    Core::PlxSwitch &getSwitch() { return _plxSwitch; }
		    Cosmos::Mutex   &getMutex() { return _mutex; }
		    virtual void init (Core::HWContext &hwc, int mhzSpeed, Core::SPI_Bus::SpiMode mode) = 0;
		    virtual void disable(Core::HWContext &hwc) = 0;
		    virtual void triggerLoad(Core::HWContext &hwc) = 0;
		    bool hasError(Core::HWContext&, std::string*) {
			return false;
		    }
		    virtual void write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs) = 0;
		    virtual void read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) = 0;
		private: //Disallow copies of any kind.
		    PlxSpi(const PlxSpi&);
		    PlxSpi &operator=(const PlxSpi&);
		};

		class Plx8604Spi : public PlxSpi {

		public:
			Plx8604Spi(Core::PlxSwitch &p):
			    PlxSpi("PlxCodeSpi", p) {
			}
			~Plx8604Spi() {}

			void init (Core::HWContext &hwc, int mhzSpeed, Core::SPI_Bus::SpiMode mode) {
				_mode  = mode;
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(getBus());
				reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
				reg.write(PLX_GPIO_DIR, 0x22a);  // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
				reg.write(PLX_GPIO_OUT, 0x001);  // Switch to GPIO Spi control, Clk 0, CS off.
			}

			void disable(Core::HWContext &hwc) {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(getBus());
				reg.write(PLX_GPIO_DIR, 0x001);  // Clock 0, CS Off.
				reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
				reg.read(PLX_GPIO_IN);
				reg.write(PLX_GPIO_DIR, 0x000);  // Disable all output drive.
				reg.read(PLX_GPIO_IN);
			}

			bool hasError(Core::HWContext&, std::string*) {
				return false;
			}

			void write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs) {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(getBus());
				reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0, CS on.
				for(int i(0); i < size; ++i) {
					for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
						int dval((val&0x80) >> 5); // MSB first, DOUT is bit2 0x4.
						reg.write(PLX_GPIO_OUT, dval | 0x000);  // Clock 0,  Write bit, CS on.
						reg.write(PLX_GPIO_OUT, dval | 0x002);  // Clock 1,  Write bit, CS on.
					}
				}
				if (!maintainCs) 
					reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
			}

			void read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(getBus());
				reg.write(PLX_GPIO_OUT,   0x002);  // Clock 1, CS on.
				for(int i(0); i < size; ++i) {
					unsigned char val(0);
					for(int j(8); --j >= 0; ) {
						reg.write(PLX_GPIO_OUT, 0x002);  // Clock 1,  CS on.
						reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0,  CS on, Data outputs on falling edge.
						reg.write(PLX_GPIO_OUT, 0x000);// Dummy delay for read.
						val <<= 1; // MSB first, DIN is bit3, 0x8
						int rv(reg.read(PLX_GPIO_IN));
						val |= (rv >> 3) & 1;
					}
					data[i] = val;
				}
				if (!maintainCs) 
					reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
			}

			void triggerLoad(Core::HWContext &hwc) {
				Core::Register &reg(hwc.getRegister());
				Cosmos::Mutex::Lock lock(getMutex());
				reg.setRegisterBus(getBus());
				reg.write(PLX_GPIO_OUT, 0x0020);      // Set Cfg (inactive)
				reg.write(PLX_GPIO_DIR, 0x0800); // Enable output drive on GPIO 5 (CPI config)
				reg.write(PLX_GPIO_OUT, 0x0000);      // Set Cfg low (Active)
				Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
				reg.write(PLX_GPIO_OUT, 0x0020);      // Set Cfg (inactive)
				reg.write(PLX_GPIO_DIR, 0);	           // Disable output.
				reg.write(PLX_GPIO_OUT, 0);            // Zero out all bits.
			}

		private: //Disallow copies of any kind.
			Plx8604Spi(const Plx8604Spi&);
			Plx8604Spi &operator=(const Plx8604Spi&);
		};

		class Plx8724Spi : public PlxSpi {

		    void _updGCtrl(Core::Register &reg, int addr, unsigned int msk, bool outMode) {
			if (!msk) return;
			unsigned int curVal(reg.read(addr));
			unsigned int newVal(curVal);
			for(unsigned int bit=1, chg=7; (msk != 0); bit<<=1, chg<<=3) 
			    if (msk & bit) { // Need to control this bit.
				msk    &= ~bit;	// Knock out of control list.
				newVal &= ~chg;	// Knock out register control bits.
				if (outMode) newVal |= chg & 0x24924924; // Actual direction control bits
			    }
			reg.write(addr, newVal);
		    }
		    void setGPIOCtl(Core::HWContext &hwc, Cosmos::ulong64 mask, bool outMode)
			{
			    Core::Register &reg(hwc.getRegister());
			    _updGCtrl(reg, GPIO_00_09_CTL, mask & 0x3ff, outMode); // Bits 0-9
			    mask >>= 10;
			    _updGCtrl(reg, GPIO_10_11_CTL, mask & 0x3, outMode); // Bits 10-11
			}
      
		    void writeGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask, Cosmos::ulong64 data) 
			{
			    data &= mask;
			    Core::Register &reg(hwc.getRegister());
			    if (mask & 0xfff) {
				unsigned int bits(data & 0xfff);
				reg.write(GPIO_00_11_OUT, bits);
			    }
			}

		    Cosmos::ulong64 readGPIO(Core::HWContext &hwc, Cosmos::ulong64 mask) 
			{
			    Core::Register &reg(hwc.getRegister());
			    
			    Cosmos::ulong64 whole(0);
			    if (mask & 0x0000000000000fffLL)
				whole |= (reg.read(GPIO_00_11_INP) & 0x00000fff);
			    return whole & mask;
			}

		public:
		    enum {
			GPIO_DIN_BITNO = 10, // GPIO SPI Data In
			GPIO_DOUT_BITNO = 6, // GPIO SPI Data Out
			GPIO_CCLK = 0x10, // GPIO #4 SPI Clk
			GPIO_DOUT = (1 << GPIO_DOUT_BITNO),
			GPIO_DIN = (1 << GPIO_DIN_BITNO),
			GPIO_ACC = 0x80, // GPIO #7 Access
			GPIO_CS = 0x20, // GPIO #5 Chip Select
			GPIO_NCONFIG = 0x200 // GPIO #9 Config_N
		    };
		    Plx8724Spi(Core::PlxSwitch &p):
			PlxSpi("PlxCodeSpi", p) {
		    }
		    ~Plx8724Spi() {}

		    void init (Core::HWContext &hwc, int mhzSpeed, Core::SPI_Bus::SpiMode mode) {
			_mode  = mode;
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(getBus());
			writeGPIO(hwc, GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
			setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, true); // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
			writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS); // Switch to GPIO Spi control, Clk 0, CS off.
		    }

		    void disable(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(getBus());
			writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, CS Off.
			writeGPIO(hwc, GPIO_ACC | GPIO_CCLK | GPIO_CS, GPIO_CS);  // SPI control off, CS off.
			readGPIO(hwc, 0ll);
			setGPIOCtl(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, false); // Disable all output drive.
			readGPIO(hwc, 0ll);
		    }

		    bool hasError(Core::HWContext&, std::string*) {
			return false;
		    }

		    void write(Core::HWContext &hwc, const unsigned char data[], int size, bool maintainCs) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(getBus());
			writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0, CS on.
			for(int i(0); i < size; ++i) {
			    for(int j(8), val(data[i]); --j >= 0; val <<= 1) {
				int dval(((val&0x80) >> 7) << GPIO_DOUT_BITNO); // MSB first
				writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | 0x00ll);  // Clock 0,  Write bit, CS on.
				writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | dval | GPIO_CCLK);  // Clock 1,  Write bit, CS on.
			    }
			}
			if (!maintainCs) 
			    writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.
		    }

		    void read (Core::HWContext &hwc, unsigned char data[], int size, bool maintainCs) {
			Core::Register &reg(hwc.getRegister());
			reg.setRegisterBus(getBus());
			writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
			for(int i(0); i < size; ++i) {
			    unsigned char val(0);
			    for(int j(8); --j >= 0; ) {
				writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CCLK);  // Clock 1, CS on.
				writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Clock 0,  CS on, Data outputs on falling edge.
				writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | 0x00ll);  // Dummy delay for read.
				val <<= 1; // MSB first, DIN is bit6, 0x40
				int rv(readGPIO(hwc, GPIO_DIN));  // read data
				val |= (rv >> GPIO_DIN_BITNO) & 1;
			    }
			    data[i] = val;
			}
			if (!maintainCs) 
			    writeGPIO(hwc, GPIO_ACC | GPIO_DOUT | GPIO_CCLK | GPIO_CS, GPIO_ACC | GPIO_CS);  // Clock 0, disable Cs.
		    }

		    void triggerLoad(Core::HWContext &hwc) {
			Core::Register &reg(hwc.getRegister());
			Cosmos::Mutex::Lock lock(getMutex());
			reg.setRegisterBus(getBus());
			writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
			setGPIOCtl(hwc, GPIO_NCONFIG, true); // Enable output drive on GPIO 5 (CPI config)
			writeGPIO(hwc, GPIO_NCONFIG, 0x00ll);  // Set Cfg low (Active)
			Cosmos::MicroSecDelay::wait(20);      // 20us config pulse.
			writeGPIO(hwc, GPIO_NCONFIG, GPIO_NCONFIG);  // Set Cfg (inactive)
			setGPIOCtl(hwc, GPIO_NCONFIG, false); // Disable output
		    }

		private: //Disallow copies of any kind.
		    Plx8724Spi(const Plx8724Spi&);
		    Plx8724Spi &operator=(const Plx8724Spi&);
		};

		class CpiPort : public Phoenix::CpiFpga::LoadPort {
		    PlxSpi *_spi;
		public:
		    CpiPort(Core::PlxSwitch &p) : _spi(0) {
			if (p.getPci().getDeviceID() == 0x8604)
			    _spi = new Plx8604Spi(p);
			else if (p.getPci().getDeviceID() == 0x8724)
			    _spi = new Plx8724Spi(p);
			else {
			    std::stringstream detail;
			    detail<<"DevId:"<<std::hex<<p.getPci().getDeviceID();
			    COSMOS_THROW(Cosmos::RuntimeError, 
					 "PlxInstrumentWrapper: BitBangSpi not defined for this switch type", detail.str());
			}
		    }
		    ~CpiPort() { }

		    void triggerLoad(Core::HWContext &hwc) {
			_spi->triggerLoad(hwc);
		    }
		    Core::SPI_Bus &getSpiBus() { return *_spi; }

		private: // Disallow copies of any kind.
		    CpiPort(const CpiPort&);
		    CpiPort &operator=(const CpiPort&);
		};

		class PlxBusSM : public Core::InstrumentBusSM {
			Core::PlxSwitch _plxSw;
			Core::PlxSwitch::CfgEeprom _eep; // Real storage object.
			Core::EventLink _evLink;
			CpiPort            &_loadPort;
			Core::SPI_FlashX25 _codeFlash;
			Phoenix::CpiFpga   _cpiFpga;

		public:
			PlxBusSM(const Core::InstrumentInfo &iInfo, Core::PciDevice &pci):
				InstrumentBusSM(iInfo, "GenericCPI"), // Must be called a GenericCPI module for "generic" support.
				_plxSw(&pci),
				_eep(iInfo, 16384, _plxSw),
				_evLink(iInfo),
				_loadPort(*new CpiPort(_plxSw)),
				_codeFlash(iInfo, "CodeFlash", _loadPort.getSpiBus(), 0x1000000, 256, 5), // Limit to 5MHz speed with 16MBit support.
				_cpiFpga(iInfo, "CPI", _codeFlash, _loadPort) { // Use generic name so user can select type to load.
				pci.updateInstrInfo(iInfo,getName());
				_plxSw.setRegisterBusName("PlxBus");
				Core::RegisterBus &bus(_plxSw.getRegisterBus());
				_regBuses.push_back(&bus);
				registerFpga(_cpiFpga); // Register our Fpga to our module.
				iInfo.getInstr().registerEeprom(*new Core::EepromSection(_eep, "PlxConfig"));
			}
			virtual ~PlxBusSM() {
			}
			Core::EventLink &getEventLink() { return _evLink; }
			void busInit () { }

			Core::RegisterBus &getAssignedRegBus(int) {
				return _plxSw.getRegisterBus(); }

			Core::Eeprom *findEeprom(const std::string &name, std::string *nameList) {
				Cosmos::Token tok(name.c_str());
				if (tok == "Code") return &_codeFlash;
				if (nameList && name.empty()) *nameList = "Code";
				return 0; 
			}
			void findCpiTypeName(Core::HWContext &hwc) { _cpiFpga.findOTPName(hwc); }

			bool isAlive(Core::HWContext &hwc, std::ostream *str=0) const {
				Core::Register &reg(hwc.getRegister());
				reg.setRegisterBus(getRegisterBus("PlxBus"));
				unsigned int expId = _plxSw.getPci().getDeviceID() << 16;
				expId |= _plxSw.getPci().getVendorID();
				unsigned int vid1 = reg.read(0);    // Vendor ID
				unsigned int bar0 = reg.read(0x10); // Bar0 assigned value.
				unsigned int bar1 = reg.read(0x14); // Bar1 assigned value (not used)
				unsigned int vid2 = reg.read(0);    // Vendor ID again
				bool alive = ((vid1 == vid2) && (vid1 == expId) && 
							  (bar1 != bar0) && (bar1 != vid1)); // Make sure everything matches
				if (!alive && (str != 0))
					*str<<std::hex<<"PCI("<<vid1<<","<<vid2<<","<<bar0<<","<<bar1<<") "<<std::dec;
				if (str) *str << getStateString(alive);
				return alive;
			}

			bool checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat) {
				Core::PlxSwitch::PortDataTable switchErrs;
				std::string estr;
				bool err(false);
				int stat(0);
				_plxSw.hasError(0,&switchErrs,true);
				for(Core::PlxSwitch::PortDataTable::iterator itr(switchErrs.begin()), 
						eitr(switchErrs.end()); itr != eitr; ++itr) 
					if (itr->second != 0) {
						_plxSw.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
						std::stringstream msg; msg<<"Port["<<itr->first<<"]:PciErrs="<<estr; 
						eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
					}
				return err;
			}

			void displayExtra(Core::HWContext &hwc, std::ostream &str, 
							  Core::ConfigDisplay::Flags flgs, const std::string &offs) const {
				int mFlgs = flgs;

				if (mFlgs & Core::ConfigDisplay::Extra) {
					bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
					_plxSw.displayConfig(str, doRaw, offs);
				}
				else if (mFlgs & Core::ConfigDisplay::Errors) {
					std::string estr;
					if (_plxSw.hasError(&estr)) {
						str<<offs<<_plxSw<<", Errs:"<<estr<<std::endl; estr=""; 
					}
				}
			}

		private: // Disallow copies of any kind.
			PlxBusSM(const PlxBusSM&);
			PlxBusSM &operator=(const PlxBusSM&);
		};
		PlxBusSM _busSM;
		Core::IdEeprom _idEep;

	public:
		DmyPlxInstrument(Phoenix::ClaimablePciDevice &pci):
			Instrument(makeId(pci)),
			_busSM(_instrInfo, *pci.claim()),
			_idEep(new Core::EepromSection(Core::Eeprom::getNullEeprom()))
		{
			registerCore(_busSM, _idEep, 
						 Core::InstrumentHistory::getNullHistory(), 
						 Core::Eeprom::getNullEeprom());
		}
		~DmyPlxInstrument() {
		}
		const std::string &getInstallDir() const { 
			static std::string installDir = Cosmos::FileUtil::getArchPath();
			return installDir;
		}
		const std::string &getFactoryName() const { 
			return _dmyPlxFactoryName;
		}
		int getResourceSpaceSize() const { return 0; }
		void getThreadableRsrcTable(ThreadableRsrcTable &threadRsrcs) {}
		bool checkAndClearStatus(Core::TesterBus::ErrorStatus &estat) { 
		  	return _busSM.checkAndClearStatus(estat);
		}
  
		void initialize(Core::HWContext&) {}
		void fullReset (Core::HWContext&) {}
		void fastReset (Core::HWContext&) {}
		void instantiateDrivers() {}
			
		void hwProbe (Core::HWContext &hwc) {
			_busSM.findCpiTypeName(hwc);
			_state = Instanciated;
		}
  
	private: // Disallow copies of any kind.
		DmyPlxInstrument(const DmyPlxInstrument&);
		DmyPlxInstrument &operator=(const DmyPlxInstrument&);
	};
	//-----------------------------------------------------------------------------
	//-----------------------------------------------------------------------------

	const std::string _nullStr;
    Cosmos::PooledString icpiName("ICPI"); // Must be before the singleton constructor below
	ICpiConfigurator _singletonSelf;
}

//-----------------------------------------------------------------------------
ICpiConfigurator::ICpiConfigurator() :
  Core::TesterBus::InstrConfigurator(icpiName, icpiName),
	_validConfig(false), _deviceMap(0),
	_plugins(getName())
{
	if (this != &_singletonSelf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "IndependentCpiConfigurator multiple copies not allowed", "");
}

ICpiConfigurator::~ICpiConfigurator()
{
}

const Core::TesterBus::UserSystemTranslator &ICpiConfigurator::getUserSystemTranslator() const
{
	return _icpiTranslator;
}

bool ICpiConfigurator::isValid() const
{
	// If some tables exist we are valid.
	return (_deviceMap != 0) && (!_deviceMap->empty() || !_unConfiguredModules.empty());
}

bool ICpiConfigurator::inSimMode()
{
	return !Phoenix::CpiDevTree::Reference().hasDriver();
}

const std::string &ICpiConfigurator::getSystemId() const
{
	Core::Instrument *inst(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(_managedInstrs.first()));
	if (inst) return inst->getId().serialNum(); 
	return _nullStr;
}

//----------------------------------------------------------------------------------- 
namespace {
    void stuffSimPciInfo(const Phoenix::CpiDevTree::SimIDTable &simTbl) {
        using namespace Phoenix;
        CpiDevTree &dTree(CpiDevTree::Reference());
        if (dTree.hasDriver()) return; // Cannot reload table if on HW.

        PHX_ENUM_LIST simPci {}; // Build sim list of Phx handled Pci devices.
        simPci.numInst = simTbl.size() + 1; // Account for a single ICPI-8604 fabric device added to list.
        simPci.instList = new PHX_ENUM_PARMS[simPci.numInst]{};

        int i(0);
        for(auto itr(simTbl.begin()); itr != simTbl.end(); ++itr, ++i)
            ClaimablePciDevice::fillParms(&simPci.instList[i], ClaimablePciDevice::CPInDevice, itr->first | ((itr->first) << 7));
        if (i < simPci.numInst) { // Add in one PLX front-end device.
            PHX_ENUM_PARMS &plxId(simPci.instList[i]);
            plxId.vendorID = 0x10b5;
            plxId.deviceID = 0x8604;
            plxId.bus      = 0x20;
            plxId.slot     = 0x3f;
            plxId.numBars  = 1;
            plxId.barSize[0] = 0x8000;
        }
        dTree.stuffSimPciInfo(simPci, CpiDevTree::IndMap); // Stuff the map for simulation.
        delete [] simPci.instList; // Done with pci info.
    }
}

//----------------------------------------------------------------------------------- 
bool ICpiConfigurator::probe(bool simMode, const Core::TesterBusIf::InstrumentIDMap &simRef)
{
	if (_deviceMap != 0)	// Already processed, do not re-do.
		return _validConfig;

	_deviceMap = &Phoenix::CpiDevTree::Reference().getIndependentMap();
	_validConfig = false;

	Phoenix::CpiDevTree::SimIDTable simTbl;
	if (_deviceMap->empty() && simMode && !simRef.empty()) {

		// Sim mode:  build a Phx_Parms table from the given simRef table.
		//  but only include Phoenix type instruments.
		for (Core::TesterBusIf::InstrumentIDMap::const_iterator itr(simRef.begin()); itr != simRef.end(); ++itr) {
			int slot(itr->first);
			// Do not include any null instrument info (negSlots) nor non ICpi boards
			const Core::InstrumentId &instrID(itr->second);
			Cosmos::PooledString dName(instrID.getSystemDriverName().c_str());
			if (slot >= 0 &&
			    (Phoenix::ICpi::InstrFactoryItf::getSilo().find(dName) || _plugins.find(dName, false))) {
				if (simTbl.count(slot)) {
					std::ostringstream detail;
					detail<< " Slot " << slot << " cannot contain both " << simTbl[slot] 
						  << " and " << instrID << std::endl;
					COSMOS_THROW(Cosmos::RuntimeError, 
								 "ICpiConfig::probe() Multiple boards on a single slot not allowed",
								 detail.str());
				}
				//std::cout << "ICpiConfig: " << slot << ": " << instrID << std::endl;
				slot &= 0x1f;
				simTbl[slot] = &instrID;
			}
		}
		if (simTbl.empty())
			return false; //  No Phoenix board = nothing to do.

        stuffSimPciInfo(simTbl);
	}
	bool configErr(false);
	std::string hdrName;
	if (!Phoenix::CpiDevTree::Reference().hasDriver()||simMode) hdrName="##ICpiConfigurator-SimMode";
	else hdrName="**ICpiConfigurator";
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log<<hdrName<<": NumDevices=" <<_deviceMap->size()
		   <<std::endl;
		for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
			if (itr->second->isValid())
				log<<"   "<<*itr->second<<std::endl;
	}
	// Create instruments for each Independent CPI.
	for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
		if ((itr->second->getType() & Phoenix::ClaimablePciDevice::CpiDevice) != 0)
			configErr |= _installInstr(*itr->second, simTbl);

	_validConfig = _managedInstrs.any();
	if (!_validConfig &&
		Cosmos::EnvAccess::getInt("ICPI_PLX_FULL_ACCESS", 0)) // Check for unclaimed PLX Switch they may need to be instanitated.
		for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
			if (!itr->second->isClaimed() && (itr->second->getType() == Phoenix::ClaimablePciDevice::GenSwitch)) {
				_validConfig = true;  // Set valid flag.
				break;
			}

	return _validConfig;
}

void ICpiConfigurator::config(Core::InstrumentConfig::ConfigMode cmode)
{
	if (Cosmos::EnvAccess::getInt("ICPI_PLX_FULL_ACCESS", 0)) // Create instrument for each unclaimed PLX Switch.
		// This is handled in the config step3 since other configurators may claim devices in the pci tree during step2=probe.
		for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr)
			if (!itr->second->isClaimed() && (itr->second->getType() == Phoenix::ClaimablePciDevice::GenSwitch)) {
				Cosmos::BitMask availSlots(_icpiSlotMask);
				availSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
				if (!availSlots.any())
					COSMOS_THROW(Cosmos::RuntimeError, "ICpiConfigurator no more room. ",
								 ("Cannot find a slot number for "+itr->second->getName()));
				int slotToUse(availSlots.first());
				std::stringstream idxName;
				idxName<<"ICpi["<<(_managedInstrs.numBits() + _unConfiguredModules.size())<<"]";
				Core::Instrument *instr(new DmyPlxInstrument(*itr->second));
				instr->registerIndexName(idxName.str());
				Core::TesterBus::InstrumentTable::getInstrumentTable().add(slotToUse, instr);
				_managedInstrs += slotToUse;
				std::cout << "  Created Instrument:" << *instr << std::endl;
			}


	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr)
			instr->getBus().busConfig(cmode);
	}
}

void ICpiConfigurator::init()
{
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for(Cosmos::BitMask::iterator sItr(_managedInstrs.begin());	!sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) 
			instr->getBus().busInit();
	}
}

void ICpiConfigurator::powerOnReset(Core::HWContext &hwc)
{
	Cosmos::MicroSecDelay accumDelay(hwc.usDelay());
	Phoenix::ClaimablePciDevice::refreshDriver(); // Assure driver info is reloaded so access is viable.
	Core::TesterBus::InstrumentTable &iTbl(Core::TesterBus::InstrumentTable::getInstrumentTable());
	for (Cosmos::BitMask::iterator sItr(_managedInstrs.begin()); !sItr.atEnd(); ++sItr) {
		Core::Instrument *instr(iTbl.getInstrument(*sItr));
		if (instr) {
			Core::HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay); // Each instr runs with initialized delay.
			instr->powerOnReset(hwc);
		}
	}
	Phoenix::ClaimablePciDevice::refreshDriver(); // Finally have driver reload Instrument level info.
	hwc.usDelay() |= accumDelay;	// Return with accumulated delay from (longest) instrument.
}

void ICpiConfigurator::identifyInstrumentDrivers()
{
	// Load all instrumentDrivers for everything assure everything is identified.
	// Once the lists are emtpy (first pass) this part is a no-op.
	_plugins.loadAll();

	for(Cosmos::Silo::Map::const_iterator itr(Phoenix::ICpi::InstrFactoryItf::getSilo().begin()),
			etr(Phoenix::ICpi::InstrFactoryItf::getSilo().end()); itr != etr; ++itr) {
		Phoenix::ICpi::InstrFactoryItf *factory(dynamic_cast<Phoenix::ICpi::InstrFactoryItf*>(itr->second));
		if (factory)
			factory->identifyUnisonIDrivers();
	}
}

//----------------------------------------------------------------------------------- 
//----------------------------------------------------------------------------------- 
bool ICpiConfigurator::_installInstr(Phoenix::ClaimablePciDevice &pci, const Phoenix::CpiDevTree::SimIDTable &simTbl)
{
	Phoenix::CpiDevTree::SimIDTable::const_iterator simId(simTbl.find(pci.getSlot()));

	Cosmos::BitMask availSlots(_icpiSlotMask);
	availSlots -= Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
	if (!availSlots.any())
		COSMOS_THROW(Cosmos::RuntimeError, "ICpiConfigurator no more room. ",
					 ("Cannot find a slot number for "+pci.getName()));
	int slotToUse(availSlots.first());
	int simSlot(pci.getSlot()+_icpiSlotMask.first());
	if ((simId!=simTbl.end()) && availSlots[simSlot]) 
		slotToUse = simSlot;

	// Create a CpiConfiger to read the IdEeprom.
	std::stringstream idxName;
	idxName<<"ICpi["<<(_managedInstrs.numBits() + _unConfiguredModules.size())<<"]";
	ICpiDevConfig *cpiCfgr(new ICpiDevConfig(pci, slotToUse, idxName.str())); 
	Core::Instrument *instr(cpiCfgr->createInstrument(name(),(simId!=simTbl.end()?simId->second:0),*_deviceMap,_plugins));
	if (instr) {
		instr->registerIndexName(cpiCfgr->getIndexName()); // Register index name prior to asking for slot.
		if (instr->getBus().getSlotId() >= 0)
			slotToUse = (simId != simTbl.end() ? simId->first : instr->getBus().getSlotId());

		delete cpiCfgr; // Configer no longer needed, let instrument take over.
		Core::TesterBus::InstrumentTable::getInstrumentTable().add(slotToUse, instr);
		_managedInstrs += slotToUse;
		std::cout << "  Created Instrument:" << *instr << std::endl;
		return false;
	}
	// Unknown instrument, add cpi module to the unconfigured table.
	_unConfiguredModules[0x40000000 | pci.getPciId()] = cpiCfgr;
	std::cout<<"  Created unconfigured module for "<<*cpiCfgr<<std::endl;
	return true; // Config error.
}

//-----------------------------------------------------------------------------
void ICpiConfigurator::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offsIn)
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
		for(Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(_deviceMap->begin()); itr != _deviceMap->end(); ++itr) {
			Phoenix::ClaimablePciDevice &pci(*itr->second);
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
				for(int j(0); j < pci.getNumBars(); j++)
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
	}
}

//----------------------------------------------------------------------------------- 
