///////////////////////////////////////////////////////////////////////////////
//
//	DSP APPS GENERIC DRIVER 
//  
//  Designed to support MultiWave (DIG/AWG), DIGHR, DIGHSB, AWGHR and AWGHSB
//  instruments with a common interface that doesn't distinguish between
//  input and output devices unless necessary.
//
///////////////////////////////////////////////////////////////////////////////

#pragma once

#include "UnisonDriversCommon.h"
#include "GlobalEnums.h"
#include "UnisonVars.h"

/** @file
@brief Defines @ref DSPAPIs "DSP.*" driver API calls */
/** @defgroup DSPAPIs DSP
@ingroup Drivers
@{
These commands are used for controlling all of the AWG and Digitizer
DSP instruments.

@anchor DSPsupport        
@par Supported Platforms and DSP Instruments

There are DSP APIs defined in the Unison language for use in the 
Diamond<sub>X</sub>, DxV and X-Series test systems. The following
table gives the supported hardware.
      
    @starttable
      @startrow
        @header{ DSP Instruments }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSB
        @stackheaderSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
       @cell{ DxV }
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
      @cell{ X-Series }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
         @cell{ X }
         @emptycell
         @emptycell
         @emptycell
      @endrow
    @endtable

*/
namespace UTL
{
  /** @defgroup DSP_Enums DSP API Support Enums
  @{
  @ingroup DSPAPIs
    @par Driver Support Enums

    These enumerations allow the driver to restrict the user to a fixed
    list of options or actions.
        
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, and EnumM1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #DSP_CONNECT_MODE values to the my_mode argument.

    @code
IntS MyRoutine(DSPConnectModeM my_mode)
{
}   
    @endcode
  */
//  DSP Property Constraint Enumeration
  enum DSP_CONSTR {
    DSP_CONSTR_ANALOG_GAIN,            ///< Analog path gain setting (FloatS1D)
    DSP_CONSTR_DIGITAL_GAIN,           ///< Digital gain setting (FloatS1D)
    DSP_CONSTR_DUT_IMPEDANCE,          ///< DUT Impedance (FloatS1D)
    DSP_CONSTR_INTERPOLATION_RATIO,    ///< Interpolation ratio (UnsignedS1D)
    DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY, ///< Output clock frequency (FloatS1D)
    DSP_CONSTR_CARRIER,                ///< Carrier frequency (FloatS1D)
    DSP_CONSTR_IF,                     ///< Intermodulation frequency (FloatS1D)
    DSP_CONSTR_STATIC_DC_OUTPUT,       ///< Static DC output (FloatS1D)
    DSP_CONSTR_POINTS,                 ///< Number of points (UnsignedS1D)
    DSP_CONSTR_SAMPLE_RATE,            ///< Sample rate (FloatS1D)
    DSP_CONSTR_RANGE,                  ///< Voltage range (FloatS1D)
    DSP_CONSTR_FILTER_FREQUENCY,       ///< Filter frequency (FloatS1D)
    DSP_CONSTR_UTP_AVERAGES,           ///< Number of averages (UnsignedS1D)
    DSP_CONSTR_OFFSET,                 ///< Common mode offset voltage (FloatS1D)
    DSP_CONSTR_LOOP_COUNT,             ///< Loop count for sequencer (UnsignedS1D)
    DSP_CONSTR_AUTO_GAIN               ///< Auto gain setting (FloatS1D)
};

// DSP parameter enumerations
  enum DSP_CONNECT_PATH {
    DSP_TO_DUT,      ///< Connect instrument to DUT
    DSP_TO_ABUS,     ///< Connect instrument to analog bus
    DSP_TO_COAX1,    ///< Connect instrument to coax1
    DSP_TO_COAX2,    ///< Connect instrument to coax2
    DSP_TO_COAX3,    ///< Connect instrument to coax3
		DSP_TO_COAX4,    ///< Connect instrument to coax4; Hummingbird future use only
    DSP_ABUS_TO_DUT, ///< Connect DUT to analog bus but not to instrument
    DSP_LOOPBACK,    ///< Connect instrument source to measure
    DSP_TO_IF        ///< Connect instrument to IF (For Nighthawk)
};
typedef EnumS<DSP_CONNECT_PATH>       	DSPConnectPathS;
typedef EnumM<DSP_CONNECT_PATH>         DSPConnectPathM;  
typedef EnumM1D<DSP_CONNECT_PATH>       DSPConnectPathM1D;

  enum DSP_CONNECT_MODE {
    DSP_MODE_SE,           ///< single-ended
    DSP_MODE_SE_REMOTE,    ///< single-ended, Kelvin
    DSP_MODE_SE_SHORTED,   ///< single-ended, non-Kelvin
    DSP_MODE_DIFF,         ///< differential
    DSP_MODE_DIFF_REMOTE,  ///< differential, Kelvin
    DSP_MODE_DIFF_SHORTED, ///< differential, non-Kelvin
    DSP_MODE_DIFF_AC,      ///< differential, AC-coupled
    DSP_MODE_PSEUDO_DIFF,  ///< pseudo-differential
};
typedef EnumS<DSP_CONNECT_MODE>         DSPConnectModeS;
typedef EnumM<DSP_CONNECT_MODE>         DSPConnectModeM;  
typedef EnumM1D<DSP_CONNECT_MODE>       DSPConnectModeM1D;

  enum DSP_CONNECT_DZ_MODE {
    DSP_DZ_LOCAL, ///< device zero connected at instrument
    DSP_DZ_REMOTE ///< device zero connected at DUT
};
typedef EnumS<DSP_CONNECT_DZ_MODE>         DSPConnectDZModeS;
typedef EnumM<DSP_CONNECT_DZ_MODE>         DSPConnectDZModeM;  
typedef EnumM1D<DSP_CONNECT_DZ_MODE>       DSPConnectDZModeM1D;

  enum DSP_RESOLUTION {
    DSP_RESOLUTION_HR, ///< high resolution
    DSP_RESOLUTION_HS  ///< high speed
};
typedef EnumS<DSP_RESOLUTION>      		DSPResolutionS;
typedef EnumM<DSP_RESOLUTION>      		DSPResolutionM;  
typedef EnumM1D<DSP_RESOLUTION>    		DSPResolutionM1D;

  enum DSP_OFFSET_MODE {
    DSP_OFFSET_GROUND,   ///< offset mode voltage level is set to ground.
    DSP_OFFSET_DUT,      ///< offset mode voltage level will be generated by the DUT.
    DSP_OFFSET_DUT_REF,  ///< offset mode voltage level is the addition of the voltage level generated by the DUT and the voltage level generated on-board.
    DSP_OFFSET_INTERNAL, ///< offset mode voltage level is generated on-board.
    DSP_OFFSET_NONE      ///< offset mode voltage is disabled
};
typedef EnumS<DSP_OFFSET_MODE> 			DSPOffsetModeS;
typedef EnumM<DSP_OFFSET_MODE>          DSPOffsetModeM;  
typedef EnumM1D<DSP_OFFSET_MODE>        DSPOffsetModeM1D;

  enum DSP_CLOCK_SOURCE {
    DSP_CLOCK_INTERNAL,    ///< sample clock will originate from on-board circuitry
    DSP_CLOCK_DUT,         ///< sample clock will originate from the DUT
    DSP_CLOCK_EXTERNAL,    ///< sample clock will originate from the "External System Clock" input
    DSP_CLOCK_SYNCBUS,     ///< sample clock will originate from the SyncBus (X-Series)
    DSP_CLOCK_AWG,         ///< sample clock for the DCTM and DCTM<sub>x</sub> AC Measure will originate from the DCTM or DCTM<sub>x</sub> AC Source
		DSP_CLOCK_AWG_ALIGNED  ///< sample clock for the DCTM and DCTM<sub>x</sub> AC Measure will originate from the DCTM or DCTM<sub>x</sub> AC Source and it will be aligned with data
};
typedef EnumS<DSP_CLOCK_SOURCE> 		DSPClockSourceS;
typedef EnumM<DSP_CLOCK_SOURCE>    		DSPClockSourceM;  
typedef EnumM1D<DSP_CLOCK_SOURCE>  		DSPClockSourceM1D;

  enum DSP_CLOCK_REF {
    DSP_CLOCK_REF_AUTO,    ///< sample clock reference will be selected automatically by the driver.
    DSP_CLOCK_REF_DDS1,    ///< sample clock reference will originate from the DDS1 on-board circuitry on the instrument.
    DSP_CLOCK_REF_DDS2     ///< sample clock reference will originate from the DDS2 on-board circuitry on the instrument.
};
typedef EnumS<DSP_CLOCK_REF> 			DSPClockRefS;
typedef EnumM<DSP_CLOCK_REF>    		DSPClockRefM;  
typedef EnumM1D<DSP_CLOCK_REF>  		DSPClockRefM1D;

  enum DSP_CLOCK_MODE {
    DSP_CLOCK_MODE_OFF,    ///< output clock capability is disabled.
    DSP_CLOCK_MODE_SINE,   ///< output clock circuitry will produce a sine wave.
    DSP_CLOCK_MODE_SQUARE, ///< output clock circuitry will produce a square wave.
    DSP_CLOCK_MODE_LOW_SAMPLE,
    DSP_CLOCK_MODE_EXTENDED
};
typedef EnumS<DSP_CLOCK_MODE> 			DSPClockModeS;
typedef EnumM<DSP_CLOCK_MODE>    		DSPClockModeM;  
typedef EnumM1D<DSP_CLOCK_MODE>  		DSPClockModeM1D;

  // DSP_FILTER_TYPE - Used to request a specific type of filter.
  // Some choices represent the actual filter that the driver will use,
  // others require resolution by the driver using the Frequency specified
  // in SetFilter().
  enum DSP_FILTER_TYPE {
    DSP_FILTER_BYPASS,     ///< All instruments
    DSP_FILTER_LOW_PASS,   ///< HR & HSB (AWG) - Resolves to fixed filter using freq from SetFilter()
    DSP_FILTER_BANDPASS,   ///< HR (AWG)       - Corresponds to a single fixed filter
    DSP_FILTER_NOISE,      ///< HR (AWG/DIG)   - Corresponds to a single fixed filter
    DSP_FILTER_BAND_REJECT ///< HR (DIG)       - Resolves to fixed filter using freq from SetFilter()
};
typedef EnumS<DSP_FILTER_TYPE> 			DSPFilterTypeS;
typedef EnumM<DSP_FILTER_TYPE>    		DSPFilterTypeM;  
typedef EnumM1D<DSP_FILTER_TYPE>  		DSPFilterTypeM1D;

  enum DSP_TRIGGER_TYPE {
    DSP_TRIGGER_START,  ///< Start() will wait until the appropriate trigger signal appears at the source specified in the trigger connect statement.
    DSP_TRIGGER_STEP,   ///< Each sample will be clocked whenever the appropriate trigger signal appears at the source specified in the trigger connect statement.
    DSP_TRIGGER_STOP,   ///< Instrument will stop only after the trigger is received.
    /** @cond OMIT */
    DSP_TRIGGER_GATE,   ///< Not supported. Output enabled only for width of pulse
    /** @endcond */
    DSP_TRIGGER_NEXT,   ///< Used to jump from one wavelet to another in a sequence
        DSP_TRIGGER_MARKER_1,   ///< Connect the marker 1 output to drive the SyncRef
        DSP_TRIGGER_MARKER_2,   ///< Connect the marker 2 output to drive the SyncRef
	DSP_TRIGGER_LOOP,           ///< used in dighsb for looped measure
    DSP_TRIGGER_ENVELOPE_DETECTOR,  ///< used in dignh to trigger on RSSI detector within the Nighthawk FPGA (One per channel)
    DSP_TRIGGER_START_TOGETHER,    ///< used in dignh to trigger specified channels on single DUT signal (DUT_A)
    DSP_TRIGGER_AWG_START,         ///< used in dignh to trigger specified channels on AWGNH Start
        DSP_TRIGGER_NONE
};
typedef EnumS<DSP_TRIGGER_TYPE> 		DSPTriggerTypeS;
typedef EnumM<DSP_TRIGGER_TYPE>    		DSPTriggerTypeM;  
typedef EnumM1D<DSP_TRIGGER_TYPE>  		DSPTriggerTypeM1D;


  enum DSP_TRIGGER_EVENT {
    DSP_TRIGGER_HIGH,      ///< triggering will occur when a high of the trigger signal is detected
    DSP_TRIGGER_LOW,       ///< triggering will occur when a low of the trigger signal is detected
    DSP_TRIGGER_RISING,    ///< triggering will occur when a rising edge of the trigger signal is detected
    DSP_TRIGGER_FALLING,   ///< triggering will occur when a falling edge of the trigger signal is detected
    DSP_TRIGGER_ANY_EDGE   ///< triggering will occur when either a rising or falling edge of the trigger signal is detected
};
typedef EnumS<DSP_TRIGGER_EVENT> 		DSPTriggerEventS;
typedef EnumM<DSP_TRIGGER_EVENT>    	DSPTriggerEventM;  
typedef EnumM1D<DSP_TRIGGER_EVENT>  	DSPTriggerEventM1D;

  enum DSP_TRIGGER_SOURCE {
    DSP_TRIGGER_SYNCBUS,   ///< trigger signal will originate from the trigger bus or X-Series SyncBus.
    DSP_TRIGGER_DUT,       ///< trigger signal will originate from the DUT
    DSP_TRIGGER_INTERNAL   ///< trigger signal will originate from inside the instrument 
};
typedef EnumS<DSP_TRIGGER_SOURCE> 		DSPTriggerSourceS;
typedef EnumM<DSP_TRIGGER_SOURCE>    	DSPTriggerSourceM;  
typedef EnumM1D<DSP_TRIGGER_SOURCE>  	DSPTriggerSourceM1D;

  /** Markers are digital bits which align with DSP memory. An AWG can source a digital
  signal that is aligned with specific locations in source memory. A Digitizer can
  receive a digital signal and store it aligned with a simultaneous capture.
  */
  enum DSP_MARKER {
    DSP_MARKER_1,   ///< DSP marker 1
    DSP_MARKER_2,   ///< DSP marker 2
    DSP_MARKER_ALL  ///< All DSP markers
};
typedef EnumS<DSP_MARKER> 				DSPMarkerS;
typedef EnumM<DSP_MARKER>    			DSPMarkerM;  
typedef EnumM1D<DSP_MARKER>  			DSPMarkerM1D;

  enum DSP_WAVEFORM_TYPE {
	DSP_WAVEFORM_REAL,	
	DSP_WAVEFORM_COMPLEX,	
	DSP_WAVEFORM_SINEWAVE,	
	DSP_WAVEFORM_RAMP,	
	DSP_WAVEFORM_TRIANGLE,
	DSP_WAVEFORM_NULL_SINEWAVE	
};
typedef EnumS<DSP_WAVEFORM_TYPE> 		DSPWaveformTypeS;
typedef EnumM<DSP_WAVEFORM_TYPE>    	DSPWaveformTypeM;  
typedef EnumM1D<DSP_WAVEFORM_TYPE>  	DSPWaveformTypeM1D;

  enum DSP_SEQUENCER_FLAG {
        DSP_SEQUENCER_FLAG_1 = 0,
	DSP_SEQUENCER_FLAG_2,	
	DSP_SEQUENCER_FLAG_3,	
	DSP_SEQUENCER_FLAG_4,	
	DSP_SEQUENCER_FLAG_5,	
	DSP_SEQUENCER_FLAG_6,	
	DSP_SEQUENCER_FLAG_7,	
	DSP_SEQUENCER_FLAG_8,
        DSP_SEQUENCER_FLAG_ALL,
        DSP_SEQUENCER_FLAG_NONE
};
typedef EnumS<DSP_SEQUENCER_FLAG> 		DSPSequencerFlagS;
typedef EnumM<DSP_SEQUENCER_FLAG>    	DSPSequencerFlagM;  
typedef EnumM1D<DSP_SEQUENCER_FLAG>  	DSPSequencerFlagM1D;

  enum DSP_Q_INVERSION {
	DSP_Q_NORMAL,
	DSP_Q_INVERTED,
	DSP_POS_UPPER_SIDEBAND,  //Same as DSP_Q_NORMAL
	DSP_POS_LOWER_SIDEBAND,  //Same as DSP_Q_INVERTED
	DSP_NEG_UPPER_SIDEBAND,
	DSP_NEG_LOWER_SIDEBAND
};
typedef EnumS<DSP_Q_INVERSION> 			DSPQInversionS;
typedef EnumM<DSP_Q_INVERSION>    		DSPQInversionM;  
typedef EnumM1D<DSP_Q_INVERSION>  		DSPQInversionM1D;

  enum DSP_JUMP_MODE {
    DSP_JUMP_SEAMLESS, ///< jump after wavelet finishes
    DSP_JUMP_IMMEDIATE ///< jump next cycle
};
typedef EnumS<DSP_JUMP_MODE> 			DSPJumpModeS;
typedef EnumM<DSP_JUMP_MODE>    		DSPJumpModeM;  
typedef EnumM1D<DSP_JUMP_MODE>  		DSPJumpModeM1D;


  /** @brief Struct for @ref DSPAPIs "DSP.*" driver sequence setups */
  struct DSPSequenceSetupStruct {
	StringS				WaveformName;                 ///< Name of waveform that comprises this wavelet.
    BoolM               NotInPhase;                   ///< start \<not\> in phase   
    StringM             WaveletName;                  ///< as \<WaveletName\>
    UnsignedM           RepeatCount;                  ///< repeat \<RepeatCount\> plus \<ExtraSamples\> samples
    UnsignedM           ExtraSamples;                 ///< repeat \<RepeatCount\> plus \<ExtraSamples\> samples
    UnsignedM           LoopCount;                    ///< loop \<LoopCount\> to \<LoopToWave\>
    StringM             LoopToWavelet;                ///< loop \<LoopCount\> to \<LoopToWave\>
    DSPSequencerFlagM   Flag;                         ///< set flags to \<AllFlagsValue\>
    BoolM               FlagValue;                    ///< set flags to \<AllFlagsValue\>
    UnsignedM           AllFlagsValue;                ///< set flags to \<AllFlagsValue\>
    BoolM               EnableMarkers;                ///< enable markers [SingleShotMarkers]
    BoolM               SingleShotMarkers;            ///< enable markers [SingleShotMarkers]
    BoolM               EnableJump;                   ///< enable sequencer jump
    DSPJumpModeM        JumpMode;                     ///< end on trigger \<JumpMode\>
    DSPTriggerTypeM     EndTriggerType;               ///< end on trigger \<JumpMode\>

    /// Default constructor
    DSPSequenceSetupStruct();
    /// Constructor for creation of a simple DSP SequenceSetup object given WaveletName and WaveformName
    /// Sets the following default value for the structure:
    ///     WaveletName(user supplied), WaveformName(user supplied),
    ///     NotInPhase(True), RepeatCount(0), ExtraSamples(0), LoopCount(0),
    ///     LoopToWavelet(""), Flag(None), FlagValue(False),AllFlagsValue(0),
    ///     EnableMarkers(False), SingleShotMarkers(False), EnableJump(False),
    ///     JumpMode(Immediate), EndTriggerType(None)
    DSPSequenceSetupStruct(const StringS& waveletName, const StringS& waveformName);
};

  enum DSP_FUNCTION {
    DSP_FUNCTION_AC, ///< selects the AC Source or AC Measure as the current module.
    DSP_FUNCTION_DC  ///< selects the DC Source or DC Measure as the current module.
};
typedef EnumS<DSP_FUNCTION>       DSPFunctionS;
typedef EnumM<DSP_FUNCTION>       DSPFunctionM;
typedef EnumM1D<DSP_FUNCTION>     DSPFunctionM1D;

  enum DSP_CONFIG {
    DSP_CONFIG_DIRECT, ///< DCTM and DCTM<sub>x</sub> measure direct
    DSP_CONFIG_NULL    ///< DCTM or DCTM<sub>x</sub> source nulls DCTM or DCTM<sub>x</sub> measure
};
typedef EnumS<DSP_CONFIG>       DSPConfigS;
typedef EnumM<DSP_CONFIG>       DSPConfigM;
typedef EnumM1D<DSP_CONFIG>     DSPConfigM1D;

  enum DSP_MEASURE_MODE {
    DSP_MEASURE_AVERAGE,  ///< samples will be averaged
    DSP_MEASURE_SAMPLES   ///< samples will be captured
};
typedef EnumS<DSP_MEASURE_MODE>	DSPMeasureModeS;
typedef EnumM<DSP_MEASURE_MODE>	  DSPMeasureModeM;
typedef EnumM1D<DSP_MEASURE_MODE>	DSPMeasureModeM1D;

  /** DCTM and DCTM<sub>x</sub> DC measurement choices */
  enum DSP_DATA_TYPE {
  DSP_DATA_TYPE_HI,       ///< DC measure ADC high side
  DSP_DATA_TYPE_LO,       ///< DC measure ADC low side
  DSP_DATA_TYPE_SRC,      ///< DC bucking source
  DSP_DATA_TYPE_ALL,      ///< DC differential measure as seen at the DC measure ADC inputs
  DSP_DATA_TYPE_ALL_DUT   ///< DC differential measure as seen at the DUT
};
typedef EnumS<DSP_DATA_TYPE>	DSPDataTypeS;

  enum DSP_OVERRANGE {
    DSP_OVERRANGE_DEFAULT, ///< Check for overrange
    DSP_OVERRANGE_HI_POS,  ///< Check if HI+ has overrange
    DSP_OVERRANGE_HI_NEG,  ///< Check if HI- has overrange
    DSP_OVERRANGE_LO_POS,  ///< Check if LO+ has overrange
    DSP_OVERRANGE_LO_NEG   ///< Check if LO- has overrange
};
typedef EnumS<DSP_OVERRANGE>	DSPOverrangeS;
typedef EnumM<DSP_OVERRANGE>	DSPOverrangeM;
typedef EnumM1D<DSP_OVERRANGE>	DSPOverrangeM1D;

  /** @par DSP Generator Gain Type
  
    Some AWG instruments can set the full-scale range in multiple ways,
    see @ref UTL_DSP::SetGain() "DSP.SetGain()":                
    - The DSP_ANALOG_GAIN scales the
    span DAC of the generator and does not degrade the output resolution.
    However, there may be a limitation as to how low the analog gain can be 
    driven. For example, the span DACs of AWGHSB and SWG can go to 0.3125V in
    differential mode into a 50Ohm load. Since the gain value must be relative
    to the selected output range, it's maximum value is always 1, but its 
    minimum value may vary in order to represent the relationship between the
    selected output range and the absolute minimum range the hardware
    can accommodate. This also requires that the statement is used after
    DSP.Prepare, which is the point when the range is resolved.
    - The DSP_DIGITAL_GAIN scales the waveform data mathematically and DAC resolution
    is lost in the process, but it allows the gain to go to zero.
    The HSB instruments also allow a negative digital gain that causes the 
    waveform to be inverted.  
  */
  enum DSP_GAIN_TYPE {
    DSP_ANALOG_GAIN,  ///< DAC span based gain
    DSP_DIGITAL_GAIN,  ///< scaled waveform data based gain
    DSP_AUTO_GAIN     ///< Driver selects combination of ANALOG and DIGITAL gain 
};
typedef EnumS<DSP_GAIN_TYPE> DSPGainTypeS;

enum DSP_CONVERTER_SELECTION
{
  DSP_CONVERTER_AUTO,
  DSP_CONVERTER_LOW_SPEED,
  DSP_CONVERTER_HIGH_SPEED
};
typedef EnumS<DSP_CONVERTER_SELECTION> DSPConverterSelectionS;
typedef EnumM<DSP_CONVERTER_SELECTION> DSPConverterSelectionM;
typedef EnumM1D<DSP_CONVERTER_SELECTION> DSPConverterSelectionM1D;

enum DSP_SYNC_MODE
{
  DSP_SYNC_CHANNEL_OFF,
  DSP_SYNC_CHANNEL_ON
};
typedef EnumS<DSP_SYNC_MODE> DSPSyncModeS;
typedef EnumM<DSP_SYNC_MODE> DSPSyncModeM;
typedef EnumM1D<DSP_SYNC_MODE> DSPSyncModeM1D;

  /** @} */
/** @} */

  /////////////////////////////////////////////////////////////////////////////
//
// UTL_DSP 
//
  // This class serves as the user apps API to generically access the
  // underlying DSP hardware
  //
  /////////////////////////////////////////////////////////////////////////////

  /** @brief Class for @ref DSPAPIs "DSP.*" driver API calls */
  class UTL_DSP {
public:
    UTL_DSP(void);
    ~UTL_DSP();
	
    // Singleton methods
    ///////////////////////////////////////////////////////////////////////////
    // PIN BASED METHODS
    // The set interfaces must support "M" arguments that pertain to settings
    // which are common to all Pins and "M1D" arguments that pertain to
    // settings that are unique per Pin. The get interfaces must support
    // returning settings pertaining to both multiple Pins or a single Pin.
    ///////////////////////////////////////////////////////////////////////////

