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



// Delay manager singleton.
    
class UTL_DELAY_MANAGER
{
public:

    // Clears the lists of queued named user and system delays without waiting for expiration.

    // Queues a system delay.

    void QueueSystemDelay           (double delay);

    // Queues a named system dalay.
    void QueueSystemDelay           (const char* name, double delay);

    // Queues a named user delay. 

    void QueueUserDelay             (const char* name, double delay);

    // Waits for a named system delay to expire.
    void WaitForSystem              (const char* name);

    // Waits for a named user delay to expire.
    void WaitForUser                (const char* name);

    // Waits for the system delays (named or not) to expire.
    void WaitForSystem              (void);
    
    // Waits for all named user delays to expire.
    void WaitForUser                (void);    
    
    // Waits for all system delays (named or not) to expire and then for the specified delay.
    void Wait                       (double delay);

    // Enables the queuing of anonymous system delays. It's true by default.
    void EnableAnonymousSystemDelays ();    

    // Disables the queuing of anonymous system delays. 
    void DisableAnonymousSystemDelays();    

    // Returns true if the queuing of anonymous system delays is enabled.
    bool GetAnonymousSystemDelays();    
    
    // Returns the value of the last queued delay (user or system anonymous or named).
    double GetLastQueuedDelay		(void);

    // Returns a pointer to the delay manager sengleton.
    static UTL_DELAY_MANAGER* GetDelayManager (void);

    //**************************************************
    bool WaitForHwBackgroundActivity(double timeOut); // Returns false if TimeOut.
    bool HwBackgroundingActive();   // Returns true if any HwBackgroundReporter is active.
    bool HwBackgroundingPossible(); // Returns true if registered HwBackgroundReporter exists.
    //**************************************************

private:
    // Constructor, only callable from GetDelayManager interface.
    UTL_DELAY_MANAGER();
    
    // Destructor, only deletable by self.
    ~UTL_DELAY_MANAGER();

	// Disallow copies of any kind.
    UTL_DELAY_MANAGER(const UTL_DELAY_MANAGER&);
    UTL_DELAY_MANAGER &operator=(const UTL_DELAY_MANAGER&);
};

#endif
