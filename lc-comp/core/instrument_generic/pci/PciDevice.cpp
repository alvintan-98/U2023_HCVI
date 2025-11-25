/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "PciDevice.h" // Assure can compile standalone
#include "testerbus/hwaccess/Register.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Core::PciDevice;
using Core::PciConfigBus;
using Core::PciRegBusWrapper;

//--------------------------------------------------------------------------
namespace {
	int pciCapSize(unsigned int val) {
		switch (val & 0xff) {
		case 0x01: return 8;	// PCI-PM   =  8bytes.
		case 0x05: return 16;	// PCI-MSI  = 24bytes.
		case 0x06: return 12;	// PCI-MSIX = 12bytes.
		case 0x0D: return 8;	// PCI-SubID=  8bytes.
		case 0x10: 				// PCIe 1.0/1.1 = 32bytes, 2.0 = 32bytes.
			return ((val&0x00070000) < 0x00020000) ? 28 : 60;
		default: return 4;
		}
	}

	int pcieCapSize(unsigned int val) {
		switch (val & 0xffff) {
		case 0x0001: return 44;	// PCIe-AdvancedErr = 44bytes.
		case 0x0002: return 32;	// PCIe-VirtualChan = 32+bytes.
		case 0x0003: return 12;	// PCIe-SNum        = 12bytes.
		case 0x0004: return 16;	// PCIe-PowerBudget = 16bytes.
		case 0x000D: return 12;	// PCIe-ExtendCapId = 12bytes.
		case 0x0012: return 48;	// PCIe-MuliCast    = 48bytes.
		default: return 4;
		}
	}

	typedef std::vector<unsigned int> CfgData;
	const char *labelCapLine(int base, int idx, const CfgData &tbl) {
		if (base == 0x00) {
			if          (idx ==  0) return "Dev/VenID Stat/Cmd  Class/Rev HdrT/CSiz";
			else if (!(tbl[3] & 0x00ff0000)) { // Type0 Device header.
				if      (idx ==  4) return "BAR0      BAR1      BAR2      BAR3";
				else if (idx ==  8) return "BAR4      BAR5      CBusPtr   SDID/SVID";
				else if (idx == 12) return "RomBase        CPtr           IntContrl";
				return "** Unknown BridgeType";
			} // Type1 Switch/Bridge header.
			else     if (idx ==  4) return "BAR0      BAR1      Sec Cntrl SStt/IOLm";
			else     if (idx ==  8) return "MemLimits PreFetch  UpPreLimt UpPreBase";
			else     if (idx == 12) return "IOLimBase      CPtr RomBase   BCtl/ICtl";
			return "** Unknown BaseType";
		}
		if (base < 0x100) {
			switch (tbl[0] & 0xff) {
			case 0x01: return "PCI-PM";
			case 0x05: return "PCI-MSI";
			case 0x06: return "PCI-MSIX";
			case 0x0D: return "PCI-SubID";
			case 0x10: 
				if (idx != 0) return "PCIe";
				if ((tbl[0]&0x000f0000) < 0x00020000) return "PCIe V1.1";
				return "PCIe V2.0";
			default: return "** unknown PCI Entended";
			}
		}
		switch (tbl[0] & 0xffff) {
		case 0x0001: return "PCIe-AdvancedErr";
		case 0x0002: return "PCIe-VirtualChan";
		case 0x0003: return "PCIe-SNum";
		case 0x0004: return "PCIe-PowerBudget";
		case 0x000D: return "PCIe-ExtendCapId";
		case 0x0012: return "PCIe-MultiCast";
		default: 
			if (base == 0x100) return "empty PCIe Extended";
			return "** unknown PCIe Extended";
		}
	}

	std::string decodePcieCap(unsigned int cap) 
	{
		std::stringstream sstr;
		cap >>= 16;				// Offset to version.
		sstr<<"Ver"<<(cap&0xf);
		cap >>= 4;				// Offset to type;
		switch(cap&0xf) {
		case 0x0: sstr<<", EndPntT0"; break;
		case 0x1: sstr<<", EndPntT1"; break;
		case 0x4: sstr<<", RootPort"; break;
		case 0x5: sstr<<", UpStream"; break;
		case 0x6: sstr<<", DnStream"; break;
		case 0x7: sstr<<", toPCIBrg"; break;
		case 0x8: sstr<<", fromPCIB"; break;
		default: sstr<<", --rsv"<<std::hex<<(cap&0xf)<<std::dec<<"--"; break;
		}
		cap >>= 4;				// Offset to slotImp;
		if ((cap & 1) != 0)
			sstr<<", SlotImp";
		cap >>= 1;				// Offset to IntMsgNum
		if ((cap & 0x1f) != 0)
			sstr<<", MSIOffs"<<(cap&0x1f);
		return sstr.str();
	}

