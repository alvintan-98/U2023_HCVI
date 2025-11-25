/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/process/ProcessInfo.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/AsyncFifo.h"
#include "cosmlib/thread_support/BasicThread.h"
#include "BusyTrackCap.h"
#include <iostream>

using namespace LTXC;
using Cosmos::BusyTracker;

namespace {
	bool doDump(false);

	class BusyList {
		// Everything that can be running in a thread needs to check this before
		//  touching any data, as memory could be deleted.  This happens when a 
		//  thread gets stuck in limbo and will not get priority to run when the
		//  process is exiting.  When the thread does run all memory is deleted.
		Cosmos::Mutex _procMu;
		std::vector<BusyTracker*> _fifoList;

		// Fifo used for a simple round-robin completion list.
		//  Mainly intended for debug query support.
		Cosmos::AsyncFifo<256, BusyTracker::Data> _completedTasks;
		int _misCount;

	public:
		BusyList(): _procMu(__FILE__), _misCount(0) {
		}
		~BusyList() {
		}
	   
		void shutdown() {
			if (!doDump) return;

			std::cout<<"BusyTracker::shutdown: ";
			Cosmos::Mutex::Lock plock(_procMu);
			if (_misCount > 0) std::cout<<"** misCount="<<_misCount<<",";

			BusyTracker::Data data;
			BusyTracker::DataTable actTasks;
			for(unsigned int i(0); i<_fifoList.size(); ++i) 
				if (_fifoList[i]) {
					_fifoList[i]->extractData(data);
					actTasks.push_back(data);
				}
			if (!actTasks.empty())
				std::cout<<"** active="<<actTasks.size()<<",";

			typedef std::map<unsigned int, BusyTracker::DataTable> ThreadTasks;
			int numComp(0);
			ThreadTasks cmpTasks;
			while(_completedTasks.pop(&data)) {
				cmpTasks[data._threadId].push_back(data);
				numComp++;
			}
			std::cout<<" completed="<<numComp
					 <<", #threads="<<cmpTasks.size()
					 <<std::endl;

			for(unsigned int i(0); i<actTasks.size(); ++i) {
				const BusyTracker::Data &data(actTasks[i]);
				std::cout<<" ***Active:"<<data._trackerName
						 <<", time="<<Cosmos::SecondsValue(data._execTime.time())
						 <<", limit="<<Cosmos::SecondsValue(data._expectedDur)
						 <<", numSteps="<<data._numSteps
						 <<", threadId=0x"<<std::hex<<data._threadId<<std::dec
						 <<std::endl;
			}
			for(ThreadTasks::const_iterator itr(cmpTasks.begin()), etr(cmpTasks.end()); itr != etr; ++itr)
				for(unsigned int i(0); i<itr->second.size(); ++i) {
					const BusyTracker::Data &data(itr->second[i]);
					std::cout<<" Completed:"<<data._trackerName
							 <<", time="<<Cosmos::SecondsValue(data._execTime.time())
							 <<", limit="<<Cosmos::SecondsValue(data._expectedDur)
							 <<", numSteps="<<data._numSteps
							 <<", threadId=0x"<<std::hex<<data._threadId<<std::dec
							 <<std::endl;
				}
		}

		void allocTrack(BusyTracker &track) {
			Cosmos::Mutex::Lock plock(_procMu);
			int used(-1), last(-1);
			for(unsigned int i(0); i<_fifoList.size(); ++i) 
				if (_fifoList[i] != 0) {
					last = i;
					if (used < 0) used = i;
				}
			if (used > 31) //Shift used cells down to keep size down.
				for(int i(0), j(last); used <= j; ++used) 
					if (_fifoList[used] != 0) {
						_fifoList[i] = _fifoList[used];
						_fifoList[used] = 0;
						last = i++; // Last tracks new indexing.
					}
			if (++last < (int)_fifoList.size()) 
				_fifoList[last] = &track; // To last position.
			else
				_fifoList.push_back(&track); // Add to end of table.
			plock.unlock();

			if (used < 0) // Going busy from a non-busy state, report activity.
				Cosmos::CapConnect::BusyTrackerCap::Factory::reportToSessionLeader(true);
		}

