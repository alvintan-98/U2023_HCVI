//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "time.h"
#include "IDrivers.h"
#include "AwgHrIDriver.h"
//#include "StringTranslate.h"

typedef enum
{
	PUNITS_SAMPLERATE = 1,
	PUNITS_VOLTS

} PUNITS_ENUM;

typedef enum
{
	PVALID_SAMPLERATE = 1,
	PVALID_CMOFFSET,
	PVALID_GAIN,
	PVALID_DC_SET,
	PVALID_RANGE,
	PVALID_LOOPS

} PVALID_ENUM;

typedef enum
{
	PRANGE_SAMPLERATE = 1,
	PRANGE_CMOFFSET,
	PRANGE_GAIN,
	PRANGE_DC_SET,
	PRANGE_RANGE,
	PRANGE_LOOPS

} PRANGE_ENUM;

typedef enum
{
	STEXT_INIT_TYPE = 1,
	STEXT_FILTER,
	STEXT_RANGE,
	STEXT_TRIGGER,
	STEXT_CONNECTION,
	STEXT_REFERENCE,
	STEXT_SYNCBUS_LINE,
	STEXT_INT_CLOCK,
	STEXT_DUT_CLOCK,
	STEXT_START_SRC,
	STEXT_SWAVEFORM,
	STEXT_MWAVEFORM,
	STEXT_MARKER,
	STEXT_LOOPS,
	STEXT_STATUS

} STEXT_ENUM;


static AwgHRChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification         sharedResource     offset

    "Status",  		CX_PROPERTY_TYPE_ENUM,   FALSE,  FALSE,   STEXT_STATUS, 		0,             	0,             0,              	1,            	0x0,         HS_STRUCT_OFFSET (runState)
    "Connection",  	CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_CONNECTION,  	0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (connection)
    "CMOffset",    	CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,     0,	         PUNITS_VOLTS, 	  PVALID_CMOFFSET, PRANGE_CMOFFSET,    	1,              0x0,         HS_STRUCT_OFFSET (offset)
    "Range",  		CX_PROPERTY_TYPE_ENUM,   FALSE,  FALSE,   STEXT_RANGE, 	 PUNITS_VOLTS,    PVALID_RANGE,    PRANGE_RANGE,       	1,              0x0,         HS_STRUCT_OFFSET (range)
    "Gain",  		CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,   	0,	         		0,	  	  PVALID_GAIN,     PRANGE_GAIN,        	1,              0x0,         HS_STRUCT_OFFSET (gain)
    "Filter",		CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_FILTER, 		0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (filter)
    "DC Output",  	CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,     0,       	 PUNITS_VOLTS,	  PVALID_DC_SET,   PRANGE_DC_SET,      	1,              0x0,         HS_STRUCT_OFFSET (dcOutput)

    "IntClock",  	CX_PROPERTY_TYPE_ENUM, 	  TRUE,   TRUE,   STEXT_INT_CLOCK, 		0,             	0,             0,              	1,              0x3,         HS_STRUCT_OFFSET (gdtClock)
    "SampleRate",  	CX_PROPERTY_TYPE_DOUBLE,  TRUE,   TRUE,     0, 	      PUNITS_SAMPLERATE, PVALID_SAMPLERATE, PRANGE_SAMPLERATE, 	1,              0x3,         HS_STRUCT_OFFSET (sampleRate)
    "DUTClock",  	CX_PROPERTY_TYPE_ENUM, 	  TRUE,   TRUE,   STEXT_DUT_CLOCK, 		0,             	0,             0,              	1,              0x3,         HS_STRUCT_OFFSET (dutClkMode)
    "DUTRate",  	CX_PROPERTY_TYPE_DOUBLE,  TRUE,   TRUE,     0, 	      PUNITS_SAMPLERATE, PVALID_SAMPLERATE, PRANGE_SAMPLERATE, 	1,              0x3,         HS_STRUCT_OFFSET (dutClkRate)

    "Waveform Name",CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_SWAVEFORM, 	  	0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (waveformNum)
    "WF_Loops",  	CX_PROPERTY_TYPE_ENUM,   FALSE,   TRUE,   STEXT_LOOPS, 			0,        PVALID_LOOPS,     PRANGE_LOOPS,      	1,              0x0,         HS_STRUCT_OFFSET (loop)
    "Start Trigger",CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_START_SRC,	  	0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (trigger)

    "Marker1 Enable",CX_PROPERTY_TYPE_BOOL,   TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (marker1Enabled)
    "Marker2 Enable",CX_PROPERTY_TYPE_BOOL,   TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (marker2Enabled)
    "MarkerPattern",CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_MWAVEFORM, 		0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (markerPatternNum)
    "MarkerSelect", CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_MARKER, 		0,             	0,             0,              	1,              0x0,         HS_STRUCT_OFFSET (markerSelect)

    "DUT+ Relay",   CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_DUT_POS ])       
    "DUT- Relay",   CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_DUT_NEG ])       
    "Analog1/3 Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_ANALOG1 ])
    "Analog2/4 Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_ANALOG2 ])
    "AuxOut+ Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_AUX_POS ])        
    "AuxOut- Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_AUX_NEG ])      
    "SRC_POS Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_SRC_POS ]) 
    "SRC_NEG Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_SRC_NEG ])        

    "AUX- Rtn",     CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_AUX_RTN ])        
    "SRC_NEG Rtn",  CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_DUT_RTN ])        
    "Gnd Return",   CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_GND_RTN ])        

    "AmpInput",		CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,            	1,              0x0,         HS_STRUCT_OFFSET (relays[ AWGHR_AMP_INPUT ])        

    "Marker1Sync1",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    			0x0,    	 HS_STRUCT_OFFSET (marker1Sync[ 0 ] )
    "Marker1Sync2",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 1 ] )
    "Marker1Sync3",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 2 ] )
    "Marker1Sync4",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 3 ] )
    "Marker1Sync5",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 4 ] )
    "Marker1Sync6",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 5 ] )
    "Marker1Sync7",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 6 ] )
    "Marker1Sync8",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker1Sync[ 7 ] )

    "Marker2Sync1",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 0 ] )
    "Marker2Sync2",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 1 ] )
    "Marker2Sync3",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 2 ] )
    "Marker2Sync4",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 3 ] )
    "Marker2Sync5",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 4 ] )
    "Marker2Sync6",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 5 ] )
    "Marker2Sync7",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 6 ] )
    "Marker2Sync8",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     			0x0,   	 	 HS_STRUCT_OFFSET (marker2Sync[ 7 ] )

    ""
};

