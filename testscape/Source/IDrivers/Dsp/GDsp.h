// ========================================================================= 
// Class that holds the the DLL specific - globle DIG stuff.
// ========================================================================= 

// Date     Revision Label    Engineer’s Name    Description of Change
// ======   ================  =================  =====================================================================
// 050606   R12.3.0            McFarland          Added rev -02 Digitizer. 

#ifndef GDsp_H
#define GDsp_H

#define DSPNAME	"Dsp"
#define AWGNAME	"Awg"
#define	DIGNAME	"Dig"

typedef enum
	{
		DSP_CHAN1 = 1,
		DSP_CHAN2,
		DSP_DUAL_CHAN
	} DSP_CHANNEL;

typedef enum 
    {	
		DSP_CLOCK_SCB = 0,
    	DSP_CLOCK_A,
    	DSP_CLOCK_B,
		DSP_CLOCK_SYNC_1 = 8,
		DSP_CLOCK_SYNC_2,
		DSP_CLOCK_SYNC_3,
		DSP_CLOCK_SYNC_4,
		DSP_CLOCK_SYNC_5,
		DSP_CLOCK_SYNC_6,
		DSP_CLOCK_SYNC_7,
		DSP_CLOCK_SYNC_8
    }DSP_CLOCKSELECT;

typedef enum 
    {	
    	DSP_PCLOCK_SINE = 0,
    	DSP_PCLOCK_SQUARE,
		DSP_PCLOCK_OFF

    }DSP_PCLOCKMODE;

typedef enum 
    {	
    	DSP_DDS_A = 0,
    	DSP_DDS_B,
    	DSP_DDS_P
    }DSP_DDSTYPE;

typedef enum 
    {	
    	DSP_RELAY_OPEN = 0,
    	DSP_RELAY_CLOSE
    }DSP_RELAY_COMMAND;

typedef enum 
    {	
    	DSP_RELAY_FORCE = 0,
    	DSP_RELAY_SENSE,
    	DSP_RELAY_CALIBRATION
    }DSP_RELAY_SET;

typedef enum
{
	AWG_DUT_POS = 0,
	AWG_DUT_NEG,
	AWG_ANALOG1,
	AWG_ANALOG2,
	AWG_COAX1,
	AWG_COAX2,
	AWG_AMP_INPUT,
	AWG_NUM_RELAYS

} AWG_OUTPUT_RELAYS;

typedef enum 
	{
		DSP_SINGLE_ENDED_POS = 0,
		DSP_SINGLE_ENDED_NEG,
		DSP_DIFFERENTIAL,
		DSP_AUX_J1,
		DSP_AUX_J2,
		DSP_ABUS_SINGLE_ENDED_POS,
		DSP_ABUS_SINGLE_ENDED_NEG,
		DSP_ABUS_DIFFERENTIAL,
                DSP_CALBUS_SINGLE_ENDED_POS,
		DSP_CALBUS_SINGLE_ENDED_NEG,
		DSP_CALBUS_DIFFERENTIAL,
		DSP_DISCONNECTED
	}DSP_CONNECTIONTYPE;
	

typedef enum 
	{
		DSP_CBUS_FORCE_HICONNECT_P = 0,
		DSP_CBUS_FORCE_HICONNECT_M,
		DSP_CBUS_FORCE_HICONNECT_DIFF,
		DSP_CBUS_FORCE_LOCONNECT_M,
		DSP_CBUS_FORCE_LOCONNECT_GROUND,
		DSP_CBUS_DISCONNECT
	}DSP_CALBUSCONNECTION ;

typedef enum 
	{	
		DSP_MARKER_NONE = 0,
		DSP_MARKER_1,
		DSP_MARKER_2,
		DSP_MARKER_BOTH
	}DSP_MARKERTYPE ;

typedef enum
{
	DSP_FILTER_1 = 0,
	DSP_FILTER_2,
	DSP_FILTER_3,
	DSP_FILTER_4,
	DSP_FILTER_5
}  DSP_FILTER_TYPE;

