/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SwRegister.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "cosmlib/thread_support/ThreadedCOut.h"
#include "testerbus/manager/BusManager.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/xdb/RegTypes.h"
#include <iomanip>
// RegisterBus.cpp contains base-class implementation.
// Register.cpp    contains main usage implementations.
using namespace LTXC;
using Core::HWContext;
using Core::Register;
using Core::RegisterBus;
using Core::SwRegister;
using Core::TesterBus::BusManager;


namespace {
	class NullRegBus : public RegisterBus {
		void setResource(const Core::Resource&, Core::Register &reg) { 
			reg.setRsrcCode(0); }
		void write(unsigned int hwaddr, unsigned int value) { 
		}
		unsigned int read(unsigned int hwaddr) { 
			return 0; }
		std::string getName(bool) const { 
			return "NullBus"; }
		unsigned int mapToHw(unsigned int,RegisterBus::RegException&,Register&,bool) { 
			return 0; }
		Core::HwStatus::ItemPtr registerStatusItem(Core::HwStatus::ItemPtr ptr) {
			return ptr;
		} // Assure nothing attaches to NullBus.

		class NullTag : public Core::HwStatus::Tag {
			~NullTag() {} // Only deletable by baseclass destroy method.
		public:
			NullTag():Tag(0) {}
			bool canMerge(Cosmos::MicroSecDelay::DelayItem*) { return false; }
			int resolveDelay(bool) { return -1; } // Tag is always done.
		private: // Disallow copies of any kind.
			NullTag(const NullTag&);
			NullTag &operator=(const NullTag&);
		};
		Core::HwStatus::TagPtr getTag(unsigned int) { return new NullTag; }

	public:
		NullRegBus() {}
		~NullRegBus() {}
	private: // Disallow copying of any type.
		NullRegBus(const NullRegBus&);
		NullRegBus &operator=(const NullRegBus&);
	};
	//--------------------------------------------------------------------------
	// Instantiate in order.
	Cosmos::Mutex _myMutex;
	int _knownHwc(0);
	int _knownBuss(0);

	//--------------------------------------------------------------------------
	int getBuid() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return _knownBuss++; // First bus (the _nullBus one) gets ID 0.
	}
	int getHWCuid() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return ++_knownHwc; 
	}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// REM This is a static method.
HWContext &HWContext::getCurrentThreadHWContext() 
{
	return getThreadInfo().getHWContext();
}

HWContext::HWContext():
	_uid(getHWCuid()),
	// Init the resource and register to Null (bitbucket) access so they start out valid.
	_currDelay(&_usDelay), _currReg(&_hwAccess), _currRsrc(&_localRsrc),
	_currCOut(&Cosmos::ThreadedCOut::get()) // Cout defaults to current thread output.
{
}

HWContext::~HWContext()
{
	updateGlobalDelay(); // Assure our delay is pushed to the thread.
}

void HWContext::updateGlobalDelay()
{
	if (!_currDelay->isDone())
		getThreadInfo(TesterBus::ThreadTag::PushDly).getHwDelay() |= *_currDelay;
}

Core::Resource &HWContext::getLocalResource()
{
	return _localRsrc;
}

Core::Resource &HWContext::setLocalResource()
{
	_currRsrc = &_localRsrc;
	return _localRsrc;
}

void HWContext::forceResource(const Core::Resource &rsrc)
{
	_localRsrc = rsrc;
	_localRsrc.setIndexInfo(rsrc); // Explicitly capture any available index info.
	_currRsrc = &_localRsrc;
}

void HWContext::forceResource(const Core::ResourceId &rId)
{
	_localRsrc = rId;
	_currRsrc = &_localRsrc;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RegisterBus::RegisterBus():
	_uid(getBuid()), _tracedSelf(this)
{
}

RegisterBus::~RegisterBus()
{ // Going away, assure tracers are cleaned also.
	BusManager::getInstance().deleteTracer(*this, _tracedSelf);	 
}

RegisterBus &RegisterBus::getNullBus() 
{
	static RegisterBus *nullBus = &BusManager::getInstance().registerBus(new NullRegBus); // Null bus will be segBusId# 0.

	return *nullBus;
}

const Core::ResourceId &RegisterBus::getRsrcId() const
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getRsrcId();

	return ResourceManager::Reference().getNullResourceGroup();
}

void RegisterBus::assignRsrcId(const ResourceId &id)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		wrappedBus().assignRsrcId(id);
}

int RegisterBus::getBaseRsrc() const
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getBaseRsrc();

	return 0;
}

const Cosmos::BitMask &RegisterBus::getBaseMask() const 
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getBaseMask();

	return Cosmos::BitMask::emptyMask();
}

const XDB::RegisterTable &RegisterBus::getRegisterTable()
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getRegisterTable();

	return XDB::RegisterTable::nullTable();
}

