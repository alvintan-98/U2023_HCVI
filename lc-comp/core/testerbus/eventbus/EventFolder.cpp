/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/BusManager.h"
#include "cosmlib/autolog/AutoLog.h"
#include "cosmlib/numeric/EngValue.h"
#include "EventHandler.h"
#include "EventDebugClient.h"

using namespace LTXC;
using Core::EventFolder;
using Core::TesterBus::BusManager;
using Core::TesterBus::EventDebugClient;

namespace {
	//-----------------------------------------------------------------------------
	// Instantiate in order so Mutex and counters are available before _nullFolder.
	Cosmos::Mutex _myMutex;
	int _knownFolders(0);
	EventFolder _nullFolder; // Null folder will be folderId# 0.

	//--------------------------------------------------------------------------
	int getFuid() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return _knownFolders++; // First folder (the _nullFolder one) gets ID 0.
	}
	std::string getFMName(int uid) {
		std::stringstream fname;
		fname<<__FILE__<<"_Folder"<<uid;
		return fname.str();
	}
}

//-----------------------------------------------------------------------
EventFolder::EventFolder(const std::string &n):
	_uid(getFuid()), _name(n), _updateCount(1), _buildCount(0), _regCount(0),
    _waitForTimeout(1.0), _currTInfo(0), _markMutex(getFMName(_uid).c_str()), _refTime(EventTimeMark::Clr)
{
	if(_name.empty()) {
		std::stringstream sstr;
		sstr<<"EFID"<<_uid;
		_name = sstr.str();
	}
    EventDebugClient::Handler::get().folderCreated(*this); // Support system level debug.
}

EventFolder::~EventFolder()
{
	if (isRegistered()) { // It is an error to get here still registered.
		HWContext hwc;			// But handle anyway.  
		releaseFolder(hwc);		// Throwing an error would only make matters worse.
	}
    EventDebugClient::Handler::get().folderDeleted(*this); // Support system level debug.
	deleteAllMessages();
}

//-----------------------------------------------------------------------
int EventFolder::getUid() const
{
	return _uid;
}

pthread_t EventFolder::getThreadId() const 
{
	if (!_currTInfo) return 0;
	return _currTInfo->getId();
}

bool EventFolder::isRegistered() const
{
	return _currTInfo != 0;
}

const std::string &EventFolder::getName() const
{
	return _name;
}

unsigned int EventFolder::getRegistrationCount() const
{
	return _regCount;
}

//-----------------------------------------------------------------------
void EventFolder::registerFolder(Core::HWContext &hwc)
{
	if (_messages.empty())
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("EventFolder("+getName()+")::registerFolder: Empty folder"), "");
	if (_buildCount != _updateCount)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("EventFolder("+getName()+")::registerFolder: Folder needs rebuilt"), "");

    _regCount++; // Bump the registration counter.
    Cosmos::AutoLog logger(Cosmos::AutoLog::TesterBus);
    if (logger) logger<<"RegisterFolder:EventFolder["<<_uid<<"]:"<<_name
                      <<", regCount="<<_regCount
                      <<", numMsgs="<<_messages.size()
                      <<std::endl;
	TesterBus::BusManager &myMgr(BusManager::getInstance());
	myMgr.getEventHandler().registerEvents(hwc, *this);

	_currTInfo = &getThreadInfo((TesterBus::ThreadTag::Codes)(TesterBus::ThreadTag::Ita+
															  TesterBus::ThreadTag::EventBus+
															  TesterBus::ThreadTag::Set),0);
	myMgr.accumThreadEventFolder(*_currTInfo, *this, true); // Accumulate into current thread.

	clearHistory(hwc); // Registered, now clear history for first execution.

    if (logger) logger<<logger.addTag()<<"RegisterFolder-Done:EventFolder["<<_uid
                      <<"]:"<<_name<<", regCount="<<_regCount
                      <<std::endl;
    EventDebugClient::Handler::get().registerEvents(*this); // Support system level debug.
}

void EventFolder::releaseFolder(Core::HWContext &hwc)
{
	if (isRegistered()) {
        Cosmos::AutoLog logger(Cosmos::AutoLog::TesterBus);
        if (logger) logger<<"ReleaseFolder:EventFolder["<<_uid
                          <<"]:"<<_name<<", regCount="<<_regCount
                          <<std::endl;
		TesterBus::BusManager &myMgr(BusManager::getInstance());
		myMgr.getEventHandler().releaseEvents(hwc, *this);
		myMgr.accumThreadEventFolder(*_currTInfo, *this, false);
		_currTInfo = 0;
        if (logger) logger<<logger.addTag()<<"ReleaseFolder-Done:EventFolder["<<_uid
                          <<"]:"<<_name<<", regCount="<<_regCount
                          <<std::endl;
        EventDebugClient::Handler::get().releaseEvents(*this); // Support system level debug.
	}
}

