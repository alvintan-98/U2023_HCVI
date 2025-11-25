//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//


#include "DspBoard.h"
//#include "StringTranslate.h"

#define DSP_BOARD_VERSION 1


bool DEBUG_DSP = false;

//////////////////////////////////////////////////////////////////////
// Base DSP Board Support
//////////////////////////////////////////////////////////////////////

StiDspShadow::StiDspShadow ()
{
    m_hs = NULL;
    memset(&m_memory, 0, sizeof(m_memory));
    memset(reinterpret_cast<void*>(&m_altHs), 0, sizeof(m_altHs));
    m_altHs.m_key = DIG_HS_KEY;
    
    for (int pin = 1 ; pin <= DSP_PINS ; pin++)
    {
        m_altHs.channelStatus[pin-1].range.a = AWG_RANGE_4V;
        m_altHs.channelStatus[pin-1].filter.a = AWG_FILTER_BYPASS;
        m_altHs.channelStatus[pin-1].trigger.a = AWG_TRIGGER_CPU;
        //m_altHs.channelStatus[pin-1].connection = DSP_DISCONNECTED;
        m_altHs.SetConnection( pin-1, DSP_DISCONNECTED );
        m_altHs.channelStatus[pin-1].timeOut = 0.0;
        m_altHs.channelStatus[pin-1].clock = DSP_CLOCK_A;
        m_altHs.channelStatus[pin-1].marker = DSP_MARKER_NONE;
        m_altHs.channelStatus[pin-1].coupler = DIG_AC_COUPLED;
        m_altHs.channelStatus[pin-1].imped = DIG_IMPED_HIGH;
        m_altHs.channelStatus[pin-1].overRangeWarnDisabled = FALSE;
        m_altHs.channelStatus[pin-1].startAddress = 0L;
        m_altHs.channelStatus[pin-1].numPoints = 0L;
        m_altHs.channelStatus[pin-1].offset = 0.0;
    }
        
}

StiDspShadow::StiDspShadow (const StiDspShadow& source)
{
    *this = source;
}

StiDspShadow& StiDspShadow::operator = (const StiDspShadow& source)
{
    memcpy(&m_memory, &source.m_memory, sizeof(m_memory));
    memcpy(&m_altHs, &source.m_altHs, sizeof(m_altHs));
    return *this;
}

StiDspShadow::~StiDspShadow ()
{
}

void StiDspShadow::ShadowData (UINT pin, ULONG startAddress, ULONG numPoints, STEPREG* data)
{
	ULONG shadowAddress;

	shadowAddress = startAddress & (DSP_MEM_SIZE_EMUL - 1);
    if (shadowAddress + numPoints > DSP_MEM_SIZE_EMUL)
        numPoints = DSP_MEM_SIZE_EMUL - startAddress;
//    memcpy(&m_memory.dataIO[pin][startAddress], data, numPoints * sizeof(STEPREG));
}

DspHardwareStatus* StiDspShadow::GetHs (void) 
{    
    if (m_hs)
        return m_hs;
    else
        return &m_altHs;
}

DIG_CONNECTIONTYPE DspHardwareStatus::SetSwitches( UINT chan, DIG_CONNECTIONTYPE  connection )
{
    switch ( connection ) 
    {
        case DIG_DISCONNECTED:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;
            
        case DIG_SINGLE_ENDED_POS:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      TRUE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_SINGLE_ENDED_NEG:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      TRUE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_DIFFERENTIAL:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      TRUE;
            channelStatus[chan].DutNegSwitch =      TRUE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_AUX_J1:
            channelStatus[chan].coax1Connect   =    TRUE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   TRUE;
            channelStatus[chan].CoaxSwitch   =      TRUE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_AUX_J2:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    TRUE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      TRUE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_ABUS_SINGLE_ENDED_POS:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    TRUE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;

        case DIG_ABUS_SINGLE_ENDED_NEG:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    TRUE;
            break;

        case DIG_ABUS_DIFFERENTIAL:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    TRUE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    TRUE;
            break;

        case DIG_CALBUS_SINGLE_ENDED_POS:
        case DIG_CALBUS_SINGLE_ENDED_NEG:
        case DIG_CALBUS_DIFFERENTIAL:
            channelStatus[chan].coax1Connect   =    FALSE;
            channelStatus[chan].coax2Connect   =    FALSE;
            channelStatus[chan].CoaxJ12Switch   =   FALSE;
            channelStatus[chan].CoaxSwitch   =      FALSE;
            channelStatus[chan].AnaPosSwitch   =    FALSE;
            channelStatus[chan].DutPosSwitch =      FALSE;
            channelStatus[chan].DutNegSwitch =      FALSE;
            channelStatus[chan].AnaNegSwitch   =    FALSE;
            break;
  
  }
  
  return connection;
}

DIG_CONNECTIONTYPE  DspHardwareStatus::SetConnection( UINT chan, DIG_CONNECTIONTYPE connection )
{ 
  if (chanOk(chan))
  {
      channelStatus[chan].connection = connection;
      SetSwitches( chan, connection );
      return channelStatus[chan].connection;
  }
  
  return channelStatus[0].connection;
}

void StiDspShadow::SetClockFreq (DSP_DDSTYPE dds, double freq) 
{
	DspHardwareStatus* hs = &m_altHs;
	if (m_hs)
		hs = m_hs;
	if (dds <= DSP_DDS_P)
		hs->dspStatus.clockFreqs[dds] = freq;

	switch( dds )
	{
		case DSP_DDS_P :
			hs->channelStatus[ 0 ].pClockFreq = freq;
			hs->channelStatus[ 1 ].pClockFreq = freq;
			break;
		case DSP_DDS_A :
			if ( hs->channelStatus[ 0 ].clock == DSP_CLOCK_A )
			{
				hs->channelStatus[ 0 ].sampleRate = freq;
				hs->channelStatus[ 0 ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
				hs->channelStatus[ 0 ].clockAB    = DSP_GDT_CLOCK_A;
			}
			if ( hs->channelStatus[ 1 ].clock == DSP_CLOCK_A )
			{
				hs->channelStatus[ 1 ].sampleRate = freq;
				hs->channelStatus[ 1 ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
				hs->channelStatus[ 1 ].clockAB    = DSP_GDT_CLOCK_A;
			}
			break;
		case DSP_DDS_B :
			if ( hs->channelStatus[ 0 ].clock == DSP_CLOCK_B )
			{
				hs->channelStatus[ 0 ].sampleRate = freq;
				hs->channelStatus[ 0 ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
				hs->channelStatus[ 0 ].clockAB    = DSP_GDT_CLOCK_B;
			}
			if ( hs->channelStatus[ 1 ].clock == DSP_CLOCK_B )
			{
				hs->channelStatus[ 1 ].sampleRate = freq;
				hs->channelStatus[ 1 ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
				hs->channelStatus[ 1 ].clockAB    = DSP_GDT_CLOCK_B;
			}
			break;
	}
#if 0
	printf( "\tSetClockFreq( dds %d, freq %.3f ) :: clk0 %d <%d> sr0 %.5f : clk1 %d <%d> sr1 %.5f\n", dds, freq, 
			hs->channelStatus[ 0 ].gdtClock, hs->channelStatus[ 0 ].clockAB, hs->channelStatus[ 0 ].sampleRate,
			hs->channelStatus[ 1 ].gdtClock, hs->channelStatus[ 1 ].clockAB, hs->channelStatus[ 1 ].sampleRate );
#endif
}

void StiDspShadow::SetPClockMode (DSP_PCLOCKMODE mode)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->dspStatus.pClockMode		  = mode;
    hs->channelStatus[ 0 ].pClockMode = mode;
    hs->channelStatus[ 1 ].pClockMode = mode;
}

void StiDspShadow::SetStart (UINT pin, ULONG startAddress, ULONG numPoints, DSP_TRIGGERSRC trigger, USHORT loopCount, BOOL chanBUseChanAStart)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].startAddress	= startAddress;
    hs->channelStatus[pin].endAddress	= startAddress + numPoints - 1;
    if ( hs->channelStatus[pin].endAddress < (signed int)(hs->channelStatus[pin].startAddress) )
	{
		hs->channelStatus[pin].endAddress = hs->channelStatus[pin].startAddress;
	}
    hs->channelStatus[pin].numPoints	= numPoints;
    hs->channelStatus[pin].trigger		= trigger;
    hs->channelStatus[pin].loopCount	= loopCount;
}

void StiDspShadow::SetTrigger (UINT pin, DSP_TRIGGERSRC trigger )
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].trigger = trigger;
}

