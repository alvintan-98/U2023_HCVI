/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TraceRegBus.h" // Assure can build standalone
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "Register.h"
#include <iomanip>

using namespace LTXC;
using Core::TesterBus::RegBusTracer;

namespace {
}

//-----------------------------------------------------------------------------
// The RegBusTracer methods can not be in the header file because the compiler might inline them
// and stick the TesterBus::RegisterBus implementation which is not what we want.
//-----------------------------------------------------------------------------
RegBusTracer::RegBusTracer(Core::RegisterBus &regBus): 
	_regBus(regBus), _traceOn(false)
{
}

bool RegBusTracer::isSimMode()
{
	return _regBus.isSimMode();
}

std::string RegBusTracer::getName(bool fpath) const
{
	return _regBus.getName(fpath);
}

void RegBusTracer::traceCheck(Register &reg)
{
	_traceOn = Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus, busTag());
}

//-----------------------------------------------------------------------------
void RegBusTracer::setResource(const Core::Resource &rsrc, Core::Register &reg)
{
	if (_traceOn) {
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"reg:"<<busTag()<<":setResource:"<<rsrc.getName()<<std::endl;
	}
	_regBus.setResource(rsrc, reg);
}

//-----------------------------------------------------------------------------
void RegBusTracer::write(unsigned int hwaddr, unsigned int value)
{
	if (_traceOn) {
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"reg:"<<busTag()<<":write("
		   <<_regBus.determineRegisterName(hwaddr)
		   <<", 0x"<<std::hex<<value<<std::dec<<"L)"<<std::endl;
	}
	_regBus.write(hwaddr, value);
}

void RegBusTracer::write64(unsigned int hwaddr, Cosmos::ulong64 value)
{
	if (_traceOn) {
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"reg:"<<busTag()<<":write64("
		   <<_regBus.determineRegisterName(hwaddr)
		   <<", 0x"<<std::hex<<value<<std::dec<<"L)"<<std::endl;
	}
	_regBus.write64(hwaddr, value);
}

//-----------------------------------------------------------------------------
unsigned int RegBusTracer::read(unsigned int hwaddr)
{
    Cosmos::CpuTickTime stag;
	unsigned int value = _regBus.read(hwaddr);
	if (_traceOn) {
        Cosmos::CpuTickTime etag;
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"reg:"<<busTag()<<":read("
		   <<_regBus.determineRegisterName(hwaddr)
		   <<") # == 0x"<<std::hex<<value<<std::dec<<"L";
        double tdur(etag.time(stag));
        if (tdur > 6e-6) log <<", ReadTime="<<Cosmos::SecondsValue(tdur);
        log<<std::endl;
	}
	return value;
}

Cosmos::ulong64 RegBusTracer::read64(unsigned int hwaddr)
{
    Cosmos::CpuTickTime stag;
	Cosmos::ulong64 value = _regBus.read64(hwaddr);
	if (_traceOn) {
        Cosmos::CpuTickTime etag;
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"reg:"<<busTag()<<":read64("
		   <<_regBus.determineRegisterName(hwaddr)
		   <<") # == 0x"<<std::hex<<value<<std::dec<<"L";
        double tdur(etag.time(stag));
        if (tdur > 6e-6) log <<", ReadTime="<<Cosmos::SecondsValue(tdur);
        log<<std::endl;
	}
	return value;
}

//-----------------------------------------------------------------------------
namespace {
	class TracerTag : public Core::HwStatus::Tag {
		const Cosmos::PooledString &_busTag;
		Core::HwStatus::TagPtr _wrapped; 
		Cosmos::AutoLog log;  // Tags are temporary, grap AutoLog once for life of tag.

		~TracerTag() {
			if (!log) return;
			log.newTagLine();
			log<<"#<HwStatus::Tag:"<<_busTag<<":TagId"<<origId();
			if (tagId() != origId()) log<<":CurrId"<<tagId();
			log<<" disposed/>"<<std::endl;
		}

