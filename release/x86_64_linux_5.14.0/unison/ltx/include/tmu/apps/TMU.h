//------------------------------------------------------------------------------------------------------------------------------------
// TMU.h		TMU APPS DRIVER
//------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic Time Measurement Unit (TMU) instrument driver defines the APIs for all of the TMU physical instrument drivers.
// The strategy is to have the generic driver provide the superset of all TMU functions, and have the physical
// drivers ignore APIs that they cannot support.
// This module implements a set of TMU properties that represent atomic parameters to a TMU instrument,
// and a set of APIs that breakdown a users function into property values.  The physical driver then builds
// hardware manipulation APIs from the properties.
// This scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
//
// IMPLEMENTATION:
// Data classes:
// TMU_PR is the set of TMU properties.
// TMU parameter enums which work with the generic APIs.
// UTL_TMU class contains the API for Unison users.
//
// KRL 01-Aug-09  Added xseries and diamond support
// PMM 31-Mar-08
//------------------------------------------------------------------------------------------------------------------------------------

#ifndef		TMU_APPS_DRVR_H
#define		TMU_APPS_DRVR_H

#include "UnisonEnums.h"
#include "UnisonDriversCommon.h"
#include "UnisonGlobals.h"
#include "UnisonVars.h"
#include "UnisonObjectsCommon.h"
#include "UnisonStructs.h"
#include "UnisonObjects.h"
#include "UnisonApplicationDrivers.h"
#include "UnisonBIFs.h"
#include "MethodInterface.h"
#include "typeinfo"

namespace UTL
{



    enum TMU_CONNECT_PATH
    {
        TMU_DIRECT_TO_DUT,    // direct path connected
        TMU_BUFFERED_TO_DUT,  // buffered path connected
        TMU_DIGITAL_TO_DUT,   // digital path connected
        TMU_DISCONNECTED      // used for get statement only
    };

    enum TMU_FILTER_TYPE
    {
        TMU_FILTER_BYPASS,         // no filter selection (direct path)
        TMU_FILTER_LOW_PASS,       // low-pass filter selection based on the filter frequency
        TMU_FILTER_NOISE_REJECT    // noice rejection filter selection based on the filter frequency
    };

    enum TMU_CMP_STATE
    {
		TMU_CMP_STATE_LOW,  // the input signal is below both the Voh/Vol or Ioh/Iol levels, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
		TMU_CMP_STATE_HIGH, // the input signal is above both the Voh/Vol or Ioh/Iol levels, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
		TMU_CMP_STATE_FLOAT // the input signal is above the Vol or Iol level and below the Voh or Ioh level, depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
    };

    enum TMU_CMP_TYPE
    {
		TMU_CMP_VOLTAGE,
		TMU_CMP_CURRENT
    };

    enum TMU_MEASURE_MODE    {
        TMU_MEASURE_VOLTAGE,
        TMU_MEASURE_CURRENT,
        TMU_MEASURE_SE,                 // Single ended measurement mode
        TMU_MEASURE_DIFF                // Differential measurement mode
    };

    enum TMU_WAVEFORM_TYPE
    {
        TMU_WAVEFORM_REPETITIVE,        // Repetitive waveform
        TMU_WAVEFORM_SINGLE_SHOT        // Non-repetitive waveform
    };

    enum TMU_TRIGGER_TYPE
    {
		TMU_TRIGGER_IMMEDIATE,
		TMU_TRIGGER_ON_PIN,     // The trigger is connected to an instrument pin
		TMU_TRIGGER_ON_SYNCREF  // The trigger is connected to a Sync Reference
    };

    enum TMU_COMPARATOR
    {
        TMU_CMP_HIGH,                   // Use high voltage comparator (VOH) or high current comparator (IOH), depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
        TMU_CMP_LOW,                    // Use low voltage comparator (VOL) or low current comparator (IOL), depending on whether the comparison type is #TMU_CMP_VOLTAGE or #TMU_CMP_CURRENT
        TMU_CMP_MID,                    // Use mid voltage comparator (VMID)
        TMU_CMP_REF_PIN,                // Use reference pin comparator for propagation delay
        TMU_CMP_REF_PIN_MASK            // Do not use reference pin comparator for propagation delay, use capture start
    };

    enum TMU_EDGE_TYPE
    {
        TMU_RISING_EDGE,
        TMU_FALLING_EDGE
    };

    enum TMU_MEASURE_TYPE    {
        TMU_MEASURE_FREQUENCY,         // Measure frequency of the signal
        TMU_MEASURE_DUTY_CYCLE,        // Measure duty-cycle of the signal
        TMU_MEASURE_PERIOD,            // Measure period of the signal
        TMU_MEASURE_DELAY,             // Measure propagation delay of the signal
        TMU_MEASURE_RISE_TIME,         // Measure rise-time of the signal
        TMU_MEASURE_FALL_TIME,         // Measure fall-time of the signal
        TMU_MEASURE_DIGITIZED,         // Measure digitized event timing of the signal
        TMU_MEASURE_PULSE_WIDTH,       // Measure pulse-width of the signal
        TMU_MEASURE_FREQUENCY_COUNTER  // Measure the signal frequency using counter
    };

