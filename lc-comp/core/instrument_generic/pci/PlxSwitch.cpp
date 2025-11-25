/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PlxSwitch.h" // 1st include to assure can compile standalone.
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/hwaccess/HWContext.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include <iomanip>
#include <sstream>

using namespace LTXC;
using Core::PlxSwitch;

namespace {
	const unsigned int DEV_STAT  = 0x0070;
	const unsigned int DEV_ERRCORRECTABLE = 0x00010000;
	const unsigned int DEV_ERRNONFATAL    = 0x00020000;
	const unsigned int DEV_FATAL          = 0x00040000;
	const unsigned int DEV_UNSUP_REQST    = 0x00080000;

	const unsigned int PORT_LINK_CAP  = 0x0074;
	const unsigned int PORT_LINK_STAT = 0x0078;

	const unsigned int EEP_CTL     = 0x0260;
	const unsigned int EEP_DATA    = 0x0264;
	const unsigned int EEP_CLKFREQ = 0x0268;
	const unsigned int EEP_UPADDR  = 0x026C;

	const unsigned int EEP_MAXADDR   = 0x00007FFF; // Limit to 32kbyte based address.

	const unsigned int EEP_ADDRL     = 0x00001FFF; // EEP lower Address field for 8k DWords.

	const unsigned int EEP_CMDMSK    = 0x0000E000;
	const unsigned int EEP_CMD_WRSR  = 0x00002000;
	const unsigned int EEP_CMD_WRITE = 0x00004000;
	const unsigned int EEP_CMD_READ  = 0x00006000;
	const unsigned int EEP_CMD_WRDS  = 0x00008000;
	const unsigned int EEP_CMD_RDSR  = 0x0000A000;
	const unsigned int EEP_CMD_WREN  = 0x0000C000;

	const unsigned int EEP_PSTMSK    = 0x00030000;
	const unsigned int EEP_NOT_PSNT  = 0x00000000;
	const unsigned int EEP_ISVALID   = 0x00010000;
	const unsigned int EEP_NOTVALID  = 0x00030000;

	const unsigned int EEP_CMD_BUSY  = 0x00040000;
	const unsigned int EEP_ADDWOVD   = 0x00200000;
	const unsigned int EEP_AWD1BY    = 0x00400000;
	const unsigned int EEP_AWD2BY    = 0x00800000;
	const unsigned int EEP_AWD3BY    = 0x00C00000;
	const unsigned int EEP_AWDMSK    = 0x00C00000;
	const unsigned int EEP_AWDMSK_LO = 22;
	const unsigned int EEP_WR_BUSY   = 0x01000000;
	const unsigned int EEP_WEN       = 0x02000000;
	const unsigned int EEP_BP        = 0x0C000000;
	const unsigned int EEP_WRSTAT    = 0x70000000;
	const unsigned int EEP_WRSTAT_LO = 28;
	const unsigned int EEP_WPEN      = 0x80000000;

	const unsigned int EEP_SPDSELMSK = 0x00000007;
	const unsigned int EEP_SPD_1M    = 0x00000000;	// <dflt> 1MHz clock speed
	const unsigned int EEP_SPD_2M    = 0x00000001;
	const unsigned int EEP_SPD_5M    = 0x00000002;
	const unsigned int EEP_SPD_10M   = 0x00000003;
	const unsigned int EEP_SPD_18M   = 0x00000006;

