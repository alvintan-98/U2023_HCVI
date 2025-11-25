/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _UTL_DELAY_MANAGER_H_
#define _UTL_DELAY_MANAGER_H_

#pragma once

/** @file 
    @brief Delay management services
    @ingroup Drivers */

/// Delay manager singleton.
/** The Delay Manager is used to post (queue) and wait for delay times to expire.
    The value of this approach is to be able to defer waiting for a delay time to expire, 
    and therefore be able do useful processing in the interim.
    The following types of delays are recognized.
    - Anynymous system delay. These get accumulated such that the expiration time
    of the longest one is what matters. They are intended for posting by physical 
    drivers at the end of setup statements (e.g. Connect, Force, etc.)
    - Named system delays. Drivers can use these to ensure certain time elapses
    between two points in code unrelated with the anynymous system delays. 
    - Named user delays. The application user can use these to ensure certain time 
    elapses between two points in the application. The delay manager ensures all
    system delays (named or not) expire before that. 
    - Immediate delays. These are waited on the spot. The delay manager ensures
    that all system delays (named or not) have expired before that.
    
    The waiting for queued anonymous system delays is usually done by the 
    generic drivers in the beginning of action statements such as Measure, Start, Gate, etc. 

    The delay manager uses the system driver SYSTEM_PR_SEQ_DELAY_SETUP property
    to ensure the delays are recorded in the bus sequence if one is being recorded.    
    */    
class UTL_DELAY_MANAGER
{
public:

    /// Clears the lists of queued named user and system delays without waiting for expiration.

    /// Queues a system delay.
    /** If the delay will expere before the longest active system delay, no
        action will be taken. */
    void QueueSystemDelay           (double delay);

    /// Queues a named system dalay.
    void QueueSystemDelay           (const char* name, double delay);

    /// Queues a named user delay. 
    /** It's exposed to the user through a TIME.* method.
        It uses the expiration time of all system delays (named or not) for
        a base, i.e. the system delays need to expire before the start of the 
        user delay. */
    void QueueUserDelay             (const char* name, double delay);

    /// Waits for a named system delay to expire.
    void WaitForSystem              (const char* name);

    /// Waits for a named user delay to expire.
    void WaitForUser                (const char* name);

    /// Waits for the system delays (named or not) to expire.
    void WaitForSystem              (void);
    
    /// Waits for all named user delays to expire.
    void WaitForUser                (void);    
    
    /// Waits for all system delays (named or not) to expire and then for the specified delay.
    void Wait                       (double delay);

    /// Enables the queuing of anonymous system delays. It's true by default.
    void EnableAnonymousSystemDelays ();    

    /// Disables the queuing of anonymous system delays. 
    void DisableAnonymousSystemDelays();    

    /// Returns true if the queuing of anonymous system delays is enabled.
    bool GetAnonymousSystemDelays();    
    
    /// Returns the value of the last queued delay (user or system anonymous or named).
    /** This method is provided to help test in unit tests the delays queued by physical drivers. */
    double GetLastQueuedDelay		(void);

    /// Returns a pointer to the delay manager sengleton.
    static UTL_DELAY_MANAGER* GetDelayManager (void);

    //**************************************************
    bool WaitForHwBackgroundActivity(double timeOut); // Returns false if TimeOut.
    bool HwBackgroundingActive();   // Returns true if any HwBackgroundReporter is active.
    bool HwBackgroundingPossible(); // Returns true if registered HwBackgroundReporter exists.
    //**************************************************

private:
    /// Constructor, only callable from GetDelayManager interface.
    UTL_DELAY_MANAGER();
    
    /// Destructor, only deletable by self.
    ~UTL_DELAY_MANAGER();

	// Disallow copies of any kind.
    UTL_DELAY_MANAGER(const UTL_DELAY_MANAGER&);
    UTL_DELAY_MANAGER &operator=(const UTL_DELAY_MANAGER&);
};

#endif