	std::string decodePcieDev(unsigned int cap, unsigned int csr) 
	{
		std::stringstream sstr;
		sstr<<"DEVCap: PLd=";
		switch(cap&0x7) {
		case 0x0: sstr<<128; break;
		case 0x1: sstr<<256; break;
		case 0x2: sstr<<512; break;
		case 0x3: sstr<<1024; break;
		case 0x4: sstr<<2048; break;
		default: sstr<<"*unkn"<<(cap&0x7); break;
		}
		if ((cap&0x18) != 0) sstr<<", PFnc"<<((cap&0x18)/0x8);
		sstr<<", Tag="<<(!(cap&0x20)?"5b":"8b");
		if ((cap&0x1000) != 0) sstr<<", ATB";
		if ((cap&0x2000) != 0) sstr<<", ATI";
		if ((cap&0x4000) != 0) sstr<<", PWI";
		if ((cap&0x8000) != 0) sstr<<", RBErr";

		sstr<<"; CTL:";
		if (csr & 0x0001) sstr<<" CErEN";
		if (csr & 0x0002) sstr<<" NFeEN";
		if (csr & 0x0004) sstr<<" FErEN";
		if (csr & 0x0008) sstr<<" USrEN";
		if (csr & 0x000f) sstr<<",";
		if (csr & 0x0010) sstr<<" RxOdr,";
		sstr<<" PLd=";
		switch((csr&0x00e0)/0x20) {
		case 0x0: sstr<<128; break;
		case 0x1: sstr<<256; break;
		case 0x2: sstr<<512; break;
		case 0x3: sstr<<1024; break;
		case 0x4: sstr<<2048; break;
		default: sstr<<"*unkn"<<((csr&0xe0)/0x20); break;
		}
		sstr<<", Tag="<<(!(cap&0x0100)?"5b":"8b");
		if ((cap&0x0200) != 0) sstr<<", PFnc";
		if ((cap&0x0400) != 0) sstr<<", AuxPM";
		if ((cap&0x0800) != 0) sstr<<", NoSnoop";
		sstr<<", MRd=";
		switch((csr&0x7000)/0x1000) {
		case 0x0: sstr<<128; break;
		case 0x1: sstr<<256; break;
		case 0x2: sstr<<512; break;
		case 0x3: sstr<<1024; break;
		case 0x4: sstr<<2048; break;
		case 0x5: sstr<<4096; break;
		default: sstr<<"*unkn"<<((csr&0x7000)/0x1000); break;
		}
		if (cap & 0x8000) sstr<<", BrTry";
		csr>>=16;				// Shift to status part.
		sstr<<"; STAT:";
		if (csr & 0x0001) sstr<<" CEr";
		if (csr & 0x0002) sstr<<" NFe";
		if (csr & 0x0004) sstr<<" FEr";
		if (csr & 0x0008) sstr<<" USr";
		if (csr & 0x0010) sstr<<" APw";
		if (csr & 0x0020) sstr<<" DPd";
		return sstr.str();
	}

