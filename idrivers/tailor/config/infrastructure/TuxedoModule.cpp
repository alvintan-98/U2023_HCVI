/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
#include "TuxedoModule.h" // 1st include to assure can compile standalone.
#include <iomanip>
// PCI registers
#include <linux/pci_regs.h>

using namespace LTXC;
using Tailor::TuxedoModule;

namespace {
	enum { 
		PlxCfgEepSize = 32788,
		PlxCfgSize    = PlxCfgEepSize/2,
		PlxSpareSize  = PlxCfgEepSize-PlxCfgSize,
		PlxCfgStart   = 0,
		PlxSpareStrt  = PlxCfgSize,

		UsbCfgEepSize = 2048,
		UsbCfgSize    = 256, // TI_TUSB73x0 can only use page0 (first 256 bytes) for config.
		UsbSpareSize  = UsbCfgEepSize-UsbCfgSize,
		UsbCfgStart   = 0,
		UsbSpareStrt  = UsbCfgSize

	};
}

//-----------------------------------------------------------------------------
TuxedoModule::TuxedoModule(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci, 
                           Phoenix::CPInModule &cpi):
    InstrumentModule(iInfo, "Tuxedo"),
	_plxSwitch(&pci.getSlotDevice()), 
	_plxEep(iInfo, PlxCfgEepSize, _plxSwitch),
    _usbHost("UsbHost", 2, (pci.numOtherDevs()?&pci.getOtherDevice():0), "TailorUsb,UsbP2_NC"),
	_usbEep(iInfo, PlxCfgEepSize, _usbHost),
	_idEep(0), _bowTieItf(*this, cpi)
{
    if (_plxSwitch.getPci().getDeviceID() == 0x8604) {
        Core::PciDevice &plxDev(_plxSwitch.getPci());
		plxDev.updateInstrInfo (iInfo, getName());

		plxDev.getBarSpace().wr8(0x72, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
                                 | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on upstream port
		plxDev.getBarSpace().wr8(0x1072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
                                 | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on CPI port
		plxDev.getBarSpace().wr8(0x5072, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
                                 | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle on USB port

        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PlxConfig",  PlxCfgStart,  PlxCfgSize));
        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "Plx-Spare",  PlxSpareStrt, PlxSpareSize));   
	}

    if (&_usbHost.getPci() !=  &Core::PciDevice::getNullDevice()) {
        Core::PciDevice &usbDev(_usbHost.getPci());
        usbDev.updateInstrInfo (iInfo, _usbHost.getName());
		usbDev.getConfigSpace().wr8(0x7A, PCI_EXP_DEVSTA_CED | PCI_EXP_DEVSTA_NFED
                                    | PCI_EXP_DEVSTA_FED | PCI_EXP_DEVSTA_URD); // Make sure status bits are clear after power cycle

        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_usbEep, "UsbConfig",  UsbCfgStart,  UsbCfgSize));
        iInfo.getInstr().registerEeprom(*new Core::EepromSection(_usbEep, "Usb-Spare",  UsbSpareStrt, UsbSpareSize));   
	}

	_state = Instanciated;
}

TuxedoModule::~TuxedoModule()
{
}

void TuxedoModule::finalizeConstruction(Core::IdEeprom *idEp, const Core::InstrumentId &refId)
{
    if (idEp) { // If running as a TopHat/ClipOn the TailorID is access through this module.
        _tuxId = refId; // Copy reference ID to our space.
        _idEep = idEp;  // The CPI idEep is the storage device.
        _idEep->registerId(_tuxId); // Reference it to out module id.
    }

	Core::InstrumentBusSM &busSM(getInstrInfo().getInstr().getBus());
    if (_plxSwitch.getPci().getDeviceID() == 0x8604) {
        _plxSwitch.setRegisterBusName("Plx8604");
        busSM.registerRegBus(_plxSwitch.getRegisterBus());
    }

    if (&_usbHost.getPci() !=  &Core::PciDevice::getNullDevice()) {
        busSM.registerRegBus((new Core::PciConfigBus(_usbHost.getPci(), "UsbCfgBus"))->registerToBusManager());
        busSM.registerRegBus((new Core::PciRegBusWrapper(_usbHost.getPci(), 0, "UsbHciBus"))->registerToBusManager());
        busSM.registerRegBus((new Core::PciRegBusWrapper(_usbHost.getPci(), 2, "UsbMsiBus"))->registerToBusManager());

        busSM.registerUsbPort(_usbHost.getPortByIndex(0));
        busSM.registerUsbPort(_usbHost.getPortByIndex(1));
    }
}

