//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Board Support information.
// This module is used to manage AwgHs board configuration, calibration, and 
// status information.
// 
// Board classes bridge driver supported calibration functions, shadowing and
// hardware status with the test exec.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "GOemTester.h"
#include "AwgHsBoard.h"

#define AWGHS_BOARD_VERSION 1
#define P(p)						AWGHS_ZERO_BASED_PIN(p)


//---------------------------------------------------------------------------
// Hardware Shadow Member Methods
//---------------------------------------------------------------------------

StiAwgHsShadow::StiAwgHsShadow ()
{
    m_hs = NULL;
    m_altHs.m_key = AWGHS_HS_KEY;
    // Initialize hardware status stucture in m_altHs.
}

StiAwgHsShadow::StiAwgHsShadow (const StiAwgHsShadow& source)
{
    *this = source;
}

StiAwgHsShadow& StiAwgHsShadow::operator = (const StiAwgHsShadow& source)
{
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiAwgHsShadow::~StiAwgHsShadow ()
{
}

void StiAwgHsShadow::SetTestState (UINT pin, AwgHsChannelState* testState)
{
    m_testState = testState;
}

AwgHsHardwareStatus* StiAwgHsShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannel
//---------------------------------------------------------------------------------------------------------------------
const AwgHsChannelState& StiAwgHsShadow::GetChannel(UINT pin) const
{
    if (m_hs)
    {
        if (m_testState /*&& pin == m_testPin*/)
            return *m_testState;
        else
            return m_hs->channelStatus[pin];
    }
    else 
        return m_altHs.channelStatus[pin];
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannelPtr
//---------------------------------------------------------------------------------------------------------------------
AwgHsChannelState* StiAwgHsShadow::GetChannelPtr(UINT pin)
{
    AwgHsChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
    {
        chs = &m_hs->channelStatus[pin];
        if (m_testState /*&& pin == m_testPin*/)
            chs = m_testState;
    }
    return chs;
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannelState
//---------------------------------------------------------------------------------------------------------------------
const AwgHsChannelState& StiAwgHsShadow::GetChannelState(UINT pin)
{
    AwgHsChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return *chs;
}

//---------------------------------------------------------------------------------------------------------------------
// GetChannelStatePtr
//---------------------------------------------------------------------------------------------------------------------
AwgHsChannelState* StiAwgHsShadow::GetChannelStatePtr(UINT pin)
{
    AwgHsChannelState* chs = &m_altHs.channelStatus[pin];
    if (m_hs)
        chs = &m_hs->channelStatus[pin];
    return chs;
}

BOOL StiAwgHsShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == AWGHS_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiAwgHsShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (AwgHsHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

//-------------------------
// "SET" shadow functions
//-------------------------
void StiAwgHsShadow::SetClockFreq (double freq)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    hs->awgHsStatus.clockFreq = freq;
    hs->channelStatus[ 0 ].clockFreq = freq;
    hs->channelStatus[ 1 ].clockFreq = freq;
}

void StiAwgHsShadow::SetSelectedClock (AWGHS_CLKSEL clkSel)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.clockSelect = clkSel;
    hs->channelStatus[ 0 ].clockSelect = clkSel;
    hs->channelStatus[ 1 ].clockSelect = clkSel;

	switch( clkSel )
	{
		case AWGHS_CLKSEL_NONE 		 :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_NONE;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_NONE;
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_NONE;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_NONE;
			break;

		case AWGHS_CLKSEL_EXT_SYS	 :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_EXT_SYS;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_EXT_SYS;
			break;

		case AWGHS_CLKSEL_EXT_DUT	 :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_EXT_DUT;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_EXT_DUT;
			break;

		case AWGHS_CLKSEL_REF_DUT	 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_DUT;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_DUT;
			break;

		case AWGHS_CLKSEL_REF_DDS	 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_DDS;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_DDS;
			break;

		case AWGHS_CLKSEL_REF_SYNC_1 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_1;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_1;
			break;

		case AWGHS_CLKSEL_REF_SYNC_2 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_2;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_2;
			break;

		case AWGHS_CLKSEL_REF_SYNC_3 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_3;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_3;
			break;

		case AWGHS_CLKSEL_REF_SYNC_4 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_4;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_4;
			break;

		case AWGHS_CLKSEL_REF_SYNC_5 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_5;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_5;
			break;

		case AWGHS_CLKSEL_REF_SYNC_6 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_6;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_6;
			break;

		case AWGHS_CLKSEL_REF_SYNC_7 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_7;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_7;
			break;

		case AWGHS_CLKSEL_REF_SYNC_8 :
			hs->channelStatus[ 0 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_8;
			hs->channelStatus[ 1 ].refClockSelect = AWGHS_REF_CLK_REF_SYNC_8;
			break;

		case AWGHS_CLKSEL_FIXED_100M :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_FIXED_100M;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_FIXED_100M;
			break;

		case AWGHS_CLKSEL_FIXED_80M  :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_FIXED_80M;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_FIXED_80M;
			break;

		case AWGHS_CLKSEL_FIXED_66M  :
			hs->channelStatus[ 0 ].intClockSelect = AWGHS_INT_CLK_FIXED_66M;
			hs->channelStatus[ 1 ].intClockSelect = AWGHS_INT_CLK_FIXED_66M;
			break;

		default : 
			break;
	}
}

void StiAwgHsShadow::SetRange  (UINT pin, AWGHS_RANGE range)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].range = range;
}

void StiAwgHsShadow::SetConnection (UINT pin, AWGHS_CONN_TYPE connection)
{
    AwgHsHardwareStatus* hs = &m_altHs;

    if (m_hs)
        hs = m_hs;

	if (connection < AWGHS_CONN_COAX_SYS)
		hs->channelStatus[P(pin)].connection = connection;
	else if (connection == AWGHS_CONN_COAX_SYS)
		hs->channelStatus[P(pin)].sysCoaxConnected = TRUE;
	else if (connection == AWGHS_CONN_COAX_USR)
		hs->channelStatus[P(pin)].usrCoaxConnected = TRUE;
	else if (connection == AWGHS_CONN_NONE)
	{
		hs->channelStatus[P(pin)].sysCoaxConnected = FALSE;
		hs->channelStatus[P(pin)].usrCoaxConnected = FALSE;
		hs->channelStatus[P(pin)].connection = connection;
	}
	for ( int relay = AWGHS_DUT_A_POS; relay < AWGHS_NUM_OUTPUTS; relay++ )
	{
		hs->channelStatus[ P(pin) ].outputRelays[ relay ] = AWGHS_RELAY_OPEN;
	}

	switch ( hs->channelStatus[P(pin)].connection )
	{
		case	AWGHS_CONN_DUT_SE_P_A	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_A_POS ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_DUT_SE_N_A	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_A_NEG ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_DUT_DIFF_A	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_A_POS ] = AWGHS_RELAY_CLOSE;
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_A_NEG ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_DUT_SE_P_B	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_B_POS ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_DUT_SE_N_B	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_B_NEG ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_DUT_DIFF_B	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_B_POS ] = AWGHS_RELAY_CLOSE;
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_DUT_B_NEG ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_ABUS_SE_P	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_ANALOG2 ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_ABUS_SE_N	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_ANALOG4 ] = AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_CONN_ABUS_DIFF	:
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_ANALOG2 ] = AWGHS_RELAY_CLOSE;
			hs->channelStatus[P(pin)].outputRelays[ AWGHS_ANALOG4 ] = AWGHS_RELAY_CLOSE;
			break;
	}

	if ( hs->channelStatus[P(pin)].sysCoaxConnected )
	{
		hs->channelStatus[P(pin)].outputRelays[ AWGHS_SYS_COAX ] = AWGHS_RELAY_CLOSE;
	}
	if ( hs->channelStatus[P(pin)].usrCoaxConnected )
	{
		hs->channelStatus[P(pin)].outputRelays[ AWGHS_SYS_COAX ] = AWGHS_RELAY_CLOSE;
		hs->channelStatus[P(pin)].outputRelays[ AWGHS_USR_COAX ] = AWGHS_RELAY_CLOSE;
	}
}

