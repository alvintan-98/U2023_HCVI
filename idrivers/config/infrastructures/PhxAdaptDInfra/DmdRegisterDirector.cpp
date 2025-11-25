/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/ResourceManager.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "cap/worker/driver/CapFactory.h"
#include "phoenixItf_ioctl.h"
#include <linux/ioctl.h>
#include "DmdSimRegDirector.h"
#include <iomanip>

using namespace LTXC;
using Phoenix::DmdRegisterDirector;

namespace {
	bool _isChecked(false);

	enum {
		WDma_OverRide = 0x1,
		RDma_OverRide = 0x2,
		WBlk_OverRide = 0x4,
		RBlk_OverRide = 0x8,
		SDma_OverRide = 0x10,
		ADma_OverRide = 0x20,
		Known_OvrRide = 0x3f
	};
	unsigned int _overRideMode(0);  // Dma available.
	int _dmaWrTune(512);  // Default to no DMA tuning.
	int _dmaRdTune(128);  // Default to no DMA tuning.
	int _testFlags(0);
	int _pioWrCountInit(16384); // Default to 16k for wait-tag insertion.
					  
	Cosmos::TokenCodeSet ovrCodes;	// CodeSet for OverRideModes
	const Cosmos::TokenCode _ovWDma("WDMA", WDma_OverRide, ovrCodes, "Dma hydrant writes");
	const Cosmos::TokenCode _ovRDma("RDMA", RDma_OverRide, ovrCodes, "Dma hydrant reads");
	const Cosmos::TokenCode _ovWBlk("WBLK", WBlk_OverRide, ovrCodes, "Dma mem block writes");
	const Cosmos::TokenCode _ovRBlk("RBLK", RBlk_OverRide, ovrCodes, "Dma mem block reads");
	const Cosmos::TokenCode _ovSDma("SDMA", SDma_OverRide, ovrCodes, "Dma Scatter");
	const Cosmos::TokenCode _ovADma("ADMA", ADma_OverRide, ovrCodes, "Dma r/w access");

	//------------------------------------------------------------------------------
	const Cosmos::Token _cpiRegCapPath ("CPId.DmdBus");

	Cosmos::CapImpl::DriverDesc _myDescription("\
CPId::DmdBus driver:  Provides debug access to the DmdRegisterDirector override controls.");

	Cosmos::CapImpl::CallbackToken tOvRide ("OverRide",   "RegisterBus disable control for", ovrCodes);
	Cosmos::CapImpl::CallbackToken tEnable ("Enable",     "RegisterBus enable control, clears OverRide");
	Cosmos::CapImpl::CallbackToken tDTuneWr("DmaTuneWr",  "RegisterBus tune point for writes.");
	Cosmos::CapImpl::CallbackToken tDTuneRd("DmaTuneRd",  "RegisterBus tune point for reads.");
	Cosmos::CapImpl::CallbackToken tPTuneWr("PioTuneWr",  "RegisterBus tune point for pioWrite tag insertions.");
	Cosmos::CapImpl::CallbackToken tTstFlgs("TestFlags",  "RegisterBus misc test flag bits.");

	//-----------------------------------------------------------------------
	// DmdRegisterDirector CAP driver
	class DmdRDirFac : public Cosmos::CapFactory {
	public:
		~DmdRDirFac() {}