    enum TMU_DELAY_DIRECTION    {
        TMU_DELAY_INPUT_TO_INPUT,      // Delay measurement direction is between DUT Input to DUT Input
        TMU_DELAY_INPUT_TO_OUTPUT,     // Delay measurement direction is between DUT Input to DUT Output
        TMU_DELAY_OUTPUT_TO_INPUT,     // Delay measurement direction is between DUT Output to DUT Input
        TMU_DELAY_OUTPUT_TO_OUTPUT,    // Delay measurement direction is between DUT Output to DUT Output
        TMU_DELAY_REF_TO_INPUT,        // Delay measurement direction is from REFERENCE Input to DUT Input
        TMU_DELAY_REF_TO_OUTPUT        // Delay measurement direction is from REFERENCE Input to DUT Output
    };

    enum TMU_DIGITIZE_MODE
    {
        TMU_DIGITIZE_ABSOLUTE,   // measurements returned reflect the total elapsed time since the first event.
        TMU_DIGITIZE_RELATIVE    // measurements returned reflect the elapsed time since the previous event.
    };

    enum TMU_MUX_MODE
    {
        TMU_NON_MUXED,
        TMU_DUAL_MUXED
    };

    enum TMU_TRIGGER_MODE
    {
        TMU_TRIGGER_NOW,            // Trigger immediately.
        TMU_TRIGGER_START           // Start upon trigger.
    };

    enum TMU_STATUS
    {
        TMU_STATUS_IDLE,        // TMU is not measuring and there is no error condition
        TMU_STATUS_BUSY,        // TMU is either armed or making a measurement
        TMU_STATUS_MEASURING,   // TMU trigger has occurred and a measurement is being made
        TMU_STATUS_OVERFLOW     // set if the last measurement had an overflow
    };

    struct TMUStatStruct    {
        FloatM1D    Max;         // Maximum value in sample set
        FloatM1D    Min;         // Minimum value in sample set
        FloatM1D    StandDev;    // Standard deviation of all values in sample set
        UnsignedM1D EventCount;  // Count of samples in sample set

        TMUStatStruct& operator=(const TMUStatStruct& other)
        {
            Max = other.Max;
            Min = other.Min;
            StandDev = other.StandDev;
            EventCount = other.EventCount;
            return *this;
        }

        TMUStatStruct () {}

        TMUStatStruct (const TMUStatStruct& other)
        {(*this) = other;}

        void Resize (unsigned pin_count)
        {
            if (pin_count > (unsigned) Max.GetSize())
            {
                Max.Resize        (pin_count, SV_CONTENT_LOSE);
                Min.Resize        (pin_count, SV_CONTENT_LOSE);
                StandDev.Resize   (pin_count, SV_CONTENT_LOSE);
                EventCount.Resize (pin_count, SV_CONTENT_LOSE);
            }
        }
    };

    struct TMULevelStruct    {
        FloatM1D    Voh;         // Voltage Output High
        FloatM1D    Vmid;        // Voltage Output Mid
        FloatM1D    Vol;         // Voltage Output Low

        // Default constructor
        TMULevelStruct();
        // Constructor for creating common level setup values
        TMULevelStruct(const UnsignedS& NumPins, const FloatM& voh, const FloatM& vmid, const FloatM& vol);
        // Constructor for creating per-pin level setup values
        TMULevelStruct(const FloatM1D& voh, const FloatM1D& vmid, const FloatM1D& vol);
    };

    enum TMU_CONSTR    {
        TMU_CONSTR_VOH,
        TMU_CONSTR_VOL,
        TMU_CONSTR_VOH_HYST,
        TMU_CONSTR_VOL_HYST,
        TMU_CONSTR_VTRIG,
        TMU_CONSTR_VTRIG_HYST,
        TMU_CONSTR_IOH,
        TMU_CONSTR_IOL,
        TMU_CONSTR_IOH_HYST,
        TMU_CONSTR_IOL_HYST,
        TMU_CONSTR_RANGE_VMAX,
        TMU_CONSTR_RANGE_VMIN,
        TMU_CONSTR_RANGE_IMAX,
        TMU_CONSTR_RANGE_IMIN,
        TMU_CONSTR_FILTER_FREQUENCY,
        TMU_CONSTR_MEASURE_SAMPLES,
        TMU_CONSTR_PRESCALER_DIVIDER,
        TMU_CONSTR_VMID,                          // Mid voltage constraint (FloatS1D)
        TMU_CONSTR_MEASURE_WAVEFORM_COUNT,        // Measure waveform count constraint (UnsignedS1D)
        // @cond INTERNAL
        TMU_CONSTR_NUM_TMU_PROPS
        // @endcond
    };

    typedef EnumS<TMU_CONNECT_PATH>       TMUConnectPathS;
    typedef EnumM<TMU_CONNECT_PATH>       TMUConnectPathM;
    typedef EnumM1D<TMU_CONNECT_PATH>     TMUConnectPathM1D;

    typedef EnumS<TMU_FILTER_TYPE>        TMUFilterTypeS;
    typedef EnumM<TMU_FILTER_TYPE>        TMUFilterTypeM;
    typedef EnumM1D<TMU_FILTER_TYPE>      TMUFilterTypeM1D;

