//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTLDelayManager.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The Delay Manager is used to post (queue) and wait for delay times to expire.
// The value of this approach is to be able to defer waiting for a delay time to expire, 
// and therefore be able do useful processing in the interim.
// There are 2 kinds of delays, one tied to an ID of either a resource (pin) or resource type (FX1, ovi, hcovi, etc.),
// and one with a generic name.
// 
// IMPLEMENTATION:
// Data classes:
//  DELAY_ELEMENT is a time stamp with delay math and expiration checking.
//  NamedDelays   is std::map of named DELAY_ELEMENTs for STL usage, used for named User / System delays.
// UTL_DELAY_MANAGER is a container which has several lists of UTL_DELAY_ELEMENTs and supports special "interrelational rules".
// 
// Delay types (lists):
// System Resource Times are used by drivers to specify LTX hardware "settling" times, such as relay operation times.
// User Resource Times are used by applications to specify DUT "settling" times, such a the DUTs power up cycle time.
// Resource Type Times are used by applications to know when an entire class of instrumentation is "ready".
// System Times are used by drivers and system components to specify LTX system hardware delays.
// User Times are used by applications to specifying any arbitrary delay.
// 
// Special Rules:
// 1. When posting a system resource delay, that delay time is also posted to the corresponding resource type.
// 2. When posting a user resource delay, the delay time is added to a corresponding system resource time (if it exists).
// 3. When posting a name user delay, the delay is added to the largest existing named system time.
// 4. When performing a simple wait (Wait()), all posted delays must expire, before the users delay is started.
// 
// 2007-10-05 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UnisonDriver.h"

#include <primitives.h> // provides tr_sp
#include <Profiler/Region_Timer.hxx>
#include "config/infrastructures/InfrastrucSupport/threading/HwBackground.h"

//#include <vector>
//#include "dev/PinSupport.h"
using namespace LTXC; // We are in LTXC code space.
extern int ev_i_am_utlrt;
extern BOOL IsSeqRecording(void); // is DMDx or XSeries recording a sequence?

namespace {

    bool _revertSequenceDelayFix(false);
	// This is all private object / code space within the UTLDelayManager.
	Cosmos::ulong64  _getNow() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
		return (Cosmos::ulong64) (((Cosmos::ulong64)ts.tv_sec) * 1000000000ULL) + ts.tv_nsec;
	}

	class DELAY_ELEMENT {
	protected:
		Cosmos::ulong64 _endTime;
		double _delay;
	public:
		virtual ~DELAY_ELEMENT() {}
		DELAY_ELEMENT(double dly=0): _endTime(0), _delay(dly) {
			if (dly > 0) {
				_endTime = _getNow();
				_endTime += (Cosmos::ulong64) (dly * 1e9);
			}
		}
		DELAY_ELEMENT(const DELAY_ELEMENT &rhs):
			_endTime(rhs._endTime), _delay(rhs._delay) {}

		DELAY_ELEMENT &operator=(const DELAY_ELEMENT &rhs) {
			if (&rhs != this) {
				_endTime = rhs._endTime;
				_delay   = rhs._delay;
			}
			return *this;
		}
		
		bool operator> (const DELAY_ELEMENT &rhs) const { return _endTime > rhs._endTime; }
		bool operator< (const DELAY_ELEMENT &rhs) const { return _endTime < rhs._endTime; }

		bool HasExpired(bool dataSeqActive) const {
			if (dataSeqActive) return _delay <= 0;
			return this->_endTime <= _getNow();
		}

		double Remaining(bool dataSeqActive) const {
			if (dataSeqActive) return _delay;

			Cosmos::ulong64 ctime(_getNow());
			if (ctime > _endTime) return 0; // Do not let wrap.
			return ((double) _endTime - ctime) * 1e-9;
		}

		void WaitFor(bool dataSeqActive) {
                    // If a sequence is being recorded, just create a delay in it.
                    // This way the waited delay may be insufficient in a sequence, but it's
                    // better that not having it at all. The way to get this delay to be
                    // more accurate is to use the timer, but on X  we are down to 1 timer
                    // and if we use it for this, there will be none available to the user.
 			if (dataSeqActive) {
                                if (ev_i_am_utlrt) {
                                    static bool varSet = false;
                                    if (varSet == false) {
                                        const StringS SectionName("user_controls");
                                        const StringS ConfigVar("revert_sequence_delay_fix");
                                        bool bValue;
                                        if (TestProg.GetConfigVariableValue(SectionName, ConfigVar, bValue)) {
                                            _revertSequenceDelayFix = bValue;
                                        }
                                        varSet = true;
                                    }
                                }

                                if (!_revertSequenceDelayFix) {
                                    // Wait for the sync with the hardware in case sequence is being recorded:
                                    Core::HWContext::getCurrentThreadHWContext().usDelay().wait();
                                }

				// Have the system type driver add the delay value to the active dataSequencer(s).
				if (_delay > 0)
					UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(SYSTEM_NAME)
                                            ->WriteProperty (SYSTEM_PR_SEQ_DELAY_SETUP, 
                                                             SYSTEM_SEQ_DELAY_SETUP_STRUCT(SYSTEM_SEQ_WAIT_DELAY_TASK, 
                                                                                           UTL_VOID, _delay));

				_delay = 0; // Delay is programmed to sequencer, clear it.
			}
			else {
				_delay = 0; // Delay is part of _endTime, clear it.
				// tr check should be obsolete with Cosmos AbortCheck, but maintain for now.
				if( tr_sp->reset_flag != EVs_RUN_MODE ) return;  //if the user hits reset then break

				// Wait for the sync with the hardware in case no sequence is being recorded:
				Core::HWContext::getCurrentThreadHWContext().usDelay().wait();
    
        // Disable this timer when the Performance Unit Test / Enable Statistics mode is enabled
        // This is because this timer is not called a consistent number of times each run
        ProfilerTimer pt("Wait for Queued Setup Delay", __FILE__, __LINE__, 0, 0xFFFFFFFF, !ProfilerControl::PUTControl::enabled());
                
                
                // In virtual test only sent a message to the VT drivers to simulate the time
                UTL_DRIVER_MANAGER* dm = UTL_DRIVER_MANAGER::GetDriverManager();
                if (dm->isVirtualTest() && !dm->isVirtualTestSuspended())
                {
                    Cosmos::ulong64 now = _getNow();
                    if (this->_endTime > now) 
                        UTL_DRIVER_MESSAGE_VT_WAIT(this->_endTime - now).Send();
                }
                else
                    while (this->_endTime > _getNow()) {
                     Cosmos::MicroSecDelay::wait(0); // Assure we do a scheduler release. This also handles the Cosmos Abort.
                
                     // tr check should be obsolete with Cosmos AbortCheck, but maintain for now.
                     if( tr_sp->reset_flag != EVs_RUN_MODE ) break;  //if the user hits reset then break
                    }
			}    
		}
	};

	//-----------------------------------------------------------------
	// Our mutext protected data.
	Cosmos::Mutex      _mutex;
	UTL_DELAY_MANAGER *_selfPointer(0);
	double             _lastQueuedDelay(0);
    bool               _anonymousSystemDelays(true);

    DELAY_ELEMENT _latestSystemTime;
	typedef std::map<std::string, DELAY_ELEMENT> NamedDelays;
    NamedDelays _systemDelays;
    NamedDelays _userDelays;
}