BOOL StiDspShadow::HardwareStatusValid()
{
    BOOL valid = FALSE;
    if (m_hs)
        if (m_hs->m_key == DSP_HS_KEY)
            valid = TRUE;
    return valid;
}

void StiDspShadow::SetupHardwareStatus(char* ptr, BOOL initialize)
{
//---------------------------------------------------------------------------
// ptr is an address in a shared memory mapped file.
//---------------------------------------------------------------------------
    m_hs = (DspHardwareStatus *)ptr;
    if (initialize)
    {
        ASSERT(sizeof(m_altHs) < SLOT_SHADOW_SIZE);
        memset(ptr, 0, SLOT_SHADOW_SIZE);
        memcpy(m_hs, &m_altHs, sizeof(m_altHs));
    }
}

void StiDspShadow::SetRange(UINT pin, DSP_RANGETYPE range)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].range = range;
}

void StiDspShadow::SetConnection(UINT pin, AWG_CONNECTIONTYPE connection)
{
    DspHardwareStatus* hs = &m_altHs;

    if ( m_hs )
        hs = m_hs;

	// display latest connection action
	// adjust coaxial connections accordingly

    hs->SetConnection( pin, connection );
    
	hs->channelStatus[pin].gdtConnection = connection;

	hs->channelStatus[pin].relays[ AWG_DUT_POS ] = DSP_RELAY_OPEN;
	hs->channelStatus[pin].relays[ AWG_DUT_NEG ] = DSP_RELAY_OPEN;
	hs->channelStatus[pin].relays[ AWG_ANALOG1 ] = DSP_RELAY_OPEN;
	hs->channelStatus[pin].relays[ AWG_ANALOG2 ] = DSP_RELAY_OPEN;
	hs->channelStatus[pin].relays[ AWG_COAX1 ]   = DSP_RELAY_OPEN;
	hs->channelStatus[pin].relays[ AWG_COAX2 ]   = DSP_RELAY_OPEN;

	switch ( connection ) 
	{

	case AWG_DISCONNECTED:
		hs->channelStatus[pin].coax1Connect = FALSE;
		hs->channelStatus[pin].coax2Connect = FALSE;

	case AWG_SINGLE_ENDED_POS:
	case AWG_SINGLE_ENDED_NEG:		
	case AWG_DIFFERENTIAL:			
	case AWG_ABUS_SINGLE_ENDED_POS:
	case AWG_ABUS_SINGLE_ENDED_NEG:	
        case AWG_ABUS_DIFFERENTIAL:
        case AWG_CALBUS_SINGLE_ENDED_POS:
	case AWG_CALBUS_SINGLE_ENDED_NEG:	
        case AWG_CALBUS_DIFFERENTIAL:    
		hs->channelStatus[pin].connection = connection;
		break;

	case AWG_AUX_J1:
		hs->channelStatus[pin].coax1Connect = TRUE;
		if (hs->channelStatus[pin].connection == AWG_DISCONNECTED)
			hs->channelStatus[pin].connection = connection;
		break;

	case AWG_AUX_J2:
		hs->channelStatus[pin].coax2Connect = TRUE;
		if (hs->channelStatus[pin].connection == AWG_DISCONNECTED)
			hs->channelStatus[pin].connection = connection;

		break;

	}

	switch ( hs->channelStatus[pin].connection )
	{
		case AWG_SINGLE_ENDED_POS:
			hs->channelStatus[pin].relays[ AWG_DUT_POS ] = DSP_RELAY_CLOSE;
			break;
		case AWG_SINGLE_ENDED_NEG:		
			hs->channelStatus[pin].relays[ AWG_DUT_NEG ] = DSP_RELAY_CLOSE;
			break;
		case AWG_DIFFERENTIAL:			
			hs->channelStatus[pin].relays[ AWG_DUT_POS ] = DSP_RELAY_CLOSE;
			hs->channelStatus[pin].relays[ AWG_DUT_NEG ] = DSP_RELAY_CLOSE;
			break;
		case AWG_ABUS_SINGLE_ENDED_POS:
			hs->channelStatus[pin].relays[ AWG_ANALOG1 ] = DSP_RELAY_CLOSE;
			break;
		case AWG_ABUS_SINGLE_ENDED_NEG:	
			hs->channelStatus[pin].relays[ AWG_ANALOG2 ] = DSP_RELAY_CLOSE;
			break;
		case AWG_ABUS_DIFFERENTIAL:
			hs->channelStatus[pin].relays[ AWG_ANALOG1 ] = DSP_RELAY_CLOSE;
			hs->channelStatus[pin].relays[ AWG_ANALOG2 ] = DSP_RELAY_CLOSE;
			break;
		case AWG_DISCONNECTED:
		default :
			break;

	}

	if ( hs->channelStatus[pin].coax1Connect )
	{
		hs->channelStatus[pin].relays[ AWG_COAX1 ] = DSP_RELAY_CLOSE;
	}
	if ( hs->channelStatus[pin].coax2Connect )
	{
		hs->channelStatus[pin].relays[ AWG_COAX2 ] = DSP_RELAY_CLOSE;
	}

}

void StiDspShadow::SetFilter(UINT pin, DSP_FILTERTYPE filter)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].filter = filter;
}

void StiDspShadow::SetMarker(UINT pin, ULONG startAddress, ULONG numPoints, DSP_MARKERTYPE marker)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].marker = marker;
    hs->channelStatus[pin].markerStartAddr	= startAddress;
    hs->channelStatus[pin].markerEndAddr	= startAddress + numPoints - 1;
    if ( hs->channelStatus[pin].markerEndAddr < (signed int)(hs->channelStatus[pin].markerStartAddr) )
	{
		hs->channelStatus[pin].markerEndAddr = hs->channelStatus[pin].markerStartAddr;
	}
    hs->channelStatus[pin].markerNumPoints	= numPoints;
}

void StiDspShadow::SetSelectedClock (UINT pin, DSP_CLOCKSELECT clock)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].clock = clock;
	switch( clock )
	{
		case DSP_CLOCK_SCB :
			hs->channelStatus[ pin ].sampleRate = 0.0;
			hs->channelStatus[ pin ].gdtClock   = DSP_GDT_UNKNOWN_CLOCK;
			hs->channelStatus[ pin ].clockAB = ( pin == 0 ) ? DSP_GDT_CLOCK_A : DSP_GDT_CLOCK_B;
			break;
		case DSP_CLOCK_A :
			hs->channelStatus[ pin ].sampleRate = hs->dspStatus.clockFreqs[ clock - 1 ];
			hs->channelStatus[ pin ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
			hs->channelStatus[ pin ].clockAB    = DSP_GDT_CLOCK_A;
			break;
		case DSP_CLOCK_B :
			hs->channelStatus[ pin ].sampleRate = hs->dspStatus.clockFreqs[ clock - 1 ];
			hs->channelStatus[ pin ].gdtClock   = DSP_GDT_INTERNAL_CLOCK;
			hs->channelStatus[ pin ].clockAB    = DSP_GDT_CLOCK_B;
			break;
	   case	DSP_CLOCK_SYNC_1 :
	   case	DSP_CLOCK_SYNC_2 :
	   case	DSP_CLOCK_SYNC_3 :
	   case	DSP_CLOCK_SYNC_4 :
	   case	DSP_CLOCK_SYNC_5 :
	   case	DSP_CLOCK_SYNC_6 :
	   case	DSP_CLOCK_SYNC_7 :
	   case	DSP_CLOCK_SYNC_8 :
			//	hs->channelStatus[ pin ].sampleRate = 0.0;
			hs->channelStatus[ pin ].gdtClock   = DSP_GDT_CLOCK_SELECT(clock - 7 );
			break;

	}
#if 0
	printf( "\tSetSelectedClock( pin %d, clock %d ) :: clk %d <%d> sr %.5f\n", pin, clock, 
			hs->channelStatus[ pin ].gdtClock, hs->channelStatus[ pin ].clockAB, hs->channelStatus[ pin ].sampleRate );
#endif
}

void StiDspShadow::SetCoupler(UINT pin, DIG_COUPLERTYPE coupler)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].coupler = coupler;
}

void StiDspShadow::SetImped(UINT pin, DIG_IMPEDTYPE imped)
{
    DspHardwareStatus* hs = &m_altHs;
    if (m_hs)
        hs = m_hs;
    hs->channelStatus[pin].imped = imped;
}

void StiDspShadow::SetOverRangeWarning(UINT pin, BOOL disabled)
{
    DspChannelState *hs = &m_altHs.channelStatus[pin];
	if (m_hs)
		hs = &m_hs->channelStatus[pin];

	hs->overRangeWarnDisabled = disabled;
}