static CXOperationInfo operationTable [] = 
{// Name                	type              Data size
    "Init HW Only",		CX_OPERATION_TYPE_ENUM,   8,  FALSE,  
    "Init HW + Mem",	CX_OPERATION_TYPE_ENUM,   8,  FALSE,  
    "Software Trigger",	CX_OPERATION_TYPE_NULL,   0,  FALSE,
    "Start",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Stop", 			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Enable",       	CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Disable",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Clear",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Apply",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    ""
};

static const char* statusStrings[] =
{
    "Idle",
    "Running",
    NULL
};

static const char* initStrings[] =
{
    "Hardware Only",
    "Hardware + Memory",
    NULL
};

static const char* filterStrings[] =
{
    "Off (Bypass)",
    "Reconstruction",
    "Noise Reduction",
    "Bandpass",
    NULL
};

static const char* rangeStrings[] =
{
    "6.0 V",
    "3.0 V",
    "1.5 V",
    "0.75 V",
    "0.375 V",
    NULL
};

static const char* intClockSelectStrings[] =
{
    "Internal Clock",
    "sync1",
    "sync2",
    "sync3",
    "sync4",
    "sync5",
    "sync6",
    "sync7",
    "sync8",
    NULL
};

static const char* dutClockModeStrings[] =
{
    "Sine Wave",
    "Square Wave",
    "Off",
    NULL
};

static const char* loopStrings[] =
{
    "Continuous",
    NULL
};

static const char* connectionStrings[] =
{
    "Balanced",
    "Single Ended + Local",
    "Single Ended + Remote",
    "Single Ended -",
    "AUX Balanced",
    "AUX Single Ended + Local",
    "AUX Single Ended + Remote",
    "AUX Single Ended  -",
    "Analog Balanced",
    "Analog Single Ended + Local",
    "Analog Single Ended + Remote",
    "Analog Single Ended -",
#if 0
    "CAL BALANCED",
    "CAL SE POS LOCAL",
    "CAL SE POS REMOTE",
    "CAL SE NEG",
#endif
    "Disconnected",
    NULL
};

static const char* markerStrings[] =
{
    "Marker1",
    "Marker2",
    "Marker1_2",
    NULL
};
static const int	numMarkerStrings = (sizeof( markerStrings ) / sizeof( char * )) - 1;

static const char* startSourceStrings[] =
{
    "Immediate",
    "sync1",
    "sync2",
    "sync3",
    "sync4",
    "sync5",
    "sync6",
    "sync7",
    "sync8",
    "Software Trigger",
    NULL
};