		unsigned int origId() const { return Tag::initialDelay(); } // Orig Id captured in our un-used initial delay.
		unsigned int  tagId() const { return _wrapped->tagId(); }
		bool canMerge(Cosmos::MicroSecDelay::DelayItem *itm) { 
			bool okToMerge(false);
			unsigned int iId(0);
			TracerTag *ttag(dynamic_cast<TracerTag*>(itm));
			if (ttag) {
				okToMerge = _wrapped->canMerge(ttag->_wrapped.get());
				iId = ttag->tagId();
			}
			else {
				okToMerge = _wrapped->canMerge(itm);
				Core::HwStatus::Tag *htag(dynamic_cast<Core::HwStatus::Tag*>(itm));
				if (htag) iId = htag->tagId();
			}
			if (okToMerge) {
				if (log) {
					log.newTagLine();
					log<<"#<HwStatus::Tag:"<<_busTag<<":TagId"<<origId()
					   <<" merged with Id"<<iId<<"/>"<<std::endl;
				}
			}
			return okToMerge;
		}
		int resolveDelay(bool okToSuspend) { 
            Cosmos::CpuTickTime stag;
			int dly(_wrapped->resolveDelay(okToSuspend));
			if (log) {
                Cosmos::CpuTickTime etag;
                double wdly(etag.time(stag));
				log.newTagLine();
				log<<"#<HwStatus::Tag:"<<_busTag<<":TagId"<<origId();
				if (tagId() != origId()) log<<":CurrId"<<tagId();
				if (_wrapped->hasTimedOut()) log<<",**TimedOut";
                if (wdly > 6e-6) log<<",WaitTime="<<Cosmos::SecondsValue(wdly);
				if      (dly <0) log<<",isDone/>"<<std::endl;
				else if (dly >0) log<<",dly="<<dly<<"/>"<<std::endl;
				else if (dly==0) {
					log<<",hasEvents";
					for(int i(0); i< _wrapped->getEvents().size(); ++i) {
						if (!(_wrapped->getEvents()[i].getCondition() & Core::HwStatus::_Occured)) {
							log<<" waitingFor:"<<_wrapped->getEvents()[i].getName();
							break;
						}
					}
					log << "/>"<<std::endl;
				}
			}
			return dly;
		}
		void append(const Core::HwStatus::Event &ev, int tOut) { 
			_wrapped->append(ev, tOut); 
			if (log) {
				log.newTagLine();
				log<<"#<HwStatus::Tag:"<<_busTag<<":TagId"<<origId();
				if (tagId() != origId()) log<<":CurrId"<<tagId();
				log<<" appendEvent:"<<ev.getName()
				   <<((ev.getCondition() & Core::HwStatus::_Occured) ? " hasOccured" : " isActive")
				   <<"/>"<<std::endl;
			}
		}
		bool                              isDone()       { return _wrapped->isDone(); }
		unsigned int                initialDelay() const { return _wrapped->initialDelay(); }
		const Core::HwStatus::EventTbl getEvents() const { return _wrapped->getEvents(); }
		int                           maxTimeOut() const { return _wrapped->maxTimeOut(); }
		Core::HwStatus::Tag         &wrappedSelf()       { return *_wrapped.get(); }
	public:
		TracerTag(const Cosmos::PooledString &b, Core::HwStatus::TagPtr p): 
			Tag(p->tagId()), _busTag(b), _wrapped(p) {} // OriginalId captured in Tag initial delay.

	private: // Disallow copies of any kind.
		TracerTag(const TracerTag&);
		TracerTag &operator=(const TracerTag&);
	};
}

Core::HwStatus::TagPtr RegBusTracer::getTag(unsigned int usDly)
{
	HwStatus::TagPtr ptr(_regBus.getTag(usDly));
	if (!_traceOn)
		return ptr;
	{
		Cosmos::AutoLog log; // AutoLog must be temp object.
		// Dont print tracer status here, let the Tracer do that.
		log<<"reg:"<<busTag()<<":getTag("<<usDly;
		if (ptr.valid()) log <<") # == TagId"<<ptr->tagId()<<std::endl;
		else             log <<") # == *** Invalid tag."<<std::endl;
	}
	if (!ptr.valid()) return ptr;
	return new TracerTag(busTag(),ptr); // Return a traced tag.
}

//-----------------------------------------------------------------------------
namespace {
	class TracerItem : public Core::HwStatus::Item {
		const Cosmos::PooledString &_busTag;
		Core::HwStatus::ItemPtr _wrapped;
		mutable bool _currState; // No object change, state only held for logging support.

		~TracerItem() {
		}

		bool isSet() const { 
			bool stat(_wrapped->isSet());
			if (stat == _currState) return stat;
			Cosmos::AutoLog log; // AutoLog must be temp object.
			log<<"#<HwStatus::Item:"<<_busTag<<":"<<getName()<<":isSet="<<stat<<"/>"<<std::endl;
			_currState=stat;
			return stat;
		}

