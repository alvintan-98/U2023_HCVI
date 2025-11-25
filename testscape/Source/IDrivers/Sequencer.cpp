/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the step bus sequencer.
//-----------------------------------------------------------------------------

#include "Sequencer.h"
#include "SequencerMapper.h"
#ifndef WIN32
#include "HWBusSemaphore.h"
#include <errno.h>
#include <sys/types.h>
#include <semaphore.h>
#include <sys/ipc.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
#include <signal.h>
#endif

#include "Sba/SbaIDriver.h"
#include "config/infrastructures/InfrastrucSupport/threading/HwBackground.h"

#include "TraceMessage.h"
#include "IDriver.h" // spr114555_droth

// Error Handling Constants (Error Codes)
#define STI_SUCCESFULL                  1L
#define STI_NOT_PRESENT                 0x00000000
#define STI_WAIT_BUSY                   0xffffffff
#define STI_IO_WRITE_ERROR              0xfffffffe
#define STI_INT_EVENT_ERROR             0xfffffffd
#define STI_SET_CALLBACK_ERROR          0xfffffffc
#define STI_TMR_WRITE_ERROR             0xfffffffb
#define STI_INT_ENA_ERROR               0xfffffffa
#define STI_WRONG_INTRPT_ERROR          0xfffffff9
#define STI_INT_NOT_SET_ERROR           0xfffffff8
#define STI_SEQ_TIMEOUT					0xfffffff7
#define STI_SEQ_ACCESS_VIOLATION		0xfffffff6
#define STI_SEQ_TRIGGER_TIMEOUT         0xfffffff5

#define SEQ_HANDLE_PREFIX   0xC0000000

static StiBusSequence* g_sequenceBeingRecorded = NULL;
static StiSequenceList g_sequenceList;
static UINT g_totalLength = 0;
static UINT g_removedHandle = 0;
static UINT g_removedLength = 0;
static UINT g_sequencerMemSize = SEQUENCER_MEMORY;
static UINT g_sequencerMemoryShadow[SEQUENCER_ADDRESS];
       BOOL g_sequencerRunning = FALSE;
extern StiMessageList* g_messageList;

static StiSequencer1*  g_sequencer1     = NULL;
static StiSequencer2*  g_sequencer2     = NULL;
static StiSequencerIO* g_activeSequencer= NULL;

void SetActiveSequencer (CX_BUS_TYPE bus, StiTesterIO* activeBus)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SetActiveSequencer(bus, activeBus);

    if (bus == STEPBUS_1)
    {
        if (g_sequencer1 == NULL)
            g_sequencer1 = new StiSequencer1();
        g_activeSequencer = g_sequencer1;
    }
    else if (bus == STEPBUS_2)
    {
        if (g_sequencer2 == NULL)
            g_sequencer2 = new StiSequencer2 ();
        g_activeSequencer = g_sequencer2;
    }
    else if (bus == STEPBUS_SIM)
    {
        if (g_sequencer1 == NULL)
            g_sequencer1 = new StiSequencer1 ();
        g_activeSequencer = g_sequencer1;
    }
}

void TraceSeqApi (const char * messageText)
{
#ifdef WIN32
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_IDRIVER)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Sequencer");
            message.SetObjectId("StepBus Sequencer");
            message.SetType(MESSAGE_TYPE_IDRIVER);
            messageList->AddMessage(message);
        }
    }
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}


StiBusSequence::StiBusSequence()
{
    memset(this, 0, sizeof(*this));
	m_length  = 0;
    m_isValid = TRUE;
    m_isScratch = TRUE;
    m_commandPtr = g_sequencerMemoryShadow + g_totalLength;
	for (int i = 0; i < OEM_TOTAL_SLOTS;i++) {
		m_boardHardwareStatus[i] = NULL;
	}
}

