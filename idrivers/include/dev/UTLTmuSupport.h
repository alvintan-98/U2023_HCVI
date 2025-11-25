#pragma once
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"

/** @file 
    @brief Definitions shared between generic and physical TMU drivers. 
    @ingroup Drivers */


/// Generic DSP driver name
const   char  *const TMU_NAME          =       "tmu";

/// Generic TMU GDT name
const   char  *const TMU_GDT_NAME      =       "TMU";

namespace UTL {

/// TMU driver property IDs.
/** For backward compatability add new enums to the end of the list. */
enum TMU_PR
{	

// I. Individual Properties for physical drivers

	// 1. Connect Section:
	TMU_PR_CONNECT_PATH,
	TMU_PR_RANGE_VMAX,	
	TMU_PR_RANGE_VMIN,
	TMU_PR_RANGE_IMAX,	
	TMU_PR_RANGE_IMIN,
	TMU_PR_FILTER_TYPE,	
	TMU_PR_FILTER_FREQUENCY,
				
	// 2. Levels Section:
	TMU_PR_VOH,
	TMU_PR_VOH_HYST,		
	TMU_PR_VOL,
	TMU_PR_VOL_HYST,	
	TMU_PR_VTRIG,
	TMU_PR_VTRIG_HYST,	
			
	TMU_PR_IOH,
	TMU_PR_IOH_HYST,		
	TMU_PR_IOL,
	TMU_PR_IOL_HYST,	
	TMU_PR_CMP_VSTATE,	
	TMU_PR_CMP_ISTATE,
	TMU_PR_TEST_STATE,		
					
	// 3. Trigger Section:
	TMU_PR_TRIGGER_TYPE,
	TMU_PR_TRIGGER_EDGE,
	TMU_PR_TRIGGER_SYNC,	
	TMU_PR_TRIGGER_SYNC_LINE,	
	TMU_PR_TRIGGER_TIME_DELAY,	
	TMU_PR_TRIGGER_EVENT_DELAY,	
	
		
	// 4. Measure Section:
	TMU_PR_INVALID_MEASURE_VALUE,
	TMU_PR_MEASURE_MODE,
	TMU_PR_SAMPLES,
	TMU_PR_EVENTS,	
	TMU_PR_MEASURE_TYPE,
	TMU_PR_START_COMPARATOR,
	TMU_PR_STOP_COMPARATOR,
	TMU_PR_START_EDGE,
	TMU_PR_STOP_EDGE,		
	TMU_PR_DELAY_DIRECTION,	
	TMU_PR_DIGITIZE_MODE,
	TMU_PR_START,
	TMU_PR_WAIT,	
	TMU_PR_TIMEOUT_BOOL,
	TMU_PR_READ_STATUS,
	TMU_PR_READ_SAMPLES,
	TMU_PR_READ_AVERAGE,
	TMU_PR_READ_MIN,			
	TMU_PR_READ_MAX,
	TMU_PR_READ_STDDEV,
	TMU_PR_READ_EVENT_COUNT,
	TMU_PR_READ_EXPECTED,
	TMU_PR_MEASURE_TRIGGER_MODE,
	TMU_PR_DIGITAL_FREQ_COUNT,
	TMU_READ_GATE_TIME,
	TMU_PR_READ_RESOLUTION,
				
	// 5. Misc Section:
	TMU_PR_TIMEOUT,	
	TMU_PR_MUX_MODE,
	TMU_PR_PRESCALER,
	TMU_PR_INITIALIZE,	

// II. Structure Properties       

	// 1. Connect Section:
	TMU_PR_CONNECT_SETUP,	
	TMU_PR_RANGE_SETUP,	
	TMU_PR_FILTER_SETUP,
		
	// 2. Levels Section:
	TMU_PR_VLEVELS_SETUP,
	TMU_PR_ILEVELS_SETUP,
	TMU_PR_TEST_CMP_SETUP,	
				
	// 3. Trigger Section:
	TMU_PR_TRIGGER_SETUP,	
	TMU_PR_TRIGGER_DELAY_SETUP,
		
	// 4. Measure Section:
	TMU_PR_MEASURE_SETUP,		
	TMU_PR_MEASURE_COUNT_SETUP,	

	TMU_PR_DCV_DISPATCH,

	// Additional properties for AT1x
	TMU_PR_VMID,
	TMU_PR_SETUP_WAVEFORM_MEASURE,
	TMU_PR_READ_AVERAGE_FOR_TYPE,
	TMU_PR_READ_SAMPLES_FOR_TYPE,
	TMU_PR_READ_MEASURE_WAVEFORM_COUNT,
	TMU_PR_READ_MEASURE_WAVEFORM,
	TMU_PR_READ_REFERENCE_WAVEFORM_COUNT,
	TMU_PR_READ_REFERENCE_WAVEFORM,
	TMU_PR_PATH_DELAY,
    
    TMU_PR_SURETEST_SUPPORT, // Property to execute various SureTest executable operations. This is a pin-based property.
    
	NUM_TMU_PROPS               // total number of TMU properties (keep this last)
};


/// TMU start type passed to the TMU_PR_START property
enum UTL_TMU_START_TYPE
    {
        /// The measurement is started with the TMU.Start statement
        UTL_TMU_START_USER,
        /// The measurement is started with a TMU.Measure* statement
        UTL_TMU_START_MEASURE,
// @cond INTERNAL
        UTL_TMU_START_NUM
// @endcond
    };



/// Task list for the UTL_TMU_CONNECT_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_CONNECT_PATH_TASK
{
    /// Task for the Connect statement 
	UTL_TMU_CONNECT_TASK,
    /// Task for the Disconnect statement 
	UTL_TMU_DISCONNECT_TASK,
// @cond INTERNAL
 	UTL_TMU_CONNECT_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_CONNECT_SETUP property.
struct UTL_TMU_CONNECT_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_CONNECT_PATH_TASK Task;
    /// Connect path (direct, buffered)
    const TMUConnectPathS& Path;
	/// SmartMatrix control flag.  True = Matrix not affected. False = whole path is controlled.
    const bool InstrToMatrixOnly;

    /// Constructor for UTL_TMU_CONNECT_TASK
    UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_PATH_TASK task, const TMUConnectPathS& path, bool iToMOnly=false):
	    Task (task), Path(path), InstrToMatrixOnly(iToMOnly) {}

