/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BusManager.h" // Assure can build standalone.
#include "cosmlib/autolog/AutoLog.h"
#include "testerbus/eventbus/TraceEventHandler.h"
#include "testerbus/hwaccess/TraceRegBus.h"
#include "testerbus/instrument/InstrConfigurator.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "cosmlib/system_message/SystemMessage.h"
#include "cap/worker/server/CapServer.h"
#include "RegShadowFactory.h"
#include "InstrumentTable.h"
#include "InstanceTable.h"
#include "ThreadInfo.h"
#include <iomanip>

#ifdef _WINDOWS
#define pthread_self GetCurrentThreadId
#endif

using namespace LTXC;
using Core::TesterBus::BusManager;

//-----------------------------------------------------------------------------
// Function local static variables must be global to module so they are 
//  instanciated at library load time to be thread safe.
namespace {
	Cosmos::Mutex _myMutex;

	const Cosmos::BitMask emptyMask;
	const std::string _genericSys("Generic");
	const std::string _nullStr;

	Cosmos::TokenCodeSet processingModeCodes; // CodeSet for ProcessingMode
	const Cosmos::TokenCode _modeNT("ThreadDisabled", Core::TesterBus::ThreadDisabled, processingModeCodes, 
									"Turn off Hardware multisite/thread support, this special mode is reserved for resource validation and patterns loading on hardware");
	const Cosmos::TokenCode _modeST("SingleThread",   Core::TesterBus::SingleThread,   processingModeCodes, 
									"Single Thread (single site or multisite) flow execution, including the Install flow");
	const Cosmos::TokenCode _modeMT("MultiThread",    Core::TesterBus::MultiThread,    processingModeCodes, 
									"Multi Thread (single site per thread or multisite per thread) flow execution, including the Init flow");

	Cosmos::TokenCodeSet dbgTypeCodes;	// CodeSet for MeasType, NOTE: Clears coarseCounterModeA/B to Mode 0.
	const Cosmos::TokenCode _dbgTDP ("ThreadOwnershipPrint", Core::TesterBus::ThreadOwnershipPrint, dbgTypeCodes);
	const Cosmos::TokenCode _dbgHTC ("HwAreaThreadCheck",    Core::TesterBus::HwAreaThreadCheck,    dbgTypeCodes);
	const Cosmos::TokenCode _dbgRTC ("HwRegThreadCheck",     Core::TesterBus::HwRegThreadCheck,     dbgTypeCodes);
	const Cosmos::TokenCode _dbgEOE ("ExceptionOnError",     Core::TesterBus::ExceptionOnError,     dbgTypeCodes);

	Cosmos::TokenCodeSet tStateCodes; // CodeSet for TesterBusState
	const Cosmos::TokenCode _tbDet("BusDetect",     Core::TesterBus::BusDetect,     tStateCodes);
	const Cosmos::TokenCode _tbInt("BusInit",       Core::TesterBus::BusInit,       tStateCodes);
	const Cosmos::TokenCode _tbRsc("RsrcInit",      Core::TesterBus::RsrcInit,      tStateCodes);
	const Cosmos::TokenCode _tbIDR("IDrvReg",       Core::TesterBus::IDrvReg,       tStateCodes);
	const Cosmos::TokenCode _tbCSI("CapSysInit",    Core::TesterBus::CapSysInit,    tStateCodes);
    const Cosmos::TokenCode _tbFLD("BootTpComplete",Core::TesterBus::BootTpComplete,tStateCodes);
	const Cosmos::TokenCode _tbSMF("SiteMapFrozen", Core::TesterBus::SiteMapFrozen, tStateCodes);
	const Cosmos::TokenCode _tbAct("TestSysActive", Core::TesterBus::TestSysActive, tStateCodes);
	const Cosmos::TokenCode _tbCSR("CapSysReset",   Core::TesterBus::CapSysReset,   tStateCodes);
	const Cosmos::TokenCode _tbTPU("TestProgUnload",Core::TesterBus::TestProgUnload,tStateCodes);

	unsigned int dbgFlags(0);
}

//-----------------------------------------------------------------------------
const Cosmos::TokenCodeSet &BusManager::getProcessingModeTCodes() { return processingModeCodes; }
const Cosmos::TokenCodeSet &BusManager::getDebugFlagTCodes() { return dbgTypeCodes; }
const Cosmos::TokenCodeSet &BusManager::getTBusStateTCodes() { return tStateCodes; }
unsigned int BusManager::getDebugFlags()            const  { return dbgFlags;  }
void         BusManager::setDebugFlags(unsigned int flags) { dbgFlags = flags; }