    typedef EnumS<TMU_CMP_STATE>          TMUCMPStateS;
    typedef EnumM<TMU_CMP_STATE>          TMUCMPStateM;
    typedef EnumM1D<TMU_CMP_STATE>        TMUCMPStateM1D;

    typedef EnumS<TMU_EDGE_TYPE>          TMUEdgeTypeS;
    typedef EnumM<TMU_EDGE_TYPE>          TMUEdgeTypeM;
    typedef EnumM1D<TMU_EDGE_TYPE>        TMUEdgeTypeM1D;

    typedef EnumS<TMU_CMP_TYPE>           TMUCMPTypeS;
    typedef EnumM<TMU_CMP_TYPE>           TMUCMPTypeM;
    typedef EnumM1D<TMU_CMP_TYPE>         TMUCMPTypeM1D;

    typedef EnumS<TMU_MEASURE_MODE>       TMUMeasureModeS;
    typedef EnumM<TMU_MEASURE_MODE>       TMUMeasureModeM;
    typedef EnumM1D<TMU_MEASURE_MODE>     TMUMeasureModeM1D;

    typedef EnumS<TMU_WAVEFORM_TYPE>      TMUWaveformTypeS;
    typedef EnumM<TMU_WAVEFORM_TYPE>      TMUWaveformTypeM;
    typedef EnumM1D<TMU_WAVEFORM_TYPE>    TMUWaveformTypeM1D;

    typedef EnumS<TMU_TRIGGER_TYPE>       TMUTriggerTypeS;
    typedef EnumM<TMU_TRIGGER_TYPE>       TMUTriggerTypeM;
    typedef EnumM1D<TMU_TRIGGER_TYPE>     TMUTriggerTypeM1D;

    typedef EnumS<TMU_COMPARATOR>         TMUComparatorS;
    typedef EnumM<TMU_COMPARATOR>         TMUComparatorM;
    typedef EnumM1D<TMU_COMPARATOR>       TMUComparatorM1D;

    typedef EnumS<TMU_MEASURE_TYPE>       TMUMeasureTypeS;
    typedef EnumM<TMU_MEASURE_TYPE>       TMUMeasureTypeM;
    typedef EnumM1D<TMU_MEASURE_TYPE>     TMUMeasureTypeM1D;

    typedef EnumS<TMU_DELAY_DIRECTION>    TMUDelayDirectionS;
    typedef EnumM<TMU_DELAY_DIRECTION>    TMUDelayDirectionM;
    typedef EnumM1D<TMU_DELAY_DIRECTION>  TMUDelayDirectionM1D;

    typedef EnumS<TMU_DIGITIZE_MODE>      TMUDigitizeModeS;
    typedef EnumM<TMU_DIGITIZE_MODE>      TMUDigitizeModeM;
    typedef EnumM1D<TMU_DIGITIZE_MODE>    TMUDigitizeModeM1D;

    typedef EnumS<TMU_MUX_MODE>           TMUMuxModeS;
    typedef EnumM<TMU_MUX_MODE>           TMUMuxModeM;
    typedef EnumM1D<TMU_MUX_MODE>         TMUMuxModeM1D;

    typedef EnumS<TMU_TRIGGER_MODE>       TMUTriggerModeS;
    typedef EnumM<TMU_TRIGGER_MODE>       TMUTriggerModeM;
    typedef EnumM1D<TMU_TRIGGER_MODE>     TMUTriggerModeM1D;

    typedef EnumS<TMU_STATUS>             TMUStatusS;
    typedef EnumM<TMU_STATUS>             TMUStatusM;
    typedef EnumM1D<TMU_STATUS>           TMUStatusM1D;


class UTL_TMU
{
public:
//	UTL_TMU( void );
//	~UTL_TMU();



    // 1. CONNECT

    static  void    Connect         (const PinM&  pin,   const TMUConnectPathS&  path);
    static  void    Connect         (const PinML& pins,  const TMUConnectPathS&  path);

    static  void    Disconnect      (const PinML& pins, bool instrToMatrix );
    static  void    Disconnect      (const PinM&  pin, bool instrToMatrix );
    static  void    Disconnect      (const PinML& pins);
    static  void    Disconnect      (const PinM&  pin );


    static TMUConnectPathM    GetConnectPath(const PinM&   pin);
    static TMUConnectPathM1D  GetConnectPath(const PinML&  pins);