void StiAwgHsShadow::SetFilter(UINT pin, AWGHS_FILTER filter)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].filter = filter;
}

void StiAwgHsShadow::SetMarkerState(UINT pin, BOOL enabled)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].markerEnabled = enabled;
}

void StiAwgHsShadow::SetStartPatternNum	(UINT pin, int patNum)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].startPatternNum = patNum;
}

void StiAwgHsShadow::SetStartPatOffset	(UINT pin, int patOffset)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].startPatternOffset = patOffset;
}

void StiAwgHsShadow::SetStartPatNumPts	(UINT pin, int patNumPts)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].startPatternNumPts = patNumPts;
}

void StiAwgHsShadow::SetMarkerPatternNum (UINT pin, int patNum)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].markerPatternNum = patNum;
}

void StiAwgHsShadow::SetTrigger(UINT pin, AWGHS_TRIGGER trigger)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].trigger = trigger;
}

void StiAwgHsShadow::SetReference(UINT pin, AWGHS_OFFSET_REF reference)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].reference = reference;

	switch( reference )
	{
		case	AWGHS_OFFSET_REF_LOCAL	:
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_DAC_REF ]   = AWGHS_RELAY_CLOSE;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_REF_DUT ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_GROUND ] 	= AWGHS_RELAY_OPEN;
			break;
		case	AWGHS_OFFSET_REF_DUT_A	:
		case	AWGHS_OFFSET_REF_DUT_B	:
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_DAC_REF ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_REF_DUT ]   = AWGHS_RELAY_CLOSE;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_GROUND ] 	= AWGHS_RELAY_OPEN;
			break;
		case	AWGHS_OFFSET_REF_GND	:
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_DAC_REF ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_REF_DUT ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_GROUND ] 	= AWGHS_RELAY_CLOSE;
			break;
		case	AWGHS_OFFSET_REF_NONE	:
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_DAC_REF ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_REF_DUT ]   = AWGHS_RELAY_OPEN;
			hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_GROUND ] 	= AWGHS_RELAY_OPEN;
			break;
	}

}

void StiAwgHsShadow::SetUsrClkFreq(double freq)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.usrClkFreq = freq;
	hs->channelStatus[ 0 ].usrClkFreq = freq;
	hs->channelStatus[ 1 ].usrClkFreq = freq;
}

void StiAwgHsShadow::SetUsrClkSel(AWGHS_CLKSEL sel)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.usrClkSelect = sel;
	hs->channelStatus[ 0 ].usrClkSelect = sel;
	hs->channelStatus[ 1 ].usrClkSelect = sel;
}

void StiAwgHsShadow::SetUsrDivReg(STEPREG reg)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.usrDividerReg = reg;
}

void StiAwgHsShadow::SetUsrDdsPllDiv(STEPREG value)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.ddsDivider = value;

}

void StiAwgHsShadow::SetUsrAdcPllDiv(STEPREG value)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.adcDivider = value;
}

void StiAwgHsShadow::SetBoardRev(UINT rev)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.boardRev = rev;
}

void StiAwgHsShadow::SetBoardVersion(UINT version)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->awgHsStatus.boardVersion = version;
}

void StiAwgHsShadow::SetGain(UINT pin, float gain)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].gain = gain;
}

void StiAwgHsShadow::SetOffset(UINT pin, float offset)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].offset = offset;
}

void StiAwgHsShadow::SetDcOutput(UINT pin, float dcOutput)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].dcOutput = dcOutput;
	hs->channelStatus[P(pin)].offsetRelays[ AWGHS_AMP_INPUT ] = AWGHS_RELAY_CLOSE;
}

void StiAwgHsShadow::SetAddress(UINT pin, ULONG address)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

	hs->channelStatus[P(pin)].lastStartAddrEntered = address;
	if ( address < AWGHS_MEM_SIZE )
	{
		hs->channelStatus[P(pin)].startPatternAddress = address;
	}
	else
	{
		hs->channelStatus[P(pin)].startPatternAddress = 0;
	}
}

void StiAwgHsShadow::SetNumPoints(UINT pin, ULONG pointCount)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	hs->channelStatus[P(pin)].lastNumPointsEntered = pointCount;
	hs->channelStatus[P(pin)].startPatternNumPts   = pointCount;
}

void StiAwgHsShadow::SetSyncLineInUse (SYNCBUS_LINE thisLine, BOOL inUse)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	if (thisLine <= SYNCBUS_LINE_8)
		hs->awgHsStatus.syncBusLinesInUse[thisLine] = inUse;
}


void StiAwgHsShadow::SetRunningStatus (UINT pin, BOOL running)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].running = running;
	if ( running )
	{
		hs->channelStatus[ P(pin) ].runState = DSPHS_STATE_RUNNING;
		hs->channelStatus[ P(pin) ].offsetRelays[ AWGHS_AMP_INPUT ] = AWGHS_RELAY_OPEN;
	}
	else
	{
		hs->channelStatus[ P(pin) ].runState = DSPHS_STATE_IDLE;
		hs->channelStatus[P(pin)].offsetRelays[ AWGHS_AMP_INPUT ] = AWGHS_RELAY_CLOSE;
	}

}


void StiAwgHsShadow::SetLoopCount (UINT pin, USHORT loopCount)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].loopCount = loopCount;
}


void StiAwgHsShadow::SetSyncbusMasterState   (UINT pin, BOOL state)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].master = state;
}

void StiAwgHsShadow::SetMarkerSyncLine (UINT pin, SYNCBUS_LINE line )
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].markerSyncLine[ line ]	= TRUE;
	hs->channelStatus[P(pin)].doneFlagSyncLine[ line ]	= FALSE;
}

void StiAwgHsShadow::ClearMarkerSyncLine (UINT pin, SYNCBUS_LINE line )
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].markerSyncLine[ line ] = FALSE;
}

void StiAwgHsShadow::SetDoneFlagSyncLine (UINT pin, SYNCBUS_LINE line )
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].doneFlagSyncLine[ line ]	= TRUE;
	hs->channelStatus[P(pin)].markerSyncLine[ line ]	= FALSE;
}

void StiAwgHsShadow::ClearDoneFlagSyncLine (UINT pin, SYNCBUS_LINE line )
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].doneFlagSyncLine[ line ] = FALSE;
}

void StiAwgHsShadow::SetListPlayed   (UINT pin, BOOL state)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].listPlayed = state;
}

void StiAwgHsShadow::SetStackEmpty(UINT pin)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].stackCount = 0;
}

void StiAwgHsShadow::AddToListStack(UINT pin, const char *waveName,USHORT loopCount, AWGHS_TRIGGER trigger,AWGHS_LIST function)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	USHORT index = hs->channelStatus[P(pin)].stackCount;
    strcpy(hs->channelStatus[P(pin)].listStack[index].name,waveName);
    hs->channelStatus[P(pin)].listStack[index].loopCount = loopCount;
 	hs->channelStatus[P(pin)].listStack[index].trigger = trigger;
    hs->channelStatus[P(pin)].listStack[index].listFunction = function;
    hs->channelStatus[P(pin)].stackCount++;
}
   
void StiAwgHsShadow::SetPatternListEmpty(UINT pin)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	hs->channelStatus[P(pin)].patternCount = 0;
}

void StiAwgHsShadow::AddToPatternList(UINT pin, const char *waveName,ULONG address, ULONG numPoints)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
    USHORT index, i;

	if(m_hs)
		hs = m_hs;
	
	USHORT count = hs->channelStatus[P(pin)].patternCount;
    // check for same name already in list
    index = count;
    for (i = 0; i < count; i++)
    {
        if (!strcmp(waveName, hs->channelStatus[P(pin)].patternList[i].name))
        {
            index = i;
            hs->channelStatus[P(pin)].patternCount--; // not really adding a new one
            break;
        }
    }


    if (index < AWGHS_MAX_PATTERNS_IN_STATUS)
    {
        strcpy(hs->channelStatus[P(pin)].patternList[index].name,waveName);
        hs->channelStatus[P(pin)].patternList[index].address = address;
 	    hs->channelStatus[P(pin)].patternList[index].numPoints = numPoints;
        hs->channelStatus[P(pin)].patternCount++;
    }
}