//-----------------------------------------------------------------------------

BusManager &BusManager::getInstance()
{
	static BusManager *instance = new BusManager();

	return *instance;
}


//-----------------------------------------------------------------------------
BusManager::BusManager():
	_simMode(false),
	_processingMode(ThreadDisabled),
	_systemConfigurator(0),
	_tbusState(0),
	_regShadow(0),
	_traceActivated(false),
	_priorLogState(false),
	_eventHandler(0)
{
	dbgFlags = Cosmos::EnvAccess::getInt("TESTERBUS_THREADDEBUGFLAGS");
	if (dbgFlags & ThreadOwnershipPrint)
		std::cout << "TesterBusManager-Startup: Tid#"<<pthread_self()<<std::endl;
}


BusManager::~BusManager()
{
	// Skip shutdown cleanup, this is done at process shutdown time anyway
	//  The problem is that it runs before all the threads are shutdown which results in 
	//  memory access errors if the BusManager is shutdown before all the threads go away.
}


//-----------------------------------------------------------------------------
void BusManager::installRegShadow(Core::TesterBus::RegShadowFactory *shadow)
{
	if (!shadow) return;
	Cosmos::Mutex::Lock csLock(_myMutex);
	if (_regShadow == shadow) return;

	if (!_threadInfoMap.empty()) 
		std::cout << "TesterBus::BusManager:: RegShadow setup not allowed once registerBus creation has occur'ed."
				  << std::endl;

	if (_regShadow) shadow->nest(_regShadow);
	_regShadow = shadow;
}

//-----------------------------------------------------------------------------
double BusManager::getMasterClockFreq() const
{
	if (_systemConfigurator)
		return _systemConfigurator->getMasterClockFreq();
	return -1;
}

int64_t BusManager::getMasterClockTicks() const
{
	if (_systemConfigurator)
		return _systemConfigurator->getMasterClockTicks();
	return 0;
}

void BusManager::setMasterClockFreq(double requestedFreq, int64_t ticks)
{
	double sysfreq(0);
	if (_systemConfigurator)
		sysfreq = _systemConfigurator->establishSystemClockFreq(requestedFreq);
	if (sysfreq < 1)
		return;	// Frequency not programmable, leave alone with no exception. 

	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->setMasterClockFreq(sysfreq, ticks);
}

//-----------------------------------------------------------------------------
namespace {
	std::vector<Cosmos::MutexCondition*> _waitList;
	void _wakeupWaiters() {
		while(_waitList.size() > 0) {
			Cosmos::MutexCondition *waiter(_waitList.back());
			if (waiter) {
				Cosmos::Mutex::Lock wlock(*waiter);
				waiter->signal(); // Issue wakeup to the thread.
			}
			_waitList.pop_back(); // Eliminate from list.
		}
	}
}

unsigned int BusManager::waitForTBusChange(unsigned int currVal, int usTimeout)
{
	Cosmos::Mutex::Lock csLock(_myMutex);	
	if (_tbusState == currVal) {
		std::stringstream waitName;
		waitName<<"TBusWaitState_"<<pthread_self();
		Cosmos::MutexCondition wakeupCond(waitName.str().c_str());
		Cosmos::Mutex::Lock wLock(wakeupCond);
		int waitIdx(_waitList.size());
		_waitList.push_back(&wakeupCond);
		csLock.unlock();
		Cosmos::MicroSecDelay tout(usTimeout);
		while (wakeupCond.wait(tout));
		csLock.lock();
		if ((waitIdx < _waitList.size()) &&
			(_waitList[waitIdx] == &wakeupCond))
			_waitList[waitIdx] = 0; // Clear our entry on timeout.
	}
	return _tbusState;
}

unsigned int BusManager::getTBusState()
{
	Cosmos::Mutex::Lock csLock(_myMutex);	
	return _tbusState;
}