/////////////////////////////////////////////////////////////////
// AWG Definitions and enums
/////////////////////////////////////////////////////////////////

// use DSP definitions

typedef enum 
	{
		AWG_CHAN1 = 1,
		AWG_CHAN2,
		AWG_DUAL_CHAN
	}AWG_CHANNEL;


typedef enum
{
	AWG_VERSION_0 = 0,
	AWG_VERSION_1,
	AWG_VERSION_LAST
} AWG_VERSION;
#define AWG_VARIANTS AWG_VERSION_LAST


#define		AWG_CLOCKSELECT	DSP_CLOCKSELECT

#define     AWG_CLOCK_A		  DSP_CLOCK_A
#define     AWG_CLOCK_B		  DSP_CLOCK_B
#define 	AWG_CLOCK_SYNC_1  DSP_CLOCK_SYNC_1
#define 	AWG_CLOCK_SYNC_2  DSP_CLOCK_SYNC_2
#define 	AWG_CLOCK_SYNC_3  DSP_CLOCK_SYNC_3
#define 	AWG_CLOCK_SYNC_4  DSP_CLOCK_SYNC_4
#define 	AWG_CLOCK_SYNC_5  DSP_CLOCK_SYNC_5
#define 	AWG_CLOCK_SYNC_6  DSP_CLOCK_SYNC_6
#define 	AWG_CLOCK_SYNC_7  DSP_CLOCK_SYNC_7
#define 	AWG_CLOCK_SYNC_8  DSP_CLOCK_SYNC_8



#define		AWG_PCLOCKMODE	  DSP_PCLOCKMODE

#define		AWG_PCLOCK_SINE   DSP_PCLOCK_SINE
#define    	AWG_PCLOCK_SQUARE DSP_PCLOCK_SQUARE
#define		AWG_PCLOCK_OFF	  DSP_PCLOCK_OFF

#define		AWG_DISCONNECTED			DSP_DISCONNECTED
#define 	AWG_SINGLE_ENDED_POS		DSP_SINGLE_ENDED_POS
#define		AWG_SINGLE_ENDED_NEG		DSP_SINGLE_ENDED_NEG
#define		AWG_DIFFERENTIAL			DSP_DIFFERENTIAL
#define		AWG_AUX_J1					DSP_AUX_J1
#define		AWG_AUX_J2					DSP_AUX_J2
#define		AWG_ABUS_SINGLE_ENDED_POS	DSP_ABUS_SINGLE_ENDED_POS
#define		AWG_ABUS_SINGLE_ENDED_NEG	DSP_ABUS_SINGLE_ENDED_NEG
#define		AWG_ABUS_DIFFERENTIAL		DSP_ABUS_DIFFERENTIAL
#define		AWG_CALBUS_SINGLE_ENDED_POS	DSP_CALBUS_SINGLE_ENDED_POS
#define		AWG_CALBUS_SINGLE_ENDED_NEG	DSP_CALBUS_SINGLE_ENDED_NEG
#define		AWG_CALBUS_DIFFERENTIAL		DSP_CALBUS_DIFFERENTIAL
#define		AWG_CONNECTIONTYPE			DSP_CONNECTIONTYPE

// type to describe valid AWG voltage ranges
// NOTE:  Add enumeration literals at END of list.
typedef enum 
{	
    AWG_RANGE_4V,
    AWG_RANGE_2V,
	AWG_RANGE_1V,
    AWG_RANGE_0_5V,
	AWG_RANGE_0_25V,
	AWG_RANGE_UNKNOWN,
	AWG_NRANGES
} AWG_RANGETYPE;

typedef enum 
    {	
    	AWG_IMPED_HIGH = 0,
    	AWG_50OHM
    }AWG_OUTPUTTYPE;