StiBusSequence::~StiBusSequence ()
{
	for (int i = 0; i < OEM_TOTAL_SLOTS;i++) {
		if (m_boardHardwareStatus[i]!= NULL) {
			delete[] m_boardHardwareStatus[i];
			m_boardHardwareStatus[i] = NULL;
		}
	}
    m_isValid = FALSE;
    m_isScratch = TRUE;
    m_length  = 0;
}

UINT StiBusSequence::GetSequenceWord (UINT offset) const 
{
    if (m_handle)
        return g_sequencerMemoryShadow[GetSequenceStartAddr() + offset];
    else
        return 0;
}

void StiBusSequence::Type1(UINT tbm, UINT ad)
{
    if (m_length + g_totalLength < g_sequencerMemSize - 2)
    {
        if (g_activeSequencer->GetBusType() == STEPBUS_1)
        {
            *m_commandPtr++ = tbm;
            *m_commandPtr++ = ad;
            m_length += 2;
        }
        else if (g_activeSequencer->GetBusType() == STEPBUS_2)
        {
            *m_commandPtr++ = ad;
            *m_commandPtr++ = tbm;   // Upper Adresss for Cages 4-8
            m_length += 2;
        }
        else if (g_activeSequencer->GetBusType() == STEPBUS_SIM)
        {
        }
        m_lastOneType1 = TRUE;
    }
    else
    {
        Invalidate();
		char buff[ 512 ];
		sprintf( buff, "Type1: Sequence is too large to fit into available space. m_length %d g_totalLength %d : memsise %d",
				m_length, g_totalLength, g_sequencerMemSize );
        TraceSeqApi( buff );
    }
}

void StiBusSequence::Type1Delay(UINT delay)
{
    if (g_activeSequencer->GetBusType() == STEPBUS_1)
    {
        UINT* commandPtr = m_commandPtr - 2;
        *commandPtr |= delay;
    }
    else if (g_activeSequencer->GetBusType() == STEPBUS_2)
    {
        if (delay > 0)                          // Hangs if delay of zero is executed.
        {
            SequenceWrite (0, 0, 0x0284, 0);    // Fix for multi cages.
            SequenceWrite (0, 0, 0x0285, 0);
            Type2(delay + 0x01);
            Type2(0x03);
        }
    }
    else if (g_activeSequencer->GetBusType() == STEPBUS_SIM)
    {
    }
}

void StiBusSequence::Type2(UINT command)
{
    if (m_length + g_totalLength < g_sequencerMemSize - 1)
    {
        if (g_activeSequencer->GetBusType() == STEPBUS_1)
            command |= 0x80000000;
        *m_commandPtr++ = command;
        m_length++;
        m_lastOneType1 = FALSE;
        if (g_activeSequencer->GetBusType() == STEPBUS_2)
        {
            *m_commandPtr++ = 0x0008;
            m_length++;
        }
    }
    else
    {
        Invalidate();
		char buff[ 512 ];
		sprintf( buff, "Type2: Sequence is too large to fit into available space. m_length %d g_totalLength %d : memsise %d",
				m_length, g_totalLength, g_sequencerMemSize );
        TraceSeqApi( buff );
    }
}

void StiBusSequence::MakeMeasureTag(UINT slot, UINT tag)
{   // Used by instrument driver only.
    if (m_nextTagIndex < MAX_MEASURE_TAGS)
    {
        m_measureTags[m_nextTagIndex] = (slot << TAG_SLOT_BIT) + tag;
		m_measureCounts[m_nextTagIndex] = tag & 0x00000FFF;
        m_nextTagIndex++;
    }
    else
    {
        Invalidate();
        TraceSeqApi("MakeMeasureTag: To many measure setup APIs for one sequence.");
    }
}

