/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "EventMessage.h" // First include to assure can compile standalone
#include "testerbus/manager/BusManager.h"
#include "cosmlib/numeric/EngValue.h"
#include <iomanip>
#include <algorithm>
#include "EventDebugClient.h"
#include "EventHandler.h"

using namespace LTXC;
using Core::EventMessage;
using Core::TesterBus::BusManager;
using Core::TesterBus::EventDebugClient;

namespace {
	//--------------------------------------------------------------------------
	// Instantiate in order so Mutex and counters are available prior to usage.
	Cosmos::Mutex _myMutex;
	int _knownEvents(1);

	//--------------------------------------------------------------------------
	int getEuid() {
		Cosmos::Mutex::Lock lock(_myMutex);
		int id = _knownEvents++; 
		_knownEvents &= 0x7fffffff; // Assure non-negative.  TimeMark uses bit 31.
		return id;
	}

	Core::EventMessage::Intent::AttributeMap parseAtMap(const Cosmos::PooledString &iname,
														const std::string &str) {
		Core::EventMessage::Intent::AttributeMap amap;
		for(unsigned int i(0), num(0); i < str.length(); ++num) {
			bool err(false);
			size_t t(str.find("=",i));
			size_t v(str.find(";",i));
			if (v == str.npos) v = str.length();
			if ((t > v) || (t == str.npos))
				t = v; // Handle simple tokens as standalone attributes.
			if ((t>i) || !num) {
				Cosmos::PooledString key(str.substr(i,t-i).c_str());
				if (t==i) key = iname; // For first attribute, support "=value" and use intentName.
				amap[key];  		// insert attribute into table.
				i = t+1;			// Point to values.
				if (v>i) {
					std::string vals(str.substr(i,v-i));
					for(Cosmos::TokenParser tpar(vals.c_str(),","); !tpar.atEnd(); tpar.next())
						amap[key].insert(Cosmos::PooledString(tpar.c_str()));
					i = v+1;		// Point to next token.

					if (!amap[key].size()) err=true;
				}
			}
			else err=true;
			if (err) {
				std::stringstream detail;
				detail<<"String:"<<str;
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "EventMessage::Intent::parseAtMap parse error", detail.str());
			}
		}
		return amap;
	}
}

//-----------------------------------------------------------------------
EventMessage::Intent::Intent(const Cosmos::PooledString &n, const Core::Resource &r,
							 const EventMessage::Intent::AttributeMap &a):
	_name(n), _rsrc(r), _atts(a)
{
}

EventMessage::Intent::Intent(const Cosmos::PooledString &n, const Core::Resource &r, 
							 const std::string &astr):
	_name(n), _rsrc(r), _atts(parseAtMap(n, astr))
{
}

EventMessage::Intent::~Intent()
{
}

void EventMessage::Intent::printAttributes(std::ostream &ostr) const
{  // Print must be parsable by parseAtMap(x,y) method.
    const char *ksep="";
    for(AttributeMap::const_iterator aitr(_atts.begin()), aendi(_atts.end()); aitr != aendi; ++aitr, ksep=";") {
        const char *sep="=";
        ostr<<ksep;
        if (aitr->first != _name) ostr<<aitr->first;
        else sep="";
        if (!aitr->second.empty()) {
            for(AttributeSet::const_iterator 
                    vitr(aitr->second.begin()), vendi(aitr->second.end()); vitr != vendi; ++vitr, sep=",")
                ostr<<sep<<*vitr;
        }
    }
}

//-----------------------------------------------------------------------
EventMessage::Action::Action(const EventMessage::Intent &i, const Core::Resource &r):
	_intent(i), _rsrc(r)
{
}