Tailor::TailorHwInterface &TuxedoModule::getBowTieHwItf()
{
    return _bowTieItf;
}

const Core::InstrumentId &TuxedoModule::getId() const
{
    if (_idEep) return _tuxId;
    return Core::InstrumentModule::getId(); // Otherwise return default (instrument ID).
}

Core::IdEeprom *TuxedoModule::findIdEeprom() 
{
    return _idEep;
}

bool TuxedoModule::validId(Core::HWContext&)
{
    return _idEep != 0;
}

bool TuxedoModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
	if (!hwc.isSimMode() && (!_plxSwitch.hasDevice())) { // FIXME || !_usbHost.isAlive())) {
		if (str) *str << getStateString(false);
		return false;
	}
	return true;
}

void TuxedoModule::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode cmode)
{								
	if (_state == Configured) 
		_state = isAlive(hwc) ? IsAlive : ConfigError;
}

// Reset from any condition.
void TuxedoModule::selfReset(Core::HWContext &hwc)
{
}

namespace {
	unsigned int _extractSwitchErr(Core::Plx8604::PortDataTable &portErrs, int port, 
								   std::string &estr, Core::Plx8604 &sdev) {
		Core::Plx8604::PortDataTable::iterator itr(portErrs.find(port));
		if (itr == portErrs.end()) return 0;
		unsigned int err = itr->second;
		if (!err) return 0;
		itr->second = 0;		// Clear out err since we are handling it.
		sdev.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)err, true);
		return err;
	}
}