void BusManager::setTBusState(unsigned int bits)
{
	if (bits) {
		Cosmos::Mutex::Lock csLock(_myMutex);	
		unsigned int prev(_tbusState);
		_tbusState |= bits;
		if (prev != _tbusState) _wakeupWaiters();
		bits &= ~prev; // Only log bits that actually got set.
	}
	if (bits) { // Expect one bit change for a call.
		std::stringstream sstr;
		const Cosmos::TokenCode *tcode(tStateCodes.find(bits));
		if (tcode) sstr<<"TesterBus.ConfigState."<<tcode->name();
		else sstr<<"TesterBus.ConfigState.StateMask("<<std::hex<<bits<<std::dec<<")";
		Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString(sstr.str().c_str())); 
	}
}

void BusManager::clrTBusState(unsigned int bits)
{
	bits &= TStateClrMask; // Assure to mask to clearable bits only.
	if (bits) {
		Cosmos::Mutex::Lock csLock(_myMutex);	
		unsigned int prev(_tbusState);
		_tbusState &= ~bits;
		if (prev != _tbusState) _wakeupWaiters();
		bits &= prev; // Only log bits that were knocked out.
	}
	if (bits & TestSysActive) 
		Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("TesterBus.ConfigState.TestSysInactive"));
}

//-----------------------------------------------------------------------------
BusManager::LoadConfigurators::LoadConfigurators(BusManager &mgr, const std::string &simList)
{
	Cosmos::CapServer::Startup(); // Assure CapServer is started.

	// One-time activity only.
	mgr._traceActivated = Cosmos::AutoLog::isActivated();
	bool err(true);
	try {
		// load all system configurators
		Cosmos::Silo::Manager::loadAllPlugins("config/required", false, true);
		//Cosmos::Silo::Manager::loadAllPlugins("hw/systems");
		// load all other (non-system) configurators
		Cosmos::Silo::Manager::loadAllPlugins("hw/configurators");
		err = false;
	}
	catch (Cosmos::BaseException &e) {
		std::cout<<"***BusManager: Exception detected loading plugins\n"<<e.getErrorData().getDetail()<<std::endl;
	}
	catch (std::exception &e) { 
		std::cout<<"***BusManager: Std::Exception detected loading plugins\n"<<e.what()<<std::endl;
	}
	catch (...) { 
		std::cout<<"***BusManager: Unknown-Exception detected loading plugins"<<std::endl;
	}
	Cosmos::BaseException::clearException();
	if (err)
		return;

	Cosmos::Silo &silo(InstrConfigurator::getSilo());
	bool isReal = false; // If any configurator is real mode all are in realmode.

	for(Cosmos::Silo::Map::const_iterator itr(silo.begin()); itr != silo.end(); ++itr) {
		InstrConfigurator *const configurator(static_cast<InstrConfigurator *>(itr->second));
		if (!configurator->inSimMode()) {
			isReal = true;
			if (configurator->isSystem()) { // Real HW, determine system configurator at initial setup.
				mgr._systemConfigurator = configurator; // HwProbe will validate there is only one request.
				break; // Break after we determine RealMode and sysConfigurator.
			}
		}
	}

	mgr._simMode = !isReal;
	mgr._simList = simList;

	mgr.setTBusState(BusDetect); // Set our bus state.
}

void BusManager::busDetect(const std::string &simList)
{
	static LoadConfigurators *loader(new LoadConfigurators(*this, simList)); // Compiler assures thread-safe one-time startup.
}


//-----------------------------------------------------------------------------
bool BusManager::_isConfiguratorEnabled(const Cosmos::PooledString &areaName)
{
	if (!_simMode) return true;  // In real mode everything is enabled.
	if (_simList.empty()) return true;  // No simList, everything is enabled.

	Cosmos::TokenParser simSet(_simList.c_str(), ","); // Turn simList into a tokenSet.
	return simSet.contains(areaName.cString());
}

//-----------------------------------------------------------------------------
void BusManager::probeBus(InstrumentIDMap const &simInstrIDs)
{
	_configurators.clear(); // Figure out what configurators are active.
	Cosmos::Silo &silo(InstrConfigurator::getSilo());
	for(Cosmos::Silo::Map::const_iterator itr(silo.begin()); itr != silo.end(); ++itr) {
    // TODO determine which system configurator is the only one to be enabled
    // non-system configurators (GPIB, USB...) are enabled if associated with a valid system configurator
    // No need to check sytem configurator vs board names since already done in legacy database
		InstrConfigurator *const configurator(static_cast<InstrConfigurator *>(itr->second));
		if (_isConfiguratorEnabled(itr->first) &&
		    (configurator->probe(_simMode, simInstrIDs))) {
			_configurators.insert(configurator);
		}
		if (configurator->isSystem()) {
			if (!_systemConfigurator)
				_systemConfigurator = configurator;
			else if (_systemConfigurator != configurator) {
				std::stringstream detail;
				detail<<"Established configurator= "<<_systemConfigurator->getName()
					  <<", requested configurator= "<<configurator->getName();
				COSMOS_THROW(Cosmos::RuntimeError, 
							 "BusManager::probeBus - Only one system configurator allowed.", detail.str());
			}
		}
	}
}