void StiBusSequence::IncrementMeasureTag(UINT slot)
{   // Used by instrument driver only.
    int slotTagIndex = m_nextTagIndex;
    while (slotTagIndex-- >= 0)
    {   // Search for most recent setup for this slot.
        if ((m_measureTags[slotTagIndex] >> TAG_SLOT_BIT) == slot)
            break;
    }   

    if (slotTagIndex >= 0)
    {
        UINT samples = (m_measureTags[slotTagIndex] & 0x00000FFF);
        if (samples == 0)
            samples++;
		m_measureCounts[slotTagIndex] += samples;
    }
    else
    {
        Invalidate();
        TraceSeqApi("IncrementMeasureTag: No corresponding measure setup.");
    }
}

void StiBusSequence::MoveMeasureTags ()
{
    StiTestHeadBoard* testHeadBoard = NULL;
    UINT tagSlot = 0;
    for (UINT i = 0 ; i < m_nextTagIndex ; i++)
    {
        tagSlot = m_measureTags[i] >> TAG_SLOT_BIT;
        testHeadBoard = GetTestHeadBoard(tagSlot);
        if (testHeadBoard) {
			if (m_measureCounts[i] > 0x00000FFF)
				m_measureCounts[i] = 0x00000FFF;
            testHeadBoard->AddMeasureTag ((m_measureTags[i] & 0xFFFFF000) + m_measureCounts[i]);
		}
    }
}

void StiBusSequence::SyncBoardHs()
{
	StiTestHeadBoard* testHeadBoard = NULL;
	for (UINT i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
	{
		testHeadBoard = GetTestHeadBoard(i);
		if (testHeadBoard) 
		{
			if (m_boardHardwareStatus[i])
				testHeadBoard -> ApplySequenceHs(m_boardHardwareStatus[i]);
		}
	}
}

int StiSequenceList::FindSequence (const char* sequence)
{
    int i;
    for (i = 0 ; i < MAX_SEQUENCES ; i++)
        if (m_list[i])
            if (strcmp (m_list[i]->GetName(), sequence) == 0)
                return i;
    return -1;
}

int StiSequenceList::FindSequence (UINT sequenceHandle)
{
    int i;
    for (i = 0 ; i < MAX_SEQUENCES ; i++)
        if (m_list[i])
            if (m_list[i]->GetHandle() == sequenceHandle)
                return i;
    return -1;
}

BOOL StiSequenceList::RemoveSequence (const char* sequence)
{
    int i = FindSequence (sequence);
    BOOL removed = FALSE;
    if (i >= 0)
    {
        g_removedHandle = m_list[i]->GetHandle();
        g_removedLength = m_list[i]->GetLength();
        delete m_list[i];
        m_list[i] = NULL;
        removed = TRUE;
        StiSequencerBoard* seqboard = SeqGetTestHeadBoard(SEQSLOT);
        if (seqboard)
            seqboard->ShadowSequence(i, 0, 0, FALSE, "");
    }
    return removed;
}

UINT StiSequenceList::GetHandle (const char* sequence)
{
    int i = FindSequence (sequence);
    UINT handle = (UINT)NULL;
    if (i >= 0)
        handle = m_list[i]->GetHandle();
    return handle;
}

void StiSequenceList::AddSequence (StiBusSequence* sequence)
{
    if (sequence->GetHandle())
    {
        int i;
        for (i = 0 ; m_list[i] != NULL ; i++);
        StiSequencerBoard* seqboard = SeqGetTestHeadBoard(SEQSLOT);
        if (seqboard)
            if (! sequence->IsScratch())    // Display of scratch sequence confuses people.
                seqboard->ShadowSequence(i, sequence->GetHandle(), sequence->GetLength(), sequence->IsScratch(), sequence->GetName());
        if (sequence->IsScratch())
		{
            delete sequence;
			sequence = NULL;
		}
        else
            m_list[i] = sequence;
    }
}

void StiSequenceList::ClearAndDestroy ()
{
    int i;
    StiSequencerBoard* seqboard = SeqGetTestHeadBoard(SEQSLOT);
    for (i = 0 ; m_list[i] != NULL ; i++)
        if (m_list[i])
        {
            delete m_list[i];
            m_list[i] = NULL;
            if (seqboard)
                seqboard->ShadowSequence(i, 0, 0, FALSE, "");
        }
}

void StiSequenceList::MoveMeasureTags (UINT sequenceHandle)
{
    int i = FindSequence (sequenceHandle);
    if (i != -1)
    {
        m_list[i]->MoveMeasureTags();        
    }
}

void StiSequenceList::SyncBoardHs(UINT sequenceHandle)
{
    int i = FindSequence (sequenceHandle);
    if (i != -1)
    {
        m_list[i]->SyncBoardHs();        
    }
}

static UINT MakeSequenceTime (double time)
{
    UINT delay = (UINT) (time / 0.00000012L);
    delay &= 0x007FFFFF;
    delay <<= 8;
    return delay;
}

static UINT LoadSequence (StiBusSequence* sequence)
{
    UINT handle = 0x00000000;
    if (g_totalLength + sequence->GetLength() < g_sequencerMemSize)
    {
        if (g_sequenceBeingRecorded->GetLength() <= g_removedLength)
        {
            memmove(g_sequencerMemoryShadow + (g_removedHandle & 0x0003FFFF), 
                   g_sequencerMemoryShadow + g_totalLength,
                   g_sequenceBeingRecorded->GetLength() * sizeof(UINT));
            handle = g_removedHandle;
        }
        else
        {
            handle = SEQ_HANDLE_PREFIX | g_totalLength;
            if (! sequence->IsScratch())
                g_totalLength += sequence->GetLength();
        }
		sequence->SetHandle(handle);
        g_removedHandle = 0;
        g_removedLength = 0;
        g_activeSequencer->LoadSequence (sequence);
    }
    else
        TraceSeqApi("LoadSequence: Sequence is too large to fit into available space.");
    return handle;
}

BOOL IsSeqRecording()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::IsSeqRecording();

    return g_sequenceBeingRecorded != NULL;
}