    /// Constructor for UTL_TMU_DISCONNECT_TASK
    UTL_TMU_CONNECT_STRUCT (UTL_TMU_CONNECT_PATH_TASK task):
        Task (task), Path(UTL_VOID), InstrToMatrixOnly(false) {}

	UTL_TMU_CONNECT_STRUCT ():
		Task (UTL_TMU_DISCONNECT_TASK), Path(UTL_VOID), InstrToMatrixOnly(false){}
};


/// Task list for the UTL_TMU_RANGE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_RANGE_TASK
{
    /// Task for the SetRange statement 
	UTL_SET_RANGE_TASK,
// @cond INTERNAL
 	UTL_TMU_RANGE_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_RANGE_SETUP property.
struct UTL_TMU_RANGE_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_RANGE_TASK Task;
    /// Maximum voltage range
    const FloatM1D& Max;
    /// Minimum voltage range
    const FloatM1D& Min;
    /// Measure mode (voltage, current)
    const TMUMeasureModeS& Mode;
    
    /// Constructor for UTL_SET_RANGE_TASK 
    UTL_TMU_RANGE_STRUCT (UTL_TMU_RANGE_TASK task, const FloatM1D& iMax, const FloatM1D& iMin, const TMUMeasureModeS& iMode):
        Task (task), Max(iMax), Min(iMin), Mode(iMode){}
};


/// Task list for the UTL_TMU_FILTER_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_FILTER_TASK
{
    /// Task for the SetFilter statement
	UTL_SET_FILTER_TASK,
// @cond INTERNAL
 	UTL_TMU_FILTER_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_FILTER_SETUP property.
struct UTL_TMU_FILTER_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_FILTER_TASK Task;
    /// Filter type (low-pass, bypass)
    const TMUFilterTypeS& FilterType;
    /// Filter frequency
    const FloatM1D& Frequency;

    /// Constructor for UTL_SET_FILTER_TASK 
    UTL_TMU_FILTER_STRUCT (UTL_TMU_FILTER_TASK task, const TMUFilterTypeS& iFilterType, const FloatM1D& iFrequency):
        Task (task), FilterType(iFilterType), Frequency(iFrequency){}
};


/// Task list for the UTL_TMU_VLEVELS_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_VLEVELS_TASK
{
    /// Task for the SetVoh statement
	UTL_TMU_VOH_TASK,
    /// Task for the SetVoh statement with hysteresis
	UTL_TMU_VOH_HYST_TASK,	
    /// Task for the SetVol statement
	UTL_TMU_VOL_TASK,
    /// Task for the SetVol statement with hysteresis
	UTL_TMU_VOL_HYST_TASK,	
    /// Task for the SetVohVol statement 
	UTL_TMU_VOHVOL_TASK,
    /// Task for the SetVohVol statement with hysteresis
	UTL_TMU_VOHVOL_HYST_TASK,		
    /// Task for the SetVtrig statement
	UTL_TMU_VTRIG_TASK,	
    /// Task for the SetVtrig statement with hysteresis
	UTL_TMU_VTRIG_HYST_TASK,		
// @cond INTERNAL
 	UTL_TMU_VLEVEL_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_VLEVELS_SETUP property.
struct UTL_TMU_VLEVELS_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_VLEVELS_TASK Task;
    /// Voh level
    const FloatM1D& VohLevel;
    /// Voh hysteresis
    const FloatM1D& VohHysteresis;
    /// Vol level
    const FloatM1D& VolLevel;
    /// Vol hysteresis
    const FloatM1D& VolHysteresis;
    /// Vtrig level
    const FloatM1D& VtrigLevel;
    /// Vtrig hysteresis
    const FloatM1D& VtrigHysteresis;
        
    /// Constructor for UTL_TMU_VOHVOL_TASK, UTL_TMU_VOH_TASK, and UTL_TMU_VOL_TASK   
    UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VLEVELS_TASK task, const FloatM1D& iVohLevel, const FloatM1D& iVolLevel):
        Task (task), VohLevel(iVohLevel), VohHysteresis(UTL_VOID), VolLevel(iVolLevel), VolHysteresis(UTL_VOID), VtrigLevel(UTL_VOID), VtrigHysteresis(UTL_VOID){}
	    
    /// Constructor for UTL_TMU_VOHVOL_HYST_TASK, UTL_TMU_VOL_HYST_TASK, and UTL_TMU_VOH_HYST_TASK   
    UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VLEVELS_TASK task,const FloatM1D& iVohLevel, const FloatM1D& iVohHysteresis, const FloatM1D& iVolLevel, const FloatM1D& iVolHysteresis  ):
        Task (task), VohLevel(iVohLevel), VohHysteresis(iVohHysteresis), VolLevel(iVolLevel), VolHysteresis(iVolHysteresis), VtrigLevel(UTL_VOID), VtrigHysteresis(UTL_VOID){}
    
    /// Constructor for UTL_TMU_VTRIG_TASK and UTL_TMU_VTRIG_HYST_TASK    
    UTL_TMU_VLEVELS_STRUCT (UTL_TMU_VLEVELS_TASK task,const FloatM1D& iVohLevel, const FloatM1D& iVohHysteresis, 
    						      const FloatM1D& iVolLevel, const FloatM1D& iVolHysteresis, const FloatM1D& iVtrigLevel, const FloatM1D& iVtrigHysteresis  ):
        Task (task), VohLevel(iVohLevel), VohHysteresis(iVohHysteresis), VolLevel(iVolLevel), VolHysteresis(iVolHysteresis), VtrigLevel(iVtrigLevel), VtrigHysteresis(iVtrigHysteresis){}	
};