void BusManager::configBus(Core::InstrumentConfig::ConfigMode mode, Core::InstrumentIDMap const &simInstrIDs)
{
	// For all active configurators, instantiate the available instruments.
	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->config(mode);

	InstrumentTable &iTbl = InstrumentTable::getInstrumentTable();
	// For all installed instruments, have them instantiate any required dependencies.
	Cosmos::BitMask prevSlots, newSlots(iTbl.getAllSlots());
	while (!newSlots.empty()) {	// Let each instrument configure its key dependencies.
		for(Cosmos::BitMask::iterator slot(newSlots.begin()); !slot.atEnd(); ++slot)
			iTbl.getInstrBase(*slot)->instantiateDependencies(mode, simInstrIDs);

		prevSlots += newSlots;
		newSlots   = iTbl.getAllSlots();
		newSlots  -= prevSlots;	// Repeat until no new instruments exist.
	}

  // must move check for list of simulated instruments vs. instrument table
  // to caller as it can only be performed after initBus()

	// Then have the instrument table assign the system resources.
	//  This triggers a lock to the instrument table for any additions after this point.
	iTbl.assignResources();
}

void BusManager::initBus()
{
	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->init();

	setTBusState(BusInit);
}

void BusManager::powerOnReset()
{
	Cosmos::MicroSecDelay accumDelay;
	HWContext hwc;
	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr) {
		HWContext::MicroSecDelayIsolator miso(hwc, &accumDelay);
		(*itr)->powerOnReset(hwc); // Each configurator runs with zero'd delay.
	}
	accumDelay.wait();		// Wait for power on reset delay before return.
}

//-----------------------------------------------------------------------------
bool BusManager::checkAndClearStatus(Core::TesterBus::ErrorStatus &errStat, const std::string &activityName)
{
	EventTimeMark tMark(EventTimeMark::Sys);
	if (_eventHandler) 
		_eventHandler->setCurrentTime(tMark);
	//Cosmos::Mutex::Lock csLock(_myMutex); ** Does not touch private thread tables, no need for Mutex::Lock.
	// Update errors into local error status structure.
	_currBusStatus.updateInit(tMark.getTime());

	// Check each instrument first.
	const InstrumentTable::InstrBaseList &iList = InstrumentTable::getInstrumentTable().getInstruments();
	for(InstrumentTable::InstrBaseList::const_iterator itr(iList.begin()); itr != iList.end(); ++itr)
		(*itr)->checkAndClearStatus(_currBusStatus);

	// Then check the bus configurator/managers.
	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->checkAndClearStatus(_currBusStatus);

	errStat = _currBusStatus;
	if(!_currBusStatus.hasError()) return false;

	std::stringstream msgLog;
	msgLog<<"CommunicationError: Prior activity "<<activityName<<std::endl;
	for(ErrorStatus::MsgMap::const_iterator sitr(_currBusStatus.msgMap().begin()),
			seItr(_currBusStatus.msgMap().end()); sitr != seItr; ++sitr)
		for(ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()),
				meItr(sitr->second.end()); mitr != meItr; ++mitr) {
			if (sitr->first<0) msgLog<<" SystemItem: 0x";
			else msgLog<<" Slot"<<sitr->first<<": 0x";
			msgLog<<std::hex<<mitr->first<<std::dec<<" "<<mitr->second<<std::endl;
		}
	
	// Log error into System error message log.
	Cosmos::SystemMessage::output(Cosmos::SystemMessage::SysLog_Error,
								  "Core::TesterBus", msgLog.str());
	return true;
}

//-----------------------------------------------------------------------------
// returns the current system configurator name, valid only after probeBus()
// i.e. "DMD", "PHX", "Xseries"
const std::string &BusManager::getSystemConfiguratorName() const 
{
	if (_systemConfigurator) return _systemConfigurator->name();
	if (!InstrumentTable::getInstrumentTable().getNumInstruments()) return _nullStr;
	return _genericSys;			// Some real non-system HW exists, we are a genericSystem.
}