		void setOverRide(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode |= ovrCodes.find(parse, true)->code();
		}
		void getOverRide(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x8000); bit != 0; bit>>=1)
				if (bit & (Known_OvrRide & _overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}
		void setEnabled(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool) {
			for(Cosmos::TokenParser parse(val.c_str(),","); !parse.atEnd(); parse.next())
				_overRideMode &= ~ovrCodes.find(parse, true)->code();
		}
		void getEnabled(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) {
			val.clear();
			for(int bit(0x8000); bit != 0; bit>>=1)
				if (bit & (Known_OvrRide & ~_overRideMode)) {
					if (!val.empty()) val += ",";
					val += ovrCodes.name(bit);
				}
		}
		void clrTFlags(const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_testFlags = 0;
		}
		void getTFlags(const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _testFlags;
		}
		void setDmaRdTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaRdTune = val;
		}
		void setDmaWrTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			_dmaWrTune = val;
		}
		void getDmaRdTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaRdTune;
		}
		void getDmaWrTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _dmaWrTune;
		}
		void setPioWrTune (const Cosmos::Token&, int val, Cosmos::CapContext&, bool) {
			if (val > 0)
				_pioWrCountInit = val;
			else 
				_pioWrCountInit = 0x7fffffff; // Huge value effectively disables mechanism.
		}
		void getPioWrTune (const Cosmos::Token&, int &val, Cosmos::CapContext&) {
			val = _pioWrCountInit;
		}

		//-----------------------------------------------------------------------
		DmdRDirFac(): CapFactory(_cpiRegCapPath.c_str()) {
			// Register our callbacks.
			add(new Cosmos::CapFactorySCallback<DmdRDirFac>(tOvRide, this,&DmdRDirFac::setOverRide,&DmdRDirFac::getOverRide));
			add(new Cosmos::CapFactorySCallback<DmdRDirFac>(tEnable, this,&DmdRDirFac::setEnabled,&DmdRDirFac::getEnabled));
			add(new Cosmos::CapFactoryICallback<DmdRDirFac>(tDTuneWr,this,&DmdRDirFac::setDmaWrTune,&DmdRDirFac::getDmaWrTune));
			add(new Cosmos::CapFactoryICallback<DmdRDirFac>(tDTuneRd,this,&DmdRDirFac::setDmaRdTune,&DmdRDirFac::getDmaRdTune));
			add(new Cosmos::CapFactoryICallback<DmdRDirFac>(tPTuneWr,this,&DmdRDirFac::setPioWrTune,&DmdRDirFac::getPioWrTune));
			add(new Cosmos::CapFactoryICallback<DmdRDirFac>(tTstFlgs,this,&DmdRDirFac::clrTFlags,   &DmdRDirFac::getTFlags));
		}

		void doInit(Cosmos::CapContext&) {}
		void doReset(Cosmos::CapContext&) {}
		const Cosmos::CapImpl::DriverDesc &getDescription() const { return _myDescription; }

		DmdRDirFac *factoryTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) { 
			return this; 
		}
	private: // Disallow any copies.
		DmdRDirFac(const DmdRDirFac&);
		DmdRDirFac &operator=(const DmdRDirFac&);
	};
	DmdRDirFac _dmdRegFac;
	//-----------------------------------------------------------------------------

	const std::string _myName("DmdBus");
}

const std::string &DmdRegisterDirector::rootName() { return _myName; }

//---------------------------------------------------
DmdRegisterDirector::DmdRegisterDirector(Core::PciDevice &pci):
	_pciDev(pci), _memMap(0), _addrMask(0), _pioWrCount(_pioWrCountInit),
	_regTbl(&XDB::RegisterTable::nullTable()), _rsrcId(0),
	_baseSeg(&Core::RegisterBus::getNullBus())
{
	int msize(_pciDev.getBarSize(2));
	if (msize > 0) {
		_addrMask = (msize -1) & ~3; // Mask lower bits for a 32bit aligned address.
		if (!isSimMode()) 
			_memMap = _pciDev.getBar(2);
	}

	if (!_isChecked) {
		_isChecked = true;

		int overRide(Cosmos::EnvAccess::getInt("CPID_DEBUG_OVERRIDE")); 
		if (overRide) {
			_overRideMode = overRide;
			std::cout<<"  CPID_DEBUG_OVERRIDE for DmdBus set to : 0x"
					 <<std::hex<<_overRideMode<<std::dec<<std::endl; 
		}
		else {
			overRide = Cosmos::EnvAccess::getInt("CPI_DEBUG_OVERRIDE"); 
			if (overRide) {
				_overRideMode = overRide;
				std::cout<<"  CPID_DEBUG_OVERRIDE for DmdBus taken from CPI_DEBUG_OVERRIDE. Set to : 0x"
						 <<std::hex<<_overRideMode<<std::dec<<std::endl; 
			}
		}
	}
}