BOOL IsSeqRunning()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::IsSeqRunning();

    return g_sequencerRunning;
}

UINT SeqGetMemSize ()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqGetMemSize();

    return g_sequencerMemSize;
}

UINT SeqCheckMemSize ()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqCheckMemSize();

    int i;

    /* spr114555_droth
    int size = SEQUENCER_MEMORY; 
    for (i = 1 ; i < SEQUENCER_ADDRESS / SEQUENCER_MEMORY ; i++)
    {
        if (g_activeSequencer->TestAddress (i * SEQUENCER_MEMORY))
            size = i * SEQUENCER_MEMORY + SEQUENCER_MEMORY;
    }
    ... spr114555_droth */

    //  spr114555_droth  allow maximum memory when tester not present (simulation)
    int size = SEQUENCER_ADDRESS; 
    if ( StiIDriver::OemTesterPresent() ) 
    {
        for (i = 1 ; i < SEQUENCER_ADDRESS / SEQUENCER_MEMORY ; i++)
        {
            if (g_activeSequencer->TestAddress (i * SEQUENCER_MEMORY))
                size = i * SEQUENCER_MEMORY + SEQUENCER_MEMORY;
        }
    }
    // ... spr114555_droth
    
    g_sequencerMemSize = size;
    return size;
}

void SeqStartRecording (const char* sequence)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqStartRecording(sequence);

    if (g_sequenceBeingRecorded == NULL)
    {
        { 
            using namespace LTXC;
            // Assure all HWBackground activity is completed before recording starts.
            Cosmos::MicroSecDelay bgTimeOut(50000); // Timeout of 50mSec.
            if (!CommonSys::HwBackground::WaitForActivity(bgTimeOut)) {
                std::string seqName;
                if (sequence == 0) seqName="<null>";
                else if (sequence[0] == 0) seqName="<empty>";
                else seqName = sequence;
                std::cout<<"XSeries::SeqStartRecording: Name="<<seqName
                         <<", HwBackground::WaitForActivity timed out. TimeOut=0.05 Sec"<<std::endl;
            }
        }
        
        g_sequenceBeingRecorded = new StiBusSequence;
        if (sequence)
        {
            if (! SetupSequenceRegisterShadow())
                TraceSeqApi("SeqStartRecording: Sequence shadow setup failure");
            g_sequenceList.RemoveSequence(sequence);
            g_sequenceBeingRecorded->SetName (sequence);
            g_sequenceBeingRecorded->SetScratch(FALSE);
        }
    }
    else
    {
        TraceSeqApi("SeqStartRecording: Sequence already being recorded");
    }
}