		void releaseTrack(BusyTracker &track) {
			Cosmos::CpuTickTime stopTime;
			Cosmos::Mutex::Lock plock(_procMu);
			bool cleared(false), isempty(true);
			for(unsigned int i(0); i<_fifoList.size(); ++i) 
				if (_fifoList[i] == &track) { // found our cell, clear it.
					_fifoList[i] = 0;
					BusyTracker::Data data;
					track.extractData(data);
					stopTime -= data._execTime;
					data._execTime = stopTime;	// Set to total Execution time.
					data._expectedDur = 0;	    //  Zero-out expected duration.
					data._currStep    = 0;	    //  Zero-out current step also.
					_completedTasks.push(data); // Capture in completion list.
					if (!isempty) return; // Return here if not empty.
					cleared = true;
				}
				else if (_fifoList[i] != 0) { 
					if (cleared) return; // Return here if already cleared.
					isempty = false; // Mark we are not empty.
				}

			if (!cleared)
				++_misCount; // Missed our value, how?? *should not happen*
			plock.unlock();

			if (cleared && isempty) // Going non-busy from a busy state, report activity.
				Cosmos::CapConnect::BusyTrackerCap::Factory::reportToSessionLeader(false);
		}

		bool getSummary(std::string &val) {
			unsigned int numActive(0);
			double maxRemainder(0);
			BusyTracker *btrack(0);
			BusyTracker::Data first;
			BusyTracker::Data data;
			Cosmos::Mutex::Lock plock(_procMu);
			for(unsigned int i(0); i<_fifoList.size(); ++i) 
				if ((btrack = _fifoList[i]) != 0) { // found active cell.
					++numActive;
					btrack->extractData(data);
					if (first._trackerName.empty()) first = data;
					if (data._expectedDur > 1e-9) {
						double elapsedTime(Cosmos::CpuTickTime().time(data._execTime));
						double remTime(data._expectedDur - elapsedTime);
						if (remTime > maxRemainder) maxRemainder = remTime;
					}
				}
			plock.unlock();

			std::stringstream detail;
			if (maxRemainder > 1.0) 
				detail<<"Estimate="<<(int)(maxRemainder)<<"s ";
			if (!data._stepName.empty() && (data._stepName != first._stepName))
				detail<<data._stepName<<" : ";
			
			detail<<first._trackerName.cString();
			if (first._numSteps >0)
				detail<<" Step"<<first._currStep<<"/"<<first._numSteps;
			if (!first._stepName.empty()) 
				detail<<" = "<<first._stepName;

			if (!data._trackerName.empty() && (data._trackerName != first._trackerName))
				detail<<", "<<data._trackerName.cString();

			val = detail.str();
			return numActive != 0;
		}

		int getActivity(BusyTracker::Data &summary,
						BusyTracker::Data &maxElpTask,
						BusyTracker::Data &maxRemTask,
						BusyTracker::Data &maxOverTask,
						BusyTracker::DataTable *detail,
						BusyTracker::DataTable *completed) {

			Cosmos::CpuTickTime currentTime;
			unsigned int numActive(0), totalSteps(0), currStep(0), currCount(0);
			double minElapsed(0), maxElapsed(0), maxRemainder(0), maxOverage(0);
			BusyTracker::Data minElpTask;

			if (detail != 0) detail->clear();
			BusyTracker *btrack(0);
			BusyTracker::Data data;
			Cosmos::Mutex::Lock plock(_procMu);	
			for(unsigned int i(0); i<_fifoList.size(); ++i) 
				if ((btrack = _fifoList[i]) != 0) { // found active cell.
					++numActive;
					btrack->extractData(data);
					Cosmos::CpuTickTime elapsedTick(currentTime);
					elapsedTick -= data._execTime;
					data._execTime = elapsedTick;

					int num(data._numSteps);
					if (!num) num = 1;
					totalSteps  += num;
					currStep    += data._currStep;
					currCount   += data._actCount;
					if (detail != 0) detail->push_back(data);

					double elapsedTime(elapsedTick.time());
					if (elapsedTime > maxElapsed) {
						maxElapsed = elapsedTime;
						maxElpTask = data;
					}
					if (-elapsedTime < minElapsed) {
						minElapsed = -elapsedTime;
						minElpTask = data;
					}
					double expTime(data._expectedDur);
					if (expTime > 1e-9) {
						double remTime(expTime - elapsedTime);
						if (remTime > maxRemainder) {
							maxRemainder = remTime;
							maxRemTask   = data;
						}
						else if (remTime < maxOverage) {
							maxOverage  = remTime;
							maxOverTask = data;
						}
					}
				}
			if (completed != 0) 
				_completedTasks.pop(*completed, _completedTasks.size());
			
			summary._execTime    = maxElpTask._execTime;
			summary._trackerName = Cosmos::PooledString(Cosmos::ProcessInfo::getProcessName().c_str());
			summary._expectedDur = maxElapsed + maxRemainder;
			summary._numSteps    = totalSteps;
			summary._stepName    = minElpTask._trackerName; // Last busy task is summary step name.
			summary._actCount    = currCount;
			summary._threadId    = 0;
			if (numActive > 0)
				summary._currStep = currStep;
			else
				summary._currStep = totalSteps;

			return numActive;
		}