	std::string decodePcieLnk(unsigned int cap, unsigned int csr) 
	{
		std::stringstream sstr;
		sstr<<"LNKCap: ";
		switch(cap&0xf) {
		case 0x1: sstr<<"2.5G"; break;
		case 0x2: sstr<<"5.0G"; break;
		default: sstr<<"SpeedX"<<(cap&0xf); break;
		}
		sstr<<", "<<((cap&0x03f0)/0x10)<<" lanes"
			<<", port"<<((cap&0xff000000)/0x1000000);
		sstr<<"; CTL: ASPM=";
		switch(csr&0x003) {
		case 0x1: sstr<<"L0P"; break;
		case 0x2: sstr<<"*R*"; break;
		case 0x3: sstr<<"L1P"; break;
		default: sstr<<"Dis"; break;
		}
		sstr<<", RCB="<<(!(csr&0x04)?"64b":"128b");
		if ((csr&0x0010) != 0) sstr<<", LDis";
		if ((csr&0x0040) != 0) sstr<<", CClk";
		csr>>=16;
		sstr<<"; STAT: ";
		switch(csr&0xf) {
		case 0x1: sstr<<"2.5G"; break;
		case 0x2: sstr<<"5.0G"; break;
		default: sstr<<"SpeedX"<<(cap&0xf); break;
		}
		sstr<<", "<<((csr&0x03f0)/0x10)<<" lanes";
		if (csr & 0x0400) sstr<<", TrainErr";
		if (csr & 0x0800) sstr<<", Train";
		if (csr & 0x1000) sstr<<", SltClk";
		return sstr.str();
	}

	std::string decodePcieSlt(unsigned int cap, unsigned int csr) 
	{
		std::stringstream sstr;
		sstr<<"SLTCap: SlotNum="<<((cap&0xfff80000)/0x80000);
		return sstr.str();
	}

	//------------------------------------------------------
	//------------------------------------------------------
	class NoopConfig : public PciDevice::ConfigSpace {
	public:
		NoopConfig() {}
		~NoopConfig() {}
		void wr8 (unsigned int offs, unsigned char)  {}
		void wr16(unsigned int offs, unsigned short) {}
		void wr32(unsigned int offs, unsigned int)   {}
		unsigned char  rd8 (unsigned int) { return 0; }
		unsigned short rd16(unsigned int) { return 0; }
		unsigned int   rd32(unsigned int) { return 0; }
	private: // Disallow copying of any type.
		NoopConfig(const NoopConfig&);
		NoopConfig &operator=(const NoopConfig&);
	};
	NoopConfig _noopCfgSpace;
	//------------------------------------------------------
	class NoopPciDev : public PciDevice {
	public:
		NoopPciDev(): PciDevice(Core::InstrumentInfo::getNullInfo(), "PciNoop") {
			_noopCfgSpace.setParent(*this);
		}
		~NoopPciDev() {}
		void updateInfo(const Core::InstrumentInfo&, const std::string&) {}
		bool checkStatus(std::ostream&, bool) { return false; }
		ConfigSpace &getConfigSpace() { return _noopCfgSpace; }
		void *getBar(unsigned int) { return 0; }
		int getBarSize(unsigned int) { return 0; }
		int devIoctl(int, unsigned int, void*) { return 0; }
	private: // Disallow copying of any type.
		NoopPciDev(const NoopPciDev&);
		NoopPciDev &operator=(const NoopPciDev&);
	};
	NoopPciDev _noopPciDevice;
	//------------------------------------------------------
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
PciDevice              &PciDevice::getNullDevice() { return _noopPciDevice; }
PciDevice::ConfigSpace &PciDevice::getNullConfig() { return _noopCfgSpace; }
//--------------------------------------------------------------------------
PciDevice::PciDevice(const Core::InstrumentInfo &iInfo, const std::string &n):
	_iInfo(&iInfo), _name(n)
{
}

PciDevice::~PciDevice()
{
	for(unsigned int i(0); i < _bars.size(); ++i)
		if (_bars[i]) delete _bars[i];

	TokenAccessMap::iterator tokItr = _tokenAccess.begin();
	for(; tokItr !=_tokenAccess.end(); ++tokItr)
		if (tokItr->second != NULL) delete tokItr->second;
}

void PciDevice::updateInstrInfo(const Core::InstrumentInfo &iInfo, const std::string &name)
{
	if (this == &getNullDevice()) return; // Do not update if Null Device.
	_iInfo = &iInfo;
	if (!name.empty()) _name  = name;
}

const Core::InstrumentInfo &PciDevice::getInstrInfo() const 
{
	if (_iInfo) return *_iInfo;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 ("PciDevice:"+_name+" invalid condition"), "InstrumentInfo not available");
}

bool PciDevice::hasInstrInfo() const
{
	return _iInfo != 0 && &Core::InstrumentInfo::getNullInfo() !=_iInfo;
}

bool PciDevice::isPcieDevice()
{
	return getConfigSpace().getPcieOffset() != 0;
}