		bool operator==(const Item &itm) const {
			if (!_wrapped.valid()) return false;
			const TracerItem *rhs(dynamic_cast<const TracerItem*>(&itm));
			if (!rhs) return *_wrapped.get() == itm;
			if (!rhs->_wrapped.valid()) return false;
			return *_wrapped.get() == *rhs->_wrapped.get();
		}
		Core::HwStatus::Item  &wrappedSelf() { return *_wrapped.get(); }
	public:
		TracerItem(const Cosmos::PooledString &b, Core::HwStatus::ItemPtr p, const std::string &n): 
			Item(n), _busTag(b), _wrapped(p), _currState(!p->isSet()) {
		}

	private: // Disallow copies of any kind.
		TracerItem(const TracerItem&);
		TracerItem &operator=(const TracerItem&);
	};
}

Core::HwStatus::ItemPtr RegBusTracer::getStatusItem(const std::string &iname)
{
	// Simply wrap the StatusItem. 
	//  Registered Status item are static const so can be accessed at any point in time.
	Core::HwStatus::ItemPtr p(_regBus.getStatusItem(iname));
	if (_traceOn)
		return new TracerItem(busTag(), p, p->getName());
	return p; // Logging not enabled for this bus, return non-wrapped item.
}

//-----------------------------------------------------------------------------
void RegBusTracer::dmaWrite(unsigned int hwaddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_traceOn)
		_regBus.dmaWrite(hwaddr, arr);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<dmaWrite:"<<busTag()<<": Addr="<<_regBus.determineRegisterName(hwaddr)
		   <<" size="<<arr.size()<<" seqStart/> ********"
		   <<std::hex<<std::setfill('0');
		for(int i(0), sz(arr.size()>64?63:arr.size()); i < sz; ++i) {
			if (!(i & 0xf)) log<<"\n ";
			log<<" "<<std::setw(8)<<arr[i];
		}
		log<<std::dec;
		if (arr.size()>64) log<<" ."<<std::setfill('.')<<std::setw(6)<<arr.size()<<".";
		log<<std::setfill(' ')<<std::endl;

        Cosmos::CpuTickTime stag;
		_regBus.dmaWrite(hwaddr, arr);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<dmaWrite:"<<busTag()<<": seqStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<std::endl;
	}
}

void RegBusTracer::dmaRead(unsigned int hwaddr, Cosmos::ArrayOfInt &arr)
{ 
	if (!_traceOn)
		_regBus.dmaRead(hwaddr, arr);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<dmaRead:"<<busTag()<<": Addr="<<_regBus.determineRegisterName(hwaddr)
		   <<" size="<<arr.size()<<" seqStart/> ********"<<std::endl;

        Cosmos::CpuTickTime stag;
		_regBus.dmaRead(hwaddr, arr);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<dmaRead:"<<busTag()<<": Addr="<<_regBus.determineRegisterName(hwaddr)
		   <<" seqStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
		   <<std::hex<<std::setfill('0');
		for(int i(0), sz(arr.size()>64?63:arr.size()); i < sz; ++i) {
			if (!(i & 0xf)) log<<"\n ";
			log<<" "<<std::setw(8)<<arr[i];
		}
		log<<std::dec;
		if (arr.size()>64) log<<" ."<<std::setfill('.')<<std::setw(6)<<arr.size()<<".";
		log<<std::setfill(' ')<<std::endl;
	}
}

