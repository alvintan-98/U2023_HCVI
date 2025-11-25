//---------------------------------------------------------------------------------------------------------------------
// GDspHR.h
//---------------------------------------------------------------------------------------------------------------------
//
// 2003-09-12 jvf   SPR 77890      - updated for checker
// 2003-02-17 jvf   SPR LTXun25723 - fix generic code
// 2003-01-20 jvf   SPR LTXun25252 - change notch filter to bandpass
// 2003-01-08 jvf   SPR LTXun24890 - add connect marker syntax
// 2003-01-07 jvf   SPR LTXun25009 - add awghr analog bus connections
//---------------------------------------------------------------------------------------------------------------------

#ifndef GDspHr_H
#define GDspHr_H



//---------------------------------------------------------------------------------------------------------------------
// DEFINES
//---------------------------------------------------------------------------------------------------------------------
#define DSPHRNAME "DspHR"
#define AWGHRNAME "AwgHR"
#define DIGHRNAME "DigHR"



//---------------------------------------------------------------------------------------------------------------------
// DSPHR DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DSPHR CLOCK
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{ 
  DSPHR_CLOCK_SCB = 0,
  DSPHR_CLOCK_A,
  DSPHR_CLOCK_B,
  DSPHR_CLOCK_SYNC_1 = 8,
  DSPHR_CLOCK_SYNC_2,
  DSPHR_CLOCK_SYNC_3,
  DSPHR_CLOCK_SYNC_4,
  DSPHR_CLOCK_SYNC_5,
  DSPHR_CLOCK_SYNC_6,
  DSPHR_CLOCK_SYNC_7,
  DSPHR_CLOCK_SYNC_8
} DSPHR_CLOCKSELECT;

typedef enum 
{ 
  DSPHR_PCLOCK_SINE = 0,
  DSPHR_PCLOCK_SQUARE,
  DSPHR_PCLOCK_OFF
} DSPHR_PCLOCKMODE;

typedef enum 
{ 
  DSPHR_DDS_A = 0,
  DSPHR_DDS_B,
  DSPHR_DDS_P
} DSPHR_DDSTYPE;


//---------------------------------------------------------------------------------------------------------------------
// DSPHR CONNECTIONS
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{
  DSPHR_SINGLE_ENDED_POS = 0,
  DSPHR_SINGLE_ENDED_NEG,
  DSPHR_DIFFERENTIAL,
  DSPHR_AUX_SINGLE_ENDED_POS,
  DSPHR_AUX_SINGLE_ENDED_NEG,
  DSPHR_AUX_DIFFERENTIAL,
  DSPHR_ABUS_SINGLE_ENDED_POS,
  DSPHR_ABUS_SINGLE_ENDED_NEG,
  DSPHR_ABUS_DIFFERENTIAL,
  DSPHR_CBUS_HI_POS,
  DSPHR_CBUS_HI_NEG,
  DSPHR_CBUS_LO,
  DSPHR_CBUS_LO_GND,
  DSPHR_CBUS_HI_POS_LO,
  DSPHR_CBUS_HI_POS_LO_GND,
  DSPHR_CONNECTIONTYPE_MAX
} DSPHR_CONNECTIONTYPE;
  

//---------------------------------------------------------------------------------------------------------------------
// DSPHR MARKERS
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{ 
  DSPHR_MARKER_NONE = 0,
  DSPHR_MARKER_1,
  DSPHR_MARKER_2,
  DSPHR_MARKER_BOTH
} DSPHR_MARKERTYPE ;

typedef enum 
{ 
  DSPHR_MARKER_DISABLED = 0,
  DSPHR_MARKER_ENABLED 

} DSPHR_MARKER_STATE;


//---------------------------------------------------------------------------------------------------------------------
// DSPHR TRIGGERS
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{ 
  DSPHR_TRIGGER_CPU = 0,
  DSPHR_TRIGGER_SYNC_1,
  DSPHR_TRIGGER_SYNC_2,
  DSPHR_TRIGGER_SYNC_3,
  DSPHR_TRIGGER_SYNC_4,
  DSPHR_TRIGGER_SYNC_5,
  DSPHR_TRIGGER_SYNC_6,
  DSPHR_TRIGGER_SYNC_7,
  DSPHR_TRIGGER_SYNC_8,
  DSPHR_TRIGGER_SW
} DSPHR_TRIGGERSRC;




