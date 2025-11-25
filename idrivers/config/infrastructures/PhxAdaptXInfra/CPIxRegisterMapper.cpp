/*************************************************************************\    
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CPIxRegisterMapper.h" // Assure can compile standalone.
#include "testerbus/hwaccess/Register.h"
#include "testerbus/resource/ResourceManager.h"
#include "XSysHugeReg.h"

#include "registers/PHX_XADAPTER.h"
#include "valgrind/memcheck.h"


using namespace LTXC;
using Phoenix::CPIxRegisterMapper;

//---------------------------------------------------
namespace {
	enum {  CpixHugeRsrcShft  = 16,
			CpixHugeFrmtShft  = 12,
			CpixHugeRegIdShft =  2,
			XsysHugeRegIdShft = 15,
			RegIdMask     = 0x0007fc,
			HugeBusSelect = 0x000800,
			BigBus1Select = 0x001000,
			BigBus2Select = 0x005000,
			HugeBusFMask  = 0x00f000,
			HugeBusPMask  = 0x1f0000
	};

	std::string modeName(int mode) {
		std::string name;
		if (mode == CPIxRegisterMapper::Generic)  return "Generic";
		if (mode == CPIxRegisterMapper::BigOnly)  return "BigOnly";
		if (mode == CPIxRegisterMapper::CPIxp)    return "CPIxp";
		if (mode & CPIxRegisterMapper::CPIxp)     name = "CPIxp_";
		if (mode & CPIxRegisterMapper::CableMode) return name+"CableMode";
		if (mode & CPIxRegisterMapper::HSIOHuge)  return name+"HSIOHuge";
		if (mode & CPIxRegisterMapper::FXHuge)    return name+"FXHuge";
		return "Unknown";
	}
}

//---------------------------------------------------
CPIxRegisterMapper::CPIxRegisterMapper(Phoenix::CpiRegBus &s1, Phoenix::InstrumentPciFabric &pci, 
									   CPIxRegisterMapper::StrapMode mode, CPIxRegisterMapper::BigRemapper *sbus):
	_instrPci(pci), _seg1(s1), _mode(mode), _lclBus1(false), 
	_bigBus1(sbus?*sbus:_lclBus1), _bigBus2(true)
{
	_bigBus1.setParent(*this, _seg1);
	_bigBus2.setParent(*this, _seg1);
	_hugeBus.setParent(*this, _seg1);
}

CPIxRegisterMapper::~CPIxRegisterMapper()
{
}

Core::RegisterBus &CPIxRegisterMapper::getHugeBus()
{
	return hasHugeBus() ? _hugeBus : Core::RegisterBus::getNullBus();
}

Core::RegisterBus &CPIxRegisterMapper::getBigBus(bool bus2)
{
	if (!bus2) return _bigBus1;
	if (hasBus2()) return _bigBus2;
	return Core::RegisterBus::getNullBus();
}

const Cosmos::BitMask &CPIxRegisterMapper::getHugeMask() const
{
	return _hugeBus.getBaseMask();
}

const Cosmos::BitMask &CPIxRegisterMapper::getBigMask(bool bus2) const
{
	if (bus2) return _bigBus2.getBaseMask();
	return _bigBus1.getBaseMask();
}

bool CPIxRegisterMapper::validateStrapping(Core::Register &reg)
{
	if (reg.isSimMode() || (_mode == Generic)) return true;
	
	// Read HW to validate mode.
	using namespace PHX_XADAPTER::SEG1::CPIX;
	int strap(reg.read(XMISC));
	int act(BigOnly);
	if (_instrPci.getCpiDevice().getBarSize(1)>=0x100000)
		act = (strap & XMISC_STRAP_FX2) ? FXHuge : HSIOHuge;
	else if (!(strap & XMISC_STRAP_BUS))
		act = CableMode;
	if (strap & XMISC_STRAP_CPIXP)
		act |= CPIxp;

	if (act == _mode) return true;

	// Do not throw exception as this check occurs during config time.
	// This error will lead to other config problems, simply report the issue here.
	std::cout<<"**** WARNING::"<<_seg1.getInstrInfo().getPathName()
			 <<":CPIxRegMapper:validateStrapMode mode mis-match"
			 <<"Requested mode:"<<modeName((StrapMode)_mode)
			 <<", HWDetected mode:"<<modeName(act)
			 <<" ****"<<std::endl;
	return false;
}

void CPIxRegisterMapper::setBigMask(const Cosmos::BitMask &msk, bool bus2)
{
	if (!bus2) _bigBus1.setupBusInfo(msk);
	else if (hasBus2())
		_bigBus2.setupBusInfo(msk);
	else if (!msk.empty()) {
		std::stringstream detail;
		detail<<"Requested rsrcs:"<<msk;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_seg1.getInstrInfo().getPathName()+":CPIxRegMapper:setBigMask bigBus2 not available"), detail.str());
	}
}

void CPIxRegisterMapper::setHugeMask(const Cosmos::BitMask &msk)
{
	if (hasHugeBus())
		_hugeBus.setupBusInfo(msk);
	else if (!msk.empty()) {
		std::stringstream detail;
		detail<<"Requested rsrcs:"<<msk;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (_seg1.getInstrInfo().getPathName()+":CPIxRegMapper:setHugeMask hugeBus not available"), detail.str());
	}
}

//---------------------------------------------------
//---------------------------------------------------
CPIxRegisterMapper::Remapper::Remapper():
	_parent(0), _baseSeg(0), _regTbl(&XDB::RegisterTable::nullTable()),
	_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup())
{
}

CPIxRegisterMapper::Remapper::~Remapper()
{
}

void CPIxRegisterMapper::Remapper::setParent(CPIxRegisterMapper &par, CpiRegBus &seg)
{
	_parent  = &par; 
	_baseSeg = &seg; 
}

int CPIxRegisterMapper::Remapper::getBaseRsrc() const
{
	return _baseMsk.first();
}

const Cosmos::BitMask &CPIxRegisterMapper::Remapper::getBaseMask() const
{
	return _baseMsk;
}

const Core::ResourceId &CPIxRegisterMapper::Remapper::getRsrcId() const
{
	return *_rsrcId;
}

void CPIxRegisterMapper::Remapper::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	reg.setRsrcCode(0);
}

//------------------------------------------------------------------------------------------------
void CPIxRegisterMapper::Remapper::write(unsigned int hwaddr, unsigned int value)
{
	cpiSegBus().write(hwaddr, value);
}

void CPIxRegisterMapper::Remapper::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	cpiSegBus().write64(hwaddr, value);
}

unsigned int CPIxRegisterMapper::Remapper::read(unsigned int hwaddr)
{
	return cpiSegBus().read(hwaddr);
}

Cosmos::ulong64 CPIxRegisterMapper::Remapper::read64(unsigned int hwaddr)
{
	return cpiSegBus().read64(hwaddr);
}

void CPIxRegisterMapper::Remapper::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	cpiSegBus().dmaWrite(hwaddr, arr);
}

void CPIxRegisterMapper::Remapper::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	cpiSegBus().dmaRead(hwaddr, arr);
}

void CPIxRegisterMapper::Remapper::dmaScatter(const Core::ConstDmaScatterArray &buff)
{
	cpiSegBus().dmaScatter(buff);
}

void CPIxRegisterMapper::Remapper::dmaAccess(const Core::DmaAccessBuffer &buff, Cosmos::ArrayOfInt &arr)
{
	cpiSegBus().dmaAccess(buff, arr);
}

void CPIxRegisterMapper::Remapper::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	cpiSegBus().memBlkWrite(baseAddr, arr);
}

void CPIxRegisterMapper::Remapper::memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	cpiSegBus().memBlkRead(baseAddr, arr);
}

const XDB::RegisterTable &CPIxRegisterMapper::Remapper::getRegisterTable()
{
	return *_regTbl;
}

void CPIxRegisterMapper::Remapper::updateRegTable(const XDB::RegisterTable &tbl)
{
	_regTbl = &tbl;
}

//------------------------------------------------------------------------------
// Used to construct DmaScatterData table data to match HW needs.
void CPIxRegisterMapper::Remapper::formatScatterData(Core::DmaScatterData &elem, unsigned int hwAddr, unsigned int val)
{	// at leaf level, format to CPIx Dma format.
	elem.rev.addr = hwAddr;
	elem.rev.data = val;
}

void CPIxRegisterMapper::Remapper::extractScatterData(const Core::DmaScatterData &elem, unsigned int &hwAddr, unsigned int &val)
{	// at leaf level, extract CPIx direct access.
	hwAddr = elem.rev.addr;
	val    = elem.rev.data;
}

//------------------------------------------------------------------------------------------------
Core::HwStatus::TagPtr CPIxRegisterMapper::Remapper::getTag(unsigned int usDly)
{
	return cpiSegBus().getTag(usDly);
}

bool CPIxRegisterMapper::Remapper::statusItemExists(const std::string &name) const
{
	return cpiSegBus().statusItemExists(name);
}

Core::HwStatus::ItemPtr CPIxRegisterMapper::Remapper::getStatusItem(const std::string &name)
{
	return cpiSegBus().getStatusItem(name);
}

void CPIxRegisterMapper::Remapper::getStatusItems(Cosmos::ArrayOfString &names) const
{
	cpiSegBus().getStatusItems(names);
}

/*XXXX
Core::HwStatus::ItemPtr CPIxRegisterMapper::Remapper::registerStatusItem(Core::HwRegisterStatus::Pointer ptr)
{
}
*/