    static  void    SetRange        (const PinML& pins, const FloatM& Max,   const FloatM& Min,   const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    static  void    SetRange        (const PinML& pins,const  FloatM1D& Max, const FloatM1D& Min, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);


    static FloatM    GetRangeMax(const PinM&   pin, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    static FloatM1D  GetRangeMax(const PinML&  pins, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);

    static FloatM    GetRangeMin(const PinM&   pin, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);
    static FloatM1D  GetRangeMin(const PinML&  pins, const TMUMeasureModeS& Mode = TMU_MEASURE_VOLTAGE);


    static  void    SetFilter        (const PinML& pins, const TMUFilterTypeS& Type, const FloatM&   Frequency);
    static  void    SetFilter        (const PinML& pins, const TMUFilterTypeS& Type, const FloatM1D& Frequency);


    static TMUFilterTypeM    	GetFilterType     (const PinM&   pin);
    static TMUFilterTypeM1D  	GetFilterType     (const PinML&  pins);

    static FloatM    		GetFilterFrequency(const PinM&   pin);
    static FloatM1D  		GetFilterFrequency(const PinML&  pins);


    static FloatM   GetPathDelay (const PinM&   pin, const StringS& path);
    static FloatM1D GetPathDelay (const PinML& pins, const StringS& path);


    // 2. LEVELS

     static  void    SetVoh        (const PinML& pins,  const FloatM&   Voh);
     static  void    SetVoh        (const PinML& pins,  const FloatM1D& Voh);
     static  void    SetVoh        (const PinML& pins,  const FloatM&   Voh, const FloatM&   VohHyst);
     static  void    SetVoh        (const PinML& pins,  const FloatM1D& Voh, const FloatM1D& VohHyst);


     static  void    SetVol        (const PinML& pins,  const FloatM&   Vol);
     static  void    SetVol        (const PinML& pins,  const FloatM1D& Vol);
     static  void    SetVol        (const PinML& pins,  const FloatM&   Vol, const FloatM&   VolHyst);
     static  void    SetVol        (const PinML& pins,  const FloatM1D& Vol, const FloatM1D& VolHyst);


     static  void    SetVohVol     (const PinML& pins,  const FloatM&   Voh, const FloatM&    Vol);
     static  void    SetVohVol     (const PinML& pins,  const FloatM1D& Voh, const FloatM1D&  Vol);


     static  void    SetVtrig      (const PinML& pins, const FloatM&   Vtrig);
     static  void    SetVtrig      (const PinML& pins, const FloatM1D& Vtrig);
     static  void    SetVtrig      (const PinML& pins, const FloatM&   Vtrig, const FloatM&   VtrigHyst);
     static  void    SetVtrig      (const PinML& pins, const FloatM1D& Vtrig, const FloatM1D& VtrigHyst);


     static  void    SetIoh        (const PinML& pins, const FloatM&   Ioh);
     static  void    SetIoh        (const PinML& pins, const FloatM1D& Ioh);


     static  void    SetIol        (const PinML& pins, const FloatM&   Iol);
     static  void    SetIol        (const PinML& pins, const FloatM1D& Iol);


     static  void    SetIohIol     (const PinML& pins, const FloatM&   Ioh, const FloatM&   Iol);
     static  void    SetIohIol     (const PinML& pins, const FloatM1D& Ioh, const FloatM1D& Iol);

	 /*
     static  void    SetIohIol     (const PinM&  pin,  const FloatM&   Ioh, const FloatM&   IohHyst, const FloatM&    Iol, const FloatM&    IolHyst);
     static  void    SetIohIol     (const PinML& pins, const FloatM&   Ioh, const FloatM&   IohHyst, const FloatM&    Iol, const FloatM&    IolHyst);
     static  void    SetIohIol     (const PinML& pins, const FloatM1D& Ioh, const FloatM1D& IohHyst, const FloatM1D&  Iol, const FloatM1D&  IolHyst);
    */


    static FloatM    GetVoh(const PinM&   pin);
    static FloatM1D  GetVoh(const PinML&  pins);

    static FloatM    GetVohHysteresis(const PinM&   pin);
    static FloatM1D  GetVohHysteresis(const PinML&  pins);


    static FloatM    GetVol(const PinM&   pin);
    static FloatM1D  GetVol(const PinML&  pins);

    static FloatM    GetVolHysteresis(const PinM&   pin);
    static FloatM1D  GetVolHysteresis(const PinML&  pins);


    static FloatM    GetVtrig(const PinM&   pin);
    static FloatM1D  GetVtrig(const PinML&  pins);

    static FloatM    GetVtrigHysteresis(const PinM&   pin);
    static FloatM1D  GetVtrigHysteresis(const PinML&  pins);


    static FloatM    GetIoh(const PinM&   pin);
    static FloatM1D  GetIoh(const PinML&  pins);

    static FloatM    GetIol(const PinM&   pin);
    static FloatM1D  GetIol(const PinML&  pins);
	/*
    static FloatM    GetIolHysteresis(const PinM&   pin);
    static FloatM1D  GetIolHysteresis(const PinML&  pins);
	*/


    static  void  ReadCompareState (const PinM&  pin,  const TMUCMPTypeS& Type, TMUCMPStateM& Results,   const TMUCMPStateM&   SimulatedValue);
    static  void  ReadCompareState (const PinML& pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Results, const TMUCMPStateM&   SimulatedValue);
    static  void  ReadCompareState (const PinML& pins, const TMUCMPTypeS& Type, TMUCMPStateM1D& Results, const TMUCMPStateM1D& SimulatedValue);


    static  void  TestCompareState      (const PinM&  pin,  const TMUCMPStateS& State,  const TMUCMPTypeS& Type, TMResultM& Result);
    static  void  TestCompareState      (const PinML& pins, const TMUCMPStateS& State,  const TMUCMPTypeS& Type, TMResultM& Result);



    // 3. TRIGGER MANAGEMENT

    static  void    SetTrigger    (const PinML&  Pins, const PinML& TriggerPins, const TMUTriggerTypeS& TriggerType);
    static  void    SetTrigger    (const PinML&  Pins, const PinML& TriggerPins, const TMUTriggerTypeS& TriggerType, const TMUEdgeTypeS& Edge);
    static  void    SetTrigger    (const PinML&  Pins, const TMUTriggerTypeS& TriggerType, const StringS& SyncRef);


    static  TMUTriggerTypeM     GetTriggerType    (const PinM&  pin );
    static  TMUTriggerTypeM1D   GetTriggerType    (const PinML& pins);

    static  TMUEdgeTypeM        GetTriggerEdge    (const PinM&  pin );
    static  TMUEdgeTypeM1D      GetTriggerEdge    (const PinML& pins);

    static  StringS             GetTriggerSyncRef (const PinM&  pin );
    static  StringS1D           GetTriggerSyncRef (const PinML& pins );


    static  void    SetTriggerTimeDelay (const PinML& pins, const FloatM&   TimeDelay);
    static  void    SetTriggerTimeDelay (const PinML& pins, const FloatM1D& TimeDelay);


    static  void    SetTriggerEventDelay (const PinML& pins, const UnsignedM&   EventDelay);
    static  void    SetTriggerEventDelay (const PinML& pins, const UnsignedM1D& EventDelay);


    static  FloatM   GetTriggerTimeDelay   (const PinM& pin);
    static  FloatM1D GetTriggerTimeDelay   (const PinML& pins);


    static  UnsignedM   GetTriggerEventDelay   (const PinM& pin);
    static  UnsignedM1D GetTriggerEventDelay   (const PinML& pins);


    // 4. MEASURE SETUP

    static  void    SetInvalidMeasureValue (const PinML& pins, const FloatM&  Value);
    static  void    SetInvalidMeasureValue (const PinML& pins, const FloatM1D& Value);


    static  void    SetMeasureMode (const PinML& pins, const TMUMeasureModeS&  Mode = TMU_MEASURE_VOLTAGE);


    static  FloatM            GetInvalidMeasureValue (const PinM&  pin );
    static  FloatM1D          GetInvalidMeasureValue (const PinML& pins);

    static  UnsignedM         GetMeasureSamples      (const PinM&  pin );
    static  UnsignedM1D       GetMeasureSamples      (const PinML& pins);

    static  TMUMeasureModeM   GetMeasureMode         (const PinM&  pin );
    static  TMUMeasureModeM1D GetMeasureMode         (const PinML& pins);


    static  void    SetRiseTimeMeasure      (const PinML& pins);
    static  void    SetRiseTimeMeasure      (const PinML& pins, const UnsignedM&   Samples);
    static  void    SetRiseTimeMeasure      (const PinML& pins, const UnsignedM1D& Samples);


    static  void    SetFallTimeMeasure      (const PinML& pins);
    static  void    SetFallTimeMeasure      (const PinML& pins, const UnsignedM&  Samples);
    static  void    SetFallTimeMeasure      (const PinML& pins, const UnsignedM1D& Samples);


    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator);											
    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator, const UnsignedM&   Samples);												    										
    static  void    SetPulseWidthMeasure    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,
     					      						    const TMUComparatorS&  StopComparator, const UnsignedM1D&   Samples);


    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator);							
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
                                       const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction);

    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const UnsignedM&  Samples);								 						
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const UnsignedM1D& Samples);
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&  Samples); 								
    static  void    SetDelayMeasure         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator,
     					                         const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples);


    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency);
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency);
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    static  void    SetFrequencyMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);
   					      					

    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency);
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency);
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    static  void    SetPeriodMeasure        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);


    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency);
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency);
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge);
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
    static  void    SetDutyCycleMeasure     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage);


    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUDigitizeModeS&  Mode);
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUDigitizeModeS&  Mode);
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUDigitizeModeS&  Mode);
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUDigitizeModeS&  Mode);
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);
    static  void    SetDigitizeMeasure      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);


    static void SetupWaveformMeasure (const PinML& Pins, const TMUMeasureModeS& Mode, const TMULevelStruct& RiseLevel, const TMULevelStruct& FallLevel, const FloatS& DUTWaveformPeriod, const FloatS& WaveformResolution, const TMUWaveformTypeS& WaveformType, const UnsignedS& Samples = UnsignedS(1));



 // 4a. MEASURE Statements


    static  void    MeasureRiseTime      (const PinM&  pin , FloatM&   Results,  const FloatM&   SimulatedValue );
    static  void    MeasureRiseTime      (const PinML& pins, FloatM1D& Results,  const FloatM&   SimulatedValue );
    static  void    MeasureRiseTime      (const PinML& pins, FloatM1D& Results,  const FloatM1D& SimulatedValue );

    static  void    MeasureRiseTime      (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D& Results,  const FloatM&   SimulatedValue );
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM&   Samples,  FloatM2D& Results,  const FloatM&   SimulatedValue );
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results,  const FloatM&   SimulatedValue );
    static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results,  const FloatM2D& SimulatedValue );
  //   static  void    MeasureRiseTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM1D& Results,  const FloatM1D& SimulatedValue );    //not supported


	static  void    MeasureFallTime      (const PinM&  pin , FloatM&   Results, const FloatM&   SimulatedValue );
    static  void    MeasureFallTime      (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValue );
    static  void    MeasureFallTime      (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValue );

    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM2D& SimulatedValue );

	static  void    MeasureFallTime      (const PinM&  pin , const UnsignedM&   Samples,  FloatM1D& Results, const FloatM&   SimulatedValue );
    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM&   Samples,  FloatM2D& Results, const FloatM&   SimulatedValue );
    static  void    MeasureFallTime      (const PinML& pins, const UnsignedM1D& Samples,  FloatM2D& Results, const FloatM&   SimulatedValue );


    static  void    MeasurePulseWidth    (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  FloatM& Results,   const FloatM&   SimulatedValue);					
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  FloatM1D& Results, const FloatM&   SimulatedValue);					
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  FloatM1D& Results, const FloatM1D&   SimulatedValue);	

    static  void    MeasurePulseWidth    (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM1D& Results,   const FloatM&   SimulatedValue);					
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM2D& Results, const FloatM&   SimulatedValue);
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM&   Samples, FloatM2D& Results, const FloatM2D&   SimulatedValue);
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator,const TMUComparatorS&  StopComparator,
     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM&   SimulatedValue);					   					   			   					   											    										