//---------------------------------------------------------------------------------------------------------------------
// AWGHR DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// AWGHR PINS
//---------------------------------------------------------------------------------------------------------------------
typedef enum
{
  AWGHR_CHAN_1 = 1,
  AWGHR_CHAN_2,
  AWGHR_DUAL_CHAN
} AWGHR_PINS;


//---------------------------------------------------------------------------------------------------------------------
// AWGHR CONNECTION
//---------------------------------------------------------------------------------------------------------------------
typedef enum
{
  AWGHR_DIFFERENTIAL = 0,
  AWGHR_SINGLE_ENDED_POS_LOC,
  AWGHR_SINGLE_ENDED_POS_REM,
  AWGHR_SINGLE_ENDED_NEG,
  AWGHR_AUX_DIFFERENTIAL,
  AWGHR_AUX_SINGLE_ENDED_POS_LOC,
  AWGHR_AUX_SINGLE_ENDED_POS_REM,
  AWGHR_AUX_SINGLE_ENDED_NEG,
  AWGHR_ANA_DIFFERENTIAL,
  AWGHR_ANA_SINGLE_ENDED_POS_LOC,
  AWGHR_ANA_SINGLE_ENDED_POS_REM,
  AWGHR_ANA_SINGLE_ENDED_NEG,
  AWGHR_CAL_DIFFERENTIAL,
  AWGHR_CAL_SINGLE_ENDED_POS_LOC,
  AWGHR_CAL_SINGLE_ENDED_POS_REM,
  AWGHR_CAL_SINGLE_ENDED_NEG,
  AWGHR_CONNECTIONTYPE_MAX
} AWGHR_CONNECTIONTYPE;


//---------------------------------------------------------------------------------------------------------------------
// AWGHR RANGES
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{
  AWGHR_RANGE_6V = 0,
  AWGHR_RANGE_3V,
  AWGHR_RANGE_1_5V,
  AWGHR_RANGE_0_75V,
  AWGHR_RANGE_0_375V,
  AWGHR_RANGETYPE_MAX
} AWGHR_RANGETYPE;


//---------------------------------------------------------------------------------------------------------------------
// AWGHR FILTERS
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{
  AWGHR_FILTER_BYPASS = 0,
  AWGHR_FILTER_RECONSTRUCTION,
  AWGHR_FILTER_NOISE_REDUCTION,
  AWGHR_FILTER_BANDPASS,
  AWGHR_FILTERTYPE_MAX
} AWGHR_FILTERTYPE;

//------------------------------------------------
//	AWGHR RELAYS
//------------------------------------------------
typedef enum
{
	AWGHR_RELAY_OPEN = 0,
	AWGHR_RELAY_CLOSE

} AWGHR_RELAY_COMMAND;

typedef enum
{
	AWGHR_DUT_POS = 0,
	AWGHR_DUT_NEG,
	AWGHR_ANALOG1,
	AWGHR_ANALOG2,
	AWGHR_AUX_POS,
	AWGHR_AUX_NEG,
	AWGHR_SRC_POS,
	AWGHR_SRC_NEG,
	AWGHR_DUT_RTN,
	AWGHR_AUX_RTN,
	AWGHR_GND_RTN,
	AWGHR_AMP_INPUT,
	AWGHR_NUM_OUTPUTS

} AWGHR_OUTPUT_RELAYS;

//---------------------------------------------------------------------------------------------------------------------
// DIGHR DEFINES
//---------------------------------------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------------------------------------
// DIGHR PINS
//---------------------------------------------------------------------------------------------------------------------
typedef enum
{
  DIGHR_CHAN_1 = 1,
  DIGHR_CHAN_2,
  DIGHR_DUAL_CHAN
} DIGHR_PINS;        // must match pinStrings in DigHrPropertySet.cpp