bool PciDevice::softErrIsWarning()
{
	return Cosmos::EnvAccess::getInt("CORE_PCIE_SOFTERR_WARNING");
}

PciDevice::ErrorMask PciDevice::hasError(std::string *msg, bool clr)
{
	return getConfigSpace().hasError(msg, clr);
}

void PciDevice::displayConfig(std::ostream &ostr, bool detail, const std::string &offs)
{
	std::string emsg;
	ErrorMask errs(hasError(&emsg));
	if(Cosmos::OStreamFlags::isXml(ostr)) {
		ostr << "<PciDevice>"<<getName()
			 << "<Id>" << getPciId()<< "</Id>";
		if (errs) ostr <<"<Errors>"<<emsg<<"</Errors>";
		if (detail) {
			ostr<<std::endl<<"<CfgSpace>";
			getConfigSpace().displayConfig(ostr, true, offs+" ");
			ostr<<"</CfgSpace>"<<std::endl;
		}
		ostr << "</PciDevice>"<<std::endl;
	}
	else {
		ostr <<offs<<*this;
		for(int i(0); i < 6; ++i)
			if (getBarSize(i) > 0) {
				unsigned int bar(getConfigSpace().rd32(0x10+i*4));
				ostr<<" "<<((bar&1)?"IO[":"BAR[")<<i<<"]="<<std::hex<<bar
					<<"["<<getBarSize(i)<<"]"<<std::dec;
				
			}

		if (detail) getConfigSpace().printPcie(ostr," ");
		else if (errs) ostr <<", Stat="<<emsg;
		ostr <<std::endl;
	}
}

PciDevice::BarSpace &PciDevice::getBarSpace(unsigned int idx)
{
	if (idx < _bars.size())
		return *_bars[idx];

	void *barAddr(getBar(idx));
	if (barAddr != NULL) {
		_bars.resize(idx, NULL);
		PciDevice::BarSpace *newBar(new Core::PciDevice::BarSpace(*this, barAddr, getBarSize(idx)));
		_bars.push_back(newBar);
	}
	else {
		const std::string &iName((hasInstrInfo()?getInstrInfo():InstrumentInfo::getNullInfo()).getName());
		std::string str("Index = 0");
		str[8]+=idx;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (iName+":PciDevice:"+_name+" Attempt to access invalid BAR region"), str);
	}
	return *_bars[idx];
}

//--------------------------------------------------------------------------
void PciDevice::registerAccessToken(const std::string tok, TokenAccess *regItem) 
{
	std::pair<TokenAccessMap::iterator, bool> insRslt = _tokenAccess.insert(std::pair<const std::string, TokenAccess*>(tok, regItem));
	if (!insRslt.second) {
		const std::string &iName((hasInstrInfo()?getInstrInfo():InstrumentInfo::getNullInfo()).getName());
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (iName+":PciDevice:"+_name+" Attempt to register duplicate AccessToken"), "");
	}
}

PciDevice::TokenAccess *PciDevice::findAccessToken(const std::string &tok) const
{
	TokenAccessMap::const_iterator tokItr = _tokenAccess.find(tok);
	if (tokItr == _tokenAccess.end())
		return NULL;
	return tokItr -> second;
}

//--------------------------------------------------------------------------
PciDevice::InvokeToken::InvokeToken(Core::HWContext &hwc, const PciDevice &_pci, const std::string &_name):
	_hwc(hwc)
{
	_token = _pci.findAccessToken(_name);
	if (_token)
		_saveVal = _token -> push(_hwc);
}

PciDevice::InvokeToken::~InvokeToken()
{
	if (_token)
		_token -> pop(_hwc, _saveVal);
}

//--------------------------------------------------------------------------
void PciDevice::print(std::ostream &str) const
{
	str<<getName();
	unsigned int id(getPciId());
	if (id != 0) 
		str<<" PciID"<<std::hex<<std::setfill('0')
		   <<std::setw(5)<<id<<std::dec<<std::setfill(' ');
}

namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const PciDevice &dev)
	{
		dev.print(str);
		return str;
	}
}}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
PciDevice::ConfigSpace::ConfigSpace(PciDevice *p) :
	_parent(p), _pcieOffs(-1)
{
}

PciDevice::ConfigSpace::~ConfigSpace()
{
}

