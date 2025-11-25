//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "StiException.h"
#include "AwgHsGDT.h"
#include "AwgHsPropertySet.h"
#include "AwgHsIDriver.h"
#include "../StepBusIo.h"
//#include "StringTranslate.h"

typedef enum
{
	PUNITS_SAMPLERATE = 1,
	PUNITS_VOLTS,
	PUNITS_GAIN

} PUNITS_ENUM;

typedef enum
{
	PVALID_SAMPLERATE = 1,
	PVALID_CMOFFSET,
	PVALID_GAIN,
	PVALID_DC_SET,
	PVALID_RANGE,
	PVALID_LOOPS,
	PVALID_OFFSET,
	PVALID_POINTS

} PVALID_ENUM;

typedef enum
{
	PRANGE_SAMPLERATE = 1,
	PRANGE_CMOFFSET,
	PRANGE_GAIN,
	PRANGE_DC_SET,
	PRANGE_RANGE,
	PRANGE_LOOPS,
	PRANGE_OFFSET,
	PRANGE_POINTS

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
	STEXT_SEL_CLOCK,
	STEXT_INT_CLOCK,
	STEXT_REF_CLOCK,
	STEXT_START_SRC,
	STEXT_SWAVEFORM,
	STEXT_MWAVEFORM,
	STEXT_MARKER,
	STEXT_LOOPS,
	STEXT_COMMON_OFF,
	STEXT_STATUS

} STEXT_ENUM;


static AwgHsChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification  offset

    "Status",  		CX_PROPERTY_TYPE_ENUM,   FALSE,  FALSE,   STEXT_STATUS,  		0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (runState)
    "Connection",  	CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_CONNECTION,  	0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (connection)
    "Common Offset",CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_COMMON_OFF,	 	0, 	  			0, 			   0,    		   1,    0x0,    HS_STRUCT_OFFSET (reference)
    "CMOffset",		CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,     0,	         PUNITS_VOLTS, 	  PVALID_CMOFFSET, PRANGE_CMOFFSET,    1,    0x0,    HS_STRUCT_OFFSET (offset)
    "Range",  		CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_RANGE, 	 PUNITS_VOLTS,    PVALID_RANGE,     PRANGE_RANGE,      1,     0x0,   HS_STRUCT_OFFSET (range)
    "Gain",  		CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,   	0,	         		0,	      PVALID_GAIN,     PRANGE_GAIN,        1,    0x0,    HS_STRUCT_OFFSET (gain)
    "Filter",		CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_FILTER, 		0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (filter)
    "DC Output",  	CX_PROPERTY_TYPE_FLOAT,   TRUE,   TRUE,     0,       	 PUNITS_VOLTS,	  PVALID_DC_SET,   PRANGE_DC_SET,      1,   0x0,     HS_STRUCT_OFFSET (dcOutput)

    "Selected Clock",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,   STEXT_SEL_CLOCK, 		0,             	0,             0,              1,   0x0,     HS_STRUCT_OFFSET (clockSelect)
    "Sample Clock",	CX_PROPERTY_TYPE_ENUM, 	  TRUE,   TRUE,   STEXT_INT_CLOCK, 		0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (intClockSelect)
    "Sample Rate", 	CX_PROPERTY_TYPE_DOUBLE,  TRUE,   TRUE,     0, 	      PUNITS_SAMPLERATE, PVALID_SAMPLERATE, PRANGE_SAMPLERATE, 1,    0x0,    HS_STRUCT_OFFSET (clockFreq)
    "Ref Clock",  	CX_PROPERTY_TYPE_ENUM, 	  TRUE,   TRUE,   STEXT_REF_CLOCK, 		0,             	0,             0,              1,   0x0,     HS_STRUCT_OFFSET (refClockSelect)

    "Waveform Name",CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_SWAVEFORM, 	  	0,             	0,             0,              1,   0x0,     HS_STRUCT_OFFSET (startPatternNum)
    "StartTrigger",	CX_PROPERTY_TYPE_ENUM,    TRUE,   TRUE,   STEXT_START_SRC,	  	0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (trigger)
    "WF Loops",  	CX_PROPERTY_TYPE_ENUM,   FALSE,   TRUE,   STEXT_LOOPS, 			0,        PVALID_LOOPS,     PRANGE_LOOPS,      1,    0x0,    HS_STRUCT_OFFSET (loopCount)
    "Waveform Offset",CX_PROPERTY_TYPE_INT32, TRUE,   TRUE,     0, 	      			0, 		  PVALID_OFFSET, 	PRANGE_OFFSET, 	   1,    0x0,    HS_STRUCT_OFFSET (startPatternOffset)
    "Waveform Points",CX_PROPERTY_TYPE_INT32, TRUE,   TRUE,     0, 	      			0, 		  PVALID_POINTS, 	PRANGE_POINTS, 	   1,  0x0,      HS_STRUCT_OFFSET (startPatternNumPts)

    "Marker Enable",CX_PROPERTY_TYPE_BOOL,    TRUE,   TRUE,     0, 					0,             	0,             0,              1,    0x0,    HS_STRUCT_OFFSET (markerEnabled)
    "Marker Pattern",CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,   STEXT_MWAVEFORM, 		0,             	0,             0,              1,     0x0,   HS_STRUCT_OFFSET (markerPatternNum)

    "MarkerSync1",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,   0x0,     HS_STRUCT_OFFSET (markerSyncLine[ 0 ] )
    "MarkerSync2",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 1 ] )
    "MarkerSync3",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 2 ] )
    "MarkerSync4",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 3 ] )
    "MarkerSync5",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 4 ] )
    "MarkerSync6",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 5 ] )
    "MarkerSync7",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 6 ] )
    "MarkerSync8",	CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (markerSyncLine[ 7 ] )

    "DoneFlagSync1",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 0 ] )
    "DoneFlagSync2",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 1 ] )
    "DoneFlagSync3",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 2 ] )
    "DoneFlagSync4",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,     0x0,   HS_STRUCT_OFFSET (doneFlagSyncLine[ 3 ] )
    "DoneFlagSync5",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 4 ] )
    "DoneFlagSync6",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 5 ] )
    "DoneFlagSync7",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 6 ] )
    "DoneFlagSync8",CX_PROPERTY_TYPE_BOOL,  TRUE,   TRUE,   	0, 					0,             	0,             0,              	1,    0x0,    HS_STRUCT_OFFSET (doneFlagSyncLine[ 7 ] )


    "DUT A+ Relay", CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_DUT_A_POS ])       
    "DUT A- Relay", CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_DUT_A_NEG ])       
    "DUT B+ Relay", CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_DUT_B_POS ])       
    "DUT B- Relay", CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_DUT_B_NEG ])       
    "Analog2 Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_ANALOG2 ])
    "Analog4 Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_ANALOG4 ])
    "SysCoax Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_SYS_COAX ])        
    "UsrCoax Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (outputRelays[ AWGHS_USR_COAX ])        
    "DAC Ref Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (offsetRelays[ AWGHS_DAC_REF ])        
    "DUT Ref Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (offsetRelays[ AWGHS_REF_DUT ])        
    "GND Ref Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,              0,             0,              1,   0x0,     HS_STRUCT_OFFSET (offsetRelays[ AWGHS_GROUND ])        

    "AmpInput",		CX_PROPERTY_TYPE_RELAY_OC,FALSE,  TRUE,		0,                  0,             	0,             0,              1,  0x0,      HS_STRUCT_OFFSET (offsetRelays[ AWGHR_AMP_INPUT ])        

    ""
};

static CXOperationInfo operationTable [] = 
{// Name            		type            Data size
    "Init HW Only",		CX_OPERATION_TYPE_ENUM,   8,  FALSE,  
    "Init Mem Only",	CX_OPERATION_TYPE_ENUM,   8,  FALSE,  
    "Init HW + Mem",	CX_OPERATION_TYPE_ENUM,   8,  FALSE,  
    "Software Trigger",	CX_OPERATION_TYPE_NULL,   0,  FALSE,
    "Start",   			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Stop",    			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    "Clear",    		CX_OPERATION_TYPE_ENUM,   8,  FALSE,	//	marker
    "Enable",       	CX_OPERATION_TYPE_ENUM,   8,  FALSE,	//	marker
    "Disable",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,	//	marker
	"Apply",			CX_OPERATION_TYPE_ENUM,   8,  FALSE,
    ""
};

static const char* statusStrings[] =
{
    "Idle",
    "Running",
    NULL
};

static const char* offsetStrings[] =
{
    "DAC",
    "GND",
    "DUT",
    NULL
};

static const char* filterStrings[] =
{
    "22 MHz",
    "10 MHz",
    "Wideband",
    NULL
};

static const char* rangeStrings[] =
{
    "1.0 V",
    "250 mV",
    NULL
};