  /** @addtogroup DSPAPIs
  @{
  */
  /** @defgroup DSP_INIT Initialization
  @{
  @ingroup DSPAPIs
  */
	// Initialization
    /**
    @par Synopsis

    - DSP.Initialize (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @note
    Instrument initialization may use hardware reset commands that
    effect the whole board. They may act on the specified pins only or
    the whole board. Initialize() is not intended for use in
    production programs. Initialize() statements are intended to help
    debug issues when an instrument is not responding as
    expected.                  

    @par Description
    
    Sets the instrument to known states as shown below:
    
    @starttable
      @startrow
        @header{ Instrument Attribute }
        @header{ State }
        @header{ Notes }
      @endrow
      @startrow
        @cell{ Connection State }
        @cell{ #CONNECT_OFF }
        @cell{ No connections by default for any path. }
      @endrow
      @startrow
        @cell{ Connection Mode }
        @cell{ #DSP_MODE_SE }
        @emptycell
      @endrow
      @startrow
        @cell{ Configuration }
        @cell{ #DSP_CONFIG_DIRECT }
        @cell{ Only applies to DCTM and DCTM<sub>x</sub> }
      @endrow
      @startrow
        @cell{ Resolution }
        @cell{ #DSP_RESOLUTION_HS }
        @cell{ Set to high speed mode by default. }
      @endrow
      @startrow
        @cell{ Function }
        @cell{ #DSP_FUNCTION_AC }
        @cell{ Only applies to DCTM and DCTM<sub>x</sub> }
      @endrow
      @startrow
        @cell{ DUT Impedance }
        @stackcell3{ 50, Zero, MAXFLOAT }
        @startcell
          DIGHSB, DIGMW (HS), AWGHSB/SWGW@newline
          DIGHR@newline
          AWGHR, AWGMW (HS)
        @endcell
      @endrow
      @startrow
        @cell{ Offset Mode }
        @cell{ #DSP_OFFSET_GROUND }
        @emptycell
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ 0.0 }
        @emptycell
      @endrow
      @startrow
        @cell{ Gain }
        @cell{ 1.0 }
        @cell{ Applies only to AWGHR\, AWGHSB/SWG and AWGMW }
      @endrow
      @startrow
        @cell{ Sample Clock Source }
        @cell{ #DSP_CLOCK_INTERNAL }
        @emptycell
      @endrow
      @startrow
        @cell{ Sample Clock Reference }
        @cell{ #DSP_CLOCK_REF_AUTO }
        @emptycell
      @endrow
      @startrow
        @cell{ Sample Clock Source Sync Ref }
        @cell{ Undefined }
        @emptycell
      @endrow
      @startrow
        @cell{ Sample Clock Frequency }
        @cell{ MAX (390 MHz) }
        @cell{ Only applies to MultiWave instrument }
      @endrow
      @startrow
        @cell{ Sample Clock Reference Sync Ref }
        @cell{ Undefined }
        @emptycell
      @endrow
      @startrow
        @cell{ Output Clock Mode }
        @cell{ #DSP_CLOCK_MODE_OFF }
        @cell{ Only applies to HR instrument }
      @endrow
      @startrow
        @cell{ Output Clock Frequency }
        @cell{ 1 MHz }
        @cell{ Only applies to HR instrument }
      @endrow
      @startrow
        @cell{ Interpolation Ratio }
        @cell{ 1 }
        @cell{ Only applies to AWG side of instruments }
      @endrow
      @startrow
        @cell{ Interpolation Mode }
        @cell{ Disabled }
        @cell{ Only applies to AWG side of instruments }
      @endrow
      @startrow
        @cell{ Upconversion Mode }
        @cell{ Disabled }
        @cell{ Only applies to AWGHSB/SWG }
      @endrow
      @startrow
        @cell{ Q Inversion }
        @cell{ #DSP_Q_NORMAL }
        @cell{ Only applies to AWGHSB/SWG }
      @endrow
      @startrow
        @cell{ Downconversion Mode }
        @cell{ Disabled }
        @cell{ Only applies to DIGHSB }
      @endrow
      @startrow
        @cell{ Carrier Frequency }
        @cell{ Undefined }
        @cell{ Only applies to DIGHSB }
      @endrow
      @startrow
        @cell{ Intermodulation Frequency }
        @cell{ Undefined }
        @cell{ Only applies to DIGHSB }
      @endrow
      @startrow
        @cell{ LO Frequency }
        @cell{ Undefined }
        @cell{ Only applies to DIGHSB }
      @endrow
      @startrow
        @cell{ Decimation Ratio }
        @cell{ 1 }
        @cell{ Only applies to DIG side of instruments }
      @endrow
      @startrow
        @cell{ Low Precision Mode }
        @cell{ Disabled }
        @cell{ Only applies to DIG side of instruments }
      @endrow
      @startrow
        @cell{ Low Sampling Mode }
        @cell{ Disabled }
        @cell{ Only applies to HSB instrument }
      @endrow
      @startrow
        @cell{ Trigger }
        @cell{ None }
        @cell{ No triggering by default }
      @endrow
      @startrow
        @cell{ Trigger Sync Ref }
        @cell{ Undefined }
        @emptycell
      @endrow
      @startrow
        @cell{ Trigger Delay }
        @cell{ 0sec }
        @cell{ Only applies to DCTM and DCTM<sub>x</sub> }
      @endrow
      @startrow
        @cell{ Timeout }
        @cell{ No timeout }
        @emptycell
      @endrow
      @startrow
        @cell{ Sequencer Flags }
        @cell{ Disabled }
        @cell{ Only applies to AWGHSB/SWG (flags 1 through 8) }
      @endrow
      @startrow
        @cell{ Invalid Measure Value }
        @cell{ #UTL_FAIL_VALUE }
        @emptycell
      @endrow
      @startrow
        @cell{ Time Domain Calibration }
        @cell{ Enabled }
        @cell{ Only applies to DIGPRISM }
      @endrow
      @startrow
        @cell{ Static DC Output }
        @cell{ Disabled }
        @cell{ Only applies to AWG instruments }
      @endrow
      @startrow
        @cell{ Sample Rate }
        @cell{ MAX }
        @cell{ Set to highest rate allowed by instrument }
      @endrow
      @startrow
        @cell{ Low Pass Filter }
        @cell{ Disabled }
        @cell{ No filtering by default (bypass) }
      @endrow
      @startrow
        @cell{ Band Reject Filter }
        @cell{ Disabled }
        @cell{ Only valid for DIGHR }
      @endrow
      @startrow
        @cell{ Range }
        @cell{ MAX }
        @cell{ Set to highest range allowed by instrument }
      @endrow
      @startrow
        @cell{ UTP Averaging }
        @cell{ Disabled }
        @cell{ No averaging performed by default }
      @endrow
      @startrow
        @cell{ Common Mode Offset }
        @cell{ 0 Volts }
        @emptycell
      @endrow
      @startrow
        @cell{ Waveform Loop Count }
        @cell{ 0 }
        @cell{ Loops continuously. Only applies to AWGs. }
      @endrow
      @startrow
        @cell{ Sequence Loop Count }
        @cell{ 1 }
        @cell{ Wavelet loops once. Only applies to AWGHSB/SWG. }
      @endrow
      @startrow
        @cell{ Overrange Flag }
        @cell{ False }
        @cell{ Only applies to some DIG side of instruments }
      @endrow
      @startrow
        @cell{ Markers }
        @cell{ Disabled }
        @emptycell
      @endrow
      @startrow
        @cell{ Waveforms }
        @cell{ Unselected }
        @cell{ All waveforms are unselected }
      @endrow
    @endtable
    @newline

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.Initialize (MyPins);
    @endcode

    */
    static void Initialize(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_CONNECT Connections
  @{
  @ingroup DSPAPIs
  */
	// Connection Management
    /**
    @par Synopsis
    
    - DSP.Connect (Pins, Path, Mode);
    - DSP.Connect (Pins, Path, Mode, Method);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPConnectPathS Path }
        @cell{ I }
        @stackcell6{ #DSP_TO_DUT, #DSP_TO_COAX1, #DSP_TO_COAX2, #DSP_TO_COAX3, #DSP_LOOPBACK, #DSP_TO_IF }
        @stackcell4{ X,X, , }
        @stackcell4{ X,X,X,X}
        @stackcell6{ X, , , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell4{ X,X, , }
        @stackcell4{ X,X,X,X}
        @stackcell4{ X,X, , }
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
      @endrow
      @startrow
        @cell{ DSPConnectModeS Mode }
        @cell{ I }
        @cell{ #DSP_CONNECT_MODE }
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
        @cell{ X}
      @endrow
      @startrow
        @cell{ ConnectMethodS Method }
        @cell{ I }
        @stackcell2{ #CONNECT_REPLACE, #CONNECT_ADD }
        @cell{ X }
        @stackcell2{ X,X}
        @stackcell2{ X, }
        @cell{ X }
        @cell{ X }
        @stackcell2{ X,X}
        @stackcell2{ X, }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @stackcell2{ X, }
        @stackcell2{ X, }
      @endrow
    @endtable

    @par Description
              
    Controls the input/output relays to create various signal paths
    operating with different modes on the DSP instrument. There
    are a variety of paths that can be specified, but many are device
    dependent and must therefore be chosen appropriately with regards
    to the specific instrument in use.
    @newline@newline
    The primary path is the connection between the instrument and
    the DUT. Some instruments have the ability to connect to the
    analog bus and also to coaxial inputs/outputs. Internal loop
    back connections are also available for some instruments.
    @newline@newline
    The connection mode can be unbalanced, meaning that the connection
    will be made to either the positive or negative terminals (designated
    by the tester resource associated with the pin) or balanced
    creating a connection to both the positive and negative terminals
    associated with that pin. Instruments with independent sense
    lines have an additional balance/single ended remote (Kelvin)
    mode. When connecting to the analog bus some instruments have
    also the ability to provide sense lines for the external instrument
    with the shorted mode.
    @newline@newline
    A @ref UTL_SYSTEM::Connect() "SYS.Connect()" statement call is required to establish a connection to
    other instruments via the analog or cal bus on the X series.
    
    The default method for connection is to replace the current connection
    with the new one. The HSB instruments have the capability
    of combining certain connections by using the add method.
    @newline@newline
    @anchor DSPConnectTable
    The following table describes all supported connection path and modes for
    DSP instruments:
    
    @starttable
      @startrow
        @header{ #DSP_CONNECT_PATH }
        @header{ #DSP_CONNECT_MODE }
        @stackheader8{ A,W,G,M,W, ,H,R }
        @stackheader8{ A,W,G,M,W, ,H,S }
        @stackheader8{ D,I,G,M,W, ,H,R }
        @stackheader8{ D,I,G,M,W, ,H,S }
        @stackheader5{ A,W,G,H,R }
        @stackheader5{ D,I,G,H,R }
        @stackheader12{ A,W,G,H,S,B, ,&, ,S,W,G }
        @stackheader6{ D,I,G,H,S,B }
        @stackheader13{ N,i,g,h,t,h,a,w,k, ,A,W,G }
        @stackheader13{ N,i,g,h,t,h,a,w,k, ,D,I,G }
        @stackheader11{ D,C,T,M, ,A,C, ,A,W,G }
        @stackheader11{ D,C,T,M, ,D,C, ,A,W,G }
        @stackheader11{ D,C,T,M, ,A,C, ,D,I,G }
        @stackheader11{ D,C,T,M, ,D,C, ,D,I,G }
        @stackheader8{ A,W,G,P,R,I,S,M }
        @stackheader8{ D,I,G,P,R,I,S,M }
      @endrow
      @startrow
        @cell{ #DSP_TO_DUT }
        @cell{ #DSP_MODE_SE }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_DIFF }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_SE_REMOTE }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_DIFF_REMOTE }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_DIFF_AC }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_PSEUDO_DIFF }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ #DSP_TO_COAX1 }
        @cell{ #DSP_MODE_SE }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X (+) }
        @cell{ X (+) }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_DIFF }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ #DSP_TO_COAX2 }
        @cell{ #DSP_MODE_SE }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X (+) }
        @cell{ X (+) }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ #DSP_TO_COAX3 }
        @cell{ #DSP_MODE_SE }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X (+) }
        @cell{ X (+) }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DZ (see ConnectDZ())}
        @cell{ LOCAL }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X (+) }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @emptycell
        @cell{ REMOTE }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ #DSP_LOOPBACK }
        @cell{ #DSP_MODE_SE }
        @cell{ X (+) }
        @cell{ X }
        @cell{ X (+) }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_DIFF }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @emptycell
        @cell{ #DSP_MODE_PSEUDO_DIFF }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ #DSP_TO_IF }
        @cell{ #DSP_MODE_SE }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable 
    - (+) only single-ended positive is supported, not single-ended negative

    For both DIG and AWG on the HSB instrument, the A and B terminals
    cannot be simultaneously connected on the same channel or a
    fault will be generated. The user should pass tester resource
    identifiers (e.g. DIGHSB1AP, DIGHSB1AN) only for one of the
    terminals of a given channel at a time (A or B, P or N) to all statements,
    where both terminals (P and N) are acceptable. In addition, when
    differential mode is selected both terminals (P and N) will be assumed.
    @newline@newline
    The HR instrument has only a single input/output per channel
    whereas the HSB instrument has both 'A' and 'B' input/outputs.
    These A/B designations are specified not through syntax, but instead via
    the pin to tester resource mapping that is performed in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">Package Tool</a>.
    @newline@newline
    The PRISM instrument provides an internal loopback connection between corresponding 
    AWG and DIG channels. The loopback connection can be used for benchmarking, loadboard 
    circuit verification, verifying code prior to using DUT loadboards, and for instrument 
    calibration and verification.            
    The loopback connection is established using connection mode DSP_LOOPBACK (see above). 
    When in DSP_LOOPBACK connection mode, the PRISM AWG must be connected <b>before</b> the 
    PRISM DIG and must be disconnected <b>after</b> the PRISM DIG. This is     
    necessary to avoid DIG resources being left in an open loop. For more
    information, including code examples, see the online help for the PRISM 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=PRISM&topic=section_PRISMLoadback">Internal
    Loopback Mode</a>.
    @newline

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Path }
        @startcell
          Connection path
          - #DSP_TO_DUT connects the instrument to DUT.
          - #DSP_TO_COAX1 connects the instrument to the coaxial 1 input.
            This corresponds to the "user coax" port for the HSB and
            the AUX port for the HR.
          - #DSP_TO_COAX2 connects the instrument to the coaxial 2 input.
            This corresponds to the "system coax" port for the HSB.
          - #DSP_TO_COAX3 connects the instrument to the coaxial 3 input.
            This corresponds to the "cal coax" port for the HSB.
          - #DSP_LOOPBACK makes internal connections when available.
          - #DSP_TO_IF connects the Nighthawk digitizer to the Nighthawk IF output stage.
        @endcell
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Connection mode
          - #DSP_MODE_SE connects the instrument in single ended mode
          - #DSP_MODE_SE_REMOTE connects the instrument in single ended mode
            with an additional remote high-sense line.
          - #DSP_MODE_SE_SHORTED connects the instrument in single ended mode
          - #DSP_MODE_DIFF connects the instrument in a differential mode.
          - #DSP_MODE_DIFF_REMOTE connects the instrument in differential mode
            with an additional remote high-sense line.
          - #DSP_MODE_DIFF_SHORTED connects the instrument in differential mode
            with a sense line for the external instrument.
          - #DSP_MODE_DIFF_AC connects the instrument in a differential mode
            with AC coupling. For Dig-HSB, this option bypasses the 
            digitizer gain stages.
          - #DSP_MODE_PSEUDO_DIFF connects the instrument in a
            pseudo-differential mode.
        @endcell
      @endrow
      @startrow
        @cell{ Method }
        @startcell
          Connect Method
          - #CONNECT_REPLACE replaces the current connection with the new one.
          - #CONNECT_ADD adds the new connection to the current one.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetResolution (MyPins, DSP_RESOLUTION_HR); // Required BEFORE Connect (for Multiwave only)
DSP.Connect (MyPins, DSP_TO_DUT, DSP_MODE_DIFF);
    @endcode

    @par See Also

    - Disconnect() disconnects the instrument from the specified path.
    - GetConnectMode() gets the connection mode for the current path.
    - GetConnectState() gets the connection state for the current path.
    */
    static void Connect(const PinML& Pins, const DSPConnectPathS& Path, const DSPConnectModeS& Mode);
    /** See @ref Connect() */
    static void Connect(const PinML& Pins, const DSPConnectPathS& Path, const DSPConnectModeS& Mode, const ConnectMethodS& Method);

    /**
    @par Synopsis

    - State = DSP.GetConnectState (Pins, Path);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPConnectPathS Path }
        @cell{ I }
        @stackcell7{ #DSP_TO_DUT, #DSP_TO_ABUS, #DSP_TO_COAX1, #DSP_TO_COAX2, #DSP_TO_COAX3, #DSP_ABUS_TO_DUT, #DSP_LOOPBACK }
        @stackcell3{ X,X,X }
        @stackcell4{ X,X,X,X }
        @stackcell4{ X,X,X,X }
        @stackcell7{ X, , , , , ,X}
        @stackcell3{ X,X,X }
        @stackcell5{ X,X,X,X,X}
        @stackcell5{ X,X,X,X,X}
        @stackcell7{ X, , , , , ,X}
        @stackcell7{ X,X, , , ,X,X}
        @stackcell7{ X,X, , , ,X,X}
        @stackcell7{ X, , , , , ,X}
        @stackcell7{ X, , , , , ,X}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ ConnectStateM1D State }
        @cell{ O }
        @stackcell2{ #CONNECT_ON, #CONNECT_OFF }
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
      @endrow
    @endtable

    @par Description

    Returns the connection status for the specified path.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Path }
        @startcell
          Connection path
          - #DSP_TO_DUT connects the instrument to DUT.
          - #DSP_TO_ABUS connects the instrument to the analog bus.
          - #DSP_TO_COAX1 connects the instrument to the coaxial 1 input.
            This corresponds to the "user coax" port for the HSB and
            the AUX port for the HR.
          - #DSP_TO_COAX2 connects the instrument to the coaxial 2 input.
            This corresponds to the "system coax" port for the HSB.
          - #DSP_TO_COAX3 connects the instrument to the coaxial 3 input.
            This corresponds to the "cal coax" port for the HSB.
          - #DSP_ABUS_TO_DUT bypasses the digitizer and connects the analog bus
            directly to the DUT for HSB instruments only.
          - #DSP_LOOPBACK makes internal connections when available.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Connection state
          - #CONNECT_ON
          - #CONNECT_OFF
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set
    a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
ConnectStateM1D State = DSP.GetConnectState (MyPins, DSP_TO_DUT);
if (State == CONNECT_ON)
{
  // The DSP instrument is connected to the DUT.
}
    @endcode

    @par See Also

    - Connect() connects various paths of the DSP instrument.
    - Disconnect() disconnects the DSP instrument from the specified path.
    - GetConnectMode() gets the connection mode for the current path.
    */
    static ConnectStateM GetConnectState(const PinM& Pin, const DSPConnectPathS& Path);
    /** See @ref GetConnectState() */
    static ConnectStateM1D GetConnectState(const PinML& Pins, const DSPConnectPathS& Path);

    /**
    @par Synopsis

    - Mode = DSP.GetConnectMode (Pins, Path);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPConnectPathS Path }
        @cell{ I }
        @stackcell7{ #DSP_TO_DUT, #DSP_TO_ABUS, #DSP_TO_COAX1, #DSP_TO_COAX2, #DSP_TO_COAX3, #DSP_ABUS_TO_DUT, #DSP_LOOPBACK }
        @stackcell3{ X,X,X }
        @stackcell5{ X,X,X,X, }
        @stackcell5{ X,X,X,X, }
        @stackcell7{ X, , , , , ,X}
        @stackcell3{ X,X,X }
        @stackcell5{ X,X,X,X,X}
        @stackcell5{ X,X,X,X,X}
        @stackcell7{ X, , , , , ,X}
        @stackcell7{ X,X, , , ,X,X}
        @stackcell7{ X,X, , , ,X,X}
        @stackcell7{ X, , , , , ,X}
        @stackcell7{ X, , , , , ,X}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPConnectModeM1D Mode }
        @cell{ O }
        @stackcell8{ #DSP_MODE_SE, #DSP_MODE_SE_REMOTE, #DSP_MODE_SE_SHORTED,
                     #DSP_MODE_DIFF, #DSP_MODE_DIFF_REMOTE, #DSP_MODE_DIFF_SHORTED,
                     #DSP_MODE_DIFF_AC, #DSP_MODE_PSEUDO_DIFF }
        @stackcell4{ X, , ,X}
        @stackcell7{ X, ,X,X, ,X,X}
        @stackcell7{ X, ,X,X, ,X,X}
        @stackcell5{ X, , ,X, }
        @stackcell4{ X, , ,X}
        @stackcell6{ X, ,X,X, ,X}
        @stackcell7{ X, ,X,X, ,X,X}
        @stackcell5{ X,X, ,X,X}
        @stackcell8{ X,X,X,X,X, , ,X}
        @stackcell8{ X,X,X,X,X, , ,X}
        @stackcell8{ X, , ,X, , , , }
        @stackcell8{ X, , ,X, , , , }
      @endrow
    @endtable

    @par Description

    Returns the connection mode for the specified path.
    The data returned is irrelevant if there is no connection established.

    For a chart of the supported connections, see 
    @ref DSPConnectTable "DSP.Connect() Supported Connections".
              
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Path }
        @startcell
          Connection path
          - #DSP_TO_DUT connects the instrument to DUT.
          - #DSP_TO_ABUS connects the instrument to the analog bus, see @ref UTL_SYSTEM::Connect() "SYS.Connect()".
          - #DSP_TO_COAX1 connects the instrument to the coaxial 1 input.
            This corresponds to the "user coax" port for the HSB and
            the AUX port for the HR.
          - #DSP_TO_COAX2 connects the instrument to the coaxial 2 input.
            This corresponds to the "system coax" port for the HSB.
          - #DSP_TO_COAX3 connects the instrument to the coaxial 3 input.
            This corresponds to the "cal coax" port for the HSB.
          - #DSP_ABUS_TO_DUT bypasses the digitizer and connects
            the analog bus directly to the DUT for HSB instruments only, 
            see @ref UTL_SYSTEM::Connect() "SYS.Connect()".
          - #DSP_LOOPBACK makes internal connections when available.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Connection mode
          - #DSP_MODE_SE connects the in single ended mode
          - #DSP_MODE_SE_REMOTE connects the instrument in single ended mode
            with an additional remote sense line.
          - #DSP_MODE_SE_SHORTED connects the instrument in single ended mode
            with a sense line for the external instrument (ABUS only, see 
            @ref UTL_SYSTEM::Connect() "SYS.Connect()").
          - #DSP_MODE_DIFF connects the instrument in differential mode.
          - #DSP_MODE_DIFF_REMOTE connects the instrument in differential mode
            with an additional remote sense line.
          - #DSP_MODE_DIFF_SHORTED connects the instrument in differential mode
            with a sense line for the external instrument (ABUS only, see 
            @ref UTL_SYSTEM::Connect() "SYS.Connect()").
          - #DSP_MODE_DIFF_AC connects the instrument in differential mode
            with AC coupling.
          - #DSP_MODE_PSEUDO_DIFF connects the instrument in a pseudo-differential mode.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSPConnectModeM1D Mode = DSP.GetConnectMode (MyPins, DSP_TO_DUT);
if (Mode == DSP_MODE_DIFF)
{
  // The connection mode is differential.
}
    @endcode

    @par See Also

    - Connect() connects various paths of the DSP instrument.
    - Disconnect() disconnects the DSP instrument paths previously connected.
    - GetConnectState() gets the connection state for the current path.
    */
	static DSPConnectModeM GetConnectMode(const PinM& Pin, const DSPConnectPathS& Path);
    /** See @ref GetConnectMode() */
    static DSPConnectModeM1D GetConnectMode(const PinML& Pins, const DSPConnectPathS& Path);
	
    /**
    @par Synopsis

    - DSP.SetResolution (Pins, Resolution);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPResolutionS Resolution }
        @cell{ I }
        @stackcell2{ #DSP_RESOLUTION_HR, #DSP_RESOLUTION_HS }
        @stackcell2{ X,*}
        @stackcell2{ *,X}
        @stackcell2{ *,X}
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ *,X}
        @stackcell2{ *,X}
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ *,X}
        @stackcell2{ *,X}
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Sets the instrument resolution. This call is required to select
    either HR or HS resolution path on MultiWave instrument <b> before </b>
    connecting or loading waveforms into the instrument. This call
    is ignored for X-series instruments. The default resolution is HS.
    @newline@newline
    The resolution setting for MultiWave instruments determines which
    set of overall attributes the instrument will be characterized
    with. For example, in the HR mode for the MultiWave instrument's
    digitizer, the voltage ranges and low pass filter options are
    different compared to the HS mode.
    @note For the AWGMW, the HR DAC sample clock frequency must be set to 
    25MHz or lower. When switching from #DSP_RESOLUTION_HS to 
    #DSP_RESOLUTION_HR, also select (see Select()) a waveform that uses an
    appropriate sample rate.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Resolution }
        @startcell
          Resolution choices
          - #DSP_RESOLUTION_HR selects HR resolution path on MultiWave,
            no effect on X-series instruments
          - #DSP_RESOLUTION_HS selects HS resolution path on MultiWave,
            no effect on X-series instruments
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetResolution (MyPins, DSP_RESOLUTION_HR);
    @endcode

    @par See Also

    - GetResolution() gets the resolution of the DSP instrument.
    */
	static void SetResolution(const PinML& Pins, const DSPResolutionS& Resolution);

    /**
    @par Synopsis

    - Path = DSP.GetResolution (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPResolutionM1D Resolution }
        @cell{ O }
        @stackcell2{ #DSP_RESOLUTION_HR, #DSP_RESOLUTION_HS }
        @cell{ X }
        @cell{ X }
        @stackcell2{  ,X}
        @stackcell2{ X,X}
        @cell{ X }
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{ X,X}
        @cell{ X }
        @cell{ X }
        @stackcell2{  ,X}
        @stackcell2{  ,X}
      @endrow
    @endtable

    @par Description

    Returns the previously programmed instrument resolution.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Resolution choices
          - #DSP_RESOLUTION_HR selects HR resolution path on MultiWave,
            no effect on X-series instruments
          - #DSP_RESOLUTION_HS selects HS resolution path on MultiWave,
            no effect on X-series instruments
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPResolutionM1D Resolution = DSP.GetResolution (MyPins);
if (Resolution == DSP_RESOLUTION_HR)
{
  // The DSP instrument is operating in high resolution mode.
}
    @endcode

    @par See Also

    - SetResolution() sets the resolution of the DSP instrument.
    */
    static DSPResolutionM GetResolution(const PinM& Pin);
    /** See @ref GetResolution() */
    static DSPResolutionM1D GetResolution(const PinML& Pins);
    
    /**
    @par Synopsis

    - DSP.Disconnect (Pins, Path, bool instrToMatrix = false);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPConnectPathS Path }
        @cell{ I }
        @stackcell5{ #DSP_TO_DUT, #DSP_TO_COAX1, #DSP_TO_COAX2, #DSP_TO_COAX3, #DSP_LOOPBACK }
        @stackcell2{ X,X }
        @stackcell3{ X,X,X }
        @stackcell3{ X,X,X }
        @stackcell5{ X, , , ,X}
        @stackcell2{ X,X }
        @stackcell4{ X,X,X,X}
        @stackcell4{ X,X,X,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
      @endrow
      @startrow
        @cell{ bool instrToMatrix }
        @cell{ I }
        @stackcell2{ true, false }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ ,X }
        @stackcell2{ X,X }
        @stackcell2{  ,X }
        @stackcell2{  ,X }
      @endrow
    @endtable

    @par Description

    Disconnects the specified path for the specified pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Path }
        @startcell
          Connection path
          - #DSP_TO_DUT connects the instrument to DUT.
          - #DSP_TO_COAX1 connects the instrument to the coaxial 1 input.
            This corresponds to the "user coax" port for the HSB and
            the AUX port for the HR.
          - #DSP_TO_COAX2 connects the instrument to the coaxial 2 input.
            This corresponds to the "system coax" port for the HSB.
          - #DSP_TO_COAX3 connects the instrument to the coaxial 3 input.
            This corresponds to the "cal coax" port for the HSB.
          - #DSP_LOOPBACK makes internal connections when available.
        @endcell
      @endrow
      @startrow
        @cell{ instrToMatrix }
        @startcell
          Applicable to @ref MATRIXsupport "MATRIX capable instruments", for #DSP_TO_DUT path selection.
          - true: Disconnect instrument from MATRIX without changing MATRIX-DUT connections.
          - false (default): Fully disconnect instrument channel from DUT.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.Disconnect (MyPins, DSP_TO_DUT);
    @endcode

    @par See Also

    - Connect() connects various paths of the DSP instrument.
    - GetConnectMode() gets the connection mode for the current path.
    - GetConnectState() gets the connection state for the current path.
    */
    static void Disconnect(const PinML& Pins, const DSPConnectPathS& Path, bool instrToMatrix);
    /** See @ref Disconnect() with instrToMatrix=false */
    static void Disconnect(const PinML& Pins, const DSPConnectPathS& Path);

    /**
    @par Synopsis

    - DSP.ConnectDZ (Pins, Mode);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPConnectModeS Mode }
        @cell{ I }
        @stackcell2{ #DSP_DZ_LOCAL, #DSP_DZ_REMOTE }
        @emptycell
        @stackcell2{ X,*}
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ +,X}
        @stackcell2{ X,*}
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable
    - + Connect DZ to local supported only for single-ended positive connection.
    - * Not supported but no fault will be set.          

    @par Description

    For instruments that have a separate device zero line it will establish a local or remote connection.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Connection mode
          - #DSP_DZ_LOCAL grounds DZ locally
          - #DSP_DZ_REMOTE connects DZ to the DUT.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.ConnectDZ (MyPins, DSP_DZ_REMOTE);
    @endcode

    @par See Also

    - Connect() connects various paths of the DSP instrument.
    - GetConnectMode() gets the mode of the current instrument connection.
    */
    static void ConnectDZ(const PinML& Pins, const DSPConnectDZModeS& Mode);

    /**
    @par Synopsis

    - ConnectMode = DSP.GetConnectDZMode(Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPConnectModeS Mode }
        @cell{ O }
        @stackcell2{ #DSP_DZ_LOCAL, #DSP_DZ_REMOTE }
        @emptycell
        @stackcell2{ X, }
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X, }
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    For instruments that have a separate device zero line, this
    routine returns whether it has a local or remote connection.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Connection mode
          - #DSP_DZ_LOCAL grounds DZ locally
          - #DSP_DZ_REMOTE connects DZ to the DUT.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par See Also

    - ConnectDZ() connects DZ on the DSP instrument.
    - Connect() connects various paths of the DSP instrument.
    - GetConnectMode() gets the mode of the current instrument connection.
    */

    static DSPConnectDZModeM GetConnectDZMode(const PinM& Pin);

    /** See @ref GetConnectDZMode() */
    static DSPConnectDZModeM1D GetConnectDZMode(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_SAMPLE_CLOCKS Sampling Clocks
  @{
  @ingroup DSPAPIs
  */
	// Clock Management
    /**
    @par Synopsis

    - DSP.SetClockSource (Pins, Source);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPClockSourceS Source }
        @cell{ I }
        @stackcell5{ #DSP_CLOCK_INTERNAL, #DSP_CLOCK_DUT, #DSP_CLOCK_EXTERNAL, #DSP_CLOCK_SYNCBUS, #DSP_CLOCK_AWG }
        @stackcell4{ X, , ,X}
        @stackcell5{ X, , , , }
        @emptycell
        @cell{ X }
        @stackcell4{ X, , ,X}
        @cell{ X }
        @emptycell
        @cell{ X }
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
      @endrow
    @endtable

    @par Description

    Sets the source for the sample clock. By default, the on-board
    sample clock hardware is the source for generating the sample
    clock. However, depending upon which instrument is being used,
    other sources such as a DUT line or external line can be used
    as the source for the sample clock.@newline
    To set a SyncRef based clock source, call SetClockSourceSyncRef().
    @newline@newline
    #DSP_CLOCK_AWG only applies to measure pins of DCTM and DCTM<sub>x</sub> AC functions.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Source }
        @startcell
          Clock source
          - #DSP_CLOCK_INTERNAL indicates that the sample clock will originate
            from on-board circuitry
          - #DSP_CLOCK_SYNCBUS - sample clock will originate from the SyncBus (X-Series) 
          - #DSP_CLOCK_AWG indicates that the sample clock for
            the DCTM or DCTM<sub>x</sub> AC Measure will originate from the DCTM or DCTM<sub>x</sub> AC Source.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetClockSource (MyPins, DSP_CLOCK_DUT);
    @endcode

    @par See Also

    - GetClockSource() gets the clock source.
    */
	static void SetClockSource(const PinML& Pins, const DSPClockSourceS& Source);

    /**
    @par Synopsis

    - Source = DSP.GetClockSource (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPClockSourceM1D }
        @cell{ O }
        @stackcell5{ #DSP_CLOCK_INTERNAL, #DSP_CLOCK_DUT, #DSP_CLOCK_EXTERNAL, #DSP_CLOCK_SYNCBUS, #DSP_CLOCK_AWG }
        @stackcell4{ X, , ,X}
        @cell{ X }
        @emptycell
        @cell{ X }
        @stackcell4{ X, , ,X}
        @cell{ X }
        @emptycell
        @stackcell2{ X, }
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , ,X}
        @stackcell5{ X, , , , }
        @stackcell5{ X, , , , }
      @endrow
    @endtable

    @par Description

    Gets the source for the sample clock.
    @newline
    #DSP_CLOCK_AWG only applies to measure pins of DCTM and DCTM<sub>x</sub> AC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Clock source
          - #DSP_CLOCK_INTERNAL indicates that the sample clock will originate
            from on-board circuitry
          - #DSP_CLOCK_SYNCBUS indicates that the sample clock will originate
            from a SyncBus line. This clock source type is set only through
            the SetClockSourceSyncRef() statement.
          - #DSP_CLOCK_AWG indicates that the sample clock for
            the DCTM or DCTM<sub>x</sub> AC Measure will originate from the DCTM or DCTM<sub>x</sub> AC Source.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPClockSourceM1D ClockSource = DSP.GetClockSource (MyPins);
if (ClockSource == DSP_CLOCK_DUT)
{
  // Sample clock originates from the DUT.
}
    @endcode

    @par See Also

    - SetClockSource() sets the clock source.
    */

    static DSPClockSourceM GetClockSource(const PinM& Pin);

    /** See @ref GetClockSource() */
    static DSPClockSourceM1D GetClockSource(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.SetClockReference (Pins, Reference);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPClockRefS Reference }
        @cell{ I }
        @stackcell3{ #DSP_CLOCK_REF_AUTO, #DSP_CLOCK_REF_DDS1, #DSP_CLOCK_REF_DDS2 }
        @cell{ X }
        @cell{ X }
        @emptycell
        @stackcell3{ X,X,X}
        @cell{ X }
        @cell{ X }
        @emptycell
        @stackcell3{ X,X,X}
        @cell{ X }
        @cell{ X }
        @stackcell3{ X, , }
        @stackcell3{ X, , }
      @endrow
    @endtable

    @par Description

    This method allows the clock reference to be manually set to
    DDS1 or DDS2 for the MultiWave instrument or to allow automatic
    clock reference selection.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Reference }
        @startcell
          Clock reference
          - #DSP_CLOCK_REF_AUTO indicates that the sample clock reference will
            be selected automatically by the driver.
          - #DSP_CLOCK_REF_DDS1 indicates that the sample clock reference will
            originate from the DDS1 on-board circuitry on the MultiWave instrument.
          - #DSP_CLOCK_REF_DDS2 indicates that the sample clock reference will
            originate from the DDS2 on-board circuitry on the MultiWave instrument.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetClockReference (MyPins, DSP_CLOCK_REF_DDS1);
    @endcode

    @par See Also

    - GetClockReference() - Gets the clock reference.
    */
    static void SetClockReference(const PinML& Pins, const DSPClockRefS& Reference);

    /**
    @par Synopsis

    - Reference = DSP.GetClockReference (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPClockRefM1D }
        @cell{ O }
        @stackcell4{ #DSP_CLOCK_REF_AUTO, #DSP_CLOCK_REF_DDS1, #DSP_CLOCK_REF_DDS2, #DSP_CLOCK_SYNCBUS }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @stackcell3{ X,X,X}
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @stackcell3{ X,X,X}
        @cell{ X }
        @cell{ X }
        @stackcell4{ X, , , }
        @stackcell4{ X, , , }
      @endrow
    @endtable

    @par Description

    Returns the clock reference used by the MultiWave clock generator circuitry.
    For X-series instruments, the automatic clock reference is always returned.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Clock reference
          - #DSP_CLOCK_REF_AUTO indicates that the sample clock reference will
            be selected automatically by the driver.
          - #DSP_CLOCK_REF_DDS1 indicates that the sample clock reference will
            originate from the DDS1 on-board circuitry on the MultiWave instrument.
          - #DSP_CLOCK_REF_DDS2 indicates that the sample clock reference will
            originate from the DDS2 on-board circuitry on the MultiWave instrument.
          - #DSP_CLOCK_SYNCBUS indicates that the sample clock reference will
            originate from the SyncBus. 
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPClockRefM1D ClockReference = DSP.GetClockReference (MyPins);
if (ClockReference == DSP_CLOCK_REF_DDS1)
{
  // Sample clock reference uses DDS1.
}
    @endcode

    @par See Also

    - SetClockReference() sets the clock reference.
    */

    static DSPClockRefM GetClockReference(const PinM& Pin);

    /** See @ref GetClockReference() */
    static DSPClockRefM1D GetClockReference(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.SetClockSourceSyncRef (Pins, SyncRef);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS SyncRef }
        @cell{ I }
        @cell{ A string value corresponding to entry created by the <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>. }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Sets the clock source to use the SyncBus and specifies which SyncBus line to use for clocking.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ SyncRef }
        @cell{ A sync reference string }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetClockSourceSyncRef (MyPins, "MyClockSourceLine");
    @endcode

    @par See Also

    - GetClockSourceSyncRef() gets the clock source sync bus reference.
    */
    static void SetClockSourceSyncRef(const PinML& Pins, const StringS& SyncRef);

    /**
    @par Synopsis

    - Line = DSP.GetClockSourceSyncRef (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Pin }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS SyncRef }
        @cell{ O }
        @cell{ A string value corresponding to entry created by the <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=section_PatternSetupTool">Pattern Setup Tool</a>. }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the SyncRef of the SyncBus line that was specified for use as the clock source.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A sync reference string }
      @endrow
    @endtable

    @par Context
    If the clock source was not set to #DSP_CLOCK_SYNCBUS,
    then the value returned is a blank SyncRef string.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
StringS Ref = DSP.GetClockSourceSyncRef (MyPins);
    @endcode

    @par See Also

    - SetClockSourceSyncRef() sets the clock source sync bus reference.
    */

    static StringS GetClockSourceSyncRef(const PinM& Pin);

    /** See @ref GetClockSourceSyncRef() */
    static StringS GetClockSourceSyncRef(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_GAIN Gain and Range
  @{
  @ingroup DSPAPIs
  */
	// Gain
    /**
    @par Synopsis

    - DSP.SetGain (Pins, Gain);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Gain }
        @cell{ I }
        @cell{ Gain }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ D }
        @cell{ D }
        @cell{ D }
        @cell{ D }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (A) gain type is #DSP_ANALOG_GAIN@newline
    (D) gain type is #DSP_DIGITAL_GAIN@newline
    @newline
    - DSP.SetGain (Pins, Gain, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Gain }
        @cell{ I }
        @cell{ Gain }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPGainTypeS Type }
        @cell{ I }
        @stackcell3{ #DSP_ANALOG_GAIN, #DSP_DIGITAL_GAIN, #DSP_AUTO_GAIN }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{  ,X}
        @stackcell3{ X,X,X}
        @stackcell3{ X,X,X}
        @stackcell2{  ,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Sets the output gain that is applied to the generated waveform.
    This setting is only valid for waveform generators.
    @newline@newline
    The gain is typically a value between 0 and 1. See #DSP_GAIN_TYPE for an
    explanation of #DSP_ANALOG_GAIN versus #DSP_DIGITAL_GAIN.
    @newline
    See @ref DSP_WAVE for an explanation of the use of SetRange() and SetGain().
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          The gain type to be applied, one of #DSP_GAIN_TYPE:
          - #DSP_ANALOG_GAIN - DAC span based gain.
          - #DSP_DIGITAL_GAIN - scaled waveform data based gain.
          - #DSP_AUTO_GAIN - driver uses a combination of analog and digital
             gain to achieve the programmed gain.
        @endcell
      @endrow
      @startrow
        @cell{ Gain }
        @cell{ The float value that represents the gain to be applied
               where 1.0 represents 100% of the full hardware range. }
      @endrow
    @endtable

    @par Restrictions
              
    - For the Nighthawk AWG, the #DSP_ANALOG_GAIN must be a value from 0.18 to 0.66.         
      #DSP_DIGITAL_GAIN can be any value -1.0 to 1.0. If the user wants
      a 90mV peak output, for example, the #DSP_ANALOG_GAIN could be set to
      0.18 and the #DSP_DIGITAL_GAIN set to 0.5.
      
    - For the Multiwave AWG the SetGain() should follow the Prepare(). The SetGain() requires the information specifying the range which is resolved
      by executing the Prepare() statement.     

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetGain (MyPins, 0.5, DSP_ANALOG_GAIN);
    @endcode

    @par See Also

    - GetGain() gets the AWG gain.
    - @ref DSP_WAVE - Waveform gain and range
    */
    static void SetGain(const PinML& Pins, const FloatM& Gain);
    /** See @ref SetGain() */
    static void SetGain(const PinML& Pins, const FloatM1D& Gain);
    /** See @ref SetGain() */
    static void SetGain(const PinML& Pins, const FloatM& Gain, DSPGainTypeS Type);
    /** See @ref SetGain() */
    static void SetGain(const PinML& Pins, const FloatM1D& Gain, DSPGainTypeS Type);

    /**
    @par Synopsis

    - Gain = DSP.GetGain (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPGainTypeS Type }
        @cell{ I }
        @stackcell2{ #DSP_ANALOG_GAIN, #DSP_DIGITAL_GAIN }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{  ,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @stackcell2{  ,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Gain }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the programmed gain setting.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          The gain type, see #DSP_GAIN_TYPE:
          - #DSP_ANALOG_GAIN - DAC based gain.
          - #DSP_DIGITAL_GAIN - scaled waveform data based gain.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @cell{ The float value that represents the gain to be applied
                where 1.0 represents 100% of the full hardware range. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Gain = DSP.GetGain (MyPins, DSP_ANALOG_GAIN);
    @endcode

    @par See Also

    - SetGain() sets the AWG gain.
    */
    static FloatM GetGain(const PinM& Pin, DSPGainTypeS Type);
    /** See @ref GetGain() */
    static FloatM1D GetGain(const PinML& Pins, DSPGainTypeS Type);
  /** @} */

  /** @defgroup DSP_OFFSET Offset
  @{
  @ingroup DSPAPIs
  */
	// Offset
    /**
    @par Synopsis

    - DSP.SetOffsetMode (Pins, Mode);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPOffsetModeS Mode }
        @cell{ I }
        @stackcell4{ #DSP_OFFSET_GROUND, #DSP_OFFSET_DUT, #DSP_OFFSET_DUT_REF, #DSP_OFFSET_INTERNAL }
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X, ,X}
        @stackcell2{ X, }
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @emptycell
        @stackcell4{ X,X,X,X}
        @stackcell4{ X, , ,X}
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X, ,X}
      @endrow
    @endtable

    @par Description

    Sets the differential common offset reference to be either from
    the DUT, set to ground or generated via the on-board offset
    DAC. These choices are instrument dependent. The HR instrument
    hardware doesn't support #DSP_OFFSET_GROUND and therefore it
    is emulated by setting the onboard DAC to 0V offset.
    @newline@newline
    For DCTM and DCTM<sub>x</sub> it only applies to source pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Common offset reference mode
          - #DSP_OFFSET_GROUND indicates that the offset mode voltage level is set to ground.
          - #DSP_OFFSET_DUT indicates that the offset mode voltage level will be generated by the DUT.
          - #DSP_OFFSET_DUT_REF indicates that the offset mode voltage level is the addition of the voltage level generated by the DUT and the voltage level generated on-board.
          - #DSP_OFFSET_INTERNAL indicates that the offset mode voltage level is generated on-board.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_SETUP - An attempt is made to set a common mode voltage level when the common reference mode is not defined to use the on-board offset for the specified pins.

    @par Examples

    @code
DSP.SetOffsetMode (MyPins, DSP_OFFSET_GROUND);
    @endcode

    @par See Also

    - GetOffsetMode() gets the offset mode.
    */
	static void SetOffsetMode(const PinML& Pins, const DSPOffsetModeS& Mode);

    /**
    @par Synopsis

    - Mode = DSP.GetOffsetMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPOffsetM1D }
        @cell{ O }
        @stackcell4{ #DSP_OFFSET_GROUND, #DSP_OFFSET_DUT, #DSP_OFFSET_DUT_REF, #DSP_OFFSET_INTERNAL }
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X, ,X}
        @cell{ X }
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X,X,X}
        @stackcell4{ X, , ,X}
        @stackcell4{ X, , ,X}
        @stackcell4{ X,X, ,X}
        @stackcell4{ X,X, ,X}
      @endrow
    @endtable

    @par Description

    Returns the programmed differential common offset reference mode.
    @newline
    For DCTM and DCTM<sub>x</sub> it only applies to source pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Common offset reference mode
          - #DSP_OFFSET_GROUND indicates that the offset mode voltage level is set to ground.
          - #DSP_OFFSET_DUT indicates that the offset mode voltage level will be generated by the DUT.
          - #DSP_OFFSET_DUT_REF indicates that the offset mode voltage level is the addition of the voltage level generated by the DUT and the voltage level generated on-board.
          - #DSP_OFFSET_INTERNAL indicates that the offset mode voltage level is generated on-board.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPOffsetModeM1D OffsetMode = DSP.GetOffsetMode (MyPins);
if (OffsetMode == DSP_OFFSET_DUT)
{
  // The offset voltage level will be generated by DUT.
}
    @endcode

    @par See Also

    - SetOffsetMode() sets the offset mode.
    */

    static DSPOffsetModeM GetOffsetMode(const PinM& Pin);

    /** See @ref GetOffsetMode() */
    static DSPOffsetModeM1D GetOffsetMode(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.SetCommonModeOffset (Pins, Offset);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM1D Offset }
        @cell{ I }
        @cell{ Offset voltage }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Sets the voltage level to use for the common reference when the
    common reference mode is defined to use the on-board offset
    DAC to generate a reference voltage.
    @newline@newline
    The table below depicts the valid ranges for each of the instrument types.

    @starttable
      @startrow
        @header{ Instrument }
        @header{ Valid Range }
      @endrow
      @startrow
        @cell{ AWGHR }
        @cell{ -6V to +6V }
      @endrow
      @startrow
        @cell{ AWGHSB/SWG }
        @cell{ -2.5V to +2.5V @ 50Ohm load }
      @endrow
      @startrow
        @cell{ DIGHR }
        @cell{ -6V to +6V }
      @endrow
      @startrow
        @cell{ DIGHSB }
        @cell{ -5V to +5V }
      @endrow
      @startrow
        @cell{ AWGMW (HR Path) }
        @cell{ -10V to +10V }
      @endrow
      @startrow
        @cell{ AWGMW (HS Path) }
        @cell{ -3.4V to +3.4V }
      @endrow
      @startrow
        @cell{ DCTM and DCTM<sub>x</sub> DC }
        @cell{ -11V to +11V }
      @endrow
      @startrow
        @cell{ DCTM and DCTM<sub>x</sub> AC }
        @cell{ -10V to +10V }
      @endrow
      @startrow
        @cell{ AWGPRISM and DIGPRISM }
        @cell{ -1.2V to +3.3V }
      @endrow
    @endtable
    @newline

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ Any voltage level. Driver will constrain this value to an acceptable range if needed. }
      @endrow
    @endtable
              
    @note On AWG-HR, if using both SetStaticDCOutput() and SetCommonModeOffset(),
    SetStaticDCOutput() must be executed first.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_SETUP - An attempt is made to set a common mode voltage level when the common reference mode is not defined to use the on-board offset DAC for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetCommonModeOffset (MyPins, 5.0);
    @endcode

    @par See Also

    - GeCommonModeOffset() gets the common reference offset voltage.
    */
    static void SetCommonModeOffset(const PinML& Pins, const FloatM& Offset);
    /** See @ref SetCommonModeOffset() */
    static void SetCommonModeOffset(const PinML& Pins, const FloatM1D& Offset);

    /**
    @par Synopsis

    - Offset = DSP.GetCommonModeOffset (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Offset voltage }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the voltage level used for the common reference when
    the common reference mode is defined to use the on-board offset DAC.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to source pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Returns the common reference offset voltage level for which the
               driver resolved using the original request in SetCommonModeOffset() }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM1D CMOffset = DSP.GetCommonModeOffset (MyPins);
    @endcode

    @par See Also

    - SetCommonModeOffset() sets the common reference offset voltage.
    */
    static FloatM GetCommonModeOffset(const PinM& Pin);
    /** See @ref GetCommonModeOffset() */
    static FloatM1D GetCommonModeOffset(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_PRECISION Sampling Data Precision
  @{
  @ingroup DSPAPIs
  Valid for Dig-HSB only. High precision mode is the default and
  captures data into 24 to 27 bit values. Low precision mode
  captures use 14 bit values and therefore reduce the amount
  of data transfer necessary for a capture, but at a cost of lower
  precision.
  */
	// Data Precision (HSB Only)
    /**
    @par Synopsis

    - DSP.EnableLowPrecisionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Enables low precision mode. High precision mode is the default
    and captures data into 24 to 27 bit values. Low precision mode
    captures data using 14 bit values and therefore reduces the amount of
    data transfer necessary for a capture but at a cost of lower precision.
    @newline@newline
    It's recommended to use high precision values when decimation,
    downconversion or UTP averaging is enabled as these effectively
    create higher signal resolution. For all other situations, real
    or complex, low precision mode is recommended.
    @newline@newline
    The total number of samples captured cannot exceed the sizes given below
    - Low precision real data - 16M
    - High precision real data - 8M
    - Low precision complex data - 4M
    - High precision complex data - 4M

    @note This mode is only valid for the DIGHSB instrument baseline 3 or higher hardware.
    Earlier baselines support only the low precision mode and ignore this setting.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.EnableLowPrecisionMode (MyPins);
    @endcode

    @par See Also

    - DisableLowPrecisionMode() disables low precision mode.
    - GetLowPrecisionMode() gets the low precision mode.
    */
    static void EnableLowPrecisionMode(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DisableLowPrecisionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Disables low precision mode.
    @newline
    @note See EnableLowPrecisionMode() for details.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DisableLowPrecisionMode (MyPins);
    @endcode

    @par See Also

    - EnableLowPrecisionMode() enables low precision mode.
    - GetLowPrecisionMode() gets the low precision mode.
    */
    static void DisableLowPrecisionMode(const PinML& Pins);

    /**
    @par Synopsis

    - State = DSP.GetLowPrecisionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, false if disabled }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns true if low precision mode is enabled, or false if it's
    disabled. This mode is only valid for the DIGHSB instrument
    and will return false for other digitizers.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if enabled\, false if disabled }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D LowPrecMode = DSP.GetLowPrecisionMode (MyPins);
    @endcode

    @par See Also

    - EnableLowPrecisionMode() enables low precision mode.
    - DisableLowPrecisionMode() disables low precision mode.
    */
    static BoolM GetLowPrecisionMode(const PinM& Pin);
    /** See @ref GetLowPrecisionMode() */
    static BoolM1D GetLowPrecisionMode(const PinML& Pins);
    /** @} */
    /** @addtogroup DSP_SAMPLE_CLOCKS
    @{
    @ingroup DSPAPIs
    */
    /**
    @par Synopsis

    - DSP.EnableLowSamplingMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Enables the low sampling mode of the digitizer instrument. When the
    low sampling mode is enabled, it is possible to use sample rates
    down to 763 Hz. This is disabled by default. Caution should be
    exercised when using low sampling mode because the digitizer doesn't
    have anti-alias filtering to support low sample rates. Low sample
    mode works by sampling at a higher sample rate but discards interim
    samples (point clock divider). Digitizer decimation stages and the
    associated digital filtering are bypassed in this mode.
    
    For the source instruments, this mode enables zero-order-hold on the
    output samples between clocks.

    @note This statement has no effect on Dig-HSB if the selected sample rate
    is in the optimal range of 50MHz to 105MHz.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.EnableLowSamplingMode (MyPins);
    @endcode

    @par See Also

    - DisableLowSamplingMode() disables low sampling mode.
    - GetLowSamplingMode() gets the low sampling mode.
    */
    static void EnableLowSamplingMode(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DisableLowSamplingMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Disables low sampling mode of the digitizer instrument.
    @newline
    @note See EnableLowSamplingMode() for details.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DisableLowSamplingMode (MyPins);
    @endcode

    @par See Also

    - EnableLowSamplingMode() enables low sampling mode.
    - GetLowSamplingMode() gets the low sampling mode.
    */
    static void DisableLowSamplingMode(const PinML& Pins);

    /**
    @par Synopsis

    - State = DSP.GetLowSamplingMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, false if disabled }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the low sampling mode of the instrument.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if enabled\, false if disabled }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D LowSampMode = DSP.GetLowSamplingMode (MyPins);
    @endcode

    @par See Also

    - EnableLowSamplingMode() enables low sampling mode.
    - DisableLowSamplingMode() disables low sampling mode.
    */
    static BoolM GetLowSamplingMode(const PinM& Pin);
    /** See @ref GetLowSamplingMode() */
    static BoolM1D GetLowSamplingMode(const PinML& Pins);

    /**
    @par Synopsis

    - divider = DSP.GetPointClockDivider (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @emptycell
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ * }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Point Clock Divider }
        @cell{ * }
        @cell{ X }
        @emptycell
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Returns point clock divider established when the requested sample
    rate is resolved by the driver. If an instrument does not 
    support point clock divider, a value of one will be returned.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Point Clock Divider }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D ClockDivider = DSP.GetPointClockDivider (MyPins);
    @endcode

    @par See Also

    - GetDecimationRatio() retrieves decimation ratio
    */

    static UnsignedM GetPointClockDivider(const PinM& Pin);

    /** See @ref GetPointClockDivider() */
    static UnsignedM1D GetPointClockDivider(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_UPCONV Digital Upconversion
  @{
  @ingroup DSPAPIs
  The SWG is able to source a complex IQ waveform centered on a user-specified
  carrier signal. In the frequency domain, this has the effect of
  shifting the spectral bins upwards - instead of ranging from 0Hz to the
  Nyquist, the spectral bins are now a plus and minus frequency band
  centered around the carrier signal.
  */
	// Upconversion Management (HSB only)
    /**
    @par Synopsis
    
    - DSP.EnableUpconversionMode (Pins, Carrier, QMode);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Carrier }
        @cell{ I }
        @cell{ Carrier frequency }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPQInversionM1D QMode }
        @cell{ I }
        @stackcell2{ #DSP_Q_NORMAL, #DSP_Q_INVERTED }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Enables upconversion for the HSB instrument. This upconverts
    a normal frequency complex signal into the higher frequency baseband.
    @newline@newline
    The instrument will remain in upconversion mode until a call
    is made to DisableUpconversionMode() which will return the instrument
    operation to normal mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Carrier }
        @cell{ Carrier frequency }
      @endrow
      @startrow
        @cell{ QInversion }
        @cell{ Uses normal or inverted Q signal }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.EnableUpconversionMode (MyPins, 500kHz, DSP_Q_NORMAL);
    @endcode

    @par See Also

    - DisableUpconversionMode() disables upconversion on AWG side of instrument.
    - GetUpconversionMode() returns true if upconversion is enabled, else returns false.
    - GetQInversion() returns Q inversion mode for upconversion.
    */
	static void EnableUpconversionMode(const PinML& Pins, const FloatM& Carrier, const DSPQInversionM& QInversion);
    /** See @ref EnableUpconversionMode() */
	static void EnableUpconversionMode(const PinML& Pins, const FloatM1D& Carrier, const DSPQInversionM1D& QInversion);

    /**
    @par Synopsis

    - DSP.DisableUpconversionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the instrument's operation to normal baseband mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DisableUpconversionMode (MyPins);
    @endcode

    @par See Also

    - EnableUpconversionMode() enables upconversion on AWG side of instrument.
    - GetUpconversionMode() returns true if upconversion is enabled, else returns false.
    - GetQInversion() returns Q inversion mode for upconversion.
    */
	static void DisableUpconversionMode(const PinML& Pins);

    /**
    @par Synopsis

    - Result = DSP.GetUpconversionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, else false }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns true if upconversion is enabled, otherwise returns false.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Status of upconversion }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D Result = DSP.GetUpconversionMode (MyPins);
    @endcode

    @par See Also

    - EnableUpconversionMode() enables upconversion on AWG side of instrument.
    - DisableUpconversionMode() disables upconversion on AWG side of instrument.
    - GetQInversion() returns Q inversion mode for upconversion.
    */
	static BoolM1D GetUpconversionMode(const PinML& Pins);

    /**
    @par Synopsis

    - Result = DSP.GetQInversion (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPQInversionM1D }
        @cell{ O }
        @stackcell2{ #DSP_Q_NORMAL, #DSP_Q_INVERTED }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns either #DSP_Q_INVERTED if the inverted version of the Q signal is to be used for upconversion.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Status of Q inversion }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPQInversionM1D QInv = DSP.GetQInversion (MyPins);
    @endcode

    @par See Also

    - EnableUpconversionMode() enables upconversion on AWG side of instrument.
    - DisableUpconversionMode() disables upconversion on AWG side of instrument.
    - GetUpconversionMode() returns true if upconversion is enabled, else returns false.
    */
	static DSPQInversionM1D GetQInversion(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_INTERP Interpolation
  @{
  @ingroup DSPAPIs
  Interpolation is used on the AWG-HSB and SWG to extend the range of available
  effective sample rates, by increasing the number of effective samples.
  The lower effective sample rate and larger effective sample set allows
  the higher frequency reconstruction filters to work.
  */
	// Interpolation Management (AWGHSB only)
    /**
    @par Synopsis

    - DSP.EnableInterpolationMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Enables interpolation mode on AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.EnableInterpolationMode (MyPins);
    @endcode

    @par See Also

    - DisableInterpolationMode() disables interpolation mode.
    - GetInterpolationMode() gets the interpolation mode.
    */
	static void EnableInterpolationMode(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DisableInterpolationMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Disables interpolation mode on AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DisableInterpolationMode (MyPins);
    @endcode

    @par See Also

    - EnableInterpolationMode() enables interpolation mode.
    - GetInterpolationMode() gets the interpolation mode.
    */
	static void DisableInterpolationMode(const PinML& Pins);

    /**
    @par Synopsis

    - Result = DSP.GetInterpolationMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D Value }
        @cell{ I }
        @cell{ True when extended sample clock mode is enabled }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Get the state of interpolation mode on AWGHSB/SWG. For other AWG instruments, this statement will always return false.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True when extended sample clock mode is enabled }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D InterpMode = DSP.GetInterpolationMode (MyPins);
    @endcode

    @par See Also

    - EnableInterpolationMode() enables interpolation mode.
    - DisableInterpolationMode() disables interpolation mode.
    */
	static BoolM1D GetInterpolationMode(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.SetInterpolationRatio (Waveform, Ratio);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform Name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D Ratio }
        @cell{ I }
        @cell{ Interpolation ratio }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Allows explicit setting of the interpolation ratio to be used
    when sampling. Normally, this is done by the driver using the
    effective sample rate from a call to SetSampleRate(). However,
    this method allows an explicit setting of the interpolation
    to be performed upon sampling. This command allows the user to 
    alter the waveform while it is running.
    @newline
    @note This call is only valid for AWGHSB/SWG instruments.
    
    If the interpolation ratio is not specified in the waveform,
    LoadWaveform() figures out the necessary hardware and software
    interpolation ratio using the SampleRate.
    
    If the interpolation ratio is specified in the waveform,
    LoadWaveform() figures out the necessary hardware and software
    interpolation ratio using the SampleRate. On Prepare(), the
    interpolation ratio in the driver is set to the user-specified
    ratio. With a modified interpolation ratio, the effective wave
    playback is also adjusted.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Name of the waveform. }
      @endrow
      @startrow
        @cell{ Ratio }
        @cell{ Interpolation ratio }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetInterpolationRatio (StringS("wave1"), 2);
    @endcode

    @par See Also

    - GetInterpolationRatio() gets the interpolation ratio for upconversion.
    */
        static void SetInterpolationRatio(const StringS& Waveform, const UnsignedM& Ratio);
    /**
    @par Synopsis

    - Ratio = DSP.GetInterpolationRatio (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Interpolation ratio }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns interpolation ratio established via SetInterpolationRatio().
    Instruments that don't support this interface return 1.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Interpolation ratio }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D Ratio = DSP.GetInterpolationRatio (MyPins);
    @endcode

    @par See Also

    - SetInterpolationRatio() sets the interpolation ratio for upconversion.
    */
    static UnsignedM GetInterpolationRatio(const PinM& Pin);
    /** See @ref GetInterpolationRatio() */
    static UnsignedM1D GetInterpolationRatio(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_DOWNCONV Digital Downconversion
  @{
  @ingroup DSPAPIs
  The Dig-HSB can perform a digital downconversion
  of a higher frequency complex signal to the base band.
  */
	// Downconversion Management (HSB only)
    /**
    @par Synopsis

    - DSP.EnableDownconversionMode (Pins, Carrier, IF);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Carrier }
        @cell{ I }
        @cell{ Carrier frequency }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D IF }
        @cell{ I }
        @cell{ Intermodulation Frequency }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Enables downconversion for the HSB instrument. This converts
    a higher frequency complex signal into the normal capture baseband.
    The carrier frequency and the IF (Intermodulation Frequency) define
    the LO (local oscillator) frequency for downconversion using
    the relationship LO = carrier - IF. All captured data is complex,
    meaning real/complex interleaved pairs when read.
    @newline@newline
    The digitizer will remain in downconversion mode until
    the DisableDownconversionMode() function is called which will return
    the digitizer operation to normal baseband capture mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Carrier }
        @cell{ Carrier frequency }
      @endrow
      @startrow
        @cell{ IF }
        @cell{ Intermodulation Frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.EnableDownconversionMode (MyPins, 200e6, 13e6);
    @endcode

    @par See Also

    - DisableDownconversionMode() disables downconversion on AWG side of instrument.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    - GetIF() returns the Intermodulation Frequency used in downconversion.
    */
	static void EnableDownconversionMode(const PinML& Pins, const FloatM& Carrier, const FloatM& IF);
    /** See @ref EnableDownconversionMode() */
	static void EnableDownconversionMode(const PinML& Pins, const FloatM1D& Carrier, const FloatM1D& IF);

    /**
    @par Synopsis

    - DSP.DisableDownconversionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the digitizer operation to normal baseband capture mode.
    In this mode, only real data is captured instead of the complex
    data associated with downconversion.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DisableDownconversionMode (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion on AWG side of instrument.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    - GetIF() returns the Intermodulation Frequency used in downconversion.
    */
	static void DisableDownconversionMode(const PinML& Pins);

    /**
    @par Synopsis

    - Result = DSP.GetDownconversionMode (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, else false }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns true if downconversion is enabled, otherwise returns false.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Status of downconversion }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D DownConvMode = DSP.GetDownconversionMode (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion.
    - DisableDownconversionMode() disables downconversion.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    - GetIF() returns the Intermodulation Frequency used in downconversion.
    */
	static BoolM1D GetDownconversionMode(const PinML& Pins);

    /** @} */
    /** @addtogroup DSP_SAMPLE_CLOCKS
    @{
    @ingroup DSPAPIs
    */
    /**
    @par Synopsis

    - DSP.SetDecimationRatio (Waveform, Ratio);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform Name }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D Ratio }
        @cell{ I }
        @cell{ Decimation Ratio }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Allows explicit setting of the decimation ratio to be used
    when sampling. Normally, this is done by the driver using the
    effective sample rate from a call to SetSampleRate(). However,
    this method allows an explicit setting of the decimation 
    to be performed upon sampling. 

    - For Dig-HSB, there are 4 filtered hardware decimation stages, and 
      decimation values can be 1, 2, 4, 8, or 16. Higher power-of-2
      values up to 65536 can be programmed, and the driver implements
      them by using the point-clock divider. The point-clock divider
      works by saving only every <i>n</i><sup>th</sup> sample. The
      point-clock divider is unfiltered decimation; users should be
      aware signals and noise will alias as samples are discarded. The
      decimation behavior is modified if EnableLowSamplingMode() is
      used; in this case, the decimation stages are bypassed and only
      point-clock divider is used to lower the effective sample rate, so
      there is no anti-alias filtering.

    - For Nighthawk, there are 8 decimation stages, and decimation
	  values can be powers of 2 up to 256.

    - For DIGPRISM, the decimation ratio gets automatically computed based on
      the user supplied sample rate using SetSampleRate() API.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Name of the waveform }
      @endrow
      @startrow
        @cell{ Ratio }
        @cell{ Decimation ratio }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetDecimationRatio (StringS("wave1"), 2);
    @endcode

    @par See Also

    - GetDecimationRatio() gets the interpolation ratio for upconversion.
    - EnableLowSamplingMode() sets the digitizer to not use decimation.  
    */

    static void SetDecimationRatio(const StringS& Waveform, const UnsignedM& Ratio);
	
    /**
    @par Synopsis

    - Ratio = DSP.GetDecimationRatio (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Decimation ratio }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Returns decimation ratio established when the requested sample
    rate is resolved by the driver. For cases where 
    decimation is not being employed, or an instrument does not 
    support decimation, a value of one will be returned.
    - For the Dig-HSB, returned values can be 1, 2, 4, 8, or 16.
    - For the Multiwave, returned values can be 1, 8, 16, 32, 64, 128, or 256.
    - For the Nighthawk, returned values can be up to 256.
    - For the PRISM, returned values can be 1, 2, 4, 8, 16, 32, 64, 128, or 256.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Decimation ratio }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
UnsignedM1D DecRatio = DSP.GetDecimationRatio (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion.
    - DisableDownconversionMode() disables downconversion.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    */
    static UnsignedM GetDecimationRatio(const PinM& Pin);
    /** See @ref GetDecimationRatio() */
    static UnsignedM1D GetDecimationRatio(const PinML& Pins);
  /** @} */


  /** @addtogroup DSP_DOWNCONV
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - Carrier = DSP.GetCarrier (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Carrier frequency }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns carrier frequency from previous call to EnableDownconversionMode() or EnableUpconversionMode().

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Carrier frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Carrier = DSP.GetCarrier (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion.
    - EnableUpconversionMode() enables upconversion.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    - GetIF() returns the Intermodulation Frequency used in downconversion.
    */
    static FloatM GetCarrier(const PinM& Pin);
    /** See @ref GetCarrier() */
    static FloatM1D GetCarrier(const PinML& Pins);
	
    /**
    @par Synopsis

    - LO = DSP.GetLOFrequency (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Local oscillator frequency }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the LO frequency (local oscillator frequency) specified in a
    previous call to EnableDownconversionMode() or EnableUpconversionMode().

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Local oscillator frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D LO = DSP.GetLOFrequency (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion.
    - DisableDownconversionMode() disables downconversion.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetIF() returns the Intermodulation Frequency used in downconversion.
    */

    static FloatM GetLOFrequency(const PinM& Pin);

    /** See @ref GetLOFrequency() */
    static FloatM1D GetLOFrequency(const PinML& Pins);
	
    /**
    @par Synopsis

    - IF = DSP.GetIF (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Intermodulation Frequency }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Returns the IF (Intermodulation Frequency) specified in a previous call to EnableDownconversionMode().

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Intermodulation Frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D IF = DSP.GetIF (MyPins);
    @endcode

    @par See Also

    - EnableDownconversionMode() enables downconversion.
    - DisableDownconversionMode() disables downconversion.
    - GetDownconversionMode() returns true if downconversion is enabled, else false.
    - GetCarrier() returns the carrier frequency used in downconversion.
    - GetLOFrequency() returns the local oscillator frequency used in downconversion.
    - GetDecimationRatio() returns the decimation ratio used by driver.
    */
    static FloatM GetIF(const PinM& Pin);
    /** See @ref GetIF() */
    static FloatM1D GetIF(const PinML& Pins);
  /** @} */

	// Trigger Management
  /** @defgroup DSP_TRIGGER Triggers
  @{
  @ingroup DSPAPIs
          
    @par Trigger Precautions
          
    Never provide more triggers than are expected by the instrument. For
    example, the instrument is expecting only a single trigger event
    when a START, STOP, or GATE trigger is selected.  Multiple trigger
    events are expected when a STEP or NEXT trigger is selected.
    Providing unexpected triggers or violating the trigger bus timing
    may cause the instruments to not function properly.

    Note also that cage-to-cage delays may apply depending on the tester
    architecture.

    In the case of a pattern trigger, the trigger event may be
    recognized at a later time depending on when the following sync
    clock cycle occurs and the rate of that clock (A0). The sync clock
    can be synchronized with T0 using the I microinstruction.

    An armed instrument can see false trigger events during trigger
    disconnect or initialization statements, which may then start an
    unintended measurement; until the unintended measurement is
    complete, the instrument may not be responsive to following setup
    commands of the test, effectively getting out of sync with its
    driver.
  */

    /**
    @par Synopsis
    
    - DSP.ConnectTrigger (Pins, Type, Count, Period);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell5{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER,
                     #DSP_TRIGGER_AWG_START}
        @emptycell
        @emptycell
        @stackcell5{X, ,X,X,X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ ,D}
        @stackcell2{ ,D}
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS Count }
        @cell{ I }
        @cell{ Number of triggers }
        @emptycell
        @emptycell
        @cell{*}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatS Period }
        @cell{ I }
        @cell{ Time between triggers in seconds }
        @emptycell
        @emptycell
        @cell{*}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable
    (D) DC function only@newline
    (*) Not supported, but no fault will be set.@newline

    @par Description

    Connects a trigger of specified type, using the internal
    triggers, for all pins specified. Only applies to pins of Nighthawk 
    digitizer or DCTM and DCTM<sub>x</sub> DC function. The trigger event is set to #DSP_TRIGGER_RISING.
              
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(),
            each sample will be clocked in and digitized
            whenever the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_ENVELOPE_DETECTOR - used in DIGNH to trigger on RSSI detector within the Nighthawk FPGA (One per channel)
          - #DSP_TRIGGER_START_TOGETHER - used in DIGNH to trigger specified channels on single DUT signal (DUT_A)
          - #DSP_TRIGGER_AWG_START - used in DIGNH to trigger specified channels on AWGNH Start
        @endcell
      @endrow
      @startrow
        @cell{ Count }
        @cell{ The number of triggers to be generated. If Type is 
               #DSP_TRIGGER_STEP and Count is set to 0, step triggers
               are generated continuously. Ignored and can be omitted for Nighthawk. }
      @endrow
      @startrow
        @cell{ Period }
        @cell{ The period in seconds between each trigger. Ignored and can be omitted for Nighthawk. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set  a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.ConnectTrigger (MyDCTMPins, DSP_TRIGGER_STEP, 1024, 20us);
    @endcode

    @par See Also

    - ConnectDUTTrigger() - connects a trigger to DUT.
    - DisconnectTrigger() - disconnects a trigger.
    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Sets pins to listen to a SyncRef trigger.
    - GetTriggerConnectState() - returns true if trigger of a specified type is connected.
    - GetTriggerSource() - gets the source for a specified trigger type.
    - GetTriggerEvent() - gets the trigger event for a specified type.
    - GetTriggerSyncRef() - gets the sync ref string for trigger of a specified type.
    */
  static void ConnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const UnsignedS& Count=0, const FloatS& Period=0);
    /**
    @par Synopsis
    
    - DSP.ConnectTrigger(Pins, Type, SyncRef, Event);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell7{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                     #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2,  
                     #DSP_TRIGGER_LOOP}
        @stackcell2{ X, }
        @stackcell7{ X,X, , , , , X}
        @emptycell
        @stackcell2{ X, }
        @stackcell6{ X, , , ,X,X}
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell7{ X, , ,X, , , }
        @stackcell7{ X, , ,X, , , }
      @endrow
      @startrow
        @cell{ StringS SyncRef }
        @cell{ I }
        @cell{ SyncRef used for above trigger mode }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerEventS Event }
        @cell{ I }
        @stackcell5{ #DSP_TRIGGER_HIGH, #DSP_TRIGGER_LOW, #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING, #DSP_TRIGGER_ANY_EDGE }
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
        @emptycell
        @stackcell5{ X,X,X,X,X}
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
        @emptycell
        @stackcell5{ X,X,X,X,X}
        @stackcell3{  , ,X}
        @stackcell3{  , ,X}
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description
              
    This statement connects the specified trigger of the pins to be
    driven by the specified Sync Reference. The pins must be set up as
    SyncRef destination pins in the SyncTable. If the Type is 
    #DSP_TRIGGER_MARKER_1 or #DSP_TRIGGER_MARKER_2, the pins are set to
    drive the SyncRef, and the pins must be set as SyncRef source pins
    in the SyncTable.

    For more on SyncTables and SyncRefs, see 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Digital_Tools&topic=subsection_SyncTable">PatternSetup Tool SyncTable and SyncRefs</a>.
    For information on trigger hardware, including restrictions and limitations, see
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Diamond_Triggers&topic=section_Triggers">Triggers</a>.

    By default, no triggering is done and start is immediate (i.e.
    an instrument will immediately capture data (or start a waveform / sequence)
    on the call to Start). When a trigger is defined, it can be
    a start trigger which causes the Start() command to wait until
    a pulse arrives on the SyncRef line associated with the start
    trigger, or a step trigger which will receive samples synchronized
    to a step trigger pulse.@newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.@newline
    For Nighthawk, see ConnectTrigger().
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(),
            each sample will be clocked in and digitized
            whenever the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_MARKER_1 or #DSP_TRIGGER_MARKER_2 sets up an AWG to
            drive the SyncBus with the marker data.
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.

        @endcell
      @endrow
      @startrow
        @cell{ SyncRef }
        @cell{ Any valid sync ref string }
      @endrow
      @startrow
        @cell{ Event }
        @startcell
          Triggering event
          - #DSP_TRIGGER_HIGH indicates that when a high of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_LOW indicates that when a low of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_RISING indicates that when a rising edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_FALLING indicates that when a falling edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_ANY_EDGE indicates that when either a rising or falling
            edge of the trigger signal is detected,
            that triggering will occur on the digitizer
        @endcell
      @endrow
    @endtable

    @par Errors
    
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set  a parameter to a value that is not valid for the specified pins.

    @par Examples
    
    @code
DSP.ConnectTrigger (MyPins, DSP_TRIGGER_START, "MyTrigger", DSP_TRIGGER_HIGH);
    @endcode

    @par See Also
            
    - ConnectDUTTrigger() connects a trigger to DUT.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerConnectState() returns true if trigger of a specified type is connected.
    - GetTriggerSource() gets the source for a specified trigger type.
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */
  static void ConnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const StringS& SyncRef, const DSPTriggerEventS& Event=DSP_TRIGGER_RISING);

    /**
    @par Synopsis
    
    - DSP.ConnectDUTTrigger (Pins, Type, Event);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell2{ #DSP_TRIGGER_START, #DSP_TRIGGER_START_TOGETHER}
        @emptycell
        @emptycell
        @stackcell2{ X, X }
        @stackcell2{ X, }
        @emptycell
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ X, }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerEventS Event }
        @cell{ I }
        @stackcell5{ #DSP_TRIGGER_HIGH, #DSP_TRIGGER_LOW, #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING, #DSP_TRIGGER_ANY_EDGE }
        @emptycell
        @emptycell
        @stackcell5{  , ,X,X, }
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @emptycell
        @stackcell5{  , ,X,X, }
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Connects a trigger of specified type, using the DUT as the trigger source,
    for all pins specified.
                
    For Nighthawk, the DUT trigger sources are input signals from the
    DUT board to  the Nighthawk. There is a trigger input per digitizer
    channel, and one for the Nighthawk AWG.
      
    By default, no triggering is done and start is immediate (i.e.
    an instrument will immediately capture data (or start a waveform / sequence)
    on the call to Start(). When a trigger is defined, it is
    a start trigger which causes the Start() command to wait until
    a pulse arrives on the DUT line associated with the start trigger.
    @newline@newline
    @note This is only valid for the MultiWave and Nighthawk instruments.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_START_TOGETHER - used in DIGNH to trigger specified channels on single DUT signal (DUT_A)
        @endcell
      @endrow
      @startrow
        @cell{ Event }
        @startcell
          Triggering event
          - #DSP_TRIGGER_HIGH indicates that when a high of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_LOW indicates that when a low of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_RISING indicates that when a rising edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_FALLING indicates that when a falling edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_ANY_EDGE indicates that when either a rising or falling
            edge of the trigger signal is detected,
            that triggering will occur on the digitizer
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.ConnectDUTTrigger (MyPins, DSP_TRIGGER_START, DSP_TRIGGER_HIGH);
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerConnectState() returns true if trigger of a specified type is connected.
    - GetTriggerSource() gets the source for a specified trigger type.
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */
	static void ConnectDUTTrigger(const PinML& Pins, const DSPTriggerTypeS& Type, const DSPTriggerEventS& Event);


     /**
      @par Synopsis
      
      - DSP.SetEnvelopeTriggerLevel(Pins, ThresholdLevelInVolts, EnvelopeFilterParam, Event, FilterTypeFrequency);
      
      @starttable
        @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
        @endrow
        @startrow
           @cell{ PinML Pins }
           @cell{ I }
           @cell{ Pins }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatM ThresholdLevelInVolts }
           @cell{ I }
           @cell{ }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ FloatS EnvelopeFilterParam }
           @cell{ I }
           @cell{ }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ DSPTriggerEventS& TriggerEvent }
           @cell{ I }
           @stackcell5{ #DSP_TRIGGER_HIGH, #DSP_TRIGGER_LOW, #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING, #DSP_TRIGGER_ANY_EDGE }
           @emptycell
           @emptycell
           @stackcell4{ ,,X,X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
        @startrow
           @cell{ BoolS FilterTypeFrequency }
           @cell{ I }
           @cell{ }
           @emptycell
           @emptycell
           @cell{ X }
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
           @emptycell
        @endrow
      @endtable

      @par Description
                
      Sets the levels used by the Nighthawk envelope detection trigger.
      When the signal envelope exceeds the specified threshold level, the trigger
      fires.

      @starttable
        @startrow
           @header{ Argument }
           @header{ Description }
        @endrow
        @startrow
           @cell{ Pins }
           @cell{ Pins }
        @endrow
        @startrow
           @cell{ ThresholdLevelInVolts }
           @cell{ Specifies the envelope detector trigger threshold. }
        @endrow
        @startrow
           @cell{ EnvelopeFilterParam }
           @cell{ Specifies the envelope trigger filter parameter as either a bandwidth or a time, as determined by 
                  the FilterTypeFrequency boolean. }
        @endrow
        @startrow
           @cell{TriggerEvent }
           @cell{ #DSP_TRIGGER_RISING or #DSP_TRIGGER_FALLING}
        @endrow
        @startrow
           @cell{ FilterTypeFrequency }
           @cell{ If true, the filter parameter is a bandwidth in Hz.
                  If false, the filter parameter is a time in seconds. }
        @endrow
      @endtable

      @par Errors

      - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

      @par Examples

      @code
DSP.SetEnvelopeTriggerLevel(MyMsrPins, 10mV, 100MHz, DSP_TRIGGER_RISING, true);
      @endcode

      @par See Also

      - SetTriggerDelay() - set the trigger delay
      - DisconnectTrigger() - Disconnect from the trigger.
      */
    static void SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInVolts, const FloatS& EnvelopeFilterParam,
                                         const DSPTriggerEventS& Event, const BoolS& FilterTypeFrequency);
    /**
    @par Synopsis

    - Type = DSP.GetTriggerConnectState (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell7{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                     #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2, 
                     #DSP_TRIGGER_LOOP}
        @stackcell2{ X, }
        @stackcell7{ X,X, , , , , X}
        @stackcell2{ X, }
        @stackcell2{ X, }
        @stackcell6{ X, , , ,X,X}
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell7{ X, , ,X, , , }
        @stackcell7{ X, , ,X, , , }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ ConnectStateM1D }
        @cell{ O }
        @cell{ #CONNECT_ON if type has a connection\, else #CONNECT_OFF }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description

    Returns #CONNECT_ON if the trigger of specified type is currently connected,
    else returns #CONNECT_OFF.
    @newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(),
            each sample will be clocked in and digitized whenever the
            appropriate trigger signal appears at the source specified
            in the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Returns #CONNECT_ON if the trigger of specified type is currently connected\, else returns #CONNECT_OFF. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
ConnectStateM1D IsConnected = DSP.GetTriggerConnectState (MyPins, DSP_TRIGGER_START);
if (IsConnected == CONNECT_ON)
{
  // Start triggering is connected.
}
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - ConnectDUTTrigger() connects a trigger to DUT.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerSource() gets the source of the trigger connection (trigger bus or DUT).
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */
    static ConnectStateM GetTriggerConnectState(const PinM& Pin, const DSPTriggerTypeS& Type);
    /** See @ref GetTriggerConnectState() */
    static ConnectStateM1D GetTriggerConnectState(const PinML& Pins, const DSPTriggerTypeS& Type);

    /**
    @par Synopsis

    - Source = DSP.GetTriggerSource (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell7{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                     #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2,
                     #DSP_TRIGGER_LOOP}
        @stackcell2{ X, }
        @stackcell7{ X,X, , , , , X}
        @stackcell2{X,  }
        @stackcell2{ X, }
        @stackcell6{ X, , , ,X,X}
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell7{ X, , ,X, , , }
        @stackcell7{ X, , ,X, , , }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerSourceM1D }
        @cell{ O }
        @stackcell3{ #DSP_TRIGGER_SYNCBUS, #DSP_TRIGGER_DUT, #DSP_TRIGGER_INTERNAL }
        @cell{ X }
        @cell{ X }
        @stackcell3{ ,X,X }
        @stackcell2{ X,X}
        @cell{ X }
        @cell{ X }
        @emptycell
        @stackcell2{ X,X }
        @stackcell3{ X, ,D}
        @stackcell3{ X, ,D}
        @stackcell3{ X, , }
        @stackcell3{ X, , }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description

    Returns the source of the specified connected trigger.
    Return value is undefined if no trigger is connected for this trigger type.
    @newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(),
            each sample will be clocked in and digitized whenever the
            appropriate trigger signal appears at the source specified in
            the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Triggering source
          - #DSP_TRIGGER_SYNCBUS indicates that
            the trigger signal will originate from the trigger bus or SyncBus (X-Series).
          - #DSP_TRIGGER_DUT indicates that
            the trigger signal will originate from the DUT.
          - #DSP_TRIGGER_INTERNAL indicates that the triggers signal will
            originate from inside the instrument.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPTriggerSourceM1D TrigSource = DSP.GetTriggerSource (MyPins, DSP_TRIGGER_STOP);
if (TrigSource == DSP_TRIGGER_DUT)
{
  // The stop trigger is being sourced from DUT.
}
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - ConnectDUTTrigger() connects a trigger to DUT.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerConnectState() returns true if trigger of a specified type is connected.
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */
    static DSPTriggerSourceM GetTriggerSource(const PinM& Pin, const DSPTriggerTypeS& Type);
    /** See @ref GetTriggerSource() */
    static DSPTriggerSourceM1D GetTriggerSource(const PinML& Pins, const DSPTriggerTypeS& Type);

    /**
    @par Synopsis

    - Event = DSP.GetTriggerEvent (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell7{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                     #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2,
                     #DSP_TRIGGER_LOOP}
        @stackcell2{ X, }
        @stackcell7{ X,X, , , , , X}
        @stackcell2{ X, }
        @stackcell2{ X, }
        @stackcell6{ X, , , ,X,X}
        @stackcell5{ X,X,X,X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell7{ X, , ,X, , , }
        @stackcell7{ X, , ,X, , , }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerEventM1D }
        @cell{ O }
        @stackcell5{ #DSP_TRIGGER_HIGH, #DSP_TRIGGER_LOW, #DSP_TRIGGER_RISING, #DSP_TRIGGER_FALLING, #DSP_TRIGGER_ANY_EDGE }
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
        @stackcell5{ X,X,X,X,X}
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
        @emptycell
        @stackcell5{ X,X,X,X,X}
        @stackcell3{  , ,X}
        @stackcell3{  , ,X}
        @stackcell5{  , ,X, , }
        @stackcell5{  , ,X, , }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description

    Returns the triggering event of the instrument for the specified pins.
    @newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(), each sample
            will be clocked in and digitized whenever the appropriate trigger
            signal appears at the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.
          - #DSP_TRIGGER_ENVELOPE_DETECTOR - used in DIGNH to trigger on RSSI detector within the Nighthawk FPGA (One per channel)
          - #DSP_TRIGGER_START_TOGETHER - used in DIGNH to trigger specified channels on single DUT signal (DUT_A)
          - #DSP_TRIGGER_AWG_START - used in DIGNH to trigger specified channels on AWGNH Start
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Triggering event
          - #DSP_TRIGGER_HIGH indicates that when a high of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_LOW indicates that when a low of the trigger signal is
            detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_RISING indicates that when a rising edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_FALLING indicates that when a falling edge of the trigger
            signal is detected, that triggering will occur on the digitizer
          - #DSP_TRIGGER_ANY_EDGE indicates that when either a rising or falling
            edge of the trigger signal is detected,
            that triggering will occur on the digitizer
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPTriggerEventM1D Event = DSP.GetTriggerEvent (MyPins, DSP_TRIGGER_STOP);
if (Event == DSP_TRIGGER_RISING)
{
  // Triggering occurs on rising edge.
}
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - ConnectDUTTrigger() connects a trigger to DUT.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerSource() gets the source of the trigger connection (trigger bus or DUT).
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */

    static DSPTriggerEventM GetTriggerEvent(const PinM& Pin, const DSPTriggerTypeS& Type);

    /** See @ref GetTriggerEvent() */
    static DSPTriggerEventM1D GetTriggerEvent(const PinML& Pins, const DSPTriggerTypeS& Type);

    /**
    @par Synopsis

    - SyncRef = DSP.GetTriggerSyncRef (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell5{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, #DSP_TRIGGER_LOOP }
        @stackcell2{ X, }
        @stackcell5{ X,X, , , X }
        @emptycell
        @stackcell2{ X, }
        @stackcell3{ X, , }
        @stackcell4{ X,X,X,X}
        @emptycell
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell5{ X, , ,X, }
        @stackcell5{ X, , ,X, }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ Sync ref }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description

    Returns the sync ref for the specified trigger type. Return  
    value is undefined if no trigger is connected for this type 
    or if the trigger of this type is a DUT based trigger.
    @newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(), each sample
            will be clocked in and digitized whenever the appropriate trigger
            signal appears at the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Sync ref string }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
StringM1D SyncRef = DSP.GetTriggerSyncRef (MyPins, DSP_TRIGGER_STOP);
if (SyncRef == "MyTriggerRef")
{
  // Stop trigger uses the "MyTriggerRef" sync ref string
}
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - ConnectDUTTrigger() connects a trigger to DUT.
    - DisconnectTrigger() disconnects a trigger.
    - GetTriggerConnectState() returns true if trigger of a specified type is connected.
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSource() gets the source for a specified trigger type.
    */
    static StringM GetTriggerSyncRef(const PinM& Pin, const DSPTriggerTypeS& Type);
    /** See @ref GetTriggerSyncRef() */
    static StringM1D GetTriggerSyncRef(const PinML& Pins, const DSPTriggerTypeS& Type);

    /**
    @par Synopsis

    - DSP.DisconnectTrigger (Pins, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS Type }
        @cell{ I }
        @stackcell10{ #DSP_TRIGGER_START, #DSP_TRIGGER_STEP, 
                     #DSP_TRIGGER_STOP, #DSP_TRIGGER_NEXT, 
                     #DSP_TRIGGER_MARKER_1, #DSP_TRIGGER_MARKER_2,
                     #DSP_TRIGGER_LOOP,
                     #DSP_TRIGGER_ENVELOPE_DETECTOR, #DSP_TRIGGER_START_TOGETHER,
                     #DSP_TRIGGER_AWG_START}
        @stackcell2{ X, }
        @stackcell7{ X,X, , , , , X}
        @stackcell10{X, , , , , , ,X,X,X }
        @stackcell2{ X, }
        @stackcell6{ X, , , ,X,X}
        @stackcell5{ X,X,X,X,X}
        @stackcell2{ X, }
        @stackcell2{ X, }
        @stackcell2{ A,D}
        @stackcell2{ A,D}
        @stackcell10{X, , ,X, , , , , , }
        @stackcell10{X, , ,X, , , , , , }
      @endrow
    @endtable
    (A) AC function only@newline
    (D) DC function only@newline

    @par Description

    Disconnects a previously connected trigger of specified type for passed pins.
    @newline
    For DCTM and DCTM<sub>x</sub>, start trigger only applies to AC function and step trigger only
    applies to DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Trigger type
          - #DSP_TRIGGER_START indicates that upon calling Start(),
            capture will wait until the appropriate trigger signal appears at
            the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STEP indicates that upon calling Start(), each sample
            will be clocked in and digitized whenever the appropriate trigger
            signal appears at the source specified in the trigger connect statement.
          - #DSP_TRIGGER_STOP indicates that upon calling Stop() the instrument
            will stop only after the trigger is received.
          - #DSP_TRIGGER_NEXT is used to jump from one wavelet to another in a sequence
          - #DSP_TRIGGER_LOOP is used in Dig-HSB for looped measure.
          - #DSP_TRIGGER_ENVELOPE_DETECTOR - used in DIGNH to trigger on RSSI detector within the Nighthawk FPGA (One per channel)
          - #DSP_TRIGGER_START_TOGETHER - used in DIGNH to trigger specified channels on single DUT signal (DUT_A)
          - #DSP_TRIGGER_AWG_START - used in DIGNH to trigger specified channels on AWGNH Start
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DisconnectTrigger (MyPins, DSP_TRIGGER_START);
    @endcode

    @par See Also

    - @ref ConnectTrigger(const PinML&, const DSPTriggerTypeS&, const StringS&, const DSPTriggerEventS&) "ConnectTrigger()" - Connects pins to listen to a SyncRef trigger.
    - ConnectDUTTrigger() connects a trigger to DUT.
    - GetTriggerConnectState() returns true if trigger of a specified type is connected.
    - GetTriggerSource() gets the source for a specified trigger type.
    - GetTriggerEvent() gets the trigger event for a specified type.
    - GetTriggerSyncRef() gets the sync ref string for trigger of a specified type.
    */
	static void DisconnectTrigger(const PinML& pins, const DSPTriggerTypeS& Type);

    /**
    @par Synopsis

    - DSP.SetTriggerDelay (Pins, Delay);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatS Delay }
        @cell{ I }
        @cell{ Delay in seconds }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    This statement sets the measure trigger delay. After each capture trigger
    the specified amount of time will pass before the capture actually starts.
    @newline
    Only applies to measure pins of DCTM, DCTM<sub>x</sub>, and Nighthawk Digitizer.
              
    For the Nighthawk Digitizer, the range of legal delay values is
      +/-255 * sample period.

    For the DCTM and DCTM<sub>x</sub>, the range of legal delay values is
    0s to 10s with 30ns resolution.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Delay }
        @cell{ A delay value in seconds. Positive only for DCTM and DCTM<sub>x</sub>. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetTriggerDelay (MyPins, 5e-6);
    @endcode

    @par See Also

    - GetTriggerDelay() gets the trigger delay value.
    */
    static void SetTriggerDelay(const PinML& Pins, const FloatS& Delay);

    /**
    @par Synopsis

    - DSP.SetTriggerDelay(Pins, TriggerType, Delay);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS TriggerType }
        @cell{ I }
        @stackcell4{ #DSP_TRIGGER_START, #DSP_TRIGGER_ENVELOPE_DETECTOR, 
                      #DSP_TRIGGER_START_TOGETHER, #DSP_TRIGGER_AWG_START}
        @emptycell
        @emptycell
        @stackcell4{ X,X,X,X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Delay }
        @cell{ I }
        @cell{ Time in seconds }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement sets the trigger delay or pre-trigger value for a specific type of trigger, for a pin list. 
    
    For positive delay values, after each capture trigger condition has been satisfied
    the specified amount of time will pass before the capture actually starts for that pin. 
    
    For negative delay values, data will be stored for the specified interval prior to the trigger 
    condition being satisfied for that pin.
    
    A unique delay value can be programmed for each pin in the pin list.
    @newline
    Only applies to measure pins of the Nighthawk Digitizer. 
    All trigger types in Nighthawk share the same delay value for a specified pin.
    The range of legal delay values is +/-255 * sample period, the resolution
    is one sample period.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ TriggerType }
        @cell{ One of #DSP_TRIGGER_TYPE:
                  - #DSP_TRIGGER_START
                  - #DSP_TRIGGER_ENVELOPE_DETECTOR 
                  - #DSP_TRIGGER_START_TOGETHER
                  - #DSP_TRIGGER_AWG_START}
      @endrow
      @startrow
        @cell{ Delay }
        @cell{ A delay or pre-trigger value in seconds. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetTriggerDelay(MyPins, Delays);
    @endcode

    @par See Also

    - GetTriggerDelay() gets the trigger delay value.
    */

    static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM& Delay);
      /** See @ref SetTriggerDelay() */		                                         
    static void SetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType, const FloatM1D& Delay);

    /**
    @par Synopsis

    - Delay = DSP.GetTriggerDelay (Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM }
        @cell{ O }
        @cell{ Delay value in seconds }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the measure trigger delay in seconds.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A delay value in seconds. Positive only for DCTM and DCTM<sub>x</sub>, positive or negative for Nighthawk}
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM TriggerDelay = DSP.GetTriggerDelay (MyPins);
    @endcode

    @par See Also

    - SetTriggerDelay() sets the trigger delay value.
    */

    static FloatM   GetTriggerDelay(const PinM& Pin);

    /** See @ref GetTriggerDelay() */		                                         
    static FloatM1D GetTriggerDelay(const PinML& Pins);
 	
    /**
    @par Synopsis

    - Delay = DSP.GetTriggerDelay (Pins, TriggerType);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinM Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPTriggerTypeS TriggerType }
        @cell{ I }
        @stackcell4{ #DSP_TRIGGER_START, #DSP_TRIGGER_ENVELOPE_DETECTOR, 
                      #DSP_TRIGGER_START_TOGETHER, #DSP_TRIGGER_AWG_START}
        @emptycell
        @emptycell
        @stackcell4{ X,X,X,X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM }
        @cell{ O }
        @cell{ Delay value in seconds }
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the trigger delay in seconds.
    @newline
    Only applies to measure pins of the Nighthawk Digitizer.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ TriggerType }
        @cell{ One of #DSP_TRIGGER_TYPE:
                  - #DSP_TRIGGER_START
                  - #DSP_TRIGGER_ENVELOPE_DETECTOR 
                  - #DSP_TRIGGER_START_TOGETHER
                  - #DSP_TRIGGER_AWG_START}
      @endrow
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A delay value in seconds. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM TriggerDelay = DSP.GetTriggerDelay (MyPins, TriggerType);
    @endcode

    @par See Also

    - SetTriggerDelay() sets the trigger delay value.
    */

    static FloatM   GetTriggerDelay(const PinM& Pin, const DSPTriggerTypeS& TriggerType);

    /** See @ref GetTriggerDelay() */		                                         
    static FloatM1D GetTriggerDelay(const PinML& Pins, const DSPTriggerTypeS& TriggerType);
 	
    /**
    @par Synopsis

    - DSP.GenerateInternalTriggers (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ D }
        @cell{ D }
        @emptycell
        @emptycell
      @endrow
    @endtable
    (D) DC function only@newline

    @par Description

    This statement will be used to generate the triggers connected by
    the ConnectTrigger() statement.
    @newline
    Only applies to DCTM and DCTM<sub>x</sub> DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.GenerateInternalTriggers (MyPins);
    @endcode

    @par See Also

    - ConnectTrigger() connects a trigger to the DCTM or DCTM<sub>x</sub> self trigger generator.
    */
    static void GenerateInternalTriggers(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_IMPEDANCE DUT Impedance
  @{
  @ingroup DSPAPIs
  */
	// Impedance Management
    /**
    @par Synopsis

    - DSP.SetDUTImpedance (Pins, Impedance);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM1D Impedance }
        @cell{ I }
        @cell{ Any float value (will be resolved to choice by driver) }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Specifies the load impedance at the DUT for the AWGHSB and AWGMW (HS)
    instruments. This is the load impedance used for scaling output waveforms.
    By default, no impedance (Hi-Z) is specified for the AWGHSB and AWGMW (HS) instrument which
    implies that no scaling is performed for output waveforms.@newline
    For an AWGHSB or AWGMW (HS) differential pin, the load impedance value is specified as
    the equivalent single ended value (i.e., a value of 50 Ohm indicates a
    single ended DUT load of 50 Ohm or a differential DUT load of 100 Ohm
    between Positive and Negative sides).@newline
	@newline
    The user should include the impedance to ensure proper scaling of the output waveform.
    The scaling formula is as follow:
    @newline
    V<sub>output</sub> = V<sub>DUT</sub> * ( 1 + R<sub>instrument</sub> / R<sub>load</sub>)@newline
    with
    - V<sub>output</sub> - the DAC output voltage of the AWGHSB or AWGMW (HS) instrument
    - V<sub>DUT</sub> - the voltage at the DUT
    - R<sub>instrument</sub> - the serial impedance of the AWGHSB or AWGMW (HS) instrument, usually 50 Ohm
    - R<sub>load</sub> - the user DUT load impedance

    For digitizer, the Impedance value is used for defining the instrument input impedance selection.

    DIGMW in HS resolution and DIGPRISM supports:
    - single ended 50 Ohm to common-mode reference,
    - differential 50 Ohm to common-mode reference,
    - differential 100 Ohm between Positive and Negative sides,
    - Hi-Z (all values other than 50 and 100 Ohm is defaulted to Hi-Z).

    No scaling operation is performed when using HR resolution.

    @note The waveform amplitude is scaled by Unison to accommodate for the voltage drop
    across the 50 Ohm (+/-3 Ohm for Multiwave) source resistor so the DUT can see the user
    programmed amplitude. The offset is scaled as well as the waveform data. The offset
    scaling assumes the DUT Impedance is to ground.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Impedance }
        @cell{ Impedance value }
      @endrow
    @endtable

    @par Restrictions
    SetDUTImpedance() statement must be called prior to any LoadWaveform()
    statement calls since scaling may be performed on DAC data directly.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetDUTImpedance (MyPins, 50);
    @endcode

    @par See Also

    - GetDUTImpedance() gets the impedance.
    */
	static void SetDUTImpedance(const PinML& Pins, const FloatM& Impedance);
    /** See @ref SetDUTImpedance() */
	static void SetDUTImpedance(const PinML& Pins, const FloatM1D& Impedance);

    /**
    @par Synopsis

    - Impedance = DSP.GetDUTImpedance (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Impedance }
        @cell{ O }
        @cell{ Impedance }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the impedance programmed via SetDUTImpedance(). See the
    SetDUTImpedance() call for more details.@newline
    DUT Impedance scaling does not apply when using HR. In HR, the returned
    DUT Impedance is always MAXFLOAT (open circuit impedance).

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Impedance value }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Impedance = DSP.GetDUTImpedance (MyPins);
    @endcode

    @par See Also

    - SetDUTImpedance() sets the input impedance.
    */
    static FloatM GetDUTImpedance(const PinM& Pin);
    /** See @ref GetDUTImpedance() */
    static FloatM1D GetDUTImpedance(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_SEQ Sequencing
  @{
  @ingroup DSPAPIs
  The SWG includes a sequencer which allows the output of multiple
  waveforms in a tightly controlled order. The sequencer can be used, for
  example, to produce video waveforms. Flags allow hand-shaking between
  sequencer activities and runtime code. The runtime code can set a sequencer
  jump address which allows the sequence to perform differently depending on
  DUT or program requirements.

  The AWGPRISM includes a sequencer capability for playing out multiple single frequency tone (or swept sine) waveforms.@newline
  The DIGPRISM includes a sequencer capability for capture of multiple waveforms.
  */
	// Sequencing Management
    /**
    @par Synopsis

    - DSP.SetSequencerJump(Pins, JumpLabel);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringM1D JumpLabel }
        @cell{ I }
        @cell{ defined Sequence WaveletName }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description
                
    This specifies the WaveletName sequence label to jump to, the
    next time in the SWG sequence that a wavelet with EnableJump=true
    finishes execution.
                
    This syntax is only valid for SWG.
    

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ JumpLabel }
        @cell{ Sequence WaveletName to jump to }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetSequencerJump (MyPins, StringM1D(MyPins.GetNumPins(), "SineStart"));
    @endcode

    @par See Also

    - AddWavelet() defines the wavelets.
    */
        static void SetSequencerJump(const PinML& Pins, const StringM1D& JumpLabel);
    /**
    @par Synopsis

    - DSP.SetSequencerFlag (Pins, Flag, Value);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPSequencerFlagS Flag }
        @cell{ I }
        @stackcell9{ Sequencer flag: @newline
               #DSP_SEQUENCER_FLAG_1, 
               #DSP_SEQUENCER_FLAG_2, 
               #DSP_SEQUENCER_FLAG_3, 
               #DSP_SEQUENCER_FLAG_4, 
               #DSP_SEQUENCER_FLAG_5, 
               #DSP_SEQUENCER_FLAG_6, 
               #DSP_SEQUENCER_FLAG_7, 
               #DSP_SEQUENCER_FLAG_8, 
               #DSP_SEQUENCER_FLAG_ALL }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell9{   @newline
               X,X,X,X,X,X,X,X,X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D Value }
        @cell{ I }
        @cell{ Value to set }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Sets sequencer flag to the specified value in the hardware in
    expectation of the running sequence waveform setting it to the
    opposite value. This syntax is only valid for AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Flag }
        @cell{ Sequencer Flag }
      @endrow
      @startrow
        @cell{ Value }
        @cell{ Value to set }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetSequencerFlag (MyPins, DSP_SEQUENCER_FLAG_5, BoolM1D(true));
    @endcode

    @par See Also

    - ReadSequencerFlag() gets the sequencer flag.
    - ReadAllSequencerFlags() reads all sequencer flags.
    - WaitForSequencerFlag() waits for a sequencer flag.
    */
	static void SetSequencerFlag(const PinML& Pins, const DSPSequencerFlagS& Flag, const BoolM1D& Value);

    /**
    @par Synopsis

    - Value = DSP.ReadSequencerFlag (Pins, Flag);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPSequencerFlagM1D Flag }
        @cell{ I }
        @stackcell9{ Sequencer flag:,
                     #DSP_SEQUENCER_FLAG_1, #DSP_SEQUENCER_FLAG_2,
                     #DSP_SEQUENCER_FLAG_3, #DSP_SEQUENCER_FLAG_4,
                     #DSP_SEQUENCER_FLAG_5, #DSP_SEQUENCER_FLAG_6,
                     #DSP_SEQUENCER_FLAG_7, #DSP_SEQUENCER_FLAG_8 }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell9{  ,X,X,X,X,X,X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ Value }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Reads the status of the specified sequence flag from the hardware.
    Only valid for AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Flag }
        @cell{ Sequencer Flag }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Setting of flag }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
BoolM Value = DSP.ReadSequencerFlag (MyPin, DSP_SEQUENCER_FLAG_5);
    @endcode

    @par See Also

    - SetSequencerFlag() sets the sequencer flag.
    - ReadAllSequencerFlags() reads all sequencer flags.
    - WaitForSequencerFlag() waits for a sequencer flag.
    */

	static BoolM ReadSequencerFlag(const PinM& Pin, const DSPSequencerFlagM& Flag);

    /**
    @par Synopsis

    - Value = DSP.ReadAllSequencerFlags (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D }
        @cell{ O }
        @cell{ Value }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Reads the status of all sequencer flags from the hardware returning
    them as an Unsigned value (flag 1 corresponds to LSB of unsigned
    value). Only valid for AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Value of flags as a bit map }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
UnsignedM1D FlagValues = DSP.ReadAllSequencerFlags (MyPins);
    @endcode

    @par See Also

    - SetSequencerFlag() sets the sequencer flag.
    - ReadSequencerFlag() reads a single sequencer flag.
    - WaitForSequencerFlag() waits for a sequencer flag.
    */

	static UnsignedM ReadAllSequencerFlags(const PinM& Pin);

    /** See @ref ReadSequencerFlag() */
	static BoolM1D ReadSequencerFlag(const PinML& Pins, const DSPSequencerFlagM1D& Flag);

    /**
    @par Synopsis

    - Result = DSP.WaitForSequencerFlag (Pins, Flag, Value);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPSequencerFlagS Flag }
        @cell{ I }
        @stackcell9{ Sequencer flag:,
                     #DSP_SEQUENCER_FLAG_1, #DSP_SEQUENCER_FLAG_2,
                     #DSP_SEQUENCER_FLAG_3, #DSP_SEQUENCER_FLAG_4,
                     #DSP_SEQUENCER_FLAG_5, #DSP_SEQUENCER_FLAG_6,
                     #DSP_SEQUENCER_FLAG_7, #DSP_SEQUENCER_FLAG_8 }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell9{  ,X,X,X,X,X,X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D Value }
        @cell{ I }
        @cell{ Value to expect }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D result }
        @cell{ O }
        @cell{ The result is set to true for the channels that timed out. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Waits for the running sequence waveform to set the sequence flag to the
    specified value in the hardware. This syntax is only valid for AWGHSB/SWG.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Flag }
        @cell{ Sequencer Flag }
      @endrow
      @startrow
        @cell{ Value }
        @cell{ Flag value to wait for }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if the timeout occurred }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
BoolM1D TimedOut = DSP.WaitForSequencerFlag (MyPins, DSP_SEQUENCER_FLAG_5, BoolM1D(MyPins.GetNumPins(),true));
    @endcode

    @par See Also

    - SetSequencerFlag() sets the sequencer flag.
    - ReadSequencerFlag() gets the sequencer flag.
    - ReadAllSequencerFlags() reads all sequencer flags.
    */
	static BoolM1D WaitForSequencerFlag(const PinML& Pins, const DSPSequencerFlagS& Flag, const BoolM1D& Value);
    /** See @ref ReadAllSequencerFlags() */
	static UnsignedM1D ReadAllSequencerFlags(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_MEASURE Waveform Measure
  @{
  @ingroup DSPAPIs
  The commands given here are specific to Digitizing measurements.
  Measurements also require other commands shared with waveform sourcing,
  such as DefineWaveform() and Prepare().
  */
	// Invalid Measure Values
    /**
    @par Synopsis

    - DSP.SetInvalidMeasureValue (Pins, Value);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM1D Value }
        @cell{ I }
        @cell{ Invalid measure value }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement defines a value to be used for padding when reading
    results of different sample counts. The default value is #UTL_FAIL_VALUE.
    The Initialize() statement reinstates the default.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Value }
        @cell{ An invalid result value }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetInvalidMeasureValue (MyPins, 999999);
    @endcode

    @par See Also

    - GetInvalidMeasureValue() gets the invalid measurement value.
    */
	static void SetInvalidMeasureValue(const PinML& Pins, const FloatM& Value);
    /** See @ref SetInvalidMeasureValue() */
	static void SetInvalidMeasureValue(const PinML& Pins, const FloatM1D& Value);

    /**
    @par Synopsis

    - Value = DSP.GetInvalidMeasureValue (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Invalid measure value }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement returns the invalid measure value for the given pins.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Value representing an invalid result }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM1D BadMeasValue = DSP.GetInvalidMeasureValue (MyPins);
    @endcode

    @par See Also

    - SetInvalidMeasureValue() sets the invalid measurement value.
    */
    static FloatM GetInvalidMeasureValue(const PinM& Pin);
    /** See @ref GetInvalidMeasureValue() */
    static FloatM1D GetInvalidMeasureValue(const PinML& Pins);
  /** @} */

  /** @defgroup DSP_EXECUTION Execution
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.Select (Name, Pins);@newline
    - DSP.Select (Name, Pins, Offset, Points);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Single waveform or sequence }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM Offset }
        @cell{ I }
        @cell{ Start offset into waveform or sequence }
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
      @endrow
      @startrow
        @cell{ UnsignedM Points }
        @cell{ I }
        @cell{ Number of points from start offset }
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    This statement selects the specified waveform (or sequence) for
    the specified pins for subsequent execution. It's used in
    conjunction with Prepare to resolve clocking and synchronization
    resources that are simultaneously shared between multiple source
    and/or measure waveforms.
    @newline@newline
    The second syntax is valid for AWG/SWGHSB instrument
    only and is used to select a subset of points in the waveform or sequence.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ Start offset into waveform or sequence }
      @endrow
      @startrow
        @cell{ Points }
        @cell{ Number of points from start offset }
      @endrow
    @endtable

    @par Restrictions
    All Select() statements must be performed just prior to the Prepare() statement.
    @newline
    Select() statements prior to any waveform Setxxx (i.e. SetRange(),
    SetFilter(), SetPoints(), ...) statements will be ignored.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.Select ("MyWaveform" , MyPins);
DSP.Prepare ();
DSP.Start (MyPins);
    @endcode

    @par See Also

    - Prepare() prepares the DSP instrument hardware for execution.
    - Start() starts execution of waveform or sequence.
    - Stop() stops execution of waveform or sequence.
    */
    static void Select (const StringS& Name, const PinML& Pins);
    /** See @ref Select() */
    static void Select (const StringS& Name, const PinML& Pins, const UnsignedM& StartOffset, const UnsignedM& points);
 
	// Input and Output Management
    /**
    @par Synopsis

    - DSP.Prepare ();

    @starttable
      @startrow
        @header{  }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Prepares all previously selected named waveforms or sequences for pending
    measurement or waveform generation. This allows hardware drivers
    the opportunity to coordinate and optimize the execution of the waveforms or sequences.
    All the statements that take a waveform or sequence name are those that get applied with Prepare().   
    @newline@newline
    One of the functions of Prepare is to bring together all the user requests for
    setting the amplitude of the waveform generator, validate that the waveform fits
    within the hardware capability and program the hardware with the settings that
    make it work. The SetDUTImpedance and SetGain API's may have an effect on the final waveform amplitude.
    @newline@newline
    The primary area to consider for waveform amplitude is the scaling of the data load with LoadWaveform.
    SetRange does not scale the waveform amplitude. It only chooses one of the hardware ranges.
    SetDUTImpedance will scale the waveform data. This is not a waveform property so be careful that
    this hasn't been set prior in the flow. SetGain similarly will scale the waveform data and
    is not a waveform property.
    
    @note Refer to the LoadNormalizedWaveform() and LoadWaveform() for important information to ensure 
    the desired offset in the waveform output when using the Multiwave instrument. Errors may result if 
    the offset is not achievable during execution of the Prepare() statement. The DC offset value seen by 
    the DUT gets updated as part of the Prepare() to the voltage value as identified in the LoadWaveform() and 
    LoadNormalizedWaveform() API statements until the user executes the Start() API.
    
    @newline
    @par Errors

    - #ERR_INVALID_SETUP - An attempt is made to prepare without any waveform or sequence
      selected. At least one waveform or sequence must first be selected using Select().

    @par Examples

    @code
DSP.Select ("MyWaveform", MyPins);
DSP.Prepare ();
DSP.Start (MyPins);
    @endcode

    @par See Also

    - Select() selects the DSP waveform or squence for pins to prepare for execution.
    - Start() starts the DSP instrument execution.
    - Stop() stops the DSP instrument execution.
    */
	static void Prepare();

    /**
    @par Synopsis

    - DSP.Start (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Starts any selected waveforms or sequences for input/output on all selected
    pins as an argument. If no triggering was specified for a particular
    pin, then the measurement on that pin starts immediately. If
    a start trigger was specified, then the capture begins once
    the trigger signal appears for that pin.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_SETUP - An attempt is made to start a pin which does not have any waveform or sequence prepared.

    @par Examples
              
    @code
DSP.Select ("MyWaveform", SubsetOfMyPins);
DSP.Prepare ();
DSP.Start (SubsetOfMyPins);
    @endcode
    @code
PinM DPTriggerPin("myPin");
DSP.DefineWaveform ("DigWaveName", DigPin);
DSP.SetResolution (DigPin, DSP_RESOLUTION_HR); // Required BEFORE Connect (for Multiwave only)
DSP.Connect(DigPin, DSP_TO_DUT, DSP_MODE_DIFF);
DSP.SetSampleRate ("DigWaveName", 500kHz);
DSP.SetFilter ("DigWaveName", DSP_FILTER_BYPASS, 0);
DSP.SetRange ("DigWaveName", 5V);
DSP.SetPoints ("DigWaveName", 256);
DIGITAL.DisconnectSyncRefs();
DIGITAL.ConnectSyncRefTrigger("SyncRow", DPTriggerPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE); // SyncRow must match name in SyncTable
DSP.ConnectTrigger(DigPin, DSP_TRIGGER_START, "SyncRow", DSP_TRIGGER_RISING);
DSP.Select("DigWaveName", DigPin); 
DSP.Prepare();
DSP.Start(DigPin);
    @endcode

    @par See Also

    - Stop() stops the DSP instrument execution.
    - Prepare() prepares the DSP instrument hardware for execution.
    */
	static void Start(const PinML& Pins);

    /**
    @par Synopsis
    
    - DSP.Stop (Pins);
    - DSP.Stop (Pins, HoldLastValue);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ BoolM1D HoldLastValue }
        @cell{ I }
        @cell{ True to hold last value\, default is False }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
      @endrow
    @endtable   * Not supported, but no fault will be set.

    @par Description

    Stops any in-progress measurements or waveforms. This is used to stop execution on specified pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ HoldLastValue }
        @cell{ True to hold last value\, false to output 0V on stop. }
      @endrow

    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.Select("MyWaveform", MyPins);
DSP.Prepare();
DSP.Start(MyPins);
// Do some other processing
DSP.Stop(MyPins);
    @endcode

    @par See Also

    - Start() starts the DSP instrument execution.
    - Prepare() prepares the DSP instrument hardware for execution.
    */

    static void Stop(const PinML& Pin, const BoolM HoldLastValue);

    /** See @ref Stop() */
    static void Stop(const PinML& Pins);
    /** See @ref Stop() */
    static void Stop(const PinML& Pins, const BoolM1D HoldLastValue);

    /**
    @par Synopsis

    - Status = DSP.Wait (Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins to wait on }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ False if completed normally\, true if timeout expired }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Blocks any further execution of application code until all expected
    execution has completed or a timeout has occurred. The timeout
    is set via the SetTimeout() call.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ False if completed within timeout\, true if timeout expired. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.Wait (MyPins);
    @endcode

    @par See Also

    - SetTimeout() sets the global timeout value.
    - GetTimeout() gets the global timeout value.
    */
	static BoolM1D Wait(const PinML& Pins);

    /**
    @par Synopsis

    - DSP.SetTimeout (Timeout);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ FloatS Timeout }
        @cell{ I }
        @cell{ Timeout value in seconds }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement sets the timeout. This timeout value will be considered
    in statements where the driver needs to wait for the response
    of the instrument (e.g. waiting for a measurement to complete).
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Timeout }
        @cell{ A positive timeout value in seconds. Passing a zero will disable
               the timeout\, which will result into an endless loop if the
               instrument does not respond for some reason
               (e.g. trigger is not received\, faulty hardware). }
      @endrow
    @endtable

    @par Errors

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetTimeout (2.0);
    @endcode

    @par See Also

    - GetTimeout() gets the global timeout value.
    - Wait() wWaits up to global timeout value for an event.
    */
	static void SetTimeout(const FloatS& Timeout);

    /**
    @par Synopsis

    - Timeout = DSP.GetTimeout ();

    @starttable
      @startrow
        @header{ Return }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ FloatS }
        @cell{ O }
        @cell{ Timeout value in seconds }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This statement gets the timeout. This timeout value will be considered
    in statements where the driver needs to wait for the response
    of the instrument (e.g. waiting for a measurement to complete).
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ A positive timeout value in seconds. Passing a zero will disable
               the timeout\, which will result into an endless loop if the
               instrument does not respond for some reason
               (e.g. trigger is not received\, faulty hardware). }
      @endrow
    @endtable

    @par Errors
    None

    @par Examples

    @code
FloatS Timeout = DSP.GetTimeout ();
    @endcode

    @par See Also

    - SetTimeout() sets the global timeout value.
    - Wait() waits up to global timeout value for an event.
    */
    static FloatS GetTimeout();
	
    /**
    @par Synopsis

    - Flag = DSP.ReadOverrangeFlag (Pins, Overrange);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPOverrangeS Overrange }
        @cell{ I }
        @stackcell4{ #DSP_OVERRANGE_HI_POS, #DSP_OVERRANGE_HI_NEG, #DSP_OVERRANGE_LO_POS, #DSP_OVERRANGE_LO_NEG }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell4{ X,X,X,X}
        @stackcell4{ X,X,X,X}
        @stackcell4{ *,*,*,*}
        @stackcell4{ *,*,*,*}
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if overrange error on last capture }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Returns true if last capture resulted in an overrange error.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.@newline
	For DCTM and DCTM<sub>x</sub>, Overrange allows selecting a specific overrange flag for DC measurement. Otherwise
			  the result is true if any overrange flag is set.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Overrange }
        @cell{ Type of overrange to check for, one of #DSP_OVERRANGE. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if overrange error occurred on last capture. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
BoolM1D Overrange = DSP.ReadOverrangeFlag (MyPins);
if (Overrange.AnyEqual(true))
{
  // Process overrange error
}
    @endcode

    @par See Also

    - ReadWaveform() reads data for waveform or sequence
    */
	static BoolM1D ReadOverrangeFlag(const PinML& Pins );
    /** See @ref ReadOverrangeFlag() */
	static BoolM1D ReadOverrangeFlag(const PinML& Pins, const DSPOverrangeS& Overrange );
  /** @} */
  /** @addtogroup DSP_TRIGGER 
  @{ */
    /**
    @par Synopsis
    
    - DSP.ReadDigitizerTriggerSkew(Pin, SkewData, SimData = UTL_VOID)
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D SkewData }
        @cell{ O }
        @cell{ Trigger skew data }
        @cell{ * }
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM1D SimData }
        @cell{ I }
        @cell{ Simulated data }
        @cell{ * }
        @emptycell
        @cell{ X }
        @emptycell
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description
                
    When the Nighthawk digitizer is triggered, there is a restriction
    on the maximum skew that can occur across the triggers of all pins
    and sites on one Nighthawk instrument. This API reads the trigger
    timing data in the form of clock cycles. The maximum - minimum
    value cannot exceed 250 cycles. This API reads back the clock
    cycles from when the triggering occurred. The first channel to
    trigger returns zero, the others return a value for the cycle after
    that on which they triggered. Data are captured for a channel even
    if the trigger does not occur, so this is a check that the captured
    data are valid.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Nighthawk digitizer pins only }
      @endrow
      @startrow
        @cell{ SkewData }
        @cell{ Per pin and site trigger clock cycle number. }
      @endrow
      @startrow
        @cell{ SimData }
        @cell{ Simulated data }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples
              
    @code
UnsignedM1D SimData, SkewData;
DSP.ReadDigitizerTriggerSkew (MyPins, SkewData, SimData);
    @endcode

    @par See Also
            
    - ConnectTrigger() - connect the trigger source
        
    */

    static void ReadDigitizerTriggerSkew(const PinM& Pin, UnsignedM& SkewData, const UnsignedM& SimData = UTL_VOID);

  /** See @ref ReadDigitizerTriggerSkew() */
    static void ReadDigitizerTriggerSkew(const PinML& Pins, UnsignedM1D& SkewData, const UnsignedM1D& SimData = UTL_VOID);
  /** @} */

  /** @defgroup DSP_CONSTRAINT Constraints
  @{
  @ingroup DSPAPIs
  */
	// Constraints
    /**
    @par Synopsis

    - DSP.GetConstraints (Pins, Property, MaxConstraint, MinConstraint);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ VI pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ #DSP_CONSTR Property }
        @cell{ I }
        @cell{ Constraint parameter identifier }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @stackcell3{ IntS1D&amp; MaxConstraint, FloatS1D&amp; MaxConstraint, UnsignedS1D&amp; MaxConstraint }
        @cell{ O }
        @cell{ Maximum constraint }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @stackcell3{ IntS1D&amp; MaxConstraint, FloatS1D&amp; MaxConstraint, UnsignedS1D&amp; MinConstraint }
        @cell{ O }
        @cell{ Minimum constraint }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    These statements return the constraints for the given pins. For
    every pin the maximum constraint value is computed as the minimum
    for all sites and the minimum constraint value is computed as
    the maximum for all sites. If constraints are defined for the
    pins in the 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=Programming_Tools&topic=section_PackageTool">Package Tool</a>,
    they will prevail over the hardware constraints.
    @newline@newline
    If there is no constraint for a given parameter, the returned
    value will be the maximum or the minimum value that can fit in the type.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Property }
        @startcell
          A constraint parameter identifier. Note that for parameters that
          have ranges, constraints are returned for the widest range.
          - #DSP_CONSTR_ANALOG_GAIN - Output signal gain range (FloatS1D)
          - #DSP_CONSTR_DIGITAL_GAIN - FPGA signal gain (FloatS1D)
          - #DSP_CONSTR_DUT_IMPEDANCE - DUT Impedance (FloatS1D)
          - #DSP_CONSTR_INTERPOLATION_RATIO - Interpolation ratio (UnsignedS1D)
          - #DSP_CONSTR_OUTPUT_CLOCK_FREQUENCY - Output clock frequency (FloatS1D)
          - #DSP_CONSTR_CARRIER - Carrier frequency (FloatS1D)
          - #DSP_CONSTR_IF - Intermodulation Frequency (FloatS1D)
          - #DSP_CONSTR_STATIC_DC_OUTPUT - Static DC output (FloatS1D)
          - #DSP_CONSTR_POINTS - Number of points (UnsignedS1D)
          - #DSP_CONSTR_SAMPLE_RATE - Sample rate (FloatS1D)
          - #DSP_CONSTR_RANGE - Voltage range (FloatS1D)
          - #DSP_CONSTR_FILTER_FREQUENCY - Filter frequency (FloatS1D)
          - #DSP_CONSTR_UTP_AVERAGES - Number of averages (UnsignedS1D)
          - #DSP_CONSTR_OFFSET - Common mode offset voltage (FloatS1D)
          - #DSP_CONSTR_LOOP_COUNT - Loop count for sequencer (UnsignedS1D)
          - #DSP_CONSTR_AUTO_GAIN - Nighthawk AWG auto gain setting (FloatS1D)
<!-- DCTM constraints do not appear in DSP_CONSTR
          - #DSP_CONSTR_SAMPLES_PER_POINT - Number of samples per point for DCTM and DCTM<sub>x</sub> (UnsignedS1D)
          - #DSP_CONSTR_INTERNAL_TRIGGERS - Number of internal triggers for DCTM and DCTM<sub>x</sub> (UnsignedS1D)
          - #DSP_CONSTR_INTERNAL_TRIGGERS_PERIOD - Period in seconds between triggers for DCTM and DCTM<sub>x</sub> (FloatS1D)
          - #DSP_CONSTR_TRIGGER_DELAY - delay in seconds after trigger for DCTM and DCTM<sub>x</sub> (FloatS1D)
-->
        @endcell
      @endrow
      @startrow
        @cell{ MaxConstraint }
        @cell{ A reference to a single-site array to hold a value for each pin
               representing the maximum constraint for the given parameter (Must match Type by Property). }
      @endrow
      @startrow
        @cell{ MinConstraint }
        @cell{ A reference to a single-site array to hold a value for each pin
               representing the minimum constraint for the given parameter (Must match Type by Property). }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to pass a parameter identifier that is not valid for the specified pins.

    @par Examples

    @code
FloatS1D RateMax, RateMin;
DSP.GetConstraints (MyPins, DSP_CONSTR_SAMPLE_RATE, RateMax, RateMin);
    @endcode

    */

    static void GetConstraints(const PinML& pins, DSP_CONSTR constraint, IntS1D& maxConstraint, IntS1D& minConstraint);

    /** See @ref GetConstraints() */
    static void GetConstraints(const PinML& pins, DSP_CONSTR constraint, FloatS1D& maxConstraint, FloatS1D& minConstraint);
    /** See @ref GetConstraints() */
    static void GetConstraints(const PinML& pins, DSP_CONSTR constraint, UnsignedS1D& maxConstraint, UnsignedS1D& minConstraint);
  /** @} */

  /** @defgroup DSP_MARKERS Markers
  @{
  @ingroup DSPAPIs
  Markers are a means of "tagging"
  locations in a waveform for time-aligning of significant events.
  Markers are sourced or digitized in alignment with specific DSP
  samples. Markers are supported only on certain X-Series DSP instruments.
  
  For AWG instruments, the marker is sourced as a digital pulse coincident
  with the sample in the corresponding memory location.
          
  For digitizers, a marker memory location gets a one if the marker
  digital input was high when that sample was captured.

  For the HR instruments, there are two markers per channel. For the HSB
  instruments, a single marker is available per channel, hence the
  Marker choice argument is ignored. In addition, the AWGHSB instrument is 
  restricted to 1 marker per Waveform while the DIGHSB instrument is 
  restricted to 512 markers per Waveform.

  */
	// Marker Management
    /**
    @par Synopsis
    
    - DSP.EnableMarker (Pins, Marker);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
        @stackcell3{ X,X,X}
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @stackcell3{ X,X,X}
        @stackcell3{ *, ,*}
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.

    @par Description
                
    Enables the specified marker. Markers are a means of "tagging"
    locations in a waveform for time-aligning of significant events.
    Marker data is formatted differently for the HR and HSB instruments.
    @newline@newline
    For the HR instruments, marker data consists of one integer value per
    waveform sample where the two least significant bits represent markers 1
    and 2 and since there is a one-to-one correspondence between samples and
    marker data, the marker data begins at offset zero in the waveform.
    @newline@newline
    For the HSB instruments, a single marker is available per channel,
    hence the Marker argument is ignored. Marker data consists of an array at most
    512 integer values, each of which represent the offset into
    the waveform where a marker event was "raised". If more than
    512 marker events occur, only the first 512 are recorded.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Marker }
        @startcell
          Marker
          - #DSP_MARKER_1
          - #DSP_MARKER_2
          - #DSP_MARKER_ALL
        @endcell
      @endrow
    @endtable

    @par Errors
                
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
    
    @code
DSP.EnableMarker (MyPins, DSP_MARKER_ALL);
    @endcode

    @par See Also
            
    - DisableMarker() disables marker.
    - GetMarkerState() gets the state of a marker.
    - ReadMarkers() reads marker data from instrument.
    - LoadMarkers() loads marker data into instrument.
    */
	static void EnableMarker(const PinML& Pins, const DSPMarkerS& Marker);

    /**
    @par Synopsis
    
    - DSP.DisableMarker (Pins, Marker);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
        @stackcell3{ X,X,X}
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @stackcell3{ X,X,X}
        @stackcell3{ *, ,*}
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.

    @par Description
                
    Disables the specified marker. For the HSB instruments, a single marker is available per channel,
    hence the Marker argument is ignored.
                
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Marker }
        @startcell
          Marker
          - #DSP_MARKER_1
          - #DSP_MARKER_2
          - #DSP_MARKER_ALL
        @endcell
      @endrow
    @endtable

    @par Errors
                
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
    
    @code
DSP.DisableMarker (MyPins, DSP_MARKER_ALL);
    @endcode

    @par See Also
            
    - EnableMarker() enables marker.
    - GetMarkerState() gets the state of a marker.
    - ReadMarkers() reads marker data from instrument.
    - LoadMarkers() loads marker data into instrument.
    */
	static void DisableMarker(const PinML& Pins, const DSPMarkerS& Marker);

    /**
    @par Synopsis
    
    - State = DSP.GetMarkerState (Pins, Marker);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell2{ #DSP_MARKER_1, #DSP_MARKER_2 }
        @stackcell2{ X,X}
        @stackcell2{ *, }
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ *, }
        @stackcell2{ X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if enabled\, false if disabled }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.

    @par Description
                
    Returns the state of a marker. If marker is being used, then it returns true, otherwise the return value is false.
                
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Marker }
        @startcell
          Marker
          - #DSP_MARKER_1
          - #DSP_MARKER_2
        @endcell
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if enabled\, False if disabled }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
              
    @code
BoolM1D MrkState = DSP.GetMarkerState (MyPins, DSP_MARKER_1);
    @endcode

    @par See Also
            
    - EnableMarker() enables marker.
    - DisableMarker() disables marker.
    - ReadMarkers() reads marker data from instrument.
    - LoadMarkers() loads marker data into instrument.
    */

	static BoolM GetMarkerState(const PinM& Pin, const DSPMarkerS& Marker);

    /** See @ref GetMarkerState() */
	static BoolM1D GetMarkerState(const PinML& Pins, const DSPMarkerS& Marker);

    /**
    @par Synopsis
    
    - DSP.LoadMarkers (Waveform, Pins, Data);
    - DSP.LoadMarkers (Waveform, Pins, Marker, Data);
    - DSP.LoadMarkers (Waveform, Pins, Marker, Data, SingleShot);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell3{ X,X,X}
        @stackcell3{ *, ,*}
        @stackcell3{ X,X,X}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM2D Data }
        @cell{ I }
        @cell{ Marker data }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolS SingleShot }
        @cell{ I }
        @cell{ Once only\, or each time through waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.
                
    @par Description

    Loads marker data into the instrument for the specified waveform and markers in the statement.

    Marker data consists of waveform sample numbers relative to the
    beginning of the waveform. When the waveform is played out and the
    sample address is reached, the marker signal is produced.

    When the location in the waveform is set to produce a marker,
    the marker signal is produced when the waveform memory location
    is sourced. The marker signal appears at the DUT site connector
    and has a positive and negative output per channel. They are always
    connected and will source the marker for any waveform that produces one.
    @newline@newline
    For the HSB instruments, a single marker is available per channel,
    hence the Marker argument is ignored. A maximum of 512 markers can be loaded.
    Loading the markers also enables them.@newline
    For the Nighthawk AWG, each marker can be loaded with up to 4 marker locations.@newline
    The Nighthawk AWG, AWG-HSB and SWG markers can be set to occur only once (SingleShot true)
    or to occur each time the address is sourced (SingleShot false).
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Marker }
        @startcell
          Marker
          - #DSP_MARKER_1
          - #DSP_MARKER_2
          - #DSP_MARKER_ALL
        @endcell
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Marker data }
      @endrow
      @startrow
        @cell{ SingleShot }
        @cell{ Source the marker only once if true }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
              
    @code
UnsignedM2D WaveMarkerData;
//  ...
DSP.LoadMarkers ("MyWaveform", MyPins, DSP_MARKER_1, WaveMarkerData);
    @endcode

    @par See Also
            
    - EnableMarker() enables marker.
    - DisableMarker() disables marker
    - GetMarkerState() gets the state of a marker.
    - ReadMarkers() reads marker data from instrument.
    */
	static void LoadMarkers(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& Data);
    /** See @ref LoadMarkers() */
	static void LoadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data);
    /** See @ref LoadMarkers() */
	static void LoadMarkers(const StringS& Waveform, const PinML& Pins, const UnsignedM2D& Data, const BoolS& SingleShot);
    /** See @ref LoadMarkers() */
	static void LoadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, const UnsignedM2D& Data, const BoolS& SingleShot);
    /**
    @par Synopsis
    
    - DSP.ReadMarkers (Waveform, Pins, Data, SimData);
    - DSP.ReadMarkers (Waveform, Pins, Marker, Data, SimData);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
        @stackcell3{ X,X,X}
        @stackcell3{ *, ,*}
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM2D Data }
        @cell{ O }
        @cell{ Marker data }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM2D SimData }
        @cell{ I }
        @cell{ Simulated data }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.

    @par Description
                
    Reads marker data from the instrument for the specified waveform and markers in the statement.
    @newline@newline
    Marker data consists of one integer value per waveform sample
    where the two least significant bits represent markers 1 and
    2 and since there is a one-to-one correspondence between samples
    and marker data, the marker data begins at offset zero in the waveform.
    @newline@newline
    For the HSB instrument, a maximum of 512 markers can be recorded.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Marker }
        @startcell
          Marker
          - #DSP_MARKER_1
          - #DSP_MARKER_2
          - #DSP_MARKER_ALL
        @endcell
      @endrow
      @startrow
        @cell{ SimData }
        @cell{ Simulated data }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Marker data }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
              
    @code
UnsignedM2D SimData, MarkerData;
// ...
DSP.ReadMarkers ("MyWaveform", MyPins, DSP_MARKER_1, MarkerData, SimData);
    @endcode

    @par See Also
            
    - EnableMarker() enables a marker.
    - DisableMarker() disables a marker.
    - GetMarkerState() gets the state of a marker.
    - LoadMarkers() loads marker data into the instrument.
    */

	static void ReadMarkers(const StringS& Waveform, const PinM& Pin, UnsignedM1D& Data, const UnsignedM1D& SimData);
    /** See @ref ReadMarkers() */
	static void ReadMarkers(const StringS& Waveform, const PinM& Pin, const DSPMarkerS& Marker, UnsignedM1D& Data, const UnsignedM1D& SimData);

    /** See @ref ReadMarkers() */
	static void ReadMarkers(const StringS& Waveform, const PinML& Pins, UnsignedM2D& Data, const UnsignedM2D& SimData);
    /** See @ref ReadMarkers() */
	static void ReadMarkers(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker, UnsignedM2D& Data, const UnsignedM2D& SimData);
    /**
    @par Synopsis
    
    - DSP.ClearMarker (Waveform, Pins);
    - DSP.ClearMarker (Waveform, Pins, Marker);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMarkerS Marker }
        @cell{ I }
        @stackcell3{ #DSP_MARKER_1, #DSP_MARKER_2, #DSP_MARKER_ALL }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell3{ X, X, X }
        @stackcell3{ *, , * }
        @stackcell3{ X, X, X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable
    (*) Argument is ignored.

    @par Description
                
    Clears marker data from the instrument for the specified waveform.
    If the marker argument is provided, only that marker is cleared,
    otherwise all marker memory for the waveform is cleared.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples
              
    @code
DSP.ClearMarker ("MyWaveform", MyPins, DSP_MARKER_1);
    @endcode

    @par See Also
            
    - EnableMarker() enables a marker.
    - DisableMarker() disables a marker.
    - GetMarkerState() gets the state of a marker.
    - LoadMarkers() loads marker data into the instrument.
    */
        static void ClearMarker(const StringS& Waveform, const PinML& Pins);
    /** See @ref ClearMarker() */
        static void ClearMarker(const StringS& Waveform, const PinML& Pins, const DSPMarkerS& Marker);
  /** @} */

  /** @defgroup DSP_WAVE Waveforms
  @{
  @ingroup DSPAPIs
  
  The intent of the waveform is to keep everything related with the 
  shape of the signal in one place (internal waveform object) so that it
  can be handed off as a whole to setup in the hardware. The hardware is
  set when the waveform is selected using Select() and then using Prepare().
  All the statements that take a waveform name are those that get applied with Prepare().        
  The sample rate needs to be specified in the waveform before you load it. 

  Normalized Use Model:          
  - The waveform data is normalized, i.e. all points are within the
  +/-1 range.
  - Setting the range with SetRange() is mandatory and that defines the
  voltage of the +1 points in the waveform data. There may be order
  dependency for some instruments where the range must be set before the
  waveform is loaded.  
  - The load is performed using LoadNormalizedWaveform().
  - SetGain() works as a percentage of that range, i.e., if the range
  is set to 2V, a gain of 0.5 will give you an amplitude of 1V. The gain
  setting is changeable while the waveform is running and is a channel
  setting as opposed to a waveform one. That means once you set it to 0.5
  all waveforms played after that will show half the amplitude defined by
  SetRange(). The gain is 1 by default.
  - Set the sample rate using SetSampleRate().

  Voltage Use Model:
  - The waveform data consists of absolute voltage values.
  - If the range is not specified with SetRange(), it is set by the
  generic driver to the maximum value from the waveform data.
  - If the range is specified, that value will correspond to the
  maximum DAC value which may be higher than the maximum waveform data,
  thus not fully utilizing the DAC resolution. This allows such absolute
  waveforms to be used in waveform sequences where there is no DAC span
  control on the fly between the individual wavelets. In this case the
  range must be set before the waveform is loaded.
  - The load is performed using LoadWaveform().
  - SetGain() works as in the Normalized Use Model.
  - Set the sample rate using SetSampleRate().

  Predefined waveforms (DefineTriangleWaveform(),DefineSineWaveform(), DefineRampWaveform()):
  - These work like the Voltage Use Model because the waveforms are
  defined with absolute parameters.
  - If the instrument doesn't support FPGA-generated waveforms, the
  arbitrary data mode is used and the waveform object generates the data
  that can then be loaded with the LoadWaveform() method that doesn't
  have the data array argument.  
  - SetGain() works as in the other Use Models.

  Note that the range setting (the DAC span) in all modes is affected
  by the SetDUTImpedance() statement. The purpose of it is to let you
  scale the range by (Rdut+Rawg)/Rdut.
  */
    /**
    @par Synopsis
    
    - DSP.SetStaticDCOutput (Pins, Voltage);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Voltage }
        @cell{ I }
        @cell{ DC value }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description
              
    Immediately sets the output value to the static DC voltage.
    @newline@newline
    For AWGMW, 
    - Using DSP.SetStaticDCOutput will operate on the currently selected DAC. 
      Use SetResolution() before calling DSP.SetStaticDCOutput.
    - static DC voltage is combined with common mode voltage as below:
    	- +V<sub>output</sub> = V<sub>commonMode</sub> + V<sub>staticDC</sub>
    	- -V<sub>output</sub> = V<sub>commonMode</sub> - V<sub>staticDC</sub> (in differential mode)

    For AWG-HR, this command also sets the common mode offset to zero.
    To get a static DC output plus a common mode offset, use
    SetCommonModeOffset() after SetStaticDCOutput().
    
    For DCTM and DCTM<sub>x</sub>, only applies to source pins of DC function.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Value }
        @cell{ DC value }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples
              
    @code
DSP.SetStaticDCOutput (MyPins, 5.0);
    @endcode

    @par See Also
            
    - SetCommonModeOffset() - Sets the common reference offset voltage.
    - SetDUTImpedance() - Sets the input impedance.
    */
	static void SetStaticDCOutput(const PinML& Pins, const	FloatM& Voltage);
    /** See @ref SetStaticDCOutput() */
	static void SetStaticDCOutput(const PinML& Pins, const	FloatM1D& Voltage);

    /**
    @par Synopsis

    - DSP.SetStaticDCOutputOnStop (Pins, Voltage);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Voltage }
        @cell{ I }
        @cell{ DC value }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Sets the output value to the static DC voltage upon Stop().
    @newline@newline
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Value }
        @cell{ DC value }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetStaticDCOutputOnStop (MyPins, 0.5);
    @endcode

    @par See Also

    - SetStaticDCOutput() - Sets the output value to static DC
    - SetCommonModeOffset() - Sets the common reference offset voltage.
    - SetDUTImpedance() - Sets the input impedance.
    */
	static void SetStaticDCOutputOnStop(const PinML& Pins, const	FloatM& Voltage);
    /** See @ref SetStaticDCOutputOnStop() */
	static void SetStaticDCOutputOnStop(const PinML& Pins, const	FloatM1D& Voltage);

    ///////////////////////////////////////////////////////////////////////////
    // WAVEFORM BASED METHODS
    // The set interfaces must support "M" arguments that pertain to settings
    // which are in common to all pins defined in the waveform. The get
    // interfaces must support returning "M" settings which pertain to
    // the waveform as a whole once again.
    ///////////////////////////////////////////////////////////////////////////
    /**
    @par Synopsis
    
    - DSP.DefineWaveform (Waveform, Pins);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description
              
    Creates a named arbitrary waveform buffer internally in the DSP
    instrument that will contain real valued incoming DIG data or
    outgoing AWG data. The pin information is retained along with the waveform.
    @newline@newline
    For AWGMW in High Speed mode (HS resolution),
    the number of Points must be even.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @note If the differential channel "P" and "N" resources are defined
    separately in the Package Tool, such as for AWGMW and DIGMW, and if
    the user intends to use both channels, both "P" and "N" pins must be
    included in the DefineWaveform Pins variable.

    @par Restrictions
              
    On Nighthawk, all AWGNH resources on the same brick must be 
    programmed with the same waveform definition. In a system with two
    bricks, a single waveform may span both bricks, or they may be
    programmed separately. The pins may be loaded with separate waveform
    data using LoadWaveform() with the Pin specifier.

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM1D WaveOutData = MATH.SineBin(8192, 30mV, 111);
DSP.DefineWaveform ("MyWaveform", MyPins);
DSP.LoadWaveform ("MyWaveform", WaveOutData);
    @endcode

    @par See Also

    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineRampWaveform() defines a ramp waveform.
    - DefineTriangleWaveform() defines a triangle waveform.
    */

	static void DefineWaveform(const StringS& Waveform, const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DefineComplexWaveform (Waveform, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Creates a named arbitrary waveform buffer internally in the DSP
    instrument that will contain complex valued incoming DIG data or outgoing
    AWG data. The pin information is retained along with the waveform.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
IntS N = 8192;
FloatS1D MyComplexData(2*N);
FloatS1D IData = MATH.SineBin(N, 30mV, 111, 0.0);
double QPhase = MATH.Rad(FloatS(90.));
FloatS1D QData = MATH.SineBin(N, 30mV, 111, QPhase);
VP.Pick(IData, 0, 1, MyComplexData, 0, 2, N);
VP.Pick(QData, 0, 1, MyComplexData, 1, 2, N);
DSP.DefineComplexWaveform ("MyWaveform", MyPins);
DSP.LoadWaveform ("MyWaveform", MyComplexData);
    @endcode

    @par See Also

    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineRampWaveform() defines a ramp waveform.
    - DefineTriangleWaveform() defines a triangle waveform.
    */
	static void DefineComplexWaveform(const StringS& Waveform, const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DefineSineWaveform (Waveform, Pins, Amplitude, Offset, Frequency, Phase, Points);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Amplitude }
        @cell{ I }
        @cell{ Sine wave amplitude }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Offset }
        @cell{ I }
        @cell{ Sine wave offset }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Frequency }
        @cell{ I }
        @cell{ Sine wave frequency }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Phase }
        @cell{ I }
        @cell{ Sine wave phase (in radians) }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM Points }
        @cell{ I }
        @cell{ Number of points }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
      @endrow
    @endtable

    @par Description

    Creates a named sine waveform buffer internally in the DSP instrument
    that will contain outgoing AWG data. The pin information is
    retained along with the waveform.
    @newline@newline
    Note that sine waves created via this statement cannot be used
    in an AWGHSB/SWG sequence. Instead, the use of an arbitrary
    waveform is required if the waveform is to be added to a sequence.
    @newline@newline
    For AWGMW in High Speed mode (HS resolution), the number of Points must be even.
    @newline
    The number of Points must be 1024 in order to use the onboard Sinewave Generator.
    If the number of Points is not 1024, the arbitrary waveform Generator is used with a software generated sinewave.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to source pins of AC function and the number of points will be ignored.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Amplitude }
        @cell{ Amplitude of sine wave }
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ Offset of sine wave }
      @endrow
      @startrow
        @cell{ Frequency }
        @cell{ Frequency of sine wave }
      @endrow
      @startrow
        @cell{ Phase }
        @cell{ Phase of sine wave }
      @endrow
      @startrow
        @cell{ Points }
        @cell{ Number of points }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.DefineSineWaveform ("MyWaveform", MyPins, 2.5V, 0.5, 20e6, 0.15, 1024);
DSP.LoadWaveform("MyWaveform");
    @endcode

    @par See Also

    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineRampWaveform() defines a ramp waveform.
    - DefineTriangleWaveform() defines a triangle waveform.
    */
	static void DefineSineWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& Amplitude, 
								   const FloatM& Offset, const FloatM& Frequency, const FloatM& Phase, const UnsignedM& Points);

    /**
    @par Synopsis

    - DSP.DefineRampWaveform (Waveform, Pins, StartLevel, StopLevel, Points);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StartLevel }
        @cell{ I }
        @cell{ Voltage level at beginning of waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StopLevel }
        @cell{ I }
        @cell{ Voltage level at end of waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM Points }
        @cell{ I }
        @cell{ Number of points in waveform. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Creates a named ramp waveform buffer internally in the DSP instrument
    that will contain outgoing AWG data. The pin information is
    retained along with the waveform.
    @newline
    For AWGMW in High Speed mode (HS resolution), the number of Points must be even.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to source pins of DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ StartLevel }
        @cell{ Voltage level at beginning of waveform }
      @endrow
      @startrow
        @cell{ StopLevel }
        @cell{ Voltage level at end of waveform }
      @endrow
      @startrow
        @cell{ Points }
        @cell{ Number of points in waveform. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.DefineRampWaveform ("MyWaveform", MyPins, 0.01, 5.0, 1024);
DSP.LoadWaveform("MyWaveform");
    @endcode

    @par See Also

    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineTriangleWaveform() defines a triangle waveform.
    */
	static void DefineRampWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& StartLevel, 
								   const FloatM& StopLevel, const UnsignedM& Points);

    /**
    @par Synopsis

    - DSP.DefineNullWaveform (Waveform, Pins, Frequency, Amplitude, Phase, Offset);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument measure pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Frequency }
        @cell{ I }
        @cell{ Tone frequency }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Amplitude }
        @cell{ I }
        @cell{ Voltage level at peak of waveform. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Phase }
        @cell{ I }
        @cell{ Phase in radians. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Offset }
        @cell{ I }
        @cell{ DC offset in V. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Creates a sine waveform to be used by the DCTM and DCTM<sub>x</sub> AC stage for signal
    cancellation when the configuration is set to #DSP_CONFIG_NULL mode.
    @newline@newline
    Only applies to measure pins of the DCTM and DCTM<sub>x</sub> AC function.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Frequency }
        @cell{ Tone frequency in Hz }
      @endrow
      @startrow
        @cell{ Amplitude }
        @cell{ Voltage level at peak of waveform. }
      @endrow
      @startrow
        @cell{ Phase }
        @cell{ Phase in radians. }
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ DC offset in V. }
      @endrow
    @endtable

    @par Errors
    @newline
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @anchor AudioBuckingMeasure
    @par Audio Bucking Measure

<!--
    For descriptions of the bucking technique, see
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=DCTM&topic=subsection_DCTMBuckTechnique">DCTM Bucking DAC Technique</a>
    and <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=DCTM&topic=subsection_DCTMAudioBuck">DCTM Audio Signal Bucking</a>.
-->

    To capture a sinewave using the audio bucking technique:
    -# Use DefineNullWaveform() to define a null wave on the measure 
       pins of the expected measure frequency, but with amplitude and 
       phase set to 0.
    -# Use DefineWaveform() to define a capture wave on the measure 
       pins.
    -# Configure the measure pins to #DSP_CONFIG_DIRECT.
    -# Start the DUT signal to be measured if it is not already present.
    -# Select both the capture and the null waveforms, prepare, and start the measure.
    -# Measure the DUT signal normally. Use the version of 
       @ref ReadWaveform(const StringS& Waveform, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, FloatM& ClockPhase, const FloatM& SimClockPhase) "DSP.ReadWaveform()"
       that returns the clock phase.
    -# Compute the amplitude, phase, and offset of the
       captured data using @ref UTL_MATH::BestFitSine() "MATH.BestFitSine()".
    -# Use DefineNullWaveform() to define a null wave on the measure 
       pins of the measured frequency, with:
       - Amplitude set to the value just measured, divided by 2 if differential
       - Phase set to capturedPhase - clockPhase - (PI/2)
       - Offset (if any) set to the measured offset divided by 10/11, or divided by 20/11 if differential 
    -# Use DefineWaveform() to define a capture wave on the measure 
       pins. The capture will be of the residual after the fundamental
       is removed, so the expected maximum should be set accordingly.
    -# Configure the measure pins to #DSP_CONFIG_NULL.
    -# Select both the capture and the null waveforms, prepare, and start the measure.
    -# When the measure completes, use ReadWaveform() to read the residual signal.

    @par Example

    @code
    const FloatS PI = MATH.Rad(180.);
    FloatM1D first_msr(Samples), second_msr(Samples);
    FloatM1D first_msr_sim(Samples), second_msr_sim(Samples);
    FloatM ckPhase, phase_sim = 0;
    DSP.DefineNullWaveform("null", pinmh1, Frequency);
    DSP.SetFunction(pinmh1,DSP_FUNCTION_AC);
    DSP.SetConfiguration(pinmh1, DSP_CONFIG_DIRECT);
    DSP.Connect(pinmh1, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.DefineWaveform("msr", pinmh1);
    DSP.SetPoints("msr", Samples);
    DSP.SetRange("msr", Amplitude);
    DSP.Select("msr", pinmh1);
    DSP.Select("null", pinmh1);
    DSP.Prepare();
    //Start the DUT signal output if it is not already present.
    TIME.Wait(1ms);
    DSP.SetTimeout(100ms);
    DSP.Start(pinmh1);
    BoolM1D TimedOut = DSP.Wait(pinmh1);
    if (TimedOut.AnyEqual(true)) {
       // timeout occurred, handle it
    }
    BoolM1D clipping = DSP.ReadOverrangeFlag(pinmh1);
    if (clipping.AnyEqual(true)) {
        // signal too large for instrument range, handle the error
    }
    DSP.ReadWaveform("msr", pinmh1, first_msr, first_msr_sim, ckPhase, phase_sim);
    FloatM1D results = MATH.BestFitSine(first_msr, Frequency, 768kHz, Samples);

    //Set up the Audio Measure to measure the DUT signal again, using null mode, and an appropriate range setting.DSP.SetConfiguration(pinmh1, DSP_CONFIG_NULL);
    DSP.DefineNullWaveform("null", pinmh1, Frequency, results[0]/2.0, (results[1] - ckPhase - (PI/2)), results[2]/(20.0/11.0));
    DSP.SetRange("msr", 15mV);
    DSP.Select("msr", pinmh1);
    DSP.Select("null", pinmh1);
    DSP.Prepare();
    TIME.Wait(1ms);
    DSP.Start(pinmh1);
    TimedOut = DSP.Wait(pinmh1);
    if (TimedOut.AnyEqual(true)) {
       // timeout occurred, handle it
    }
    clipping = DSP.ReadOverrangeFlag(pinmh1);
    if (clipping.AnyEqual(true)) {
        // signal too large for instrument range, handle the error
    } else {
        DSP.ReadWaveform("msr", pinmh1, second_msr, second_msr_sim);
        FloatM1D ResidualPower = MATH.PowerFFT(second_msr);
        ResidualPower.SetValue(0, 0.0);             // cancel DC in residual
        ResidualPower.SetValue(FundamentalBin, 0.0);// cancel fundamental signal in residual
        FloatM Noise = MATH.Sum(ResidualPower);
        FloatM SignalToNoise = 10.0 * MATH.Log((results[0]*results[0])/Noise);
    }
    @endcode

    @par See Also

    - @ref ReadWaveform(const StringS& Waveform, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, FloatM& ClockPhase, const FloatM& SimClockPhase) "DSP.ReadWaveform()" - version of ReadWaveform which includes reading the internal clock phase.
    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineRampWaveform() defines a ramp waveform.
    */
	static void DefineNullWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& Frequency, 
																 const FloatM& Amplitude = 0.0, const FloatM& Phase = 0.0, const FloatM& Offset = 0.0);

    /**
    @par Synopsis
    
    - DSP.DefineTriangleWaveform (Waveform, Pins, StartLevel, PeakLevel, Points);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins associated with waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StartLevel }
        @cell{ I }
        @cell{ Voltage level at beginning of waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM PeakLevel }
        @cell{ I }
        @cell{ Voltage level at peak of waveform. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM Points }
        @cell{ I }
        @cell{ Number of points in waveform. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description
              
    Creates a named symmetrical triangular waveform buffer internally
    in the DSP instrument that will contain outgoing AWG data. Since
    the triangular waveform created is always symmetrical, the peak
    will be located in the center of the waveform and the number of points must
    always be even. The pin information is retained along with the waveform.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to source pins of DC function.
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ StartLevel }
        @cell{ Voltage level at beginning of waveform }
      @endrow
      @startrow
        @cell{ PeakLevel }
        @cell{ Voltage level at peak of waveform. }
      @endrow
      @startrow
        @cell{ Points }
        @cell{ Number of points in waveform. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples
    @code
DSP.DefineTriangleWaveform ("MyWaveform", MyPins, 0.01, 5.0, 256);
DSP.LoadWaveform("MyWaveform");
    @endcode

    @par See Also

    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineRampWaveform() defines a ramp waveform.
    */
    static void DefineTriangleWaveform(const StringS& Waveform, const PinML& Pins, const FloatM& StartLevel, const FloatM& PeakLevel, const UnsignedM& Points);

    /**
    @par Synopsis

    - Type = DSP.GetWaveformType (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPWaveformTypeS }
        @cell{ O }
        @cell{ Waveform Type }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the type for the named waveform.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Waveform type
          - #DSP_WAVEFORM_REAL - Real valued arbitrary waveform
          - #DSP_WAVEFORM_COMPLEX - Complex valued arbitrary waveform
          - #DSP_WAVEFORM_SINEWAVE - Sine waveform
          - #DSP_WAVEFORM_RAMP - Ramp waveform
          - #DSP_WAVEFORM_TRIANGLE - Triangle waveform
          - #DSP_WAVEFORM_NULL_SINEWAVE - Null sine waveform
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSPWaveformTypeS Type = DSP.GetWaveformType ("MyWaveform");
if (Type == DSP_WAVEFORM_REAL)
{
  // "MyWaveform" is an arbitrary waveform of real values
}
    @endcode

    @par See Also

    - DefineWaveform() defines a real-valued arbitrary waveform.
    - DefineComplexWaveform() defines a complex-valued arbitrary waveform.
    - DefineSineWaveform() defines a sine waveform.
    - DefineRampWaveform() defines a ramp waveform.
    - DefineTriangleWaveform() defines a triangle waveform.
    */
	static DSPWaveformTypeS GetWaveformType(const StringS& Waveform);

    /**
    @par Synopsis

    - DSP.DeleteWaveform (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Deletes an existing waveform that was created previously.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DeleteWaveform ("MyWaveform");
    @endcode

    @par See Also

    - DeleteAllWaveforms() deletes all waveforms.
    */
	static void DeleteWaveform(const StringS& Waveform);

    /**
    @par Synopsis

    - DSP.DeleteAllWaveforms ();

    @starttable
      @startrow
        @header{  }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ Supported: }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Deletes all existing waveforms that were created previously.

    @note 
    This API is not normally needed except if you run out of memory
    during debug. It deletes ALL loaded waveforms.

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DeleteAllWaveforms ();
    @endcode

    @par See Also

    - DeleteWaveform() deletes a single waveform.
    */
	static void DeleteAllWaveforms();

    /**
    @par Synopsis

    - Names = DSP.GetWaveformNames (Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ Array of waveform names associated with pin }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns an array of strings that represent all of the waveforms associated with a single pin.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Array of waveform names. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
StringS1D Names = DSP.GetWaveformNames (MyPin);
    @endcode

    @par See Also

    - GetSequenceNames() returns names of all sequences defined.
    */
	static StringS1D GetWaveformNames(const PinM& Pin);
  /** @} */

  /** @defgroup DSP_SEQ Sequencing
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.DefineSequence (Sequence, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Sequence }
        @cell{ I }
        @cell{ Named sequence }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Creates a named sequence that will act as a container for multiple
    wavelets (waveforms) that are to be played together by the SWG
    internal sequencer. This is not valid for the AWGHSB.
    @newline@newline
    Note that SWG includes a sequencer which allows the output of
    multiple waveforms in a tightly controlled order. The sequencer
    can be used, for example, to produce video waveforms. Flags
    allow hand-shaking between sequencer activities runtime code.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Sequence }
        @cell{ Sequence name }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DefineSequence ("MySequence", MyPins);
    @endcode

    @par See Also

    - DeleteSequence() deletes a sequence.
    - DeleteAllSequences() deletes all sequences.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    - GetSequenceNames() returns all sequence names for a single pin.
    */
	static void DefineSequence(const StringS& Sequence, const PinML& Pins);

    /**
    @par Synopsis

    - DSP.DeleteSequence (Sequence);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Sequence }
        @cell{ I }
        @cell{ Named sequence }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Deletes the definition of a named sequence for the SWG internal sequencer.
    This is not valid for the AWGHSB.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Sequence }
        @cell{ Sequence name }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DeleteSequence ("MySequence");
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteAllSequences() deletes all sequences.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetSequenceNames() returns all sequence names for a single pin.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    */
	static void DeleteSequence(const StringS& Sequence);

    /**
    @par Synopsis

    - DSP.DeleteAllSequences ();

    @starttable
      @startrow
        @header{ }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ Supported: }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Deletes the definition of all named sequences for the SWG internal
    sequencer. This is not valid for the AWGHSB.

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.DeleteAllSequences();
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteSequence() deletes a sequence.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetSequenceNames() returns all sequence names for a single pin.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    */
	static void DeleteAllSequences();

    /**
    @par Synopsis

    - Names = DSP.GetSequenceNames (Pin);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ Pin }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringS1D }
        @cell{ O }
        @cell{ Array of sequence names associated with pin }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns an array of strings that represent all of the sequences associated with a single pin.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Array of sequence names. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
StringS1D SeqNames = DSP.GetSequenceNames (MyPin);
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteSequence() deletes a sequence.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    */
	static StringS1D GetSequenceNames(const PinM& Pin);
	
    /**
    @par Synopsis

    - DSP.AddWavelet (Sequence, Settings);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Sequence }
        @cell{ I }
        @cell{ Name of sequence }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPSequenceSetupStruct Settings }
        @cell{ I }
        @cell{ Sequence settings }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Adds a wavelet (a wavelet is a waveform used within a sequence) to
    the named sequence using the settings passed as an argument to this
    statement. Multiple wavelets based on the same waveform can be added
    to a sequence.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Sequence }
        @cell{ Sequence name }
      @endrow
      @startrow
        @cell{ Settings }
        @startcell
          Sequence parameters
          - WaveletName - Name of waveform that comprises this wavelet.
            This tells AddWavelet() which waveform to use as the wavelet
            in this sequence.
          - NotInPhase - Starts wavelet from the current position
            (otherwise it is started from the beginning).
          - LoopToWavelet - Name of previously added wavelet to jump to after this
            wavelet. If the string is empty the execution continues normally.
          - LoopCount - Number of times (maximum 1022) the jump to the defined LoopToWavelet should
            be performed. The jump is performed infinite times when the value
            of this variable is 0, looping until the EndTrigger occurs. 
            This value differs from and overrides any loop count
            set for the waveform via the SetLoopCount() statement.
          - RepeatCount - RepeatCount defines the number of times the
            waveform will be repeated before execution continues to the
            next sequence element. The number of times to repeat can be
            any value from 0 (the waveform plays continuously until the
            EndTrigger occurs), 1 (the waveform plays once) to 1023 (the
            waveform plays 1023 times).
          - ExtraSamples - Number of extra samples to play after looping this wavelet. Must be divisible by 4.
          - Flag - Sequencer flag to set after beginning of the execution of this wavelet.
          - FlagValue - Value to set the internal sequencer flag to.
          - EnableMarkers - Enable marker output.
          - JumpMode - Controls branching upon the #DSP_TRIGGER_NEXT trigger. There are two modes:
          <ul>
            <li>#DSP_JUMP_IMMEDIATE - Jump to next wavelet as soon as trigger is detected.</li>
            <li>#DSP_JUMP_SEAMLESS - Wait for current wavelet to finish before jumping to next wavelet.</li>
          </ul>
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
FloatS1D Seg1AwavData = MATH.SineBin(N, src_range, 1);
FloatS1D Seg2AwavData = MATH.SineBin(N, src_range, 2);
FloatS1D Seg3AwavData = MATH.SineBin(N, src_range, 3);

DSP.DefineWaveform ("MySineWave1", src_pins);
DSP.DefineWaveform ("MySineWave2", src_pins);
DSP.DefineWaveform ("MySineWave3", src_pins);
DSP.DefineSequence ("MySrcName", src_pins);
// Range can't change between loadwaveform & prepare
DSP.SetRange ("MySrcName", src_range);    
DSP.SetRange ("MySineWave1", src_range);
DSP.SetRange ("MySineWave2", src_range);
DSP.SetRange ("MySineWave3", src_range);    
DSP.LoadWaveform ("MySineWave1", Seg1AwavData);
DSP.LoadWaveform ("MySineWave2", Seg2AwavData);
DSP.LoadWaveform ("MySineWave3", Seg3AwavData);    

DSPSequenceSetupStruct settings;
    settings.WaveformName = "MySineWave1";
    settings.WaveletName = "MySineWavelet1";
    settings.LoopCount = 0;
    settings.RepeatCount = 1;
    settings.ExtraSamples = 0;    
    settings.JumpMode = DSP_JUMP_SEAMLESS;    
DSP.AddWavelet ("MySrcName", settings);
    settings.WaveformName = "MySineWave2";
    settings.WaveletName = "MySineWavelet2";    
    settings.LoopCount = 0;
    settings.RepeatCount = 1;
    settings.ExtraSamples = 0;    
    settings.JumpMode = DSP_JUMP_SEAMLESS; 
DSP.AddWavelet ("MySrcName", settings);
    settings.WaveformName = "MySineWave3";
    settings.WaveletName = "MySineWavelet3";
    settings.LoopCount = 0;
    settings.RepeatCount = 1;
    settings.ExtraSamples = 0;
    settings.EnableJump = true;
    settings.JumpMode = DSP_JUMP_SEAMLESS;
    settings.LoopToWavelet = "MySineWavelet1"; // Loop back to 1st wavelet
DSP.AddWavelet ("MySrcName", settings);
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteSequence() deletes a sequence.
    - DeleteAllSequences() deletes all sequences.
    - GetSequenceNames() returns all sequence names for a single pin.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    */
	static void AddWavelet(const StringS& Sequence, const DSPSequenceSetupStruct& Settings);

    /**
    @par Synopsis

    - Settings = DSP.GetWaveletSettings (Sequence, Index);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Sequence }
        @cell{ I }
        @cell{ Sequence name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS Index }
        @cell{ I }
        @cell{ Index of wavelet to retrieve. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPSequenceSetupStruct }
        @cell{ O }
        @cell{ Settings for wavelet specified by waveform name and sequence name. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the wavelet's sequence settings for the named sequence.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Sequence }
        @cell{ Name of sequence }
      @endrow
      @startrow
        @cell{ Index }
        @cell{ Index of wavelet to retrieve }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Sequence Settings in DSPSequenceSetupStruct }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - Issued when the index is out of the range of defined wavelets for this sequence.

    @par Examples

    @code
for (UnsignedS idx = 0; idx < DSP.GetWaveletCount("MySequence"); ++idx)
{
  DSPSequenceSetupStruct Settings = DSP.GetWaveletSettings("MySequence", idx);
  StringS WaveformName = Settings.WaveformName;
}
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteSequence() deletes a sequence.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetSequenceNames() returns all sequence names for a single pin.
    - GetWaveletCount() returns the number of wavelets in a sequence.
    */
	static DSPSequenceSetupStruct GetWaveletSettings(const StringS& Sequence, const UnsignedS& Index);

    /**
    @par Synopsis

    - Count = DSP.GetWaveletCount (Sequence);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Sequence }
        @cell{ I }
        @cell{ Sequence name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS Count }
        @cell{ O }
        @cell{ Number of wavelets in sequence. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the number of wavelets contained in a named sequence.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Sequence }
        @cell{ Name of sequence }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Number of wavelets in sequence }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
UnsignedS Count = DSP.GetWaveletCount ("MySequence");
    @endcode

    @par See Also

    - DefineSequence() defines a sequence.
    - DeleteSequence() deletes a sequence.
    - AddWavelet() adds a single wavelet to an existing sequence.
    - GetWaveletSettings() returns the settings associated with a sequence.
    - GetSequenceNames() returns all sequence names for a single pin.
    */
	static UnsignedS GetWaveletCount(const StringS& Sequence);
  /** @} */

  /** @defgroup DSP_WAVE Waveforms
  @{
  @ingroup DSPAPIs
  */
	// Access to sine waveform specific data
    /**
    @par Synopsis

    - Voltage = DSP.GetSineAmplitude (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Sine waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Amplitude }
        @cell{ O }
        @cell{ Amplitude }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the amplitude for a sine waveform previously defined with
    the DefineSineWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a sine waveform
    (previously created with DefineSineWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Sine waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Amplitude of sine waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM Amplitude = DSP.GetSineAmplitude ("MyWaveform");
    @endcode

    @par See Also

    - GetSineOffset() gets the offset of a sine waveform.
    - GetSineFrequency() gets the frequency of a sine waveform.
    - GetSinePhase() gets the phase of a sine waveform.
    */

	static FloatM GetSineAmplitude(const StringS& Waveform);
    /**
    @par Synopsis

    - Offset = DSP.GetSineOffset (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Sine waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Offset }
        @cell{ O }
        @cell{ Offset }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the offset for a sine waveform previously defined with the
    DefineSineWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a sine waveform
    (previously created with DefineSineWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Sine waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Offset of sine waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM Offset = DSP.GetSineOffset ("MyWaveform");
    @endcode

    @par See Also

    - GetSineAmplitude() gets the amplitude of a sine waveform.
    - GetSineFrequency() gets the frequency of a sine waveform.
    - GetSinePhase() gets the phase of a sine waveform.
    */

	static FloatM GetSineOffset(const StringS& Waveform);
    /**
    @par Synopsis

    - Freq = DSP.GetSineFrequency (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Sine waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Frequency }
        @cell{ O }
        @cell{ Frequency }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the frequency for a sine waveform previously defined with
    the DefineSineWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a sine waveform
    (previously created with DefineSineWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Sine waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Frequency of sine waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM Frequency = DSP.GetSineFrequency ("MyWaveform");
    @endcode

    @par See Also

    - GetSineAmplitude() gets the amplitude of a sine waveform.
    - GetSineOffset() gets the offset of a sine waveform.
    - GetSinePhase() gets the phase of a sine waveform.
    */
	static FloatM GetSineFrequency(const StringS& Waveform);

    /**
    @par Synopsis

    - Phase = DSP.GetSinePhase (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Sine waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM Phase }
        @cell{ O }
        @cell{ Phase }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the phase for a sine waveform previously defined with the
    DefineSineWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a sine waveform
    (previously created with DefineSineWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Sine waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Phase of sine waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM Phase = DSP.GetSinePhase ("MyWaveform");
    @endcode

    @par See Also

    - GetSineAmplitude() gets the amplitude of a sine waveform.
    - GetSineOffset() gets the offset of a sine waveform.
    - GetSineFrequency() gets the frequency of a sine waveform.
    */
	static FloatM GetSinePhase(const StringS& Waveform);

	// Access to ramp waveform specific data
    /**
    @par Synopsis

    - StartLevel = DSP.GetRampStartLevel (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Ramp waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StartLevel }
        @cell{ O }
        @cell{ Start level }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the start level for a ramp waveform previously defined with
    the DefineRampWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a ramp waveform
    (previously created with DefineRampWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Ramp waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Start level of ramp waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM StartV = DSP.GetRampStartLevel ("MyWaveform");
    @endcode

    @par See Also

    - GetRampStopLevel() gets the stop level of a ramp waveform.
    */
	static FloatM GetRampStartLevel(const StringS& Waveform);

    /**
    @par Synopsis

    - StopLevel = DSP.GetRampStopLevel (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Ramp waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StopLevel }
        @cell{ O }
        @cell{ Stop level }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the stop level for a ramp waveform previously defined with
    the DefineRampWaveform() statement. If the specified waveform name
    represents a valid waveform, but this waveform is not a ramp waveform
    (previously created with DefineRampWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Ramp waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Stop level of ramp waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM StopV = DSP.GetRampStopLevel ("MyWaveform");
    @endcode

    @par See Also

    - GetRampStartLevel() gets the start level of a ramp waveform.
    */
	static FloatM GetRampStopLevel(const StringS& Waveform);
	
	// Access to triangle waveform specific data
    /**
    @par Synopsis

    - StartLevel = DSP.GetTriangleStartLevel (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Triangle waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM StartLevel }
        @cell{ O }
        @cell{ Start level }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the start level for a triangle waveform previously defined with
    DefineTriangleWaveform(). If the specified waveform name represents
    a valid waveform, but this waveform is not a triangle waveform (previously
    created with DefineTriangleWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Triangle waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Start level of triangle waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM StartLevel = DSP.GetTriangleStartLevel ("MyWaveform");
    @endcode

    @par See Also

    - GetTrianglePeakLevel() gets the peak level of a triangle waveform.
    */
	static FloatM GetTriangleStartLevel(const StringS& Waveform);

    /**
    @par Synopsis

    - Peak = DSP.GetTrianglePeakLevel (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Triangle waveform name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM PeakLevel }
        @cell{ O }
        @cell{ Peak level }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Gets the peak level for a triangle waveform previously defined with
    DefineTriangleWaveform(). If the specified waveform name represents a valid
    waveform, but this waveform is not a triangle waveform (previously created
    with DefineTriangleWaveform()), then an error is reported.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Triangle waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Peak level of triangle waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM PeakLevel = DSP.GetTrianglePeakLevel ("MyWaveform");
    @endcode

    @par See Also

    - GetTriangleStartLevel() gets the start level of a triangle waveform.
    */
	static FloatM GetTrianglePeakLevel(const StringS& Waveform);
    
	// Access to common waveform specific data
    /**
    @par Synopsis

    - DSP.SetLoopCount (Waveform, Count);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM Count }
        @cell{ I }
        @cell{ Loop count }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    This API specifies how many times the waveform will be repeated.
    For AWGs this is how many times the instrument will play out the waveform, 0 meaning continuously.
    For digitizers this means how many times the instrument will repeat the capture. 
    @newline
    
    @note This setting does not apply when the waveform is used as a sequence wavelet.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Count }
        @cell{ Number of loops. If count is equal to 0 the instrument will loop the waveform continuously. }
      @endrow
    @endtable

    @anchor DSPLoopCountLimits    
    @par Restrictions

    @starttable
      @startrow
        @header{ Instrument }
        @header{ Minimum Loop Count }
        @header{ Maximum Loop Count }
        @header{ Supports Infinite Loop <br>(<tt>Count == 0</tt>) }
      @endrow
      @startrow
        @cell{ AWG-HSB and SWG }
        @cell{ 1 }
        @cell{ 65534 }
        @cell{ X }
      @endrow
      @startrow
        @cell{ AWGHR }
        @cell{ 1 }
        @cell{ 65536 }
        @cell{ X }
      @endrow
      @startrow
        @cell{ AWGMW }
        @cell{ 1 }
        @cell{ No practical limit }
        @cell{ X }
      @endrow
      @startrow
        @cell{ Dig-HSB }
        @cell{ 1 }
        @cell{ 65534 }
        @emptycell
      @endrow
      @startrow
        @cell{ AWGPRISM }
        @cell{ 0 }
        @cell{ 0 }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DIGPRISM }
        @cell{ 1 }
        @cell{ 1, Use sequencer capability to capture multiple (\> 1) waveforms }
        @emptycell
      @endrow
    @endtable
              
    Since Dig-HSB and DIGPRISM doesn't support infinite loop, a loop count of 0 is set to 1 by those drivers.
              
    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetLoopCount ("MyWaveform", 10);
    @endcode

    @par See Also

    - GetLoopCount() gets the loop count for waveform.
    */
	static void SetLoopCount(const StringS& Waveform, const UnsignedM& Count);

    /**
    @par Synopsis

    - Count = DSP.GetLoopCount (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM Count }
        @cell{ O }
        @cell{ Loop count }
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Gets the loop count of the waveform previously set
    by SetLoopCount().
    For AWGs this is how many times the instrument will play out the waveform, 0 meaning continuously.
    For digitizers this means how many times the instrument will repeat the capture. 

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Number of loops. If count is equal to 0 the instrument will loop the waveform continuously. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
UnsignedM LoopCount = DSP.GetLoopCount ("MyWaveform");
    @endcode

    @par See Also

    - SetLoopCount() sets the loop count for waveform.
    */
    static UnsignedM GetLoopCount(const StringS& Waveform);

    /** @} */
    /** @addtogroup DSP_SAMPLE_CLOCKS
    @{
    @ingroup DSPAPIs
    */
    /**
    @par Synopsis

    - DSP.SetSampleRate (Name, Rate);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM Rate }
        @cell{ I }
        @cell{ Sample rate }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Sets the sampling rate of the instrument for the Waveform or Sequence
    specified. Setting the sample rate implies use of the instrument's
    internal clock (as opposed to an external or DUT based clock)
    as the sample clock source. Therefore, if the instrument's clock
    is currently sourced from an external or fixed internal clock,
    the instrument reverts to using the internal clock circuitry
    at the specified sample frequency.
    @newline@newline
    @note A fault will be generated when using SetSampleRate statement for
    sine waves created with the DefineSineWaveform() statement. For this case,
    the sample rate is always determined by the driver using the frequency and
    number of points specified in the DefineSineWaveform() statement.
    
    <b>MultiWave Instrument</b>@newline
    For the MultiWave instrument, the driver will resolve the requested
    sample rate to a PLL frequency and clock divider value that
    will drive the sample clock hardware. The allowed sample rates
    depend on the resolution and are shown below:

    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Instrument Type }
        @header{ Mode }
      @endrow
      @startrow
        @cell{ 48Ksamples/sec to 2.5Msamples/sec }
        @cell{ DIGMW }
        @cell{ High Resolution }
      @endrow
      @startrow
        @cell{ 1Msamples/sec to 130Msamples/sec }
        @cell{ DIGMW }
        @cell{ High Speed }
      @endrow
      @startrow
        @cell{ 16Ksamples/sec to 768Ksamples/sec }
        @cell{ AWGMW }
        @cell{ High Resolution }
      @endrow
      @startrow
        @cell{ 0samples/sec to 250Msamples/sec }
        @cell{ AWGMW }
        @cell{ High Speed }
      @endrow
    @endtable
    @newline
    <b>HSB Instrument</b>@newline
    For the HSB instrument, setting the sample rate will resolve
    to a number of setup changes depending upon whether the instrument
    is in downconversion mode or not. The driver will resolve the specified
    effective sample rate requested into an ADC rate and a decimation value as
    required. The following tables will illustrate these dependencies.
    @newline@newline
    <i>Revisions prior to baseline 3</i>@newline
    Low sampling mode disabled:
    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Setup }
      @endrow
      @startrow
        @cell{ 50MHz to 105MHz }
        @cell{ Normal capture }
      @endrow
    @endtable
    @newline
    Low sampling mode enabled:
    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Setup }
      @endrow
      @startrow
        @cell{ 50MHz to 105MHz }
        @cell{ Normal capture }
      @endrow
      @startrow
        @cell{ 763Hz to 50MHz }
        @cell{ Point clock divider used with oversampling (no anti-alias filtering) }
      @endrow
    @endtable
    @newline
    <i>Baseline 3 or higher revisions</i>@newline
    Baseband capture (real data, no downconversion) and low sampling mode disabled:
    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Setup }
      @endrow
      @startrow
        @cell{ 50MHz to 105MHz }
        @cell{ Normal capture }
      @endrow
      @startrow
        @cell{ 3.125MHz to 50MHz }
        @cell{ Decimation used }
      @endrow
      @startrow
        @cell{ 763Hz to 3.125MHz }
        @cell{ Decimation used in conjunction with point clock divider }
      @endrow
    @endtable
    @newline
    Baseband capture (real data, no downconversion) and low sampling mode enabled:
    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Setup }
      @endrow
      @startrow
        @cell{ 50MHz to 105MHz }
        @cell{ Normal capture }
      @endrow
      @startrow
        @cell{ 12.21KHz to 50MHz }
        @cell{ Point clock divider used with oversampling }
      @endrow
    @endtable
    @newline
    Downconversion (complex data, low sampling mode will be disabled automatically):
    @starttable
      @startrow
        @header{ Sample Rate }
        @header{ Setup }
      @endrow
      @startrow
        @cell{ 763Hz to 50MHz }
        @cell{ Decimation used }
      @endrow
    @endtable
    @newline
    <b>DCTM Instrument</b>@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins of the AC function. Other pins/functions have fixed sample rates.
    @newline@newline

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Rate }
        @cell{ Frequency that will control the clock attributes }
      @endrow
    @endtable
    @newline
    <b>PRISM Instrument</b>@newline
    For AWGPRISM the sample rate is defined by the DefineSineWaveform() statement.
    For DIGPRISM, as the sample clock spans a single octave and each supported decimation stages
    decimate the sample clock by a factor of two, the system software automatically compute the
    decimation ratio (decimation stages to use) based on the user supplied sample rate. For DIGPRISM,
    only a single sample rate per instrument is supported. Detection of multiple sample rates per
    instrument will result in user error as part of the Prepare() statement.@newline
    The following table identifies the various decimation ratio (decimation stages) selected by
    the DIGPRISM instrument based on the user supplied decimation sample rates.@newline

    @starttable
      @startrow
        @header{ User defined decimation sample rate }
        @header{ Decimation Ratio (Decimation Stages) }
      @endrow
      @startrow
        @cell{ Greater than 400 Msps }
        @cell{ Error: Max limit fo 400 Msps }
      @endrow
      @startrow
        @cell{ 200 Msps + 1 to 400 Msps }
        @cell{ 1 (0) }
      @endrow
      @startrow
        @cell{ 100 Msps + 1 to 200 Msps }
        @cell{ 2 (1) }
      @endrow
      @startrow
        @cell{ 50 Msps + 1 to 100 Msps }
        @cell{ 4 (2) }
      @endrow
      @startrow
        @cell{ 25 Msps + 1 to 50 Msps }
        @cell{ 8 (3) }
      @endrow
      @startrow
        @cell{ 12.5 Msps + 1 to 25 Msps }
        @cell{ 16 (4) }
      @endrow
      @startrow
        @cell{ 6.25 Msps + 1 to 12.5 Msps }
        @cell{ 32 (5) }
      @endrow
      @startrow
        @cell{ 3.215 Msps + 1 to 6.25 Msps }
        @cell{ 64 (6) }
      @endrow
      @startrow
        @cell{ 1.5625 Msps + 1 to 3.125 Msps }
        @cell{ 128 (7) }
      @endrow
      @startrow
        @cell{ 781.25 Ksps to 1.5625 Msps }
        @cell{ 256 (8) }
      @endrow
      @startrow
        @cell{ Less than 781.25 Ksps }
        @cell{ Error: Min limit of 781.25 Ksps }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_CONTEXT - This statement was called on a waveform created previously with the DefineSineWaveform() statement.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetSampleRate ("MyWaveform", 10e6);
    @endcode

    @par See Also

    - GetSampleRate() gets the sample rate of the waveform or sequence.
    */
    static void SetSampleRate(const StringS& Name, const FloatM& Rate);

    /**
    @par Synopsis

    - Rate = DSP.GetSampleRate (Name, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Sample rate }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the sampling rate of the instrument.
    This setting will not take effect until a Prepare() statement was used for
    digitizers or a LoadWaveform() statement was used for generators.
    Any attempt to read back this setting prior to issuing either a Prepare()
    or LoadWaveform() will return #UTL_VOID.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Returns the effective sample rate for capture }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
FloatM1D SampleRate = DSP.GetSampleRate ("MyWaveform", MyPins);
    @endcode

    @par See Also

    - SetSampleRate() sets the sample rate of the waveform or sequence.
    */
    static FloatM1D GetSampleRate(const StringS& Name, const PinML& Pins);
  /** @} */

  /** @defgroup DSP_MEASURE Waveform Measure
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.SetSamplesPerPoint (Waveform, Samples, Mode)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ * }
      @endrow
      @startrow
        @cell{ UnsignedS Points }
        @cell{ I }
        @cell{ Number of samples per point }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ * }
      @endrow
      @startrow
        @cell{ DSPMeasureModeS }
        @cell{ I }
        @stackcell2{ #DSP_MEASURE_AVERAGE, #DSP_MEASURE_SAMPLES }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Sets the number of samples to be captured or averaged for each point based
    on the mode for the DCTM and DCTM<sub>x</sub> instrument.
    @newline
    Only applies to measure pins of DCTM and DCTM<sub>x</sub> DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Samples }
        @cell{ Number of samples per points (default is 1) }
      @endrow
      @startrow
        @cell{ Mode }
        @startcell
          Measure Mode
          - #DSP_MEASURE_AVERAGE - samples will be averaged (default)
          - #DSP_MEASURE_SAMPLES - samples will be captured
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetSamplesPerPoint ("MyWaveform", 8, DSP_MEASURE_AVERAGE);
    @endcode

    @par See Also

    - GetSamplesPerPoint() gets the number of points that can be stored in waveform.
    - SetPoints() sets the number of points that can be stored in waveform.
    - GetPoints() gets the number of points that can be stored in waveform.
    */
    static void SetSamplesPerPoint(const StringS& Waveform, const UnsignedS& Samples, const DSPMeasureModeS& Mode);

    /**
    @par Synopsis

    - Samples = DSP.GetSamplesPerPoint (Waveform)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS }
        @cell{ O }
        @cell{ Number of samples per points }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Gets the number of samples per point in a waveform. All DIGs should return 1.
    @newline
    Only applies to measure pins of DCTM and DCTM<sub>x</sub> DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Number of samples per point in a waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
UnsignedM SamplesPerPoint = DSP.GetSamplesPerPoint ("MyWaveform");
    @endcode

    @par See Also

    - SetSamplesPerPoint() sets the number of samples pre point in waveform.
    */
    static UnsignedS GetSamplesPerPoint(const StringS& Waveform);

    /**
    @par Synopsis

    - MeasMode = DSP.GetMeasureMode (Waveform)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPMeasureModeS }
        @cell{ O }
        @stackcell2{ #DSP_MEASURE_AVERAGE, #DSP_MEASURE_SAMPLES }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the measurement mode of either raw capture or averaged capture.
    @newline
    Only applies to measure pins of DCTM and DCTM<sub>x</sub> DC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Measure Mode
          - #DSP_MEASURE_AVERAGE - samples will be averaged
          - #DSP_MEASURE_SAMPLES - samples will be captured
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSPMeasureModeS MeasMode = DSP.GetMeasureMode ("MyWaveform");
    @endcode

    @par See Also

    - SetSamplesPerPoints() sets the number of samples points in waveform.
    */
    static DSPMeasureModeS GetMeasureMode(const StringS& Waveform);

    /**
    @par Synopsis

    - Flags = DSP.GetMeasureInvertFlag (Pins)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D }
        @cell{ O }
        @cell{ True if captured waveform (or sequence) data is inverted }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns true if the captured waveform (or sequence) data is inverted.@newline
    The captured waveform measure data may be inverted when capturing waveforms
    with single ended negative side pins on a differential digitizer.
    This is the case with the Multiwave instrument.@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ True if captured waveform data is inverted. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM2D Data;
DSP.ReadWaveform("MyWaveform", MyPins, Data, SimulatedData);
BoolM IsMeasureInvertedM = DSP.GetMeasureInvertFlag(MyPin);
BoolM1D IsMeasureInvertedM1D = DSP.GetMeasureInvertFlag(MyPins);
if (IsMeasureInvertedM1D.AnyEqual(true)) { // there is at least one inverted capture
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
    for (int pinIndex = 0, numPins = MyPins.GetNumPins(); pinIndex < numPins; ++pinIndex) {
      if (IsMeasureInvertedM1D[*siter][pinIndex] == true) {
        FloatS1DRef captures(Data[*siter][pinIndex]);
        captures *= -1.0; // invert captured samples
      }
    }
  }
}
    @endcode

    @par See Also

    - ReadWaveform() reads data into waveform.
    */
    static BoolM GetMeasureInvertFlag(const PinM &Pin);
    /** See @ref GetMeasureInvertFlag() */
    static BoolM1D GetMeasureInvertFlag(const PinML &Pins);

    /**
    @par Synopsis

    - DSP.EnableTimeDomainCalibration (Pins)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Enables frequency response calibration to be applied to the sampled data into memory through an FIR filter.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DefineWaveform("MyMsrWaveform", MyMsrPins);
DSP.EnableTimeDomainCalibration(MyMsrPins);
DSP.Select("MyMsrWaveform", MyMsrPins);
DSP.Prepare();
DSP.Start(MyMsrPins);
FloatM2D MeasData;
DSP.ReadWaveform("MyMsrWaveform", MyMsrPins, MeasData, SimulatedData);
    @endcode

    @par See Also

    - DisableTimeDomainCalibration() disables frequency response calibration.
    - ReadWaveform() reads data into waveform.
    */
    static void EnableTimeDomainCalibration(const PinML &Pins);

    /**
    @par Synopsis

    - DSP.DisableTimeDomainCalibration (Pins)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Disables frequency response calibration from being applied to the sampled data into memory through an FIR filter.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSP.DefineWaveform("MyMsrWaveform", MyMsrPins);
DSP.DisableTimeDomainCalibration(MyMsrPins);
DSP.Select("MyMsrWaveform", MyMsrPins);
DSP.Prepare();
DSP.Start(MyMsrPins);
FloatM2D MeasData;
DSP.ReadWaveform("MyMsrWaveform", MyMsrPins, MeasData, SimulatedData);
    @endcode

    @par See Also

    - EnableTimeDomainCalibration() enables frequency response calibration.
    - ReadWaveform() reads data into waveform.
    */
    static void DisableTimeDomainCalibration(const PinML &Pins);
  /** @} */

  /** @defgroup DSP_WAVE Waveforms
  @{
  @ingroup DSPAPIs
  */

    /**
    @par Synopsis

    - DSP.SetPoints (Waveform, Points)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM Points }
        @cell{ I }
        @cell{ Number of points in waveform }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Sets the number of points in an arbitrary waveform. The number
    of points is not necessarily the number of samples. By default,
    there is one sample per point. However, it is possible to ask
    for multiple samples per point using the SetSamplesPerPoint() statement
    for use with the DCTM and DCTM<sub>x</sub>, which can measure in an averaging mode.
    @newline@newline
    For AWG usage, the number of points is defined in when a waveform
    is created either explicitly as in the case of a ramp or triangle
    wave or implicitly with the number of points passed to the LoadWaveform()
    statement when an arbitrary waveform is loaded.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Points }
        @cell{ Number of points in capture buffer or in a waveform }
      @endrow
    @endtable

    @par Restrictions
    SetPoints only applies to arbitrary waveform.

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins or Waveform is not an arbitrary waveform.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetPoints ("MyArbitraryWaveform", 4096);
    @endcode

    @par See Also

    - GetPoints() gets the number of points that can be stored in waveform.
    */
	static void SetPoints(const StringS& Waveform, const UnsignedM& Samples);

    /**
    @par Synopsis

    - Samples = DSP.GetPoints (Waveform)

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedM }
        @cell{ O }
        @cell{ Number of points }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Gets the number of points in a waveform.@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Number of points in a waveform }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
UnsignedM Points = DSP.GetPoints ("MyWaveform");
    @endcode

    @par See Also

    - SetPoints() sets the number of points that can be stored in waveform.
    */
    static UnsignedM GetPoints(const StringS& Waveform);
  /** @} */

  /** @defgroup DSP_MEASURE Waveform Measure
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.SetUTPAveraging (Waveform, NumAverages);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedS NumAverages }
        @cell{ I }
        @cell{ Number of averages to be performed }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Sets the number of averages to be performed before data can be
    read back from digitizer. In the DIGHSB (and possibly future instruments),
    this is done by the digitizer. In all other instruments, it will be done
    by the driver. So, in all cases, the driver will return averaged data.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins of AC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ NumAverages }
        @cell{ Indicates the number of averages to be performed. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetUTPAveraging ("MyWaveform", 5);
    @endcode

    @par See Also

    - GetUTPAveraging() gets the number of averages used in waveform.
    */
	static void SetUTPAveraging(const StringS& Waveform, const UnsignedS& Averages);

    /**
    @par Synopsis

    - NumAverages = DSP.GetUTPAveraging (Waveform);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ UnsignedS }
        @cell{ O }
        @cell{ Number of averages to be performed }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Gets the number of averages to be performed when data is read from capture buffers.
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins of AC function.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Returns number of averages to be performed }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
UnsignedS Averages = DSP.GetUTPAveraging ("MyWaveform");
    @endcode

    @par See Also

    - SetUTPAveraging() sets the number of averages used in waveform.
    */
    static UnsignedS GetUTPAveraging(const StringS& Waveform);
  /** @} */

  /** @defgroup DSP_WAVE Waveforms
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis
    
    - DSP.LoadWaveform (Waveform);
    - DSP.LoadWaveform (Waveform, Scaling);
    - DSP.LoadWaveform (Waveform, Data);
    - DSP.LoadWaveform (Waveform, Data, Scaling);
    - DSP.LoadWaveform (Waveform, Pins, Data);
    - DSP.LoadWaveform (Waveform, Pins, Data, Scaling);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pin }
        @cell{ I }
        @cell{ Nighthawk AWG Pin }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Data }
        @cell{ I }
        @cell{ Waveform data }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolS Scaling }
        @cell{ I }
        @cell{ Set to True to enable waveform scaling }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description
    
    Loads waveform data for output via the AWG portion of DSP instrument.
    @newline@newline
    The first two statement signatures (without data argument) are
    used for ramp or sine waves where the data to be output will
    be calculated or generated by the driver itself based upon the
    arguments when the sine or ramp wave was originally created.
    The statements with a Data argument are used for arbitrary waves (real or
    complex) where the data must be generated in the application
    itself and passed into LoadWaveform().
    @newline@newline
    If the data is complex, then it must be formatted as real/imaginary pairs
    of data that are interleaved (i.e. R<sub>0</sub>, I<sub>0</sub>,
    R<sub>1</sub>, I<sub>1</sub>, R<sub>2</sub>, I<sub>2</sub>, ...,
    R<sub>N</sub>, I<sub>N</sub>).
    @newline@newline
    In the case of arbitrary waves, the number of points is set to the number
    of real/imaginary pair value in Data.
    @newline@newline
    For arbitrary waveforms, several API's will affect the waveform characteristics between
    the DefineWaveform and LoadWaveform. For Multiwave, SetResolution is important.
    DSP_RESOLUTION_HS is the default. If High Resolution is wanted, SetResolution to
    DSP_RESOLUTION_HR is required before LoadWaveform. If a certain range is desired,
    SetRange is required before LoadWaveform. Otherwise Unison will pick the range based on
    the smallest range for the peak to peak amplitude of the data.
    @newline@newline
    Scaling may be needed in the case of SWG 
    <a href="ReferenceHelpDir/wwhelp/wwhimpl/api.htm?context=SWG_and_AWG-HSB&topic=subsection_SWGWaveInterp">Waveform Interpolation</a>
    because the interpolation could cause the waveform to exceed the range
    of +/-1. If this happens, there will be clipping and the associated signal
    distortion. To avoid the clipping, set Scaling true; the driver  
    scales the waveform down to the point where the
    interpolated version of the signal always falls within +/-1.

	Scaling is only valid for instruments which perform hardware interpolation and is meant
	to prevent clipping due to hardware interpolation. It's useful when the waveform data contains
	points very close to +/-1 for normalized waveforms.

    The statements which take a Pin argument are for the Nighthawk. On
    Nighthawk, all AWGNH resources on the same brick must be  programmed
    with the same waveform definition. In a system with two bricks, a
    single waveform may span both bricks, or they may be programmed
    separately. The Pin argument allows AWGNH resources to be loaded
    with separate waveform data on the same Waveform.
    
    When using the LoadWaveform() statement with the Multiwave instrument, the offset is calculated by:
    VwaveformDC = (DataMaxV + DataMinV) / 2. 
    For example, in the case of a waveform with DataMin = 0V and DataMax = 4.5V, this would yield an offset of 2.25V.
    The offset is then combined with the common mode voltage in the Prepare() to produce the final offset voltage.
    +/-Voutput = VcommonMode +/- VwaveformDC
    
    Waveforms can be created and loaded once, such as in an OnLoad entry
    subflow.
    @note
    The DUT impedance and resolution settings in use when the waveform is
    loaded must match those settings when the Prepare() is executed.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ AWGNH pin to load with the Waveform data. }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Waveform data as a float array }
      @endrow
      @startrow
        @cell{ Scaling }
        @cell{ True to enable waveform scaling }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is not within a valid range.

    @par Examples
              
    @code
FloatM1D WaveData = MATH.SineBin(8192, 2V, 1);
DSP.LoadWaveform ("MyWaveform", WaveData, true);
    @endcode

    @par See Also
            
    - LoadNormalizedWaveform() loads normalized data into AWG.
    - ReadWaveform() reads data into waveform.
    - GetWaveformNames() returns names of all waveforms defined.
    - DeleteWaveform() deletes a single waveform.
    - DeleteAllWaveforms() deletes all waveforms.
    - SetGain() sets the AWG gain.
    - SetDUTImpedance() sets the input impedance.
    - Prepare() prepares the DSP instrument hardware for execution.
    */
	static void LoadWaveform(const StringS& Waveform);
    /** See @ref LoadWaveform() */
	static void LoadWaveform(const StringS& Waveform, const BoolS& Scaling);
    /** See @ref LoadWaveform() */
	static void LoadWaveform(const StringS& Waveform, const FloatM1D& Data);

	/** See @ref LoadWaveform() */
	static void LoadWaveform(const StringS& Waveform, const PinM& Pin, const FloatM1D& Data, const BoolS& Scaling=false);

    /** See @ref LoadWaveform() */
	static void LoadWaveform(const StringS& Waveform, const PinML& Pin, const FloatM2D& Data, const BoolS& Scaling=false);
    /** See @ref LoadWaveform() */
	static void LoadWaveform(const StringS& Waveform, const FloatM1D& Data, const BoolS& Scaling);

    /**
    @par Synopsis
    
    - DSP.LoadNormalizedWaveform (Waveform, Data);
    - DSP.LoadNormalizedWaveform (Waveform, Data, Scaling);
    - DSP.LoadNormalizedWaveform (Waveform, Pin, Data);
    - DSP.LoadNormalizedWaveform (Waveform, Pin, Data, Scaling);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Named waveform }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinML Pin }
        @cell{ I }
        @cell{ Nighthawk AWG resource }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D Data }
        @cell{ I }
        @cell{ Waveform data }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolS Scaling }
        @cell{ I }
        @cell{ Set to True to enable waveform scaling }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Loads normalized waveform data for output via the AWG portion of DSP
    instrument.

    These statements are used to load arbitrary waves (real or
    complex) into an AWG instrument. The data must be generated in the application
    itself and passed into LoadNormalizedWaveform().

    The statements which take a Pin argument are for the Nighthawk. On
    Nighthawk, all AWGNH resources on the same brick must be  programmed
    with the same waveform definition. In a system with two bricks, a
    single waveform may span both bricks, or they may be programmed
    separately. The Pin argument allows AWGNH resources to be loaded
    with separate waveform data on the same Waveform.

    All data passed in must be within the range of +/- 1 volt.@newline
    In the case of complex waves, the number of points is set to the number of real/imaginary pair value in Data.
    
    When using the LoadWaveform() statement with the Multiwave instrument, the offset is calculated by:
    VwaveformDC = (DataMaxV + DataMinV) / 2. 
    For example, in the case of a waveform with normailzed DataMinV = 0V and DataMaxV = 0.6V, this would yield an offset of 0.3V for a voltage range
    of 1V. This is then combined with the common mode voltage in the Prepare() to produce the final offset voltage.
    +/-Voutput = VcommonMode +/- VwaveformDC

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pin }
        @cell{ AWGNH pin to load with the Waveform data. }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Waveform data as a float array }
      @endrow
      @startrow
        @cell{ Scaling }
        @cell{ True to enable waveform scaling }
      @endrow
    @endtable

    @par Errors

    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is not within a valid range.

    @par Examples

    @code
FloatM1D MyData = MATH.SineBin(8192, 1V, 1);
DSP.LoadNormalizedWaveform ("MyWaveform", MyData, true);
    @endcode

    @par See Also

    - LoadWaveform() loads non-normalized waveform data into AWG.
    - ReadWaveform() reads data into waveform.
    - GetWaveformNames() returns names of all waveforms defined.
    - DeleteWaveform() deletes a single waveform.
    - DeleteAllWaveforms() deletes all waveforms.
    */
	static void LoadNormalizedWaveform(const StringS& Waveform, const FloatM1D& Data);

    /** See @ref LoadNormalizedWaveform() */
	static void LoadNormalizedWaveform(const StringS& Waveform, const PinM& Pin,const FloatM1D& Data, const BoolS& Scaling=false);
    /** See @ref LoadNormalizedWaveform() */
	static void LoadNormalizedWaveform(const StringS& Waveform, const PinML& Pin,const FloatM2D& Data, const BoolS& Scaling=false);

    /** See @ref LoadNormalizedWaveform() */
	static void LoadNormalizedWaveform(const StringS& Waveform, const FloatM1D& Data, const BoolS& Scaling);
  /** @} */

  /** @defgroup DSP_MEASURE Waveform Measure
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.ReadWaveform (Name, Pins, Data, SimulatedData, DataType);@newline
    - DSP.ReadWaveform (Name, Pins, Offset, Count, Data, SimulatedData, DataType);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D Offset }
        @cell{ I }
        @cell{ Starting address in capture buffer }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ * }
        @cell{ * }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ UnsignedM1D Count }
        @cell{ I }
        @cell{ Number of points to retrieve }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM2D Data }
        @cell{ O }
        @cell{ Data from digitizer }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM2D SimulatedData }
        @cell{ I }
        @cell{ Data from digitizer }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ X }
      @endrow
       @startrow
        @cell{ #DSP_DATA_TYPE DataType }
        @cell{ I }
        @cell{ Type of data from DCTM and DCTM<sub>x</sub> DC measure }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @cell{ * }
      @endrow
   @endtable * Not supported, but no fault will be set.

    @par Description

    Reads waveform or sequence data from digitizer memory and returns the array of data.
    This is only valid after Start() is called and Wait() has returned with
    a TRUE value.@newline@newline
    The first syntax returns the entire capture buffer. The second syntax
    returns only a contiguous subset of the capture buffer.
    If the data is complex, then it is formatted as real/imaginary pairs of
    data that are interleaved (i.e. R<sub>0</sub>, I<sub>0</sub>,
    R<sub>1</sub>, I<sub>1</sub>, R<sub>2</sub>, I<sub>2</sub>, ...,
    R<sub>N</sub>, I<sub>N</sub>).

    <b>PRISM Instrument</b>@newline
    For DIGPRISM, calibration can be enabled/disabled using EnableTimeDomainCalibration() and DisableTimeDomainCalibration().
    With calibration enabled, the number of samples retrieved by the ReadWaveform() must be even.

    @note Waveform (or Sequence) data for single ended negative side pins may be inverted
    if the digitizer of the instrument is differential, such as on the Multiwave.
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins and Offset should be ignored.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Offset }
        @cell{ Offset (in samples) from start of waveform or sequence }
      @endrow
      @startrow
        @cell{ Count }
        @cell{ Length (in samples) to read from waveform or sequence }
      @endrow
      @startrow
        @cell{ SimulatedData }
        @cell{ Data used for simulation purposes }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Captured data }
      @endrow
      @startrow
        @cell{ DataType }
        @cell{ Type of data to be returned\, valid for DCTM and DCTM<sub>x</sub> DC measures only.
               - #DSP_DATA_TYPE_LO - read the DC low side ADC
               - #DSP_DATA_TYPE_HI - read the DC high side ADC
               - #DSP_DATA_TYPE_SRC - read the corresponding bucking DAC value
               - #DSP_DATA_TYPE_ALL - The measurement returned is the differential value calculated as
                                      high - low as seen at the DC measure ADC inputs.
               - #DSP_DATA_TYPE_ALL_DUT  - The measurement returned is the differential value seen at the DUT site
                                      Measure High and Measure Low pins.  }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    - #ERR_INVALID_CONTEXT - An attempt is made to input DIG data without first calling DSP.Start().

    @par Examples

    @code
FloatM2D MeasData;
DSP.ReadWaveform("MyWaveform", MyPin, MeasData, SimulatedData);
    @endcode

    @par See Also

    - LoadWaveform() loads non-normalized data from waveform into AWG.
    - LoadNormalizedWaveform() loads normalized data from waveform into AWG.
    - GetWaveformNames() returns names of all waveforms defined.
    - GetMeasureInvertFlag() returns invert flag of inverted captured data in waveform.
    - DeleteWaveform() deletes a single waveform.
    - DeleteAllWaveforms() deletes all waveforms.
    */
	static void ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM&   SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** 
    @par Synopsis

	- DSP.ReadWaveform(Name, Pin, Data, SimData, ClockPhase, SimClockPhase);
    
    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ PinM Pin }
        @cell{ I }
        @cell{ DCTM or DCTM<sub>x</sub> AC measure pin }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM2D Data }
        @cell{ O }
        @cell{ Data from digitizer }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM2D SimulatedData }
        @cell{ I }
        @cell{ Simulated Data from digitizer }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM ClockPhase }
        @cell{ O }
        @cell{ Phase from DCTM and DCTM<sub>x</sub> Audio measure }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM SimClockPhase }
        @cell{ I }
        @cell{ Simulated phase from DCTM or DCTM<sub>x</sub> Audio measure }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    Reads waveform or sequence data from digitizer memory and returns the array of data.
    This is only valid after Start() is called and Wait() has returned with
    a TRUE value. This form of ReadWaveform is only used for DCTM and DCTM<sub>x</sub> audio
    null measures, in order to get the internal clock phase, see 
    @ref AudioBuckingMeasure "Audio Bucking Measure".
              @newline@newline
    The syntax returns the entire capture buffer. 

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Data }
        @cell{ Captured data }
      @endrow
      @startrow
        @cell{ SimulatedData }
        @cell{ Data used for simulation purposes }
      @endrow
      @startrow
        @cell{ ClockPhase }
        @cell{ Phase of the captured signal clock in the DCTM or DCTM<sub>x</sub> bucking signal generator. }
      @endrow
      @startrow
        @cell{ SimClockPhase }
        @cell{ Phase of the captured signal clock for use in simulation }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.
    - #ERR_INVALID_CONTEXT - An attempt is made to input DIG data without first calling DSP.Start().

