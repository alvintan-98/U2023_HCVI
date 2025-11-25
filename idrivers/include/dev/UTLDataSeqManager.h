/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include <vector>
#include <string>

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Bus sequence management
    @ingroup Drivers */

namespace LTXC {
    namespace Core {
	class HWContext;
	class EventMessage;
    }
}

//---------------------------------------------------------
// This class replaces StiSba* and StiIDriver* calls 
// with calls to /vobs/testscape/Source/IDrivers/SequencerMapper
// which redirects calls for the Phoenix DataSequencer
// to /vobs/lc-comp/core/testerbus/hwaccess/Register.
//---------------------------------------------------------

/// Bus sequence manager singleton
/** This object manipulates the tester bus to record and execute sequences.
    It's provided for the system physical driver to implement the corresponding
    user APIs. It can be used by other drivers or system components to determine
    if a sequence is being recorded or is running. */
class UTL_DataSeqManager
{
 public:
 
    /// Returns the bus sequence manager singleton.
    static UTL_DataSeqManager& getInstance();
    
    /// Destructor
    ~UTL_DataSeqManager();

    /// Indicates if a sequence is being recorded.
    bool IsSeqRecording();
    
    /// Indicates if a sequence is running.
    bool IsSeqRunning();
    
    /// Starts the recording of a sequence with the given name.
    void StartSequenceRecording(const char *name, double timeoutSec);
    
    /// Ends the recording of the sequence that is being recorded.
    void EndSequenceRecording();
    
    /// Deletes the recorded sequences.
    void ClearSequencer();
    
    /// Starts the given sequence.
    bool StartSequence(const char *name);
    
    /// Aborts the currently running sequence.
    void AbortSequence();
    
    /// Waits for the currently running sequence to finish or for the timeout to expire.
    unsigned int WaitForSequencer(double timeoutSec);

    /// Loads a numbered sequencer timer. This is valid during sequence recording.
    void StartSequenceTimer(unsigned int timer, double timeSec);
    
    /// Waits for the given sequence timer. This is valid during sequence recording.
    void WaitForSequenceTimer(unsigned int timer);
    
    /// Posts a sequence wait. This is valid during sequence recording.
    void SequenceWait(double timeSec);

    /// Returns the names of the recorded sequences.
    void getSequenceNames(std::vector<std::string> &seqNames);



/// @cond INTERNAL
    // Wrappers to testerbus methods
    void addSync();
    void generateTrigger(LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    void waitForTrigger (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    void clearHistory   (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    bool hasOccured     (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    void display();
/// @endcond

 private: 
    // disallow copies
    UTL_DataSeqManager(const UTL_DataSeqManager&);
    UTL_DataSeqManager &operator=(const UTL_DataSeqManager&);

    // private singleton constructor
    UTL_DataSeqManager();
};