	const std::string _genTypeName("PlxSwitch");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
PlxSwitch::PlxSwitch(Core::PciDevice *pci):
	_eepGpioMutex(__FILE__), _pci(pci), _plxBus(0), _regBus(0)
{
	if (_pci) _determineConfig();
}

PlxSwitch::~PlxSwitch()
{
	if (_plxBus) delete _plxBus;
}

void PlxSwitch::updateDevice(Core::PciDevice &p)
{
	_pci = &p;
	_determineConfig();
}

const std::string &PlxSwitch::typeName() const
{
	return _genTypeName;
}

const std::string &PlxSwitch::getName() const
{
	if (_pci) return _pci->getName();
	return typeName();
}

Core::PciDevice &PlxSwitch::getPci() const
{
	if (_pci) return *_pci;
	return PciDevice::getNullDevice();
}

Core::RegisterBus &PlxSwitch::getRegisterBus()
{
	if (!_regBus) {
		_plxBus = new PlxRegisterBus(getPci());
		_regBus = &_plxBus->registerToBusManager();
	}
	return *_regBus;	
}

void PlxSwitch::setRegisterBusName(const std::string &name)
{
	if (!_regBus) {
		_plxBus = new PlxRegisterBus(getPci(), name);
		_regBus = &_plxBus->registerToBusManager();
	}
}

int PlxSwitch::getCfgSpaceOffset(PciDevice &pci) const
{
    if (hasDevice()) {
        if (pci.getPciId() == getPci().getPciId()) {
            return -2; // Upstream port offset needs HW scan to determine.  Caller should handle this with known info.
        }
        if ((pci.getBus()  == getPci().getSBus()) &&
            (pci.getBarSize(0) == 0) &&	// See if part of our internal topology.
            (pci.getSBus() != 0))
            return pci.getSlot() * 0x1000; // Plx switch defaults to 4K CfgSpace per port.
    }
    return -1;
}

//-----------------------------------------------------------------------------
int PlxSwitch::findConnectedPort(Core::PciDevice &pci)
{
	if (!hasDevice()) return -1; // No device, has no connections.

	PortMap::iterator itr(_portMap.find(pci.getBus()));
	if (itr != _portMap.end()) return itr->second; // Found port.

	if ((pci.getBus()  == getPci().getSBus()) &
		(pci.getBarSize(0) == 0) &&	// See if part of our internal topology.
		(pci.getSBus() != 0))
		_portMap[pci.getSBus()] = pci.getSlot(); // Yes, capture system assigned bus#

	return -1;
}

//-----------------------------------------------------------------------------
unsigned int PlxSwitch::getPortLinkCap(Core::HWContext &hwc, int port) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	return (reg.read((port * 0x1000) + PORT_LINK_CAP) >> 4) & 0x3f;
}

unsigned int PlxSwitch::getPortLinkStat(Core::HWContext &hwc, int port) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	return (reg.read((port * 0x1000) + PORT_LINK_STAT) >> 20) & 0x3f;
}

double PlxSwitch::getPortLinkSpeed(Core::HWContext &hwc, int port) 
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBus());
	return ((reg.read((port * 0x1000) + PORT_LINK_STAT) >> 16) & 0xf) * 2.5e9;
}

const PlxSwitch::PortDataTable &PlxSwitch::getConfigPorts() const
{
	return _portConfig;
}

//-----------------------------------------------------------------------------
void PlxSwitch::_determineConfig() 
{
	_portConfig.clear();
	if (!_pci) return;
	int numPorts(_pci->getBarSize(0) / 0x1000);
	if (!numPorts) return;
	bool simMode(TesterBusIf().isSimMode());
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(int i(0); i<numPorts; ++i) {
		//Stop uninitialize memory read in simulation mode (purify/valgrind).
		if (simMode) bar.wr32(((i * 0x1000) + PORT_LINK_CAP),0);
		unsigned int width((bar.rd32((i * 0x1000) + PORT_LINK_CAP) >> 4) & 0x3f);
		if (width && (width != 0x3f))
			_portConfig[i]=width;
	}
}

void PlxSwitch::getActivePorts(PlxSwitch::PortDataTable &act, PlxSwitch::PortSpeeds &pSpd) const
{
	act.clear();
    pSpd.clear();
	if (_portConfig.empty()) return;
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	for(PortDataTable::const_iterator itr(_portConfig.begin()); itr != _portConfig.end(); ++itr) {
		unsigned int rval(bar.rd32((itr->first * 0x1000) + PORT_LINK_STAT));
		int width = (rval >> 20) & 0x3f;
		if (width) {
			act[itr->first] = width;
            pSpd[(rval >> 16) & 0xf] += itr->first;
		}
	}
}

//-------------------------------------------------------------------------------
namespace {
	std::string stripSpace(const Cosmos::BitMask &bm) {
		std::stringstream bstr;
		bstr<<bm;
		std::string istr(bstr.str());
		std::string ostr;
		for(unsigned int i(0); i < istr.size(); ++i) {
			char c(istr[i]);
			if (!isspace(c)) ostr += c;
		}
		return ostr;
	}
}