//-----------------------------------------------------------------------
UTL_DELAY_MANAGER* UTL_DELAY_MANAGER::GetDelayManager (void)
{
	Cosmos::Mutex::Lock lockit(_mutex);
    if (!_selfPointer)
        _selfPointer = new UTL_DELAY_MANAGER();

    return _selfPointer;
}

//-----------------------------------------------------------------------
UTL_DELAY_MANAGER::UTL_DELAY_MANAGER()
{
}

UTL_DELAY_MANAGER::~UTL_DELAY_MANAGER()
{
	Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
    _systemDelays.clear();
    _userDelays.clear();
	//    ClearDelays();
}

double UTL_DELAY_MANAGER::GetLastQueuedDelay()
{
	Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
    return _lastQueuedDelay;
}



//  ******************* QueueSystemDelay **************************
//  Computes the expiration time and if greater than LatestSystemTime   
//  it becomes the new LatestSystemTime.                   
void UTL_DELAY_MANAGER::QueueSystemDelay (double delay)
{
	Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
	if (!_anonymousSystemDelays) return; 

    _lastQueuedDelay = delay;
	DELAY_ELEMENT delem(delay);
    if(delem > _latestSystemTime)
    	_latestSystemTime = delem;
}        
        
        
void UTL_DELAY_MANAGER::QueueSystemDelay (const char* name, double delay)
{
    if ((name != 0) && (*name != 0)) {
		Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
    	_lastQueuedDelay = delay;

		DELAY_ELEMENT delem(delay);
		_systemDelays[name] = delem;
		if(delem > _latestSystemTime)
			_latestSystemTime = delem;
    }
}