//-----------------------------------------------------------------------------
// returns the current system type name, valid only after probeBus()
// defaulted to system configurator name in not overwritten in configurator
// i.e. "CX", "EX", "MX"
const std::string &BusManager::getSystemTypeName() const 
{
	if (_systemConfigurator) return _systemConfigurator->getSystemTypeName();
	if (!InstrumentTable::getInstrumentTable().getNumInstruments()) return _nullStr;
	return _genericSys;			// Some real non-system HW exists, we are a genericSystem.
}

//-----------------------------------------------------------------------------
// returns the current system unique serial number, valid only after probeBus()
// i.e. "DMD", "PHX", "Xseries"
const std::string &BusManager::getSystemId() const 
{
	if (_systemConfigurator) return _systemConfigurator->getSystemId();
	if (!InstrumentTable::getInstrumentTable().getNumInstruments()) return _nullStr;
	return _genericSys;			// Some real non-system HW exists, we are a genericSystem.
}

//-----------------------------------------------------------------------------
const std::string &BusManager::getTesterName()
{
    if (testerName.empty()) testerName = Cosmos::ProcessInfo::getTesterName();
    return testerName; 
}

void BusManager::setTesterName(const std::string &name)
{ 
    if (!name.empty()) Cosmos::ProcessInfo::setTesterName(name);
    testerName = name; 
}

//-----------------------------------------------------------------------------
Core::TesterBus::ThreadInfo &BusManager::getThreadInfo(Core::TesterBus::ThreadTag::Codes code, int tagVal)
{
    static __thread ThreadInfo *tInfo(0);
	if (tInfo == 0) {
        pthread_t tid = pthread_self();
        Cosmos::Mutex::Lock lock(_myMutex); // Lock to get ThreadInfo object.
        ThreadInfoMap::iterator itr(_threadInfoMap.find(tid));
        if (itr != _threadInfoMap.end()) tInfo = itr->second;
        else {
            tInfo = new ThreadInfo(tid); // New thread, default to all sites enabled.
            tInfo->setSiteMask(_allSites, _allSystemPins);
            
            _threadInfoMap[tid] = tInfo;
            //_threadTagFifo.tag(tid, tInfo, ThreadTag::NewCxt, 0);
        }
        //if (code != ThreadTag::NoTag)
		//_threadTagFifo.tag(tid, tInfo, code, tagVal);
    }
    return *tInfo;
}