//--------------------------------------------------------------------------
unsigned int PciDevice::ConfigSpace::getPcieOffset()
{
	if (_pcieOffs < 0) { // Only scan first time.
		_pcieOffs = 0; // Default to not present.
		for (int base(rd32(0x34) & 0xff); ((base!=0) && (base!=0xff)); ) {
			int cap(rd32(base));
			if ((cap & 0xff) == 0x10) {
				_pcieOffs = base; // Found PCIe block, done.
				break;
			}
			base = (cap&0xff00) / 0x100; // Move to next block.
		}
	}
	return _pcieOffs;
}

//--------------------------------------------------------------------------
void PciDevice::ConfigSpace::displayConfig(std::ostream &ostr, bool detail, const std::string &offs)
{
	int base(0);				// Base address of given section.
	while(true) {
		CfgData tbl; 
		unsigned int val(rd32(base));
		tbl.push_back(val);
		int size((base == 0x00) ? // Base PCI config is 64 bytes.
				 (((val==0) || (val==0xffffffff)) ? 4 : (detail?0x40:0x10)) :
				 (base < 0x100) ? pciCapSize(tbl[0]) : pcieCapSize(tbl[0]));
		for(int i(4); i<size; i+=4) {
			val = rd32(base+i);
			tbl.push_back(val);
		}

		ostr<<std::hex<<std::setfill('0');
		for(int grp(0); grp<(int)tbl.size(); grp+=4) {
			ostr<<std::hex<<std::setfill('0')
				<<offs<<"["<<std::setw(3)<<base+grp*4<<"]= ";
			for(int i(0); i<4; ++i) {
				if ((i+grp) < (int)tbl.size()) ostr<<std::setw(8)<<tbl[grp+i]<<" ";
				else                           ostr<<"         ";
			}
			ostr<<labelCapLine(base,grp,tbl)<<std::endl;
		}
		ostr<<std::dec<<std::setfill(' ');

		// Determine next section.
		if      (base ==  0x00) base = (tbl.size() < 14) ? 0 : tbl[13] & 0xff;
		else if (base >= 0x100) base = (tbl[0] & 0xfff00000) >> 20;
		else {
			if ((tbl[0] & 0x000000ff) == 0x10) _pcieOffs = base; // Save pcieOffs
			base = (tbl[0] & 0x0000ff00) >> 8;
			if (!base && (_pcieOffs!=0)) base = 0x100; // Include PCIe config display.
		}
		if (!base) break; 		// No next pointer, done with display.
	}
	if (detail && (_pcieOffs > 0)) {
		ostr<<std::endl;
		ostr<<"PCIe Info:"
			<<decodePcieCap(rd32(_pcieOffs))<<std::endl
			<<decodePcieDev(rd32(_pcieOffs+0x04),rd32(_pcieOffs+0x08))<<std::endl
			<<decodePcieLnk(rd32(_pcieOffs+0x0C),rd32(_pcieOffs+0x10))<<std::endl
			<<decodePcieSlt(rd32(_pcieOffs+0x14),rd32(_pcieOffs+0x18))<<std::endl
			<<std::endl;
	}
}