DmdRegisterDirector::~DmdRegisterDirector()
{
}

void DmdRegisterDirector::establishSegBus(Phoenix::CpiRegBus &seg)
{
	_baseSeg = &seg;
}

bool DmdRegisterDirector::dmaEnabled(bool rdMode) const
{
	CpiRegBus *sBus(dynamic_cast<CpiRegBus*>(&_baseSeg->wrappedBus()));
	return (sBus != 0) && sBus->dmaEnabled(rdMode);
}

std::string DmdRegisterDirector::getName(bool fullPath) const 
{
	if (!fullPath) return rootName();
	std::string instrName;
	if (fullPath) {
		try {
			instrName = _pciDev.getInstrInfo().getPathName()+".";
		}
		catch (...) {
			instrName = "NullInstr.";
		}
		Cosmos::BaseException::clearException();
	}
	return instrName+rootName();
}

int DmdRegisterDirector::getBaseRsrc() const
{
	if (!_rsrcId) return _pciDev.getInstrInfo().getSlotId();
	return _rsrcId->getMask().first();
}

const Core::ResourceId &DmdRegisterDirector::getRsrcId() const
{
	if (_rsrcId) return *_rsrcId;
	return Core::ResourceManager::Reference().getNullResourceGroup();
}

void DmdRegisterDirector::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	reg.setRsrcCode(0);
}

//------------------------------------------------------------------------------------------------
// Direct memMap Rd/Wr access.
void DmdRegisterDirector::write(unsigned int hwaddr, unsigned int value)
{
	if (!_memMap) return;
	*((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap)) = value;
	if (_pioWrCount.dec()) { // Assure a data flush occurs with slow write Dmd devices.
		_pioWrCount = _pioWrCountInit; // Re-init counter.
		Cosmos::MicroSecDelay::wait(getTag(0).get()); // GetTag sets value.
	}
}

void DmdRegisterDirector::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	// 64bit access must use 2-32Bit transferes to same HWAddr.
	//  otherwise 9656 will access next register with upper 32bits.
	RegisterBus::write64(hwaddr, value);
}

// Reads go direct for now. May switch to use CPIx readAssist, but hope not because of time overhead.
unsigned int DmdRegisterDirector::read(unsigned int hwaddr)
{
	if (!_memMap) return 0;

	_pioWrCount = _pioWrCountInit; // Dataflow flushes on read, re-init counter.
	return *((volatile unsigned int *)(hwaddr + (unsigned char *)_memMap));
}

Cosmos::ulong64 DmdRegisterDirector::read64(unsigned int hwaddr)
{
	// 64bit access must use 2-32Bit transferes to same HWAddr.
	//  otherwise 9656 will access next register with upper 32bits.
	return RegisterBus::read64(hwaddr);
}

//------------------------------------------------------------------------------
void DmdRegisterDirector::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_overRideMode & WDma_OverRide) || (arr.size() < _dmaWrTune))
		RegisterBus::dmaWrite(hwaddr, arr);
	else {
		_testFlags |= 0x004;
		_pioWrCount = _pioWrCountInit; // Dataflow flushes on driver ioctl Dma controller access.
		PHX_IOCTL_PARMS dmaBuf;
		dmaBuf.offset = hwaddr | 1;	// Indicate a non-incrementing "Hydrant" address
		dmaBuf.buf = const_cast <int *> (arr.getBuffer());
		dmaBuf.count = arr.size()*sizeof(int);
		_pciDev.devIoctl(PHX_IOCTL_DMA_HYDRANT_WRITE, 2, &dmaBuf);
		if (dmaBuf.count < 0) { // An error occurred
			char errorBuf[256];
			strerror_r(dmaBuf.count & 0xFFFF, errorBuf, sizeof(errorBuf));
			COSMOS_THROW(Cosmos::RuntimeError, (getName()+"::dmaWrite error"), errorBuf);
		}
	}
}

