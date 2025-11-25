#ifndef SEQUENCER_MAPPER_H
#define SEQUENCER_MAPPER_H

//---------------------------------------------------------
// Redirect global sequencer methods that were implemented 
// in /vobs/testscape/Source/IDrivers/Sequencer.cpp
// to Phoenix data sequencer if Linux.
// Throw exception if Windows.
//---------------------------------------------------------

#include "GOemTester.h"
#include "testerbus/eventbus/EventMessage.h"

class StiTesterIO;

class SequencerMapper {
 public:
    static BOOL isPhoenix();

    // Wrappers to legacy methods
    static void SetActiveSequencer        (CX_BUS_TYPE bus, StiTesterIO* activeBus);
    static BOOL IsSeqRecording            (void);
    static BOOL IsSeqRunning              (void);
    static BOOL IsSeqScratch              (void);
    static void SequenceWrite             (USHORT box, USHORT, UINT addr, STEPREG data);
    static void FaultSequence             (void);
    static void SeqMakeMeasureTag         (UINT slot, UINT tag);
    static void SeqIncrementMeasureTag    (UINT slot);
    static UINT SeqCheckMemSize           (void);
    static UINT SeqGetMemSize             (void);
    static void SeqStartRecording         (const char* sequence, unsigned int timeoutUsec = -1);
    static UINT SeqEndRecording           (void);
    static void SeqClear                  (void);
    static void SeqWait                   (double timeSec);
    static void SeqStartTimer             (SEQUENCER_TIMER timer, double timeSec);
    static void SeqWaitForTimer           (SEQUENCER_TIMER timer);
    static void SeqSetExternalTrigger     (SEQUENCER_TRIGGER trigger);
    static void SeqResetExternalTrigger   (SEQUENCER_TRIGGER trigger);
    static ULONG SeqReadExternalTrigger   (void);
    static void SeqWaitForExternalTrigger (SEQUENCER_TRIGGER trigger, double timeoutSec);
    static BOOL SeqStartHandle            (UINT sequence);
    static BOOL SeqStart                  (const char* sequence);
    static UINT SeqWaitFor                (double timeoutSec);
    static UINT SeqFastWaitFor            (double timeoutSec);
    static BOOL SeqAbort                  (void);

    // for Phoenix data sequencer
    static void SeqDeleteHandle           (UINT sequence);

    // Wrappers to information methods
    static void getSequenceNames(std::vector<std::string> &seqNames);

#ifndef WIN32
    // Wrappers to testbus methods
    static void addSync();
    static void waitForTrigger (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    static void generateTrigger(LTXC::Core::HWContext&, LTXC::Core::EventMessage&);    
    static void clearHistory   (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    static bool hasOccured     (LTXC::Core::HWContext&, LTXC::Core::EventMessage&);
    static void display();
    // Error handling
    static void enableThrow();
    static void disableThrow();

 private:
    static void SeqStart(LTXC::Core::HWContext &hw); // helper for SeqStartHandle(UINT handle) and SeqStart(const char* name)

#endif

};

#endif // SEQUENCER_MAPPER_H