void StiBusSequence::SetBoardHs(UINT slot, char* data)
{
	if (m_boardHardwareStatus[slot]) 
		delete[] m_boardHardwareStatus[slot];

	m_boardHardwareStatus[slot] = data;
}

UINT SeqEndRecording (void)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqEndRecording();

    UINT handle = 0;
    if (g_sequenceBeingRecorded)
    {
        g_sequenceBeingRecorded->Type2(0x0000007F);
        if (g_sequenceBeingRecorded->IsValid())
        {
            handle = LoadSequence(g_sequenceBeingRecorded);
            if (handle)
			{
				int i;
				StiTestHeadBoard* board;
				for (i=0;i<OEM_TOTAL_SLOTS;i++) 
				{
					board = GetTestHeadBoard (i);
					if (board) 
						g_sequenceBeingRecorded->SetBoardHs(i, board->GetSequenceHs());
					else
						g_sequenceBeingRecorded->SetBoardHs(i, NULL);
				}
	            g_sequenceList.AddSequence(g_sequenceBeingRecorded);
			}
			else
			{
	            delete g_sequenceBeingRecorded;
	            g_sequenceBeingRecorded = NULL;
			}
        }
		else
        {
            delete g_sequenceBeingRecorded;
	        g_sequenceBeingRecorded = NULL;
	        TraceSeqApi("SeqEndRecording: Faulted sequence not saved");
        }
        RemoveSequenceRegisterShadow();
        g_sequenceBeingRecorded = NULL;
    }
    else
    {
        TraceSeqApi("SeqEndRecording: Sequence not being recorded");
    }
    return handle;
}

void SeqClear (void)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqClear();

    g_totalLength = 0;
    g_sequenceList.ClearAndDestroy();
}

void SequenceWrite (USHORT box, USHORT module, UINT pinAddress, STEPREG data)
{
	if (SequencerMapper::isPhoenix())
		return SequencerMapper::SequenceWrite(box, module, pinAddress, data);

	UINT command = 0;
	if (pinAddress <= 0xFFFF) // must be SBI address
	{
		command = (box << 4) + module;
	}
	else
	{ // Must be SSBI address
		command = pinAddress >> 16;
	}
	UINT ad	     = (pinAddress << 16) + data;
	g_sequenceBeingRecorded->Type1 (command, ad);
}

void FaultSequence ()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::FaultSequence();

    if (g_sequenceBeingRecorded)
    {
        TraceSeqApi("Register read (or other illegal operation) attempted during sequence recording.");
        g_sequenceBeingRecorded->Invalidate();
    }
}

void SeqWait (double time)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqWait(time);

    if (g_sequenceBeingRecorded)
    {
        if ((! g_sequenceBeingRecorded->IsLastCommandType1()) &&
            (g_activeSequencer->GetBusType() == STEPBUS_1))
            SequenceWrite(0x0F, 0, 0, 0);
        g_sequenceBeingRecorded->Type1Delay(MakeSequenceTime(time));
    }
    else
    {
        TraceSeqApi("SeqWait: Sequence not being recorded");
    }
}

void SeqStartTimer (SEQUENCER_TIMER timer, double time)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqStartTimer(timer, time);

    if (g_sequenceBeingRecorded)
    {
        UINT command = timer + 1;
        command |= MakeSequenceTime (time);
        g_sequenceBeingRecorded->Type2(command);
    }
    else
    {
        TraceSeqApi("SeqStartTimer: Sequence not being recorded");
    }
}