    @par Examples

    @code
FloatM2D MeasData;
DSP.ReadWaveform("MyWaveform", MyPin, MeasData, SimulatedData, myClockPhase, SimClockPhase);
    @endcode

    @par See Also

    - @ref AudioBuckingMeasure "Audio Bucking Measure"
    - ReadWaveform() read measure data from digitizer.
    - LoadWaveform() loads non-normalized data from waveform into AWG.
    - LoadNormalizedWaveform() loads normalized data from waveform into AWG.
    - GetWaveformNames() returns names of all waveforms defined.
    - GetMeasureInvertFlag() returns invert flag of inverted captured data in waveform.
    - DeleteWaveform() deletes a single waveform.
    - DeleteAllWaveforms() deletes all waveforms.
     */
	static void ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, FloatM& ClockPhase, const FloatM& SimClockPhase);

    /** See @ref ReadWaveform(const StringS& Name, const PinM& Pin, FloatM1D& Data, const FloatM1D& SimData, FloatM& ClockPhase, const FloatM& SimClockPhase) */
	static void ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM2D& SimData, FloatM1D& ClockPhase, const FloatM1D& SimClockPhase);

    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinM& Pin, const UnsignedM& Offset, const UnsignedM& Count, FloatM1D& Data, const FloatM1D& SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM2D& SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinML& Pins, FloatM2D& Data, const FloatM&   SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count, FloatM2D& Data, const FloatM& SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
    /** See @ref ReadWaveform() */
	static void ReadWaveform(const StringS& Name, const PinML& Pins, const UnsignedM1D& Offset, const UnsignedM1D& Count, FloatM2D& Data, const FloatM2D& SimData, const DSPDataTypeS& DataType = DSP_DATA_TYPE_ALL);
  /** @} */

  /** @defgroup DSP_GAIN Gain and Range
  @{
  @ingroup DSPAPIs
          
  For an explanation of how SetGain() and SetRange() work together, see @ref DSP_WAVE.
  */
    /**
    @par Synopsis

    - DSP.SetRange (Name, Range);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ FloatM Range }
        @cell{ I }
        @cell{ Voltage range }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Uses the argument to determine the appropriate input voltage range
    for the digitizer or the maximum signal value for the waveform generator.
    SetRange is required in the case of using normalized waveform data, to
    set the actual voltage of the output waveform (see @ref DSP_WAVE).
    @newline
    @note For the MultiWave instrument, the ranges will vary depending upon
    whether the instrument is in HS or HR modes.

    Ranges are selected for any value entered up to and including the hardware range value.
    For the Multiwave, only the peak to peak value of the data needs to fit within the range
    since the offset is applied after the range amplifier.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Range }
        @cell{ Maximum voltage range that is expected for digitizer or waveform generator. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetRange ("MyWaveform", 2.0);
    @endcode

    @par See Also

    - GetRange() gets the range of waveform or sequence.
    - @ref DSP_WAVE - Waveform gains and ranges
    */
    static void SetRange(const StringS& Name, const FloatM& Range);

    /**
    @par Synopsis

    - Range = DSP.GetRange (Name, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Resolved voltage range }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the instrument specific voltage range that was automatically
    chosen by the driver when the range from the SetRange() call
    was resolved during Prepare(). This setting will not take effect
    until a Prepare statement was used for digitizers or a LoadWaveform()
    statement was used for generators. Any attempt to read back this setting
    prior to issuing either a Prepare() or LoadWaveform() will return #UTL_VOID.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Possible Range return values for different instruments:
          - HR          : 375mV, 750mV, 1.5V, 3V, 6V
          - HSB         : 78mV to 5V
          - MW (HS Path): 0.5V, 1V, 3.3V
          - MW (HR Path): 1.25V, 2.5V, 5V, 10V
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D Range = DSP.GetRange ("MyWaveform", MyPins);
    @endcode

    @par See Also

    - SetRange() sets the range of waveform or sequence.
    */
    static FloatM1D GetRange(const StringS& Name, const PinML& Pins);
  /** @} */

  /** @defgroup DSP_FILTER Filter
  @{
  @ingroup DSPAPIs
  */
    /**
    @par Synopsis

    - DSP.SetFilter (Name, Type, Frequency);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPFilterTypeS Type }
        @cell{ I }
        @stackcell4{ #DSP_FILTER_BYPASS, #DSP_FILTER_LOW_PASS, #DSP_FILTER_BANDPASS, #DSP_FILTER_NOISE }
        @stackcell4{ X,X,*,X}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,X,X}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
       @stackcell4{ X,X,*,*}
        @stackcell4{ X,*,*,*}
        @stackcell4{ X,*,*,*}
      @endrow
      @startrow
        @cell{ FloatM Frequency }
        @cell{ I }
        @cell{ Any frequency that is within the capabilities of the instrument. }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ * }
        @cell{ * }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Used to setup a filter. If the type is #DSP_FILTER_LOW_PASS, then
    the frequency specified will determine which filter is
    used in the instrument hardware. The filter is selected from the 
    frequency specified as follows:
     - Lowest filter frequency if specified frequency is >= 0Hz and <= lowest filter frequency
     - Nth filter frequency if specified frequency is > N-1 filter frequency and <= Nth filter frequency,
       where N represents the low pass filter selections from the 2nd lowest frequency
       to the highest frequency.
     - Filters are bypassed if specified frequency is > the highest filter frequency

    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Type }
        @startcell
          Filter Type
          - #DSP_FILTER_BYPASS
          - #DSP_FILTER_LOW_PASS
          - #DSP_FILTER_BANDPASS
          - #DSP_FILTER_NOISE
        @endcell
      @endrow
      @startrow
        @cell{ Frequency }
        @cell{ Frequency of filter }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetFilter ("MyWaveform", DSP_FILTER_LOW_PASS, 12e6);
    @endcode

    @par See Also

    - GetFilter() gets the type of the filter for waveform or sequence.
    - GetFilterFrequency() gets the frequency of filter for waveform or sequence.
    */
	static void SetFilter(const StringS& Name, const DSPFilterTypeS& Type, const FloatM& Frequency);

    /**
    @par Synopsis

    - Type = DSP.GetFilter (Name);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPFilterTypeM1D }
        @cell{ O }
        @stackcell4{ #DSP_FILTER_BYPASS, #DSP_FILTER_LOW_PASS, #DSP_FILTER_BANDPASS, #DSP_FILTER_NOISE }
        @stackcell4{ X,X,*,X}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,X,X}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,X,*,*}
        @stackcell4{ X,*,*,X}
        @stackcell4{ X,*,*,X}
        @stackcell4{ X, , , }
        @stackcell4{ X, , , }
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    Returns the resolved filter type used in previous call to SetFilter().
    @newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Filter Type
          - #DSP_FILTER_BYPASS
          - #DSP_FILTER_LOW_PASS
          - #DSP_FILTER_BANDPASS
          - #DSP_FILTER_NOISE
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPFilterTypeM1D FilterType = DSP.GetFilter ("MyWaveform", MyPins);
    @endcode

    @par See Also

    - SetFilter() sets the type and frequency of filter for waveform or sequence.
    - GetFilterFrequency() gets the frequency of filter for waveform or sequence.
    */
	static DSPFilterTypeM1D GetFilter(const StringS& Name, const PinML& Pins);

    /**
    @par Synopsis

    - Frequency = DSP.GetFilterFrequency (Name, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Name }
        @cell{ I }
        @cell{ Waveform or Sequence name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ FloatM1D }
        @cell{ O }
        @cell{ Filter frequency }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
    @endtable

    @par Description

    Returns the instrument specific filter frequency that was automatically
    chosen by the driver when the range from the SetFilter() call
    was resolved during Prepare(). This setting will not take effect
    until a Prepare() statement was used for digitizers or a LoadWaveform()
    statement was used for generators. Any attempt to read back this setting
    prior to issuing either a Prepare() or LoadWaveform() will return #UTL_VOID.
    @newline@newline
    For DCTM and DCTM<sub>x</sub>, only applies to measure pins.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Name }
        @cell{ Waveform or Sequence name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Filter frequency }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
FloatM1D FilterFreq = DSP.GetFilterFrequency ("MyWaveform", MyPins);
    @endcode

    @par See Also

    - SetFilter() sets the type and frequency of filter for waveform or sequence.
    - GetFilter() gets the type of the filter for waveform or sequence.
    */
	static FloatM1D GetFilterFrequency(const StringS& Name, const PinML& Pins);
	
    /**
    @par Synopsis

    - DSP.SetBandRejectFilter (Waveform, Type);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ * }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ DSPFilterTypeS Type }
        @cell{ I }
        @stackcell2{ #DSP_FILTER_BYPASS, #DSP_FILTER_BAND_REJECT }
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
      @endrow
    @endtable * Not supported, but no fault will be set, and nothing happens.

    @par Description

    Sets the band reject filter (notch filter) type to either
    #DSP_FILTER_BAND_REJECT which turns filter on, or #DSP_FILTER_BYPASS which
    turns this filter off.@newline
    This is valid only for the DIGHR and DIGMW instruments,
    but will simply be ignored if applied to other instruments.
    @note
    On the Multiwave digitizer, the band reject filter is only available
    in high-resolution mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Type }
        @cell{ Band reject filter type }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetBandRejectFilter ("MyWaveform", DSP_FILTER_BAND_REJECT);
    @endcode

    @par See Also

    - GetBandRejectFilter() gets the band reject filter for the waveform.
    */
    static void SetBandRejectFilter(const StringS& Waveform, const DSPFilterTypeS& Type);

    /**
    @par Synopsis

    - State = DSP.GetBandRejectFilter (Waveform, Pins);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ StringS Waveform }
        @cell{ I }
        @cell{ Waveform name }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Instrument pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPFilterTypeM1D Type }
        @cell{ O }
        @stackcell2{ #DSP_FILTER_BYPASS, #DSP_FILTER_BAND_REJECT }
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,X}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
      @endrow
    @endtable

    @par Description

    Gets the band reject filter (notch filter) type.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Waveform }
        @cell{ Waveform name }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Instrument pins }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ Band reject filter type #DSP_FILTER_BYPASS or #DSP_FILTER_BAND_REJECT}
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSPFilterTypeM1D FilterIn = DSP.GetBandRejectFilter ("MyWaveform", MyPins);
    @endcode

    @par See Also

    - SetBandRejectFilter() sets the band reject filter.
    */
    static DSPFilterTypeM1D GetBandRejectFilter(const StringS& Waveform, const PinML& Pins);
  /** @} DSP_FILTER */

  /** @defgroup DSP_DCTM_CONFIG DCTM and DCTMx Configurations
  @{
  @ingroup DSPAPIs
  Each DCTM and DCTM<sub>x</sub> has separate DC source and measure, and audio source and measure,
  for 4 total instruments that can be connected to the one set of DUT pins.
  */
  // Function
    /**
    @par Synopsis

    - DSP.SetFunction (Pins, Function);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPFunctionS Function }
        @cell{ I }
        @stackcell2{ #DSP_FUNCTION_DC, #DSP_FUNCTION_AC }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement will select between the DC and AC modules of the DCTM or DCTM<sub>x</sub> to be
    used in subsequent statements.

    @note It is recommended the DSP.SetFunction() be included before the DSP.Connect() to ensure proper module selection.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Function }
        @startcell
          AC/DC Module selection
          - #DSP_FUNCTION_DC selects the DC Source or DC Measure as the current module.
          - #DSP_FUNCTION_AC selects the AC Source or AC Measure as the current module.
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.SetFunction(MyPins, DSP_FUNCTION_AC);
    @endcode

    @par See Also

    - GetFunction() gets the current instrument module.
    */
  static void SetFunction(const PinML& Pins, const DSPFunctionS& Function);

    /**
    @par Synopsis

    - Function = DSP.GetFunction(Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPFunctionS }
        @cell{ O }
        @stackcell2{ #DSP_FUNCTION_DC, #DSP_FUNCTION_AC }
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{  ,X}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the current DCTM or DCTM<sub>x</sub> module in use.
    All other instruments should return #DSP_FUNCTION_AC.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Module in use
          - #DSP_FUNCTION_DC
          - #DSP_FUNCTION_AC
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPFunctionM1D Function = DSP.GetFunction (MyPins);
    @endcode

    @par See Also

    - SetFunction() sets the current instrument module.
    */
  static DSPFunctionM1D GetFunction(const PinML& Pins);

  // Configuration
    /**
    @par Synopsis

    - DSP.SetConfiguration (Pins, Config);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPConfigS Config }
        @cell{ I }
        @stackcell2{ #DSP_CONFIG_DIRECT, #DSP_CONFIG_NULL }
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,*}
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable * Not supported, but no fault will be set.

    @par Description

    This statement will set special configuration modes for the DCTM and DCTM<sub>x</sub>.
    Other instrument should be considered to be always in #DSP_CONFIG_DIRECT mode.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Config }
        @startcell
          Special Configuration mode
          - #DSP_CONFIG_DIRECT sets the pin to be in direct mode.
          - #DSP_CONFIG_NULL sets the pin to be in null mode (source and measure modules combined).
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_INVALID_PARAMETER - An attempt is made to set a parameter to a value that is not valid for the specified pins.

    @par Examples

    @code
DSP.SetConfiguration (MyPins, DSP_CONFIG_NULL);
    @endcode

    @par See Also

    - GetConfiguration() gets the current instrument configuration.
    */
  static void SetConfiguration(const PinML& Pins, const DSPConfigS& Config);

    /**
    @par Synopsis

    - Config = DSP.GetConfiguration(Pins);

    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ DSPConfigM1D }
        @cell{ O }
        @stackcell2{ #DSP_CONFIG_DIRECT, #DSP_CONFIG_NULL }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @cell{ X }
        @stackcell2{ X,X}
        @stackcell2{ X,X}
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement returns the current DCTM or DCTM<sub>x</sub> special configuration.
    All other instruments should return #DSP_CONFIG_DIRECT.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid tester resources as indicated in synopsis table. }
      @endrow
      @startrow
        @cell{ Return }
        @startcell
          Special Configuration mode
          - #DSP_CONFIG_DIRECT
          - #DSP_CONFIG_NULL
        @endcell
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples

    @code
DSPConfigM1D Config = DSP.GetConfiguration (MyPins);
    @endcode

    @par See Also

    - SetConfiguration() sets the current instrument configuration.
    */
  static DSPConfigM1D GetConfiguration(const PinML& Pins);
    /** @} DSP_DCTM_CONFIG */

    /** @addtogroup DSP_EXECUTION
    @{ 
    */
    
    /**
    @par Synopsis
    
    - Names = DSP.GetSelectedPatternNames(Pins);
    
    @starttable
      @startrow
        @header{ Arguments }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @header{ Return }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ StringM1D }
        @cell{ O }
        @cell{ Waveform names }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description
              
    This statement returns the waveforms (or SWG Sequences) selected
    for the next execution.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ AWG-HSB or SWG resources only. }
      @endrow
      @startrow
        @cell{ Return }
        @cell{ An array of the selected waveform names }
      @endrow
    @endtable

    @par Errors
              
    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.

    @par Examples
              
    @code
StringM1D WaveNames = DSP.GetSelectedPatternNames(MyPins);
    @endcode

    @par See Also
            
    - Select() selects the waveform.
    */