Core::PciDevice::ErrorMask PlxSwitch::hasError(std::string *msg, PlxSwitch::PortDataTable *eStat, bool clr) const 
{
    if (!_pci || _portConfig.empty()) return (PciDevice::ErrorMask)0;

	PortDataTable lclErr;
	if (eStat) eStat->clear();
	else eStat = &lclErr;		// Assure is always valid.
	int accumErr(0);
	PciDevice::BarSpace &bar(getPci().getBarSpace());
	unsigned int sErrMsk(0);
	for(PortDataTable::const_iterator itr(_portConfig.begin()); itr != _portConfig.end(); ++itr) {
		unsigned int rval(bar.rd8((itr->first * 0x1000) + DEV_STAT+2));
		if (rval) {
			if (clr) bar.wr8((itr->first * 0x1000) + DEV_STAT+2,0x0f);
			if (rval & PciDevice::PCIE_FatalErr) rval |= TesterBus::ErrorStatus::FatalErr;
			else if ((rval & PciDevice::PCIE_NonFatalErr) ||
					 (rval & PciDevice::PCIE_NonSupported)) rval |= TesterBus::ErrorStatus::WarnErr;
			else if (rval & PciDevice::PCIE_CorrectableErr) {
			  if (PciDevice::softErrIsWarning())
			    rval |= TesterBus::ErrorStatus::WarnErr;
			  else
			    rval &= ~PciDevice::PCIE_CorrectableErr; // SPR 166299. Don't report correctable errors
			}
			(*eStat)[itr->first] = rval;
			accumErr |= rval;
		}
	}
	PciDevice::ErrorMask eMsk((PciDevice::ErrorMask)accumErr);
	if (accumErr && msg) {
		Cosmos::BitMask  cErr; // Correctable,
		Cosmos::BitMask nfErr; // Non-Fatal,
		Cosmos::BitMask  fErr; // Fatal
		Cosmos::BitMask nsErr; // NonSupported msg type
		for(PortDataTable::const_iterator itr(eStat->begin()); itr != eStat->end(); ++itr) {
			if (itr->second & PciDevice::PCIE_CorrectableErr) cErr += itr->first;
			if (itr->second & PciDevice::PCIE_NonFatalErr)   nfErr += itr->first;
			if (itr->second & PciDevice::PCIE_FatalErr)       fErr += itr->first;
			if (itr->second & PciDevice::PCIE_NonSupported)  nsErr += itr->first;
		}
		std::stringstream detail;
		if (fErr.any())  detail<<" "<<stripSpace(fErr) <<"=Fatal;";
		if (nfErr.any()) detail<<" "<<stripSpace(nfErr)<<"=NonFatal;";
		if (cErr.any())  detail<<" "<<stripSpace(cErr) <<"=Correctable;";
		if (nsErr.any()) detail<<" "<<stripSpace(nsErr)<<"=NonSupport;";
		*msg = detail.str();
	}
	return eMsk;
}