void StiDspShadow::SetRunningState(UINT pin, BOOL state)
{
    DspChannelState *hs = &m_altHs.channelStatus[pin];
	if (m_hs)
		hs = &m_hs->channelStatus[pin];

	hs->isRunning=state;

	 if ( state )
	 {
		hs->runState 				= DSP_STATE_RUNNING;
		hs->relays[ AWG_AMP_INPUT ] = DSP_RELAY_OPEN;
	 }
	 else
	 {
		hs->runState = DSP_STATE_IDLE;
	 }
}

void StiDspShadow::SetBoardVersion(UINT version)
{
	DspHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->version = version;
}

void StiDspShadow::SetBoardRevision(UINT revision)
{
	DspHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	hs->revision = revision;
}

void StiDspShadow::SetPinNumber (UINT pin, int pinNumber)
{
	DspHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    hs->channelStatus[pin].pinNumber = pinNumber;
}

int StiDspShadow::GetPinNumber (UINT pin)
{
	DspHardwareStatus	*hs = &m_altHs;
	if(m_hs)
		hs = m_hs;
    return hs->channelStatus[pin].pinNumber;
//    return GetChannel(pin).pinNumber;
}


DSP_RANGETYPE		StiDspShadow::GetRange		(UINT pin)
{
    DspChannelState *hs = &m_altHs.channelStatus[pin];
	if (m_hs)
		hs = &m_hs->channelStatus[pin];

	return hs->range;
}


DSP_CONNECTIONTYPE	StiDspShadow::GetConnection	(UINT pin)
{
    DspChannelState *hs = &m_altHs.channelStatus[pin];
	if (m_hs)
		hs = &m_hs->channelStatus[pin];

	return hs->connection;
}

DSP_FILTERTYPE		StiDspShadow::GetFilter		(UINT pin)
{
    DspChannelState *hs = &m_altHs.channelStatus[pin];
	if (m_hs)
		hs = &m_hs->channelStatus[pin];

	return hs->filter;
}


UINT	StiDspShadow::GetBoardVersion (void)
{
	DspHardwareStatus *hs = &m_altHs;
	if (m_hs)
		hs = m_hs;

	return hs->version;
}



//---------------------------------------------------------------------------

StiDspBoard::StiDspBoard ()
{
//	ResetRegisterShadow();
}

StiDspBoard::StiDspBoard (const StiDspBoard& source)
{
    *this = source;
}

StiDspBoard& StiDspBoard::operator = (const StiDspBoard& source)
{
    m_shadow = source.m_shadow;
    return *this;
}

StiDspBoard::~StiDspBoard ()
{
}

//IMPLEMENT_SERIAL (StiDspBoard, CObject, 0x0001)
void StiDspBoard::Serialize(CArchive& ar)
{
    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DSP_BOARD_VERSION;
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DSP_BOARD_VERSION)
            MakeFileError ("Dsp Board", OEMTESTER_VERSION + DSP_BOARD_VERSION, version); 
	}
}

void StiDspBoard::SetHardwareStatusAddress(char* ptr, BOOL initialize)
{
    StiTestHeadBoard::SetHardwareStatusAddress(ptr, initialize);
    m_shadow.SetupHardwareStatus (ptr, initialize);
}



//////////////////////////////////////////////////////////////////////
// AWG Board Support
//////////////////////////////////////////////////////////////////////

#define AWG_BOARD_VERSION		3
#define AWG_NEW_FDAC_FACTOR_VER	3
#define AWG_VER1_OLD_CAL		2
#define AWG_VER0_BOARD_VERSION	1

//---------------------------------------------------------------------------

StiAwgCalibration::StiAwgCalibration ()
{
	int i, j, k, m;

    for (i = 0 ; i < AWG_PINS ; i++)
        for (j = 0 ; j < AWG_POLES ; j++)
			for (k = 0 ; k < AWG_NRANGES ; k++)
				for (m = 0; m < AWG_NFILTERS; m++)
				{
					SetOffsetGain   (i, j, k, m, 1.0);
					SetOffsetOffset (i, j, k, m, 0.0);
					SetFsGain		(i, j, k, m, 1.0);
					SetFsOffset		(i, j, k, m, 0.0);
					SetForceGain	(i, j, k, m, 1.0);
					SetForceOffset	(i, j, k, m, 0.0);
				}
}

StiAwgCalibration::StiAwgCalibration (const StiAwgCalibration& source)
{
    *this = source;
}

StiAwgCalibration& StiAwgCalibration::operator = (const StiAwgCalibration& source)
{
	int i, j, k, m;

    for (i = 0 ; i < AWG_PINS ; i++)
        for (j = 0 ; j < AWG_POLES ; j++)
			for (k = 0 ; k < AWG_NRANGES; k++)
				for (m = 0; m < AWG_NFILTERS; m++)
				{
                    SetFsGain     (i, j, k, m, source.GetFsGain    (i, j, k, m));
                    SetFsOffset   (i, j, k, m, source.GetFsOffset  (i, j, k, m));
                    SetOffsetGain   (i, j, k, m, source.GetOffsetGain  (i, j, k, m));
                    SetOffsetOffset (i, j, k, m, source.GetOffsetOffset(i, j, k, m));
                    SetForceGain   (i, j, k, m, source.GetForceGain  (i, j, k, m));
                    SetForceOffset (i, j, k, m, source.GetForceOffset(i, j, k, m));
				}
    return *this;
}

StiAwgCalibration::~StiAwgCalibration ()
{
}

//IMPLEMENT_SERIAL (StiAwgCalibration, CObject, 0x0001)
void StiAwgCalibration::Serialize(CArchive& ar)
{
	int i, j, k, l;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWG_NEW_FDAC_FACTOR_VER;
        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_NFILTERS; l++)
	                {
			           ar << GetFsGain    (i, j, k, l);
			           ar << GetFsOffset  (i, j, k, l);
			           ar << GetOffsetGain  (i, j, k, l);
			           ar << GetOffsetOffset(i, j, k, l);
	                }
       for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_NFILTERS; l++)
	                {
			           ar << GetForceGain  (i, j, k, l);
			           ar << GetForceOffset(i, j, k, l);
	                }
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWG_BOARD_VERSION)
            MakeFileError ("Awg Board Calibration", OEMTESTER_VERSION + AWG_BOARD_VERSION, version); 

        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_NFILTERS; l++)
		            {
                        ar >> m_fs  [i][j][k][l].gain  ;
                        ar >> m_fs  [i][j][k][l].offset;
                        ar >> m_offset[i][j][k][l].gain  ;
                        ar >> m_offset[i][j][k][l].offset;
	                }
        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_NFILTERS; l++)
		            {
                        ar >> m_force[i][j][k][l].gain  ;
                        ar >> m_force[i][j][k][l].offset;
	                }
	}
}

//IMPLEMENT_SERIAL for Ver1 old calibration (StiAwgCalibration, CObject, 0x0001)
void StiAwgCalibration::SerializeV1OldCal(CArchive& ar)
{
	int i, j, k, l;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWG_VER1_OLD_CAL;
        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_NFILTERS; l++)
	                {
			           ar << GetFsGain    (i, j, k, l);
			           ar << GetFsOffset  (i, j, k, l);
			           ar << GetOffsetGain  (i, j, k, l);
			           ar << GetOffsetOffset(i, j, k, l);
	                }
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWG_BOARD_VERSION)
            MakeFileError ("Awg Board Calibration", OEMTESTER_VERSION + AWG_BOARD_VERSION, version); 

		if ((version & 0x000000ff)==AWG_VER1_OLD_CAL)
		{
			for (i = 0 ; i < AWG_PINS ; i++)
				for (j = 0 ; j < AWG_POLES ; j++)
					for (k = 0 ; k < AWG_NRANGES ; k++)
						for (l = 0;l < AWG_NFILTERS; l++)
						{
							ar >> m_fs  [i][j][k][l].gain  ;
							ar >> m_fs  [i][j][k][l].offset;
							ar >> m_offset[i][j][k][l].gain  ;
							ar >> m_offset[i][j][k][l].offset;
						}
		}
	}
}