bool PciDevice::ConfigSpace::printPcie(std::ostream &ostr, const std::string &offs)
{
	int base(getPcieOffset());
	if (base == 0) return false;		// Nothing to display.

	unsigned int devCap(rd32(base));
	unsigned int devCsr(rd32(base+0x08));
	unsigned int lnkCap(rd32(base+0x0C));
	unsigned int lnkCsr(rd32(base+0x10));
	ostr<<offs<<"PCIeV"<<((devCap&0xf0000)/0x10000)<<"-";
	switch((devCap&0xf00000)/0x100000) {
	case 0x0: ostr<<"EPT0"; break;
	case 0x1: ostr<<"EPT1"; break;
	case 0x4: ostr<<"Root"; break;
	case 0x5: ostr<<"UpPort"<<((lnkCap&0xff000000)/0x1000000); break;
	case 0x6: ostr<<"Port"  <<((lnkCap&0xff000000)/0x1000000); break;
	case 0x7: ostr<<"toPCIBrg"; break;
	case 0x8: ostr<<"fromPCIB"; break;
	default:  ostr<<"Xrsv"<<std::hex<<((devCap&0xf00000)/0x100000)<<std::dec<<"X"; break;
	}
	int lanes((lnkCsr&0x03f00000)/0x00100000);
	ostr<<", "<<lanes<<"lane"<<((lanes>1)?"s":"")<<"@Gen"<<((lnkCsr&0xf0000)/0x10000);
	ostr<<", PLd=";
	switch((devCsr&0x00e0)/0x20) {
	case 0x0: ostr<<128; break;
	case 0x1: ostr<<256; break;
	case 0x2: ostr<<512; break;
	case 0x3: ostr<<1024; break;
	case 0x4: ostr<<2048; break;
	default:  ostr<<"*unkn"<<((devCsr&0xe0)/0x20); break;
	}
	if (((devCsr&0x00e0)/0x20) != ((devCsr&0x7000)/0x1000)) {
		ostr<<", MRd=";
		switch((devCsr&0x7000)/0x1000) {
		case 0x0: ostr<<128; break;
		case 0x1: ostr<<256; break;
		case 0x2: ostr<<512; break;
		case 0x3: ostr<<1024; break;
		case 0x4: ostr<<2048; break;
		case 0x5: ostr<<4096; break;
		default: ostr<<"*unkn"<<((devCsr&0x7000)/0x1000); break;
		}
	}
	if (devCsr & 0x8000) ostr<<", BTy";
	ostr<<", RCB="<<(!(lnkCsr&0x04)?"64b":"128b");
	std::string estr;
	if (devCsr & 0x000f0000)
		ostr<<", Stat="<<createMsg(estr,((ErrorMask)(devCsr>>16)),true);
	return true;
}

namespace {
	//------------------------------------------------------
	// Pci status:
	enum { 
		PCI_STATBYTE = 0x7,
		PCI_MPERR = 0x01,
		PCI_STABT = 0x08,
		PCI_RTABT = 0x10,
		PCI_RMABT = 0x20,
		PCI_SSERR = 0x40,
		PCI_DPERR = 0x80,
		PCI_STATMASK = 0xf9
	};
}

PciDevice::ErrorMask PciDevice::ConfigSpace::hasError(std::string *msg, bool clr)
{
	int base(getPcieOffset());
	if (base == 0) { // Read PCI status and display.
		unsigned int rStat = (rd8(PCI_STATBYTE) & PCI_STATMASK);
		if (!rStat) return PCI_NoError; // No error.
		if (msg) createPciStatMsg(*msg, rStat);
		if (clr) wr8(PCI_STATBYTE, rStat);
		return (ErrorMask)TesterBus::ErrorStatus::FatalErr; // Any bit set is a fatal error.
	}

	unsigned int eStat = (rd8(base+0x0a) & AssignedErrorBits);
	if (eStat & PCIE_FatalErr) eStat |= TesterBus::ErrorStatus::FatalErr;
	if (eStat & (PCIE_NonFatalErr | PCIE_NonSupported)) eStat |= TesterBus::ErrorStatus::WarnErr;
	if (eStat & PCIE_CorrectableErr) {
		if (softErrIsWarning()) 
			eStat |= TesterBus::ErrorStatus::WarnErr;
		else
                        eStat &= ~PCIE_CorrectableErr; // SPR191267. Suppress correctable error entirely
	}
	if (msg) createMsg(*msg, (ErrorMask)eStat, true);
	if (clr) wr8(base+0x0a,0x0f);
	return (ErrorMask)eStat;
}

std::string &PciDevice::ConfigSpace::createPciStatMsg(std::string &msg, unsigned int rStat) const
{
	int errs(0);
	if (rStat & PCI_MPERR) { if (!msg.empty()) msg+=","; msg+="MastParity"; errs++; }
	if (rStat & PCI_SSERR) { if (!msg.empty()) msg+=","; msg+="SigSys"; errs++; }
	if (rStat & PCI_DPERR) { if (!msg.empty()) msg+=","; msg+="DetParity"; errs++; }
	if (errs) msg += " Err";
	errs = 0;
	if (rStat & PCI_STABT) { if (!msg.empty()) msg+=","; msg+="SigTarg"; errs++; }
	if (rStat & PCI_RTABT) { if (!msg.empty()) msg+=","; msg+="RecTarg"; errs++; }
	if (rStat & PCI_RMABT) { if (!msg.empty()) msg+=","; msg+="RecMast"; errs++; }
	if (errs) msg += " Abort";
	errs = 0;
	return msg;
}