static const char* clockSelectStrings[] =
{
    "EXT SYS Clock",
    "EXT DUT Clock",
    "DUT Clock Reference",
    "Internal Clock Reference",
    "sync1",
    "sync2",
    "sync3",
    "sync4",
    "sync5",
    "sync6",
    "sync7",
    "sync8",
    "100 MHz Fixed",
    "80 MHz Fixed",
    "66.6 MHz Fixed",
    NULL
};

static const char* intClockModeStrings[] =
{
    "External Coax",
    "DUT",
    "100 MHz Fixed",
    "80 MHz Fixed",
    "66.6 MHz Fixed",
    NULL
};

static const char* refClockModeStrings[] =
{
    "DUT",
    "Internal",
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

static const char* loopStrings[] =
{
    "Continuous",
    NULL
};

static const char* connectionStrings[] =
{
    "Output A Single Ended +",
    "Output A Single Ended -",
    "Output A Balanced",
    "Output B Single Ended +",
    "Output B Single Ended -",
    "Output B Balanced",
    "Analog Single Ended +",
    "Analog Single Ended -",
    "Analog Balanced",
#if 0
    "CAL BUS Single Ended+",
    "CAL BUS Single Ended-",
    "CAL BUS DIFF",
#endif
    "System Coax",
    "User Coax",
    "Disconnected",
    NULL
};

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
#if 0
    "Software Chan1",
    "Software List",
#endif
    NULL
};

int AwgHsPropertySet::CreateSpecialText(char* text, int id)
{
	//	fprintf( stderr, "\n   ===>>> XAwgHsPropertySet::CreateSpecialText(  %d ) \n", id );

    int count = -1;
    switch (id)
    {
	case STEXT_STATUS:
        count = WholeList( text, statusStrings );
        break;
	case STEXT_COMMON_OFF:
        count = WholeList( text, offsetStrings );
        break;
    case STEXT_FILTER:
        count = WholeList( text, filterStrings );
        break;
    case STEXT_SEL_CLOCK:
        count = WholeList( text, clockSelectStrings );
        break;
    case STEXT_INT_CLOCK:
        count = WholeList( text, intClockModeStrings );
        break;
    case STEXT_REF_CLOCK:
        count = WholeList( text, refClockModeStrings );
        break;
    case STEXT_CONNECTION:
        count = WholeList( text, connectionStrings );
        break;
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		//
		//	patterns are stored on the first channel only
		//
		char* place = text;
		count = 0;
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
			AwgHsHardwareStatus	*hs = AwgHsGetHs( m_slots[ nchan ] );
			for ( int pattern = 0; pattern < hs->channelStatus[ 0 ].patternCount; pattern++ )
			{
				strcpy (place, hs->channelStatus[ 0 ].patternList[ pattern ].name );
				place += strlen (hs->channelStatus[ 0 ].patternList[ pattern ].name );
				*place++ = '\n';
				count++;
			}
		}
		if ( count == 0 )
		{
			strcpy( text, "<None Loaded>" );
			count++;
		}
		*place = '\0';
        break;
	}
    case STEXT_LOOPS:
        count = WholeList( text, loopStrings );
        break;
    case STEXT_RANGE:
        count = WholeList( text, rangeStrings );
        break;
    case STEXT_MARKER:
        //	count = WholeList( text, markerStrings );
        break;
    case STEXT_START_SRC:
        count = WholeList( text, startSourceStrings );
        break;
    default:
        //	count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::CreateSpecialText( '%s', %d ) : count returned %d \n", text, id, count );

    return count;
}