EventMessage::Action::~Action()
{
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
EventMessage::EventMessage(Core::EventFolder &p, const Cosmos::PooledString &n):
	_parent(p), _uid(getEuid()), _name(n), _toBeRecorded(true), _lastOccurance(-1),
    _clearTimeMark(EventTimeMark::Clr), _actionType(NormEv)
{
}

EventMessage::~EventMessage()
{
	for(IntentList::iterator itr(_actionIntent.begin()); itr != _actionIntent.end(); ++itr) 
		delete *itr;
	for(IntentList::iterator itr(_generationIntent.begin()); itr != _generationIntent.end(); ++itr) 
		delete *itr;
	for(ActionList::iterator itr(_actorActions.begin()); itr != _actorActions.end(); ++itr) 
		delete *itr;
	for(ActionList::iterator itr(_generatorActions.begin()); itr != _generatorActions.end(); ++itr) 
		delete *itr;
}

pthread_t EventMessage::getThreadId() const
{
	return _parent.getThreadId();
}

bool EventMessage::isCpuGenerated() const
{
	if (hasOccured()) 
		return EventMessage::lastOccurance().isCpuGenerated();
	return _actionType == CpuGen;
}

bool EventMessage::isActive() const
{
	return _parent.isRegistered();
}

bool EventMessage::isRecorded() const
{
	if(isDependent())
		return getDependsOn().isRecorded();
	return _toBeRecorded;
}

bool EventMessage::hasOccured() const
{
	if(isDependent()) {
		const EventMessage &dependsOn(getDependsOn());
		if(dependsOn.hasOccured()) {
			EventTimeMark dependsOnTimeMark(dependsOn.lastOccurance());
			if(dependsOnTimeMark.getTime() > _clearTimeMark.getTime())
				return true;
		}
		return false;
	}
	return _lastOccurance >= 0;
}

Core::EventTimeMark EventMessage::lastOccurance() const
{
	if(isDependent())
		return getDependsOn().lastOccurance();
	return _parent.getMark(_lastOccurance);
}

int EventMessage::lastOccuranceIndex() const
{
	return _lastOccurance; // should always be -1 if dependent
}

//-----------------------------------------------------------------------
void EventMessage::setRecordMode(bool onFlg)
{
	if (isActive())
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventMessage::setRecordMode: Illegal state"), 
					 "Message is already active on HW");

	_toBeRecorded = onFlg;
}

//-----------------------------------------------------------------------
void EventMessage::clearIntent()
{
	clearForRebuild(); // First clear actions which reference the intent.
	for(IntentList::iterator itr(_actionIntent.begin()), 
			endi(_actionIntent.end()); itr != endi; ++itr) 
		delete *itr;
	_actionIntent.clear();
	for(IntentList::iterator itr(_generationIntent.begin()),
			endi(_generationIntent.end()); itr != endi; ++itr) 
		delete *itr;
	_generationIntent.clear();
	_parent.markUpdated();
}

void EventMessage::addIntent(const EventMessage::Intent *it, bool isActor)
{
	if (!it) return;
	if (isActive())
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventMessage::addIntent: Illegal state"), 
					 "Message is active on HW");
		
	if (isActor) _actionIntent.push_back(it);
	else     _generationIntent.push_back(it);
	_parent.markUpdated();
}

void EventMessage::addAction(EventMessage::Action *act, bool isActor)
{
	if (!act) return;
	if (isActive())
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventMessage::addAction: Illegal state"), 
					 "Message is active on HW");
		
	if (isActor) _actorActions.push_back(act);
	else     _generatorActions.push_back(act);
	_parent.markUpdated();
}

void EventMessage::replaceIntent(const Intent* oldIntent, const Intent* newIntent)
{
    if (!oldIntent || !newIntent) return;
    if (isActive())
            COSMOS_THROW(Cosmos::RuntimeError,
                                     ("EventMessage::addIntent: Illegal state"), 
                                     "Message is active on HW");

    bool found = false;
    IntentList::iterator itr = std::find (_actionIntent.begin(), _actionIntent.end(), oldIntent);
    if (itr != _actionIntent.end())
        found = true;
    else
    {
        itr = std::find (_generationIntent.begin(), _generationIntent.end(), oldIntent);
        if (itr != _generationIntent.end())
            found = true;
    }
    if (found)
    {
        clearForRebuild(); // First clear actions which reference the intent.
        *itr = newIntent;
        delete oldIntent;
        _parent.markUpdated(); 
    }
}

//-----------------------------------------------------------------------
void EventMessage::clearForRebuild()
{
	if (isActive())
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventMessage::clearForRebuild: Illegal state"), 
					 "Message is active on HW");
		
	for(unsigned int i(0); i < _actorActions.size(); ++i)
		delete _actorActions[i];
	_actorActions.clear();
	for(unsigned int i(0); i < _generatorActions.size(); ++i)
		delete _generatorActions[i];
	_generatorActions.clear();
	_parent.markUpdated();
}

void EventMessage::configureActions()
{
	for(unsigned int i(0); i < _actorActions.size(); ++i)
		_actorActions[i]->configure();
	for(unsigned int i(0); i < _generatorActions.size(); ++i)
		_generatorActions[i]->configure();
}

bool EventMessage::validateActions(std::ostream &errDetail)
{
	bool err(false);

	for(unsigned int i(0); i < _actorActions.size(); ++i)
		err |= _actorActions[i]->validate(errDetail);
	for(unsigned int i(0); i < _generatorActions.size(); ++i)
		err |= _generatorActions[i]->validate(errDetail);

	if (_generatorActions.empty() && !_generationIntent.empty()) {
		err = true;
		errDetail<<"Unsupported generation request. Event["<<getUid()<<"]:'"<<getName()<<"', Intent["<<_generationIntent[0]->getName()<<"] ";
	}
	if (_actorActions.empty() && !_actionIntent.empty()) {
		err = true;
		errDetail<<"Unsupported action request. Event["<<getUid()<<"]:'"<<getName()<<"', Intent["<<_actionIntent[0]->getName()<<"] ";
	}

	return err;
}