//-----------------------------------------------------------------------------
void RegBusTracer::memBlkWrite(unsigned int baseAddr, const Cosmos::ConstArrayOfInt &arr)
{
	if (!_traceOn)
		_regBus.memBlkWrite(baseAddr, arr);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<memBlkWrite:"<<busTag()<<": Base="<<_regBus.determineRegisterName(baseAddr)
		   <<" size="<<arr.size()<<" blkStart/> ********"
		   <<std::hex<<std::setfill('0');
		for(int i(0), sz(arr.size()>64?63:arr.size()); i < sz; ++i) {
			if (!(i & 0xf)) log<<"\n ";
			log<<" "<<std::setw(8)<<arr[i];
		}
		log<<std::dec;
		if (arr.size()>64) log<<" ."<<std::setfill('.')<<std::setw(6)<<arr.size()<<".";
		log<<std::setfill(' ')<<std::endl;

        Cosmos::CpuTickTime stag;
		_regBus.memBlkWrite(baseAddr, arr);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<memBlkWrite:"<<busTag()<<": blkStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<std::endl;
	}
}
void RegBusTracer::memBlkRead (unsigned int baseAddr, Cosmos::ArrayOfInt &arr)
{ 
	if (!_traceOn)
		_regBus.memBlkRead(baseAddr, arr);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<memBlkRead:"<<busTag()<<": Base="<<_regBus.determineRegisterName(baseAddr)
		   <<" size="<<arr.size()<<" blkStart/> ********"<<std::endl;

        Cosmos::CpuTickTime stag;
		_regBus.memBlkRead(baseAddr, arr);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<memBlkRead:"<<busTag()<<": Base="<<_regBus.determineRegisterName(baseAddr)
		   <<" blkStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
		   <<std::hex<<std::setfill('0');
		for(int i(0), sz(arr.size()>64?63:arr.size()); i < sz; ++i) {
			if (!(i & 0xf)) log<<"\n ";
			log<<" "<<std::setw(8)<<arr[i];
		}
		log<<std::dec;
		if (arr.size()>64) log<<" ."<<std::setfill('.')<<std::setw(6)<<arr.size()<<".";
		log<<std::setfill(' ')<<std::endl;
	}
}

//-----------------------------------------------------------------------------
void RegBusTracer::dmaScatter(const Core::ConstDmaScatterArray &arr)
{
	if (!_traceOn)
		_regBus.dmaScatter(arr);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<dmaScatter:"<<busTag()
		   <<": size="<<arr.size()<<" seqStart/> ********"<<std::endl;

        Cosmos::CpuTickTime stag;
		RegisterBus::dmaScatter(arr);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<dmaScatter:"<<busTag()<<": seqStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<std::endl;
	}
}

void RegBusTracer::dmaAccess(const Core::DmaAccessBuffer &buf, Cosmos::ArrayOfInt &rdRslts)
{
	if (!_traceOn)
		_regBus.dmaAccess(buf, rdRslts);
	else {
		// Use separate CS-lock logstreams for start/stop log.  This allows other threads 
		//  to come in the middle of a Dma burst, just like will happen on the real hardware.

		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<dmaAccess:"<<busTag()
		   <<": size="<<buf.size()<<" seqStart/> ********"<<std::endl;

        Cosmos::CpuTickTime stag;
		RegisterBus::dmaAccess(buf, rdRslts);
        Cosmos::CpuTickTime etag;

		log.newTagLine();
		log<<"#<dmaAccess:"<<busTag()<<": seqStop/>  ********"
           <<" DmaTime="<<Cosmos::SecondsValue(etag.time(stag))
           <<std::endl;
	}
}

//-----------------------------------------------------------------------------
Core::DataSequencer* RegBusTracer::createDataSequencer()
{
	if (_traceOn) {
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<createDataSequence:"<<busTag()<<"/> ********"<<std::endl;
    }
    return _regBus.createDataSequencer();
}

//-----------------------------------------------------------------------------
void RegBusTracer::tracerMark(const std::string &name)
{ 
    if (name.empty()) { // TracerMark with an empty string is to re-establish the busTag.
        Cosmos::PooledString newName(_regBus.getName().c_str());
		if (newName != _busTag) {
            Cosmos::AutoLog log; // AutoLog must be temp object.
            log<<"#<traceMark: Switching busTag: "<<newName<<" was: "<<_busTag<<"/> ********"<<std::endl;
            _busTag = newName;
            return;
        }
    }

	if (_traceOn) {
		Cosmos::AutoLog log; // AutoLog must be temp object.
		log<<"#<traceMark:"<<busTag()<<":"<<name<<"/> ********"<<std::endl;
	}
}

unsigned int RegBusTracer::mapToHw(unsigned int funcC, RegBusTracer::RegException &regE,
								   Core::Register &reg, bool vflg)
{ 
	// Cannot set tag at creation, need to wait till first usage to assure InstrInfo is properly setup.
	if (_busTag.empty())
		_busTag = Cosmos::PooledString(_regBus.getName().c_str());

	unsigned int hwAddr(_regBus.mapToHw(funcC, regE, reg, vflg)); // Direct pass thru.
	if (regE) regE.markOpen(*this); // If a regExecption, mark the opening of it.
	return hwAddr;
} 

//-----------------------------------------------------------------------------