//IMPLEMENT_SERIAL (StiAwgCalibration, CObject, 0x0001)
void StiAwgCalibration::SerializeVer0(CArchive& ar)
{
	int i, j, k, l;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + AWG_VER0_BOARD_VERSION;
        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_VER0_NFILTERS; l++)
	                {
			           ar << GetFsGain    (i, j, k, l);
			           ar << GetFsOffset  (i, j, k, l);
			           ar << GetOffsetGain  (i, j, k, l);
			           ar << GetOffsetOffset(i, j, k, l);
	                }
	}
	else
	{
        int version;
        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWG_BOARD_VERSION)
            MakeFileError ("Awg Board Calibration", OEMTESTER_VERSION + AWG_BOARD_VERSION, version); 

        for (i = 0 ; i < AWG_PINS ; i++)
            for (j = 0 ; j < AWG_POLES ; j++)
				for (k = 0 ; k < AWG_NRANGES ; k++)
					for (l = 0;l < AWG_VER0_NFILTERS; l++)
		            {
                        ar >> m_fs  [i][j][k][l].gain  ;
                        ar >> m_fs  [i][j][k][l].offset;
                        ar >> m_offset[i][j][k][l].gain  ;
                        ar >> m_offset[i][j][k][l].offset;
	                }
	}
}


void StiAwgCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i, j, k, l;

	outFile.WriteString(
		"Pin,Pole,Range,Filter,FS Gain,FS Offset,Offset Gain,Offset Offset,Force Gain,Force Offset\n");
    for (i = 0 ; i < AWG_PINS ; i++)
	{
	  for (j = 0 ; j < AWG_POLES ; j++)
	  {
		for (k = 0 ; k < AWG_NRANGES ; k++)
		{
			for (l = 0;l < AWG_NFILTERS; l++)
			{
			  sprintf (tmp, "%d,%d,%d,%d,%.4lf,%.4lf,%.4lf,%.4lf,%.4lf,%.4lf\n",i+1,j+1,k+1,l+1,
//				  rXlat.EnumToString(j),
						GetFsGain    (i, j, k, l),
						GetFsOffset  (i, j, k, l),
						GetOffsetGain  (i, j, k, l),
						GetOffsetOffset(i, j, k, l),
						GetForceGain(i,j,k,l),
						GetForceOffset(i,j,k,l));

			  outFile.WriteString(tmp);
			}
			outFile.WriteString("\n");
		}
	  }
	}
}

int StiAwgCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
	inFile.ReadString(tmp, 512);     // Skip column heading.
	int ri=0;
	double rFsGain=0,rFsOffset=0,rOffsetGain=0,rOffsetOffset=0;
	int i, j, k, l;

    for (i = 0 ; i < AWG_PINS ; i++)
	{
	  for (j = 0 ; j < AWG_POLES ; j++)
      {
		for (k = 0 ; k < AWG_NRANGES ; k++)
		{
			for (l = 0 ; l < AWG_NFILTERS ; l++)
			{
				inFile.ReadString(tmp, 512);
				if (sscanf(tmp,
					"%d %*d %*d %*d %lf %lf %lf %lf",
					&ri,&rFsGain,&rFsOffset,
					&rOffsetGain,&rOffsetOffset)!=5)
				  return 1;
                if ((i+1)!=ri) return 1;
				SetFsGain    (i, j, k, l, rFsGain);
				SetFsOffset  (i, j, k, l, rFsOffset);
				SetOffsetGain  (i, j, k, l, rOffsetGain);
				SetOffsetOffset(i, j, k, l, rOffsetOffset);		
			}
		}
		inFile.ReadString(tmp, 512);
	  }

	}
	

return 0;
}

//---------------------------------------------------------------------------

StiAwgBoard::StiAwgBoard ()
{
	ResetRegisterShadow();
}

StiAwgBoard::StiAwgBoard (const StiAwgBoard& source)
{
    *this = source;
}

StiAwgBoard& StiAwgBoard::operator = (const StiAwgBoard& source)
{
    m_calibration = source.m_calibration;
    return *this;
}

StiAwgBoard::~StiAwgBoard ()
{
}

void StiAwgBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiAwgBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiAwgBoard, CObject, 0x0001)
void StiAwgBoard::Serialize(CArchive& ar)
{
	UINT	hwVer,
			awgBoardVer;

    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		sscanf(this->GetEEProm().GetBoardVersion(),"%2u",&hwVer);
		if (hwVer==0)
			awgBoardVer=AWG_VER0_BOARD_VERSION;
		else
			awgBoardVer=AWG_BOARD_VERSION;

		ar << OEMTESTER_VERSION + awgBoardVer;
	}
	else
	{
        int version;
        ar >> version;
		awgBoardVer=(version & 0x000000FF);

        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > AWG_BOARD_VERSION)
            MakeFileError ("Awg Board", OEMTESTER_VERSION + AWG_BOARD_VERSION, version); 
	}

	if (awgBoardVer == AWG_BOARD_VERSION)
		m_calibration.Serialize (ar);
	else if (awgBoardVer == AWG_VER1_OLD_CAL)
		m_calibration.SerializeV1OldCal(ar);
	else if (awgBoardVer == AWG_VER0_BOARD_VERSION)
		m_calibration.SerializeVer0(ar);
}

void StiAwgBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiAwgBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiAwgBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

////////////////////////////////////////////////////////////////////
// DIG Board Support
////////////////////////////////////////////////////////////////////

#define DIG_BOARD_VERSION				3
#define DIG_NEW_RANGE_COUNT_VERSION		3
#define DIG_NEW_FILTER_COUNT_VERSION	2
#define DIG_ORIGINAL_VERSION			1

//---------------------------------------------------------------------------

StiDigCalibration::StiDigCalibration ()
{
	int i, j, k, m;

    for (i = 0 ; i < DIG_PINS ; i++)
		for (j = 0 ; j < DIG_POLES ; j++)
			for (k = 0 ; k < DIG_NRANGES ; k++)
				for (m = 0 ; m < DIG_NFILTERS ; m++)
				{
					SetMeasureGain     (i, j, k, m, 1.0);
					SetMeasureOffset   (i, j, k, m, 0.0);
				}
}

StiDigCalibration::StiDigCalibration (const StiDigCalibration& source)
{
    *this = source;
}

StiDigCalibration& StiDigCalibration::operator = (const StiDigCalibration& source)
{
	int i, j, k, m;

    for (i = 0 ; i < DIG_PINS ; i++)
        for (j = 0 ; j < DIG_POLES ; j++)
	        for (k = 0 ; k < DIG_NRANGES ; k++)
				for (m = 0 ; m < DIG_NFILTERS ; m++)
	            {
				    SetMeasureGain     (i, j, k, m, source.GetMeasureGain    (i, j, k, m));
					SetMeasureOffset   (i, j, k, m, source.GetMeasureOffset  (i, j, k, m));
		        }
    return *this;
}

StiDigCalibration::~StiDigCalibration ()
{
}

//IMPLEMENT_SERIAL (StiDigCalibration, CObject, 0x0001)
void StiDigCalibration::Serialize(CArchive& ar)
{
	int i, j, k, m;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DIG_BOARD_VERSION;
        for (i = 0 ; i < DIG_PINS ; i++)
            for (j = 0 ; j < DIG_POLES ; j++)
		        for (k = 0 ; k < DIG_VER0_NRANGES ; k++)
					for (m = 0 ; m < DIG_NFILTERS ; m++)
	                {
						ar << GetMeasureGain    (i, j, k, m);
						ar << GetMeasureOffset  (i, j, k, m);
					}
		// write out new 250 mV range 
        for (i = 0 ; i < DIG_PINS ; i++)
            for (j = 0 ; j < DIG_POLES ; j++)
				for (m = 0 ; m < DIG_NFILTERS ; m++)
                {
					ar << GetMeasureGain    (i, j, 2, m);
					ar << GetMeasureOffset  (i, j, 2, m);
				}
	}
	else
	{
        int version;

        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIG_BOARD_VERSION)
            MakeFileError ("Dig Board Calibration", OEMTESTER_VERSION + DIG_BOARD_VERSION, version); 


        for (i = 0 ; i < DIG_PINS ; i++)
		{
            for (j = 0 ; j < DIG_POLES ; j++)
			{
		        for (k = 0 ; k < DIG_VER0_NRANGES ; k++)
				{
					for (m = 0 ; m < DIG_NFILTERS ; m++)
					{
						ar >> m_wf  [i][j][k][m].gain  ;
						ar >> m_wf  [i][j][k][m].offset;
					}
				}
			}
		}
		if ((version & 0x000000FF) >= DIG_NEW_RANGE_COUNT_VERSION)
		{
            for (i = 0 ; i < DIG_PINS ; i++)
			{
                for (j = 0 ; j < DIG_POLES ; j++)
				{
					for (m = 0 ; m < DIG_NFILTERS ; m++)
					{
						ar >> m_wf  [i][j][2][m].gain  ;
						ar >> m_wf  [i][j][2][m].offset;
					}
				}
			}
		}
	}
}