/// Task list for the UTL_TMU_ILEVELS_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_ILEVELS_TASK
{
    /// Task for the SetIoh statement
	UTL_TMU_IOH_TASK,
    /// Task for the SetIoh statement with hysteresis
	UTL_TMU_IOH_HYST_TASK,	
    /// Task for the SetIol statement
	UTL_TMU_IOL_TASK,
    /// Task for the SetIol statement with hysteresis
	UTL_TMU_IOL_HYST_TASK,	
    /// Task for the SetIohIol statement
	UTL_TMU_IOHIOL_TASK,	
    /// Task for the SetIohIol statement with hysteresis
	UTL_TMU_IOHIOL_HYST_TASK,		
// @cond INTERNAL
 	UTL_TMU_ILEVEL_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_ILEVELS_SETUP property.
struct UTL_TMU_ILEVELS_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_ILEVELS_TASK Task;
    /// Ioh level
    const FloatM1D& IohLevel;
    /// Ioh hysteresis
    const FloatM1D& IohHysteresis;
    /// Iol level
    const FloatM1D& IolLevel;
    /// Iol hysteresis
    const FloatM1D& IolHysteresis;
        
    /// Constructor for UTL_TMU_IOHIOL_TASK, UTL_TMU_IOH_TASK, and UTL_TMU_IOL_TASK   
    UTL_TMU_ILEVELS_STRUCT (UTL_TMU_ILEVELS_TASK task, const FloatM1D& iIohLevel, const FloatM1D& iIolLevel):
        Task (task), IohLevel(iIohLevel), IohHysteresis(UTL_VOID), IolLevel(iIolLevel), IolHysteresis(UTL_VOID){}
	    
    /// Constructor for UTL_TMU_IOHIOL_HYST_TASK, UTL_TMU_IOL_HYST_TASK, and UTL_TMU_IOH_HYST_TASK   	    
    UTL_TMU_ILEVELS_STRUCT (UTL_TMU_ILEVELS_TASK task,const FloatM1D& iIohLevel, const FloatM1D& iIohHysteresis, const FloatM1D& iIolLevel, const FloatM1D& iIolHysteresis  ):
        Task (task), IohLevel(iIohLevel), IohHysteresis(iIohHysteresis), IolLevel(iIolLevel), IolHysteresis(iIolHysteresis){}
};



/// Task list for the UTL_TMU_TEST_CMP_STRUCT structure.
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_TEST_CMP_TASK
{
    /// Task for the TestCompareState statement
    /** It reads the comparator state, compares it and stores the result into
        the cache of the TMU_PR_TEST_STATE property. The generic driver reads 
        it from there. */
	UTL_TMU_TEST_CMP_STATE_TASK,
// @cond INTERNAL
 	UTL_TMU_TEST_CMP_NUM 
// @endcond
};


/// A structure for passing to the TMU_PR_TEST_CMP_SETUP property.
struct UTL_TMU_TEST_CMP_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_TEST_CMP_TASK Task;
    /// State to compare with
    const TMUCMPStateS& State;
    /// Comparator type (VoH, Vol, etc.)
    const TMUCMPTypeS& Type;
        
    /// Constructor for UTL_TMU_TEST_CMP_TASK
    UTL_TMU_TEST_CMP_STRUCT (UTL_TMU_TEST_CMP_TASK task, const TMUCMPStateS& iState,  const TMUCMPTypeS& iType):
        Task (task), State(iState), Type(iType){}
};



/// Task list for the UTL_TMU_TRIGGER_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_TRIG_TASK
{
    /// Task for the SetTrigger statement
	UTL_TMU_TRIGGER_TASK,	
    /// Task for the SetTrigger statement with sync reference
	UTL_TMU_TRIGGER_ON_SYNC_TASK,	
// @cond INTERNAL
 	UTL_TMU_TRIGGER_NUM 
// @endcond
};


/// A structure for passing to the TMU_PR_TRIGGER_SETUP property.
struct UTL_TMU_TRIGGER_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_TRIG_TASK   Task;
    /// Trigger type (pattern, pins, sync reference)
    const TMUTriggerTypeS& Type; 
    /// Trigger pins
    const PinML&           TriggerPins;  
    /// Trigger signal edge
    const TMUEdgeTypeS&    Edge; 
    /// Sync reference
    const StringS&         SyncRef;
    /// Sync line 
    const IntM1D&          SyncRefLine;

    /// Constructor for UTL_TMU_TRIGGER_TASK
    UTL_TMU_TRIGGER_STRUCT (UTL_TMU_TRIG_TASK task, const TMUTriggerTypeS& iType, const PinML& iTriggerPins, const TMUEdgeTypeS & iEdge):
        Task(task), Type(iType), TriggerPins(iTriggerPins), Edge(iEdge) , SyncRef(UTL_VOID), SyncRefLine(UTL_VOID){}

    /// Constructor for UTL_TMU_TRIGGER_ON_SYNC_TASK
    UTL_TMU_TRIGGER_STRUCT (UTL_TMU_TRIG_TASK task, const TMUTriggerTypeS& iType, const StringS& iSyncRef, const IntM1D& iSyncRefLine):
        Task(task), Type(iType), TriggerPins(UTL_VOID), Edge(UTL_VOID) , SyncRef(iSyncRef), SyncRefLine(iSyncRefLine){}
};