void EventFolder::clearHistory(Core::HWContext &hwc)
{ // Clear history for new execution.
	if (!isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::clearHistory: Folder not active."), "");

	// Have each message clear its fifo.
	for(EventFolder::MessageList::const_iterator itr(_messages.begin()), 
			eitr(_messages.end()); itr != eitr; ++itr)
		(*itr)->clearHistory();

	TesterBus::EventHandler &evHandler(BusManager::getInstance().getEventHandler());

	// Lock for clearing mark list and init the consumer list.
	Cosmos::Mutex::Lock lock(_markMutex);
	_markList.clear();

	// Clean / init the consumer list.
	std::vector<EventConsumer*> cleanList; // Record single reference Consumers
	for(ConsumerList::const_iterator itr(_consumers.begin()), 
			eitr(_consumers.end()); itr != eitr; ++itr)
		if ((*itr)->getRefCount() <= 1) cleanList.push_back(*itr);
		else (*itr)->init();

	// Single reference consumers can only be referenced by us. 
	//  Remove them from the table, they are useless.
	for(unsigned int i(0); i < cleanList.size(); ++i)
		removeEventConsumer(*cleanList[i]);

	evHandler.setCurrentTime(_refTime);
	lock.unlock();

	// Have manager set for execute and clear prior history.
	evHandler.clearHistory(hwc, *this);
}

void EventFolder::syncronizeHistory(Core::HWContext &hwc) const
{
	if (!isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::syncronizeHistory: Folder not active."), "");

	TesterBus::EventHandler &evHandler(BusManager::getInstance().getEventHandler());
    evHandler.syncronizeState(hwc);
}

//-----------------------------------------------------------------------
int EventFolder::recordEvent(const Core::EventTimeMark &tMark)
{
	Cosmos::Mutex::Lock lock(_markMutex); // Lock for accessing mark list.
	int idx(_markList.size());
	if(idx < 16384) // arbitry limit for unreasonable folders
		_markList.push_back(tMark);

	// Notify consumers an event was recorded.
	for(ConsumerList::const_iterator itr(_consumers.begin()), 
			eitr(_consumers.end()); itr != eitr; ++itr)
		(*itr)->notify();

	return idx;
}

int EventFolder::getNumMarks() const
{
	Cosmos::Mutex::Lock lock(_markMutex);
	return _markList.size();
}

Core::EventTimeMark EventFolder::getMark(int index) const
{
	if (index >= 0) {
		Cosmos::Mutex::Lock lock(_markMutex);
		if (index < (int)_markList.size()) return _markList[index];
	}
	return EventTimeMark();
}

const Core::EventTimeMark &EventFolder::getRefTime() const
{
	return _refTime;
}

//-----------------------------------------------------------------------
void EventFolder::setWaitForTimeout(double tout)
{
	_waitForTimeout = tout;
}

double EventFolder::getWaitForTimeout() const
{
	return _waitForTimeout;
}

//-----------------------------------------------------------------------
void EventFolder::markUpdated()
{
	_updateCount++;
}

Core::EventMessage &EventFolder::createMessage(const Cosmos::PooledString &name)
{
	EventMessage *msg(findMessage(name));
	if (msg) return *msg;

	if (isRegistered()) {
		std::stringstream detail;
		detail<<"Message="<<name;
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::getMessage: Illegal state"), 
					 ("Folder is active on HW, message creation not possible. "+detail.str()));
	}

	msg = BusManager::getInstance().getEventHandler().createMessage(*this, name);
	_messages.push_back(msg);
	_nameTbl[name] = msg;
	markUpdated();
	return *msg;
}

void EventFolder::deleteMessage(Core::EventMessage *eMsg)
{
	if (!eMsg) return;
	if (!isRegistered()) 
		for(MessageList::iterator itr(_messages.begin()), eitr(_messages.end()); itr != eitr; ++itr)
			if ((*itr) == eMsg) {
				_nameTbl.erase(eMsg->getName());
				for(MessageList::iterator nitr(itr+1); nitr != eitr; itr = nitr++)
					*itr = *nitr;	// Move elements forward.
				_messages.pop_back();	// Eliminate last element.
				delete eMsg;		// Delete message.
				markUpdated();
				return;
			}

	std::stringstream detail;
	detail<<"Message="<<eMsg->getName();
	if (isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::deleteMessage: Illegal state"), 
					 ("Folder is active on HW,"+detail.str()));

	COSMOS_THROW(Cosmos::RuntimeError,
				 ("EventFolder("+getName()+")::deleteMessage: Message not found"), detail.str());
}

void EventFolder::deleteAllMessages()
{
	if (isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::deleteAllMessages: Illegal state"), 
					 "Folder is active on HW");
		
	for(MessageList::iterator itr(_messages.begin()); itr != _messages.end(); ++itr)
		delete *itr;			// delete all contained messages.

	_messages.clear();
	markUpdated();
}

//-----------------------------------------------------------------------
void EventFolder::allocateEvents()
{
	if (_buildCount == _updateCount) 
		return; // Nothing to update.

	if (isRegistered()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 ("EventFolder("+getName()+")::allocateEvents: Illegal state"), 
					 "Folder is active on HW");
		
	BusManager::getInstance().getEventHandler().allocateEvents(*this);
	_buildCount = _updateCount;
}

Core::EventMessage &EventFolder::getMessage(const Cosmos::PooledString &name) const
{
	EventMessage *msg(findMessage(name));
	if (msg) return *msg;

	std::stringstream detail;
	detail<<"Event="<<name;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 ("EventFolder("+getName()+")::getEvent: Event not found"), detail.str());
}