char* AwgHsPropertySet::SpecialTextForValue (char* text, int id, int item)
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::SpecialTextForValue( %d, %d ) \n", id, item );

    switch (id)
    {
	case STEXT_STATUS:
        GetSpecialText( text, statusStrings, item );
        break;
	case STEXT_COMMON_OFF:
        GetSpecialText( text, offsetStrings, item );
        break;
    case STEXT_FILTER:
        GetSpecialText( text, filterStrings, item );
		if ( NULL == filterStrings[ item ] )
		{
			strcpy( text, "Disconnected" );
		}
        break;
    case STEXT_SEL_CLOCK:
        GetSpecialText( text, clockSelectStrings, item );
        break;
    case STEXT_INT_CLOCK:
        GetSpecialText( text, intClockModeStrings, item );
		if ( NULL == intClockModeStrings[ item ] )
		{
			strcpy( text, "Disconnected" );
		}
        break;
    case STEXT_REF_CLOCK:
        GetSpecialText( text, refClockModeStrings, item );
		if ( NULL == refClockModeStrings[ item ] )
		{
			strcpy( text, "Disconnected" );
		}
        break;
    case STEXT_CONNECTION:
	{
		if ( (item >= AWGHS_CONN_DUT_SE_P_A) && (item <= AWGHS_CONN_ABUS_DIFF) ) 
		{	GetSpecialText( text, connectionStrings, item ); }
		else if ( (item >= AWGHS_CONN_COAX_SYS) && (item <= AWGHS_CONN_NONE) ) 
		{	item -= 3; GetSpecialText( text, connectionStrings, item ); }
		else { text = "INVALID"; }
        break;
	}
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		//
		//	patterns are stored on the first channel only
		//
		strcpy( text, "<None Loaded>" );
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
			AwgHsHardwareStatus	*hs = AwgHsGetHs( m_slots[ nchan ] );
			if ( hs->channelStatus[ 0 ].patternCount > 0 )			//	there are patterns available
			{
				strcpy( text, "<None Selected>" );
				if ( ( item > -1 ) && ( hs->channelStatus[ 0 ].patternCount > item ) )
				{
					strcpy( text, hs->channelStatus[ 0 ].patternList[ item ].name );
				}
			}
		}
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
		if ( NULL == rangeStrings[ item ] )
		{
			strcpy( text, "Disconnected" );
		}
        break;
        break;
    case STEXT_MARKER:
        //	GetSpecialText( text, markerStrings, item );
        break;
    case STEXT_START_SRC:
		if ( AWGHS_TRIGGER_CHAN_1 == item )
		{
			strcpy( text, "dual" );
		}
		else
		{
			if ( item > AWGHS_TRIGGER_LIST )
			{
				item = AWGHS_TRIGGER_CPU;
			}
			GetSpecialText(text, startSourceStrings, item);
		}
        break;
    }

	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::SpecialTextForValue( )  ===>  '%s'\n", text );

    return text;
}