/// Task list for the UTL_TMU_TRIGGER_DELAY_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_TRIGGER_DELAY_TASK
{
    /// Task for the SetTriggerTimeDelay statement
	UTL_TMU_TIME_DELAY_TASK,
    /// Task for the SetTriggerEventDelay statement
	UTL_TMU_EVENT_DELAY_TASK,			
// @cond INTERNAL
 	UTL_TMU_TRIGGER_DELAY_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_TRIGGER_DELAY_SETUP property.
struct UTL_TMU_TRIGGER_DELAY_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_TRIGGER_DELAY_TASK Task;
    /// Time delay
    const FloatM1D&            TimeDelay;
    /// Event delay
    const UnsignedM1D&         EventDelay;
        
    /// Constructor for UTL_TMU_TIME_DELAY_TASK     
    UTL_TMU_TRIGGER_DELAY_STRUCT (UTL_TMU_TRIGGER_DELAY_TASK task, const FloatM1D& iTimeDelay):
        Task(task), TimeDelay(iTimeDelay), EventDelay(UTL_VOID){}

    /// Constructor for UTL_TMU_EVENT_DELAY_TASK     
    UTL_TMU_TRIGGER_DELAY_STRUCT (UTL_TMU_TRIGGER_DELAY_TASK task, const UnsignedM1D& iEventDelay ):
        Task(task), TimeDelay(UTL_VOID), EventDelay(iEventDelay){}
};


/// Task list for the UTL_TMU_MEASURE_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_MEASURE_TASK
{
    /// Task for the SetRiseTimeMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_RISETIME_TASK,	
    /// Task for the SetFallTimeMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_FALLTIME_TASK,	
    /// Task for the SetPulseWidthMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_PULSEWIDTH_TASK,
    /// Task for the SetDelayMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_DELAY_TASK,
    /// Task for the SetFrequencyMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_FREQUENCY_TASK,	
    /// Task for the SetPeriodMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_PERIOD_TASK,
    /// Task for the SetDutyCycleMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_DUTYCYCLE_TASK,	
    /// Task for the SetDigitizeMeasure statement 
	UTL_TMU_ATOMIC_MEASURE_DIGITIZE_TASK,
    /// Task for the MeasureRiseTime statement 
	UTL_TMU_MEASURE_RISETIME_TASK,	
    /// Task for the MeasureFallTime statement 
	UTL_TMU_MEASURE_FALLTIME_TASK,	
    /// Task for the MeasurePulseWidth statement 
	UTL_TMU_MEASURE_PULSEWIDTH_TASK,
    /// Task for the MeasureDelay statement 
	UTL_TMU_MEASURE_DELAY_TASK,
    /// Task for the MeasureFrequency statement 
	UTL_TMU_MEASURE_FREQUENCY_TASK,	
    /// Task for the MeasurePeriod statement 
	UTL_TMU_MEASURE_PERIOD_TASK,
    /// Task for the MeasureDutyCycle statement 
	UTL_TMU_MEASURE_DUTYCYCLE_TASK,	
    /// Task for the MeasureDigitize statement 
	UTL_TMU_MEASURE_DIGITIZE_TASK,
// @cond INTERNAL
	UTL_TMU_MEASURE_NUM 
// @endcond
};

/// A structure for passing to the TMU_PR_MEASURE_SETUP property.
struct UTL_TMU_MEASURE_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_MEASURE_TASK      Task;
    /// Measure type ( period, frequency, rise time, etc.)
    const TMUMeasureTypeS&    Type;
    /// Start comparator (Voh, Vol, etc.)
    const TMUComparatorS&     StartComparator;
    /// Stop comparator (Voh, Vol, etc.)
    const TMUComparatorS&     StopComparator;
    /// Start comparator edge
    const TMUEdgeTypeS&       StartEdge;
    /// Stop comparator edge
    const TMUEdgeTypeS&       StopEdge;
    /// Delay direction (input/output)
    const TMUDelayDirectionS& Direction;
    /// Digitize mode (absolute, relative)
    const TMUDigitizeModeS&   Mode;
    /// Number of samples to measure
    const UnsignedM1D&        Samples;
    /// Expected frequency
    const FloatM1D&           ExpectedFreq;
    /// Reference pins for the delay measurement
    const PinML&              RefPins;

     /// Constructor for rise/fall time setup
     UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task,const TMUMeasureTypeS & iType, const UnsignedM1D& iSamples ):
        Task(task), Type(iType), StartComparator(UTL_VOID), StopComparator(UTL_VOID), StartEdge(UTL_VOID), StopEdge(UTL_VOID), Direction(UTL_VOID), Mode(UTL_VOID), Samples(iSamples),
	ExpectedFreq(UTL_VOID), RefPins(UTL_VOID) {}   
    
    /// Constructor for pulse width setup
    UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task,const TMUMeasureTypeS & iType, const TMUComparatorS & iStartComparator, const TMUComparatorS & iStopComparator,
     const TMUEdgeTypeS & iStartEdge, const UnsignedM1D& iSamples ):
        Task(task), Type(iType), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(UTL_VOID), Direction(UTL_VOID), Mode(UTL_VOID), Samples(iSamples),
	ExpectedFreq(UTL_VOID), RefPins(UTL_VOID) {}

    /// Constructor for delay setup
    UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task, const TMUMeasureTypeS & iType, const PinML& refPins, const TMUComparatorS & iStartComparator, const TMUComparatorS & iStopComparator,
     const TMUEdgeTypeS & iStartEdge, const TMUEdgeTypeS & iStopEdge, const UnsignedM1D& iSamples ):
        Task(task), Type(iType), RefPins(refPins), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), Direction(UTL_VOID), Mode(UTL_VOID), Samples(iSamples),
	ExpectedFreq(UTL_VOID) {} 
         
    UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task,const TMUMeasureTypeS & iType, const PinML& refPins, const TMUComparatorS & iStartComparator, const TMUComparatorS & iStopComparator,
     const TMUEdgeTypeS & iStartEdge, const TMUEdgeTypeS & iStopEdge, const TMUDelayDirectionS & iDirection , const UnsignedM1D& iSamples):
        Task(task), Type(iType), RefPins(refPins), StartComparator(iStartComparator), StopComparator(iStopComparator), StartEdge(iStartEdge), StopEdge(iStopEdge), Direction(iDirection), Mode(UTL_VOID), Samples(iSamples),
	ExpectedFreq(UTL_VOID) {} 
    
    /// Constructor for period, frequency, and duty cycle	
    UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task,const TMUMeasureTypeS & iType, const TMUEdgeTypeS & iStartEdge , const UnsignedM1D& iSamples,  const FloatM1D& iExpectedFreq ):
        Task(task), Type(iType), StartComparator(UTL_VOID), StopComparator(UTL_VOID), StartEdge(iStartEdge), StopEdge(UTL_VOID), Direction(UTL_VOID), Mode(UTL_VOID), Samples(iSamples) ,
	ExpectedFreq(iExpectedFreq), RefPins(UTL_VOID) {}	
	
    /// Constructor for digitization
    UTL_TMU_MEASURE_STRUCT (UTL_TMU_MEASURE_TASK task,const TMUMeasureTypeS & iType, const TMUEdgeTypeS & iStartEdge,  TMUDigitizeModeS iMode, const UnsignedM1D& iSamples,  const FloatM1D& iExpectedFreq  ):
        Task(task), Type(iType), StartComparator(UTL_VOID), StopComparator(UTL_VOID), StartEdge(iStartEdge), StopEdge(UTL_VOID), Direction(UTL_VOID), Mode(iMode), Samples(iSamples),
	ExpectedFreq(iExpectedFreq), RefPins(UTL_VOID) {}
	
};