typedef enum 
    {	
		AWG_TRIGGER_CPU = 0,
//		AWG_TRIGGER_EXT,
		AWG_TRIGGER_SYNC_1,
		AWG_TRIGGER_SYNC_2,
		AWG_TRIGGER_SYNC_3,
		AWG_TRIGGER_SYNC_4,
		AWG_TRIGGER_SYNC_5,
		AWG_TRIGGER_SYNC_6,
		AWG_TRIGGER_SYNC_7,
		AWG_TRIGGER_SYNC_8,
		AWG_TRIGGER_SW
    }AWG_TRIGGERSRC;


typedef enum 
	{
		AWG_FILTER_2MHZ,
		AWG_FILTER_5MHZ,
		AWG_FILTER_BYPASS,
		AWG_FILTER_NOT_CONNECTED,
		AWG_FILTER_NO_CHANGE,
		AWG_FILTER_LAST_ENUM
	}AWG_FILTERTYPE;


#define AWG_NFILTERS		3
#define AWG_VER0_NFILTERS	2
#define AWG_MARKERTYPE		DSP_MARKERTYPE 

#define AWG_MARKER_NONE		DSP_MARKER_NONE
#define	AWG_MARKER_1		DSP_MARKER_1
#define	AWG_MARKER_2		DSP_MARKER_2
#define	AWG_MARKER_BOTH		DSP_MARKER_BOTH

typedef enum 
	{
		AWG_SYNCBUS_TRIGGER_MARKER_1,
		AWG_SYNCBUS_TRIGGER_MARKER_2,
		NUM_AWG_SYNCBUS_TRIGGER_MARKERS
	}AWG_SYNCBUS_TRIGGER ;

#define AWG_LOOPFOREVER		0

//////////////////////////////////////////////////////////////////////
// Digitizer enums
//////////////////////////////////////////////////////////////////////

typedef enum
{
	DIG_VERSION_0 = 0,
	DIG_VERSION_1,
	DIG_VERSION_2,                                // D. McFarland  SPR #100775, 100777, 100778
	DIG_VERSION_LAST // always last in list
} DIG_VERSION;
#define	DIG_VARIANTS	DIG_VERSION_LAST	

typedef enum 
	{
		DIG_CHAN1 = 1,
		DIG_CHAN2,
		DIG_DUAL_CHAN
	}DIG_CHANNEL;

// use DSP definitions

#define		DIG_CLOCKSELECT		DSP_CLOCKSELECT

#define     DIG_CLOCK_A		  DSP_CLOCK_A
#define     DIG_CLOCK_B		  DSP_CLOCK_B
#define 	DIG_CLOCK_SYNC_1  DSP_CLOCK_SYNC_1
#define 	DIG_CLOCK_SYNC_2  DSP_CLOCK_SYNC_2
#define 	DIG_CLOCK_SYNC_3  DSP_CLOCK_SYNC_3
#define 	DIG_CLOCK_SYNC_4  DSP_CLOCK_SYNC_4
#define 	DIG_CLOCK_SYNC_5  DSP_CLOCK_SYNC_5
#define 	DIG_CLOCK_SYNC_6  DSP_CLOCK_SYNC_6
#define 	DIG_CLOCK_SYNC_7  DSP_CLOCK_SYNC_7
#define 	DIG_CLOCK_SYNC_8  DSP_CLOCK_SYNC_8


#define		DIG_DISCONNECTED			DSP_DISCONNECTED
#define		DIG_SINGLE_ENDED_POS		DSP_SINGLE_ENDED_POS
#define		DIG_SINGLE_ENDED_NEG		DSP_SINGLE_ENDED_NEG
#define		DIG_DIFFERENTIAL			DSP_DIFFERENTIAL
#define		DIG_AUX_J1					DSP_AUX_J1
#define		DIG_AUX_J2					DSP_AUX_J2
#define		DIG_ABUS_SINGLE_ENDED_POS	DSP_ABUS_SINGLE_ENDED_POS
#define		DIG_ABUS_SINGLE_ENDED_NEG	DSP_ABUS_SINGLE_ENDED_NEG
#define		DIG_ABUS_DIFFERENTIAL		DSP_ABUS_DIFFERENTIAL