void StiAwgHsShadow::RemoveFromPatternList(UINT pin, const char *waveName)
{
    USHORT index;
    BOOL found = false;
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
	
	USHORT count = hs->channelStatus[P(pin)].patternCount;
    for (index = 0 ; index < count; index++)
    {
        if ( !found)
        {
            if (!strcmp(hs->channelStatus[P(pin)].patternList[index].name,waveName))
            {
                found = true;
                hs->channelStatus[P(pin)].patternCount--;
            }
        }
        else
        {
            strcpy(hs->channelStatus[P(pin)].patternList[index-1].name,hs->channelStatus[P(pin)].patternList[index].name);
            hs->channelStatus[P(pin)].patternList[index-1].address = hs->channelStatus[P(pin)].patternList[index].address;
 	        hs->channelStatus[P(pin)].patternList[index-1].numPoints = hs->channelStatus[P(pin)].patternList[index].numPoints;
          
        }
          
    }
    strcpy(hs->channelStatus[P(pin)].patternList[index-1].name,"");
   
}

void StiAwgHsShadow::SetPinNumber (UINT pin, int pinNumber)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    hs->channelStatus[P(pin)].pinNumber = pinNumber;
//    ViChannelState* chs = GetChannelPtr(pin);
//    chs->pinNumber = pinNumber;
}

//--------------------------
// "GET" shadow functions
//--------------------------

int StiAwgHsShadow::GetPinNumber (UINT pin)
{
	AwgHsHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    return hs->channelStatus[P(pin)].pinNumber;
//    return GetChannel(pin).pinNumber;
}

AWGHS_RANGE	StiAwgHsShadow::GetRange (UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

	return hs->channelStatus[P(pin)].range;
}

AWGHS_CONN_TYPE	StiAwgHsShadow::GetConnection(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
	AWGHS_CONN_TYPE		retVal;
	if (m_hs)
        hs = m_hs;

	retVal = hs->channelStatus[P(pin)].connection;
	if (retVal == AWGHS_CONN_NONE)
	{
		if (hs->channelStatus[P(pin)].sysCoaxConnected || 
			hs->channelStatus[P(pin)].usrCoaxConnected)
			retVal = AWGHS_CONN_COAX_SYS;
	}
	return retVal;
}

AWGHS_FILTER StiAwgHsShadow::GetFilter(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].filter;
}

double StiAwgHsShadow::GetClockFreq(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.clockFreq;
}

AWGHS_CLKSEL StiAwgHsShadow::GetSelectedClock(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.clockSelect;
}

BOOL StiAwgHsShadow::GetMarkerState(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].markerEnabled;
}

int StiAwgHsShadow::GetStartPatternNum(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

	return hs->channelStatus[P(pin)].startPatternNum;
}

int StiAwgHsShadow::GetMarkerPatternNum(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

	return hs->channelStatus[P(pin)].markerPatternNum;
}

AWGHS_TRIGGER StiAwgHsShadow::GetTrigger(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].trigger;
}

AWGHS_OFFSET_REF StiAwgHsShadow::GetReference(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].reference;
}

double StiAwgHsShadow::GetUsrClkFreq(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.usrClkFreq;
}

AWGHS_CLKSEL StiAwgHsShadow::GetUsrClkSel(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.usrClkSelect;
}

STEPREG StiAwgHsShadow::GetUsrDivReg(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.usrDividerReg;
}

STEPREG StiAwgHsShadow::GetUsrDdsPllDiv(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.ddsDivider;
}

STEPREG StiAwgHsShadow::GetUsrAdcPllDiv(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.adcDivider;
}

UINT StiAwgHsShadow::GetBoardRev(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.boardRev;
}

UINT StiAwgHsShadow::GetBoardVersion(void)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->awgHsStatus.boardVersion;
}

float StiAwgHsShadow::GetGain (UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].gain;
}

float StiAwgHsShadow::GetOffset (UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].offset;
}

ULONG StiAwgHsShadow::GetAddress(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastStartAddrEntered;
}

ULONG StiAwgHsShadow::GetNumPoints(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].lastNumPointsEntered;
}

BOOL StiAwgHsShadow::IsSyncBusLineInUse(SYNCBUS_LINE thisLine)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	if (thisLine <= SYNCBUS_LINE_8)
		return hs->awgHsStatus.syncBusLinesInUse[thisLine];

	return FALSE;
}

BOOL StiAwgHsShadow::GetRunningStatus(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].running;
}


USHORT StiAwgHsShadow::GetLoopCount(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].loopCount;
}


BOOL StiAwgHsShadow::GetSyncbusMasterState(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].master;
}

BOOL StiAwgHsShadow::GetListPlayed(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].listPlayed;
}

USHORT StiAwgHsShadow::GetStackCount(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].stackCount;
}

void   StiAwgHsShadow::GetFromListStack(UINT pin, USHORT stackPtr, char * waveName,ULONG *loopCount, AWGHS_TRIGGER *trigger,AWGHS_LIST *function)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    strcpy(waveName,hs->channelStatus[P(pin)].listStack[stackPtr].name);
    *loopCount = hs->channelStatus[P(pin)].listStack[stackPtr].loopCount;
 	*trigger = hs->channelStatus[P(pin)].listStack[stackPtr].trigger;
    *function = hs->channelStatus[P(pin)].listStack[stackPtr].listFunction;
	
}       

USHORT StiAwgHsShadow::GetPatternCount(UINT pin)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
	return hs->channelStatus[P(pin)].patternCount;
}

void   StiAwgHsShadow::GetFromPatternList(UINT pin, USHORT listPtr, char * waveName,ULONG *address, ULONG *numPoints)
{
    AwgHsHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;

    strcpy(waveName,hs->channelStatus[P(pin)].patternList[listPtr].name);
    *address = hs->channelStatus[P(pin)].patternList[listPtr].address;
 	*numPoints = hs->channelStatus[P(pin)].patternList[listPtr].numPoints;
	
	hs->channelStatus[P(pin)].startPatternNum = listPtr;
	hs->channelStatus[P(pin)].startPatternAddress = *address;
	hs->channelStatus[P(pin)].startPatternNumPts = *numPoints;
}       
//---------------------------------------------------------------------------
// Calibration Class Member Methods
//---------------------------------------------------------------------------

StiAwgHsCalibration::StiAwgHsCalibration ()
{
	for (int i=0;i<AWGHS_PINS;i++)
	{
		for (int j=0;j<AWGHS_POLES;j++)
		{
			SetOffsetDacOffset (i,j,0.0);
			SetOffsetDacGain (i,j,1.0f);

			for(int k=0;k<AWGHS_RANGES;k++)
			{
				for (int m=0;m<AWGHS_FILTERS;m++)
				{
    				SetForceDacOffset  (i,j,k,m,0.0);
    				SetGainDacGain (i,j,k,m,1.2f);
					SetGainDacFsVolt(i,j,k,m,1.2f);
				}
			}
		}
	}
}

StiAwgHsCalibration::StiAwgHsCalibration (const StiAwgHsCalibration& source)
{
    *this = source;
}

StiAwgHsCalibration& StiAwgHsCalibration::operator = (const StiAwgHsCalibration& source)
{
	for (int i=0;i<AWGHS_PINS;i++)
	{
		for (int j=0;j<AWGHS_POLES;j++)
		{
			SetOffsetDacOffset (i,j,source.GetOffsetDacOffset(i,j));
			SetOffsetDacGain (i,j,source.GetOffsetDacGain(i,j));

			for(int k=0;k<AWGHS_RANGES;k++)
			{
				for (int m=0;m<AWGHS_FILTERS;m++)
				{
    				SetForceDacOffset  (i,j,k,m,source.GetForceDacOffset(i,j,k,m));
    				SetGainDacGain (i,j,k,m,source.GetGainDacGain(i,j,k,m));
					SetGainDacFsVolt(i,j,k,m,source.GetGainDacFsVolt(i,j,k,m));
				}
			}
		}
	}
    return *this;
}