//    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
//     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM1D& SimulatedValue);
    static  void    MeasurePulseWidth    (const PinML& pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, const TMUComparatorS&  StopComparator,
     					  const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);					  	
											

	static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM&   Results, const FloatM& SimulatedValue);
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM& SimulatedValue);						
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);									 						

	static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM1D&   Results, const FloatM& SimulatedValue);
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM2D& Results, const FloatM& SimulatedValue);		
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM& SimulatedValue);						
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM&    Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);									 						
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const UnsignedM1D&  Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);
					
    static  void    MeasureDelay         (const PinM&  pin ,  const PinM&  refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM1D&   Results, const FloatM&  SimulatedValue);
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM2D& Results, const FloatM&   SimulatedValue); 	
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&   Samples, FloatM2D& Results, const FloatM2D& SimulatedValue); 	
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
     					  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM&   SimulatedValue); 						   					   							
    static  void    MeasureDelay         (const PinML& pins,  const PinML& refpins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
    				    const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);
    static  void    MeasureDelay         (const PinML& pins,  const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge,
    				    const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM1D& Samples, FloatM2D& Results, const FloatM2D& SimulatedValue);					


    static  void    MeasureFrequency     (const PinM&  pin , const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues );
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues );
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues );
    static  void    MeasureFrequency     (const PinM&  pin , const FloatM&   ExpectedFrequency,  const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue);    					
    static  void    MeasureFrequency     (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM1D& SimulatedValue);
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
       					   FloatM1D& Results, const FloatM& SimulatedValue);							   					   					   				
    static  void    MeasureFrequency     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
       					   FloatM1D& Results, const FloatM1D& SimulatedValue);



    static  void    MeasurePeriod        (const PinM&  pin , const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM&   Results,  const FloatM&   SimulatedValues );
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM1D& SimulatedValues );
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D&   ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results, const FloatM& SimulatedValues );
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency,
					const TMUEdgeTypeS& Edge, FloatM1D& Results,  const FloatM1D& SimulatedValues );
    static  void    MeasurePeriod        (const PinM&  pin , const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue);
    static  void    MeasurePeriod        (const PinML& pins, const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM1D& SimulatedValue); 					
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D&  SamplesToAverage,
        			           FloatM1D& Results, const FloatM& SimulatedValue); 						   				
    static  void    MeasurePeriod        (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
      					   FloatM1D& Results, const FloatM1D& SimulatedValue);


    static  void    MeasureDutyCycle     (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
       					   FloatM& Results, const FloatM& SimulatedValue);
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
    					   FloatM1D& Results, const FloatM& SimulatedValue); 					
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage,
    					   FloatM1D& Results, const FloatM1D& SimulatedValue);
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
    					   FloatM1D& Results, const FloatM& SimulatedValue); 					
    static  void    MeasureDutyCycle     (const PinML& pins, const FloatM1D& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM1D& SamplesToAverage,
    					   FloatM1D& Results, const FloatM1D& SimulatedValue);


    static  void    MeasureDigitize      (const PinM & pin , const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode,  FloatM1D&   Results,  const FloatM&   SimulatedValue);
    static  void    MeasureDigitize      (const PinML& pins, const FloatM& ExpectedFrequency, const UnsignedM&  SamplesToAverage, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValue); 					
    static  void    MeasureDigitize      (const PinML& pins, const FloatM& ExpectedFrequency, const UnsignedM&  SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM2D& SimulatedValue);
    static  void    MeasureDigitize      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode, FloatM2D& Results, const FloatM& SimulatedValue); 					
    static  void    MeasureDigitize      (const PinML& pins, const FloatM1D& ExpectedFrequency, const UnsignedM1D& SamplesToCapture, const TMUEdgeTypeS& Edge,
    					  const TMUDigitizeModeS&  Mode,  FloatM2D& Results,  const FloatM2D&   SimulatedValue);


    static  TMUMeasureTypeM   GetMeasurementType    (const PinM& pin);
    static  TMUMeasureTypeM1D GetMeasurementType    (const PinML& pins);


    static  TMUComparatorM    GetStartComparator    (const PinM& pin);
    static  TMUComparatorM1D  GetStartComparator    (const PinML& pins);


    static  TMUComparatorM    GetStopComparator     (const PinM& pin);
    static  TMUComparatorM1D  GetStopComparator     (const PinML& pins);


    static  PinML             GetMeasureRefPins	    (void);


	static  PinML 	      	  GetMeasureTriggerPins (void);


    static  PinM              GetMeasureRefPin      (const PinM&  pin);


    static  PinM 	      	  GetMeasureTriggerPin (const PinM&  pin);
	

    static  TMUEdgeTypeM       GetStartEdge        (const PinM& pin);
    static  TMUEdgeTypeM1D     GetStartEdge        (const PinML& pins);


    static  TMUEdgeTypeM       GetStopEdge         (const PinM& pin);
    static  TMUEdgeTypeM1D     GetStopEdge         (const PinML& pins);


    static  TMUDigitizeModeM   GetDigitizeMode     (const PinM& pin);
    static  TMUDigitizeModeM1D GetDigitizeMode     (const PinML& pins);           					


     static  void    Start    (const PinM&  pins);
     static  void    Start    (const PinML& pins);


     static  BoolM   Wait     (const PinM&  pins);
     static  BoolM1D Wait     (const PinML& pins);


     static  void  ReadStatus (const PinM&  pin,  TMUStatusM &Result,   const TMUStatusM&   SimulatedValue);
     static  void  ReadStatus (const PinML& pins, TMUStatusM1D &Result, const TMUStatusM&   SimulatedValue);
     static  void  ReadStatus (const PinML& pins, TMUStatusM1D &Result, const TMUStatusM1D& SimulatedValue);


     static  void  ReadMeasureSamples (const PinM&  pin,   FloatM&     Results,  const FloatM&     SimulatedValue);
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM1D&   Results,  const FloatM&     SimulatedValue);
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM1D&   Results,  const FloatM1D&   SimulatedValue);
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM&     SimulatedValue);
     //static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM1D&   SimulatedValue);  //not supported per Todor 11/5
     static  void  ReadMeasureSamples (const PinML& pins,  FloatM2D&   Results,  const FloatM2D&   SimulatedValue);


     static  void  ReadMeasureAverage (const PinM&  pin,    FloatM&     Results,  const FloatM&     SimulatedValue);
     static  void  ReadMeasureAverage (const PinML& pin,    FloatM1D&   Results,  const FloatM&     SimulatedValue);
     static  void  ReadMeasureAverage (const PinML& pins,   FloatM1D&   Results,  const FloatM1D&   SimulatedValue);


     static void ReadMeasureRiseTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     static void ReadMeasureRiseTimeAverage (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);


     static void ReadMeasureFallTimeAverage (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     static void ReadMeasureFallTimeAverage (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);


     static void ReadMeasureDutyCycleAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     static void ReadMeasureDutyCycleAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);


     static void ReadMeasurePulseWidthAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM& Results, const FloatM& SimulatedValue);
     static void ReadMeasurePulseWidthAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);


     static void ReadMeasureDelayAverage (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM& Results, const FloatM& SimulatedResult);
     static void ReadMeasureDelayAverage (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedResult);


     static void ReadMeasureRiseTimeSamples (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     static void ReadMeasureRiseTimeSamples (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);


     static void ReadMeasureFallTimeSamples (const PinM& Pin, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     static void ReadMeasureFallTimeSamples (const PinML& Pins, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);


     static void ReadMeasureDutyCycleSamples (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     static void ReadMeasureDutyCycleSamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);


     static void ReadMeasurePulseWidthSamples (const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM1D& Results, const FloatM1D& SimulatedValue);
     static void ReadMeasurePulseWidthSamples (const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUComparatorS& StopComparator, FloatM2D& Results, const FloatM2D& SimulatedValue);


     static void ReadMeasureDelaySamples(const PinM& Pin, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM1D& Results, const FloatM1D& SimulatedResult);
     static void ReadMeasureDelaySamples(const PinML& Pins, const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, const TMUEdgeTypeS& StopEdge, const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, FloatM2D& Results, const FloatM2D& SimulatedResult);


     static void ReadMeasureWaveform (const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue);
     static void ReadMeasureWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue);


     static void ReadMeasureWaveformCount(const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue);
     static void ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue);
     static void ReadMeasureWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);


     static void ReadReferenceWaveform (const PinM& Pin, FloatS& DataSampleRate, FloatM1D& Waveform, const FloatM1D& SimulatedValue);
     static void ReadReferenceWaveform (const PinML& Pins, FloatS& DataSampleRate, FloatM2D& Waveform, const FloatM2D& SimulatedValue);


     static void ReadReferenceWaveformCount(const PinM& Pin, UnsignedM& Result, const UnsignedM& SimulatedValue);
     static void ReadReferenceWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM& SimulatedValue);
     static void ReadReferenceWaveformCount(const PinML& Pins, UnsignedM1D& Result, const UnsignedM1D& SimulatedValue);


     static  void  ReadMeasureStats (const PinML& pins, TMUStatStruct& Stats,  const TMUStatStruct&  SimulatedValue);
 /*
     static  FloatM    ReadMax (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMax (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMax (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  FloatM    ReadMin (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMin (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadMin (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  FloatM    ReadStandardDeviation (const PinM&  pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadStandardDeviation (const PinML& pin,  const FloatM&     SimulatedValue);
     static  FloatM1D  ReadStandardDeviation (const PinML& pins, const FloatM1D&   SimulatedValue);

     static  UnsignedM    ReadEventCount (const PinM&  pin,  const UnsignedM&     SimulatedValue);
     static  UnsignedM1D  ReadEventCount (const PinML& pin,  const UnsignedM&     SimulatedValue);
     static  UnsignedM1D  ReadEventCount (const PinML& pins, const UnsignedM1D&   SimulatedValue);
*/     	


    // 5. MEASURE FREQUENCY BY COUNTING (MeasureFrequencyByCount Methods)
  					

    static  void  MeasureFrequencyByCount (const PinM&  pin , const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM&   Results, const FloatM&   SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM1D& Results, const FloatM&   SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM&   PulseCount, const FloatM&   Expected, FloatM1D& Results, const FloatM1D& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM&   SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM1D& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinM& pin, const StringS& Name, const UnsignedM& PulseCount,
                                             const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM& Results, const FloatM& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount,
                                               const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
                                               const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM& PulseCount,
                                               const FloatM& Expected, const TMUTriggerModeS& TriggerMode,  FloatM1D& Results,  const FloatM1D& SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
                                               const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);