void StiDigCalibration::SerializeVer0(CArchive& ar)
{
	int i, j, k, m;

	if (ar.IsStoring())
	{
		ar << OEMTESTER_VERSION + DIG_NEW_FILTER_COUNT_VERSION;
        for (i = 0 ; i < DIG_PINS ; i++)
            for (j = 0 ; j < DIG_POLES ; j++)
		        for (k = 0 ; k < DIG_VER0_NRANGES ; k++)
					for (m = 0 ; m < DIG_NFILTERS ; m++)
	                {
						ar << GetMeasureGain    (i, j, k, m);
						ar << GetMeasureOffset  (i, j, k, m);
					}
	}
	else
	{
        int version;

        ar >> version;
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIG_BOARD_VERSION)
            MakeFileError ("Dig Board Calibration", OEMTESTER_VERSION + DIG_BOARD_VERSION, version); 


        for (i = 0 ; i < DIG_PINS ; i++)
		{
            for (j = 0 ; j < DIG_POLES ; j++)
			{
		        for (k = 0 ; k < DIG_VER0_NRANGES ; k++)
				{
					for (m = 0 ; m < DIG_NFILTERS ; m++)
					{
						ar >> m_wf  [i][j][k][m].gain  ;
						ar >> m_wf  [i][j][k][m].offset;
					}
				}
			}
		}
	}
}


void StiDigCalibration::SerializeTextOut(CStdioFile& outFile)
{
	char tmp[512];
	int i, j, k, m;


	outFile.WriteString("Pin\tPole\tRange\tFilter\tMeasure Gain\tMeasure Offset\n");
    for (i = 0 ; i < DIG_PINS ; i++)
	{
	  for (j = 0 ; j < DIG_POLES ; j++)
	  {
		  for (k = 0 ; k < DIG_NRANGES ; k++)
		  {
			  for (m = 0 ; m < DIG_NFILTERS ; m++)
			  {
				sprintf (tmp, "%d\t%d\t%d\t%d\t%.4lf\t\t%.5lf\n",i+1,j,k,m,GetMeasureGain(i, j, k, m),GetMeasureOffset(i, j, k, m));
				outFile.WriteString(tmp);
			  }
		  }
	  }
	  outFile.WriteString("\n");
	}
}

int StiDigCalibration::SerializeTextIn(CStdioFile& inFile)
{
	/*
	return values 
	0 - success
	1 - error while reading file
	*/

	char tmp[512];
    // char rangeString[64];
	inFile.ReadString(tmp, 512);     // Skip column heading.
	int ri=0,rj=0,rk=0,rm=0;
	double rWfGain=0,rWfOffset=0;
	int i, j, k, m=0;

    for (i = 0; i < DIG_PINS ; i++)
	{
	  for (j = 0; j < DIG_POLES ; j++)
      {
		 for (k = 0; k < DIG_NRANGES; k++)
		 {
			 for (m = 0; m < DIG_NFILTERS; m++)
			 {
				inFile.ReadString(tmp, 512);
				if (sscanf(tmp,"%d\t%d\t%d\t%d\t%lf\t\t%lf",&ri,&rj,&rk,&rm,&rWfGain,&rWfOffset)!=6)
					return 1;
//				rj = rXlat.StringToEnum(rangeString, DIG_RANGE_MAX);
				if (((i+1)!=ri) || (j!=rj) || (k != rk) || (m != rm)) 
					return 1;

				SetMeasureGain(i, j, k, m, rWfGain);
				SetMeasureOffset(i, j, k, m, rWfOffset);
			}
		 }
      }
	  inFile.ReadString(tmp, 512);	  
	}

return 0;
}


//---------------------------------------------------------------------------

StiDigBoard::StiDigBoard ()
{
	ResetRegisterShadow();
}

StiDigBoard::StiDigBoard (const StiDigBoard& source)
{
    *this = source;
}

StiDigBoard& StiDigBoard::operator = (const StiDigBoard& source)
{
	int i;

    m_calibration = source.m_calibration;

    for (i = 0 ; i < DIG_PINS ; i++)
    {
		m_measureType[i] = source.m_measureType[i];
 		m_measureBin[i] = source.m_measureBin[i];
 	}
    return *this;
}

StiDigBoard::~StiDigBoard ()
{
}

void StiDigBoard::CopyCalFactors (StiTestHeadBoard* source)
{
    StiTestHeadBoard::CopyCalFactors(source);
    m_calibration = ((StiDigBoard*) source)->m_calibration;
}

//IMPLEMENT_SERIAL (StiDigBoard, CObject, 0x0001)
void StiDigBoard::Serialize(CArchive& ar)
{
	int digBoardVer;
	UINT hwVer= 0;

    StiTestHeadBoard::Serialize(ar);
	if (ar.IsStoring())
	{
		sscanf(this->GetEEProm().GetBoardVersion(),"%2u",&hwVer);
		if (hwVer==0)
			digBoardVer=DIG_NEW_FILTER_COUNT_VERSION;
		else
			digBoardVer=DIG_BOARD_VERSION;

		ar << OEMTESTER_VERSION + digBoardVer;
	}
	else
	{
        int version;
        ar >> version;
		digBoardVer=(version & 0x000000FF);
        if ((version & 0x00FF0000) > OEMTESTER_VERSION || (version & 0x000000FF) > DIG_BOARD_VERSION)
            MakeFileError ("Dig Board", OEMTESTER_VERSION + DIG_BOARD_VERSION, version); 
	}
	if (digBoardVer==DIG_BOARD_VERSION)
	    m_calibration.Serialize (ar);
	else
		m_calibration.SerializeVer0 (ar);

}

void StiDigBoard::SerializeCal(CArchive& ar)
{
    m_calibration.Serialize(ar);
}

int StiDigBoard::SerializeCalTextIn(CStdioFile& inFile)
{
    StiTestHeadBoard::SerializeCalTextIn(inFile);
    return m_calibration.SerializeTextIn(inFile);
}

void StiDigBoard::SerializeCalTextOut(CStdioFile& outFile)
{
    StiTestHeadBoard::SerializeCalTextOut(outFile);
    m_calibration.SerializeTextOut(outFile);
}

// =========================================================================

//  Register code N
static UINT t_notLegalMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFFC0C0, 0xFFFFFFFF, 0xFFFFFE00, 0xFFFFFFFF, 0xFFFFFF80, 0xFFFFFFFF, 0xFFFFFF80, 0xFFFFFFFF,
    0xFFFFFC00, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFF, 0xFFFFFC00, 0xFFFFFFFF, 0xFFFFFFF8, 0xFFFFFFFF
};

BOOL StiDspBoard::IsRegisterIllegal (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
        return t_notLegalMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register codes S, M, or N
static UINT t_noShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0xFFFFE1FF, 0xFFFFFFFF, 0xFFFFFE3F, 0xFFFFFFFF, 0xFFFFFFBC, 0xFFFFFFFF, 0xFFFFFFBC, 0xFFFFFFFF,
    0xFFFFFD01, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFD01, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF
};

BOOL StiDspBoard::IsRegisterNoShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_noShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

//  Register code W
static UINT t_mustShadowMask  [REGISTER_SIZE / 32] =
{   // Table addressing right to left withing word, left to right within array.
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000002, 0x00000000, 0x00000007, 0x00000000, 0x00000002, 0x00000000, 0x00000007, 0x00000000
};

BOOL StiDspBoard::IsRegisterMustShadow (UINT regAddress)
{
    UINT registerMask = 1;
    registerMask <<= (regAddress % 32);
    if (regAddress < REGISTER_SIZE)
		return t_mustShadowMask[regAddress / 32] & registerMask;
    return FALSE;
}

