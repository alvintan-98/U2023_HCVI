/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Sequencer register map for StepBus1 only.
//-----------------------------------------------------------------------------

#include "Sequencer.h"
#include "testerbus/manager/TesterBusIf.h"

#include "TraceMessage.h"
extern StiMessageList* g_messageList;

#define SSBI_BD_IRQEN           0x0004
#define SSBI_BD_IRQ             0x0006
#define SSBI_SEQ_CSR            0x2000
#define SSBI_SEQ_ABORT          0x2002
#define SSBI_SEQ_ADDR_H         0x2004
#define SSBI_SEQ_DATA_H         0x2008
#define SSBI_SEQ_DATA_P         0x200C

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

StiSequencer2::StiSequencer2()
{
    m_busType = STEPBUS_2;
}

void StiSequencer2::LoadSequence (StiBusSequence* sequence)
{
    SequencerRegisterWrite32(SSBI_SEQ_ADDR_H, sequence->GetSequenceStartAddr());
    for (UINT i = 0 ; i < sequence->GetLength() ; i ++)
    {
        SequencerRegisterWrite32(SSBI_SEQ_DATA_H, sequence->GetSequenceWord(i++));
        SequencerRegisterWrite16(SSBI_SEQ_DATA_P, sequence->GetSequenceWord(i));
    }
}

void StiSequencer2::StartSequence (UINT address)
{

    //added for SPR1199628 cleaning up at start seq
    SequencerRegisterWrite16(SSBI_BD_IRQEN, 0x00);	
    SequencerRegisterWrite16(SSBI_BD_IRQ, 0x38);	
    SequencerRegisterWrite16(SSBI_BD_IRQEN, 0x38);

    SequencerRegisterWrite32(SSBI_SEQ_ADDR_H, address & 0x0003FFFF);
    SequencerRegisterWrite16(SSBI_SEQ_CSR, 0x0001);

}

void StiSequencer2::Abort ()
{
    SequencerRegisterWrite16(SSBI_SEQ_ABORT, 0x0000);
}

ULONG StiSequencer2::WaitForSequencer (double timeout)
{
    return FastWaitForSequencer (timeout);
    ULONG returnCode = ::WaitForSequencer((DWORD) (timeout * 1000.0));
	if (returnCode == STI_SEQ_ACCESS_VIOLATION)
        TraceSeqApi("SeqWaitFor: Access violation during sequence execution");
	else if (returnCode == STI_SEQ_TRIGGER_TIMEOUT)
        TraceSeqApi("SeqWaitFor: Timeout occurred while sequence waited for external trigger");
	else if (returnCode == STI_SEQ_TIMEOUT)
        TraceSeqApi("SeqWaitFor: Timeout occurred waiting for sequence to end.");
	else if (returnCode != STI_SUCCESFULL)
	{
	    STEPREG reg = 0x00000001;
		time_t timebuffer, timeF1,timeF2;
		time( &timebuffer );
		timeF1 = timebuffer;

		while (true) {
			SequencerRegisterRead16(SSBI_SEQ_CSR, &reg);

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

ULONG StiSequencer2::FastWaitForSequencer (double timeout)
{
    STEPREG reg = 0x00000001;

    if (LTXC::Core::TesterBusIf::isSimMode()) {
        SequencerRegisterRead16(SSBI_BD_IRQ, &reg); // Do read so simTrace has accurate trace even in simulation mode.
        return STI_SUCCESFULL;
    }
    struct timeval timeF1, timeF2;
    gettimeofday(&timeF1, NULL); 
    timeF2 = timeF1;
    double startTime = timeF1.tv_sec+(timeF1.tv_usec/1000000.0);
    double lapseTime;
    
    while ((lapseTime = timeF2.tv_sec+(timeF2.tv_usec/1000000.0) - startTime )< timeout) {
      gettimeofday(&timeF2, NULL);		
      SequencerRegisterRead16(SSBI_BD_IRQ, &reg);
      if((reg & 0x38) == 0x10) 
	break;	  	
    }	

    SequencerRegisterRead16(SSBI_BD_IRQ, &reg);
    if((reg & 0x20)){
      TraceSeqApi ("TIMEOUT! while waiting for sequencer trigger input");
      if(IsSeqRunning()) 
	SeqAbort();  //an error occured lets abort
      return STI_SEQ_TRIGGER_TIMEOUT;	  
    }
    if((reg & 0x8)){
      TraceSeqApi ("ACCESS VIOLATION while sequencer running");
      if(IsSeqRunning()) 
	SeqAbort();  //an error occured lets abort
      return STI_SEQ_ACCESS_VIOLATION;	  
    }
    if((reg & 0x38) == 0x10){
    return STI_SUCCESFULL;
    }
    
    TraceSeqApi ("TIMEOUT! while waiting for sequencer to finish");
    if(IsSeqRunning()) 
      SeqAbort();  //an error occured lets abort
    return STI_SEQ_TIMEOUT;

}

void StiSequencer2::RunSequenceThroughShadow (UINT* commandPtr)
{
    UINT addressAndData;
    UINT typeCage;
    STEPREG address;
    STEPREG data;
    UINT slot;

    addressAndData = *commandPtr++;
    typeCage = *commandPtr++;
    while (addressAndData != 0x0000007F || typeCage != 0x00000008)
    {
        if ((typeCage & 0x00000008) == 0x00000000)
        {   // Type 1
            address = addressAndData >> 16;
            data    = addressAndData & 0x0000FFFF;
            slot    = address >> 9;
            address &= 0x01FF;
            ShadowRegister(slot, address, data);
        }
        addressAndData = *commandPtr++;
        typeCage = *commandPtr++;
    }
}

void StiSequencer2::TraceSequence (UINT* commandPtr)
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

            UINT addressAndData;
            UINT typeCage;
            STEPREG address;
            STEPREG data;

            addressAndData = *commandPtr++;
            typeCage = *commandPtr++;
            while (addressAndData != 0x0000007F || typeCage != 0x00000008)
            {
                if ((typeCage & 0x00000008) == 0x00000000)
                {   // Type 1
                    address = addressAndData >> 16;
                    data    = addressAndData & 0x0000FFFF;
                    sprintf (messageText, "Sequencer write, at address 0X%04X, with data 0X%04X.", address, data);
                    message.SetMessage(messageText);
                    messageList.AddMessage(message);
                }
                else
                {   // Type 2
                    data    = addressAndData >> 8;
                    address = addressAndData & 0x000000FF;
                    sprintf (messageText, "Sequencer command 0X%04X, with data 0X%04X.", address, data);
                    message.SetMessage(messageText);
                    messageList.AddMessage(message);
                }
                addressAndData = *commandPtr++;
                typeCage = *commandPtr++;
            }
            delete[] messageText;
        }
    }
}