bool TuxedoModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
	Core::Plx8604::PortDataTable switchErrs;
	std::string estr;
	bool err(false);
	int stat(0);
	_plxSwitch.hasError(0,&switchErrs,true);
	// Check the CPU upstream port0 / Lane0
	if ((stat = _extractSwitchErr(switchErrs, 0, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"TailorFE[0]:CPU-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Check the CpiLink: Port1 / Lane4.  8604 hase port4/lane1 mapping.
	if ((stat = _extractSwitchErr(switchErrs, 1, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"TailorFE[4]:Cpi-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Check the DaisyChain link: Port5 / Lane5
	if ((stat = _extractSwitchErr(switchErrs, 5, estr, _plxSwitch)) != 0) {
		std::stringstream msg; msg<<"TailorFE[5]:Link-PciErrs="<<estr; 
		eStat.insertError(getSlotId(), stat, msg.str()); estr =""; err = true; }

	// Grab any remaining unknown port errors.
	for(Core::Plx8604::PortDataTable::iterator itr(switchErrs.begin()), 
			eitr(switchErrs.end()); itr != eitr; ++itr) 
		if (itr->second != 0) {
			_plxSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)itr->second, true);
			std::stringstream msg; msg<<"TailorFE["<<itr->first<<"]:UNKNOWN-PciErrs="<<estr; 
			eStat.insertError(getSlotId(), itr->second, msg.str()); estr =""; err = true; 
		}
	return err;
}

void TuxedoModule::displayConfig(Core::HWContext &hwc, std::ostream &str, 
								   Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
	int mFlgs = flgs;

	if (mFlgs & Core::ConfigDisplay::Config) {
		str<<offs<<*this;
		//		if (!kernelRev.empty() && (kernelRev != "-"))
		//			str<<" Kernel="<<kernelRev;
		//		str<<"  ";
		isAlive(hwc, &str);
		str<<std::endl;
	}
	if (mFlgs & Core::ConfigDisplay::Extra) {
		bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
		_plxSwitch.displayConfig(str, doRaw, offs);
        _usbHost.displayConfig(str,true,offs);
		// CpiFabric extra handled by BusSM module.
	}
	else if (mFlgs & Core::ConfigDisplay::Errors) {
		std::string estr;
		if (_plxSwitch.hasError(&estr)) { str<<offs<<_plxSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
        if (_usbHost.hasError(&estr))   { str<<offs<<_usbHost<<", Errs:"<<estr<<std::endl; estr=""; }
	}
}

//-----------------------------------------------------------------------------
TuxedoModule::BowTieInterface::BowTieInterface(TuxedoModule &par, Phoenix::CPInModule &cpi):
    _parent(par), _cpi(cpi), _layered(this),
    _spi1(cpi.allocateSpiPort(1)), _spi2(cpi.allocateSpiPort(2))
{
}

TuxedoModule::BowTieInterface::~BowTieInterface()
{
}

void TuxedoModule::BowTieInterface::registerLayeredInterface(Tailor::TailorHwInterface &itf)
{
    _layered = &itf;
}

Tailor::TailorHwInterface &TuxedoModule::BowTieInterface::getLayeredInterface()
{
    return *_layered;
}

double TuxedoModule::BowTieInterface::measTemp(Core::HWContext&, int)
{
    return 0;
}

// Measure power voltage (MAX1239EEE).
// Supported tnames are: P24V0_BT_MON, P9V6_BT_MON, P24V0_BT, P9V6_BT, P5V0_USB1 (TODO not on connector), BT_TH_ID_3V3
double TuxedoModule::BowTieInterface::adcPowerMeas(Core::HWContext &hwc, const std::string &tname)
{
  unsigned char wcs(0);
  double divider(1);
  if      (!tname.compare("P24V0_BT_MON")) wcs = 0x0, divider = (24900 + 1050) / 1050;
  else if (!tname.compare("P9V6_BT_MON"))  wcs = 0x2, divider = ( 9090 + 1050) / 1050;
  else if (!tname.compare("P24V0_BT"))     wcs = 0x4, divider = (24900 + 1050) / 1050;
  else if (!tname.compare("P9V6_BT"))      wcs = 0x6, divider = ( 9090 + 1050) / 1050;
  else if (!tname.compare("P5V0_USB1"))    wcs = 0x8, divider = ( 2000 + 1000) / 1000;
  else if (!tname.compare("BT_TH_ID_3V3")) wcs = 0xC, divider = ( 1000 + 1000) / 1000;
  else {
    //COSMOS_THROW(Cosmos::ValueSyntax, ("TuxedoModule::BowTieInterface::adcPowerMeas: invalid "+tname), errStr);
    hwc.getCOut()<<"****I2C_TuxedoModule::BowTieInterface::adcPowerMeas: invalid "<<tname<<std::endl;
    return 0.0;
  }

  Core::I2C_Bus &i2c(_cpi.getI2cBus("CpiId"));
  Cosmos::Mutex::Lock portLock(i2c.getMutex()); // Get access to port.
  i2c.init(hwc,Core::I2C_Bus::S400k); // Select port and set scan speed.

  bool err(false);
  std::string errStr;
  int chipId(0x6A);

  unsigned char wcmd[3];
  unsigned char cval[2];
  wcmd[0] = chipId;
  wcmd[1] = wcs | 0x61; // SE, and Measure selected channel, 
  wcmd[2] = 0xd2;    // Internal Reference, no reset.
  unsigned char rcmd(chipId | 1); 
  for (int trys = 2; trys > 0; --trys) { // Try access 2 times.
    i2c.blockRead(hwc, wcmd,3, &rcmd,1, cval, 2);
    err = i2c.hasError(hwc, &errStr);
    if (!err) break;
  }
  i2c.disable(hwc);			// Done, disable access.

  if (err) {
    //COSMOS_THROW(Cosmos::HwError, ("TuxedoModule::BowTieInterface::adcPowerMeas::"+i2c.name()+" access error"), errStr);
    hwc.getCOut()<<"****I2C_TuxedoModule::BowTieInterface::adcPowerMeas::"<<i2c.name()<<" access error= "<<errStr<<std::endl;
    return 0.0;
  }
  union { // Convert value to 
    short whole;
    unsigned char buff[2];
	} split16;
  split16.whole = 0;

  split16.buff[1] = cval[0];
  split16.buff[0] = cval[1];
  double const lsb(2.048/4096.0);
  double result = (split16.whole & 0xfff); // 12 bit ADC
  result *= lsb;
  result *= divider;
  return result;
}

const Core::InstrumentInfo &TuxedoModule::BowTieInterface::parentInstrInfo()
{
    return _parent.getInstrInfo();
}

Core::RegisterBus &TuxedoModule::BowTieInterface::getRegisterBus()
{
    return _cpi.getRegisterBus("Seg1");
}

Core::I2C_Bus &TuxedoModule::BowTieInterface::getI2cBus(int idx)
{
    if (idx == 1) return _cpi.getI2cBus("CpiB2");
    return _cpi.getI2cBus("CpiB1");
}

int TuxedoModule::BowTieInterface::numI2cBuses()  const
{
    return 2;
}

Core::SPI_Bus &TuxedoModule::BowTieInterface::getSpiBus(int idx) 
{
    if (idx == 1) return _spi2;
    return _spi1;
}

int TuxedoModule::BowTieInterface::numSpiBuses()  const
{
    return 2;
}

Core::JTagPort &TuxedoModule::BowTieInterface::getJTagPort(int idx)
{
    if (idx == 0)
      return _cpi.getJTagPort("JTag1_1");
    else if (idx == 1)
      return _cpi.getJTagPort("JTag2_0");
    else
      return _cpi.getJTagPort("JTag2_1");
    // ToDo: Throw exception if JTAG port out of range
}

int TuxedoModule::BowTieInterface::numJTagPorts() const
{
    return 3;
}

Core::USB_Port &TuxedoModule::BowTieInterface::getUsbPort(int idx)
{
    return _parent._usbHost.getPortByIndex(0);
}

int TuxedoModule::BowTieInterface::numUsbPorts() const
{
    return 1;
}

void TuxedoModule::BowTieInterface::connectToCalBus(Core::HWContext &hwc, bool onOff, unsigned int detail) 
{
    if (!detail) {
        detail = (Phoenix::CPInativeModule::BACKPLANE_HIGH_GUARD_WE |
                  Phoenix::CPInativeModule::BACKPLANE_LOW_SENSE_WE  |
                  Phoenix::CPInativeModule::BACKPLANE_HIGH_SENSE_WE |
                  Phoenix::CPInativeModule::BACKPLANE_LOW_FORCE_WE  |
                  Phoenix::CPInativeModule::BACKPLANE_HIGH_FORCE_WE);
        if (onOff)
            detail |= (Phoenix::CPInativeModule::BACKPLANE_HIGH_GUARD |
                       Phoenix::CPInativeModule::BACKPLANE_LOW_SENSE  |
                       Phoenix::CPInativeModule::BACKPLANE_HIGH_SENSE |
                       Phoenix::CPInativeModule::BACKPLANE_LOW_FORCE  |
                       Phoenix::CPInativeModule::BACKPLANE_HIGH_FORCE);
    }
    _cpi.setCalBusState(hwc, detail);
}

//-----------------------------------------------------------------------------