//---------------------------------------------------------------------------------------------------------------------
// DIGHR CONNECTIONS
//---------------------------------------------------------------------------------------------------------------------
typedef enum
{
  DIGHR_SINGLE_ENDED_POS = 0,
  DIGHR_SINGLE_ENDED_NEG,
  DIGHR_DIFFERENTIAL,
  DIGHR_AUX_SINGLE_ENDED_POS,
  DIGHR_AUX_SINGLE_ENDED_NEG,
  DIGHR_AUX_DIFFERENTIAL,
  DIGHR_ANA_SINGLE_ENDED_POS,
  DIGHR_ANA_SINGLE_ENDED_NEG,
  DIGHR_ANA_DIFFERENTIAL,
  DIGHR_CAL_SINGLE_ENDED_POS,
  DIGHR_CAL_SINGLE_ENDED_NEG,
  DIGHR_CAL_DIFFERENTIAL,
  DIGHR_CONNECTIONTYPE_MAX
} DIGHR_CONNECTIONTYPE;      // must match connectionStrings in DigHrPropertySet.cpp

#define DIGHR_DISCONNECTED DIGHR_CONNECTIONTYPE_MAX


//---------------------------------------------------------------------------------------------------------------------
// DIGHR RANGES
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{
  DIGHR_RANGE_6V = 0,
  DIGHR_RANGE_3V,
  DIGHR_RANGE_1_5V,
  DIGHR_RANGE_0_75V,
  DIGHR_RANGE_0_375V,
  DIGHR_RANGETYPE_MAX
} DIGHR_RANGETYPE;           // must match rangeStrings in DigHrPropertySet.cpp

#define FLOAT_TO_DIGHR_RANGETYPE( range )                           \
( (range) <= 0.375 ? DIGHR_RANGE_0_375V :                           \
        ( (range) <= 0.75 ? DIGHR_RANGE_0_75V :                         \
            ( (range) <= 1.5 ? DIGHR_RANGE_1_5V :                       \
                ( (range) <= 3.0 ? DIGHR_RANGE_3V : DIGHR_RANGE_6V )    \
            )                                                           \
        )                                                               \
)

#define DIGHR_RANGETYPE_TO_FLOAT( dighr_enum )                      \
static_cast<float>                                                  \
( (dighr_enum) == DIGHR_RANGE_0_375V ? 0.375  :                     \
    ( (dighr_enum) == DIGHR_RANGE_0_75V ? 0.75  :                   \
        ( (dighr_enum) == DIGHR_RANGE_1_5V ? 1.5 :                  \
            ( (dighr_enum) == DIGHR_RANGE_3V ? 3.0 :                \
                ( (dighr_enum) == DIGHR_RANGE_6V ? 6.0 :0.0 )       \
            )                                                       \
        )                                                           \
    )                                                               \
)

//---------------------------------------------------------------------------------------------------------------------
// DIGHR FILTERS
//---------------------------------------------------------------------------------------------------------------------
typedef enum 
{
  DIGHR_FILTER_LP_BYPASS_BR_BYPASS = 0,
  DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS,
  DIGHR_FILTER_LP_NOISE_BR_BYPASS,
  DIGHR_FILTER_LP_BYPASS_BR_NOTCH,
  DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH,
  DIGHR_FILTER_LP_NOISE_BR_NOTCH,
  DIGHR_FILTERTYPE_MAX
} DIGHR_FILTERTYPE;              // must match filterStrings in DigHrPropertySet.cpp

typedef enum 
{
  DIGHR_LP_FILTER_BYPASS = 0,
  DIGHR_LP_FILTER_ANTIALIAS,
  DIGHR_LP_FILTER_NOISE,
  DIGHR_LP_FILTERTYPE_MAX
} DIGHR_LP_FILTERTYPE;              // must match filterStrings in DigHrPropertySet.cpp

typedef enum 
{
  DIGHR_BR_FILTER_BYPASS = 0,
  DIGHR_BR_FILTER_NOTCH,
  DIGHR_BR_FILTERTYPE_MAX
} DIGHR_BR_FILTERTYPE;              // must match filterStrings in DigHrPropertySet.cpp


#endif // GDspHr_H