bool RegisterBus::statusItemExists(const std::string &iname) const
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		if (wrappedBus().statusItemExists(iname))
			return true;

	HwStatusMap::const_iterator itr(_knownStatusItems.find(iname));
	return (itr != _knownStatusItems.end());
}

Core::HwStatus::ItemPtr RegisterBus::getStatusItem(const std::string &iname) 
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getStatusItem(iname);

	HwStatusMap::iterator itr(_knownStatusItems.find(iname));
	if (itr != _knownStatusItems.end()) return itr->second.get();
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":RegisterBus:getStatusItem() Item not available"), 
				 ("Item= "+iname));
}

void RegisterBus::getStatusItems(Cosmos::ArrayOfString &names) const
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		wrappedBus().getStatusItems(names);

	names.resize(_knownStatusItems.size());
	int i(0);
	for(HwStatusMap::const_iterator itr(_knownStatusItems.begin()), 
			endi(_knownStatusItems.end()); itr != endi; ++itr, ++i)
		names[i] = itr->first;
}

Core::HwStatus::ItemPtr RegisterBus::registerStatusItem(Core::HwRegisterStatus::Pointer hStat)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().registerStatusItem(hStat);

	if (!hStat.valid())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+"RegisterBus:registerStatusItem Null item given."), "");

	if (!hStat->getRegisterBus().isEquivRegBus(*this))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 (getName()+":RegisterBus:registerStatusItem() RegisterBus mis-match"), 
					 ("StatusItem: "+hStat->getName()+", Bus: "+hStat->getRegisterBus().getName()));

	std::pair<HwStatusMap::iterator, bool> info
		(_knownStatusItems.insert(HwStatusMap::value_type(hStat->getName(), hStat)));
	if (info.second) 
		return info.first->second.get();

	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":RegisterBus:registerStatusItem() Item already registered"), 
				 ("StatusItem: "+hStat->getName()));
}

//-----------------------------------------------------------------------------
// Simple emulation of DMA mode, using established register interface.
// Default write/read 64 impl.
void RegisterBus::write64(unsigned int func, Cosmos::ulong64 val)
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.whole = val;
	write(func, splitter.dword[0]);
	write(func, splitter.dword[1]);
}

Cosmos::ulong64 RegisterBus::read64(unsigned int func)
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.dword[0] = read(func);
	splitter.dword[1] = read(func);
	return splitter.whole;
}

void RegisterBus::dmaWrite  (unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	hwaddr &= ~0x3;
	for(int i = 0; (i < arr.size()); ++i)
		write(hwaddr, arr[i]);
}

void RegisterBus::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{
	hwaddr &= ~0x3;
	for(int i = 0; (i < arr.size()); ++i)
		arr[i] = read(hwaddr);
}

void RegisterBus::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	baseAddr &= ~0x3;
	for(int i = 0; (i < arr.size()); ++i)
		write(baseAddr+i*4, arr[i]);
}

void RegisterBus::memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{
	baseAddr &= ~0x3;
	for(int i = 0; (i < arr.size()); ++i)
		arr[i] = read(baseAddr+i*4);
}

void RegisterBus::updateRegTable(const XDB::RegisterTable &rt)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		wrappedBus().updateRegTable(rt);
}

void RegisterBus::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	for(int i(0); i < arr.size(); ++i) {
		unsigned int hwAddr, sData;
		extractScatterData(arr[i], hwAddr, sData);
		write(hwAddr, sData);
	}
}