//-----------------------------------------------------------------------
void EventMessage::generateEvent(Core::HWContext &hwc)
{
	if (!isActive()) 
		COSMOS_THROW(Cosmos::RuntimeError, "EventMessage::generateEvent: not active.",
					 ("Msg: "+_parent.getName()+"."+getName().cString()));

	// Have manager generate event.
	_actionType = CpuGen;		// First mark event as cpu generated.
	BusManager::getInstance().getEventHandler().generateEvent(hwc, *this);

    EventDebugClient::Handler::get().generateEvent(*this); // Support system level debug.
}

bool EventMessage::hasOccured(Core::HWContext &hwc) const
{
	if (!isActive() || (_actionType == CpuGen))
		return hasOccured();

	if (isRecorded() && hasOccured()) 
		return true;

	// Let handler respond if it can.
	return BusManager::getInstance().getEventHandler().hasEventOccured(hwc, *this, false);
}

void EventMessage::clearHistory(Core::HWContext &hwc) 
{
	clearHistory();
	bool pstat = BusManager::getInstance().getEventHandler().hasEventOccured(hwc, *this, true); // Clear hardware capture
}

int EventMessage::recordEvent(double time)
{
	if(isDependent()) {
		std::stringstream detail;
		detail << "Msg: " << _parent.getName() << "." << getName() << ", ID: " << getHwId()
		       << ", Root Msg: " << getDependsOn().getFolder().getName() << "." << getDependsOn().getName();
		COSMOS_THROW(Cosmos::RuntimeError, "EventMessage::recordEvent: illegal call to dependent EventMessage.",
			     detail.str());
	}

	EventTimeMark tMark(time, *this, _actionType == CpuGen);
	_actionType = NormEv;		// Clear CPU flag for follow-on hw generated events.
	_lastOccurance = _parent.recordEvent(tMark);
	BusManager::getInstance().getEventHandler().iThreadTraceEvent(tMark);
	return _lastOccurance;
}

void EventMessage::clearHistory()
{
	if(isDependent())
		BusManager::getInstance().getEventHandler().setCurrentTime(_clearTimeMark);
	else
		_lastOccurance = -1;
}

void EventMessage::displayConfig(std::ostream &ostr, const std::string &offs) const
{
	ostr<<offs<<*this<<std::endl;
	if (!_actionIntent.empty()) {
		const char *ldr=" Act:";
		for(IntentList::const_iterator itr(_actionIntent.begin()), 
				endi(_actionIntent.end()); itr != endi; ++itr, ldr="    :")
			ostr<<offs<<ldr<<*(*itr)<<std::endl;
	}
	if (!_generationIntent.empty()) {
		const char *ldr=" Gen:";
		for(IntentList::const_iterator itr(_generationIntent.begin()), 
				endi(_generationIntent.end()); itr != endi; ++itr, ldr="    :")
			ostr<<offs<<ldr<<*(*itr)<<std::endl;
	}
	if (isActive()) {
		std::string aoffs(offs+"=");
		displayActs(ostr,aoffs);
		displayGens(ostr,aoffs);
	}
}

std::string EventMessage::typeInfo() const
{
	return "";
}

void EventMessage::print(std::ostream &str) const
{
	str<<"Event["<<std::setw(4)<<_uid<<"]:"<< getFolder().getName()<< "." <<_name<<":"<<typeInfo();
	int hwId(getHwId());
	if (hwId > 0)      str <<":HwId:"<<hwId;
	if (isDependent()) str <<", depends on " << getDependsOn().getFolder().getName()
			       <<"."<< getDependsOn().getName()<<":"<<getDependsOn().typeInfo()
			       <<":HwId:"<<getDependsOn().getHwId();
	if (!isActive())   str <<", NotActive";
	if (!isRecorded()) str <<", NotRecorded";
	if (isActive() && isRecorded())
		if (!hasOccured()) str <<", has Not occured";
		else str <<", Occured @ "
				 <<Cosmos::SecondsValue(lastOccurance().getTime(&_parent.getRefTime()));
}

namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &ostr, const EventMessage &rhs) {
		rhs.print(ostr);
		return ostr;
	}
	std::ostream &operator<<(std::ostream &ostr, const EventMessage::Intent &rhs) {
		ostr<<"Intent["<<rhs.getName()
			<<"]:Resources("<<rhs.getResource()
			<<")==";
        rhs.printAttributes(ostr);
        ostr<<";";
		return ostr;
	}
}}	