void SeqWaitForTimer (SEQUENCER_TIMER timer)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqWaitForTimer(timer);

    if (g_sequenceBeingRecorded)
    {
        UINT command = timer + 3;
        g_sequenceBeingRecorded->Type2(command);
    }
    else
    {
        TraceSeqApi("SeqWaitForTimer: Sequence not being recorded");
    }
}

void SeqSetExternalTrigger (SYNCBUS_LINE trigger)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqSetExternalTrigger(trigger);

    if (g_sequenceBeingRecorded)
    {
        UINT command = 0x00000100 << trigger;
        command += 5;
        if (g_activeSequencer->GetBusType() == STEPBUS_2)
            command += 4;   // command 9 GSBT
        g_sequenceBeingRecorded->Type2(command);
    }
    else
    {
        g_activeSequencer->SetExternalTrigger(trigger);
    }
}

void SeqResetExternalTrigger(SYNCBUS_LINE trigger)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqResetExternalTrigger(trigger);

    if (g_sequenceBeingRecorded)
    {
        UINT command = 0x00000100 << trigger;
        command += 6;
        g_sequenceBeingRecorded->Type2(command);
    }
    else
    {
        g_activeSequencer->ResetExternalTrigger(trigger);
    }
}

ULONG SeqReadExternalTrigger()
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqReadExternalTrigger();

    return g_activeSequencer->ReadExternalTrigger();
}

void SeqWaitForExternalTrigger(SYNCBUS_LINE trigger, double timeout)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqWaitForExternalTrigger(trigger, timeout);

    if (g_sequenceBeingRecorded)
    {
        SeqStartTimer(SEQ_TIMER_2, timeout);
        UINT command = 8;
        g_sequenceBeingRecorded->Type2(command);
        if (g_activeSequencer->GetBusType() == STEPBUS_1)
        {
            command = 0x00000100 << trigger;
            command += 7;
        }
        else if (g_activeSequencer->GetBusType() == STEPBUS_2)
        {
            command = trigger << 8;
            command += 0x0A;
        }
        g_sequenceBeingRecorded->Type2(command);
    }
    else
    {
        TraceSeqApi("SeqWaitForExternalTrigger: Sequence not being recorded");
    }
}

void SeqMakeMeasureTag (UINT slot, UINT tag)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqMakeMeasureTag(slot, tag);

    g_sequenceBeingRecorded->MakeMeasureTag(slot, tag);
}

void SeqIncrementMeasureTag (UINT slot)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqIncrementMeasureTag(slot);

    g_sequenceBeingRecorded->IncrementMeasureTag(slot);
}

static void TraceSequence (UINT sequence)
{
//-----------------------------------------------------------------------------
// Trace all I/O to the step bus for this driver.  Takes the place of a logic analyzer.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
    UINT* commandPtr = g_sequencerMemoryShadow + (sequence & 0x0003FFFF);
    g_activeSequencer->TraceSequence (commandPtr);
    return;
    if (g_messageList)
    {
        StiMessageList& messageList = *g_messageList;
        if (messageList.GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
            char* messageText = new char[512];
            message.SetObjectId ("Sequencer");
            message.SetModule   ("Step Bus I/O");
            message.SetType     (MESSAGE_TYPE_STEPBUS);

            UINT* commandPtr = g_sequencerMemoryShadow + (sequence & 0x0003FFFF);
            UINT boxModule;
            STEPREG address;
            STEPREG data;
            UINT delay;
            while (*commandPtr != 0x8000007F)
            {
                if ((*commandPtr & 0x80000000) == 0x00000000)
                {   // Type 1
                    boxModule = *commandPtr++;
                    if ((boxModule & 0x000000F0) == 0x000000F0)
                    {   // Box 15 only.
                        address = *commandPtr >> 16;
                        data    = *commandPtr & 0x0000FFFF;
                        delay   = (boxModule & 0x7FFFFF00) >> 8;
                        sprintf (messageText, "Sequencer write, at address 0X%04X, with data 0X%04X, delay 0X%08X.", address, data, delay);
                        message.SetMessage(messageText);
                        messageList.AddMessage(message);
                    }
                }
                commandPtr++;
            }
            delete[] messageText;
        }
    }
}