/// Task list for the UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT,
/// UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT, UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT, UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT structures
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_WAVEFORM_MEASURE_TASK
{
    UTL_TMU_READ_DELAY_MEASURE_TASK,         ///< Task for the ReadMeasureDelayAverage statement
    UTL_TMU_READ_DUTYCYCLE_MEASURE_TASK,     ///< Task for the ReadMeasureDutyCycleAverage statement
    UTL_TMU_READ_FALLTIME_MEASURE_TASK,      ///< Task for the ReadMeasureFallTimeAverage statement
    UTL_TMU_READ_PULSEWIDTH_MEASURE_TASK,    ///< Task for the ReadMeasurePulseWidthAverage statement
    UTL_TMU_READ_RISETIME_MEASURE_TASK,      ///< Task for the ReadMeasureRiseTimeAverage statement
    UTL_TMU_READ_WAVEFORM_MEASURE_TASK,      ///< Task for the ReadWaveformMeasure statement
    UTL_TMU_READ_REFERENCE_WAVEFORM_TASK,    ///< Task for the ReadReferenceWaveform statement

// @cond INTERNAL
    UTL_TMU_READ_WAVEFORM_MEASURE_NUM
// @endcond
};

/// A structure for passing to the TMU_PR_READ_AVERAGE_FOR_TYPE property.
struct UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT:  public UTL_GENERIC_STRUCT
{
    const UTL_TMU_WAVEFORM_MEASURE_TASK Task; ///< Task to execute
    const TMUComparatorS& StartComparator;    ///< Start comparator (Voh, Vol, Vmid)
    const TMUComparatorS& StopComparator;     ///< Stop comparator (Voh, Vol, Vmid)
    const TMUEdgeTypeS& StartEdge;            ///< Start comparator edge
    const TMUEdgeTypeS& StopEdge;             ///< Stop comparator edge
    const TMUDelayDirectionS& DelayDirection; ///< Direction for how calibration factors are applied depending upon whether the pins are input (sourced by the tester) or output (sourced by the DUT)
    FloatM1D& ResultsM1D;                     ///< Return Results

    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task,  const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, FloatM1D& iResultsM1D);
    UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task,  const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, const TMUDelayDirectionS& iDirection, FloatM1D& iResultsM1D);

    virtual ~UTL_TMU_READ_WAVEFORM_MEASURE_AVERAGE_STRUCT()
    { /* Intentionally left blank */ }
};

/// A structure for passing to the TMU_PR_READ_SAMPLES_FOR_TYPE property.
struct UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT:  public UTL_GENERIC_STRUCT
{
    const UTL_TMU_WAVEFORM_MEASURE_TASK Task; ///< Task to execute
    const TMUComparatorS& StartComparator;    ///< Start comparator (Voh, Vol, Vmid)
    const TMUComparatorS& StopComparator;     ///< Stop comparator (Voh, Vol, Vmid)
    const TMUEdgeTypeS& StartEdge;            ///< Start comparator edge
    const TMUEdgeTypeS& StopEdge;             ///< Stop comparator edge
    const TMUDelayDirectionS& DelayDirection; ///< Direction for how calibration factors are applied depending upon whether the pins are input (sourced by the tester) or output (sourced by the DUT)
    FloatM2D& ResultsM2D;                     ///< Return Results

    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, FloatM2D& iResultsM2D);
    UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, const TMUEdgeTypeS & iStartEdge, const TMUComparatorS & iStartComparator, const TMUEdgeTypeS & iStopEdge, const TMUComparatorS & iStopComparator, const TMUDelayDirectionS& iDirection, FloatM2D& iResultsM2D);

    virtual ~UTL_TMU_READ_WAVEFORM_MEASURE_SAMPLES_STRUCT()
    { /* Intentionally left blank */ }
};

