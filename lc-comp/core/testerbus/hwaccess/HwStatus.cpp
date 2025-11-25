/*************************************************************************\    
* (c) Copyright 2009-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/thread_support/Mutex.h"
#include "testerbus/resource/ResourceManager.h"
#include "Register.h"

using namespace LTXC;
using Core::HwStatus;
using Core::HwRegisterStatus;
using Core::BasicDelayTag;
using Core::BasicAccumTag;

namespace {
	class ConstStatusItem : public HwStatus::Item {
		HwStatus::Condition _cond;
	public:
		ConstStatusItem(HwStatus::Condition c): 
			Item((c==HwStatus::IsSet?"Const1":"Const0"), HwStatus::Info), _cond(c) {}
		~ConstStatusItem() {}
		bool isSet() const {
			return _cond == HwStatus::IsSet;
		}
		bool operator==(const Item &rhs) const {
			return this == &rhs;
		}
	private:
		ConstStatusItem(const ConstStatusItem&);
		ConstStatusItem &operator=(const ConstStatusItem&);
	};
	HwStatus::ItemPtr _setItem(new ConstStatusItem(HwStatus::IsSet));
	HwStatus::ItemPtr _clrItem(new ConstStatusItem(HwStatus::IsClear));
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwStatus::Item::Item(const std::string &n, HwStatus::BitType t):
	_name(n), _type(t)
{
}

HwStatus::Item::~Item()
{
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwStatus::Event::Event(HwStatus::ItemPtr ptr, HwStatus::Condition cnd):
	_ref(ptr), _cond(cnd)
{
	clearOccurance();
}

HwStatus::Event::Event(const HwStatus::Event &rhs):
	_ref(rhs._ref), _cond(rhs._cond)
{
}

HwStatus::Event &HwStatus::Event::operator=(const HwStatus::Event &rhs) 
{
	if (this != &rhs) {
		_ref     = rhs._ref;
		_cond    = rhs._cond; 
	}
	return *this;
}

HwStatus::Event::~Event()
{
}

bool HwStatus::Event::operator==(const HwStatus::Event &rhs) const
{
	if (this == &rhs) return true;
	return ((_cond == rhs._cond) &&
			_ref.valid() && rhs._ref.valid() && 
			(*_ref.get() == *rhs._ref.get()));
}

//-----------------------------------------------------------------------------
std::string HwStatus::Event::getName() const
{
	std::stringstream sstr;
	sstr<<_ref->getName()<<"=="<<((getCondition()==IsSet)?"IsSet":"IsClear");
	return sstr.str();
}

HwStatus::ItemPtr HwStatus::Event::getItem() const
{
	return _ref;
}

HwStatus::Condition HwStatus::Event::getCondition() const
{
	return static_cast<Condition>(_cond & IsSet);
}

void HwStatus::Event::clearOccurance()
{
	if (!_ref.valid()) _cond |= (_Occured | _TimedOut);
	else _cond &= IsSet;		// Clear occurance.
}

bool HwStatus::Event::hasTransitioned()
{
	if (!(_cond & _Occured) &&  // Cannot transition once occured.
		(_ref->isSet() == ((_cond & IsSet) != 0))) {
		_cond |= _Occured;
		return true;
	}
	return false;
}

bool HwStatus::Event::hasOccured(bool forceTimeOut)
{
	if ((_cond & _Occured) != 0) return true; // Occurance is sticky.
	if (hasTransitioned()) return true;
	if (forceTimeOut) { // Only after check look for a time-out force timeout condition.
		_cond |= (_Occured | _TimedOut);
		return true;
	}
	return false;
}

bool HwStatus::Event::hasTimedOut() const
{
	if ((_cond & _TimedOut) != 0) return true; 
	return false;
}

HwStatus::Event HwStatus::getNullEvent(HwStatus::Condition c)
{
	Event ev((c==IsSet?_setItem:_clrItem),c);
	ev.hasTransitioned();		// Trigger occurance set.
	return ev;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwStatus::Tag::Tag(unsigned int udly): _usDly(udly), _usMaxTOut(0)
{
}

HwStatus::Tag::~Tag()
{
}

bool HwStatus::Tag::hasTimedOut() 
{
	return (_usMaxTOut>0) ? _tout.isDone() : false;
}

void HwStatus::Tag::accumTimeOut(int usTimeout)
{
	if (usTimeout < 0) _usMaxTOut = -1;
	if (_usMaxTOut >= 0) {		// If force unlimited, ignore any other timeout.
		if (usTimeout > _usMaxTOut) _usMaxTOut = usTimeout;
		if (usTimeout > 0) _tout |= usTimeout; // Add to active timeout.
	}
}

HwStatus::Event *HwStatus::Tag::firstActiveEvent() 
{
	bool forceTimeOut(hasTimedOut());
	for(unsigned int i(0); i < _evTbl.size(); ++i)
		if (!_evTbl[i].hasOccured(forceTimeOut)) return &_evTbl[i];
	return 0;
}


void HwStatus::Tag::append(const HwStatus::Event &ev, int usTimeout)
{
	accumTimeOut(usTimeout);
	for(unsigned int i(0); i < _evTbl.size(); ++i)
		if (_evTbl[i] == ev) return; // Do not include duplicate entries.
	_evTbl.push_back(ev);
}

bool HwStatus::Tag::isDone() 
{
	return resolveDelay(false) < 0;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
HwRegisterStatus::HwRegisterStatus(const Core::ResourceId &r, unsigned int f, 
								   unsigned int m, unsigned int x, bool nz,
								   const std::string &n, HwStatus::BitType t):
	Item(n,t), _rId(&r), 
	_rBus(Resource(r).getRegisterBus()),
	_func(f), _mask(m), _xor(x), _nz(nz)
{
}

HwRegisterStatus::HwRegisterStatus(Core::RegisterBus &b, unsigned int f, 
								   unsigned int m, unsigned int x, bool nz,
								   const std::string &n, HwStatus::BitType t):
	Item(n,t), _rId(0), _rBus(b), _func(f), _mask(m), _xor(x), _nz(nz)
{
}

HwRegisterStatus::~HwRegisterStatus()
{
}

const Core::ResourceId &HwRegisterStatus::getResourceId() const
{
	if (_rId) return *_rId;
	return ResourceManager::Reference().getNullResourceItem();
}

Core::RegisterBus &HwRegisterStatus::getRegisterBus() const
{
	return _rBus;
}

bool HwRegisterStatus::isSet() const
{
	HwAccess reg;
	if (_rId) reg.setResource(*_rId);
	else      reg.setRegisterBus(_rBus);
	unsigned int val(reg.read(_func));
	val ^= _xor;
	val &= _mask;
	return _nz ? val != 0 : val == 0;
}

bool HwRegisterStatus::operator==(const Item &itm) const
{
	const HwRegisterStatus *rhs(dynamic_cast<const HwRegisterStatus*>(&itm));
	if (!rhs) return false;
	return ((_rId == rhs->_rId) && (&_rBus == &rhs->_rBus) && (_func == rhs->_func) &&
			(_mask == rhs->_mask) && (_xor == rhs->_xor) && (_nz == rhs->_nz));
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
    class HwStatRoot {
        Cosmos::Mutex _mu;
        unsigned _counter;
        HwStatRoot(): _counter(0) {}
        ~HwStatRoot() {}
    public:
        static HwStatRoot &get() {
            static HwStatRoot *self(new HwStatRoot); // Compiler assure one time thread safe instantiation.
            return *self;
        }
        unsigned getNextId() {
            Cosmos::Mutex::Lock lock(_mu);
            return ++_counter;
        }
    };
}

BasicDelayTag::BasicDelayTag(unsigned int usDly):
	Tag(usDly), _timer(usDly), _id(HwStatRoot::get().getNextId())
{
}

BasicDelayTag::~BasicDelayTag()
{
}

bool BasicDelayTag::canMerge(Cosmos::MicroSecDelay::DelayItem *rhs)
{
    BasicDelayTag *rtag(dynamic_cast<BasicDelayTag*>(rhs));
    if (!rtag) return false;
    _timer |= rtag->_timer; // Merge rhs delay into ours. rhs will be deleted once we return.
    return true;
}

int BasicDelayTag::resolveDelay(bool okToSuspend) // BasicDelayTag does not know how to Suspend
{
	if (firstActiveEvent() != 0) return 0; // Still have an active event.
	unsigned int rem(_timer.remaining()); // No events, resolve Delay.
	if (rem > 0) return rem;	// Return remaing delay.
	return -1;					// Done.
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
int BasicAccumTag::resolveDelay(bool okToSuspend)
{ 
    if(hasTimedOut())
	return -1;
    int dly(-1);
    for(int i(0); i < _tags.size(); ++i) {
	Core::HwStatus::TagPtr &tag(_tags[i]);
	if (tag.valid()) {
	    int rem(tag->resolveDelay(okToSuspend));
	    if (rem == 0) return 0; // Undeterminent dly left, return 0;
	    else if (rem < 0) tag = 0; // Dereference tag it is done.
	    else if (dly < rem) dly = rem;
	}
    }
    return dly;
}

void BasicAccumTag::accum(const Core::HwStatus::TagPtr &tag) 
{
    if (!tag.valid()) return;
    _tags.push_back(tag);
    accumTimeOut(tag->maxTimeOut());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------



