/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the step bus sequencer.
//-----------------------------------------------------------------------------

#ifndef Sequencer_H
#define Sequencer_H

#include <string.h>                     // for strcpy()
#include "StepBusIo.h"

#ifdef __cplusplus
class StiTestHeadBoard;
class StiBox;
class StiMessageList;
class StiInstrumentConfig;
class StiBusSequence
{
public:
    BOOL IsScratch  (void) const    {return m_isScratch;}
    BOOL IsValid    (void) const    {return m_isValid;}
    void Invalidate (void)          {m_isValid = FALSE;}
    void SetHandle  (UINT in)       {m_handle = in;}
    void SetName    (const char* name) {strcpy (m_name, name);}
    void SetScratch (BOOL in)       {m_isScratch = in;}
    const char* GetName (void) const {return m_name;}
    UINT GetLength  (void) const    {return m_length;}
    UINT GetHandle  (void) const    {return m_handle;}
    UINT GetSequenceStartAddr (void) const {return m_handle & 0x0003FFFF;}
    BOOL IsLastCommandType1 (void)  {return m_lastOneType1;}
    UINT GetSequenceWord (UINT offset) const;
    void Type1      (UINT, UINT);
    void Type2      (UINT);
    void Type1Delay (UINT);
    void IncrementMeasureTag (UINT slot);
    void MakeMeasureTag (UINT slot, UINT range);
    void MoveMeasureTags (void);
	void SetBoardHs(UINT slot, char* data); //!The class is responsible for calling delete[] on the data after it's no longer needed.
	void SyncBoardHs(); //! This function will apply the board shadow data save inside the sequence object to the actual board shadow

    StiBusSequence ();
//    StiBusSequence (const StiBusSequence&);
//    StiBusSequence& operator = (const StiBusSequence&);
    ~StiBusSequence ();

private:
    BOOL m_lastOneType1;
    BOOL m_isValid;
    UINT m_handle;
    UINT m_length;
    BOOL m_isScratch;
    UINT* m_commandPtr;
    char m_name[MAX_SEQ_NAME + 2];
    UINT m_nextTagIndex;
    UINT m_measureTags[MAX_MEASURE_TAGS];
    UINT m_measureCounts[MAX_MEASURE_TAGS];
	char* m_boardHardwareStatus [OEM_TOTAL_SLOTS];
};

class StiSequenceList
{
public:
    BOOL RemoveSequence (const char* sequence);
    UINT GetHandle      (const char* sequence);
    void AddSequence (StiBusSequence* sequence);
    void ClearAndDestroy(void);
    void MoveMeasureTags (UINT sequenceHandle);
	void SyncBoardHs(UINT sequenceHandle);
private:
    int  FindSequence (const char* sequence);
    int  FindSequence (UINT sequenceHandle);
    StiBusSequence* m_list[MAX_SEQUENCES];
    UINT m_nextLoadAddress;
};

#endif

                   extern void SetActiveSequencer   (CX_BUS_TYPE bus, StiTesterIO* activeBus);
                   extern void TraceSeqApi          (const char * messageText);
                   extern BOOL IsSeqRecording       (void);
                   extern BOOL IsSeqRunning         (void);
                   extern void SequenceWrite        (USHORT box, USHORT, UINT addr, STEPREG data);
                   extern void FaultSequence        (void);
                   extern void SeqMakeMeasureTag    (UINT slot, UINT tag);
                   extern void SeqIncrementMeasureTag(UINT slot);
C_DRIVER_API IDRIVERS_API UINT SeqCheckMemSize      (void);
C_DRIVER_API IDRIVERS_API UINT SeqGetMemSize        (void);
C_DRIVER_API IDRIVERS_API void SeqStartRecording    (const char* sequence);
C_DRIVER_API IDRIVERS_API UINT SeqEndRecording      (void);
C_DRIVER_API IDRIVERS_API void SeqClear             (void);
C_DRIVER_API IDRIVERS_API void SeqWait              (double time);
C_DRIVER_API IDRIVERS_API void SeqStartTimer        (SEQUENCER_TIMER timer, double time);
C_DRIVER_API IDRIVERS_API void SeqWaitForTimer      (SEQUENCER_TIMER timer);
C_DRIVER_API IDRIVERS_API void SeqSetExternalTrigger(SEQUENCER_TRIGGER trigger);
C_DRIVER_API IDRIVERS_API void SeqResetExternalTrigger(SEQUENCER_TRIGGER trigger);
C_DRIVER_API IDRIVERS_API ULONG SeqReadExternalTrigger(void);
C_DRIVER_API IDRIVERS_API void SeqWaitForExternalTrigger(SEQUENCER_TRIGGER trigger, double timeout);
C_DRIVER_API IDRIVERS_API BOOL SeqStartHandle       (UINT sequence);
C_DRIVER_API IDRIVERS_API BOOL SeqStart             (const char* sequence);
C_DRIVER_API IDRIVERS_API UINT SeqWaitFor           (double timeout);
C_DRIVER_API IDRIVERS_API UINT SeqFastWaitFor       (double timeout);
C_DRIVER_API IDRIVERS_API BOOL SeqAbort             (void);
C_DRIVER_API IDRIVERS_API void SeqDeleteHandle      (UINT sequence); // for Phoenix data sequencer


#ifdef __cplusplus

class StiSequencerIO
{
public:
    virtual ~StiSequencerIO(){};
    virtual void LoadSequence           (StiBusSequence* sequence) = 0;
    virtual BOOL TestAddress            (UINT address) {return TRUE;}
    virtual void StartSequence          (UINT address) = 0;
    virtual void Abort                  (void)         = 0;
    virtual ULONG WaitForSequencer      (double timeOut) = 0;
    virtual ULONG FastWaitForSequencer  (double timeOut) = 0;
    virtual void SetExternalTrigger     (SEQUENCER_TRIGGER trigger) {}
    virtual void ResetExternalTrigger   (SEQUENCER_TRIGGER trigger) {}
    virtual ULONG ReadExternalTrigger   (void) {return 0;}
    virtual void RunSequenceThroughShadow(UINT* commandPtr) = 0;
    virtual void TraceSequence          (UINT* commandPtr) = 0;
    CX_BUS_TYPE GetBusType              (void) {return m_busType;}
protected:
    CX_BUS_TYPE m_busType;
};

class StiSequencer1 : public StiSequencerIO
{
public:
    StiSequencer1();
    void LoadSequence           (StiBusSequence* sequence);
    BOOL TestAddress            (UINT address);
    void StartSequence          (UINT address);
    void Abort                  (void);
    ULONG WaitForSequencer      (double timeOut);
    ULONG FastWaitForSequencer  (double timeOut);
    void SetExternalTrigger     (SEQUENCER_TRIGGER trigger);
    void ResetExternalTrigger   (SEQUENCER_TRIGGER trigger);
    ULONG ReadExternalTrigger   (void);
    void RunSequenceThroughShadow (UINT* commandPtr);
    void TraceSequence          (UINT* commandPtr);
};

class StiSequencer2 : public StiSequencerIO
{
public:
    StiSequencer2();
    void LoadSequence           (StiBusSequence* sequence);
    void StartSequence          (UINT address);
    void Abort                  (void);
    ULONG WaitForSequencer      (double timeOut);
    ULONG FastWaitForSequencer  (double timeOut);
    void RunSequenceThroughShadow (UINT* commandPtr);
    void TraceSequence          (UINT* commandPtr);
};

#endif

#endif