//------------------------------------------------------------------------------------------------
void CPIxRegisterMapper::Remapper::assignRsrcId(const Core::ResourceId &rid)
{
	_rsrcId = &rid;
}

void CPIxRegisterMapper::Remapper::tracerMark(const std::string &name)
{
}

void CPIxRegisterMapper::Remapper::setupBusInfo(const Cosmos::BitMask &msk)
{
	_baseMsk = msk;
}


bool CPIxRegisterMapper::Remapper::isEquivRegBus(const Core::RegisterBus &execBus) const
{
	return this == &execBus.wrappedBus() || _baseSeg == &execBus.wrappedBus();
}

//------------------------------------------------------------------------------------------------
Core::DataSequencer* CPIxRegisterMapper::Remapper::createDataSequencer()
{
    return cpiSegBus().createDataSequencer();
}

int CPIxRegisterMapper::Remapper::getDataSeqUid()
{
    return cpiSegBus().getDataSeqUid();
}

unsigned int CPIxRegisterMapper::Remapper::adjustDataSeqHwAddr(unsigned int hwAddr)
{
	return hwAddr;				// No adjustment needed.
}

//---------------------------------------------------
//---------------------------------------------------
CPIxRegisterMapper::BigRemapper::BigRemapper(bool b2):
	_bus2(b2)
{
}