	private: // Disallow copies of any kind.
		BusyList(const BusyList&);
		BusyList &operator=(const BusyList&);
	};
	BusyList _busyList;
}

//-----------------------------------------------------------------------------
BusyTracker::BusyTracker(const PooledString &name, int num, double dur):
	_data(name, num, dur)
{
	_busyList.allocTrack(*this);
}

BusyTracker::~BusyTracker()
{
	_busyList.releaseTrack(*this);
}

void BusyTracker::reportProgress(int step, const PooledString &name,
								 int actCnt, double durAdjust)
{
	Mutex::Lock dlock(_dMu);	
	_data._stepName = name;
	_data._currStep = step;
	_data._actCount = actCnt;
	if (durAdjust > 0.1) {
		CpuTickTime currentTime;
		double curVal(currentTime.time(_data._execTime));
		_data._expectedDur = curVal + durAdjust;
	}
}

void BusyTracker::extractData(Data &cpy)
{
	Mutex::Lock dlock(_dMu);
	cpy = _data;
}

//-----------------------------------------------------------------------------
int BusyTracker::getBusyActivity(BusyTracker::Data &summary, 
								 BusyTracker::Data *maxElpTask,
								 BusyTracker::Data *maxRemTask,
								 BusyTracker::Data *maxOverTask,
								 BusyTracker::DataTable *detail,
								 BusyTracker::DataTable *completed)
{
	Data lclElpD, lclRemD, lclMaxO;
	if (!maxElpTask)  maxElpTask  = &lclElpD;
	if (!maxRemTask)  maxRemTask  = &lclRemD;
	if (!maxOverTask) maxOverTask = &lclMaxO;

	return _busyList.getActivity(summary, *maxElpTask, *maxRemTask, *maxOverTask, detail, completed);
}

bool BusyTracker::getBusySummary(std::string &val)
{
	bool bstat(_busyList.getSummary(val));
	return bstat;
}

void BusyTracker::shutdown()
{
	_busyList.shutdown();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
BusyTracker::Data::Data():
	_execTime(0), _expectedDur(0), 
	_numSteps(0), _threadId(0),
	_currStep(0), _actCount(0)
{
}

BusyTracker::Data::Data(const PooledString &n, int s, double t):
	_trackerName(n), _expectedDur(t), _numSteps(s), 
	_threadId(BasicThread::getCurrentThreadId()),
	_currStep(0), _actCount(0)
{
}

BusyTracker::Data::Data(const Data &rhs):
	_execTime(rhs._execTime),
	_trackerName(rhs._trackerName),
	_expectedDur(rhs._expectedDur),
	_numSteps(rhs._numSteps), 
	_threadId(rhs._threadId),
	_stepName(rhs._stepName),
	_currStep(rhs._currStep),
	_actCount(rhs._actCount)
{
}

BusyTracker::Data &BusyTracker::Data::operator=(const BusyTracker::Data &rhs)
{
	if (&rhs != this) {
		_execTime    = rhs._execTime;
		_trackerName = rhs._trackerName;
		_expectedDur = rhs._expectedDur;
		_numSteps    = rhs._numSteps;
		_threadId    = rhs._threadId;
		_stepName    = rhs._stepName;
		_currStep    = rhs._currStep;
		_actCount    = rhs._actCount;
	}
	return *this;
}

BusyTracker::Data::~Data()
{
}

//-----------------------------------------------------------------------------
