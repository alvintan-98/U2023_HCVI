/*************************************************************************\    
* (c) Copyright 2002-2009 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/exception/Abort.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/thread_support/Mutex.h"
#include <iostream>
#include <iomanip>
#include <typeinfo>

using namespace LTXC;
using Cosmos::MicroSecDelay;

// System performance frequency (ticks per second) Default to a 10ns value.
namespace {
	//----------------------------------------------------	
	enum {
		GrowItemsModSize     = 64,  // Growth chunk size.
		GrowItemsShrinkCheck = 512, // Compaction size check.
		ItemsNoCheckBoundary = 32   // No check on most recent items when compacting.
	};
	//----------------------------------------------------

	void convertToTSpec(unsigned int dly, struct timespec *tSpec) {
		tSpec->tv_sec   = dly / 1000000; // Get secs part.
		tSpec->tv_nsec  = dly % 1000000; // Get us part.
		tSpec->tv_nsec /= 10000; // Truncate to 10ms value so not rounded up.
		tSpec->tv_nsec *= 10000000; // Convert back to a ns value.
	}
    typedef unsigned long long HwVal;

	class RootMSD : public MicroSecDelay::DelayDriver {

        Cosmos::Mutex _myMutex;
        MicroSecDelay::DelayDriver *_dlyDriver;
        double _microSecPerCount;
        unsigned int _usRounder;

        RootMSD() {
            registerDelayDriver(0);
            _microSecPerCount = 1000000.0 / Cosmos::CpuTickTime::getTickRate();
            _usRounder = (unsigned int)(1.0/_microSecPerCount);
            if (_usRounder <= 100) _usRounder = 0;
            else _usRounder -=100;
        }

        ~RootMSD() {
        }

		void doDelay(unsigned int dly) {
            // The following resolves to nanosleep for delays more than 10ms
            if (dly < 10000) sched_yield();
            else {
                struct timespec dlyTime;
                convertToTSpec(dly, &dlyTime);
                nanosleep(&dlyTime, 0);
            } 
        }

    public:
        static RootMSD &get() {
            static RootMSD *self(new RootMSD); // Compiler assures one-time thread safe initialization
            return *self;
        }

        HwVal usToCount(unsigned int udly) {
            return (HwVal)(((double)udly)/_microSecPerCount);
        }

        unsigned int getusDiff(HwVal end, HwVal curr) {
            HwVal diff(end - curr);
            if (diff > end) // end has wrapped past the current value.
                diff = ~curr + end;
            diff += _usRounder; // add truncation adjust to assure 0 is only return if equal.
            return (unsigned int)((double)(diff) * _microSecPerCount);
        }


        void registerDelayDriver(MicroSecDelay::DelayDriver *drv) {
            Cosmos::Mutex::Lock myLock(_myMutex);
            if (drv) _dlyDriver = drv;
            else     _dlyDriver = this;
        }
        MicroSecDelay::DelayDriver &getDelayDriver() { 
            Cosmos::Mutex::Lock myLock(_myMutex);
            return *_dlyDriver;
        }

        RootMSD(const RootMSD&) = delete; // No copies
        RootMSD &operator=(const RootMSD&) = delete; // No assignment
    };

	HwVal getCurrent() {
		return Cosmos::CpuTickTime::readCpuClockCount();
	}

	//******************************************************************
	// Handle possible wrap condition since clock will wrap after 
	//  about 100days if not rebooted.  In linux this is quite possible.
	bool greater(HwVal lhs, HwVal rhs) {
		if (lhs & 0x8000000000000000LL) {
			if (rhs & 0x8000000000000000LL)
				return lhs > rhs; // Standard compare near end of range.

			return false;	   // Rhs has wrapped, Lhs > Rhs == FALSE.
		}
		if (rhs & 0x8000000000000000LL)
			return true;	// Lhs has wrapped, Lhs > Rhs == TRUE.

		return lhs > rhs; // Standard compare.
	}
	//******************************************************************
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void MicroSecDelay::initialize() // Noop, moved init to autoinit RootMSD object.
{ 
}

//-----------------------------------------------------------------------------
/*!
 * Static method to register the DelayDriver to use.
 */
//-----------------------------------------------------------------------------
void MicroSecDelay::registerDelayDriver(DelayDriver  *drv)
{ 
    RootMSD::get().registerDelayDriver(drv);
}