std::string &PciDevice::ConfigSpace::createMsg(std::string &msg, PciDevice::ErrorMask emsk, bool isPCIe) const
{
	int errs(0);
	int eStat = emsk & AssignedErrorBits;
	if (isPCIe) { 
		if (eStat & PCIE_CorrectableErr) { msg+="Correctable"; errs++; }
		if (eStat & PCIE_NonFatalErr)    { if (!msg.empty()) msg+="+"; msg+="NonFatal"; errs++; }
		if (eStat & PCIE_FatalErr)       { if (!msg.empty()) msg+="+"; msg+="Fatal"; errs++; }
		if (errs) msg += " Err";
		if (errs>1) msg += "s";
		if (eStat & PCIE_NonSupported)   { if (!msg.empty()) msg+="&"; msg+="NonSupportedMsgType"; errs++; }
	}
	else {
		if (eStat & PCI_WarnMessage)  { if (!msg.empty()) msg+=","; msg+="Warn"; errs++; }
		if (eStat & PCI_FatalMessage) { if (!msg.empty()) msg+=","; msg+="Fatal"; errs++; }
		if (errs) msg += " Err";
		if (errs>1) msg += "s";
		if (eStat & PCI_InfoMessage)  { if (!msg.empty()) msg+=","; msg+="InfoMsg"; errs++; }
	}
	return msg;
}

//--------------------------------------------------------------------------
//-----------------------------------------------------------------------------
PciDevice::MappedConfig::MappedConfig(Core::PciDevice &p, void *a):
	ConfigSpace(&p), _baseAddr(a)
{
}

PciDevice::MappedConfig::~MappedConfig()
{
}

void PciDevice::MappedConfig::wr8(unsigned int offs, unsigned char val)
{
	offs &= 0xfff;
	*((unsigned char*)_baseAddr+offs) = val;
}

void PciDevice::MappedConfig::wr16(unsigned int offs, unsigned short val)
{
	offs &= 0xffe;
	*((unsigned short*)((unsigned char*)_baseAddr+offs)) = val;
}

void PciDevice::MappedConfig::wr32(unsigned int offs, unsigned int val)
{
	offs &= 0xffc;
	*((unsigned int*)((unsigned char*)_baseAddr+offs)) = val;
}

unsigned char PciDevice::MappedConfig::rd8(unsigned int offs) 
{
	offs &= 0xfff;
	return *((unsigned char*)_baseAddr+offs);
}

unsigned short PciDevice::MappedConfig::rd16(unsigned int offs) 
{
	offs &= 0xffe;
	return *((unsigned short*)((unsigned char*)_baseAddr+offs));
}

unsigned int PciDevice::MappedConfig::rd32(unsigned int offs) 
{
	offs &= 0xffc;
	return *((unsigned int*)((unsigned char*)_baseAddr+offs));
}

//--------------------------------------------------------------------------
//--------------------------------------------------------------------------
PciDevice::BarSpace::BarSpace(PciDevice &p, void *ba, unsigned int mz):
	_parent(p), _baseAddr(ba), _size(mz)
{
}

PciDevice::BarSpace::~BarSpace()
{
}

void PciDevice::BarSpace::wr8 (unsigned int offs, unsigned char val)
{
	if (offs < _size) 
		*((unsigned char*)((unsigned char *)_baseAddr+offs)) = val;
}

void PciDevice::BarSpace::wr16(unsigned int offs, unsigned short val)
{
	offs &= ~1;
	if (offs < _size-1) 
		*((unsigned short*)((unsigned char *)_baseAddr+offs)) = val;
}

void PciDevice::BarSpace::wr32(unsigned int offs, unsigned int val)
{
	offs &= ~3;
	if (offs < _size-3) 
		*((unsigned int*)((unsigned char *)_baseAddr+offs)) = val;
}

unsigned char PciDevice::BarSpace::rd8 (unsigned int offs)
{
	if (offs < _size) 
		return *((unsigned char*)((unsigned char *)_baseAddr+offs));
	return 0;
}

unsigned short PciDevice::BarSpace::rd16(unsigned int offs)
{
	offs &= ~1;
	if (offs < _size-1) 
		return *((unsigned short*)((unsigned char *)_baseAddr+offs));
	return 0;
}