void DmdRegisterDirector::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_overRideMode & RDma_OverRide) || (arr.size() < _dmaRdTune))
		RegisterBus::dmaRead(hwaddr, arr);
	else {
		_testFlags |= 0x008;
		_pioWrCount = _pioWrCountInit; // Dataflow flushes on driver ioctl Dma controller access.
		PHX_IOCTL_PARMS dmaBuf;
		dmaBuf.offset = hwaddr | 1;	// Indicate a non-incrementing "Hydrant" address
		dmaBuf.buf = arr.getBuffer(false);
		dmaBuf.count = arr.size()*sizeof(int);
		_pciDev.devIoctl(PHX_IOCTL_DMA_HYDRANT_READ, 2, &dmaBuf);
		if (dmaBuf.count < 0) { // An error occurred
			char errorBuf[256];
			strerror_r(dmaBuf.count & 0xFFFF, errorBuf, sizeof(errorBuf));
			COSMOS_THROW(Cosmos::RuntimeError, (getName()+"::dmaRead error"), errorBuf);
		}
	}
}

void DmdRegisterDirector::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_overRideMode & WBlk_OverRide) || (arr.size() < _dmaWrTune)) {
		for(int i(0); i < arr.size(); ++i, baseAddr+=4)
			write(baseAddr, arr[i]); // Inc address for each write.
	}
	else {
		_testFlags |= 0x010;
		_pioWrCount = _pioWrCountInit; // Dataflow flushes on driver ioctl Dma controller access.
		PHX_IOCTL_PARMS dmaBuf;
		dmaBuf.offset = baseAddr;
		dmaBuf.buf = const_cast <int *> (arr.getBuffer());
		dmaBuf.count = arr.size()*sizeof(int);
		_pciDev.devIoctl(PHX_IOCTL_DMA_HYDRANT_WRITE, 0, &dmaBuf);
		if (dmaBuf.count < 0) { // An error occurred
			char errorBuf[256];
			strerror_r(dmaBuf.count & 0xFFFF, errorBuf, sizeof(errorBuf));
			COSMOS_THROW(Cosmos::RuntimeError, (getName()+"::memBlkWrite error"), errorBuf);
		}
	}
}

void DmdRegisterDirector::memBlkRead(unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	if (!_memMap || (arr.size() == 0)) return;

	if ((_overRideMode & RBlk_OverRide) || (arr.size() < _dmaRdTune)) {
		for(int i(0); i < arr.size(); ++i, baseAddr += 4)
			arr[i] = read(baseAddr); // Inc address for each read.
	}
	else {
		_testFlags |= 0x020;
		_pioWrCount = _pioWrCountInit; // Dataflow flushes on driver ioctl Dma controller access.
		PHX_IOCTL_PARMS dmaBuf;
		dmaBuf.offset = baseAddr;
		dmaBuf.buf = arr.getBuffer(false);
		dmaBuf.count = arr.size()*sizeof(int);
		_pciDev.devIoctl(PHX_IOCTL_DMA_HYDRANT_READ, 0, &dmaBuf);
		if (dmaBuf.count < 0) { // An error occurred
			char errorBuf[256];
			strerror_r(dmaBuf.count & 0xFFFF, errorBuf, sizeof(errorBuf));
			COSMOS_THROW(Cosmos::RuntimeError, (getName()+"::memBlkRead error"), errorBuf);
		}
	}
}

//------------------------------------------------------------------------------------------------
// Tag support provided with CPIx StatusPoller.
Core::HwStatus::TagPtr DmdRegisterDirector::getTag(unsigned int usDly)
{
	_pioWrCount = _pioWrCountInit; // Dataflow flushes on tagwaits.
	return _baseSeg->getTag(usDly);
}