/// A structure for passing to the TMU_PR_READ_MEASURE_WAVEFORM property.
struct UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT: public UTL_GENERIC_STRUCT
{
    const UTL_TMU_WAVEFORM_MEASURE_TASK Task; ///< Task to execute
    FloatS& DataSampleRate;                   ///< Return sampling rate of the measure waveform
    FloatM2D& Waveform;                       ///< Return per-pin time sampled waveform

    UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform);

    virtual ~UTL_TMU_READ_WAVEFORM_MEASURE_STRUCT()
    { /* Intentionally left blank */ }
};

/// A structure for passing to the TMU_PR_READ_REFERENCE_WAVEFORM property.
struct UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT: public UTL_GENERIC_STRUCT
{
    const UTL_TMU_WAVEFORM_MEASURE_TASK Task; ///< Task to execute
    FloatS& DataSampleRate;                   ///< Return sampling rate of the measure waveform
    FloatM2D& Waveform;                       ///< Return per-pin time sampled waveform

    UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT(UTL_TMU_WAVEFORM_MEASURE_TASK task, FloatS& iDataSampleRate, FloatM2D& iWaveform);

    virtual ~UTL_TMU_READ_REFERENCE_WAVEFORM_STRUCT()
    { /* Intentionally left blank */ }
};

/// Task list for the UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_SETUP_WAVEFORM_MEASURE_TASK
{
    UTL_TMU_SET_WAVEFORM_MEASURE_TASK,        ///< ask for the SetupWaveformMeasure statement

// @cond INTERNAL
    UTL_TMU_SETUP_WAVEFORM_MEASURE_NUM
// @endcond
};


/// A structure for passing to the TMU_PR_SETUP_WAVEFORM_MEASURE property.
struct UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT:  public UTL_GENERIC_STRUCT
{
    const UTL_TMU_SETUP_WAVEFORM_MEASURE_TASK Task;  ///< Task to execute
    const TMUMeasureModeS& Mode;                     ///< Measure mode (TMU_MEASURE_SE or _DIFF)
    const TMULevelStruct& RiseLevel;                 ///< Rise edge level setup
    const TMULevelStruct& FallLevel;                 ///< Fall edge level setup
    const FloatS &DUTWaveformPeriod;                 ///< DUT waveform to capture in seconds
    const FloatS &WaveformResolution;                ///< Waveform capture sample rate
    const TMUWaveformTypeS &WaveformType;            ///< Repetitive or Single-shot
    const UnsignedS &Samples;                        ///< Measurement to samples/average

    UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT(UTL_TMU_SETUP_WAVEFORM_MEASURE_TASK task, const TMUMeasureModeS& iMode, const TMULevelStruct& iRiseLevel, const TMULevelStruct& iFallLevel, const FloatS& iDUTWaveformPeriod, const FloatS& iWaveformResolution, const TMUWaveformTypeS& iWaveformType, const UnsignedS& iSamples) :
            Task(task), Mode(iMode), RiseLevel(iRiseLevel), FallLevel(iFallLevel), DUTWaveformPeriod(iDUTWaveformPeriod), WaveformResolution(iWaveformResolution), WaveformType(iWaveformType), Samples(iSamples)
    { /* Intentionally left blank */ }

    virtual ~UTL_TMU_SETUP_WAVEFORM_MEASURE_STRUCT()
    { /* Intentionally left blank */ }
};


/// A structure for passing to the TMU_PR_PATH_DELAY property.
struct UTL_TMU_PATH_DELAY_STRUCT : public UTL_GENERIC_STRUCT
{
    /** Constructor for GetPathDelay. */
    UTL_TMU_PATH_DELAY_STRUCT (const UTL::StringS& path, UTL::FloatM1D& rValue);

    /** Required Path parameter for GetPathDelay function. */
    const UTL::StringS& Path;
    /** Returned Value for GetPathDelay  function. */
    UTL::FloatM1D& RValue;
};

/// Task list for the UTL_TMU_MEASURE_COUNT_STRUCT structure
/** For backward compatability add new enums to the end of the list. */
enum UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK
{
    /// Task for the MeasureFrequencyByCount statement with asynchronous measurement
    UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK,
    /// Task for the MeasureFrequencyByCount statement with synchronous measurement
    UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK,
// @cond INTERNAL
    UTL_TMU_MEASURE_COUNT_NUM
// @endcond
};

static const unsigned int UTLBaseWrapper__InvalidID = 0xFFFFFFFF;