Core::EventMessage *EventFolder::findMessage(const Cosmos::PooledString &name) const
{
	NameTable::const_iterator itr(_nameTbl.find(name));
	if (itr == _nameTbl.end()) return 0;
	return itr->second;
}

Core::EventMessage &EventFolder::getMessage(unsigned int evUid) const
{
	for(MessageList::const_iterator itr(_messages.begin()), 
			eitr(_messages.end()); itr != eitr; ++itr)
		if ((*itr)->getUid() == evUid) 
			return *(*itr);

	std::stringstream detail;
	detail<<"eventUid="<<evUid;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 ("EventFolder("+getName()+")::getEvent(n): Event not found"), detail.str());
}

//--------------------------------------------
void EventFolder::setName(const std::string &n)
{
	_name = n;
}

int EventFolder::setDebugLevel(int val)
{
	return 0; // Returns prior level. //XXXXXX
}

void EventFolder::displayConfig(std::ostream &str) const
{
	str<<"EventFolder["<<_uid<<"]:"<<_name;
	if (_updateCount!=_buildCount) str <<" needs (re)validation";
	else if (!_currTInfo) str<<", NotActive";
	else str<<", Activated @ "<<Cosmos::SecondsValue(_refTime.getTime())
			<<", timeout="<<Cosmos::SecondsValue(_waitForTimeout);
	str<<", RegCount="<<getRegistrationCount()<<", configuration::"<<std::endl;
	for(MessageList::const_iterator itr(_messages.begin()), 
			eitr(_messages.end()); itr != eitr; ++itr) 
		(*itr)->displayConfig(str," ");
}

void EventFolder::displayEvents(std::ostream &str) const
{
	Cosmos::Mutex::Lock lock(_markMutex); // Lock for accessing mark list.
	if (_markList.size() > 0) {
		str <<"EventFolder["<<_uid<<"]:"<<_name<<", RegCount="<<getRegistrationCount()
			<<" MarkList::------------------------"<<std::endl;
		const EventTimeMark *pTime = 0;
		for(MarkList::const_iterator itr(_markList.begin()), 
				eitr(_markList.end()); itr != eitr; ++itr) {
			const EventTimeMark &eTime = (*itr);
			str <<"  "<< eTime;
			if (pTime) str <<" dt "<<Cosmos::SecondsValue(eTime.getTime(pTime));
			str << std::endl;
			pTime = &eTime;
		}
		str << std::endl;
	}
}

//-----------------------------------------------------------------------
void EventFolder::addEventConsumer(EventFolder::EventConsumer &evC) const
{
	Cosmos::Mutex::Lock lock(_markMutex); // Lock for accessing consumer list.
	_consumers.insert(&evC); // A set only allows one existence so no test needed.
	if (isRegistered())
		evC.init();	// If we are registered, have consumer init itself.
}

void EventFolder::removeEventConsumer(EventFolder::EventConsumer &evC) const
{
	Cosmos::Mutex::Lock lock(_markMutex); // Lock for accessing consumer list.
	_consumers.erase(&evC); // A set only allows one existence so no test needed.
}

//-----------------------------------------------------------------------
//-----------------------------------------------------------------------
EventFolder::WaitForEvent::WaitForEvent(const EventFolder &par): 
	_muWaiter(__FILE__), _par(par), _occurred(false)
{
	_par.addEventConsumer(*this);
}

EventFolder::WaitForEvent::~WaitForEvent()
{
}

bool EventFolder::WaitForEvent::waitForActivity(Cosmos::MicroSecDelay &tLimit)
{
	Cosmos::Mutex::Lock lockIt(_muWaiter);
	while (!_occurred && 
		   _muWaiter.wait(tLimit));
	return _occurred;
}

void EventFolder::WaitForEvent::init()
{
	Cosmos::Mutex::Lock lockIt(_muWaiter);
	_occurred = false;
}

void EventFolder::WaitForEvent::notify()
{
	Cosmos::Mutex::Lock lockIt(_muWaiter);
	_occurred = true;
	_muWaiter.signal();
}

//-----------------------------------------------------------------------