bool DmdRegisterDirector::statusItemExists(const std::string &name) const
{
	return _baseSeg->statusItemExists(name);
}

Core::HwStatus::ItemPtr DmdRegisterDirector::getStatusItem(const std::string &name)
{
	return _baseSeg->getStatusItem(name);
}

void DmdRegisterDirector::getStatusItems(Cosmos::ArrayOfString &names) const
{
	_baseSeg->getStatusItems(names);
}

Core::HwStatus::ItemPtr DmdRegisterDirector::registerStatusItem(Core::HwRegisterStatus::Pointer hStat)
{
	CpiRegBus *cpi1(dynamic_cast<CpiRegBus*>(&_baseSeg->wrappedBus()));
	// Default DMD board StatusPolling ON.  setenv CPID_STATPOLL_DMD 0,   to turn off.
	// XXXX Default changed to OFF for now (Aug 10, 2011, per Ben Brown).
	if (!cpi1 || !Cosmos::EnvAccess::getInt("CPID_STATPOLL_DMD", false))
		return hStat.get();

	if (!hStat.valid())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"::registerStatusItem Null item given."), "");

	if (!hStat->getRegisterBus().isEquivRegBus(*this))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"::registerStatusItem() RegisterBus mis-match."), 
					 ("StatusItem: "+hStat->getName()+", Bus: "+hStat->getRegisterBus().getName()));

	int hwAddr(hStat->getFunc() | 1); // Set bit0 to indicate this a Dmd instr reg.
	return cpi1->registerStatusItem(hStat->getName(), hStat->getType(), hwAddr,
									hStat->getMask(), hStat->getXor(), hStat->getNZero());
}

//------------------------------------------------------------------------------------------------
std::string DmdRegisterDirector::determineRegisterName(unsigned int hwaddr)
{
    std::string path;
    unsigned int funcCode(hwaddr & 0x00ffffff); // Limit to 16Meg memory space range.
    const XDB::RegisterInfo *reg(getRegisterTable().findReg(funcCode, &path));
    if (reg)
        path+=reg->getName();
    else
        path+=RegisterBus::determineRegisterName(funcCode);

    // Diamond instruments do not have resource codes, so there's nothing to
    // do here.  For native Phoenix registers, we would append additional
    // info to the path string.

    return path;
}

const XDB::RegisterTable &DmdRegisterDirector::getRegisterTable()
{
	return *_regTbl;
}

void DmdRegisterDirector::updateRegTable(const XDB::RegisterTable &tbl)
{
	_regTbl = &tbl;
}

//------------------------------------------------------------------------------------------------
unsigned int DmdRegisterDirector::mapToHw(unsigned int funcC, Core::RegisterBus::RegException&, Core::Register&, bool)
{
	return funcC & _addrMask;
}

void DmdRegisterDirector::assignRsrcId(const Core::ResourceId &newId)
{
	if ((_rsrcId != 0) && _rsrcId->getMask().any() &&
		!_rsrcId->getMask().fullyContains(newId.getMask())) {
		std::stringstream detail;
		detail<<"NewId="<<newId<<", currId="<<*_rsrcId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"::assignRsrcId() Non-contained RsrcId detected"), detail.str());
	}
	_rsrcId = &newId;
}


//------------------------------------------------------------------------------------------------
Core::DataSequencer* DmdRegisterDirector::createDataSequencer()
{
    return _baseSeg->createDataSequencer();
}

int DmdRegisterDirector::getDataSeqUid()
{
    return _baseSeg->getDataSeqUid();
}

unsigned int DmdRegisterDirector::adjustDataSeqHwAddr(unsigned int hwAddr)
{
    return hwAddr | 1;
}