StiAwgHsCalibration::~StiAwgHsCalibration ()
{
}

//IMPLEMENT_SERIAL (StiAwgHsCalibration, CObject, 0x0001)
void StiAwgHsCalibration::Serialize(CArchive& ar)
{
	int		i,j,k,m;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWGHS_BOARD_VERSION;
		for (i=0;i<AWGHS_PINS;i++)
		{
			for (j=0;j<AWGHS_POLES;j++)
			{
				ar << GetOffsetDacOffset(i,j);
				ar << GetOffsetDacGain(i,j);

				for(k=0;k<AWGHS_RANGES;k++)
				{
					for (m=0;m<AWGHS_FILTERS;m++)
					{
        				ar << GetForceDacOffset(i,j,k,m);
        				ar << GetGainDacGain(i,j,k,m);
						ar << GetGainDacFsVolt(i,j,k,m);
					}
				}
			}
		}
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWGHS_BOARD_VERSION)
            MakeFileError ("AwgHs Board Calibration", OEMTESTER_VERSION + AWGHS_BOARD_VERSION, version); 

		for (i=0;i<AWGHS_PINS;i++)
		{
			for (j=0;j<AWGHS_POLES;j++)
			{
				ar >> m_offsetDacOffset[i][j];
				ar >> m_offsetDacGain[i][j];

				for(k=0;k<AWGHS_RANGES;k++)
				{
					for (m=0;m<AWGHS_FILTERS;m++)
					{
        				ar >> m_forceDacOffset[i][j][k][m];
        				ar >> m_gainDacGain[i][j][k][m];
						ar >> m_gainDacFsVolt[i][j][k][m];
					}
				}
			}
		}
	}
}

void StiAwgHsCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i, j, k, m;

	outFile.WriteString(
		"Pin\tPole\tRange\tFilter\t\tO_DAC Offset\tO_DAC Gain\tF_DAC Offset\tG_DAC Gain\t G_DAC FSVolt\n");
    for (i = 0 ; i < AWGHS_PINS; i++)
	{
	  for (j = 0 ; j < AWGHS_POLES; j++)
	  {
		for (k = 0 ; k < AWGHS_RANGES; k++)
		{
			for (m = 0;m < AWGHS_FILTERS; m++)
			{
			  sprintf (tmp, "%d\t%d\t%d\t%d\t\t%.4f\t\t%.4f\t\t%.4f\t\t%.4f\t\t%.4f\n",i+1,j+1,k+1,m+1,
						GetOffsetDacOffset (i, j),
						GetOffsetDacGain (i, j),
						GetForceDacOffset(i,j,k,m),
						GetGainDacGain(i,j,k,m),
						GetGainDacFsVolt(i,j,k,m));

			  outFile.WriteString(tmp);
			}
			outFile.WriteString("\n");
		}
	  }
	}
}

int StiAwgHsCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char	tmp[512];
	int		ri=0, i,j,k,m;
	float	rODacGain=0.0f,
			rODacOffset=0.0f,
			rFDacOffset=0.0f,
			rGDacGain=0.0f,
			rGDacFsVolt=0.0f;

	inFile.ReadString(tmp, 512);     // Skip column heading.
	
    for (i = 0 ; i < AWGHS_PINS; i++)
	{
	  for (j = 0 ; j < AWGHS_POLES; j++)
      {
		for (k = 0 ; k < AWGHS_RANGES; k++)
		{
			for (m = 0 ; m < AWGHS_FILTERS; m++)
			{
				inFile.ReadString(tmp, 512);
				if (sscanf(tmp,
					"%d %*d %*d %*d %f %f %f %f %f",
					&ri,&rODacOffset,&rODacGain,&rFDacOffset,&rGDacGain,&rGDacFsVolt)!=5)
				  return 1;

                if ((i+1)!=ri) return 1;
				SetOffsetDacOffset(i,j,rODacOffset);
				SetOffsetDacGain(i,j,rODacGain);
				SetForceDacOffset(i,j,k,m,rFDacOffset);
				SetGainDacGain(i,j,k,m,rGDacGain);
				SetGainDacFsVolt(i,j,k,m,rGDacFsVolt);
			}
		}
		inFile.ReadString(tmp, 512);
	  }
	}
	return 0;
}

//---------------------------------------------------------------------------
// Board Class Member Methods
//---------------------------------------------------------------------------

StiAwgHsBoard::StiAwgHsBoard ()
{
//---------------------------------------------------------------------------
// Categorize registers for shadowing.
//---------------------------------------------------------------------------
	int idx;

	for (idx=AWGHS_CHAN_1; idx<AWGHS_CHAN_DUAL; idx++)
	{
		m_shadow.SetAddress(idx,AWGHS_MEM_SIZE);
		m_shadow.SetNumPoints(idx,0);
		m_shadow.SetGain(idx,1.0f);
		m_shadow.SetConnection(idx,AWGHS_CONN_NONE);
		m_shadow.SetFilter(idx,AWGHS_FILTER_NONE);
		m_shadow.SetRange(idx,AWGHS_RANGE_NONE);
		m_shadow.SetOffset(idx,0.0);
		m_shadow.SetReference(idx,AWGHS_OFFSET_REF_NONE);
		m_shadow.SetRunningStatus(idx,FALSE);
		m_shadow.SetTrigger(idx,AWGHS_TRIGGER_LAST_ENUM);
		m_shadow.SetLoopCount(idx,0);
		m_shadow.SetSyncbusMasterState(idx,FALSE);
		for ( int sline = 0; sline < NUM_SYNCBUS_LINES; sline++ )
		{
			m_shadow.ClearMarkerSyncLine(idx, (SYNCBUS_LINE)sline);
			m_shadow.ClearDoneFlagSyncLine(idx, (SYNCBUS_LINE)sline);
		}
	}
	for(idx=0;idx<=SYNCBUS_LINE_8;idx++)
		m_shadow.SetSyncLineInUse((SYNCBUS_LINE)idx,FALSE);

	m_shadow.SetClockFreq(AWGHS_DEFAULT_CLOCK_FREQ);
	m_shadow.SetSelectedClock(AWGHS_CLKSEL_NONE);
}


StiAwgHsBoard::StiAwgHsBoard (const StiAwgHsBoard& source)
{
    *this = source;
}

StiAwgHsBoard& StiAwgHsBoard::operator = (const StiAwgHsBoard& source)
{
    m_shadow = source.m_shadow;
    m_calibration = source.m_calibration;
    return *this;
}

StiAwgHsBoard::~StiAwgHsBoard ()
{
}

void StiAwgHsBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiAwgHsBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiAwgHsBoard, CObject, 0x0001)
void StiAwgHsBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWGHS_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWGHS_BOARD_VERSION)
            MakeFileError ("AwgHs Board", OEMTESTER_VERSION + AWGHS_BOARD_VERSION, version); 
	}
    m_calibration.Serialize (ar);
}

void StiAwgHsBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiAwgHsBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiAwgHsBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

void StiAwgHsBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}

