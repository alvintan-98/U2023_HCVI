/*************************************************************************\    
* (c) Copyright 2012-2012 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "BusyTrackCap.h" // 1st include to assure can build standalone
#include "cap/worker/driver/CapDriverCapability.h"
#include "cap/worker/driver/CapFactoryCapability.h"
#include "RootNavigator.h"

using namespace LTXC;
using Cosmos::CapConnect::TrackerDataCap;
using Cosmos::CapConnect::TrackerTblCap;
using Cosmos::CapConnect::BusyTrackerCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _btrackCapPath("Core.BusyTracker");
	const Cosmos::Token _btTblCapPath ("Core.BusyTracker.Table");
	const Cosmos::Token _btDataCapPath("Core.BusyTracker.Data");
		
	Cosmos::CapImpl::DriverDesc _btrackDescription("\
BusyTracker:  Provides information on process busy activities which need to be user visible.");
				
	Cosmos::CapImpl::DriverDesc _btTblDescription("\
BusyTracker.Table:  Captured table of (active / completed) busy tasks.");
				
	Cosmos::CapImpl::DriverDesc _btDataDescription("\
BusyTracker.Data:  Captured busy task info element.");

	Cosmos::CapImpl::CallbackToken tDisplay("Display", "Produce an information display summary.");
	Cosmos::CapImpl::CallbackToken tRefresh("Refresh", "Update with latest busyData.");
	Cosmos::CapImpl::CallbackToken tName   ("Name");
	Cosmos::CapImpl::CallbackToken tExcTime("ExecutionTime", "Current execution time for task.");
	Cosmos::CapImpl::CallbackToken tExpDur ("ExpectedDuration", "Expected duration of task");
	Cosmos::CapImpl::CallbackToken tThrdId ("ThreadId", "Thread Id of the selected task");
	Cosmos::CapImpl::CallbackToken tNumStps("NumSteps", "Number of steps for task");
	Cosmos::CapImpl::CallbackToken tStpName("StepName", "Current step name");
	Cosmos::CapImpl::CallbackToken tCurStep("CurrStep", "Current step index");
	Cosmos::CapImpl::CallbackToken tActCnt ("ActiveCount", "Activity counter");

	Cosmos::CapImpl::CallbackToken tIndex  ("Index",   "Get system performance Frequency Count value");
	Cosmos::CapImpl::CallbackToken tNumItms("NumItems", "Num items in table");
	Cosmos::CapImpl::CallbackToken tData   ("Data",     "Access the [index] item in the table.");

	Cosmos::CapImpl::CallbackToken tSumName("SummaryName", "Access the [index] item in the table.");
	Cosmos::CapImpl::CallbackToken tLastTsk("LastTask",    "Name of most recent active task.");
	Cosmos::CapImpl::CallbackToken tNumActv("NumActive",   "Numbers of active tasks.");
	Cosmos::CapImpl::CallbackToken tMaxDura("MaxDuration", "Currently expended busy time.");
	Cosmos::CapImpl::CallbackToken tMaxRema("MaxRemainder", "Amount of busy time remaining.");
	Cosmos::CapImpl::CallbackToken tMaxOver("MaximumOver", "Amount busy time exceeds expected.");
	Cosmos::CapImpl::CallbackToken tActDtl ("ActiveDetail", "Get detail table of active busy information.");
	Cosmos::CapImpl::CallbackToken tCompDtl("CompletedDetail", "Get detail table of completed busy information.");

	//-----------------------------------------------------------------------
	Cosmos::Mutex _bsyMu; // Only has full knowledge if our process is SessionLeader.
	typedef std::set<std::string> StringSet;
	StringSet _busySessions;	// Known busy sessions.

	Cosmos::CapImpl::CallbackToken tBsySum("Summary",      "Busy summary for this process.");
	Cosmos::CapImpl::CallbackToken tBsySes("BusySession",  "Known Busy session ids");
	Cosmos::CapImpl::CallbackToken tClrBsy("ClearSession", "Clear Busy session id");
	//-----------------------------------------------------------------------

	TrackerDataCap::Factory *_tDataFac(0);
	TrackerTblCap::Factory  *_tTblFac(0);
	BusyTrackerCap::Factory *_busyFac(0);

	std::string _dataDisplay(const Cosmos::BusyTracker::Data &d) {
		std::stringstream sstr;
		sstr<<d._trackerName<<" execTime="<<Cosmos::SecondsValue(d._execTime.time());
		if (d._expectedDur > 1e-3) sstr<<", remaining="<<Cosmos::SecondsValue(d._expectedDur);
		if (d._numSteps    > 1)    sstr<<", numSteps="<<d._numSteps;
		sstr<<", action count="<<d._actCount;
		if (d._currStep > 1) {
			sstr<<", currStep="<<d._currStep;
			if (d._stepName != Cosmos::PooledString::nullStr())
				sstr<<" "<<d._stepName;
		}
		sstr<<", threadId=0x"<<std::hex<<d._threadId<<std::dec;
		return sstr.str();
	}
}

//-------------------------------------------------------------------------------------------
void Cosmos::CapConnect::BusyTrackerCap::Initialize()
{ // Called at DLL init time prior to anything else, no need for locking.
	if (_busyFac)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackCap::Initialize only supports single dll execution.",
					 "Multiple exection detected.");

	new TrackerDataCap::Factory();
	new TrackerTblCap::Factory();
	new BusyTrackerCap::Factory();
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
BusyTrackerCap::Factory::Factory():
	CapFactory(_btrackCapPath.str())
{
	if (!_busyFac) _busyFac = this;
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackCap::CapFactory only supports single existence.",
					 "Multiple existence requested.");

 	add(new Cosmos::CapDriverSCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tSumName,this,0,&BusyTrackerCap::getSummName));
 	add(new Cosmos::CapDriverSCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tLastTsk,this,0,&BusyTrackerCap::getLastTask));
 	add(new Cosmos::CapDriverICallback<BusyTrackerCap,BusyTrackerCap::Factory>(tNumActv,this,0,&BusyTrackerCap::getNumActive));
 	add(new Cosmos::CapDriverICallback<BusyTrackerCap,BusyTrackerCap::Factory>(tActCnt ,this,0,&BusyTrackerCap::getActCount));
 	add(new Cosmos::CapDriverDCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tExcTime,this,0,&BusyTrackerCap::getExecTime));

 	add(new Cosmos::CapDriverSCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tDisplay,this,&BusyTrackerCap::doDisplay,&BusyTrackerCap::getDisplay));

	Cosmos::CapDriverAnyCallback<BusyTrackerCap,BusyTrackerCap::Factory> *anyCb;
	add(anyCb = new Cosmos::CapDriverAnyCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tMaxDura,this));
	anyCb->addS(0,&BusyTrackerCap::dispMaxDur);
	anyCb->addArea(0,&BusyTrackerCap::getMaxDur);

	add(anyCb = new Cosmos::CapDriverAnyCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tMaxRema,this));
	anyCb->addS(0,&BusyTrackerCap::dispMaxRem);
	anyCb->addD(0,&BusyTrackerCap::getMaxRemain);
	anyCb->addArea(0,&BusyTrackerCap::getMaxRem);

	add(anyCb = new Cosmos::CapDriverAnyCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tMaxOver,this));
	anyCb->addS(0,&BusyTrackerCap::dispMaxOver);
	anyCb->addD(0,&BusyTrackerCap::getMaxOver);
	anyCb->addArea(0,&BusyTrackerCap::getMaxOver);

	add(anyCb = new Cosmos::CapDriverAnyCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tRefresh,this));
	anyCb->addInvoke(&BusyTrackerCap::doRefresh);
	anyCb->addB(0,&BusyTrackerCap::doRefresh);
	anyCb->addD(&BusyTrackerCap::setRefresh,&BusyTrackerCap::getRefresh);

 	add(new Cosmos::CapDriverAreaCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tActDtl ,this,0,&BusyTrackerCap::getActDet));
 	add(new Cosmos::CapDriverAreaCallback<BusyTrackerCap,BusyTrackerCap::Factory>(tCompDtl,this,0,&BusyTrackerCap::getCompltd));

 	add(new Cosmos::CapFactorySCallback<BusyTrackerCap::Factory>(tBsySes,this,&BusyTrackerCap::Factory::setSess,0,0,&BusyTrackerCap::Factory::getSessions));
 	add(new Cosmos::CapFactorySCallback<BusyTrackerCap::Factory>(tClrBsy,this,&BusyTrackerCap::Factory::clrSess,0));
 	add(new Cosmos::CapFactorySCallback<BusyTrackerCap::Factory>(tBsySum,this,0,&BusyTrackerCap::Factory::getSumm));
}

BusyTrackerCap::Factory::~Factory()
{
}

const Cosmos::CapImpl::DriverDesc &BusyTrackerCap::Factory::getDescription() const
{
	return _btrackDescription;
}

BusyTrackerCap::Factory *BusyTrackerCap::Factory::factoryTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*)
{
	return this;
}

BusyTrackerCap *BusyTrackerCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	BusyTrackerCap *dvr = static_cast<BusyTrackerCap*>(cxt.getDriver(this));
	if (!dvr) cxt.setDriver(this, dvr = new BusyTrackerCap());
	else dvr->updateData(false); // Check for update on each access.
	return dvr;
}

void BusyTrackerCap::Factory::reportToSessionLeader(bool isActive)
{
	// open local CPU session leader to report busy activity.
	CapArea::Pointer cap(RootNavigator::accessSessionLeader(true));

	if (cap.valid()) {
		if (isActive)
			cap->setS(("CAP."+_btrackCapPath.str()+"."+tBsySes.str()).c_str(), RootNavigator::getSessionAddress());
		else 
			cap->setS(("CAP."+_btrackCapPath.str()+"."+tClrBsy.str()).c_str(), RootNavigator::getSessionAddress());
	}
}

void BusyTrackerCap::Factory::getSumm(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	BusyTracker::getBusySummary(val);
}

void BusyTrackerCap::Factory::setSess(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	Cosmos::Mutex::Lock lock(_bsyMu);
	_busySessions.insert(val);
}

void BusyTrackerCap::Factory::clrSess(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	Cosmos::Mutex::Lock lock(_bsyMu);
	_busySessions.erase(val);
}

void BusyTrackerCap::Factory::getSessions(const Cosmos::Token&, Cosmos::ArrayOfString &arr, int,int, Cosmos::CapContext&)
{
	Cosmos::Mutex::Lock lock(_bsyMu);
	int i(0);
	arr.resize(_busySessions.size());
	for(StringSet::const_iterator itr(_busySessions.begin()), etr(_busySessions.end()); itr != etr; ++itr, ++i)
		arr[i] = *itr;
}

void BusyTrackerCap::Factory::doInit(Cosmos::CapContext&)
{
}

void BusyTrackerCap::Factory::doReset(Cosmos::CapContext&)
{
}

//--------------------------------------------------------------------------------------------
BusyTrackerCap::BusyTrackerCap():
	CapDriver(*_busyFac), _refreshRate(0), _numActive(0)
{		
	updateData(true); // Get latest data when established.
}
			
BusyTrackerCap::~BusyTrackerCap()
{		
}
			
void BusyTrackerCap::updateData(bool force)
{
	if (!force && (_refreshRate < 1e-15))
		force = CpuTickTime().time(_lastUpdate) <= _refreshRate;

	if (force) {
		_numActive = BusyTracker::getBusyActivity(_summary, &_maxDuration, &_maxRemaining, &_maxOverage);
		_lastUpdate.tag();
	}
}

void BusyTrackerCap::doRefresh(const Cosmos::Token&, Cosmos::CapContext&)
{
	updateData(true); // Force update.
}

void BusyTrackerCap::doRefresh(const Cosmos::Token&, bool &val, Cosmos::CapContext&)
{
	updateData(true); // Force update.
	val = _numActive != 0;
}

void BusyTrackerCap::setRefresh(const Cosmos::Token&, double val, Cosmos::CapContext&, bool)
{
	_refreshRate = val;
	updateData(false); // Re-check for update in case new setting needs it.
}

void BusyTrackerCap::getRefresh(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _refreshRate;
}

void BusyTrackerCap::getSummName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _summary._trackerName.cString();
}

void BusyTrackerCap::getLastTask(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _summary._stepName.cString();
}

void BusyTrackerCap::getNumActive(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _numActive;
}

void BusyTrackerCap::getActCount(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _summary._actCount;
}

void BusyTrackerCap::getExecTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _summary._execTime.time();
}

void BusyTrackerCap::getMaxRemain(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _maxRemaining._expectedDur;
}

void BusyTrackerCap::getMaxOver(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _maxOverage._execTime.time();
}

void BusyTrackerCap::_doDisplay(std::ostream &sstr)
{
	if (!_numActive) 
		sstr<<"No active tasks";
	else {
		sstr<<_summary._trackerName<<" "<<_numActive <<" active tasks, count="<<_summary._actCount;
		if (_maxRemaining._expectedDur > 1e-3) sstr<<", remaining="<<SecondsValue(_maxRemaining._expectedDur);
		sstr<<", current task: "<<_summary._stepName;
	}
}

void BusyTrackerCap::getDisplay(const Cosmos::Token&, std::string& val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_doDisplay(sstr);
	val = sstr.str();
}

void BusyTrackerCap::doDisplay(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	_doDisplay(std::cout);
	std::cout<<std::endl;
}

void BusyTrackerCap::dispMaxDur(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _dataDisplay(_maxDuration);
}

void BusyTrackerCap::dispMaxRem(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _dataDisplay(_maxRemaining);
}

void BusyTrackerCap::dispMaxOver(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _dataDisplay(_maxOverage);
}

const Cosmos::CapRoute::Node *BusyTrackerCap::getMaxDur (const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return _tDataFac->stuff(val, _maxDuration);
}

const Cosmos::CapRoute::Node *BusyTrackerCap::getMaxRem (const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return _tDataFac->stuff(val, _maxRemaining);
}

const Cosmos::CapRoute::Node *BusyTrackerCap::getMaxOver(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	return _tDataFac->stuff(val, _maxOverage);
}

const Cosmos::CapRoute::Node *BusyTrackerCap::getActDet (const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	BusyTracker::getBusyActivity(_summary, &_maxDuration, &_maxRemaining, &_maxOverage, &_activeDetail);
	return _tTblFac->stuff(val, _activeDetail, true);
}

const Cosmos::CapRoute::Node *BusyTrackerCap::getCompltd(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
	BusyTracker::getBusyActivity(_summary, &_maxDuration, &_maxRemaining, &_maxOverage, 0, &_completedDetail);
	return _tTblFac->stuff(val, _completedDetail, false);
}

//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
TrackerTblCap::Factory::Factory():
	CapFactory(_btTblCapPath.str())
{
	if (!_tTblFac) _tTblFac = this;
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackTblCap::CapFactory only supports single existence.",
					 "Multiple existence requested.");

 	add(new Cosmos::CapDriverICallback<TrackerTblCap,TrackerTblCap::Factory>(tNumItms,this,0,&TrackerTblCap::getNumItems));
 	add(new Cosmos::CapDriverICallback<TrackerTblCap,TrackerTblCap::Factory>(tIndex  ,this,&TrackerTblCap::setIndex,&TrackerTblCap::getIndex));
 	add(new Cosmos::CapDriverSCallback<TrackerTblCap,TrackerTblCap::Factory>(tDisplay,this,&TrackerTblCap::doDisplay,&TrackerTblCap::getDisplay));

	Cosmos::CapDriverAnyCallback<TrackerTblCap,TrackerTblCap::Factory> *dCb;
	add(dCb = new Cosmos::CapDriverAnyCallback<TrackerTblCap,TrackerTblCap::Factory>(tData,this));
	dCb->addS(0,&TrackerTblCap::getData);
	dCb->addArea(0,&TrackerTblCap::getData);
}

TrackerTblCap::Factory::~Factory()
{
}

const Cosmos::CapImpl::DriverDesc &TrackerTblCap::Factory::getDescription() const
{
	return _btTblDescription;
}

TrackerTblCap *TrackerTblCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	TrackerTblCap *dvr = static_cast<TrackerTblCap*>(cxt.getDriver(this));
	if (!dvr) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackerTblCap::CapFactory Driver not defined",
					 "Driver must be accessed from BusyTracker parent object.");
	return dvr;
}

const Cosmos::CapRoute::Node *TrackerTblCap::Factory::stuff(Cosmos::CapContext &cxt, const Cosmos::BusyTracker::DataTable &dtbl, bool isAct)
{
	TrackerTblCap *dvr = static_cast<TrackerTblCap*>(cxt.getDriver(_tTblFac));
	if (!dvr) cxt.setDriver(_tTblFac, dvr = new TrackerTblCap(dtbl, isAct));
	else dvr->update(dtbl, isAct);

	return _tTblFac->getRouteNode(_btTblCapPath, cxt);
}

void TrackerTblCap::Factory::doInit(Cosmos::CapContext&)
{
}

void TrackerTblCap::Factory::doReset(Cosmos::CapContext&)
{
}
			
//--------------------------------------------------------------------------------------------
TrackerTblCap::TrackerTblCap(const Cosmos::BusyTracker::DataTable &dtbl, bool isAct):
	CapDriver(*_tTblFac), _dataTbl(&dtbl), _actData(isAct), _index(0)
{
}

TrackerTblCap::~TrackerTblCap()
{
}

void TrackerTblCap::update(const Cosmos::BusyTracker::DataTable &dtbl, bool isAct)
{
	_dataTbl = &dtbl;
	_actData = isAct;
}

void TrackerTblCap::getNumItems(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _dataTbl->size();
}

void TrackerTblCap::setIndex(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	_index = val;
}

void TrackerTblCap::getIndex(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _index;
}

void TrackerTblCap::getData(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
    unsigned int i(_index);
	if ((_index >= 0) && (i < _dataTbl->size()))
		val = _dataDisplay((*_dataTbl)[i]);
	else
		val.clear();
}

const Cosmos::CapRoute::Node *TrackerTblCap::getData(const Cosmos::Token&, Cosmos::CapContext &val, Cosmos::CapContext&)
{
    unsigned int i(_index);
	if ((_index >= 0) && (i < _dataTbl->size()))
		return _tDataFac->stuff(val, (*_dataTbl)[i]);

	std::stringstream detail;
	detail<<"Index="<<_index<<", valid=0.."<<_dataTbl->size();
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "Cap::BusyTrackerTblCap::GetData Element not selected", detail.str());
}

void TrackerTblCap::_doDisplay(std::ostream &sstr)
{
	sstr<<" "<<_dataTbl->size()<<" "<<(_actData?"Active":"Completed")<<" tasks"<<std::endl;
	for(unsigned int i(0); i < _dataTbl->size(); ++i)
		sstr<<"  "<<_dataDisplay((*_dataTbl)[i])<<std::endl;
}

void TrackerTblCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	std::stringstream sstr;
	_doDisplay(sstr);
	val = sstr.str();
}

void TrackerTblCap::doDisplay(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	_doDisplay(std::cout);
	std::cout<<std::endl;
}
			
//--------------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------
TrackerDataCap::Factory::Factory():
	CapFactory(_btDataCapPath.str())
{
	if (!_tDataFac) _tDataFac = this;
	else
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackerDataCap::CapFactory only supports single existence.",
					 "Multiple existence requested.");

 	add(new Cosmos::CapDriverSCallback<TrackerDataCap,TrackerDataCap::Factory>(tName   ,this,0,&TrackerDataCap::getName));
 	add(new Cosmos::CapDriverDCallback<TrackerDataCap,TrackerDataCap::Factory>(tExcTime,this,0,&TrackerDataCap::getExecTime));
 	add(new Cosmos::CapDriverDCallback<TrackerDataCap,TrackerDataCap::Factory>(tExpDur ,this,0,&TrackerDataCap::getExpDur));
 	add(new Cosmos::CapDriverICallback<TrackerDataCap,TrackerDataCap::Factory>(tNumStps,this,0,&TrackerDataCap::getNumSteps));
 	add(new Cosmos::CapDriverLLCallback<TrackerDataCap,TrackerDataCap::Factory>(tThrdId ,this,0,&TrackerDataCap::getThreadId));
 	add(new Cosmos::CapDriverSCallback<TrackerDataCap,TrackerDataCap::Factory>(tStpName,this,0,&TrackerDataCap::getStepName));
 	add(new Cosmos::CapDriverICallback<TrackerDataCap,TrackerDataCap::Factory>(tCurStep,this,0,&TrackerDataCap::getCurrStep));
 	add(new Cosmos::CapDriverICallback<TrackerDataCap,TrackerDataCap::Factory>(tActCnt ,this,0,&TrackerDataCap::getActCount));
 	add(new Cosmos::CapDriverSCallback<TrackerDataCap,TrackerDataCap::Factory>(tDisplay,this,&TrackerDataCap::doDisplay,&TrackerDataCap::getDisplay));
}

TrackerDataCap::Factory::~Factory()
{
}

const Cosmos::CapImpl::DriverDesc &TrackerDataCap::Factory::getDescription() const
{
	return _btDataDescription;
}

TrackerDataCap *TrackerDataCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*)
{
	TrackerDataCap *dvr = static_cast<TrackerDataCap*>(cxt.getDriver(this));
	if (!dvr) 
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "Cap::BusyTrackerDataCap::CapFactory Driver not defined",
					 "Driver must be accessed from BusyTracker parent object.");
	return dvr;
}

const Cosmos::CapRoute::Node *TrackerDataCap::Factory::stuff(Cosmos::CapContext &cxt, const Cosmos::BusyTracker::Data &data)
{
	TrackerDataCap *dvr = static_cast<TrackerDataCap*>(cxt.getDriver(_tDataFac));
	if (!dvr) cxt.setDriver(_tDataFac, dvr = new TrackerDataCap(data));
	else dvr->update(data);

	return _tDataFac->getRouteNode(_btDataCapPath, cxt);
}

void TrackerDataCap::Factory::doInit(Cosmos::CapContext&)
{
}

void TrackerDataCap::Factory::doReset(Cosmos::CapContext&)
{
}

//--------------------------------------------------------------------------------------------
TrackerDataCap::TrackerDataCap(const Cosmos::BusyTracker::Data &dat):
	CapDriver(*_tDataFac), _data(&dat)
{
}

TrackerDataCap::~TrackerDataCap()
{
}

void TrackerDataCap::update(const Cosmos::BusyTracker::Data &dat)
{
	_data = &dat;
}

void TrackerDataCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _data->_trackerName.cString();
}

void TrackerDataCap::getExecTime(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _data->_execTime.time();
}

void TrackerDataCap::getExpDur(const Cosmos::Token&, double &val, Cosmos::CapContext&)
{
	val = _data->_expectedDur;
}

void TrackerDataCap::getNumSteps(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _data->_numSteps;
}

void TrackerDataCap::getThreadId(const Cosmos::Token&, Cosmos::long64 &val, Cosmos::CapContext&)
{
	val = _data->_threadId;
}

void TrackerDataCap::getStepName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _data->_stepName.cString();
}

void TrackerDataCap::getCurrStep(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _data->_currStep;
}

void TrackerDataCap::getActCount(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	val = _data->_actCount;
}

void TrackerDataCap::getDisplay(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	val = _dataDisplay(*_data);
}

void TrackerDataCap::doDisplay(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool)
{
	std::cout<<_dataDisplay(*_data)<<std::endl;
}

//--------------------------------------------------------------------------------------------