int AwgHsPropertySet::EvaluateSpecialText(const char* text, int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::EvaluateSpecialText( '%s', %d ) \n", text, id );

    int item = -1;
    switch (id)
    {
	case STEXT_STATUS:
        item = TranslateSpecialText( text, statusStrings );
        break;
	case STEXT_COMMON_OFF:
        item = TranslateSpecialText( text, offsetStrings );
        break;
    case STEXT_FILTER:
        item = TranslateSpecialText( text, filterStrings );
		if ( item < 0 )
		{
			float filterVal = CXProperty::ConvertFloatString( text, U_MHz );
			if ( INVALID_FLOAT != filterVal )
			{
				if (filterVal > 22.0e+6)
					item = AWGHS_FILTER_WIDEBAND;
				else if (filterVal > 10.0e+6)
					item = AWGHS_FILTER_22MHZ;
				else
					item = AWGHS_FILTER_10MHZ;
			}
		}
        break;
    case STEXT_SEL_CLOCK:
        item = TranslateSpecialText( text, clockSelectStrings );
        break;
    case STEXT_INT_CLOCK:
        item = TranslateSpecialText( text, intClockModeStrings );
        break;
    case STEXT_REF_CLOCK:
        item = TranslateSpecialText( text, refClockModeStrings );
        break;
    case STEXT_CONNECTION:
	{
        item = TranslateSpecialText( text, connectionStrings );
		if ( item >= 9 ) item += 3;
        break;
	}
    case STEXT_SWAVEFORM:
    case STEXT_MWAVEFORM:
	{
		//
		//	patterns are stored on the first channel only
		//
		for ( int nchan = 0; nchan < m_channelCount; nchan++ )
		{
			AwgHsHardwareStatus	*hs = AwgHsGetHs( m_slots[ nchan ] );
			for ( int pattern = 0; pattern < hs->channelStatus[ 0 ].patternCount; pattern++ )
			{
				if ( strcmp( text,  hs->channelStatus[ 0 ].patternList[ pattern ].name ) == 0 )
				{
					item = pattern;
					break;
				}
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
        //	item = TranslateSpecialText( text, markerStrings );
        break;
    case STEXT_START_SRC:
        item = TranslateSpecialText( text, startSourceStrings );
        break;
    }

	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::EvaluateSpecialText( )  ===>  item %d \n", item );

    return item;
}


STI_UNITS AwgHsPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_GAIN:
        units = U_NULL;
        break;
    case PUNITS_VOLTS:
        units = U_V;
        break;
    case PUNITS_SAMPLERATE:
        units = U_MHz;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL AwgHsPropertySet::IsValidEditValue (int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::IsValidValue() \n" );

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

double AwgHsPropertySet::GetFloatRange (BOOL minimum, int id)
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::GetFloatRange() \n" );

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

BOOL AwgHsPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::CreateSet( %d ) \n", count );

    BOOL success = TRUE;
    StiAwgHsBoard* board;
    ReleaseStates ();
    m_hardwareStates = new AwgHsChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = AwgHsGetTestHeadBoard(slots[i]);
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

BOOL AwgHsPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL AwgHsPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* AwgHsPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* AwgHsPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* AwgHsPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL AwgHsPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* AwgHsPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void AwgHsPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHsPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void AwgHsPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void AwgHsPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHsPropertySet::TestEditState()
{
    if (m_channelCount)
        AwgHsTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void AwgHsPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        AwgHsGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void AwgHsPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        AwgHsGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* AwgHsPropertySet::LookupInfo (const char* propertyName)
{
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

CXProperty AwgHsPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty AwgHsPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL AwgHsPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL AwgHsPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT AwgHsPropertySet::GetPropertyIndex(const char* propertyName)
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

void AwgHsPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    switch ( operationIndex )
	{
		case AWGHS_OPER_INIT_HW_ONLY :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsBoardInit(m_slots[ idx ], TRUE, FALSE );
			}
			break;;
		}
		case AWGHS_OPER_INIT_MEM_ONLY :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsBoardInit(m_slots[ idx ], FALSE, TRUE );
			}
			break;;
		}
		case AWGHS_OPER_INIT_HW_MEM :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsBoardInit(m_slots[ idx ], TRUE, TRUE );
			}
			break;;
		}
		case AWGHS_OPER_GENERATE_SWT :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsTrigger(m_slots[ idx ], m_channels[idx], AWGHS_TRIGGER_CPU, 1, AWGHS_TRIGGER_LIST, 0 );
			}
			break;;
		}
		case AWGHS_OPER_START_WFM   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				int  waveNum =  m_editState.startPatternNum;
				const char *waveName =  ( waveNum >= 0 ) ? m_editState.patternList[ waveNum ].name : "";

				AwgHsStartByName ( m_slots[ idx ], m_channels[idx], waveName, m_editState.startPatternNumPts,
						m_editState.startPatternOffset, m_editState.loopCount, m_editState.trigger );
			}
			break;
		}
		case AWGHS_OPER_STOP_WFM   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsStop( m_slots[ idx ], m_channels[idx], FALSE ); 
			}
			break;
		}
		case AWGHS_OPER_CLEAR_MARKER	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				int  waveNum =  m_editState.markerPatternNum;
				const char *waveName =  ( waveNum >= 0 ) ? m_editState.patternList[ waveNum ].name : "";

				AwgHsSetMarkerByName( m_slots[ idx ], m_channels[idx], waveName, 0 );
			}
			break;
		}
		case AWGHS_OPER_ENABLE_MARKER     :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsEnableMarker(m_slots[ idx ], m_channels[idx], TRUE );
			}
			break;
		}
		case AWGHS_OPER_DISABLE_MARKER	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsDisableMarker(m_slots[ idx ], m_channels[idx], TRUE );
			}
			break;
		}
		case AWGHS_OPER_APPLY_DC_OUT	   :
		{
			for (UINT idx = 0 ; idx < m_channelCount ; idx++)
			{
				AwgHsSetDcOutput ( m_slots[ idx ], m_channels[ idx ], m_editState.dcOutput, TRUE);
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

void AwgHsPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* AwgHsPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_SAMPLERATE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT AwgHsPropertySet::GetOperationIndex(const char* operationName)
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

const char* AwgHsPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* AwgHsPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT AwgHsPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int AwgHsPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double AwgHsPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE AwgHsPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL AwgHsPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

AwgHsPropertySet::AwgHsPropertySet ()
{
	//	fprintf( stderr, "   ===>>> XAwgHsPropertySet::AwgHsPropertySet() \n" );

    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;

	//	fprintf( stderr, "   AwgHs : num props %d num ops %d\n", m_numberOfProperties, m_numberOfOperations );
}

// Copy and assignment are not allowed.
//AwgHsPropertySet::AwgHsPropertySet (const AwgHsPropertySet& source)
//{
//    *this = source;
//}

//AwgHsPropertySet& AwgHsPropertySet::operator = (const AwgHsPropertySet& source)
//{
//    return *this;
//}

void AwgHsPropertySet::ReleaseStates ()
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
AwgHsPropertySet::~AwgHsPropertySet ()
{
    ReleaseStates ();
}