CPIxRegisterMapper::BigRemapper::~BigRemapper()
{
}

std::string CPIxRegisterMapper::BigRemapper::determineRegisterName(unsigned int hwaddr)
{
	std::string path;
 	unsigned int funcCode((hwaddr &  RegIdMask)/4); // undo mapToHw, convert back to funcNum.
	const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
	if (reg) path+=reg->getName();
	else     path+=RegisterBus::determineRegisterName(funcCode);
	return path;
}

std::string CPIxRegisterMapper::BigRemapper::getName(bool fullPath) const
{
	if (fullPath) return cpiSegBus().getInstrInfo().getPathName()+(_bus2?".BigBus2":".BigBus");
	if (_bus2) return "BigBus2";	
	return "BigBus";
}

unsigned int CPIxRegisterMapper::BigRemapper::mapToHw(unsigned int func, Core::RegisterBus::RegException &rexc, 
													  Core::Register &reg, bool)
{
	unsigned int hwAddr(func);
	if (!(func & BigBus1Select)) { // Only if not already mapped
		hwAddr *= 4;
		hwAddr &= RegIdMask;
		hwAddr |= BigBus1Select; // Set to big bus mode.
		if (_bus2) hwAddr |= BigBus2Select; // Select bus2.
	}
	return hwAddr;
}

void CPIxRegisterMapper::BigRemapper::clearBurstError()
{
	Core::HwAccess reg;
	using namespace PHX_XADAPTER::SEG1::CPIX;
	reg.setRegisterBus(tracedRef(cpiSegBus()));
	reg.write(XBCNT, XBCNT_BURST_WE); // Terminate BURST, Unlocks CPIx interface.
	reg.write(SBUS_CTL, SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP_WE); // Release the data sequencer and status poller

	// Error condition latch and shows up in CheckAndClear status.  
	//  At this level we cannot tell what error was triggered by this DMA, and which was a prior error.
	//  It is better to have CheckAndClear report (then clear) as an accumulated error for the last period of time.
}

void CPIxRegisterMapper::BigRemapper::burstRead(Core::DmaAccessBuffer &dmaBuff, unsigned int hwAddr, Cosmos::ArrayOfInt &userArr)
{
	using namespace PHX_XADAPTER::SEG1::CPIX;
	try {
		unsigned int burstCount = userArr.size() *2;
		dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
		dmaBuff.write(SBUS_CTL, SBUS_CTL_ST_DSQ | SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP | SBUS_CTL_ST_STP_WE); // Stall the data sequencer and status poller
		dmaBuff.postRead(SBUS_CTL); // Clear the pipe
		dmaBuff.write(XBCNT, burstCount | XBCNT_DAT_WE | XBCNT_BURST | XBCNT_BURST_WE); // Set BURST size and enable BURST in CPIx
		dmaBuff.setRegisterBus(tracedSelf());
		dmaBuff.postDmaRead(hwAddr | 0x2000, userArr); // Perform DMA, packed burst
		dmaBuff.setRegisterBus(tracedRef(cpiSegBus()));
		dmaBuff.write(XBCNT, XBCNT_BURST_WE); // Terminate BURST
		dmaBuff.write(SBUS_CTL, SBUS_CTL_ST_DSQ_WE | SBUS_CTL_ST_STP_WE); // Release the data sequencer and status poller
		dmaBuff.setRegisterBus(cpiSegBus()); // Setback to non-traced mode before triggering DMA, we already traced on input call.
		dmaBuff.doDma(); // Perform the DMA
                VALGRIND_MAKE_MEM_DEFINED(userArr.getBuffer(false), userArr.size()*sizeof(int));
	}
	catch(...) {				// Assure CPIx burst read is unlocked.
		clearBurstError();
		throw;  // Continue exception.
	}
}