void PlxSwitch::displayConfig(std::ostream &ostr, bool detail, const std::string &offs) const
{
	if (!_pci) {
        ostr<<offs<<*this<<" **NO PCI DEVICE**"<<std::endl;
        return;
    }
    else getPci().displayConfig(ostr, true, offs);

	// Display Active / non-active ports/stations.
	PortDataTable actPorts;
	PortSpeeds speeds;
	getActivePorts(actPorts, speeds);
	Cosmos::BitMask c16Ports,a16Ports; 
	Cosmos::BitMask c8Ports, a8Ports; 
	Cosmos::BitMask c4Ports, a4Ports; 
	Cosmos::BitMask c2Ports, a2Ports; 
	Cosmos::BitMask c1Ports, a1Ports; 
	for(PortDataTable::const_iterator itr(_portConfig.begin()); itr != _portConfig.end(); ++itr) {
		if      (itr->second == 16) c16Ports+= itr->first;
		else if (itr->second ==  8)  c8Ports+= itr->first;
		else if (itr->second ==  4)  c4Ports+= itr->first;
		else if (itr->second ==  2)  c2Ports+= itr->first;
		else if (itr->second ==  1)  c1Ports+= itr->first;
	}
	for(PortDataTable::iterator itr(actPorts.begin()); itr != actPorts.end(); ++itr) {
		if      (itr->second == 16) a16Ports+= itr->first;
		else if (itr->second ==  8)  a8Ports+= itr->first;
		else if (itr->second ==  4)  a4Ports+= itr->first;
		else if (itr->second ==  2)  a2Ports+= itr->first;
		else if (itr->second ==  1)  a1Ports+= itr->first;
	}
	ostr<<offs<<" PortConfig:";
	if (c16Ports.any()) ostr<<stripSpace(c16Ports)<<"=16L; ";
	if (c8Ports.any())  ostr<<stripSpace(c8Ports)<<"=8L; ";
	if (c4Ports.any())  ostr<<stripSpace(c4Ports)<<"=4L; ";
	if (c2Ports.any())  ostr<<stripSpace(c2Ports)<<"=2L; ";
	if (c1Ports.any())  ostr<<stripSpace(c1Ports)<<"=1L; ";
	ostr<<"Active:";
	if (a16Ports.any()) ostr<<stripSpace(a16Ports)<<"=16L; ";
	if (a8Ports.any())  ostr<<stripSpace(a8Ports)<<"=8L; ";
	if (a4Ports.any())  ostr<<stripSpace(a4Ports)<<"=4L; ";
	if (a2Ports.any())  ostr<<stripSpace(a2Ports)<<"=2L; ";
	if (a1Ports.any())  ostr<<stripSpace(a1Ports)<<"=1L; ";
    const char *sep="";
    for(auto const &x : speeds) {
        ostr<<sep<<"Gen"<<x.first<<"Ports:"<<stripSpace(x.second);
        sep="; ";
    }
    std::string emsg;
    if (hasError(&emsg)) ostr<<"; PortErrs:"<<emsg;
	ostr<<std::endl;
	if (hasDevice() && detail) {
		int numPorts(_pci->getBarSize(0) / 0x1000);
		unsigned char *baddr((unsigned char*)_pci->getBar(0));
		for(int i(0); i<numPorts; ++i) { // walk ports and display active ports.
			PciDevice::MappedConfig portCfg(*_pci,&baddr[i*0x1000]);
			if (portCfg.rd32(0) != 0) {
				ostr<<"** Port["<<i<<"] *************************************************"<<std::endl;
				portCfg.displayConfig(ostr, true, offs+" ");
			}
		}
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
PlxSwitch::CfgEeprom::CfgEeprom(const Core::InstrumentInfo &iInfo, int memSize, PlxSwitch &par):
	HwEeprom(iInfo, (par.getName()+":Eep"), memSize), _parent(par)
{
}

PlxSwitch::CfgEeprom::~CfgEeprom()
{
}

//-----------------------------------------------------------------------------
unsigned int PlxSwitch::CfgEeprom::_cmdWait(Core::Register &reg) // Wait for the controller command.
{
	Cosmos::MicroSecDelay tout(8000); // 8ms timeout delay.
	Cosmos::CpuTickTime startTime;
	int checks(0);
	for(int trys(2); (trys > 0); ) {
		unsigned int rval(reg.read(EEP_CTL));
		if (!(rval & EEP_CMD_BUSY)) return rval;
		Cosmos::MicroSecDelay::wait(250); // Wait 50us before rechecking.
		checks++;
		if (tout.isDone()) --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<"Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError, "Plx::CfgEeprom: Command wait timeout.", detail.str());
}
	
unsigned int PlxSwitch::CfgEeprom::_waitReady(Core::Register &reg)  // Wait for Eeprom ready.
{
	_cmdWait(reg);					// Assure last command is fully processed.
	Cosmos::MicroSecDelay tout(8000); // 8ms timeout delay.
	Cosmos::CpuTickTime startTime;
	int checks(0);
	for(int trys(2); (trys > 0); ) {
		reg.write(EEP_CTL, EEP_CMD_RDSR | EEP_ADDWOVD | EEP_AWD2BY);
		unsigned int rval(_cmdWait(reg)); // Do not check status until command is fully processed.
		if (!(rval & EEP_WR_BUSY)) return rval;
		checks++;
		if (tout.isDone()) --trys;
	}
	Cosmos::CpuTickTime stopTime;
	std::stringstream detail;
	detail<<"Wait delay= "<<Cosmos::SecondsValue(stopTime.time(startTime))
		  <<", num checks= "<<checks;
	COSMOS_THROW(Cosmos::HwError, "Plx::CfgEeprom: TimeOut detected on access.", detail.str());
}

void PlxSwitch::CfgEeprom::_init(Core::Register &reg)
{
	_waitReady(reg);
	reg.write(EEP_CTL, EEP_CMD_WRDS | EEP_ADDWOVD | EEP_AWD2BY); // Assure CS is disabled and 2 byte address width
	_cmdWait(reg);
	reg.write(EEP_UPADDR, 0);
	reg.write(EEP_CLKFREQ, EEP_SPD_5M); // Default to 5MHz
	_cmdWait(reg);
}

bool PlxSwitch::CfgEeprom::hasError(Core::HWContext &hwc, std::string *str)
{
	Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent.getRegisterBus());
	unsigned int hwval(_waitReady(reg));
	Cosmos::Mutex::Lock lock(_parent._eepGpioMutex);
	bool err(false);
	if ((hwval & EEP_CMD_BUSY) != 0) {
		if (str) *str+= "stuck Busy";
		err = true;
	}
	if ((hwval & EEP_WR_BUSY) != 0) {
		if (str) {
			if (err) *str += ", ";
			*str+= "EepWrite stuck Busy";
		}
		err = true;
	}
	unsigned int presense(hwval & EEP_PSTMSK);
	if (presense != EEP_ISVALID) {
		if (str) {
			if (err) *str += ", ";
			if (presense == EEP_NOTVALID)
				*str+= "SpiDevice not valid";
			else *str+= "SpiDevice not present";
		}
		err = true;
	}
	return err;
}

int PlxSwitch::CfgEeprom::eWrite(Core::HWContext &hwc, int addr, const unsigned char data[], int sz, bool,bool)
{
	if (sz <= 0) return 0;

	Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent.getRegisterBus());
	Cosmos::Mutex::Lock lock(_parent._eepGpioMutex);

	addr &= EEP_MAXADDR;		// Limit to 32k bytes.

	_init(reg);
	int idx(0);
	for(; idx < sz;) {
		unsigned char wrData[4];
		int bytes = addr & 3; // Handle unaligned address
		int algnAddr = addr/4;
		if (bytes != 0 || (idx+4 > sz)) {// If unaligned address or size, get EEPROM contents first and overwrite selected bytes
			reg.write(EEP_CTL, EEP_CMD_READ | EEP_ADDWOVD | EEP_AWD2BY | (algnAddr));
			_waitReady(reg);
			*(unsigned int *)wrData = reg.read(EEP_DATA);
		}
		addr += (4-bytes);
		for (;bytes < 4 && idx < sz;bytes++,idx++)
			wrData[bytes] = data[idx];
		_waitReady(reg);
		reg.write(EEP_DATA, *(unsigned int *)wrData);
		reg.write(EEP_CTL, EEP_CMD_WREN  | EEP_ADDWOVD | EEP_AWD2BY | algnAddr);
		_cmdWait(reg);
		reg.write(EEP_CTL, EEP_CMD_WRITE | EEP_ADDWOVD | EEP_AWD2BY | algnAddr);
		_cmdWait(reg);
	}
	return idx;
}

int PlxSwitch::CfgEeprom::eRead(Core::HWContext &hwc, int addr, unsigned char data[], int sz)
{
	if (sz <= 0) return 0;

	Register &reg(hwc.getRegister());
	reg.setRegisterBus(_parent.getRegisterBus());
	Cosmos::Mutex::Lock lock(_parent._eepGpioMutex);

	addr &= EEP_MAXADDR;		// Limit to 32k bytes.

	_init(reg);
	int idx(0);
	for(; idx < sz;) {
		reg.write(EEP_CTL, EEP_CMD_READ | EEP_ADDWOVD | EEP_AWD2BY | (addr/4));
		_cmdWait(reg);
		unsigned char rdData[4];
		*(unsigned int *)rdData = reg.read(EEP_DATA);
		int bytes = addr & 3; // Handle unaligned address
		addr += (4-bytes);
		for (;bytes < 4 && idx < sz;bytes++,idx++)
		  data[idx] = rdData[bytes];
	}
	return idx;
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const PlxSwitch &dev)
	{
		str<<dev.getPci().getName()<<" "<<dev.typeName()<<":ID"<<std::setfill('0')<<std::hex
		   <<std::setw(5)<<dev.getPci().getPciId()<<std::setfill(' ')<<std::dec;
		return str;
	}
}}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