void RegisterBus::processBufferedAccess(const Core::BufferedAccessArray &buf, int size, Cosmos::ArrayOfInt &rdArr)
{
	HwStatus::TagPtr timer1Tag;
	HwStatus::TagPtr timer2Tag;

	for(int i(0); i < size; ++i) {
		const DmaScatterData &elem(buf[i].sData);
		unsigned int tcode = elem.hw.addr &  AccessTypeFMask;
		unsigned int hwadd = elem.hw.addr & ~AccessTypeFMask;
		if      (tcode == AccessTypeRegWr) write(extractDmaBufferAddr(hwadd), elem.hw.data);
		else if (tcode == AccessTypeRegRd) rdArr[elem.hw.data] = read(extractDmaBufferAddr(hwadd));
		else if (tcode == AccessTypeXfrRt) { } // Rate = data, not used in sim.
		else if (tcode == AccessTypeSqITm) {
		    if      (hwadd == 1) timer1Tag = getTag(elem.hw.data);
		    else if (hwadd == 2) timer2Tag = getTag(elem.hw.data);
		    else {
			std::stringstream detail;
			detail << "unexpected timer " << hwadd;
			COSMOS_THROW(Cosmos::RuntimeError, 
				     getName()+":RegisterBus::processBufferedAccess() init timer: ", detail.str());
		    }
		}
		else if (tcode == AccessTypeSqWTm) {
		    if      (hwadd == 1) Cosmos::MicroSecDelay(timer1Tag.get()).wait();
		    else if (hwadd == 2) Cosmos::MicroSecDelay(timer2Tag.get()).wait();
		    else {
			std::stringstream detail;
			detail << "unexpected timer " << hwadd;
			COSMOS_THROW(Cosmos::RuntimeError, 
				     getName()+":RegisterBus::processBufferedAccess() wait for timer: ", detail.str());
		    }
		}
		else {
			if (++i >= size)
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":RegisterBus:processBufferedAccess() corrupt buffer"), "");

			const BufferedAccessData &data(buf[i]);
			if      (tcode == AccessTypeIndRd)
				*data.rDma = read(extractDmaBufferAddr(hwadd));
			else if (tcode == AccessTypeDmaSc) {
				ConstDmaScatterArray arr(data.sDma, elem.hw.data, false);
				dmaScatter(arr);
			}
			else if (tcode == AccessTypeDmaWr) {
				Cosmos::ConstArrayOfInt arr(data.wDma, elem.hw.data, false);
				dmaWrite(extractDmaBufferAddr(hwadd), arr);
			}
			else if (tcode == AccessTypeDmaRd) {
				Cosmos::ArrayOfInt arr(data.rDma, elem.hw.data, false);
				dmaRead(extractDmaBufferAddr(hwadd), arr);
			}
			else if (tcode == AccessTypeMemWr) {
				Cosmos::ConstArrayOfInt arr(data.wDma, elem.hw.data, false);
				memBlkWrite(extractDmaBufferAddr(hwadd), arr);
			}
			else if (tcode == AccessTypeMemRd) {
				Cosmos::ArrayOfInt arr(data.rDma, elem.hw.data, false);
				memBlkRead(extractDmaBufferAddr(hwadd), arr);
			}
			else if (tcode == AccessTypeSqWTg) {
				Cosmos::MicroSecDelay(static_cast<HwStatus::Tag*>(data.pTag)).wait();
			}
			else 
				COSMOS_THROW(Cosmos::RuntimeError, 
							 (getName()+":RegisterBus::processBufferedAccess() unknown access type"), "");
		}
	}
}

void RegisterBus::dmaAccess(const Core::DmaAccessBuffer &buf, Cosmos::ArrayOfInt &rdArr)
{
    processBufferedAccess(buf.getBufferedAccessArray(), buf.size(), rdArr);
}

void RegisterBus::tracerMark(const std::string &str)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		wrappedBus().tracerMark(str);
}

unsigned int RegisterBus::mapToHw(unsigned int funcC, RegisterBus::RegException &e, 
								  Register &reg, bool vflg)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().mapToHw(funcC, e, reg, vflg);

	e.setSwReg(0);				// clear RegException.
	unsigned int rsrcC(reg.getRsrcCode());
	if ((funcC & rsrcC) == 0) return funcC | rsrcC;

	std::stringstream detail; // Default mapper does not allow overlap
	detail << "Func= 0x"<<std::hex<<funcC<< ", Rsrc= 0x"<<rsrcC<<std::dec;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+":RegisterBus:mapToHw() Function/Resource value overlap"), detail.str());
}

std::string RegisterBus::determineRegisterName(unsigned int hwaddr)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().determineRegisterName(hwaddr);

	std::stringstream sstr;
	sstr<<"0x"<<std::hex<<hwaddr<<std::dec<<(char)'L';
	return sstr.str();
}

//-----------------------------------------------------------------------------
Core::RegisterBus &RegisterBus::registerToBusManager()
{
	if (this == &getNullBus()) return *this; // Never register(wrap) the nullBus.
	_tracedSelf = &BusManager::getInstance().registerBus(this);
	return tracedSelf();
}
//-----------------------------------------------------------------------------
bool RegisterBus::isEquivRegBus(const Core::RegisterBus &rbus) const
{
	if (this == &rbus.wrappedBus()) return true;
	if (&wrappedBus() != this)
		return wrappedBus().isEquivRegBus(rbus);
	return false;				// No match, is not equivalent.
}

//-----------------------------------------------------------------------------
bool RegisterBus::serializeDmaBufferAccess(enum Core::BufferedAccessElemTypes dmaMode, unsigned int needSize, unsigned int tblSize)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().serializeDmaBufferAccess(dmaMode, needSize, tblSize);
	return false;	// The default for all instruments except Diamond.
}

unsigned int RegisterBus::formatDmaBufferAddr(unsigned int hwAddr)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().adjustDataSeqHwAddr(hwAddr);
	return hwAddr; // The default for all instruments except Diamond.
}