//------------------------------------------------------------------------------
// DmaScatterData format/extraction and Dma access methods.
void DmdRegisterDirector::dmaScatter(const Core::ConstDmaScatterArray &dtbl)
{
	if (_overRideMode & SDma_OverRide)
		RegisterBus::dmaScatter(dtbl);
	else 
		_baseSeg->dmaScatter(dtbl); // Assume table is formatted using formatter methods for CPId redirection.
}

void DmdRegisterDirector::formatScatterData(Core::DmaScatterData &elem, unsigned int hwAddr, unsigned int val)
{	// at leaf level, format to CPId Dma format.
	_baseSeg->formatScatterData(elem, hwAddr | 1, val);
}

void DmdRegisterDirector::extractScatterData(const Core::DmaScatterData &elem, unsigned int &hwAddr, unsigned int &val)
{	// at leaf level, format to CPId Dma format.
	_baseSeg->extractScatterData(elem, hwAddr, val);
	hwAddr &= ~1; // Mask out the CPId re-direct flag.
}

//------------------------------------------------------------------------------
// DmaAccess format/extraction and Dma access methods.
void DmdRegisterDirector::dmaAccess(const Core::DmaAccessBuffer &dbuf, Cosmos::ArrayOfInt &rslts)
{ // Assume table is formatted using formatter methods for CPId redirection.
	if (_overRideMode & ADma_OverRide)
		RegisterBus::dmaAccess(dbuf, rslts);
	else 
		_baseSeg->dmaAccess(dbuf, rslts);
}

unsigned int DmdRegisterDirector::formatDmaBufferAddr(unsigned int hwAddr)
{
	return hwAddr | 1;
}

unsigned int DmdRegisterDirector::extractDmaBufferAddr(unsigned int bufferedAddr)
{
	return bufferedAddr & ~1; // Mask out the CPId re-direct flag.
}

bool DmdRegisterDirector::serializeDmaBufferAccess(enum Core::BufferedAccessElemTypes dmaMode, 
												   unsigned int needSize, unsigned int tblSize)
{
	enum { DmaBufSizeLimit = 15650 };  // Limit determined by DmdCfgTest -vdsiz=400
	switch(dmaMode) {
	case Core::AccessTypeDmaRd:
	case Core::AccessTypeMemRd:
	case Core::AccessTypeMfifoRd:
		needSize *=2;			// Read serialization needs 2 entries per item.
	case Core::AccessTypeRegWr:
	case Core::AccessTypeRegRd:
	case Core::AccessTypeIndRd:
	case Core::AccessTypeDmaWr:
	case Core::AccessTypeDmaSc:
	case Core::AccessTypeMemWr:
		if ((needSize + tblSize) > DmaBufSizeLimit) { // Non-optimal usage detected, issue exception
			std::stringstream detail;
			detail<<"DmaBuffer size limits exceeded.  Request="<<tblSize+needSize <<", Limit="<<DmaBufSizeLimit
				  <<" request terminated to stop possible CPId-PCI bus thrashing issue.";
			COSMOS_THROW(Cosmos::RuntimeError, (getName()+"::DmaAccess mis-usage detected"), detail.str());
		}

		return true; // All DmdRegister access must be serialized.

	case Core::AccessTypeXfrRt:
	case Core::AccessTypeSqITm:
	case Core::AccessTypeSqWTm:
	case Core::AccessTypeSqWTg:
	default: return false;
	}
}

//------------------------------------------------------------------------------------------------
// Reg starter determines is sim or real object to create.
DmdRegisterDirector::RegStarter::RegStarter(Core::PciDevice &p, Diamond::DmdSimRegMapper &m):
	_baseBus(Core::TesterBusIf().isSimMode() 
			 ? static_cast<DmdRegisterDirector*>(new DmdSimRegDirector(p,m))
			 : static_cast<DmdRegisterDirector*>(new DmdRegisterDirector(p))),
	_dmdBus(_baseBus->registerToBusManager())
{
}

DmdRegisterDirector::RegStarter::~RegStarter()
{
	delete _baseBus;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