unsigned int PciDevice::BarSpace::rd32(unsigned int offs)
{
	offs &= ~3;
	if (offs < _size-3) 
		return *((unsigned int*)((unsigned char *)_baseAddr+offs));
	return 0;
}

//------------------------------------------------------------------------------
//---------------------------------------------------------------------------
PciConfigBus::PciConfigBus(PciDevice& dev, const std::string &nam):
	_pciDev(dev), _name(nam)
{
}

PciConfigBus::~PciConfigBus()
{
}

std::string PciConfigBus::getName(bool fullPath) const 
{
	if (!fullPath) 
		return _name.empty() ? _pciDev.getName() : _name;

	std::stringstream busName;
	try {
		busName<<_pciDev.getInstrInfo().getPathName();
	}
	catch (...) {
		busName<<_pciDev.getName()<<":PciID"<<std::hex<<_pciDev.getPciId()<<std::dec;
		if (_name.empty()) return busName.str();
	}
	Cosmos::BaseException::clearException();
	busName<<".";
	if (_name.empty()) busName<<_pciDev.getName();
	else busName<<_name;
	return busName.str();

}

int PciConfigBus::getBaseRsrc() const
{
	if (_pciDev.hasInstrInfo()) return _pciDev.getInstrInfo().getSlotId();
	return -1;
}

unsigned int PciConfigBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&,
								   Core::Register&, bool)
{
	return funcC & 0xffc;		// Config space is limited to 4K. RegBus is 32bit access only.
}

void PciConfigBus::setResource(const Core::Resource&, Core::Register& reg)
{
	reg.setRsrcCode(0);
}

void PciConfigBus::write(unsigned int hwaddr, unsigned int value)
{
	_pciDev.getConfigSpace().wr32(hwaddr,value);
}

unsigned int PciConfigBus::read(unsigned int hwaddr)
{
	return _pciDev.getConfigSpace().rd32(hwaddr);
}

Core::HwStatus::TagPtr PciConfigBus::getTag(unsigned int udly) 
{
	// Do a dummy read of location 0(slot0/vendorId) on the .
	read(0);
	// This assures the data path is flushed up to the current data.
	return new Core::BasicDelayTag(udly);
}

//------------------------------------------------------------------------------
PciRegBusWrapper::PciRegBusWrapper(Core::PciDevice &p, int id, const std::string &n):
	_pciDev(p), _name(n), _memMap(p.getBar(id)), _addrMask(p.getBarSize(id)-1)
{
	if (!_memMap) _addrMask = 0;
	else _addrMask &= ~3; // Mask lower bits for a 32bit aligned address.
}

PciRegBusWrapper::~PciRegBusWrapper()
{
}

std::string PciRegBusWrapper::getName(bool fullPath) const 
{
	if (!fullPath) 
		return _name.empty() ? _pciDev.getName() : _name;

	std::stringstream busName;
	try {
		busName<<_pciDev.getInstrInfo().getPathName();
	}
	catch (...) {
		busName<<_pciDev.getName()<<":PciID"<<std::hex<<_pciDev.getPciId()<<std::dec;
		if (_name.empty()) return busName.str();
	}
	Cosmos::BaseException::clearException();
	busName<<".";
	if (_name.empty()) busName<<_pciDev.getName();
	else busName<<_name;
	return busName.str();
}

int PciRegBusWrapper::getBaseRsrc() const
{
	if (_pciDev.hasInstrInfo()) return _pciDev.getInstrInfo().getSlotId();
	return -1;
}

unsigned int PciRegBusWrapper::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool)
{
	return funcC & _addrMask;
}

void PciRegBusWrapper::setResource(const Core::Resource&, Core::Register& reg)
{
	reg.setRsrcCode(0);
}

void PciRegBusWrapper::write(unsigned int hwaddr, unsigned int value)
{
	if (_memMap) 
		*((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
}

unsigned int PciRegBusWrapper::read(unsigned int hwaddr)
{
	if (!_memMap) return 0;
	return *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
}

Core::HwStatus::TagPtr PciRegBusWrapper::getTag(unsigned int udly) 
{
	// Do a dummy read of location 0(slot0/vendorId) on the .
	read(0);
	// This assures the data path is flushed up to the current data.
	return new BasicDelayTag(udly);
}

//------------------------------------------------------------------------------