// Add a Waveform to the list
UINT StiAwgHsBoard::AddWaveform(UINT pin, const char *wave, UINT numPoints)
{
	AwgHsWaveformList::iterator	iCurr,
								iNext,
								iEnd;

	AWGHS_WAVEFORM_TYPE			currentWave,
								nextWave,
								thisWave;
	UINT						found,
								placed;

	found = placed = AWGHS_MEM_SIZE;

	if (strlen(wave) > 63)
		return placed;

	try
	{
		// if list is empty
		if (m_waveformList[P(pin)].size() == 0)
		{
			thisWave.address = 0;
			thisWave.numPoints = numPoints;
			strcpy(thisWave.name,wave);
			m_waveformList[P(pin)].push_front(thisWave);
			return thisWave.address;
		}

		iCurr = m_waveformList[P(pin)].begin();
		iEnd = m_waveformList[P(pin)].end();
		while (iCurr != iEnd)
		{
			currentWave = *iCurr;
			// if the waveform already exists
			if (0==strcmp(currentWave.name,wave))
			{
				// test for shorter or identical length
				if (currentWave.numPoints >= numPoints)
				{
                    iCurr->numPoints = numPoints;
					currentWave.numPoints = numPoints;
					found = currentWave.address;
					break;
				}
				else
				{	
					// delete this waveform
					m_waveformList[P(pin)].erase(iCurr);
					break;
				}	
			}
			iCurr++;
		}
		// if wave is unique,(i.e. still MAX) place it
		if (found==AWGHS_MEM_SIZE)
		{
			thisWave.numPoints = numPoints;
			strcpy(thisWave.name,wave);
			iCurr = iNext = m_waveformList[P(pin)].begin();
			currentWave = *iCurr;

			// if this waveform cannot fit at the beginning
			if (currentWave.address < thisWave.numPoints)
			{
				iNext++;

				// while not placed
				while (iNext != iEnd)
				{
					nextWave = *iNext;

					// if there is address space between current and next
					if (nextWave.address >= (currentWave.address+currentWave.numPoints+thisWave.numPoints))
						break;
					iCurr++;
					iNext++;
					currentWave = *iCurr;
				}
				thisWave.address = currentWave.address + currentWave.numPoints;
			}
			else
			{
				thisWave.address = currentWave.address - thisWave.numPoints;
			}
			if ((thisWave.address + thisWave.numPoints) <= AWGHS_MEM_SIZE)
			{
				m_waveformList[P(pin)].insert(iNext,thisWave);
				placed = thisWave.address;
			}
			return placed;
		}
		else
			return found;
	}
	catch (...)
	{
		throw "StiAwgHsBoard::AddWaveform";
	}
}


//Find a waveform in the list
BOOL StiAwgHsBoard::GetWaveform(UINT pin, const char *name, AWGHS_WAVEFORM_TYPE &wave, UINT &idx)
{
	AwgHsWaveformList::iterator	index,
								begin,
								end;
	BOOL						retVal;
	AWGHS_WAVEFORM_TYPE			thisWave;

	idx = 0;
	retVal = FALSE;
	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	for (index = begin; index != end; index++, idx++)
	{
		thisWave = *index;
		if (0==strcmp(thisWave.name,name))
		{
			retVal = TRUE;
			wave = thisWave;
			break;
		}
	}
	return retVal;
}


UINT StiAwgHsBoard::GetWaveformCount(UINT pin)
{
	return m_waveformList[P(pin)].size();
}


BOOL StiAwgHsBoard::GetWaveform(UINT pin, UINT index, AWGHS_WAVEFORM_TYPE &wave)
{
	AwgHsWaveformList::iterator	it;
	BOOL						retVal=FALSE;
	UINT						i;

	if (index < m_waveformList[P(pin)].size())
	{
		it = m_waveformList[P(pin)].begin();

		for (i=0; i<index; i++)
		{
			it++;
		}
		wave = *it;			
		retVal = TRUE;
	}
	return retVal;
}



// Delete a waveform from the list
BOOL StiAwgHsBoard::DeleteWaveform (UINT pin, const char *wave)
{
	AwgHsWaveformList::iterator	index,
								begin,
								end;
	BOOL						retVal;
	AWGHS_WAVEFORM_TYPE			thisWave;

    StiAwgHsShadow		    *shadow = GetShadowPtr();

	retVal = FALSE;

	begin = m_waveformList[P(pin)].begin();
	end = m_waveformList[P(pin)].end();
	int idx = 0;
	for (index = begin; index != end; index++, idx++)
	{
		thisWave = *index;
		if (0==strcmp(thisWave.name,wave))
		{
			retVal = TRUE;
			m_waveformList[P(pin)].erase(index);
			int patternIdx = shadow->GetStartPatternNum( pin );
			if ( idx == patternIdx )
			{
				shadow->SetStartPatternNum( pin, -1 );
			}
			else if ( idx < patternIdx )
			{
				shadow->SetStartPatternNum( pin, patternIdx - 1 );
			}
			int markerIdx = shadow->GetMarkerPatternNum( pin );
			if ( idx == markerIdx )
			{
				shadow->SetMarkerPatternNum( pin, -1 );
			}
			else if ( idx < markerIdx )
			{
				shadow->SetMarkerPatternNum( pin, markerIdx - 1 );
			}
			break;
		}
	}
	return retVal;
}

// Delete all waveforms from list for this pin
void StiAwgHsBoard::DeleteAllWaveforms (UINT pin)
{
    StiAwgHsShadow		    *shadow = NULL;
    shadow = GetShadowPtr();
    
	AwgHsWaveformList::iterator	first,
								last;

	first = m_waveformList[P(pin)].begin();
	last =  m_waveformList[P(pin)].end();

	m_waveformList[P(pin)].erase(first,last);
    shadow->SetPatternListEmpty(pin);

	shadow->SetStartPatternNum( pin, -1 );
}

void StiAwgHsBoard::SetChanTimeout(UINT pin, double timeout)
{
	m_chanTimeout[P(pin)] = timeout;
}

double StiAwgHsBoard::GetChanTimeout(UINT pin)
{
	return m_chanTimeout[P(pin)];
}

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFE00F0, 0xFFFFFFFF, 0xFFFFFFF0, 0xFFFFFFFF, 0xFFFFFFFE, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFC000070, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFC0000FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiAwgHsBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0xFFFF09FF, 0xFFFFFFFF, 0xFFFFFFF0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
    0xFF1FD8F1, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFF1FD8FF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiAwgHsBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left within word, left to right within array.
    0x00000100, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000
};

BOOL StiAwgHsBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_mustShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  S   = STATUS       = NO SHADOW
//  R/W = READ & WRITE = SHADOW
//  M   = MEMORY       = NO SHADOW (NOT RESETABLE)
//  W   = WRITE ONLY   = MUST SHADOW
//  N   = NOT USED     = ERROR IF ACCESSED

