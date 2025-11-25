/*************************************************************************\
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "ICpiFrontEnd.h" // Assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/configurator/ClaimableDevice.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/pci/Plx8604.h"
#include "testerbus/manager/TesterBusIf.h"
#include "phoenixItf_ioctl.h"

// PCI registers
#include <linux/pci_regs.h>

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using Phoenix::ICpiFrontEnd;

namespace
{
	const unsigned short LKX_CFG_EEPROM_SIZE = 16384;

	const unsigned short PLX_CFG_SIZE			= LKX_CFG_EEPROM_SIZE - 2048;
	const unsigned short PLX_ID_START			= PLX_CFG_SIZE;
	const unsigned short PLX_ID_SIZE			= 256;
	const unsigned short PLX_SPARE_START	= PLX_ID_START + PLX_ID_SIZE;
	const unsigned short PLX_SPARE_SIZE		= LKX_CFG_EEPROM_SIZE - PLX_SPARE_START;

	const unsigned short PLX_GPIO_DIR			= 0x62C;
	const unsigned short PLX_GPIO_IN			= 0x63C;
	const unsigned short PLX_GPIO_OUT			= 0x644;

	const unsigned short GPIO_LCRF_CFG_N	= 0x0080;	// GPIO #7 unised
	const unsigned short GPIO_CPI_LCRF_N	= 0x0040;	// GPIO #6 unused
	const unsigned short GPIO_CPI_CFG_N		= 0x0020;	// GPIO #5 == CPI config pin; active low.
	const unsigned short GPIO_SPI_CPI_N		= 0x0010;	// GPIO #4 == Direct SPI to CPI Code Flash.
	const unsigned short GPIO_SPI_CPI_RD	= 0x0008;	// GPIO #3 == SPI CPI code Data readback bit
	const unsigned short GPIO_SPI_DWRITE	= 0x0004;	// GPIO #2 == SPI Data write bit
	const unsigned short GPIO_SPI_CLK       = 0x0002;	// GPIO #1 == SPI Clk bit
	const unsigned short GPIO_SPI_CS_N		= 0x0001;	// GPIO #0 == SPI ChipSelect/
	const unsigned short GPIO_CPI_PMASK		= 0x001F;	// GPIO signals use for CPI programming.

	unsigned int _extractSwitchErr(Core::Plx8604::PortDataTable& portErrs, int port, std::string& estr, Core::Plx8604& sdev)
	{
		Core::Plx8604::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end())
			return 0;
		unsigned int err = itr->second;
		if (!err)
			return 0;
		itr->second = 0;        // Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}

    class Plx8604LoadPort : public Phoenix::CpiFpga::LoadPort {
        class SpiBus : public Core::SPI_Bus {
            Core::Plx8604            _plx8604;
            Core::Plx8604::CfgEeprom _plxCfgEep; // Config space.
            Cosmos::Mutex _mutex;
        public:
            SpiBus(const Core::InstrumentInfo&);
            ~SpiBus();

            void finalizeConstruction();
            Core::Plx8604 &getPlx() { return _plx8604; }
            Cosmos::Mutex &getMutex() { return _mutex; }

            void disable(Core::HWContext&);
            void finalize(Cosmos::Mutex&);
            bool hasError(Core::HWContext&, std::string *s=0);
            void init (Core::HWContext&, int, SpiMode);
            void read (Core::HWContext&, unsigned char data[], int, bool);
            void write(Core::HWContext&, const unsigned char data[], int, bool);
                    
        private: // Disallow copies of any kind.
            SpiBus(const SpiBus&);
            SpiBus &operator=(const SpiBus&);
        };
        SpiBus _spiBus;

    public:
        Plx8604LoadPort(const Core::InstrumentInfo&);
        ~Plx8604LoadPort();
        Core::SPI_Bus &getSpiBus() { return _spiBus; }
        Core::Plx8604 &getPlx()    { return _spiBus.getPlx(); }
        void triggerLoad(Core::HWContext&);
        void finalizeConstruction() { _spiBus.finalizeConstruction(); }
    private: // Disallow copies of any kind.
        Plx8604LoadPort(const Plx8604LoadPort&);
        Plx8604LoadPort &operator=(const Plx8604LoadPort&);
    };
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
ICpiFrontEnd::ICpiFrontEnd(const Core::InstrumentInfo& iInfo, Phoenix::ClaimablePciDevice &pciDev, 
                           const Phoenix::ClaimablePciDevice::PciMap &pciMap, const std::string &name) :
    InstrumentModule(iInfo, name),
    _loadPort(new Plx8604LoadPort(iInfo)),
    _pciFabric(iInfo, pciDev, Phoenix::InstrumentPciFabric::NativeCPI, _loadPort)
{
    Core::PciDevice* parDev(0);
	// Find our (unclaimed) parent 8604 device.  DevID assures we will see parent before our pciDev.
	Phoenix::ClaimablePciDevice::PciMap parMap; // [bus#] = parentDevice.
	for (Phoenix::ClaimablePciDevice::PciMap::const_iterator itr(pciMap.begin()), 
             etr(pciMap.end()); itr != etr; ++itr) {
		Phoenix::ClaimablePciDevice* dev(itr->second);
		if (dev->getSBus()) { // Switch / bridge / port
			if (dev->getSBus() != pciDev.getBus())
				parMap[dev->getSBus()] = dev;
			else {
				while (!dev->getNumBars()) {
					if (parMap.count(dev->getBus()))
						dev = parMap[dev->getBus()];
					else
						break;
				}
				if (!dev->isClaimed() && (dev->getNumBars() > 0) && (dev->getDeviceID() == 0x8604))
					parDev = dev->claim(); // Found parent.  Claim it.

				break; // No need to scan list further.
			}
		}
	}

    if (!parDev && Core::TesterBusIf::isSimMode()) { // Create device for simMode
        struct _PHX_ENUM_PARMS simParms;
        memset(reinterpret_cast<void*>(&simParms), 0, sizeof simParms);
        int busId8604 = 3<<5;
        int busIdCpi  = 4<<5;

        Phoenix::ClaimablePciDevice::fillParms(&simParms, Phoenix::ClaimablePciDevice::GenSwitch, busId8604);
        simParms.numBars = 1;
        simParms.barSize[0] = 0x20000;
        simParms.deviceID = 0x8604;
        simParms.sbus = busIdCpi>>5;
        parDev = new Phoenix::ClaimablePciDevice(simParms, 0); //Plx8604 switch
    }

	if (parDev) {
		parDev->updateInstrInfo(iInfo, getName());
        static_cast<Plx8604LoadPort*>(_loadPort)->getPlx().updateDevice(*parDev);
		parDev->getBarSpace().wr8(0x72, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					  | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on upstream port
		parDev->getBarSpace().wr8(0x1072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					  | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on CPI port
		parDev->getBarSpace().wr8(0x5072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
					  | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on aux port
	}
	_state = Instanciated;
}

ICpiFrontEnd::~ICpiFrontEnd()
{
}

void ICpiFrontEnd::finalizeConstruction()
{
    static_cast<Plx8604LoadPort*>(_loadPort)->finalizeConstruction();
}

void ICpiFrontEnd::configFinalize(Core::HWContext& hwc, Core::InstrumentModule::ConfigMode)
{
	if (_state == Configured)
		_state = isAlive(hwc) ? IsAlive : ConfigError;
}



//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool ICpiFrontEnd::isAlive(Core::HWContext& hwc, std::ostream* str) const
{
	if (!hwc.isSimMode() && !static_cast<Plx8604LoadPort*>(_loadPort)->getPlx().hasDevice()) {
		if (str)
			*str << getStateString(false);
		return false;
	}
	return getInstrInfo().getInstr().getBus().isAlive(hwc, str);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool ICpiFrontEnd::checkAndClearStatus(Core::TesterBus::ErrorStatus& eStat)
{
	Core::Plx8604::PortDataTable switchErrs;
	std::string estr;
	bool err(false);
	int stat(0);

    Core::Plx8604 &p8604(static_cast<Plx8604LoadPort*>(_loadPort)->getPlx());

	p8604.hasError(0, &switchErrs, true);
	// Check the CPU upstream port0 / Lane0
	if ((stat = _extractSwitchErr(switchErrs, 0, estr, p8604)) != 0) {
		std::stringstream msg;
		msg << getName()<<"[0]:CPU-PciErrs=" << estr;
		eStat.insertError(getSlotId(), stat, msg.str());
		estr = ""; err = true; 
    }

	// Check the CpiLink: Port1 / Lane4.  8604 hase port4/lane1 mapping.
	if ((stat = _extractSwitchErr(switchErrs, 1, estr, p8604)) != 0) {
		std::stringstream msg;
		msg << getName()<<"[4]:Cpi-PciErrs=" << estr;
		eStat.insertError(getSlotId(), stat, msg.str());
		estr = ""; err = true;
    }

	// Check the DaisyChain link: Port5 / Lane5
	if ((stat = _extractSwitchErr(switchErrs, 5, estr, p8604)) != 0) {
		std::stringstream msg;
		msg << getName()<<"[5]:Link-PciErrs=" << estr;
		eStat.insertError(getSlotId(), stat, msg.str());
		estr = ""; err = true; 
    }

	// Grab any remaining unknown port errors.
	for(Core::Plx8604::PortDataTable::iterator itr(switchErrs.begin()),
            eitr(switchErrs.end()); itr != eitr; ++itr)
		if (itr->second != 0) {
			p8604.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
			std::stringstream msg;
			msg << getName()<<"[" << itr->first << "]:UNKNOWN-PciErrs=" << estr;
			eStat.insertError(getSlotId(), itr->second, msg.str());
			estr = ""; err = true;
		}

	if ((stat = _pciFabric.hasError(&estr, true)) != 0) {
		std::stringstream msg;
		msg << getName()<<":CPI-PciErrs=" << estr;
		eStat.insertError(getSlotId(), stat, msg.str());
		estr = ""; err = true; 
    }

	return err;
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void ICpiFrontEnd::displayConfig(Core::HWContext& hwc, std::ostream& str,
                                 Core::ConfigDisplay::Flags flgs, const std::string& offs) const
{
    const std::string &krev(_pciFabric.kernelRev());
	int mFlgs = flgs;

	if (mFlgs & Core::ConfigDisplay::Config) {
		str << offs << *this;
        if (!krev.empty()) str<<" Kernel="<<krev;
		str << "  ";
		isAlive(hwc, &str);
		str << std::endl;
	}
    Core::Plx8604 &p8604(static_cast<Plx8604LoadPort*>(_loadPort)->getPlx());
	if (mFlgs & Core::ConfigDisplay::Extra) {
		bool doRaw(mFlgs & Core::ConfigDisplay::Raw);
		p8604.displayConfig(str, doRaw, offs);
		// CpiFabric extra handled by BusSM module.
	}
	else if (mFlgs & Core::ConfigDisplay::Errors) {
		std::string estr;
		if (p8604.hasError(&estr)) {
            str << offs << p8604 << ", Errs:" << estr << std::endl;
			estr = ""; 
        }
		if (_pciFabric.hasError(&estr)) {
            str << offs << _pciFabric << ", Errs:" << estr << std::endl;
			estr = ""; 
        }
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// GpioLoadPort methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Plx8604LoadPort::Plx8604LoadPort(const Core::InstrumentInfo &iInfo): _spiBus(iInfo)
{
}

Plx8604LoadPort::~Plx8604LoadPort()
{
}

void Plx8604LoadPort::triggerLoad(Core::HWContext& hwc)
{
	if (_spiBus.getPlx().hasDevice()) {
		Core::Register& reg(hwc.getRegister());
		reg.setRegisterBus(_spiBus.getPlx().getRegisterBus());
		reg.write(PLX_GPIO_OUT, 0x00A0);                                        // set Cfg (inactive)
		reg.write(PLX_GPIO_DIR, 0x0800);                                        // enable output drive on GPIO 5 (CPI config)
		reg.write(PLX_GPIO_OUT, 0x0000);                                        // set Cfg low (Active)
		Cosmos::MicroSecDelay::wait(20);                                        // 20us config pulse.
		reg.write(PLX_GPIO_OUT, 0x00A0);                                        // set Cfg (inactive)
		reg.write(PLX_GPIO_DIR, 0);                                                 // disable output.
		reg.write(PLX_GPIO_OUT, 0);                                                 // zero out all bits.
	}
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Plx6804LoadPort::SpiBus methods
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Plx8604LoadPort::SpiBus::SpiBus(const Core::InstrumentInfo &iInfo):
    SPI_Bus("PlxCodeSpi"), 
    _plxCfgEep(iInfo, LKX_CFG_EEPROM_SIZE, _plx8604)
{
}

Plx8604LoadPort::SpiBus::~SpiBus()
{
}

void Plx8604LoadPort::SpiBus::finalizeConstruction()
{
    if (_plx8604.hasDevice()) {
        Core::Instrument &instr(_plxCfgEep.getInstrInfo().getInstr());
        _plx8604.setRegisterBusName("Plx8604");
        Core::RegisterBus& plxBus(_plx8604.getRegisterBus());
        instr.getBus().registerRegBus(plxBus);
		instr.registerEeprom(*new Core::EepromSection(_plxCfgEep, "PlxConfig", 0, PLX_CFG_SIZE));
    }
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool Plx8604LoadPort::SpiBus::hasError(Core::HWContext&, std::string *str)
{
    if (_plx8604.hasDevice()) return false;

    if (str) *str += "No PCIDevice for 6804";
	return true; // No device is an error condition for ths spi interface.
}

void Plx8604LoadPort::SpiBus::init(Core::HWContext& hwc, int, Core::SPI_Bus::SpiMode mode)
{
    if (mode != Core::SPI_Bus::SPIMode0) {
        std::stringstream detail;
        detail<<"SpiMode="<<mode;
        COSMOS_THROW(Cosmos::RuntimeError, "Plx6804FrontEnd::SpiBus::init SpiMode not supported.", detail.str());
    }

    if (!_plx8604.hasDevice()) return;

	Core::Register& reg(hwc.getRegister());
	reg.setRegisterBus(_plx8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
	reg.write(PLX_GPIO_DIR, 0x22a);  // Drive Mux select[4], DOut[2], DCLk[1], CS_N[0].
	reg.write(PLX_GPIO_OUT, 0x001);  // Switch to GPIO Spi control, Clk 0, CS off.
}

void Plx8604LoadPort::SpiBus::disable(Core::HWContext& hwc)
{
    if (!_plx8604.hasDevice()) return;
	Core::Register& reg(hwc.getRegister());
	reg.setRegisterBus(_plx8604.getRegisterBus());
	reg.write(PLX_GPIO_DIR, 0x001);  // Clock 0, CS Off.
	reg.write(PLX_GPIO_OUT, 0x011);  // SPI control off, CS off.
	reg.read(PLX_GPIO_IN);
	reg.write(PLX_GPIO_DIR, 0x000);  // Disable all output drive.
	reg.read(PLX_GPIO_IN);
}

//-----------------------------------------------------------------------------------------------------------------------------
void Plx8604LoadPort::SpiBus::write(Core::HWContext& hwc, const unsigned char data[], int size, bool maintainCs)
{
    if (!_plx8604.hasDevice()) return;
	Core::Register& reg(hwc.getRegister());
	reg.setRegisterBus(_plx8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0, CS on.
	for (int i(0); i < size; ++i) {
		for (int j(8), val(data[i]); --j >= 0; val <<= 1) {
			int dval((val & 0x80) >> 5); // MSB first, DOUT is bit2 0x4.
			reg.write(PLX_GPIO_OUT, dval | 0x000);  // Clock 0,  Write bit, CS on.
			reg.write(PLX_GPIO_OUT, dval | 0x002);  // Clock 1,  Write bit, CS on.
		}
	}
	if (!maintainCs)
		reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
}

void Plx8604LoadPort::SpiBus::read(Core::HWContext& hwc, unsigned char data[], int size, bool maintainCs)
{
    if (!_plx8604.hasDevice()) return;
	Core::Register& reg(hwc.getRegister());
	reg.setRegisterBus(_plx8604.getRegisterBus());
	reg.write(PLX_GPIO_OUT, 0x002);  // Clock 1, CS on.
	for (int i(0); i < size; ++i) {
		unsigned char val(0);
		for (int j(8); --j >= 0;) {
			reg.write(PLX_GPIO_OUT, 0x002);  // Clock 1,  CS on.
			reg.write(PLX_GPIO_OUT, 0x000);  // Clock 0,  CS on, Data outputs on falling edge.
			reg.write(PLX_GPIO_OUT, 0x000); // Dummy delay for read.
			val <<= 1; // MSB first, DIN is bit3, 0x8
			int rv(reg.read(PLX_GPIO_IN));
			val |= (rv >> 3) & 1;
		}
		data[i] = val;
	}
	if (!maintainCs)
		reg.write(PLX_GPIO_OUT, 0x001);  // Clock 0, disable Cs.
}

//-----------------------------------------------------------------------------------------------------------------------------