/// A structure for passing to the TMU_PR_MEASURE_COUNT_SETUP property.
struct UTL_TMU_MEASURE_COUNT_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK Task;
    /// Pattern burst to execute
    const unsigned int                      BurstId;
    /// Number of pulses to measure
    const UnsignedM1D&                      PulseCount;
    /// Expected frequency
    const FloatM1D&                         Expected;
    /// Trigger mode (immediate, on pattern)
    const TMUTriggerModeS&                  TriggerMode;
    /// Trigger location (when TriggerMode is TMU_TRIGGER_START)
    const int                               TriggerPatternId;
    const int                               TriggerLabelId;

    /// Constructor for UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK
    UTL_TMU_MEASURE_COUNT_STRUCT (UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK task, const unsigned int burstId, const UnsignedM1D& iPulseCount, const FloatM1D& iExpected, const TMUTriggerModeS& iTriggerMode) :
        Task(task), BurstId(burstId), PulseCount(iPulseCount), Expected(iExpected), TriggerMode(iTriggerMode), TriggerPatternId(-1), TriggerLabelId(-1) { /* Intentionally left blank */ }
    /// Constructor for UTL_TMU_SYNC_MEASURE_FREQUENCY_BY_COUNT_TASK  w/ trigger location
    UTL_TMU_MEASURE_COUNT_STRUCT (UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK task, const unsigned int burstId, const UnsignedM1D& iPulseCount, const FloatM1D& iExpected, const TMUTriggerModeS& iTriggerMode, const int iTriggerPatternId, const int iTriggerLabelId) :
        Task(task), BurstId(burstId), PulseCount(iPulseCount), Expected(iExpected), TriggerMode(iTriggerMode), TriggerPatternId(iTriggerPatternId), TriggerLabelId(iTriggerLabelId) { /* Intentionally left blank */ }
    /// Constructor for UTL_TMU_ASYNC_MEASURE_FREQUENCY_BY_COUNT_TASK
    UTL_TMU_MEASURE_COUNT_STRUCT (UTL_TMU_MEASURE_FREQUENCY_BY_COUNT_TASK task, const UnsignedM1D & iPulseCount, const FloatM1D & iExpected) :
        Task(task), BurstId(UTLBaseWrapper__InvalidID), PulseCount(iPulseCount), Expected(iExpected), TriggerMode(UTL_VOID), TriggerPatternId(-1), TriggerLabelId(-1) { /* Intentionally left blank */ }
};

/// GDT class for use in TMU drivers 
////////////////////////////////////////////////////////////////////////
//
//		GDT Classes
//
// Define the GDT classes here to be used up by the physical drivers
//
//
////////////////////////////////////////////////////////////////////////

class UTL_TMU_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
public:

    /// Constructor
	UTL_TMU_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT( TMU_GDT_NAME, hw_type )
	{ 
		//	printf( "\n *****     Created UTL_TMU_GDT_INSTRUMENT : name %s : hwType %d\n", TMU_NAME, hw_type );
	}

    /// Destructor
	~UTL_TMU_GDT_Instrument()
	{ }

// @cond INTERNAL
	int	 OnLoad( void )
	{
		return 0;
	}
	int	 OnUnload( void )
	{
		return 0;
	}
// @endcond

    /// Initializes the GDT properties;
	int		Initialize		  ( void );
    /// Updates the GDT properties from the hardware.
	void	GetProperties	  ( const PinML& pins );
    /// Checks for interrelated GDT properties upon user interaction.
	void	CheckProperties	  ( const PinM&  pin );
    /// Updates the hardware from the GDT properties.
	void	ApplyProperties	  ( const PinM&  pin );
    /// Executes a GDT operation.
	void	DoOperation		  ( const PinML& pins, int operation );

// @cond INTERNAL
	void	GetAssociatedPins ( const PinM&, PinM&, PinM&, PinM&);
        bool    FindIndexOfPin(const PinM& pin, const PinML& TestPins, const PinML& RefPins, const PinML& TrigPins, SITE& site, int& pinIdx);
	virtual	void 	InitializeSpecific( void );
// @endcond

    /// Loads the enumerations and the panel XMLs. 
    /** Must be implemented in derived classes. */

};


////////////////////////////////////////////////////////////////////////
//
//  This TMU GDT class is for the TMUs that are shared by several pins 
//  or pin types.  Currently this is the fxtmu/fxtmp
//
////////////////////////////////////////////////////////////////////////


class UTL_SYS_TMU_GDT_Instrument : public UTL_GDT_INSTRUMENT
{
private:

        int  first_fxtmp_rsrc;

public:

	UTL_SYS_TMU_GDT_Instrument( int hw_type ) : UTL_GDT_INSTRUMENT( TMU_GDT_NAME, hw_type )
	{ 
        //printf( "\n *****     Created UTL_SYS_TMU_GDT_INSTRUMENT : name %s : hwType %d\n", TMU_NAME, hw_type );
	}

	~UTL_SYS_TMU_GDT_Instrument()
	{ }

	int	 OnLoad( void )
	{
		return 0;
	}
	int	 OnUnload( void )
	{
		return 0;
	}

	int		Initialize		  ( void );
	void	GetProperties	  ( const PinML& pins );
	void	CheckProperties	  ( const PinM&  pin );
	void	ApplyProperties	  ( const PinM&  pin );
	void	DoOperation		  ( const PinML& pins, int operation );
	void	GetAssociatedPins ( const PinM&, PinM&, PinM&, PinM&);
        int     Get_Fxtmp_Rsrc () { return (first_fxtmp_rsrc);}
        void    Set_Fxtmp_Rsrc (int rsrc) { first_fxtmp_rsrc = rsrc; }
        bool    FindIndexOfPin(const PinM& pin, const PinML& TestPins, const PinML& RefPins, const PinML& TrigPins, SITE& site, int& pinIdx);
        bool    is_fxtmp_pin (int res);
        bool    is_fxtmp_pin (const PinML& pins);
        StringS resource_to_fx_chan_name(int res);
#ifdef TMU_GDT_DEBUG
        void    dump_pin_info(const PinML& pins);
#endif
	virtual	void 	InitializeSpecific( void );
};

/// TMU GDT property IDs.
/** For backwards compatability add new enums to the end of the list. */
enum TMU_GDT_PR
{
	TMU_GDT_PR_RESULTS,  

	//Measurement options
	TMU_GDT_PR_MEASURE_TYPE, 
	TMU_GDT_PR_MEASURE_MODE, 
	TMU_GDT_PR_EXPECTED_FREQ,
	TMU_GDT_PR_MEASURING_PULSE_COUNT,
	TMU_GDT_PR_SAMPLES, 
	TMU_GDT_PR_MUX_MODE, 
	TMU_GDT_PR_PRESCALER,
	TMU_GDT_PR_DIGITIZE_MODE,