int AwgHrPropertySet::CreateSpecialText(char* text, int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSpecialText(  %d ) \n", id );

    int count = -1;
    switch (id)
    {
    case STEXT_STATUS:
        count = WholeList( text, statusStrings );
        break;
    case STEXT_INIT_TYPE:
        count = WholeList( text, initStrings );
        break;
    case STEXT_FILTER:
        count = WholeList( text, filterStrings );
        break;
    case STEXT_INT_CLOCK:
        count = WholeList( text, intClockSelectStrings );
        break;
    case STEXT_DUT_CLOCK:
        count = WholeList( text, dutClockModeStrings );
        break;
    case STEXT_CONNECTION:
        count = WholeList( text, connectionStrings );
        break;
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		char* place = text;
		count = 0;
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
		    AwgHrWaveform *wave 	= awghrWaveform[ m_slots[ nchan ] ][ nchan ];  

			while (wave)
			{
				if ( strlen( wave->name ) > 0 )
				{
					count++;
					strcpy( place, wave->name );
					place += strlen( wave->name );
					*place++ = '\n';
				}
				wave = wave->next;
			}
		}
		*place = '\0';

		//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSpecialText(  %d ) : count %d\n", id, count );

        break;
	}
    case STEXT_LOOPS:
        count = WholeList( text, loopStrings );
        break;
    case STEXT_RANGE:
        count = WholeList( text, rangeStrings );
        break;
    case STEXT_MARKER:
        count = WholeList( text, markerStrings );
        break;
    case STEXT_START_SRC:
        count = WholeList( text, startSourceStrings );
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSpecialText( '%s', %d ) : count returned %d \n", 
			//	text, id, count );

    return count;
}


char* AwgHrPropertySet::SpecialTextForValue (char* text, int id, int item)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::SpecialTextForValue( %d, %d ) \n", id, item );

    switch (id)
    {
    case STEXT_STATUS:
        GetSpecialText( text, statusStrings, item );
        break;
    case STEXT_INIT_TYPE:
        GetSpecialText( text, initStrings, item );
        break;
    case STEXT_FILTER:
        GetSpecialText( text, filterStrings, item );
        break;
    case STEXT_INT_CLOCK:
		GetSpecialText( text, intClockSelectStrings, item );
		if ( -1 == item )
		{
			strcpy( text, "Unknown" );
		}
        break;
    case STEXT_DUT_CLOCK:
        GetSpecialText( text, dutClockModeStrings, item );
        break;
    case STEXT_CONNECTION:
		if ( (item >= AWGHR_DIFFERENTIAL) && (item <= AWGHR_ANA_SINGLE_ENDED_NEG) ) 
		{	GetSpecialText( text, connectionStrings, item ); }
		else if ( item == AWGHR_CONNECTIONTYPE_MAX )
		{	GetSpecialText( text, connectionStrings, 12 ); }
		else { strcpy(text, "Unknown"); }
        break;
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		int count = 0;
		strcpy( text, "<None Loaded>" );
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
		    AwgHrWaveform *wave 	= awghrWaveform[ m_slots[ nchan ] ][ nchan ];  
			int 		   nwaves 	= WaveformCount( m_slots[ nchan ], m_channels[ nchan ] );  
			if ( nwaves > 0 )
			{
				strcpy( text, "<None Selected>" );
			}
			while( wave )
			{
				if ( strlen( wave->name ) > 0 )
				{
					if ( count == item )
					{
						strcpy( text, wave->name );
						break;
					}
					count++;
				}
				wave = wave->next;
			}
		}

		//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::SpecialTextForValue( what %d, item %d )  ===>  '%s'\n", id, item, text );

        break;
	}
    case STEXT_LOOPS:
		if ( item == 0 ) 
			GetSpecialText( text, loopStrings, item );
		else 
			CXProperty::MakeIntString( text, item );
        break;
    case STEXT_RANGE:
        GetSpecialText( text, rangeStrings, item );
        break;
    case STEXT_MARKER:
		if ( (item > 0) && (item <= numMarkerStrings) )
		{
			GetSpecialText( text, markerStrings, item - 1 );
		}
		else
		{
			strcpy( text, "No Selection" );
		}
        break;
    case STEXT_START_SRC:
        GetSpecialText(text, startSourceStrings, item);
        break;
    }

	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::SpecialTextForValue( what %d, item %d )  ===>  '%s'\n", id, item, text );

    return text;
}