static STEPREG t_resetRegisters[REGISTER_SIZE] = // DIG and AWG ?
{
    0x009E,     //   0 0X0000   S   DSP_BD_ID
    0x0200,     //   1 0X0001   S   DSP_BD_PPROM
    0x0000,     //   2 0X0002   S   DSP_BD_IRQ_EN
    0x0000,     //   3 0X0003   S   DSP_BD_IRQ
    0x0000,     //   4 0X0004   R/W DSP_BD_BCNT_H
    0x0000,     //   5 0X0005   R/W DSP_BD_BCNT_L
    0x0000,     //   6 0X0006   N
    0x0000,     //   7 0X0007   N
    0x0000,     //   8 0X0008   S   DSP_CONTROL
    0x0000,     //   9 0X0009   R/W DSP_SYN_DIR
    0x0000,     //  10 0X000A   R/W DSP_WFMC_CNFG
    0x0001,     //  11 0X000B   R/W DSP_WFMC_CNFG_DATA
    0x0000,     //  12 0X000C   R/W DSP_WFMC_WAIT
    0x0100,     //  13 0X000D   S   DSP_PLL_CNFG
    0x0000,     //  14 0X000E   N
    0x0000,     //  15 0X000F   N   
    0x0000,     //  16 0X0010   N   
    0x0000,     //  17 0X0011   N   
    0x0000,     //  18 0X0012   N   
    0x0000,     //  19 0X0013   N   
    0x0000,     //  20 0X0014   N   
    0x0000,     //  21 0X0015   N   
    0x0000,     //  22 0X0016   N   
    0x0000,     //  23 0X0017   N   
    0x0000,     //  24 0X0018   N
    0x0000,     //  25 0X0019   N
    0x0000,     //  26 0X001A   N
    0x0000,     //  27 0X001B   N   
    0x0000,     //  28 0X001C   N   
    0x0000,     //  29 0X001D   N
    0x0000,     //  30 0X001E   N
    0x0000,     //  31 0X001F   N   
    0x0000,     //  32 0X0020   N   
    0x0000,     //  33 0X0021   N   
    0x0000,     //  34 0X0022   N   
    0x0000,     //  35 0X0023   N   
    0x0000,     //  36 0X0024   N   
    0x0000,     //  37 0X0025   N   
    0x0000,     //  38 0X0026   N
    0x0000,     //  39 0X0027   N   
    0x0000,     //  40 0X0028   N   
    0x0000,     //  41 0X0029   N   
    0x0000,     //  42 0X002A   N   
    0x0000,     //  43 0X002B   N   
    0x0000,     //  44 0X002C   N   
    0x0000,     //  45 0X002D   N   
    0x0000,     //  46 0X002E   N
    0x0000,     //  47 0X002F   N
    0x0000,     //  48 0X0030   N
    0x0000,     //  49 0X0031   N
    0x0000,     //  50 0X0032   N
    0x0000,     //  51 0X0033   N
    0x0000,     //  52 0X0034   N
    0x0000,     //  53 0X0035   N
    0x0000,     //  54 0X0036   N
    0x0000,     //  55 0X0037   N
    0x0000,     //  56 0X0038   N
    0x0000,     //  57 0X0039   N
    0x0000,     //  58 0X003A   N
    0x0000,     //  59 0X003B   N
    0x0000,     //  60 0X003C   N
    0x0000,     //  61 0X003D   N
    0x0000,     //  62 0X003E   N
    0x0000,     //  63 0X003F   N
    0x003F,     //  64 0X0040   S   DSP_DDS_A_FUD
    0x003F,     //  65 0X0041   S   DSP_DDS_A_SND
    0x003F,     //  66 0X0042   S   DSP_DDS_B_FUD
    0x003F,     //  67 0X0043   S   DSP_DDS_B_SND
    0x003F,     //  68 0X0044   S   DSP_DDS_P_FUD
    0x003F,     //  69 0X0045   S   DSP_DDS_P_SND
    0x003F,     //  70 0X0046   R/W DSP_DUT_RLY
    0x000F,     //  71 0X0047   R/W DSP_ABUS_RLY
    0x007F,     //  72 0X0048   R/W DSP_CBUS_RLY
    0x007F,     //  73 0X0049   N
    0x007F,     //  74 0X004A   N
    0x007F,     //  75 0X004B   N
    0x007F,     //  76 0X004C   N
    0x007F,     //  77 0X004D   N
    0x007F,     //  78 0X004E   N
    0x007F,     //  79 0X004F   N
    0x007F,     //  80 0X0050   N
    0x007F,     //  81 0X0051   N
    0x007F,     //  82 0X0052   N
    0x007F,     //  83 0X0053   N
    0x007F,     //  84 0X0054   N
    0x007F,     //  85 0X0055   N
    0x007F,     //  86 0X0056   N
    0x007F,     //  87 0X0057   N
    0x007F,     //  88 0X0058   N
    0x007F,     //  89 0X0059   N
    0x007F,     //  90 0X005A   N
    0x007F,     //  91 0X005B   N
    0x007F,     //  92 0X005C   N
    0x007F,     //  93 0X005D   N
    0x007F,     //  94 0X005E   N
    0x007F,     //  95 0X005F   N
    0x007F,     //  96 0X0060   N
    0x007F,     //  97 0X0061   N
    0x007F,     //  98 0X0062   N
    0x007F,     //  99 0X0063   N
    0x007F,     // 100 0X0064   N
    0x007F,     // 101 0X0065   N
    0x007F,     // 102 0X0066   N
    0x007F,     // 103 0X0067   N
    0x007F,     // 104 0X0068   N
    0x007F,     // 105 0X0069   N
    0x007F,     // 106 0X006A   N
    0x007F,     // 107 0X006B   N
    0x007F,     // 108 0X006C   N
    0x007F,     // 109 0X006D   N
    0x007F,     // 110 0X006E   N
    0x007F,     // 111 0X006F   N
    0x007F,     // 112 0X0070   N
    0x007F,     // 113 0X0071   N
    0x007F,     // 114 0X0072   N
    0x007F,     // 115 0X0073   N
    0x007F,     // 116 0X0074   N
    0x007F,     // 117 0X0075   N
    0x007F,     // 118 0X0076   N
    0x007F,     // 119 0X0077   N
    0x007F,     // 120 0X0078   N
    0x007F,     // 121 0X0079   N
    0x007F,     // 122 0X007A   N
    0x007F,     // 123 0X007B   N
    0x007F,     // 124 0X007C   N
    0x007F,     // 125 0X007D   N
    0x007F,     // 126 0X007E   N
    0x007F,     // 127 0X007F   N
    0x0000,     // 128 0X0080   R/W DSP_CLK_SEL_A
    0x0000,     // 129 0X0081   R/W DSP_DMA_CTRL_A
    0x0000,     // 130 0X0082   S   DSP_DMA_ADDR_L_A
    0x0000,     // 131 0X0083   S   DSP_DMA_ADDR_H_A
    0x0000,     // 132 0X0084   M   DSP_DMA_DATA_L_A
    0x0000,     // 133 0X0085   M   DSP_DMA_DATA_H_A
    0x0000,     // 134 0X0086   R/W DSP_SYN_CTRL_A
    0x0000,     // 135 0X0087   N
    0x0000,     // 136 0X0088   N
    0x0000,     // 137 0X0089   N
    0x0000,     // 138 0X008A   N
    0x0000,     // 139 0X008B   N
    0x0000,     // 140 0X008C   N
    0x0000,     // 141 0X008D   N
    0x0000,     // 142 0X008E   N
    0x0000,     // 143 0X008F   N
    0x0000,     // 144 0X0090   N
    0x0000,     // 145 0X0091   N
    0x0000,     // 146 0X0092   N
    0x0000,     // 147 0X0093   N
    0x0000,     // 148 0X0094   N
    0x0000,     // 149 0X0095   N
    0x0000,     // 150 0X0096   N
    0x0000,     // 151 0X0097   N
    0x0000,     // 152 0X0098   N
    0x0000,     // 153 0X0099   N
    0x0000,     // 154 0X009A   N
    0x0000,     // 155 0X009B   N
    0x0000,     // 156 0X009C   N
    0x0000,     // 157 0X009D   N
    0x0000,     // 158 0X009E   N
    0x0000,     // 159 0X009F   N
    0x0000,     // 160 0X00A0   N
    0x0000,     // 161 0X00A1   N
    0x0000,     // 162 0X00A2   N
    0x0000,     // 163 0X00A3   N
    0x0000,     // 164 0X00A4   N
    0x0000,     // 165 0X00A5   N
    0x0000,     // 166 0X00A6   N
    0x0000,     // 167 0X00A7   N
    0x0000,     // 168 0X00A8   N
    0x0000,     // 169 0X00A9   N
    0x0000,     // 170 0X00AA   N
    0x0000,     // 171 0X00AB   N
    0x0000,     // 172 0X00AC   N
    0x0000,     // 173 0X00AD   N
    0x0000,     // 174 0X00AE   N
    0x0000,     // 175 0X00AF   N
    0x0000,     // 176 0X00B0   N
    0x0000,     // 177 0X00B1   N
    0x0000,     // 178 0X00B2   N
    0x0000,     // 179 0X00B3   N
    0x0000,     // 180 0X00B4   N
    0x0000,     // 181 0X00B5   N
    0x0000,     // 182 0X00B6   N
    0x0000,     // 183 0X00B7   N
    0x0000,     // 184 0X00B8   N
    0x0000,     // 185 0X00B9   N
    0x0000,     // 186 0X00BA   N
    0x0000,     // 187 0X00BB   N
    0x0000,     // 188 0X00BC   N
    0x0000,     // 189 0X00BD   N
    0x0000,     // 190 0X00BE   N
    0x0000,     // 191 0X00BF   N
    0x0000,     // 192 0X00C0   R/W  DSP_CLK_SEL_B
    0x0000,     // 193 0X00C1   R/W  DSP_DMA_CTRL_B
    0x0000,     // 194 0X00C2   S    DSP_DMA_ADDR_L_B
    0x0000,     // 195 0X00C3   S    DSP_DMA_ADDR_H_B
    0x0000,     // 196 0X00C4   M    DSP_DMA_DATA_L_B
    0x0000,     // 197 0X00C5   M    DSP_DMA_DATA_H_B
    0x0000,     // 198 0X00C6   R/W  DSP_SYN_CTRL_B
    0x0000,     // 199 0X00C7   N
    0x0000,     // 200 0X00C8   N
    0x0000,     // 201 0X00C9   N
    0x0000,     // 202 0X00CA   N
    0x0000,     // 203 0X00CB   N
    0x0000,     // 204 0X00CC   N
    0x0000,     // 205 0X00CD   N
    0x0000,     // 206 0X00CE   N
    0x0000,     // 207 0X00CF   N
    0x0000,     // 208 0X00D0   N
    0x0000,     // 209 0X00D1   N
    0x0000,     // 210 0X00D2   N
    0x0000,     // 211 0X00D3   N
    0x0000,     // 212 0X00D4   N
    0x0000,     // 213 0X00D5   N
    0x0000,     // 214 0X00D6   N
    0x0000,     // 215 0X00D7   N
    0x0000,     // 216 0X00D8   N
    0x0000,     // 217 0X00D9   N
    0x0000,     // 218 0X00DA   N
    0x0000,     // 219 0X00DB   N
    0x0000,     // 220 0X00DC   N
    0x0000,     // 221 0X00DD   N
    0x0000,     // 222 0X00DE   N
    0x0000,     // 223 0X00DF   N
    0x0000,     // 224 0X00E0   N
    0x0000,     // 225 0X00E1   N
    0x0000,     // 226 0X00E2   N
    0x0000,     // 227 0X00E3   N
    0x0000,     // 228 0X00E4   N
    0x0000,     // 229 0X00E5   N
    0x0000,     // 230 0X00E6   N
    0x0000,     // 231 0X00E7   N
    0x0000,     // 232 0X00E8   N
    0x0000,     // 233 0X00E9   N
    0x0000,     // 234 0X00EA   N
    0x0000,     // 235 0X00EB   N
    0x0000,     // 236 0X00EC   N
    0x0000,     // 237 0X00ED   N
    0x0000,     // 238 0X00EE   N
    0x0000,     // 239 0X00EF   N
    0x0000,     // 240 0X00F0   N
    0x0000,     // 241 0X00F1   N
    0x0000,     // 242 0X00F2   N
    0x0000,     // 243 0X00F3   N
    0x0000,     // 244 0X00F4   N
    0x0000,     // 245 0X00F5   N
    0x0000,     // 246 0X00F6   N
    0x0000,     // 247 0X00F7   N
    0x0000,     // 248 0X00F8   N
    0x0000,     // 249 0X00F9   N
    0x0000,     // 250 0X00FA   N
    0x0000,     // 251 0X00FB   N
    0x0000,     // 252 0X00FC   N
    0x0000,     // 253 0X00FD   N
    0x0000,     // 254 0X00FE   N
    0x0000,     // 255 0X00FF   N
    0x0003,     // 256 0X0100   S   DSP_AWG_VER_A           DSP_DIG_VER_A
    0x0000,     // 257 0X0101   W   DSP_AWG_CTRL_A          DSP_DIG_CTRL_A
    0x0000,     // 258 0X0102   R/W DSP_AWG_ADDR_L_A        DSP_DIG_ADDR_L_A
    0x0000,     // 259 0X0103   R/W DSP_AWG_ADDR_H_A        DSP_DIG_ADDR_H_A
    0x0000,     // 260 0X0104   R/W DSP_AWG_LEN_L_A         DSP_DIG_LEN_L_A
    0x0000,     // 261 0X0105   R/W DSP_AWG_LEN_H_A         DSP_DIG_LEN_H_A
    0x0000,     // 262 0X0106   R/W DSP_AWG_LOOP_COUNT_A    DSP_DIG_STATUS_A
    0x0000,     // 263 0X0107   R/W DSP_AWG_FORCE_A
    0x0000,     // 264 0X0108   S   DSP_AWG_STATUS_A
    0x0000,     // 265 0X0109   R/W DSP_AWG_SYN_SEL_A
    0x0000,     // 266 0X010A   N    
    0x0000,     // 267 0X010B   N    
    0x0000,     // 268 0X010C   N                           
    0x0000,     // 269 0X010D   N                           
    0x0000,     // 270 0X010E   N                           
    0x0000,     // 271 0X010F   N                           
    0x0000,     // 272 0X0110   N                           
    0x0000,     // 273 0X0111   N                           
    0x0000,     // 274 0X0112   N                           
    0x0000,     // 275 0X0113   N                           
    0x0000,     // 276 0X0114   N    
    0x0000,     // 277 0X0115   N    
    0x0000,     // 278 0X0116   N    
    0x0000,     // 279 0X0117   N    
    0x0000,     // 280 0X0118   N    
    0x0000,     // 281 0X0119   N    
    0x0000,     // 282 0X011A   N    
    0x0000,     // 283 0X011B   N    
    0x0000,     // 284 0X011C   N    
    0x0000,     // 285 0X011D   N
    0x0000,     // 286 0X011E   N
    0x0000,     // 287 0X011F   N
    0x0000,     // 288 0X0120   N
    0x0000,     // 289 0X0121   N
    0x0000,     // 290 0X0122   N
    0x0000,     // 291 0X0123   N
    0x0000,     // 292 0X0124   N
    0x0000,     // 293 0X0125   N
    0x0000,     // 294 0X0126   N
    0x0000,     // 295 0X0127   N
    0x0000,     // 296 0X0128   N
    0x0000,     // 297 0X0129   N
    0x0000,     // 298 0X012A   N
    0x0000,     // 299 0X012B   N
    0x0000,     // 300 0X012C   N
    0x0000,     // 301 0X012D   N
    0x0000,     // 302 0X012E   N
    0x0000,     // 303 0X012F   N
    0x0000,     // 304 0X0130   N
    0x0000,     // 305 0X0131   N
    0x0000,     // 306 0X0132   N
    0x0000,     // 307 0X0133   N
    0x0000,     // 308 0X0134   N
    0x0000,     // 309 0X0135   N
    0x0000,     // 310 0X0136   N
    0x0000,     // 311 0X0137   N
    0x0000,     // 312 0X0138   N
    0x0000,     // 313 0X0139   N
    0x0000,     // 314 0X013A   N
    0x0000,     // 315 0X013B   N
    0x0000,     // 316 0X013C   N
    0x0000,     // 317 0X013D   N
    0x0000,     // 318 0X013E   N
    0x0000,     // 319 0X013F   N
    0x0000,     // 320 0X0140   W DSP_AWG_RLY_CTRL_A      DSP_DIG_RLY_CTRL_A
    0x0000,     // 321 0X0141   W DSP_AWG_RANGE_A
    0x0000,     // 322 0X0142   W DSP_AWG_OFF_DAC_A
    0x0000,     // 323 0X0143   N
    0x0000,     // 324 0X0144   N
    0x0000,     // 325 0X0145   N
    0x0000,     // 326 0X0146   N
    0x0000,     // 327 0X0147   N
    0x0000,     // 328 0X0148   N
    0x0000,     // 329 0X0149   N
    0x0000,     // 330 0X014A   N
    0x0000,     // 331 0X014B   N
    0x0000,     // 332 0X014C   N
    0x0000,     // 333 0X014D   N
    0x0000,     // 334 0X014E   N
    0x0000,     // 335 0X014F   N
    0x0000,     // 336 0X0150   N
    0x0000,     // 337 0X0151   N
    0x0000,     // 338 0X0152   N
    0x0000,     // 339 0X0153   N
    0x0000,     // 340 0X0154   N
    0x0000,     // 341 0X0155   N
    0x0000,     // 342 0X0156   N
    0x0000,     // 343 0X0157   N
    0x0000,     // 344 0X0158   N
    0x0000,     // 345 0X0159   N
    0x0000,     // 346 0X015A   N
    0x0000,     // 347 0X015B   N
    0x0000,     // 348 0X015C   N
    0x0000,     // 349 0X015D   N
    0x0000,     // 350 0X015E   N
    0x0000,     // 351 0X015F   N
    0x0000,     // 352 0X0160   N
    0x0000,     // 353 0X0161   N
    0x0000,     // 354 0X0162   N
    0x0000,     // 355 0X0163   N
    0x0000,     // 356 0X0164   N
    0x0000,     // 357 0X0165   N
    0x0000,     // 358 0X0166   N
    0x0000,     // 359 0X0167   N
    0x0000,     // 360 0X0168   N
    0x0000,     // 361 0X0169   N
    0x0000,     // 362 0X016A   N
    0x0000,     // 363 0X016B   N
    0x0000,     // 364 0X016C   N
    0x0000,     // 365 0X016D   N
    0x0000,     // 366 0X016E   N
    0x0000,     // 367 0X016F   N
    0x0000,     // 368 0X0170   N
    0x0000,     // 369 0X0171   N
    0x0000,     // 370 0X0172   N
    0x0000,     // 371 0X0173   N
    0x0000,     // 372 0X0174   N
    0x0000,     // 373 0X0175   N
    0x0000,     // 374 0X0176   N
    0x0000,     // 375 0X0177   N
    0x0000,     // 376 0X0178   N
    0x0000,     // 377 0X0179   N
    0x0000,     // 378 0X017A   N
    0x0000,     // 379 0X017B   N
    0x0000,     // 380 0X017C   N
    0x0000,     // 381 0X017D   N
    0x0000,     // 382 0X017E   N
    0x0000,     // 383 0X017F   N
    0x0003,     // 384 0X0180   S   DSP_AWG_VER_B           DSP_DIG_VER_B
    0x0000,     // 385 0X0181   W   DSP_AWG_CTRL_B          DSP_DIG_CTRL_B
    0x0000,     // 386 0X0182   R/W DSP_AWG_ADDR_L_B        DSP_DIG_ADDR_L_B
    0x0000,     // 387 0X0183   R/W DSP_AWG_ADDR_H_B        DSP_DIG_ADDR_H_B
    0x0000,     // 388 0X0184   R/W DSP_AWG_LEN_L_B         DSP_DIG_LEN_L_B
    0x0000,     // 389 0X0185   R/W DSP_AWG_LEN_H_B         DSP_DIG_LEN_H_B
    0x0000,     // 390 0X0186   R/W DSP_AWG_LOOP_COUNT_B    DSP_DIG_STATUS_B
    0x0000,     // 391 0X0187   R/W DSP_AWG_FORCE_B         
    0x0000,     // 392 0X0188   S   DSP_AWG_STATUS_B
    0x0000,     // 393 0X0189   R/W DSP_AWG_SYN_SEL_B
    0x0000,     // 394 0X018A   N   
    0x0000,     // 395 0X018B   N   
    0x0000,     // 396 0X018C   N   
    0x0000,     // 397 0X018D   N
    0x0000,     // 398 0X018E   N
    0x0000,     // 399 0X018F   N
    0x0000,     // 400 0X0190   N
    0x0000,     // 401 0X0191   N
    0x0000,     // 402 0X0192   N
    0x0000,     // 403 0X0193   N
    0x0000,     // 404 0X0194   N
    0x0000,     // 405 0X0195   N
    0x0000,     // 406 0X0196   N
    0x0000,     // 407 0X0197   N
    0x0000,     // 408 0X0198   N
    0x0000,     // 409 0X0199   N
    0x0000,     // 410 0X019A   N
    0x0000,     // 411 0X019B   N
    0x0000,     // 412 0X019C   N
    0x0000,     // 413 0X019D   N
    0x0000,     // 414 0X019E   N
    0x0000,     // 415 0X019F   N
    0x0000,     // 416 0X01A0   N
    0x0000,     // 417 0X01A1   N
    0x0000,     // 418 0X01A2   N
    0x0000,     // 419 0X01A3   N
    0x0000,     // 420 0X01A4   N
    0x0000,     // 421 0X01A5   N
    0x0000,     // 422 0X01A6   N
    0x0000,     // 423 0X01A7   N
    0x0000,     // 424 0X01A8   N
    0x0000,     // 425 0X01A9   N
    0x0000,     // 426 0X01AA   N
    0x0000,     // 427 0X01AB   N
    0x0000,     // 428 0X01AC   N
    0x0000,     // 429 0X01AD   N
    0x0000,     // 430 0X01AE   N
    0x0000,     // 431 0X01AF   N
    0x0000,     // 432 0X01B0   N
    0x0000,     // 433 0X01B1   N
    0x0000,     // 434 0X01B2   N
    0x0000,     // 435 0X01B3   N
    0x0000,     // 436 0X01B4   N
    0x0000,     // 437 0X01B5   N
    0x0000,     // 438 0X01B6   N
    0x0000,     // 439 0X01B7   N
    0x0000,     // 440 0X01B8   N
    0x0000,     // 441 0X01B9   N
    0x0000,     // 442 0X01BA   N
    0x0000,     // 443 0X01BB   N
    0x0000,     // 444 0X01BC   N
    0x0000,     // 445 0X01BD   N
    0x0000,     // 446 0X01BE   N
    0x0000,     // 447 0X01BF   N
    0x0000,     // 448 0X01C0   W DSP_AWG_RLY_CTRL_B      DSP_DIG_RLY_CTRL_B
    0x0000,     // 449 0X01C1   W DSP_AWG_RANGE_B
    0x0000,     // 450 0X01C2   W DSP_AWG_OFF_DAC_B
    0x0000,     // 451 0X01C3   N
    0x0000,     // 452 0X01C4   N
    0x0000,     // 453 0X01C5   N
    0x0000,     // 454 0X01C6   N
    0x0000,     // 455 0X01C7   N
    0x0000,     // 456 0X01C8   N
    0x0000,     // 457 0X01C9   N
    0x0000,     // 458 0X01CA   N
    0x0000,     // 459 0X01CB   N
    0x0000,     // 460 0X01CC   N
    0x0000,     // 461 0X01CD   N
    0x0000,     // 462 0X01CE   N
    0x0000,     // 463 0X01CF   N
    0x0000,     // 464 0X01D0   N
    0x0000,     // 465 0X01D1   N
    0x0000,     // 466 0X01D2   N
    0x0000,     // 467 0X01D3   N
    0x0000,     // 468 0X01D4   N
    0x0000,     // 469 0X01D5   N
    0x0000,     // 470 0X01D6   N
    0x0000,     // 471 0X01D7   N
    0x0000,     // 472 0X01D8   N
    0x0000,     // 473 0X01D9   N
    0x0000,     // 474 0X01DA   N
    0x0000,     // 475 0X01DB   N
    0x0000,     // 476 0X01DC   N
    0x0000,     // 477 0X01DD   N
    0x0000,     // 478 0X01DE   N
    0x0000,     // 479 0X01DF   N
    0x0000,     // 480 0X01E0   N
    0x0000,     // 481 0X01E1   N
    0x0000,     // 482 0X01E2   N
    0x0000,     // 483 0X01E3   N
    0x0000,     // 484 0X01E4   N
    0x0000,     // 485 0X01E5   N
    0x0000,     // 486 0X01E6   N
    0x0000,     // 487 0X01E7   N
    0x0000,     // 488 0X01E8   N
    0x0000,     // 489 0X01E9   N
    0x0000,     // 490 0X01EA   N
    0x0000,     // 491 0X01EB   N
    0x0000,     // 492 0X01EC   N
    0x0000,     // 493 0X01ED   N
    0x0000,     // 494 0X01EE   N
    0x0000,     // 495 0X01EF   N
    0x0000,     // 496 0X01F0   N
    0x0000,     // 497 0X01F1   N
    0x0000,     // 498 0X01F2   N
    0x0000,     // 499 0X01F3   N
    0x0000,     // 500 0X01F4   N
    0x0000,     // 501 0X01F5   N
    0x0000,     // 502 0X01F6   N
    0x0000,     // 503 0X01F7   N
    0x0000,     // 504 0X01F8   N
    0x0000,     // 505 0X01F9   N
    0x0000,     // 506 0X01FA   N
    0x0000,     // 507 0X01FB   N
    0x0000,     // 508 0X01FC   N
    0x0000,     // 509 0X01FD   N
    0x0000,     // 510 0X01FE   N
    0x0000,     // 511 0X01FF   N
};

void StiDspBoard::ResetRegisterShadow()
{
    STEPREG* rs = GetRegShadowPtr();
    memcpy(rs, t_resetRegisters, REGISTER_SIZE * sizeof(STEPREG));
}