void UTL_DELAY_MANAGER::QueueUserDelay (const char* name, double delay)
{
    if ((name != 0) && (*name != 0)) {
		bool dsqAct(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence
		Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
    	_lastQueuedDelay = delay;

		if(!_latestSystemTime.HasExpired(dsqAct)) // Make user delay include remaining System Delay.
			delay += _latestSystemTime.Remaining(dsqAct);

		_userDelays[name] = DELAY_ELEMENT(delay);
	}
}

void UTL_DELAY_MANAGER::WaitForSystem (const char* name)
{
	DELAY_ELEMENT dElem; // Local element to capture delay for current thread.
	{
		Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.
		NamedDelays::iterator itr(_systemDelays.find(name));
		if (itr != _systemDelays.end()) {
			dElem = itr->second; // Capture element to wait on.
			_systemDelays.erase(itr); // Remove element from list.
		}
	}
	// Wait for delay outside of lock.  Object is local to this thread now.
	dElem.WaitFor(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence
}

void UTL_DELAY_MANAGER::WaitForUser (const char* name)
{
	DELAY_ELEMENT dElem; // Local element to capture delay for current thread.
	{
		Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.

		if (!_anonymousSystemDelays)  // Clear anonymous delays accumulated into HWContext.
			Core::HWContext::getCurrentThreadHWContext().usDelay().clear();

		NamedDelays::iterator itr(_userDelays.find(name));
		if (itr != _userDelays.end()) {
			dElem = itr->second; // Capture element to wait on.
			_userDelays.erase(itr); // Remove element from list.
		}
	}
	// Wait for delay outside of lock.  Object is local to this thread now.
	dElem.WaitFor(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence
}

void UTL_DELAY_MANAGER::WaitForUser (void)
{
	bool dsqAct(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence
	Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.

	// delays cannot be cleared if the dataSequencer is active
	if (!_anonymousSystemDelays && !dsqAct) // First clear anonymous delays accumulated into HWContext.
		Core::HWContext::getCurrentThreadHWContext().usDelay().clear();

	while (!_userDelays.empty()) {
		NamedDelays::iterator itr(_userDelays.begin());
		itr->second.WaitFor(dsqAct); // Wait for delay.  Also performs a Cosmos::AbortCheck();
		_userDelays.erase(itr); // Then delete it.

		// tr check should be obsolete with Cosmos AbortCheck, but maintain for now.
		if( tr_sp->reset_flag != EVs_RUN_MODE ) break;  //if the user hits reset then break
    }    
}

void UTL_DELAY_MANAGER::WaitForSystem (void)
{        
	bool dsqAct(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence
	Cosmos::Mutex::Lock lockit(_mutex);	 // All access must be locked.

	// delays cannot be cleared if the dataSequencer is active
	if (!_anonymousSystemDelays && !dsqAct)  // Clear anonymous delays accumulated into HWContext.
		Core::HWContext::getCurrentThreadHWContext().usDelay().clear();

	while (!_systemDelays.empty()) {
		NamedDelays::iterator itr(_systemDelays.begin());
		itr->second.WaitFor(dsqAct); // Wait for delay.  Also performs a Cosmos::AbortCheck();
		_systemDelays.erase(itr); // Then delete it.

		// tr check should be obsolete with Cosmos AbortCheck, but maintain for now.
		if( tr_sp->reset_flag != EVs_RUN_MODE ) break;  //if the user hits reset then break
	}
	_latestSystemTime.WaitFor(dsqAct);
}

void UTL_DELAY_MANAGER::Wait (double delay)
{
// 4. When performing a simple wait (Wait()), all posted delays must expire, before the users delay is started.

    WaitForSystem();

    DELAY_ELEMENT delayElement(delay);
	delayElement.WaitFor(::IsSeqRecording()); // check if DMDx or XSeries is recording a sequence

//    CleanExpiredDelays();
}

//-----------------------------------------------------------
void UTL_DELAY_MANAGER::EnableAnonymousSystemDelays ()
// Enables the queuing of anonymous system delays. This is the state at every program load.
{
	Cosmos::Mutex::Lock lockit(_mutex);
    _anonymousSystemDelays = true;
}

void UTL_DELAY_MANAGER::DisableAnonymousSystemDelays ()
// Disables the queuing of anonymous system delays. Note that this does not affect the named system delays.
{
	Cosmos::Mutex::Lock lockit(_mutex);
    _anonymousSystemDelays = false;    
}

bool UTL_DELAY_MANAGER::GetAnonymousSystemDelays ()
// Obtains the anonymous system delays enable/disable flag.
{
	Cosmos::Mutex::Lock lockit(_mutex);
	return _anonymousSystemDelays;
}

////////////////////////////////////////////////////////////////////////////
//
//	Called from mtplib/tc_wrappers.cxx
// 
///////////////////////////////////////////////////////////////////////////



void EnableUTLAnonymousSystemDelays ()
// Enables the queuing of anonymous system delays. Note that this does not affect the named system delays.
{
    UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();   
    delayMgr->EnableAnonymousSystemDelays();
}

//-----------------------------------------------------------------------
bool UTL_DELAY_MANAGER::WaitForHwBackgroundActivity(double tOutVal)
{
    Cosmos::MicroSecDelay tOut(tOutVal*1e6);
    return CommonSys::HwBackground::WaitForActivity(tOut);
}

bool UTL_DELAY_MANAGER::HwBackgroundingActive()
{
    return CommonSys::HwBackground::ActivityIsBusy();
}

bool UTL_DELAY_MANAGER::HwBackgroundingPossible()
{
    return CommonSys::HwBackground::ActivityIsPossible();
}

//-----------------------------------------------------------------------