// New APIs for synchronous frequency measurements (see next 5 APIs)
    static  void  MeasureFrequencyByCount (const PinM  &pin,  const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM   &Results, const FloatM   &SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM   &SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM   &PulseCount, const FloatM   &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM1D &SimulatedValue);
    static  void  MeasureFrequencyByCount (const PinML &pins, const StringS &Name, const UnsignedM1D &PulseCount, const FloatM1D &Expected, const StringS &TriggerLocation,     FloatM1D &Results, const FloatM1D &SimulatedValue);

    static  void  ReadPulseCount (const PinM&  pin,  UnsignedM& Result,    const UnsignedM& SimulatedValues);
    static  void  ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM& SimulatedValues);
    static  void  ReadPulseCount (const PinML& pins, UnsignedM1D& Results, const UnsignedM1D& SimulatedValues);


    static  void  ReadGateTime (const PinM&  pin,  FloatM&   Result,  const FloatM&   SimulatedValues);
    static  void  ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValues);
    static  void  ReadGateTime (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValues);


    static  void  ReadResolution (const PinM&   pin, FloatM&   Result,  const FloatM&   SimulatedValues);
    static  void  ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM&   SimulatedValues);
    static  void  ReadResolution (const PinML& pins, FloatM1D& Results, const FloatM1D& SimulatedValues);




    static TMUTriggerModeM GetTriggerMode (const PinM& pin);
    static TMUTriggerModeM1D GetTriggerMode (const PinML& pins);


    // 6. TMU MISCELLANEOUS

    static void SetTimeout (const FloatS& Timeout);


    static FloatS GetTimeout ();


    static void Initialize (const PinML& pins);


    static  TMUMuxModeM   GetMuxMode     (const PinM&  pin);
    static  TMUMuxModeM1D GetMuxMode     (const PinML& pins);



    static  UnsignedM   GetPrescaler     (const PinM&  pin);
    static  UnsignedM1D GetPrescaler     (const PinML& pins);



    static void SetPrescaler (const PinML& pins, const UnsignedM& Value);
    static void SetPrescaler (const PinML& pins, const UnsignedM1D& Value);




    static void GetConstraints (const PinM& pin,    const TMU_CONSTR& Property, FloatS& MaxConstraint,   FloatS& MinConstraint);
    static void GetConstraints (const PinML& pin,   const TMU_CONSTR& Property, FloatS& MaxConstraint,   FloatS& MinConstraint);
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, FloatS1D& MaxConstraint, FloatS1D& MinConstraint);

    static void GetConstraints (const PinM& pin,    const TMU_CONSTR& Property, IntS& MaxConstraint,     IntS& MinConstraint);
    static void GetConstraints (const PinML& pin,   const TMU_CONSTR& Property, IntS& MaxConstraint,     IntS& MinConstraint);
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, IntS1D& MaxConstraint,   IntS1D& MinConstraint);
    static void GetConstraints (const PinM& pins,   const TMU_CONSTR& Property, UnsignedS& MaxConstraint,   UnsignedS& MinConstraint);
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, UnsignedS& MaxConstraint,   UnsignedS& MinConstraint);
    static void GetConstraints (const PinML& pins,  const TMU_CONSTR& Property, UnsignedS1D& MaxConstraint, UnsignedS1D& MinConstraint);

private:

};//class

extern UTL_TMU TMU;     /* Instantiated class for "TMU.*" driver API calls */

}//namespace UTL
#endif