int AwgHrPropertySet::EvaluateSpecialText(const char* text, int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::EvaluateSpecialText( '%s', %d ) \n", text, id );

    int item = -1;
    switch (id)
    {
    case STEXT_STATUS:
        item = TranslateSpecialText( text, statusStrings );
        break;
    case STEXT_INIT_TYPE:
        item = TranslateSpecialText( text, initStrings );
        break;
    case STEXT_FILTER:
        item = TranslateSpecialText( text, filterStrings );
        break;
    case STEXT_INT_CLOCK:
        item = TranslateSpecialText( text, intClockSelectStrings );
        break;
    case STEXT_DUT_CLOCK:
        item = TranslateSpecialText( text, dutClockModeStrings );
        break;
    case STEXT_CONNECTION:
        item = TranslateSpecialText( text, connectionStrings );
		if ( item == 12 ) item = 16;
        break;
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		int count = 0;
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
		    AwgHrWaveform *wave 	= awghrWaveform[ m_slots[ nchan ] ][ nchan ];  
			while( wave )
			{
				if ( strcmp( text, wave->name ) == 0 )
				{
					item = count;
					break;
				}
				wave = wave->next;
				count++;
			}
		}
        break;
	}
    case STEXT_LOOPS:
        item = TranslateSpecialText( text, loopStrings );
		if ( item == -1 )
		{
			if ( text && ((text[ 0 ] == 'C') || (text[ 0 ] == 'c')) )
			{
				item = 0;
			}
			else
			{
				item = CXProperty::ConvertIntString( text, U_NULL );
			}
		}
        break;
    case STEXT_RANGE:
        item = TranslateSpecialText( text, rangeStrings );
        break;
    case STEXT_MARKER:
        item = TranslateSpecialText( text, markerStrings ) + 1;
        break;
    case STEXT_START_SRC:
        item = TranslateSpecialText( text, startSourceStrings );
        break;
    }

	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::EvaluateSpecialText( '%s', %d )  ===>  item %d \n", text, id, item );

    return item;
}


STI_UNITS AwgHrPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_VOLTS:
        units = U_V;
        break;
    case PUNITS_SAMPLERATE:
        units = U_KHz;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL AwgHrPropertySet::IsValidEditValue (int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::IsValidValue() \n" );

    BOOL valid = TRUE;
    switch (id)
    {
		case	PVALID_SAMPLERATE :
		case	PVALID_CMOFFSET   :
		case	PVALID_GAIN       :
		case	PVALID_DC_SET     :
		case	PVALID_RANGE      :
		case	PVALID_LOOPS      :
        //valid = ForceValue();
        break;
    }
    return valid;
}

double AwgHrPropertySet::GetFloatRange (BOOL minimum, int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::GetFloatRange() \n" );

    double range = INVALID_FLOAT;
    switch (id)
    {
    	case	PRANGE_SAMPLERATE :
		case	PRANGE_CMOFFSET	  :
		case	PRANGE_GAIN	  	  :
		case	PRANGE_DC_SET	  :
		case	PRANGE_RANGE	  :
		case	PRANGE_LOOPS	  :
        //	range = HcoviGetRangeValue(m_editState.range);
        if (minimum)
            range = - range;
        break;
	}
    return range;
}

BOOL AwgHrPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSet( %d ) \n", count );

    BOOL success = TRUE;
    StiAwgHRBoard* board;
    ReleaseStates ();
    m_hardwareStates = new AwgHRChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = AwgHrBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = board->ModShadow().GetChannelStatePtr(channels[i] - 1);
            m_slots[i] = slots[i];
            m_channels[i] = channels[i];
        }
        else
            success = FALSE;
    }
    if (m_hardwareStates[0])
        EditHardwareState();

    return success;
}

BOOL AwgHrPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSet( PGID %d ) \n", pinGroupId );

    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL AwgHrPropertySet::CreateSet(const char* pinGroupName)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::CreateSet( %s ) \n", pinGroupName );

    return CXPropertySet::CreateSet(pinGroupName);
}

char* AwgHrPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* AwgHrPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* AwgHrPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                char* pointer = (char*) m_hardwareStates[channelIndex] + offset;
                return pointer;
            }

    return NULL;
}

BOOL AwgHrPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* AwgHrPropertySet::GetPhysicalName(UINT channelIndex, char* text)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                sprintf (text, "Slot %d - Channel %d", m_slots[channelIndex], m_channels[channelIndex]);
                return text;
            }
    return NULL;
}

void AwgHrPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit

	//	fprintf( stderr, "  =====>>> EditHardwareState()\n" );

    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHrPropertySet::EditStoredState()
{   // Stored goes into edit

	//	fprintf( stderr, "  =====>>> EditEditState()\n" );

    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void AwgHrPropertySet::StoreEditState()
{   // Edit goes into stored

	//	fprintf( stderr, "  =====>>> StoredEditState()\n" );

    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void AwgHrPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored

	//	fprintf( stderr, "  =====>>> StoreHardwareState()\n" );

    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHrPropertySet::TestEditState()
{
	//	fprintf( stderr, "  =====>>> TestEditState()\n" );

    if (m_channelCount)
        AwgHrTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void AwgHrPropertySet::GotoEditState()
{
	//	fprintf( stderr, "  =====>>> GotoEditState()\n" );

    for (UINT i = 0 ; i < m_channelCount ; i++)
        AwgHrGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void AwgHrPropertySet::GotoStoredState()
{
	//	fprintf( stderr, "  =====>>> GotoStoredState()\n" );

	for (UINT i = 0 ; i < m_channelCount ; i++)
		AwgHrGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* AwgHrPropertySet::LookupInfo (const char* propertyName)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::LookupInfo( '%s' ) \n", propertyName );

    CXPropertyInfo* info = NULL;
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            info = &propertyTable[i];
        i++;
    }
    return info;
}

CXProperty AwgHrPropertySet::GetProperty(UINT index)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::GetProperty( index %d ) \n", index );

    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty AwgHrPropertySet::GetProperty(const char* property)
{
	// fprintf( stderr, "   ===>>> XAwgHrPropertySet::GetProperty( property '%s' ) \n", property );

    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL AwgHrPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL AwgHrPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT AwgHrPropertySet::GetPropertyIndex(const char* propertyName)
{
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

void AwgHrPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    switch ( operationIndex )
	{
		case AWGHR_OPER_INIT_HW_ONLY :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrBoardInit(m_slots[ idx ], FALSE );
			}
			break;;
		}
		case AWGHR_OPER_INIT_HW_MEM :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrBoardInit(m_slots[ idx ], TRUE );
			}
			break;;
		}
		case AWGHR_OPER_GENERATE_SWT   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrTrigger( m_slots[ idx ], m_channels[idx] );
			}
			break;
		}
		case AWGHR_OPER_START_WFM	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrStart(m_slots[ idx ], m_channels[idx],
						m_editState.waveform, m_editState.trigger, m_editState.loop, false);
			}
			break;
		}
		case AWGHR_OPER_STOP_WFM	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrStop(m_slots[ idx ], m_channels[idx]);
			}
			break;
		}
		case AWGHR_OPER_ENABLE_MARKER     :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrEnableMarker(m_slots[ idx ], m_channels[idx], m_editState.markerSelect );
			}
			break;
		}
		case AWGHR_OPER_DISABLE_MARKER	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrDisableMarker(m_slots[ idx ], m_channels[idx], m_editState.markerSelect );
			}
			break;
		}
		case AWGHR_OPER_CLEAR_MARKER	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrSetMarker(m_slots[ idx ], m_channels[idx], m_editState.markerSelect, m_editState.markerPattern, 0);
			}
			break;
		}
		case AWGHR_OPER_APPLY_DC_OUT	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHrSetDCOutput(m_slots[ idx ], m_channels[idx], m_editState.dcOutput );
			}
			break;
		}
		default :
		{
			return;
		}
	}
	EditHardwareState();
}

void AwgHrPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* AwgHrPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::MakeResultString() \n" );

    STI_UNITS units = GetUnits(display, PUNITS_SAMPLERATE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT AwgHrPropertySet::GetOperationIndex(const char* operationName)
{
    int i = 0;
    while (strlen(operationTable[i].operationName) > 0)
    {
        if (strcmp (operationTable[i].operationName, operationName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

const char* AwgHrPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* AwgHrPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT AwgHrPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int AwgHrPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double AwgHrPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE AwgHrPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL AwgHrPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

AwgHrPropertySet::AwgHrPropertySet ()
{
	//	fprintf( stderr, "   ===>>> XAwgHrPropertySet::AwgHrPropertySet() \n" );

    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;

	//	fprintf( stderr, "   AwgHR : num props %d num ops %d\n", m_numberOfProperties, m_numberOfOperations );
}

// Copy and assignment are not allowed.
//AwgHrPropertySet::AwgHrPropertySet (const AwgHrPropertySet& source)
//{
//    *this = source;
//}

//AwgHrPropertySet& AwgHrPropertySet::operator = (const AwgHrPropertySet& source)
//{
//    return *this;
//}

void AwgHrPropertySet::ReleaseStates ()
{
    if (m_hardwareStates)
    {
        delete [] m_hardwareStates;
        delete [] m_slots;
        delete [] m_channels;
    }
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
}
AwgHrPropertySet::~AwgHrPropertySet ()
{
    ReleaseStates ();
}