static STEPREG t_resetRegisters[REGISTER_SIZE] = 
{
    0x00EF,     //   0 0x0000   S   BOARD_ID
    0x0200,     //   1 0x0001   S   INVENTORY_EEPROM
    0x0000,     //   2 0x0002   S   INTERRUPT_ENABLE
    0x0000,     //   3 0x0003   S   INTERRUPT READBACK REGISTER

    0x0000,     //   4 0x0004   N   RESERVED2
    0x0000,     //   5 0x0005   N   RESERVED3
    0x0000,     //   6 0x0006   N   RESERVED4
    0x0000,     //   7 0x0007   N   RESERVED5
    
	0x0001,     //   8 0x0008   W	_CTRL
    0x0000,     //   9 0x0009   R/W _SYN_DIR
    0x0012,     //  10 0x000A   R/W _CLKGEN_CTRL
    0x0100,     //  11 0x000B   S	_DDS_REF_PLL
    
	0x0065,     //  12 0x000C   R/W _DDS_INST
    0xFFFF,     //  13 0x000D   R/W _DDS_DATA1
    0xFFFF,     //  14 0x000E   R/W _DDS_DATA2
    0x00C3,     //  15 0x000F   R/W _PLL_DIV
    
	0x0100,     //  16 0x0010   S	_ADC_CLK_PLL
    0x0000,     //  17 0x0011   N
    0x0000,     //  18 0x0012   N
    0x0000,     //  19 0x0013   N
    
	0x0000,     //  20 0x0014   N
    0x0000,     //  21 0x0015   N
    0x0000,     //  22 0x0016   N
    0x0000,     //  23 0x0017   N
    
	0x0000,     //  24 0x0018   N 
    0x0000,     //  25 0x0019   N
    0x0000,     //  26 0x001A   N
    0x0000,     //  27 0x001B   N
    
	0x0000,     //  28 0x001C   N
    0x0000,     //  29 0x001D   N
    0x0000,     //  30 0x001E   N
    0x0000,     //  31 0x001F   N
    
	0x0000,     //  32 0x0020   N
    0x0000,     //  33 0x0021   N
    0x0000,     //  34 0x0022   N
    0x0000,     //  35 0x0023   N
    
	0x0000,     //  36 0x0024   N
    0x0000,     //  37 0x0025   N
    0x0000,     //  38 0x0026   N
    0x0000,     //  39 0x0027   N
    
	0x0000,     //  40 0x0028   N
    0x0000,     //  41 0x0029   N
    0x0000,     //  42 0x002A   N
    0x0000,     //  43 0x002B   N
    
	0x0000,     //  44 0x002C   N
    0x0000,     //  45 0x002D   N
    0x0000,     //  46 0x002E   N
    0x0000,     //  47 0x002F   N
    
	0x0000,     //  48 0x0030   N 
    0x0000,     //  49 0x0031   N
    0x0000,     //  50 0x0032   N
    0x0000,     //  51 0x0033   N
    
	0x0000,     //  52 0x0034   N
    0x0000,     //  53 0x0035   N
    0x0000,     //  54 0x0036   N
    0x0000,     //  55 0x0037   N
    
	0x0000,     //  56 0x0038   N
    0x0000,     //  57 0x0039   N
    0x0000,     //  58 0x003A   N
    0x0000,     //  59 0x003B   N
    
	0x0000,     //  60 0x003C   N  
    0x0000,     //  61 0x003D   N  
    0x0000,     //  62 0x003E   N
    0x0000,     //  63 0x003F   N
    
	0x3FFF,     //  64 0x0040   R/W	_DUT_RLY
    0x7FFF,     //  65 0x0041   R/W _ACBUS_RLY
    0xEFFF,     //  66 0x0042   R/W _CH1_RLY
    0xEFFF,     //  67 0x0043   R/W _CH2_RLY
    
	0xEDFF,     //  68 0x0044   N
    0xEDFF,     //  69 0x0045   N
    0xEDFF,     //  70 0x0046   N
    0xEDFF,     //  71 0x0047   N
    
	0xEDFF,     //  72 0x0048   N   
    0xEDFF,     //  73 0x0049   N
    0xEDFF,     //  74 0x004A   N
    0xEDFF,     //  75 0x004B   N
    
	0xEDFF,     //  76 0x004C   N
    0xEDFF,     //  77 0x004D   N
    0xEDFF,     //  78 0x004E   N
    0xEDFF,     //  79 0x004F   N
    
	0xEDFF,     //  80 0x0050   N
    0xEDFF,     //  81 0x0051   N   
    0xEDFF,     //  82 0x0052   N
    0xEDFF,     //  83 0x0053   N
    
	0xEDFF,     //  84 0x0054   N
    0xEDFF,     //  85 0x0055   N
    0xEDFF,     //  86 0x0056   N
    0xEDFF,     //  87 0x0057   N
    
	0xEDFF,     //  88 0x0058   N
    0xEDFF,     //  89 0x0059   N
    0xEDFF,     //  90 0x005A   N
    0xEDFF,     //  91 0x005B   N
    
	0xEDFF,     //  92 0x005C   N
    0xEDFF,     //  93 0x005D   N
    0xEDFF,     //  94 0x005E   N
    0xEDFF,     //  95 0x005F   N
    
	0xEDFF,     //  96 0x0060   N 
    0xEDFF,     //  97 0x0061   N 
    0xEDFF,     //  98 0x0062   N
    0xEDFF,     //  99 0x0063   N
    
	0xEDFF,     // 100 0x0064   N
    0xEDFF,     // 101 0x0065   N
    0xEDFF,     // 102 0x0066   N
    0xEDFF,     // 103 0x0067   N
    
	0xEDFF,     // 104 0x0068   N
    0xEDFF,     // 105 0x0069   N
    0xEDFF,     // 106 0x006A   N
    0xEDFF,     // 107 0x006B   N
    
	0xEDFF,     // 108 0x006C   N
    0xEDFF,     // 109 0x006D   N
    0xEDFF,     // 110 0x006E   N
    0xEDFF,     // 111 0x006F   N
    
	0xEDFF,     // 112 0x0070   N
    0xEDFF,     // 113 0x0071   N
    0xEDFF,     // 114 0x0072   N
    0xEDFF,     // 115 0x0073   N
    
	0xEDFF,     // 116 0x0074   N
    0xEDFF,     // 117 0x0075   N
    0xEDFF,     // 118 0x0076   N
    0xEDFF,     // 119 0x0077   N
    
	0xEDFF,     // 120 0x0078   N
    0xEDFF,     // 121 0x0079   N
    0xEDFF,     // 122 0x007A   N
    0xEDFF,     // 123 0x007B   N
    
	0xEDFF,     // 124 0x007C   N
    0xEDFF,     // 125 0x007D   N
    0xEDFF,     // 126 0x007E   N
    0xEDFF,     // 127 0x007F   N
    
	0x0000,     // 128 0x0080   S
    0x0000,     // 129 0x0081   N
    0x0000,     // 130 0x0082   N
    0x0000,     // 131 0x0083   N
    
	0x0000,     // 132 0x0084   N
    0x0000,     // 133 0x0085   N
    0x0000,     // 134 0x0086   N
    0x0000,     // 135 0x0087   N
    
	0x0000,     // 136 0x0088   N
    0x0000,     // 137 0x0089   N
    0x0000,     // 138 0x008A   N
    0x0000,     // 139 0x008B   N
    
	0x0000,     // 140 0x008C   N
    0x0000,     // 141 0x008D   N
    0x0000,     // 142 0x008E   N
    0x0000,     // 143 0x008F   N
    
	0x0000,     // 144 0x0090   N   
    0x0000,     // 145 0x0091   N
    0x0000,     // 146 0x0092   N
    0x0000,     // 147 0x0093   N
    
	0x0000,     // 148 0x0094   N
    0x0000,     // 149 0x0095   N
    0x0000,     // 150 0x0096   N
    0x0000,     // 151 0x0097   N
    
	0x0000,     // 152 0x0098   N   
    0x0000,     // 153 0x0099   N   
    0x0000,     // 154 0x009A   N
    0x0000,     // 155 0x009B   N
    
	0x0000,     // 156 0x009C   N
    0x0000,     // 157 0x009D   N
    0x0000,     // 158 0x009E   N
    0x0000,     // 159 0x009F   N
    
	0x0000,     // 160 0x00A0   N
    0x0000,     // 161 0x00A1   N
    0x0000,     // 162 0x00A2   N
    0x0000,     // 163 0x00A3   N
    
	0x0000,     // 164 0x00A4   N
    0x0000,     // 165 0x00A5   N
    0x0000,     // 166 0x00A6   N
    0x0000,     // 167 0x00A7   N
    
	0x0000,     // 168 0x00A8   N
    0x0000,     // 169 0x00A9   N
    0x0000,     // 170 0x00AA   N
    0x0000,     // 171 0x00AB   N
    
	0x0000,     // 172 0x00AC   N
    0x0000,     // 173 0x00AD   N
    0x0000,     // 174 0x00AE   N
    0x0000,     // 175 0x00AF   N
    
	0x0000,     // 176 0x00B0   N
    0x0000,     // 177 0x00B1   N
    0x0000,     // 178 0x00B2   N
    0x0000,     // 179 0x00B3   N
    
	0x0000,     // 180 0x00B4   N
    0x0000,     // 181 0x00B5   N
    0x0000,     // 182 0x00B6   N
    0x0000,     // 183 0x00B7   N
    
	0x0000,     // 184 0x00B8   N
    0x0000,     // 185 0x00B9   N
    0x0000,     // 186 0x00BA   N
    0x0000,     // 187 0x00BB   N
    
	0x0000,     // 188 0x00BC   N
    0x0000,     // 189 0x00BD   N
    0x0000,     // 190 0x00BE   N
    0x0000,     // 191 0x00BF   N
    
	0x0000,     // 192 0x00C0   N
    0x0000,     // 193 0x00C1   N
    0x0000,     // 194 0x00C2   N
    0x0000,     // 195 0x00C3   N
    
	0x0000,     // 196 0x00C4   N
    0x0000,     // 197 0x00C5   N
    0x0000,     // 198 0x00C6   N
    0x0000,     // 199 0x00C7   N
    
	0x0000,     // 200 0x00C8   N
    0x0000,     // 201 0x00C9   N
    0x0000,     // 202 0x00CA   N
    0x0000,     // 203 0x00CB   N
    
	0x0000,     // 204 0x00CC   N
    0x0000,     // 205 0x00CD   N
    0x0000,     // 206 0x00CE   N
    0x0000,     // 207 0x00CF   N
    
	0x0000,     // 208 0x00D0   N
    0x0000,     // 209 0x00D1   N
    0x0000,     // 210 0x00D2   N
    0x0000,     // 211 0x00D3   N
    
	0x0000,     // 212 0x00D4   N
    0x0000,     // 213 0x00D5   N
    0x0000,     // 214 0x00D6   N
    0x0000,     // 215 0x00D7   N
    
	0x0000,     // 216 0x00D8   N
    0x0000,     // 217 0x00D9   N
    0x0000,     // 218 0x00DA   N
    0x0000,     // 219 0x00DB   N
    
	0x0000,     // 220 0x00DC   N
    0x0000,     // 221 0x00DD   N
    0x0000,     // 222 0x00DE   N
    0x0000,     // 223 0x00DF   N
    
	0x0000,     // 224 0x00E0   N
    0x0000,     // 225 0x00E1   N
    0x0000,     // 226 0x00E2   N
    0x0000,     // 227 0x00E3   N
    
	0x0000,     // 228 0x00E4   N
    0x0000,     // 229 0x00E5   N
    0x0000,     // 230 0x00E6   N
    0x0000,     // 231 0x00E7   N
    
	0x0000,     // 232 0x00E8   N
    0x0000,     // 233 0x00E9   N
    0x0000,     // 234 0x00EA   N
    0x0000,     // 235 0x00EB   N
    
	0x0000,     // 236 0x00EC   N
    0x0000,     // 237 0x00ED   N
    0x0000,     // 238 0x00EE   N
    0x0000,     // 239 0x00EF   N
    
	0x0000,     // 240 0x00F0   N
    0x0000,     // 241 0x00F1   N
    0x0000,     // 242 0x00F2   N
    0x0000,     // 243 0x00F3   N
    
	0x0000,     // 244 0x00F4   N
    0x0000,     // 245 0x00F5   N
    0x0000,     // 246 0x00F6   N
    0x0000,     // 247 0x00F7   N
    
	0x0000,     // 248 0x00F8   N
    0x0000,     // 249 0x00F9   N
    0x0000,     // 250 0x00FA   N
    0x0000,     // 251 0x00FB   N
    
	0x0000,     // 252 0x00FC   N
    0x0000,     // 253 0x00FD   N
    0x0000,     // 254 0x00FE   N
    0x0000,     // 255 0x00FF   N
    
	0x0003,     // 256 0x0100   S	_WFMC_VER
    0x0000,     // 257 0x0101   R/W _SYN_CTRL
    0x0000,     // 258 0x0102   R/W _SYN_DRV_SEL
    0x0000,     // 259 0x0103   R/W	_SYN_CLK_SEL
    
	0x0000,     // 260 0x0104   N
    0x0000,     // 261 0x0105   N
    0x0000,     // 262 0x0106   N
    0x1100,     // 263 0x0107   S	_WFMC_DCM
    
	0x0000,     // 264 0x0108   R/W	_1_DMA_CTRL
    0x0000,     // 265 0x0109   R/W	_1_DMA_ADDR_L
    0x0000,     // 266 0x010A   R/W	_1_DMA_ADDR_H
    0x0000,     // 267 0x010B   M	_1_DMA_DATA_L
    
	0x0000,     // 268 0x010C   M	_1_DMA_DATA_H
    0x0000,     // 269 0x010D   R/W	_1_WF_CTRL
    0x0000,     // 270 0x010E   M	_1_LIST_CTRL
    0x0000,     // 271 0x010F   M	_1_LIST_ADDR_L
    
	0x0000,     // 272 0x0110   M	_1_LIST_ADDR_H
    0x0000,     // 273 0x0111   M	_1_LIST_LEN_L
    0x0000,     // 274 0x0112   M	_1_LIST_LEN_H
    0x0000,     // 275 0x0113   M	_1_LIST_LOOP
    
	0x0004,     // 276 0x0114   S	_1_STATUS
    0x7FFC,     // 277 0x0115   R/W	_1_FORCE
    0x0F5B,     // 278 0x0116   R/W _1_GAIN
    0x07FF,     // 279 0x0117   R/W	_1_OFFSET
    
	0x0000,     // 280 0x0118   R/W	Loop Replay Count
    0x0000,     // 281 0x0119   R/W	Loop Replay Trigger
    0x0000,     // 282 0x011A   N
    0x0000,     // 283 0x011B   N
    
	0x0000,     // 284 0x011C   N
    0x0000,     // 285 0x011D   N
    0x0000,     // 286 0x011E   N
    0x0000,     // 287 0x011F   N
    
	0x0000,     // 288 0x0120   N
    0x0000,     // 289 0x0121   N
    0x0000,     // 290 0x0122   N
    0x0000,     // 291 0x0123   N
    
	0x0000,     // 292 0x0124   N
    0x0000,     // 293 0x0125   N
    0x0000,     // 294 0x0126   N
    0x0000,     // 295 0x0127   N
    
	0x0000,     // 296 0x0128   N
    0x0000,     // 297 0x0129   N
    0x0000,     // 298 0x012A   N
    0x0000,     // 299 0x012B   N
    
	0x0000,     // 300 0x012C   N
    0x0000,     // 301 0x012D   N
    0x0000,     // 302 0x012E   N
    0x0000,     // 303 0x012F   N
    
	0x0000,     // 304 0x0130   N
    0x0000,     // 305 0x0131   N
    0x0000,     // 306 0x0132   N
    0x0000,     // 307 0x0133   N
    
	0x0000,     // 308 0x0134   N
    0x0000,     // 309 0x0135   N
    0x0000,     // 310 0x0136   N
    0x0000,     // 311 0x0137   N
    
	0x0000,     // 312 0x0138   N
    0x0000,     // 313 0x0139   N
    0x0000,     // 314 0x013A   N
    0x0000,     // 315 0x013B   N
    
	0x0000,     // 316 0x013C   N
    0x0000,     // 317 0x013D   N
    0x0000,     // 318 0x013E   N
    0x0000,     // 319 0x013F   N
    
	0x0000,     // 320 0x0140   N
    0x0000,     // 321 0x0141   N
    0x0000,     // 322 0x0142   N
    0x0000,     // 323 0x0143   N
    
	0x0000,     // 324 0x0144   N
    0x0000,     // 325 0x0145   N
    0x0000,     // 326 0x0146   N
    0x0000,     // 327 0x0147   N
    
	0x0000,     // 328 0x0148   N
    0x0000,     // 329 0x0149   N
    0x0000,     // 330 0x014A   N
    0x0000,     // 331 0x014B   N
    
	0x0000,     // 332 0x014C   N
    0x0000,     // 333 0x014D   N
    0x0000,     // 334 0x014E   N
    0x0000,     // 335 0x014F   N
    
	0x0000,     // 336 0x0150   N
    0x0000,     // 337 0x0151   N
    0x0000,     // 338 0x0152   N
    0x0000,     // 339 0x0153   N
    
	0x0000,     // 340 0x0154   N
    0x0000,     // 341 0x0155   N
    0x0000,     // 342 0x0156   N
    0x0000,     // 343 0x0157   N
    
	0x0000,     // 344 0x0158   N
    0x0000,     // 345 0x0159   N
    0x0000,     // 346 0x015A   N
    0x0000,     // 347 0x015B   N
    
	0x0000,     // 348 0x015C   N
    0x0000,     // 349 0x015D   N
    0x0000,     // 350 0x015E   N
    0x0000,     // 351 0x015F   N
    
	0x0000,     // 352 0x0160   N
    0x0000,     // 353 0x0161   N
    0x0000,     // 354 0x0162   N
    0x0000,     // 355 0x0163   N
    
	0x0000,     // 356 0x0164   N
    0x0000,     // 357 0x0165   N
    0x0000,     // 358 0x0166   N
    0x0000,     // 359 0x0167   N
    
	0x0000,     // 360 0x0168   N
    0x0000,     // 361 0x0169   N
    0x0000,     // 362 0x016A   N
    0x0000,     // 363 0x016B   N
    
	0x0000,     // 364 0x016C   N
    0x0000,     // 365 0x016D   N
    0x0000,     // 366 0x016E   N
    0x0000,     // 367 0x016F   N
    
	0x0000,     // 368 0x0170   N
    0x0000,     // 369 0x0171   N
    0x0000,     // 370 0x0172   N
    0x0000,     // 371 0x0173   N
    
	0x0000,     // 372 0x0174   N
    0x0000,     // 373 0x0175   N
    0x0000,     // 374 0x0176   N
    0x0000,     // 375 0x0177   N
    
	0x0000,     // 376 0x0178   N
    0x0000,     // 377 0x0179   N
    0x0000,     // 378 0x017A   N
    0x0000,     // 379 0x017B   N
    
	0x0000,     // 380 0x017C   N
    0x0000,     // 381 0x017D   N
    0x0000,     // 382 0x017E   N
    0x0000,     // 383 0x017F   N
    
	0x0000,     // 384 0x0180   N
    0x0000,     // 385 0x0181   N
    0x0000,     // 386 0x0182   N
    0x0000,     // 387 0x0183   N
    
	0x0000,     // 388 0x0184   N
    0x0000,     // 389 0x0185   N
    0x0000,     // 390 0x0186   N
    0x0000,     // 391 0x0187   N
    
	0x0000,     // 392 0x0188   R/W	_2_DMA_CTRL
    0x0000,     // 393 0x0189   R/W	_2_DMA_ADDR_L
    0x0000,     // 394 0x018A   R/W	_2_DMA_ADDR_H
    0x0000,     // 395 0x018B   M	_2_DMA_DATA_L
    
	0x0000,     // 396 0x018C   M	_2_DMA_DATA_H
    0x0000,     // 397 0x018D   R/W	_2_WF_CTRL
    0x0000,     // 398 0x018E   R/W	_2_LIST_CTRL
    0x0000,     // 399 0x018F   M	_2_LIST_ADDR_L
    
	0x0000,     // 400 0x0190   M	_2_LIST_ADDR_H
    0x0000,     // 401 0x0191   M	_2_LIST_LEN_L
    0x0000,     // 402 0x0192   M	_2_LIST_LEN_H
    0x0000,     // 403 0x0193   M	_2_LIST_LOOP
    
	0x0004,     // 404 0x0194   S	_2_STATUS
    0x7FFC,     // 405 0x0195   R/W	_2_FORCE
    0x0F5B,     // 406 0x0196   R/W _2_GAIN
    0x07FF,     // 407 0x0197   R/W	_2_OFFSET?
    
	0x0000,     // 408 0x0198   R/W	Loop Replay Count
    0x0000,     // 409 0x0199   R/W	Loop Replay Trigger
    0x0000,     // 410 0x019A   N
    0x0000,     // 411 0x019B   N
    
	0x0000,     // 412 0x019C   N
    0x0000,     // 413 0x019D   N
    0x0000,     // 414 0x019E   N
    0x0000,     // 415 0x019F   N
    
	0x0000,     // 416 0x01A0   N
    0x0000,     // 417 0x01A1   N
    0x0000,     // 418 0x01A2   N
    0x0000,     // 419 0x01A3   N
    
	0x0000,     // 420 0x01A4   N
    0x0000,     // 421 0x01A5   N
    0x0000,     // 422 0x01A6   N
    0x0000,     // 423 0x01A7   N
    
	0x0000,     // 424 0x01A8   N
    0x0000,     // 425 0x01A9   N
    0x0000,     // 426 0x01AA   N
    0x0000,     // 427 0x01AB   N
    
	0x0000,     // 428 0x01AC   N
    0x0000,     // 429 0x01AD   N
    0x0000,     // 430 0x01AE   N
    0x0000,     // 431 0x01AF   N
    
	0x0000,     // 432 0x01B0   N
    0x0000,     // 433 0x01B1   N
    0x0000,     // 434 0x01B2   N
    0x0000,     // 435 0x01B3   N
    
	0x0000,     // 436 0x01B4   N
    0x0000,     // 437 0x01B5   N
    0x0000,     // 438 0x01B6   N
    0x0000,     // 439 0x01B7   N
    
	0x0000,     // 440 0x01B8   N
    0x0000,     // 441 0x01B9   N
    0x0000,     // 442 0x01BA   N
    0x0000,     // 443 0x01BB   N
    
	0x0000,     // 444 0x01BC   N
    0x0000,     // 445 0x01BD   N
    0x0000,     // 446 0x01BE   N
    0x0000,     // 447 0x01BF   N
    
	0x0000,     // 448 0x01C0   N
    0x0000,     // 449 0x01C1   N
    0x0000,     // 450 0x01C2   N
    0x0000,     // 451 0x01C3   N
    
	0x0000,     // 452 0x01C4   N
    0x0000,     // 453 0x01C5   N
    0x0000,     // 454 0x01C6   N
    0x0000,     // 455 0x01C7   N
    
	0x0000,     // 456 0x01C8   N
    0x0000,     // 457 0x01C9   N
    0x0000,     // 458 0x01CA   N
    0x0000,     // 459 0x01CB   N
    
	0x0000,     // 460 0x01CC   N
    0x0000,     // 461 0x01CD   N
    0x0000,     // 462 0x01CE   N
    0x0000,     // 463 0x01CF   N
    
	0x0000,     // 464 0x01D0   N
    0x0000,     // 465 0x01D1   N
    0x0000,     // 466 0x01D2   N
    0x0000,     // 467 0x01D3   N
    
	0x0000,     // 468 0x01D4   N
    0x0000,     // 469 0x01D5   N
    0x0000,     // 470 0x01D6   N
    0x0000,     // 471 0x01D7   N
    
	0x0000,     // 472 0x01D8   N
    0x0000,     // 473 0x01D9   N
    0x0000,     // 474 0x01DA   N
    0x0000,     // 475 0x01DB   N
    
	0x0000,     // 476 0x01DC   N
    0x0000,     // 477 0x01DD   N
    0x0000,     // 478 0x01DE   N
    0x0000,     // 479 0x01DF   N
    
	0x0000,     // 480 0x01E0   N
    0x0000,     // 481 0x01E1   N
    0x0000,     // 482 0x01E2   N
    0x0000,     // 483 0x01E3   N
    
	0x0000,     // 484 0x01E4   N
    0x0000,     // 485 0x01E5   N
    0x0000,     // 486 0x01E6   N
    0x0000,     // 487 0x01E7   N
    
	0x0000,     // 488 0x01E8   N
    0x0000,     // 489 0x01E9   N
    0x0000,     // 490 0x01EA   N
    0x0000,     // 491 0x01EB   N
    
	0x0000,     // 492 0x01EC   N
    0x0000,     // 493 0x01ED   N
    0x0000,     // 494 0x01EE   N
    0x0000,     // 495 0x01EF   N
    
	0x0000,     // 496 0x01F0   N
    0x0000,     // 497 0x01F1   N
    0x0000,     // 498 0x01F2   N
    0x0000,     // 499 0x01F3   N
    
	0x0000,     // 500 0x01F4   N
    0x0000,     // 501 0x01F5   N
    0x0000,     // 502 0x01F6   N
    0x0000,     // 503 0x01F7   N
    
	0x0000,     // 504 0x01F8   N
    0x0000,     // 505 0x01F9   N
    0x0000,     // 506 0x01FA   N
    0x0000,     // 507 0x01FB   N
    
	0x0000,     // 508 0x01FC   N
    0x0000,     // 509 0x01FD   N
    0x0000,     // 510 0x01FE   N
    0x0000      // 511 0x01FF   N
};


void StiAwgHsBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