	//trigger options
	TMU_GDT_PR_TRIGGER_TYPE, 
	TMU_GDT_PR_EVENT_SKIP,
	TMU_GDT_PR_TIME_DELAY,
	TMU_GDT_PR_SYNC_REF,

	//freq counter
	TMU_GDT_PR_PULSE_COUNT,
	TMU_GDT_PR_RESOLUTION,
	TMU_GDT_PR_GATE_TIME,
	TMU_GDT_PR_TRIGGER_MODE,

	//Start path
	TMU_GDT_PR_START_EDGE,
	TMU_GDT_PR_START_DIGITAL_SEL,
	TMU_GDT_PR_START_DIGITAL_COMPARATOR, 
	TMU_GDT_PR_START_DIGITAL_PIN,
	TMU_GDT_PR_START_DIRECT_SEL,
	TMU_GDT_PR_START_DIRECT_COMPARATOR,
	TMU_GDT_PR_START_THRESHOLD,
	TMU_GDT_PR_START_HYSTERESIS,
	TMU_GDT_PR_START_FILTER_TYPE,
	TMU_GDT_PR_START_FILTER_FREQUENCY,
	TMU_GDT_PR_START_RANGE_MAX,
	TMU_GDT_PR_START_RANGE_MIN,
	TMU_GDT_PR_START_CONNECT_PATH,
	TMU_GDT_PR_START_DIRECT_PIN,

	//Stop path
	TMU_GDT_PR_STOP_EDGE,
	TMU_GDT_PR_STOP_DIGITAL_SEL,
	TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, 
	TMU_GDT_PR_STOP_DIGITAL_PIN,
	TMU_GDT_PR_STOP_DIRECT_SEL,
	TMU_GDT_PR_STOP_DIRECT_COMPARATOR,
	TMU_GDT_PR_STOP_THRESHOLD,
	TMU_GDT_PR_STOP_HYSTERESIS,
	TMU_GDT_PR_STOP_FILTER_TYPE,
	TMU_GDT_PR_STOP_FILTER_FREQUENCY,
	TMU_GDT_PR_STOP_RANGE_MAX,
	TMU_GDT_PR_STOP_RANGE_MIN,
	TMU_GDT_PR_STOP_CONNECT_PATH,
	TMU_GDT_PR_STOP_DIRECT_PIN,

	//Trig path
	TMU_GDT_PR_TRIGGER_EDGE,
	TMU_GDT_PR_TRIGGER_DIGITAL_SEL,
	TMU_GDT_PR_TRIGGER_DIGITAL_PIN,
	TMU_GDT_PR_TRIGGER_DIRECT_SEL,
	TMU_GDT_PR_TRIGGER_THRESHOLD,
	TMU_GDT_PR_TRIGGER_HYSTERESIS,
	TMU_GDT_PR_TRIGGER_FILTER_TYPE,
	TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY,
	TMU_GDT_PR_TRIGGER_RANGE_MAX,
	TMU_GDT_PR_TRIGGER_RANGE_MIN,
	TMU_GDT_PR_TRIGGER_CONNECT_PATH,
	TMU_GDT_PR_TRIGGER_DIRECT_PIN,
	TMU_GDT_PR_TRIGGER_SYNC_REF,

	//gdt measurement property for sim value
	TMU_GDT_PR_MEASURE_SIMULATED_VALUE,

	//gdt timeout properties
	TMU_GDT_PR_TIMEOUT,
	TMU_GDT_PR_TIMEOUT_LAMP,

        //gdt comparator levels
        TMU_GDT_PR_START_COMPARATOR_THRESHOLD, 
        TMU_GDT_PR_STOP_COMPARATOR_THRESHOLD, 

	//	how many GDT properties are there
	TMU_GDT_PR_NUMBER	

};

/// TMU GDT operation IDs.
/** For backwards compatability add new enums to the end of the list. */
enum TMU_GDT_OP
{
	//	general GDT operations
	TMU_GDT_OP_INITIALIZE,

	//	measure GDT operations
	TMU_GDT_OP_MEASURE_START,
	TMU_GDT_OP_MEASURE_READ,

	//	how many GDT operations are there
	//
	TMU_GDT_OP_NUMBER

};

/// TMU GDT pannels.
enum TMU_GDT_PANEL
{
    /// Main TMU GDT panel
	TMU_GDT_PANEL_MAIN,
    /// Secondary TMU GDT panel
	TMU_GDT_PANEL_SECONDARY
};

/// TMU GDT graphic tags.
enum TMU_GDT_GRAPHIC_TAG
{
	TMU_GDT_TAG_TEXT1,
	TMU_GDT_TAG_BOX1,
	TMU_GDT_TAG_LINE1
};

/// Task list for the UTL_VI_CONNECT_STRUCT structure
enum UTL_TMU_SURETEST_SUPPORT_TASK
{
    UTL_TMU_SURETEST_CONNECT_DISCONNECTD_PINS_TASK,
    UTL_TMU_SURETEST_RESTORE_DISCONNECTED_STATE_TASK,
    UTL_TMU_SURETEST_NUM 
// @endcond
};


/// A structure for passing to the UTL_TMU_SURETEST_SUPPORT_NO_PARAMS_STRUCT property.
struct UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT: public UTL_GENERIC_STRUCT
{
    /// Task to execute
    const UTL_TMU_SURETEST_SUPPORT_TASK Task;

    /// Constructor for the tasks that don't need params
    UTL_TMU_SURETEST_SUPPORT_TASK_ONLY_STRUCT (const UTL_TMU_SURETEST_SUPPORT_TASK Task):
        Task (Task){}
};

}//namespace