unsigned int RegisterBus::extractDmaBufferAddr(unsigned int bufferedAddr)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().adjustDataSeqHwAddr(bufferedAddr);
	return bufferedAddr; // The default for all instruments except Diamond.
}

void RegisterBus::formatScatterData(DmaScatterData &elem, unsigned int hwAddr, unsigned int val)
{
	if (&wrappedBus() != this)
		wrappedBus().formatScatterData(elem, hwAddr, val);
	else {
		elem.hw.addr = hwAddr;
		elem.hw.data = val;
	}
}

void RegisterBus::extractScatterData(const DmaScatterData &elem, unsigned int &hwAddr, unsigned int &val)
{
	if (&wrappedBus() != this)
		wrappedBus().extractScatterData(elem, hwAddr, val);
	else {
		hwAddr = elem.hw.addr;
		val    = elem.hw.data;
	}
}

//-----------------------------------------------------------------------------
Core::DataSequencer* RegisterBus::createDataSequencer()
{
	COSMOS_THROW(Cosmos::RuntimeError, 
		 (getName()+":RegisterBus:createDataSequencer() illegal call to base class"), "");
}

//-----------------------------------------------------------------------------
int RegisterBus::getDataSeqUid()
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().getDataSeqUid();

	COSMOS_THROW(Cosmos::RuntimeError, 
		(getName()+":RegisterBus:getDataSeqUid() illegal call to base class"), "");
}

//-----------------------------------------------------------------------------
unsigned int RegisterBus::adjustDataSeqHwAddr(unsigned int hwAddr)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		return wrappedBus().adjustDataSeqHwAddr(hwAddr);

	return hwAddr; // The default for all instruments except Diamond.
}

//-----------------------------------------------------------------------------
void RegisterBus::setWrappedBus(RegisterBus *rb)
{
	if (&wrappedBus() != this)	// By default pass to base (non-wrapped implementer).
		wrappedBus().setWrappedBus(rb);

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "RegisterBus::setWrappedBus No implementation on base class", "");
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
RegisterBus::RegException::~RegException()
{
	if (_swr && _tracer)
		_tracer->tracerMark("Closed  SwException:"+_swr->getName());
}

SwRegister *RegisterBus::RegException::operator->() const
{
	if (_swr) return _swr;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "RegisterBus::RegException() SwRegister not available", "");
}

void RegisterBus::RegException::markOpen(RegisterBus &tcr)
{
	if (!_swr) return;
	tcr.tracerMark("Opening SwException:"+_swr->getName());
	_tracer = &tcr;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
SwRegister::SwRegister() 
{
}

SwRegister::~SwRegister()
{
}

// Simple emulation of DMA mode, using established register interface.
void SwRegister::write64(Register &hwReg, Cosmos::ulong64 val)
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.whole = val;
	write(hwReg, splitter.dword[0]);
	write(hwReg, splitter.dword[1]);
}

Cosmos::ulong64 SwRegister::read64(Register &hwReg)
{ 
	union {
		Cosmos::ulong64 whole;
		unsigned int dword[2];
	} splitter;
	splitter.dword[0] = read(hwReg);
	splitter.dword[1] = read(hwReg);
	return splitter.whole;
}

void SwRegister::dmaWrite(Register &hwReg, const Cosmos::ConstArrayOfInt &arr)
{
	for(int i = 0; (i < arr.size()); ++i)
		write(hwReg, arr[i]);
}

void SwRegister::dmaRead(Register &hwReg, Cosmos::ArrayOfInt &arr)
{
	for(int i = 0; (i < arr.size()); ++i)
		arr[i] = read(hwReg);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Register::Register(): // Empty instanciation with NullRegBus.
	_hwRegBus(&RegisterBus::getNullBus()), _rsrcCode(0), _funcOffs(0) 
{
}

unsigned int Register::_calcHwAddr(unsigned int func, RegisterBus::RegException &regE)
{
	return _regBus().mapToHw(func+_funcOffs, regE, *this, false); 
}

bool Register::_checkBus(const Core::Resource &rsrc)
{
	RegisterBus *nBus(&rsrc.getFirstResourceItem().getRegisterBus());
	bool changed(nBus != _hwRegBus);
	if (changed) {
		_hwRegBus = nBus;
		_rsrcCode = 0; // Clear rsrc code on bus change.
        _funcOffs = 0; // Clear function offset also.	
    }
	nBus->traceCheck(*this);
	return changed;
}

void Register::_setBus(RegisterBus &bus)
{
	_hwRegBus = &bus;
	_rsrcCode = 0; // Clear rsrc code on bus change.
	_funcOffs = 0; // Clear function offset also.
	bus.traceCheck(*this);
	Cosmos::BasicThread::pingStackUsage();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
