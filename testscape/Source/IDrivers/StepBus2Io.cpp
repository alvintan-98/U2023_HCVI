/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O for StepBus1 only.
//-----------------------------------------------------------------------------

#include "StepBusIo.h"
#include "hssbox.h"
#include <unistd.h>
/* Macro replacement for usleep() is MT-Safe */
#define USLEEP_TO_NANO(usecs) {struct timespec ndelay; ndelay.tv_sec=(usecs)/1000000;ndelay.tv_nsec=((usecs) % 1000000) *1000; nanosleep(&ndelay,NULL); } 

#include "TraceMessage.h"

extern StiMessageList* g_messageList;
extern void TraceInitialization (const char* message, TRACE_MESSAGE_TYPE type = MESSAGE_TYPE_WARNING);

#define SBA_ID_REG          0x0200
#define SBB_ID_REG          0x0000
#define SSBI_ID_REG         0x0000

#define SSBI_BD_BCNT_H          0x0008
#define SSBI_BD_BCNT_L          0x000A

#define SSBI_RTFIFO_Q           0x6000
#define SSBI_RTFIFO_R           0x6002
#define SSBI_RB_ADDR_H          0x6004
#define SSBI_RB_ADDR_L          0x6006

#define STEPBUS1_ADDRESS_START  0x00010000
#define REGISTER_ADDRESS_SPACE  0x00080000  // All 32 cages.

#include <time.h>
BOOL StiStepBus2::InitializeIO ()
{
	m_hssBox = &hssinterface::get().getBigBox();
    return TRUE;
}

BOOL StiStepBus2::BusFault()
{
    BOOL busFaulted = FALSE;
    STEPREG ssbaId = 0;
    STEPREG ssbiId = 0;
    STEPREG sbbId  = 0;
    {
        ReadSsbiRegister(SSBI_ID_REG, &ssbiId);
        ReadRegister    (SBA_ID_REG,  &ssbaId);
        ReadRegister    (SBB_ID_REG,  &sbbId);
        ReadRegister    (SBA_ID_REG,  &ssbaId); // First register read after power up fails.
        ReadRegister    (SBB_ID_REG,  &sbbId);  // This covers up the problem.
        busFaulted = (ssbaId == 0xDEAD || ssbiId == 0xDEAD || sbbId == 0xDEAD);
    }
    return busFaulted;
}
BOOL StiStepBus2::BusIsDead (STEPREG reg)
{
    return reg == 0xDEAD;
}

ULONG StiStepBus2::WriteRegister (UINT offset, STEPREG data)
{
//-----------------------------------------------------------------------------
// Step bus writes with to SSBA space (cages 1 - 8).
//-----------------------------------------------------------------------------
    if (offset < REGISTER_ADDRESS_SPACE)
        m_hssBox->poke(offset << 1, data);
    return 0;
}

ULONG StiStepBus2::ReadRegister (UINT offset, STEPREG *data, BOOL doPreRead)
{
//-----------------------------------------------------------------------------
// Step bus writes with to SSBA space (cages 1 - 8).
// StepBus2 0x00000000 - 0x0000FFFF
// StepBus1 0x00010000 - 0x0001FFFF
//-----------------------------------------------------------------------------
    if (offset >= REGISTER_ADDRESS_SPACE)
    {
        *data = 0;
        return FALSE;
    }
    if (doPreRead && offset >= STEPBUS1_ADDRESS_START)
        m_hssBox->peek(offset << 1, *data);
    m_hssBox->peek(offset << 1, *data);
    return 0;
}

ULONG StiStepBus2::WriteBlock (UINT offset, UINT count, STEPREG *data, UINT inc)
{   // Simulated
	STEPREG dataElement;
    while (count--)
    {	
		if (inc)
			dataElement = *data++;
		else
			dataElement = *data;

		m_hssBox->poke(offset << 1, dataElement);
		
    }
    return 0;
}

ULONG StiStepBus2::ReadBlock (UINT offset, UINT count, STEPREG *data)
{   // Simulated
    STEPREG dataElement;
    while (count--)
    {
        m_hssBox->peek(offset << 1, dataElement);
        *data++ = dataElement;
    }
    return 0;
}