static StringM1D GetSelectedPatternNames(const PinML& Pins);
    /** @} DSP_EXECUTE */

    /** @defgroup DSP_DCcal DCTM and DCTMx DC Source Calibration
     @{
     @ingroup DSPAPIs */

    /**
    @par Synopsis

    - DSP.ExecuteDCSrcCal (Pins, Result);

    @starttable
      @startrow
        @header{ Argument }
        @header{ In/Out }
        @header{ Acceptable Values }
        @stackheaderDIGHR
        @stackheaderDIGHSB
        @stackheaderNHDIG
        @stackheaderDIGMW
        @stackheaderAWGHR
        @stackheaderAWGHSBSWG
        @stackheaderNHAWG
        @stackheaderAWGMW
        @stackheaderDCTM
        @stackheaderDCTMx
        @stackheaderAWGPRISM
        @stackheaderDIGPRISM
      @endrow
      @startrow
        @cell{ PinML Pins }
        @cell{ I }
        @cell{ Pins }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
      @startrow
        @cell{ BoolM1D Result }
        @cell{ O }
        @cell{ Execution status. }
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @emptycell
        @cell{ X }
        @cell{ X }
        @emptycell
        @emptycell
      @endrow
    @endtable

    @par Description

    This statement only applies to the DCTM and DCTM<sub>x</sub> DC source.
              
    This command performs a calibration and verification of the DC
    source gain and offset. Executing this command updates the DCTM or DCTM<sub>x</sub>
    driver calibration corrections, and restores the DC source gain and
    offset specifications to the 24-hour specifications. The
    specifications for null meter usage are also correspondingly
    improved. The command may take a few minutes to execute. Execution
    of this command includes re-initializing the driver, so all user
    settings are affected.

    @starttable
      @startrow
        @header{ Argument }
        @header{ Description }
      @endrow
      @startrow
        @cell{ Pins }
        @cell{ Valid DCTM and DCTM<sub>x</sub> DC source resources. }
      @endrow
      @startrow
        @cell{ Result }
        @cell{ Result of command execution, with true meaning pass. }
      @endrow
    @endtable

    @par Errors

    - #ERR_INVALID_PIN - An attempt is made to pass a pin which is not applicable to this syntax.
    - #ERR_PARAMETER_OUT_OF_RANGE - An attempt is made to set a parameter to a value that is outside of the range for the specified pins.

    @par Examples

    @code
DSP.ExecuteDCSrcCal (MyPins, Result);
    @endcode

    */

    static void ExecuteDCSrcCal(const PinML& Pins, BoolM1D& result); 

    /** @} DCcal */
  /**  @} DSP  */
  /**  @cond OMIT  */
 static void DriverCommand(const StringS& command); 
 /** @endcond */  
  };

extern	UTL_DSP	DSP;        /**< Instantiated class for @ref DSPAPIs "DSP.*" driver API calls */
}