static void RunSequenceThroughShadow (UINT sequence)
{
    UINT* commandPtr = g_sequencerMemoryShadow + (sequence & 0x0003FFFF);
    g_activeSequencer->RunSequenceThroughShadow(commandPtr);
    return;
    if (g_activeSequencer->GetBusType() == STEPBUS_2)
        return;
    UINT boxModule;
    STEPREG address;
    STEPREG data;
    UINT slot;
    while (*commandPtr != 0x8000007F)
    {
        if ((*commandPtr & 0x80000000) == 0x00000000)
        {   // Type 1
            boxModule = (*commandPtr++ & 0x000000F0);
            if (boxModule == 0x000000F0)
            {   // Box 15 only.
                address = *commandPtr >> 16;
                data    = *commandPtr & 0x0000FFFF;
                slot    = address >> 9;
                address &= 0x01FF;
                ShadowRegister(slot, address, data);
            }
        }
        commandPtr++;
    }
}

BOOL SeqStartHandle (UINT sequence)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqStartHandle(sequence);

    BOOL success = TRUE;
    if ((sequence & SEQ_HANDLE_PREFIX) == SEQ_HANDLE_PREFIX)
    {
#ifndef WIN32
        HWBusSemaphore sem;				// protect against TPA
#endif
        { 
            using namespace LTXC;
            // Assure all HWBackground activity is completed before starting playback.
            Cosmos::MicroSecDelay bgTimeOut(50000); // Timeout of 50mSec.
            if (!CommonSys::HwBackground::WaitForActivity(bgTimeOut)) 
                std::cout<<"XSeries::StartSequence:"
                         <<" HwBackground::WaitForActivity timed out. TimeOut=0.05 Sec"<<std::endl;
        }
        
        g_sequencerRunning = TRUE;
        g_activeSequencer->StartSequence(sequence);
        RunSequenceThroughShadow        (sequence);
        g_sequenceList.MoveMeasureTags  (sequence); //This needs to happen before SyncBoardHs is called
		g_sequenceList.SyncBoardHs  	(sequence);
        TraceSequence                   (sequence);
    }
    else
    {
        TraceSeqApi("SeqStart: Invalid Handle");
        success = FALSE;
    }
    return success;
}

BOOL SeqStart (const char* sequence)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqStart(sequence);

    UINT handle = g_sequenceList.GetHandle(sequence);
    if (handle)
        return SeqStartHandle(handle);
    return FALSE;
}


UINT SeqFastWaitFor (double timeOut)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqFastWaitFor(timeOut);

    ULONG returnCode = g_activeSequencer->FastWaitForSequencer(timeOut);
    g_sequencerRunning = FALSE;
    return returnCode;
}

UINT SeqWaitFor (double timeOut)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqWaitFor(timeOut);

    ULONG returnCode = g_activeSequencer->WaitForSequencer(timeOut);
   //SeqAbort();		//Should check for access violation SPR119628  moved this to FastWaitForSequencer 
    g_sequencerRunning = FALSE;
    return returnCode;
}

BOOL SeqAbort (void)
{
    if (SequencerMapper::isPhoenix())
	return SequencerMapper::SeqAbort();

    g_activeSequencer->Abort ();
    g_sequencerRunning = FALSE;
    return TRUE;
}

void SeqDeleteHandle (UINT sequence)
{
    if (SequencerMapper::isPhoenix())
        SequencerMapper::SeqDeleteHandle(sequence); // for Phoenix data sequencer
}