//-----------------------------------------------------------------------------
/*!
 * Static method for a fixed wait as called.
 */
//-----------------------------------------------------------------------------
void MicroSecDelay::wait(unsigned int usdly) 
{ 
	MicroSecDelay(usdly).wait();
}

void MicroSecDelay::wait(DelayItemPtr item)
{
	MicroSecDelay(item).wait();
}

//-----------------------------------------------------------------------------
// Internal private methods.
inline bool MicroSecDelay::itemNeeded(DelayItemPtr item) 
{
	if (!item.valid()) return false;
	for(int i(_dlyList.size()); --i >= 0; )
		if ((_dlyList[i] != 0) && _dlyList[i]->merge(item))
			return false;
	return true;
}

inline void MicroSecDelay::doDelay(unsigned int dly) 
{
								// Only call driver if more than 20us delay exists.
	if (dly > 20) RootMSD::get().getDelayDriver().doDelay(dly);
	else {
		sched_yield();
	}
}

void MicroSecDelay::checkForExpand(unsigned int grow) 
{
	unsigned int need(_dlyList.size() + grow);
	if (need <= _dlyList.capacity()) return;

	if (_dlyList.size() > GrowItemsShrinkCheck) {  // Arbitrary size check for compaction on merging.
		unsigned int i(0), nitms(_dlyList.size()); 
		unsigned int maxNoCheck(nitms<ItemsNoCheckBoundary ? 0 : 
								nitms-ItemsNoCheckBoundary);
		unsigned int j(nitms);
		for(; (j == nitms) && (i < maxNoCheck); ++i) // Find first open compaction point.
			if (!_dlyList[i] || _dlyList[i]->isDone(*this,false)) 
				j = i;
		
		if (j < nitms) {
			for(; i < nitms; ++i)
				if (_dlyList[i] && 
					((i > maxNoCheck) || !_dlyList[i]->isDone(*this,false)))
					_dlyList.insert(++j,_dlyList[i]);
			
			while(_dlyList.size() > j) 
				_dlyList.pop_back(); // Trim off compacted entries.
			
			need = _dlyList.size() +grow;
		}
	}
	if (need > _dlyList.capacity()) // Reserve in chunks.
		_dlyList.reserve((((need *2) + (GrowItemsModSize-1)) / GrowItemsModSize) *GrowItemsModSize); 
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
/*!
 * Default Constructor
 */
//-----------------------------------------------------------------------------
MicroSecDelay::MicroSecDelay():	_end(0)
{
}

//-----------------------------------------------------------------------------
/*!
 * Destructor
 */
//-----------------------------------------------------------------------------
MicroSecDelay::~MicroSecDelay()
{
}

//-----------------------------------------------------------------------------
/*!
 * Copy constructor
 * The delay for the new instance is set to the remaining delay of the argument.
 *
 * @param rhs the existing delay to be copied
 */
//-----------------------------------------------------------------------------
MicroSecDelay::MicroSecDelay(const MicroSecDelay &rhs)
	: _end(rhs._end)
{
	if (!rhs._dlyList.empty()) {
		checkForExpand(rhs._dlyList.size());
		unsigned int maxNoCheck(rhs._dlyList.size()<ItemsNoCheckBoundary ? 0 : 
								rhs._dlyList.size()-ItemsNoCheckBoundary);
		for(unsigned int i(0), nitms(rhs._dlyList.size()); i < nitms; ++i) 
			if (rhs._dlyList[i] && // Only add in valid entries.
				((i > maxNoCheck) || !rhs._dlyList[i]->isDone(*this,false)))
				_dlyList.push_back(rhs._dlyList[i]);
	}
}

//-----------------------------------------------------------------------------
/*!
 * Constructor - Init from int delay.
 */
//-----------------------------------------------------------------------------
MicroSecDelay::MicroSecDelay(unsigned int useconds)
	: _end(getCurrent()+RootMSD::get().usToCount(useconds))
{
}

//-----------------------------------------------------------------------------
/*!
 * Constructor - Init with DelayItem.
 */
//-----------------------------------------------------------------------------
MicroSecDelay::MicroSecDelay(DelayItemPtr item)
	: _end(0)
{
	if (item.valid())
		_dlyList.push_back(item);
}

//-----------------------------------------------------------------------------
/*!
 * Copy assignment operator
 * The delay is reset to become the remaining delay of the argument.
 *
 * @param rhs the new delay to set
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator=(const MicroSecDelay &rhs)
{
	if (this != &rhs) {
		while(!_dlyList.empty())
			_dlyList.pop_back(); // De-reference existing items, without table deletion.

		_end = rhs._end;

		if (!rhs._dlyList.empty()) { // Now reference new items.
			checkForExpand(rhs._dlyList.size());
			unsigned int maxNoCheck(rhs._dlyList.size()<ItemsNoCheckBoundary ? 0 : 
									rhs._dlyList.size()-ItemsNoCheckBoundary);
			for(unsigned int i(0), nitms(rhs._dlyList.size()); i < nitms; ++i) 
				if (rhs._dlyList[i] && // Only add in valid entries.
					((i > maxNoCheck) || !rhs._dlyList[i]->isDone(*this,false)))
					_dlyList.push_back(rhs._dlyList[i]);
		}
	}
	return *this;
}

//-----------------------------------------------------------------------------
/*!
 * Assignment operator
 * The delay is reset to become the delay of the argument.
 *
 * @param rhs the new delay to set
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator=(unsigned int udly)
{
	clear();
	_end = getCurrent()+RootMSD::get().usToCount(udly);
	return *this;
}

//-----------------------------------------------------------------------------
/*!
 * Assignment operator
 * The delay is reset to become the DelayItem.
 *
 * @param DelayItem to set
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator=(DelayItemPtr item)
{
	clear();
	if (item.valid())
		_dlyList.push_back(item);
	return *this;
}

//-----------------------------------------------------------------------------
/*!
 * Or-assignment operator
 * The delay is set to the max to the two.
 *
 * @param rhs the delay to be or'ed
 *
 * @return reference to delay of the max of the two
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator|=(const MicroSecDelay &rhs)
{
	if (this != &rhs) {
		if (greater(rhs._end, _end)) _end = rhs._end;

		if (!rhs._dlyList.empty()) { // Copy rhs list to ours.
			checkForExpand(rhs._dlyList.size());

			unsigned int maxNoCheck(rhs._dlyList.size()<ItemsNoCheckBoundary ? 0 : 
									rhs._dlyList.size()-ItemsNoCheckBoundary);
			if (_dlyList.empty()) { // Copy rhs list to ours.
				for(unsigned int i(0), nitms(rhs._dlyList.size()); i < nitms; ++i) 
					if (rhs._dlyList[i] && // Only add in valid entries.
						((i > maxNoCheck) || !rhs._dlyList[i]->isDone(*this,false)))
						_dlyList.push_back(rhs._dlyList[i]);
			}
			else // add rhs items to our list, checking for merge.
				for(unsigned int i(0), nitms(rhs._dlyList.size()); i < nitms; ++i) 
					if (rhs._dlyList[i] &&
						((i > maxNoCheck) || !rhs._dlyList[i]->isDone(*this,false)) &&
						itemNeeded(rhs._dlyList[i]))
						_dlyList.push_back(rhs._dlyList[i]);
		}
	}
	return *this;
}


//-----------------------------------------------------------------------------
/*!
 * Or-assignment operator
 * The delay is set to the max to the two.
 *
 * @param useconds the delay in useconds to be or'ed
 *
 * @return reference to delay of the max of the two
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator|=(unsigned int usdly)
{
	RawTimeVal count = getCurrent() + RootMSD::get().usToCount(usdly);
	if (greater(count, _end)) _end = count;
	return *this;
}

//-----------------------------------------------------------------------------
/*!
 * Or-assignment operator
 * Add the DelayItem to our list.
 *
 * @param DelayItem
 *
 * @return reference
 */
//-----------------------------------------------------------------------------
MicroSecDelay &MicroSecDelay::operator|=(DelayItemPtr item)
{
	if (!item.valid()) return *this;
	
	checkForExpand(1);
	if (itemNeeded(item)) // Item needed check includes a merge attempt.
		_dlyList.push_back(item);

	return *this;
}

//-----------------------------------------------------------------------------
/*!
 * The delay is reset to 0.
 */
//-----------------------------------------------------------------------------
void MicroSecDelay::clear()
{
	_end = 0;
	while (!_dlyList.empty()) 
		_dlyList.pop_back(); // De-reference existing items, without table deletion
}

//-----------------------------------------------------------------------------
/*!
 * Check to see if the delay expired yet.
 * This method checks to see if the delay (specified in the constructor) has
 * has expired yet or not.
 *
 * @return true if the delay has expired.
 */
//-----------------------------------------------------------------------------
bool MicroSecDelay::isDone()
{
	if (_dlyList.empty() && ((_end == 0) || (greater(getCurrent(), _end)))) return true;

	COSMOS_ABORT_CHECK("MicroSecDelay::isDone","");

	doDelay(0); // yield here to avoid CPU intensive waiting

	while(!_dlyList.empty())
		if (_dlyList.back() && !_dlyList.back()->isDone(*this,false)) return false;
		else _dlyList.pop_back();

	return greater(getCurrent(), _end);
}

//-----------------------------------------------------------------------------
/*!
 * Wait suppends processing until the delay has completed.
 */
//-----------------------------------------------------------------------------
void MicroSecDelay::wait()
{
	bool itemDly(true);
	unsigned int delay = 0;
	while ((delay > 0) || itemDly) {

		COSMOS_ABORT_CHECK("MicroSecDelay::wait","");

		// Limit thread suspension to 20ms to allow checking for aborts.
		if (delay > 20000) delay = 20000;
		doDelay(delay); // yield here to avoid CPU intensive waiting and to assure at-least 1 yield is performed.

		// Check and eliminate trailing items, 
		while(!_dlyList.empty())
			if (!_dlyList.back() || _dlyList.back()->isDone(*this, true)) 
				_dlyList.pop_back(); // Done with trailing entry, remove it.
			else break;

		if (_dlyList.empty()) itemDly = false; // See if item delay is done.
		else {
			// No, Check the intermediate items.
			//  This is all done within 1 doDelay cycle to optimize the handling.
			for(int i(_dlyList.size()-1); --i >= 0; )
				if (_dlyList[i] && _dlyList[i]->isDone(*this, true))
					_dlyList.update(i,0); // Remove reference to item, will be popped on following iterations.
		}

		// calculate the remain duration in micro-second
		RawTimeVal current = getCurrent();
		delay = (greater(current, _end) ? 0 : RootMSD::get().getusDiff(_end, current));
	}
}


//-----------------------------------------------------------------------------
/*!
 * Global Or operator of int and MicroSecDelay
 *
 * @param lhs delay in useconds
 * @param rhs delay
 *
 * @return delay of the max of the two
 */
//-----------------------------------------------------------------------------
const MicroSecDelay Cosmos::operator|(unsigned int lhs, const MicroSecDelay &rhs)
{
	return (MicroSecDelay(rhs) |= lhs);
}


//-----------------------------------------------------------------------------
/*!
 * Return remaining delay
 *
 * @return remaining delay
 */
//-----------------------------------------------------------------------------
unsigned int MicroSecDelay::remaining() const
{
	if (_dlyList.empty() && (_end == 0)) return 0;

	// find the current counter
	RawTimeVal current = getCurrent();

	// no delay left, return dlyList size as remaining so non-zero value is 
	//  returned when there are only DelayItems remaining.
	if (greater(current, _end)) return _dlyList.size();

	// return delay in usec
	return RootMSD::get().getusDiff(_end, current);
}

//-----------------------------------------------------------------------------
/*!
 * Extract the remaining delay in a timeval structure, common to both windows & linux.
 *
 * @param timeval struct to fill in.
 */
//-----------------------------------------------------------------------------
bool MicroSecDelay::extract(struct timeval *tval) const
{
	if (!tval) return false;

	unsigned int dly(remaining());
	tval->tv_sec  = dly / 1000000; // Get secs part.
	tval->tv_usec = dly % 1000000; // Get us part.
	return !dly;
}

//-----------------------------------------
namespace {
    bool displayItem(std::ostream &ost, MicroSecDelay::DelayItem *itm, int idx, bool dowait, MicroSecDelay &par) {
        if (!itm) return false;
        Cosmos::CpuTickTime stag;
        MicroSecDelay acm;
        bool isDone(itm->isDone(acm, dowait));
        Cosmos::CpuTickTime tag1;
        int numWait(1);
        if (dowait && !isDone) {
            while (!itm->isDone(acm, dowait)) numWait++;
            isDone = itm->isDone(acm, dowait);
        }
        Cosmos::CpuTickTime etag;
        par |= acm;
        ost<<"\n DelayItem["<<idx<<"]:"<<typeid(*itm).name();
        if (dowait) {
            if (numWait > 1) ost<<", numWaits="<<numWait;
            ost<<", wait="<<Cosmos::SecondsValue(etag.time(stag));
        }
        ost<<", isDone="<<isDone
           <<", remaining="<<acm.remaining();
        return true;
    }
}
//-----------------------------------------------------------------------------
/*!
 * Extract the remaining delay in a timeval structure, common to both windows & linux.
 *
 * @param std::ostream to print to,
 * @param doWait if true waits for DelayItem delay and displays time.

 */
//-----------------------------------------------------------------------------
void MicroSecDelay::displayState(std::ostream &ost, MicroSecDelay &rhs, bool doWait, bool desend)
{
    Cosmos::CpuTickTime stag;
    RawTimeVal sEnd(rhs._end); // Capture starting end value and current time.
	RawTimeVal sCur(getCurrent());
    int numItems(rhs._dlyList.size());
    RootMSD &rMsd(RootMSD::get());
    unsigned usDly(greater(sCur, sEnd) ? 0 : rMsd.getusDiff(sEnd, sCur));
    unsigned newDly(0); 
    std::stringstream itmstr;
    int numActive(0);
    Cosmos::CpuTickTime tag1;
    if (desend) {
        for(int i(numItems); --i >= 0; ) 
            if (displayItem(itmstr, rhs._dlyList[i], i, doWait, rhs)) ++numActive;
    }
    else {
        for(int i(0); i < numItems; ++i) 
            if (displayItem(itmstr, rhs._dlyList[i], i, doWait, rhs)) ++numActive;
    }
    Cosmos::CpuTickTime tag2;
    if (sEnd != rhs._end) { // get new delay
        RawTimeVal c2(getCurrent());
        newDly = (greater(c2, rhs._end) ? 0 : rMsd.getusDiff(rhs._end, c2));
    }
    if (doWait) rhs.wait();
    Cosmos::CpuTickTime etag;
    ost<<"Cosmos::MicroSecDelay:"<<&rhs<<", #dlyItems="<<numItems<<", active="<<numActive;
    if (!newDly) ost<<", usDelay="<<Cosmos::SecondsValue(usDly*1e-6);
    else ost<<" initial usDelay="<<Cosmos::SecondsValue(usDly*1e-6)
            <<", ending="<<Cosmos::SecondsValue(newDly*1e-6);
    if (doWait) 
        ost<<", WaitDly:"<<Cosmos::SecondsValue(etag.time(stag))
           <<" = "<<Cosmos::SecondsValue(tag1.time(stag))
           <<" + "<<Cosmos::SecondsValue(tag2.time(tag1))
           <<" + "<<Cosmos::SecondsValue(etag.time(tag2));
    else 
        ost<<", ProcessDly:"<<Cosmos::SecondsValue(etag.time(stag));
    ost<<itmstr.str()
       <<std::endl;
}

//-----------------------------------------------------------------------------
/*!
 * Extract the remaining delay in a timespec structure
 *
 * @param timespec struct to fill in.
 */
//-----------------------------------------------------------------------------
bool MicroSecDelay::extract(struct timespec *tspec) const
{
	if (!tspec) return false;

	unsigned int dly(remaining());
	if (!dly) {
		tspec->tv_sec=0;
		tspec->tv_nsec=0;
		return false;
	}

	convertToTSpec(dly, tspec);
	return true;
}

//-----------------------------------------------------------------------------
bool MicroSecDelay::DelayItem::isDone(MicroSecDelay &caller, bool okToSuspend)
{
	if (!_expired) {
		int dly = resolveDelay(okToSuspend);
		if (dly == 0) return false; // Not done and cannot resolve remaining delay.

		_expired = getCurrent();		
		if (dly > 0) _expired += RootMSD::get().usToCount(dly);
	}

	// We are done with hw check.
	//  If our expire time is later than the callers, update it with our expire time.
	if (greater(_expired, caller._end))
		caller._end = _expired;

	return true;
}

//-----------------------------------------------------------------------------
bool MicroSecDelay::DelayItem::merge(MicroSecDelay::DelayItem *inDly)
{
	if ((inDly == 0) || (inDly == this)) return true; // Null or Ourself, is always mergable
	if (_expired || inDly->_expired) return false; // Expired items cannot merge.
	return canMerge(inDly); // Ask subClass if it can merge.
}

//-----------------------------------------------------------------------------