//-----------------------------------------------------------------------------
void BusManager::getHwActivity(ThreadActivityMap &actMap)
{
	actMap.clear();
	Cosmos::Mutex::Lock lock(_myMutex);
	for(ThreadInfoMap::const_iterator itr(_threadInfoMap.begin()); itr != _threadInfoMap.end(); ++itr)
		actMap[itr->first] = itr->second->getActivityCount();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void BusManager::setProcessingMode(Core::TesterBus::ProcessingMode mode)
{
	_processingMode = mode;

	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->setProcessingMode(mode);
}

//-----------------------------------------------------------------------------
void BusManager::initSiteMapping(const Cosmos::BitMask &sites, 
								 const Cosmos::BitMask &systemPins)
{
	Cosmos::Mutex::Lock csLock(_myMutex);
	if (isThreadEnabled())
		COSMOS_THROW(Cosmos::RuntimeError,
					   "BusManager:: Site setup not allowed with thread processing enabled.", "");

	_allSites      = sites;
	_allSystemPins = systemPins;

	// Update the bus configurator/managers, incase someone cares.
	for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
		(*itr)->setupSiteMapping(_allSites);

	// Update all current threads with the allSites and allSystemPins mask, since thread processing mode is off.
	for(ThreadInfoMap::iterator tItr(_threadInfoMap.begin()); tItr != _threadInfoMap.end(); ++tItr)
		tItr->second->setSiteMask(_allSites, _allSystemPins);

	if (_regShadow) // If shadow reg interface exist let it know to update.
		_regShadow->updateConfig();
}

//-----------------------------------------------------------------------------
Core::TesterBus::ThreadInfo &BusManager::setCurrThreadSiteMask(Cosmos::BitMask const &sites, Cosmos::BitMask const &rsrcs)
{
	ThreadInfo &tInfo(getThreadInfo(ThreadTag::SetSites, (int)sites.extract(0)));
	tInfo.setSiteMask(sites, rsrcs);
	return tInfo;
}

//-----------------------------------------------------------------------------
void BusManager::accumThreadEventFolder(Core::TesterBus::ThreadInfo &tInfo, 
										const Core::EventFolder &evFolder, bool aflg)
{
	tInfo.accumEventFolder(evFolder, aflg);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Core::RegisterBus &BusManager::registerBus(Core::RegisterBus *newBus)
{
	// Encapsulate newRegister bus objects with tracer and shadow mechanism.
	if (isLoggingAllowed())
		newBus = new RegBusTracer(*newBus);
	if (_regShadow)
		newBus = _regShadow->newShadow(*newBus);
	return *newBus;
}

void BusManager::deleteTracer(Core::RegisterBus &parent, Core::RegisterBus *tracer)
{
	if (&parent != tracer) {
		if (_regShadow) 
			_regShadow->cleanupShadows(parent, tracer);
		else
			delete tracer;
	}
}

Core::TesterBus::EventHandler &BusManager::getEventHandler()
{
	if (!_eventHandler) {
		if (!_systemConfigurator)
			COSMOS_THROW(Cosmos::RuntimeError, "BusManager:: No EventHandler without system configurator.", "");

		_eventHandler = _systemConfigurator->createEventHandler();
		if (!_eventHandler)
			COSMOS_THROW(Cosmos::RuntimeError, "BusManager:: Error createing EventHandler", 
						 ("System Configurator:"+_systemConfigurator->name()));

		if (isLoggingAllowed())
			_eventHandler = new EventTracer(*_eventHandler);
	}
	return *_eventHandler;
}

// User to/from System Translator for slots...
Core::TesterBus::UserSystemTranslator const &BusManager::getUserSystemTranslator(std::string const &configuratorName) const
{
  if (!configuratorName.empty()) {
	  InstrConfigurator *configurator(static_cast<InstrConfigurator *>
									  (InstrConfigurator::getSilo().find(Cosmos::PooledString(configuratorName.c_str()))));
	  if (configurator)
		  return configurator->getUserSystemTranslator();
  }

  if (!_systemConfigurator)
	  return InstrConfigurator::getDefaultUserSystemTranslator();
  //COSMOS_THROW(Cosmos::RuntimeError, "BusManager:: No UserSystemTranslator without system configurator.", "");
  return _systemConfigurator->getUserSystemTranslator();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool BusManager::isLoggingAllowed() const
{
	// If trace not activated at startup, Cosmos::AutoLog testerbus tracing is not possible.
	//  This is due to registerbus ownership across threads that do not update context.
	//  IE. The same routine stays in context continuously once started.  
	//  IE.  The register object is not re-instanciated once created.
	return _traceActivated;
}

//-----------------------------------------------------------------------------
void BusManager::enableTracing(int eMsk)
{
	Cosmos::Mutex::Lock csLock(_myMutex);
	if ((eMsk & Cosmos::AutoLog::TesterBus) && !isLoggingAllowed()) {
		std::cout<<"TesterBus:: Tracing not activated, register level tracing not possible." <<std::endl
				 <<"   Tracing must be activated at process startup, using 'set COSMOS_TRACE_FILE=xxxx'" << std::endl
				 <<"   NOTE::Default startup is disabled, to start-up enabled use 'set COSMOS_TRACE_ENABLED=1'" << std::endl;
		eMsk &= ~Cosmos::AutoLog::TesterBus;
	}
	if ((eMsk & Cosmos::AutoLog::TesterBus) && !(eMsk & Cosmos::AutoLog::Ita)) {
		_priorLogState = !!isTracingOn(Cosmos::AutoLog::Ita);
		eMsk |= Cosmos::AutoLog::Ita;
	}
	else _priorLogState = true;
	Cosmos::AutoLog::enableTraceLevel(Cosmos::AutoLog::All, static_cast<Cosmos::AutoLog::Level>(eMsk));
}

//-----------------------------------------------------------------------------
void BusManager::disableTracing(int eMsk)
{
	Cosmos::Mutex::Lock csLock(_myMutex);
	if ((eMsk & Cosmos::AutoLog::TesterBus) && !_priorLogState) 
		eMsk |= Cosmos::AutoLog::Ita;
		
	Cosmos::AutoLog::enableTraceLevel(Cosmos::AutoLog::AlogNone, (Cosmos::AutoLog::Level)eMsk);
}

//-----------------------------------------------------------------------------
int BusManager::isTracingOn(int eMsk) const
{
	return Cosmos::AutoLog::getTraceLevel() & eMsk;
}

//-----------------------------------------------------------------------------
void BusManager::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flags, const std::string &offs)
{
	ResourceManager &rMgr(ResourceManager::Reference());
    InstanceTable &instanceTbl(InstanceTable::Reference());
	Cosmos::Mutex::Lock lock(_myMutex);
	if (Cosmos::OStreamFlags::isXml(str)) {
		for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
			(*itr)->displayConfig(str, flags, offs);
		// For now, just display the bus Instr info.
		str << "<TesterBus_Config>"
			<< "<Mode>"   <<(isSimMode()?"Sim":"Real")<<"</Mode>"
			/*<< "<System><Type>"<<getSystemTypeName()<<"</Type>";
		if (InstrumentTable::getInstrumentTable().getNumInstruments()>0) str<<"<Id>"<<getSystemId()<<"</Id>";
		str << "<Configurator>"<<getSystemConfiguratorName()<<"</Configurator></System>"*/
			<< "<NumInstruments>"    <<InstrumentTable::getInstrumentTable().getNumInstruments() <<"</NumInstruments>"
			<< "<NumTypes>"          <<InstrumentTable::getInstrumentTable().getNumInstrTypes() <<"</NumTypes>"
			<< "<MasterClockFreq>"   <<Cosmos::FrequencyValue(getMasterClockFreq()) <<"</MasterClockFreq>"
			<< "<MasterClockTicks>"  <<getMasterClockTicks() <<"</MasterClockTicks>"
			<< "<SystemRsrcs>"       <<_allSystemPins <<"</SystemRsrcs>"
			<< "<LoadedRsrcs>"       <<rMgr.getAllSiteMappedRsrcs() <<"</LoadedRsrcs>"
			<< "<ProcessingMode>"    << processingModeCodes.name(_processingMode) <<"</ProcessingMode>"
			<< "<TotalSites>"        <<_allSites <<"</TotalSites>"
			<< "<NumThreadsActive>"<<_threadInfoMap.size()<<"</NumThreadsActive>";
		if (isLoggingAllowed())
			str << "<Tracing mode='"<<(isLoggingOn()?"on":"off")<<"'>"
				<<Cosmos::AutoLog::getTraceFile().getLogName()<<"</Tracing>";
		else str << "<Tracing mode='off'/>";
		str << "</TesterBus_Config>"
			<< std::endl;
	}
	else {
		str << offs << "TesterBus Config: " << ((isSimMode()) ? "SimMode" : "RealMode")
	/*		<< ", System: Type="<<getSystemTypeName();
		if (InstrumentTable::getInstrumentTable().getNumInstruments()>0) str<<", Id="<<getSystemId();
		str << ", Configurator="<<getSystemConfiguratorName()<<std::endl
			<< offs << " NumInstruments=" << InstrumentTable::getInstrumentTable().getNumInstruments()
			<< ", NumTypes=" << InstrumentTable::getInstrumentTable().getNumInstrTypes()*/
			<< offs <<", MasterClockFreq=" << Cosmos::FrequencyValue(getMasterClockFreq()) <<"\n"
			<< offs <<", MasterClockTicks="  << getMasterClockTicks() <<"\n"
			<< offs << " SystemRsrcs=" <<_allSystemPins <<"\n"
			<< offs << " LoadedRsrcs=" <<rMgr.getAllSiteMappedRsrcs() <<"\n"
			<< ", totalSites=" << _allSites
			<< ", NumThreads= " << _threadInfoMap.size();
		if (!isLoggingAllowed())
			str << ", Tracing not activated";
		else
			str << "\n" <<offs << " Tracing "
				<< ((isLoggingOn()) ? "en" : "dis")
				<< "abled to file:" << Cosmos::AutoLog::getTraceFile().getLogName();
        str<<std::endl;
        if (instanceTbl.isActive()) {
            str<<offs; 
            instanceTbl.displayConfig(str);
        }
		for(ActiveConfigs::iterator itr(_configurators.begin()); itr != _configurators.end(); ++itr)
			(*itr)->displayConfig(str, flags, offs);
	}
}

//-----------------------------------------------------------------------------