ULONG StiStepBus2::ReadBurst (UINT offset, UINT count, STEPREG *data)
{   // Should never get here.  Should be using configDriver dmaRead interface thru StepBus2TestBus adapter.
    // Do simulation if we do get here.
    return ReadBlock(offset, count, data);
}

static double _gethrtime()
{
#if defined Linux
 struct timespec ts;
 clock_gettime(CLOCK_REALTIME, &ts);
 return ((double)ts.tv_sec)*1000000000+ts.tv_nsec;
#else
 return gethrtime();
#endif 
}


static void WaitXTime (UINT us)
{   // Cloned from tc_us_delay()
    if (us > 1000000)
    {
        USLEEP_TO_NANO (us);
    }
    else
    {
        signed int ns = (signed int)( us * 1000.0 );
        {
            double tStart = _gethrtime();
            double tEnd = tStart + ns;
            while ( _gethrtime() < tEnd )
                ;
        }
    }
}

void StiStepBus2::StiWait (UINT uSec)
{
    WaitXTime(uSec);
}

// This is the original WaitForBoxWrite() design (not for PHX)
// The second parameter was always CAGE_0 and was removed in UOP
void StiStepBus2::WaitWithBoxWrite (UINT uSec)
{
    UINT ssbaSlot = 1;
	::WriteRegister(ssbaSlot, 0x84, 0);     // SSBA_SYNC
	::WriteRegister(ssbaSlot, 0x84, 0);     // SSBA_SYNC
	for (unsigned int j = 0 ; j < uSec ; j++) {
		WriteSsbiRegister(SSBI_DELAY, 0);   // SSBI_DELAY
	}
}; // end StiStepBus2::WaitWithBoxWrite()

// This is for real Stepbus backplanes (DX,CX,LX,MX,MX20C,EX,etc)
// It does not work on PHX
void StiStepBus2::WaitWithSlotWrite (UINT uSec, UINT /*slot*/)
{
	WaitWithBoxWrite(uSec);
}

ULONG StiStepBus2::WriteSsbiRegister(UINT offset, STEPREG data)
{
//-----------------------------------------------------------------------------
// Step bus writes with to SSBI space (cage 31).
//-----------------------------------------------------------------------------
    m_hssBox->poke(offset + 0x000F8000, data);
    return 0;
}

ULONG StiStepBus2::ReadSsbiRegister(UINT offset, STEPREG *data)
{
//-----------------------------------------------------------------------------
// Step bus reads with to SSBI space (cage 31).
//-----------------------------------------------------------------------------
    m_hssBox->peek(offset + 0x000F8000, *data);
    return 0;
}

BOOL StiStepBus2::EnableHugeBus()
{
    hssinterface::get().enableHugeBox();
    return TRUE;
}

ULONG StiStepBus2::SequencerRegisterWrite (UINT offset, UINT data)
{
    STEPREG high = (STEPREG) (data >> 16);
    STEPREG low  = (STEPREG) (data & 0xFFFFFFFF);
    WriteSsbiRegister (offset,    high);
    WriteSsbiRegister (offset + 2, low);
    return 0;
}

ULONG StiStepBus2::SequencerRegisterRead (UINT offset, UINT *data)
{
    STEPREG high(0);
    STEPREG low(0);
    ReadSsbiRegister (offset,    &high);
    ReadSsbiRegister (offset + 2, &low);
    *data = (high << 16) + low;
    return 0;
}

ULONG StiStepBus2::SequencerRegisterWrite (UINT offset, STEPREG data)
{
    WriteSsbiRegister (offset, data);
    return 0;
}

ULONG StiStepBus2::SequencerRegisterRead (UINT offset, STEPREG *data)
{
    ReadSsbiRegister (offset, data);
    return 0;
}

ULONG StiStepBus2::WaitForSequencer (int timeout)
{
    return 1;//StiWaitForSequencer(timeout);
}

CX_BUS_TYPE StiStepBus2::GetStepBusType(void)
{
    return STEPBUS_2;
}

BOOL StiStepBus2::RealTimeQueueAvailable()
{
    return TRUE;
}

ULONG StiStepBus2::HoldStepBusQueue (BOOL hold)
{
	// Use to enable/disable the real time queue.
    if (hold) WriteSsbiRegister (SSBI_RTFIFO_Q, 0x0000);
    else      WriteSsbiRegister (SSBI_RTFIFO_R, 0x0000);
    return 0;
}