#define		DIG_CALBUS_SINGLE_ENDED_POS	DSP_CALBUS_SINGLE_ENDED_POS
#define		DIG_CALBUS_SINGLE_ENDED_NEG	DSP_CALBUS_SINGLE_ENDED_NEG
#define		DIG_CALBUS_DIFFERENTIAL		DSP_CALBUS_DIFFERENTIAL
#define		DIG_CONNECTIONTYPE			DSP_CONNECTIONTYPE


#define		DIG_PCLOCKMODE		DSP_PCLOCKMODE

#define		DIG_PCLOCK_SINE   DSP_PCLOCK_SINE
#define    	DIG_PCLOCK_SQUARE DSP_PCLOCK_SQUARE
#define		DIG_PCLOCK_OFF	  DSP_PCLOCK_OFF


typedef enum
{
	DIG_RANGE_4V = 0,
	DIG_RANGE_1V,
	DIG_RANGE_250MV,        // ver0 12 bit does not have this range
	DIG_RANGE_NO_CHANGE     // must match rangeStrings in DigPropertySet.cpp
}  DIG_RANGETYPE;

#define DIG_NRANGES 3
#define DIG_VER0_NRANGES 2

#define DIG_RANGETYPE_TO_FLOAT( dig_rangetype_enum )                      \
( (dig_rangetype_enum) == DIG_RANGE_250MV ? 0.250  :                     \
    ( (dig_rangetype_enum) == DIG_RANGE_1V ? 1.0  :                   \
        ( (dig_rangetype_enum) == DIG_RANGE_4V ? 4.0 :0.0 )       \
    )                                                               \
)

typedef enum 
    {	
    	DIG_IMPED_HIGH = 0,
    	DIG_50OHM
	}DIG_IMPEDTYPE;

typedef enum 
    {	
		DIG_TRIGGER_CPU = 0,
//		DIG_TRIGGER_EXT,
		DIG_TRIGGER_SYNC_1,
		DIG_TRIGGER_SYNC_2,
		DIG_TRIGGER_SYNC_3,
		DIG_TRIGGER_SYNC_4,
		DIG_TRIGGER_SYNC_5,
		DIG_TRIGGER_SYNC_6,
		DIG_TRIGGER_SYNC_7,
		DIG_TRIGGER_SYNC_8,
		DIG_TRIGGER_SW
    }DIG_TRIGGERSRC;


typedef enum
{
	DIG_NO_FILTER=0,		
	DIG_FILTER_7MHZ,		
	DIG_FILTER_2_5MHZ,	
	DIG_FILTER_NO_CHANGE
} DIG_FILTERTYPE;

//#define	DIG_FILTERTYPE			DSP_FILTER_TYPE
//#define	DIG_NO_FILTER			DSP_FILTER_1
//#define	DIG_FILTER_7MHZ			DSP_FILTER_2
//#define DIG_FILTER_2_5MHZ		DSP_FILTER_3
//#define	DIG_FILTER_NO_CHANGE	DSP_FILTER_4


#define DIG_NFILTERS		3
#define DIG_VER0_NFILTERS	2

#define DIG_MARKERTYPE		DSP_MARKERTYPE 

#define DIG_MARKER_NONE		DSP_MARKER_NONE
#define	DIG_MARKER_1		DSP_MARKER_1
#define	DIG_MARKER_2		DSP_MARKER_2
#define	DIG_MARKER_BOTH		DSP_MARKER_BOTH

typedef enum 
	{
		DIG_AC_COUPLED = 0,
		DIG_DC_COUPLED
	}DIG_COUPLERTYPE;


typedef enum 
	{
		DIG_MAG = 0,
		DIG_TIME,
		DIG_FREQ,
		DIG_MAG_PHASE
	}DIG_MEASURE_TYPE;


//class GDsp
//{
//public:
//	GDsp();
//	virtual ~GDsp();
//    static const HINSTANCE& GetHInst (void);
//    static CString LoadCString (UINT);              // Load CString with DSP DLL handle.
//};

#endif

