/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Sequencer register map for StepBus1 only.
//-----------------------------------------------------------------------------

#include "Sequencer.h"

#include "TraceMessage.h"
extern StiMessageList* g_messageList;

#define SBI_SEQR_RESET_REG      0x0000
#define SBI_SEQR_INTERRUPT_REG  0x0008
#define SBI_SEQR_COMMAND_REG    0x000C
#define SBI_SEQR_ABORT_REG      0x0010
#define SBI_SEQR_STATUS_REG     0x0014
#define SBI_SEQR_ADDRESS_REG    0x0200
#define SBI_SEQR_SET_TRIG_REG   0x0210
#define SBI_SEQR_RESET_TRIG_REG 0x0214
#define SBI_SEQR_READ_TRIG_REG  0x0218
#define SBI_SEQR_DATA_REG       0x0400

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

StiSequencer1::StiSequencer1()
{
    m_busType = STEPBUS_1;
}

void StiSequencer1::LoadSequence (StiBusSequence* sequence)
{
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, sequence->GetSequenceStartAddr());
    for (UINT i = 0 ; i < sequence->GetLength() ; i ++)
        SequencerRegisterWrite32(SBI_SEQR_DATA_REG, sequence->GetSequenceWord(i));
}

BOOL StiSequencer1::TestAddress (UINT address)
{
//-----------------------------------------------------------------------------
// Check for alising of given address with address 0.
// Destructive test.
//-----------------------------------------------------------------------------
    BOOL valid = FALSE;
    UINT data1, data2;
    
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, 0x00000000);
    SequencerRegisterWrite32(SBI_SEQR_DATA_REG,	   0xFFFFFFFF);
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, address);
    SequencerRegisterWrite32(SBI_SEQR_DATA_REG,	   0x00000000);
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, 0x00000000);
    SequencerRegisterRead32 (SBI_SEQR_DATA_REG,	   &data1);

    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, 0x00000000);
    SequencerRegisterWrite32(SBI_SEQR_DATA_REG,    0x00000000);
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, address);
    SequencerRegisterWrite32(SBI_SEQR_DATA_REG,	   0xFFFFFFFF);
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, 0x00000000);
    SequencerRegisterRead32 (SBI_SEQR_DATA_REG,	   &data2);

    valid = (data1 == 0xFFFFFFFF) && (data2 == 0x00000000);
    return valid;
}

void StiSequencer1::StartSequence (UINT address)
{
    SequencerRegisterWrite32(SBI_SEQR_ADDRESS_REG, address & 0x0003FFFF);
    SequencerRegisterWrite32(SBI_SEQR_COMMAND_REG, 0x00000001);
}

void StiSequencer1::Abort ()
{
    SequencerRegisterWrite32(SBI_SEQR_ABORT_REG, 0x00000000);
    SequencerRegisterWrite32(SBI_SEQR_RESET_REG, 0x00000002);	// Needed to abort timeout timer 2.
    SequencerRegisterWrite32(SBI_SEQR_RESET_REG, 0x00000000);
}

ULONG StiSequencer1::WaitForSequencer (double timeout)
{
    ULONG returnCode = ::WaitForSequencer((DWORD) (timeout * 1000.0));
	if (returnCode == STI_SEQ_ACCESS_VIOLATION)
        TraceSeqApi("SeqWaitFor: Access violation during sequence execution");
	else if (returnCode == STI_SEQ_TRIGGER_TIMEOUT)
        TraceSeqApi("SeqWaitFor: Timeout occurred while sequence waited for external trigger");
	else if (returnCode == STI_SEQ_TIMEOUT)
        TraceSeqApi("SeqWaitFor: Timeout occurred waiting for sequence to end.");
	else if (returnCode != STI_SUCCESFULL)
	{
	    UINT  reg = 0x00000001;
		time_t timebuffer, timeF1,timeF2;
		time( &timebuffer );
		timeF1 = timebuffer;

		while (true) {
			SequencerRegisterRead32(SBI_SEQR_STATUS_REG, &reg);

			if (reg & 0x00000001) {
				time( &timebuffer );
				timeF2 = timebuffer;
		
				if ((timeF2 - timeF1) > timeout) {
					returnCode = STI_SEQ_TIMEOUT;
                    TraceSeqApi("SeqWaitFor: Timeout occurred while sequence waited for external trigger (Polled)");
					break;
				}

			} 
			else {
				returnCode = STI_SUCCESFULL;
				break;
			}
		}
	}
    return returnCode;
}

ULONG StiSequencer1::FastWaitForSequencer (double timeout)
{
	UINT reg = 0x00000001;
	while (reg & 0x00000001)
		SequencerRegisterRead32(SBI_SEQR_STATUS_REG, &reg);
    return STI_SUCCESFULL;
}

void StiSequencer1::SetExternalTrigger (SYNCBUS_LINE trigger)
{
    SequencerRegisterWrite32(SBI_SEQR_SET_TRIG_REG, 0x00000100 << trigger);
}

void StiSequencer1::ResetExternalTrigger(SYNCBUS_LINE trigger)
{
    SequencerRegisterWrite32(SBI_SEQR_RESET_TRIG_REG, 0x00000100 << trigger);
}

ULONG StiSequencer1::ReadExternalTrigger()
{
    UINT trigger;
    SequencerRegisterRead32 (SBI_SEQR_READ_TRIG_REG, &trigger);
    return trigger;
}

void StiSequencer1::RunSequenceThroughShadow (UINT* commandPtr)
{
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

void StiSequencer1::TraceSequence (UINT* commandPtr)
{
//-----------------------------------------------------------------------------
// Trace all I/O to the step bus for this driver.  Takes the place of a logic analyzer.
// This level of traces must be specifically actived in the test program.
// The number of message generated can be excessive and will affect performance.
// Typically used for instrument driver debug.
//-----------------------------------------------------------------------------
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

