/*************************************************************************\    
* (c) Copyright 2013-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiCpiRegBus.h" // Assure can compile standalone
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/ResourceManager.h"

#include "registers/CPIN_ONLY.h"

#define INSTALL_REGTABLE 1
#include "registers/SPIIP_ONLY.h"
#undef INSTALL_REGTABLE

// #define WAIT_SPI_QUEUE_COMPLETE SPR174166

using namespace LTXC;
using Phoenix::SpiCpiRegBus;

namespace {
	const XDB::RegisterTable SpiIp ("SpiIp", SPIIP_ONLY::SPIBUS::installRegTable, true);

	unsigned int calcShift(unsigned int msk) {
		if (!msk) return 0;
		int bit(0);
		while ((msk & 1) == 0) 
			++bit, msk>>=1;
		return bit;
	}
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
SpiCpiRegBus::SpiCpiRegBus(Core::SPI_Bus &sbus, Core::RegisterBus &rbus, const std::string &name, 
			   int speed, bool siteless, const XDB::RegisterTable &rtbl,
			   unsigned int spiRegOffset):
	_spiBus(sbus), _cpiReg(static_cast<Phoenix::CpiRegBus&>(rbus.wrappedBus())), _name(name), 
	_rsrcId(&Core::ResourceManager::Reference().getNullResourceGroup()),
	_spiSpeed(speed), _isSiteLess(siteless), _spiRegOffset(spiRegOffset), _rsrcMask(Grp12Cfg), 
	_rsrcOffs(calcShift(_rsrcMask)), _funcMask(FullMask&~_rsrcMask),
	_regTbl(&SpiIp), _simMirror(0)
{
	if (!dynamic_cast<Phoenix::CpiRegBus*>(&rbus.wrappedBus()))
		COSMOS_THROW(Cosmos::RuntimeError, "SpiCpiRegBus construction error", 
					 (rbus.getName()+" is not a CpiRegBus object"));

	updateRegTable(rtbl);

    if (rbus.isSimMode())
        _simMirror = new SimMirror(*this);
}

SpiCpiRegBus::~SpiCpiRegBus()
{
}

std::string SpiCpiRegBus::getName(bool fullPath) const 
{
	if (fullPath) return getInstrInfo().getPathName()+"."+_name;
	return _name;
}

const Core::ResourceId &SpiCpiRegBus::getRsrcId() const
{
	return *_rsrcId;
}

int SpiCpiRegBus::getBaseRsrc() const 
{
	int val(_baseMsk.first());
	if (val >= 256) return val;
	return _cpiReg.getBaseRsrc();
}

unsigned int SpiCpiRegBus::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register &reg, bool)
{
	return (funcC >> 2) | reg.getRsrcCode(); // Allow all func's to support debug.
}

void SpiCpiRegBus::setResource(const Core::Resource &rsrc, Core::Register& reg)
{
	if (!rsrc.any())
		reg.setRsrcCode((NoopRsrc << _rsrcOffs) & _rsrcMask);
	else if (_hwMsk.isSingle()) // We are a global only select.
		reg.setRsrcCode(0);
	else {
		Cosmos::BitMask tmpRsrc(_hwMsk);	// Mask to our resources.
		rsrc.andToMask(tmpRsrc, false); // Get siteless version first.
		if (!_isSiteLess && !tmpRsrc.isSingle()) // If siteless or single, use without site masking.
			tmpRsrc &= rsrc.getSiteRsrcs();

		if (tmpRsrc.isSingle()) {
			int rval(tmpRsrc.first() - getBaseRsrc());
			reg.setRsrcCode(rval << _rsrcOffs);
		}
		else if (tmpRsrc.fullyContains(_hwMsk))
			reg.setRsrcCode((AllRsrc << _rsrcOffs) & _rsrcMask); // All rsrcs - hardwired selection.
		else { // We have rsrcMask, write it.
                        union { // to prevent issue with -fstrict-aliasing
                            unsigned short  shorts[64]; // Max size is 1024 / 16 = 64 (16bit words);
                            Cosmos::ulong64 longs[16];
                        } rMsk {};
			int idx(0);
			int ofs((tmpRsrc.first()-getBaseRsrc())/16); // offset of first 16bit based rsrc.
			for(int r(getBaseRsrc() + (ofs*16)); (r < tmpRsrc.last()) && (idx < 64); r+=64, idx += 4)
                            rMsk.longs[idx / 4] = tmpRsrc.extract(r);
			while ((idx > 0) && (rMsk.shorts[idx-1] == 0)) --idx; // Trim to # of 16bit words needed.
			using namespace SPIIP_ONLY::SPIBUS::SMTX;  // For register field defines.

			//FIXME individual writes needed:
			// reg.write(RSRC_MSK_P, (RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE | 
			//                        ((ofs << RSRC_MSK_P_ADR_OFFSET) & RSRC_MSK_P_ADR)));
			//if (idx <= 1) reg.write(RSRC_MSK, rMsk[0]); // 16Bit value only, dma is whole 32bit chunks.
			//else reg.dmaWrite(RSRC_MSK, Cosmos::ConstArrayOfInt(((int*)rMsk), ((idx+1)/2), false));

			reg.setRsrcCode(0);
			reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR);
			reg.write(RSRC_MSK_P, (RSRC_MSK_P_ADR_WE | ((ofs << RSRC_MSK_P_ADR_OFFSET) & RSRC_MSK_P_ADR)));
			for(int x(0); x < idx; ++x)
				reg.write(RSRC_MSK, rMsk.shorts[x]); // Write each 16Bit value individually, dma is broken.

			reg.setRsrcCode((RmskRsrc << _rsrcOffs) & _rsrcMask);
		}
	}
}

void SpiCpiRegBus::write(unsigned int hwaddr, unsigned int wdata)
{
	Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->write(hwaddr*4, wdata);
        return;
    }

	using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	_spiBus.init(hwc, _spiSpeed);
	
    hwaddr &= FullMask;
    hwaddr |= WriteOPC; // Write RsrcFunc select and WriteFlg (b15=1)
	wdata  &= 0xffff; // Get 16bit data value.
    
	reg.write(SPI_WR+_spiRegOffset, (hwaddr | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
	reg.write(SPI_WR+_spiRegOffset, (wdata  | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET)));
	reg.write(SPI_WR+_spiRegOffset, 0);     // End Transaction, Triggers HW Write.
	_spiBus.disable(hwc);
#ifdef WAIT_SPI_QUEUE_COMPLETE
	reg.read(SPI_RD+_spiRegOffset); // Dummy read to wait for writes to be fully processed before returning
#endif
}

unsigned int SpiCpiRegBus::read(unsigned int hwaddr)
{
	Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
	if (_simMirror) 
		return _simMirror->read(hwaddr*4);

	using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	_spiBus.init(hwc, _spiSpeed);

	hwaddr &= FullMask;    // Read RsrcFunc select and ReadFlg (b15=0)
	if (hwaddr == 0) hwaddr |= WriteOPC; // For status read, shortcircuit as a no-data write.
	reg.write(SPI_WR+_spiRegOffset, (hwaddr | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
	reg.write(SPI_WR+_spiRegOffset, 0); // End Transaction, Triggers HW read.
	unsigned int rval(0);
	if (hwaddr == WriteOPC) rval = reg.read(SPI_RD+_spiRegOffset) & 0x0000ffff; // Capture ReadValue / Status. 
	else { // Re-issue new transaction (noop Rsrc/Func = 0) to ship out data.
		reg.write(SPI_WR+_spiRegOffset, (SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
			reg.write(SPI_WR+_spiRegOffset, (SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET)));
		reg.write(SPI_WR+_spiRegOffset, 0); // End Transaction.
		rval = reg.read(SPI_RD+_spiRegOffset); // Read 32bits= result + (status for debugging)
		rval >>= 16;
		rval &= 0x0000ffff; // Mask to 16bit data value.
	}
	_spiBus.disable(hwc);
	return rval;
}

void SpiCpiRegBus::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->dmaWrite(hwaddr *4, arr);
        return;
    }

	using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	_spiBus.init(hwc, _spiSpeed);

    hwaddr &= FullMask;
    hwaddr |= WriteOPC; // Write RsrcFunc select and WriteFlg (b15=1)
	reg.write(SPI_WR+_spiRegOffset, (hwaddr | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
	for(int i(0); i<arr.size(); ++i) {
        unsigned int wdata(arr[i]);
		reg.write(SPI_WR+_spiRegOffset, (( wdata        & 0xffff) | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET)));
		reg.write(SPI_WR+_spiRegOffset, (((wdata >> 16) & 0xffff) | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET)));
	}
	reg.write(SPI_WR+_spiRegOffset, 0);     // End Transaction.
	_spiBus.disable(hwc);
#ifdef WAIT_SPI_QUEUE_COMPLETE
	reg.read(SPI_RD+_spiRegOffset); // Dummy read to wait for writes to be fully processed before returning
#endif
}

void SpiCpiRegBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr) 
{
	Cosmos::Mutex::Lock lock(_spiBus.getMutex()); // Lock for sim or real mode.
    if (_simMirror) {
        _simMirror->dmaRead(hwaddr *4, arr);
        return;
    }

	using namespace CPIN_ONLY::SEG1::CPIN; // For register field defines.
	Core::HWContext hwc;
	Core::Register &reg(hwc.getRegister());
	_spiBus.init(hwc, _spiSpeed);

    hwaddr &= FullMask;    // Read RsrcFunc select and ReadFlg (b15=0)
	reg.write(SPI_WR+_spiRegOffset, (hwaddr | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
	reg.write(SPI_WR+_spiRegOffset, 0); // End Transaction, Triggers HW read of first word.
	// Re-issue new read transaction holding rsrcFunc and read request.
	reg.write(SPI_WR+_spiRegOffset, (hwaddr | SPI_WR_CS | (2 << SPI_WR_SHFT_CNT_OFFSET) | SPI_WR_RD_RST));
	reg.dmaRead(SPI_RD_DMA+_spiRegOffset, arr); // Now DMA read the data.
	reg.write(SPI_WR+_spiRegOffset, 0); // End Transaction.
	_spiBus.disable(hwc);
}

//---------------------------------------------------------------------------
// Tag / Status items access deligates to the parent Bus.
Core::HwStatus::TagPtr SpiCpiRegBus::getTag(unsigned int udly) 
{
	return _cpiReg.getTag(udly);
}

bool SpiCpiRegBus::statusItemExists(const std::string &name) const
{
	return _cpiReg.statusItemExists(name);
}

Core::HwStatus::ItemPtr SpiCpiRegBus::getStatusItem(const std::string &name)
{
	return _cpiReg.getStatusItem(name);
}

void SpiCpiRegBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
	_cpiReg.getStatusItems(names);
}

Core::HwStatus::ItemPtr SpiCpiRegBus::registerStatusItem(Core::HwRegisterStatus::Pointer)
{ // Throw exception. Status definition is not allowed, must be done on parent Bus.
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "SpiCpiRegBus:registerStatusItem not supported", 
				 ("Register status Item to parent CPI bus: "+_cpiReg.getName()));
}

//---------------------------------------------------------------------------
std::string SpiCpiRegBus::determineRegisterName(unsigned int hwaddr)
{
	std::string path;
	unsigned int rsrcCode((hwaddr & _rsrcMask) >> _rsrcOffs);
	unsigned int funcCode((hwaddr & _funcMask) << 2);
	const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
	if (reg) path+=reg->getName();
	else     path+=RegisterBus::determineRegisterName(funcCode);

	if (rsrcCode != 0) {
		unsigned int chkMask(_rsrcMask >> _rsrcOffs);
		if      (rsrcCode == (AllRsrc  & chkMask)) path+="[All]";
		else if (rsrcCode == (RmskRsrc & chkMask)) path+="[Grp]";
		else if (rsrcCode == (NoopRsrc & chkMask)) path+="[Nop]";
		else {
			std::stringstream rname;
			if (rsrcCode <  (NoopRsrc & chkMask)) rname<<"["<<rsrcCode<<"]";
			else rname<<"[0x"<<std::hex<<rsrcCode<<std::dec<<"]";
			path+=rname.str();
		}
	}
	std::stringstream rnameHex;
	rnameHex<<" 0x" <<std::hex<< hwaddr<<std::dec;
	path+=rnameHex.str();
	return path;
}

const XDB::RegisterTable &SpiCpiRegBus::getRegisterTable()
{
	return *_regTbl;
}

void SpiCpiRegBus::updateRegTable(const XDB::RegisterTable &tbl)
{
	if (tbl.empty()) 
		_regTbl = &SpiIp; // Point to base IP registers at a minimum.
	else
	_regTbl = &tbl;

    if (_simMirror) 
        _simMirror->buildSimTable(*_regTbl, _funcMask);
}

//---------------------------------------------------------------------------
void SpiCpiRegBus::setupBusInfo(const Cosmos::BitMask &bMsk, const Cosmos::BitMask &hMsk)
{
	int need(0);
	if (hMsk.any()) {
		need = hMsk.last() - hMsk.first() +1;
		if (!bMsk.fullyContains(hMsk)) {
			std::stringstream detail;
			detail<<"Need "<<need<<" contiguous resources. Instrument only provides "<<bMsk;
			COSMOS_THROW(Cosmos::RuntimeError, 
						 (getName()+":SpiCpiRegBus setup error"), detail.str());
		}
		_hwMsk = hMsk;
	}
	else 
		_hwMsk += (bMsk.any() ? bMsk.first() : _cpiReg.getBaseRsrc());

	_baseMsk = bMsk;

    // Setup info with SW defined size here.  Will recheck HW mapping at configFinalize time.
    if      (need <=    1) _rsrcMask = GlblOnly; // Code0
    else if (need <=   12) _rsrcMask = Grp12Cfg; // Code1
    else if (need <=   28) _rsrcMask = Grp28Cfg; // Code2
    else if (need <=   60) _rsrcMask = Grp60Cfg; // Code3
    else if (need <=  124) _rsrcMask = Gr124Cfg; // Code4
    else if (need <=  252) _rsrcMask = Gr252Cfg; // Code5
    else if (need <=  508) _rsrcMask = Gr508Cfg; // Code6
    else if (need <= 1020) _rsrcMask = G1020Cfg; // Code7
    else {
        std::stringstream detail;
        detail<<"Need "<<need<<" contiguous resources. SpiIP max is 1020.";
        COSMOS_THROW(Cosmos::RuntimeError, 
                     (getName()+":SpiCpiRegBus setup error"), detail.str());
    }
    _rsrcOffs = calcShift(_rsrcMask);
	_funcMask = FullMask ^ _rsrcMask;

    if (_simMirror) 
        _simMirror->setupBusInfo();
}

void SpiCpiRegBus::assignRsrcId(const Core::ResourceId &newId)
{
	if ((_baseMsk.any() && !newId.getMask().fullyContains(_baseMsk)) ||
		(_rsrcId->getMask().any() && !_rsrcId->getMask().fullyContains(newId.getMask()))) {
		std::stringstream detail;
		detail<<"NewId="<<newId;
		if (_baseMsk.any() && !newId.getMask().fullyContains(_baseMsk))
			detail<<", BaseMask="<<_baseMsk;
		else detail<<", currId="<<*_rsrcId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":SpiCpiRegBus:assignRsrcId() Non-contained RsrcId detected"), detail.str());
	}
	_rsrcId = &newId;
}

void SpiCpiRegBus::configFinalize(Core::HWContext &hwc) 
{
    if (hwc.isSimMode()) return; // Only do in real mode.

    using namespace SPIIP_ONLY::SPIBUS::SMTX;  
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(tracedSelf());

    // Read HW to determine what address mapping it requires.
    unsigned int hwMapped(reg.read(RSRC_MSK_P));
    hwMapped &=  RSRC_MSK_P_MAXR;
    hwMapped >>= RSRC_MSK_P_MAXR_OFFSET;

    int hwavail(0);
    switch(hwMapped) {
    case 0: hwavail =    1; _rsrcMask = GlblOnly;  break; // Code0
    case 1: hwavail =   12; _rsrcMask = Grp12Cfg;  break; // Code1
    case 2: hwavail =   28; _rsrcMask = Grp28Cfg;  break; // Code2
    case 3: hwavail =   60; _rsrcMask = Grp60Cfg;  break; // Code3
    case 4: hwavail =  124; _rsrcMask = Gr124Cfg;  break; // Code4
    case 5: hwavail =  252; _rsrcMask = Gr252Cfg;  break; // Code5
    case 6: hwavail =  508; _rsrcMask = Gr508Cfg;  break; // Code6
    case 7: hwavail = 1020; _rsrcMask = G1020Cfg;  break; // Code7
    }

	int need(!_hwMsk.any() ? 0 : (_hwMsk.last() - _hwMsk.first() +1));
    if (need > hwavail) 
        std::cout<<"**** "<<getName()+":SpiCpiRegBus configuration error, need "
                 <<need<<" resources, Hw provides "<<hwavail<<std::endl;

    // Re-update the address mapping control parameters so we properly talk to the HW.
    _rsrcOffs = calcShift(_rsrcMask);
	_funcMask = FullMask ^ _rsrcMask;
    if (_simMirror) 
        _simMirror->setupBusInfo();
}

//---------------------------------------------------------------------------
void SpiCpiRegBus::addTestRegisters(Core::TestSupport::RegisterSet &rset, const std::string &modName) const
{
	const Core::InstrumentTypeInfo &iTInfo(_cpiReg.getInstrInfo().getTypeInfo());
    Core::TestSupport::RegRsrcIter rItr;
    if (getBaseMask().empty()) rItr = new Core::TestSupport::BusInstrIter(iTInfo, getName(false));
    else if (!modName.empty()) 
        rItr = new Core::TestSupport::ModuleRegRsrcIter(iTInfo, Core::TestSupport::ModuleRegRsrcIter::ByModule, modName);
    else 
		COSMOS_THROW(Cosmos::RuntimeError, "SpiCpiRegBus: Construction error", 
                     "module name required for TestRegister definition");

	using Core::TestSupport::RegisterObj; // SpiRegBus IP registers
	using namespace SPIIP_ONLY::SPIBUS::SMTX;
	rset.insert(RegisterObj(iTInfo, "SpiBus", 0x0000fff0, RegisterObj::DiagOnly, 
							_regTbl->getReg(FPGA_DIAG), 0, rItr));
}

void SpiCpiRegBus::addTestHydrants(Core::TestSupport::HydrantSet &hset, const std::string &modName) const
{
	const Core::InstrumentTypeInfo &iTInfo(_cpiReg.getInstrInfo().getTypeInfo());
    Core::TestSupport::RegRsrcIter rItr;
    if (getBaseMask().empty()) rItr = new Core::TestSupport::BusInstrIter(iTInfo, getName(false));
    else if (!modName.empty()) 
        rItr = new Core::TestSupport::ModuleRegRsrcIter(iTInfo, Core::TestSupport::ModuleRegRsrcIter::ByModule, modName);
    else 
		COSMOS_THROW(Cosmos::RuntimeError, "SpiCpiRegBus: Construction error", 
                     "module name required for TestHydrant definition");

	using namespace Core::TestSupport;
	using namespace SPIIP_ONLY::SPIBUS::SMTX;
	RegisterObj lfsrDat(iTInfo, "SpiBus", 0xffffffff, RegisterObj::MemoryPort, 
						_regTbl->getReg(SPI_LFSR), 0, rItr);
	RegisterObj lfsrCsr(iTInfo, "SpiBus", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
						_regTbl->getReg(RSRC_MSK_P), 0, rItr);
	HydControlReg lfsrHyd(new Lfsr16HydCtrl(lfsrDat, lfsrCsr, RSRC_MSK_P_SPI_LFSR_ERR));
	hset.insert(TestHydrant("SpiBus_LFSR", lfsrDat, lfsrHyd));
}

//---------------------------------------------------------------------------
Core::DataSequencer *SpiCpiRegBus::createDataSequencer()
{
	return _cpiReg.createDataSequencer();
}

int SpiCpiRegBus::getDataSeqUid()
{
	return _cpiReg.getDataSeqUid();
}

//---------------------------------------------------------------------------
SpiCpiRegBus::Lfsr16HydCtrl::Lfsr16HydCtrl(const Core::TestSupport::RegisterObj &dat, 
										   const Core::TestSupport::RegisterObj &csr, unsigned int statMsk):
	_lfsrDat(dat), _lfsrCsr(csr), _statusMsk(statMsk)
{
}

SpiCpiRegBus::Lfsr16HydCtrl::~Lfsr16HydCtrl()
{
}

unsigned short SpiCpiRegBus::Lfsr16HydCtrl::_next16(unsigned short currVal) const
{
	short lsb = (currVal ? 0 : 1);
	lsb ^= (((currVal & 0x00000008) == 0) ? 0 : 1); // lfsr[ 3]
	lsb ^= (((currVal & 0x00001000) == 0) ? 0 : 1); // lfsr[12]
	lsb ^= (((currVal & 0x00004000) == 0) ? 0 : 1); // lfsr[14]
	lsb ^= (((currVal & 0x00008000) == 0) ? 0 : 1); // lfsr[15]
	return ((currVal<<1)+lsb) & 0xffff;
}

unsigned int SpiCpiRegBus::Lfsr16HydCtrl::nextValue(unsigned int currVal) const
{
	union {
		unsigned int whole;
		unsigned short tbl[2];
	} nsplit;
	unsigned short wval(currVal>>16);
	nsplit.tbl[0] = wval = _next16(wval);
	nsplit.tbl[1]        = _next16(wval);
	return nsplit.whole;
}

void SpiCpiRegBus::Lfsr16HydCtrl::initForTest(Core::Register &reg, unsigned int seed, bool wflg) const
{ // Clear the LFSR error for start of test, the seed has already been written.
	reg.read(_lfsrCsr.getAddr()); // Dummy read to help with "ChipScope" arming for error capture.
    if (wflg) seed >>= 16; // Set seed (upper 16bits of seed).
    reg.write(_lfsrDat.getAddr(), (seed&0xffff));
	reg.write(_lfsrCsr.getAddr(), _statusMsk); // clear errors for start of test.
}

bool SpiCpiRegBus::Lfsr16HydCtrl::getErrorStatus(Core::Register &reg) const
{ // Return the pass/fail write data status which has the accumulated result.
	unsigned int rval(reg.read(_lfsrCsr.getAddr()));
    bool err((rval & _statusMsk) != 0);
	return err;
}

void SpiCpiRegBus::Lfsr16HydCtrl::doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdata) const
{
	if (dmaReq) reg.dmaWrite(_lfsrDat.getAddr(), wdata);
	else 		// Unpack dma data for individual writes.
		for (int i(0); i<wdata.size(); ++i) {
			unsigned int dat(wdata[i]);
			reg.write(_lfsrDat.getAddr(),  dat      & 0x0000ffff);
			reg.write(_lfsrDat.getAddr(), (dat>>16) & 0x0000ffff);
		}
}

void SpiCpiRegBus::Lfsr16HydCtrl::doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdata) const
{
	if (dmaReq) reg.dmaRead(_lfsrDat.getAddr(), rdata);
	else 		// Pack dma data for individual reads.
		for (int i(0); i<rdata.size(); ++i) {
			unsigned int dat;
			dat  =  reg.read(_lfsrDat.getAddr())        & 0x0000ffff;
			dat |= (reg.read(_lfsrDat.getAddr()) << 16) & 0xffff0000;
			rdata[i] = dat;
		}
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
namespace {
	//--------------------------------------------------------
	// The resourceMask hydrant address (with mask clear command).
	class RMaskPReg : public Core::SimRegMirror::SimReg {
		class PtrData : public SimReg::Data {
            unsigned int _data;
			Cosmos::BitMask &_rsrcs;
			void write(const Core::SimRegMirror::WriteData &d) {
				if (d.raw32() & SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P_CLR) _rsrcs = 0; // Clear resource mask.
                _data &= ~d.mask32();
                _data |=  d.data32(); 
			}
            unsigned int read() { return _data; }
            void set(unsigned int v) { _data = v; }
            unsigned int get() { return _data; }
		public:
			PtrData(Cosmos::BitMask &m): _rsrcs(m), _data(0) {}
			~PtrData() {}
		private: // Disallow copies of any kind.
			PtrData(const PtrData&);
			PtrData &operator=(const PtrData&);
		};
		PtrData _data;
	public:
		RMaskPReg(const XDB::RegisterInfo &r, Cosmos::BitMask &m): SimReg(r), _data(m) { }
		~RMaskPReg() {} 
		void xRefUpdate(const Core::SimRegMirror::SimReg::Table &tbl, Core::SimRegMirror &par) { 
            _data.xRefUpdate(regInfo(),tbl,0,par); }
		SimReg::Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 1; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"RsrcPtr:"<<regInfo()<<std::endl;
		}
	private: // Disallow copies of any kind.
		RMaskPReg(const RMaskPReg&);
		RMaskPReg &operator=(const RMaskPReg&);
	};
	//----------------------------
	// The resourceMask data port.
	class RMaskDReg : public Core::SimRegMirror::SimReg {
		class MskData : public SimReg::Data {
			SimReg::Data    &_addr;
			Cosmos::BitMask &_rsrcs;
		public:
			MskData(SimReg::Data &p, Cosmos::BitMask &m): _addr(p), _rsrcs(m) {}
			virtual ~MskData() {}
			unsigned int inc(unsigned int inc=1) { 
				unsigned int data(_addr.get());
				unsigned int addr(data & SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P_ADR);
				if (inc) {
					unsigned int bump(addr + inc);
					bump &=  SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P_ADR;
					data &= ~SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P_ADR;
					_addr.set(bump | data);
				}
				return addr; 
			}
			void write(const Core::SimRegMirror::WriteData &d) {
				unsigned int offs(inc()*16); // Rem 16 bits per location.
				Cosmos::ulong64 raw(_rsrcs.extract(offs));
				Cosmos::ulong64 msk(0xffff);
				raw &= ~msk; // Mask out lower 16 bits.
				raw |= (msk & d.data32()); // Or in new part.
				_rsrcs.insert(offs,raw);
			}
			unsigned int read() { 
                return _rsrcs.extract(inc()*16) & 0xffff; 
            }

            void writeArr(const Core::SimRegMirror::WriteData &data) {
                const Cosmos::ConstArrayOfInt &arr(data.arr());
                const Cosmos::ulong64 msk(0xffffffff);
                for(int i = 0; (i < arr.size()); ++i) {
                    unsigned int offs(inc(2)*16); // Rem 16 bits per location.
                    Cosmos::ulong64 raw(_rsrcs.extract(offs));
                    raw &= ~msk; // Mask out 32bits
                    raw |= (msk & arr[i]); // Or in new part.
                    _rsrcs.insert(offs,raw);
                }
            }
            void readArr(Cosmos::ArrayOfInt &arr) {
                for(int i = 0; (i < arr.size()); ++i)
                    arr[i] = _rsrcs.extract(inc(2)*16);
            }

			void set(unsigned int v) {
				unsigned int offs(inc(0)*16);
				Cosmos::ulong64 raw(_rsrcs.extract(offs));
				Cosmos::ulong64 msk(0xffffffff);
				raw &= ~msk; // Mask out lower 32 bits.
				raw |= (msk & v); // Or in new part.
				_rsrcs.insert(offs,raw);
			}
			unsigned int get() { return _rsrcs.extract(inc(0)*16); }

		private: // Disallow copies of any kind.
			MskData(const MskData&);
			MskData &operator=(const MskData&);
		};
		MskData _data;
	public:
		RMaskDReg(const XDB::RegisterInfo &r, SimReg &p, Cosmos::BitMask &m): SimReg(r), _data(p[0],m) { }
		~RMaskDReg() {} 
		void xRefUpdate(const Core::SimRegMirror::SimReg::Table &tbl, Core::SimRegMirror &par) { 
            _data.xRefUpdate(regInfo(),tbl,0,par); }
		SimReg::Data &operator[](unsigned int) { return _data; }
		void fillIndexList(const Cosmos::BitMask&, Cosmos::BitMask &list) const { list = 1; }
		void display(std::ostream &ostr, std::string offs) const {
			ostr<<offs<<"RsrcHyd:"<<regInfo()<<std::endl;
		}
	private:
		RMaskDReg(const RMaskDReg&);
		RMaskDReg &operator=(const RMaskDReg&);
	};
}

SpiCpiRegBus::SimMirror::SimMirror(SpiCpiRegBus &par):
    _parent(par)
{
    buildSimTable(par.getRegisterTable(), FullMask*4);
}

SpiCpiRegBus::SimMirror::~SimMirror()
{
}

void SpiCpiRegBus::SimMirror::setupBusInfo()
{
    setRsrcFuncMsk(_parent._hwMsk, _parent._funcMask);
}

void SpiCpiRegBus::SimMirror::defineRsrcRegs(const XDB::RegisterTable &, XDB::RegisterTable::FuncSet &funcs)
{
	funcs.insert(SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK);
    funcs.insert(SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P);
}

void SpiCpiRegBus::SimMirror::insertRsrcRegs(const XDB::RegisterTable &rtbl)
{
    const XDB::RegisterInfo &rpReg(rtbl.getReg(SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK_P));
    const XDB::RegisterInfo &rmReg(rtbl.getReg(SPIIP_ONLY::SPIBUS::SMTX::RSRC_MSK));
    SimReg *rpSim(new RMaskPReg(rpReg, _simRsrcMsk));

	unsigned int index = calcRegIndex(rpReg.getFunc());
    delete _simTable[index];
    _simTable[index] = rpSim;

    index = calcRegIndex(rmReg.getFunc());
	delete _simTable[index];
	_simTable[index] = new RMaskDReg(rmReg, *rpSim, _simRsrcMsk);
}

void SpiCpiRegBus::SimMirror::determineIList(unsigned int hwaddr, const Core::SimRegMirror::SimReg *simReg, Cosmos::BitMask &iList)
{
    iList = 0; 
    unsigned int rNum   (((hwaddr/4) & _parent._rsrcMask) >> _parent._rsrcOffs);
    unsigned int chkMask(_parent._rsrcMask >> _parent._rsrcOffs);
    if (rNum < (NoopRsrc & chkMask))
        iList += _simReg->calcIndex(rNum);
    else {
        const Cosmos::BitMask &currMsk((rNum == (RmskRsrc & chkMask)) ? _simRsrcMsk :
                                       (rNum == (AllRsrc  & chkMask)) ? _nrmBaseMsk : 
                                       Cosmos::BitMask::emptyMask());
        _simReg->fillIndexList(currMsk, iList);
    }
}

//-----------------------------------------------------------------------