//---------------------------------------------------
//---------------------------------------------------
CPIxRegisterMapper::HugeRemapper::HugeRemapper()
{
}

CPIxRegisterMapper::HugeRemapper::~HugeRemapper()
{
}

std::string CPIxRegisterMapper::HugeRemapper::getName(bool fullPath) const
{
	if (fullPath) return cpiSegBus().getInstrInfo().getPathName()+".HugeBus";
	return "HugeBus";
}

std::string CPIxRegisterMapper::HugeRemapper::determineRegisterName(unsigned int hwaddr)
{
	std::string path = "";
	unsigned int rsrcCode(hwaddr & ~RegIdMask);
	unsigned int funcCode(hwaddr &  RegIdMask);
	unsigned int fmtCode = (rsrcCode >> 12) & 0xF;
	unsigned int rsrcInstance = (rsrcCode >> 16) & 0x1F;

	unsigned xfmtCode = 0x4 << fmtCode;
	unsigned int xfuncCode = (0xe0000000 | (funcCode << 13) | xfmtCode); // Add 0xe0000000 since XDB has it in its lookup

	const XDB::RegisterInfo *xreg(getRegisterTable().findReg(xfuncCode, &path));
	std::ostringstream regName;
	regName << path << "(RawAddr = 0x" << std::hex << hwaddr;
	if (xreg) regName << ", Name = " << xreg->getName();
	else      regName << ", Name = " << RegisterBus::determineRegisterName(xfuncCode);
	regName << "(0x" << xfuncCode << ")" << ", Format = " << std::dec << (0x1 << fmtCode) << ", Instance = " << rsrcInstance << ")";
	return regName.str();
}

void CPIxRegisterMapper::HugeRemapper::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	if (!rsrc.any()) 
		reg.setRsrcCode(0);
	else {
		Cosmos::BitMask tmpRsrc(_baseMsk);	// Mask to our resources.
		rsrc.andToMask(tmpRsrc, false); // First access without siteMask.
		if (!tmpRsrc.isSingle())
			tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.

		if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
			int rval(tmpRsrc.first() - getBaseRsrc());
			reg.setRsrcCode(rval << CpixHugeRsrcShft);
		}
		else if (tmpRsrc.empty())
			reg.setRsrcCode(0);
		else { //if (tmpRsrc == _baseMsk) { // All rsrcs - hardwired selection.
			// XXXXXXXXXXX
			// }
			// else { // We have multi-pin selection.  This is illegal.
			std::stringstream detail;
			detail<<"Rsrc:"<<rsrc;
			COSMOS_THROW(Cosmos::RuntimeError,
						 (getName()+":HugeBus multi-pin resource"), detail.str());
		}
	}
}

void CPIxRegisterMapper::HugeRemapper::assignRsrcId(const Core::ResourceId &rid)
{
	Remapper::assignRsrcId(rid);
	XSysHugeReg::updateRsrcIds(rid);
}

void CPIxRegisterMapper::updateRegTbl(const XDB::RegisterTable &regs, bool hugebus2) 
{
	if (!hugebus2)      _bigBus1.updateRegTable(regs);
	else if (hasBus2()) _bigBus2.updateRegTable(regs);
	else                _hugeBus.updateRegTable(regs);
}

unsigned int CPIxRegisterMapper::HugeRemapper::mapToHw(unsigned int func, Core::RegisterBus::RegException &rexc, 
													   Core::Register &reg, bool)
{
	unsigned int hwAddr(func); // Expect CPIx format or HugeBus HW format pointed at specific instrument, no Fmt512.
	if (!(func & HugeBusSelect)) {  // HugeBus format requires conversion.
		// Map to CPIx Huge bus address definition.
		int regId((func & 0xff8000) >> (XsysHugeRegIdShft - CpixHugeRegIdShft));
		int fmtId(0);  // Id's 0-12 (12/0xc == FMT0 == global (all rsrcs write))
		for(int fmsk(0x4); fmtId < 0xc; fmsk*=2, ++fmtId) 
			if (func & fmsk) break; // Find the formatId.
		fmtId <<= CpixHugeFrmtShft;
		hwAddr = regId | fmtId | HugeBusSelect; // Build CPIx hwAddr;
	}
	hwAddr |= reg.getRsrcCode(); // Or in the pinSelect
	return hwAddr;
}

//---------------------------------------------------
