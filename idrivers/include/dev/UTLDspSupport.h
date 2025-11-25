#pragma once
/*************************************************************************\
* (c) Copyright 2009-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Definitions shared between generic and physical DSP drivers. 
    @ingroup Drivers */

#include "dev/UTLWaveformManager.h"
#include "UTLProperty.h"
#include "dev/UnisonGDTSupport.h"

/// Generic DSP driver name
const char *const DSP_NAME = "dsp";

typedef	uint64_t	unsigned64;

namespace UTL
{
    class UTL_DSP_SEQUENCE;	// Forward declaration to resolve structure usage
                                                                                                  
	/// DSP driver property IDs.
	/** For backward compatability add new enums to the end of the list. */
		enum UTL_DSP_PR
		{
			UTL_DSP_PR_INVALID = -1,
			UTL_DSP_PR_INITIALIZE,
			UTL_DSP_PR_CONNECT,
			UTL_DSP_PR_CONNECT_MODE_DUT,
			UTL_DSP_PR_CONNECT_MODE_ABUS,
			UTL_DSP_PR_CONNECT_MODE_COAX1,
			UTL_DSP_PR_CONNECT_MODE_COAX2,
			UTL_DSP_PR_CONNECT_MODE_COAX3,
			UTL_DSP_PR_CONNECT_MODE_COAX4,
			UTL_DSP_PR_CONNECT_MODE_DUT_ABUS,
			UTL_DSP_PR_CONNECT_MODE_LOOPBACK,
			UTL_DSP_PR_CONNECT_MODE_DUT_AC,
			UTL_DSP_PR_CONNECT_MODE_ABUS_AC,
			UTL_DSP_PR_CONNECT_MODE_DUT_ABUS_AC,
			UTL_DSP_PR_CONNECT_MODE_LOOPBACK_AC,
			UTL_DSP_PR_CONNECT_MODE_DUT_DC,
			UTL_DSP_PR_CONNECT_MODE_ABUS_DC,
			UTL_DSP_PR_CONNECT_MODE_DUT_ABUS_DC,
			UTL_DSP_PR_CONNECT_MODE_LOOPBACK_DC,
			UTL_DSP_PR_CONNECT_STATE_DUT,
			UTL_DSP_PR_CONNECT_STATE_ABUS,
			UTL_DSP_PR_CONNECT_STATE_COAX1,
			UTL_DSP_PR_CONNECT_STATE_COAX2,
			UTL_DSP_PR_CONNECT_STATE_COAX3,
			UTL_DSP_PR_CONNECT_STATE_COAX4,
			UTL_DSP_PR_CONNECT_STATE_DUT_ABUS,
			UTL_DSP_PR_CONNECT_STATE_LOOPBACK,
			UTL_DSP_PR_CONNECT_STATE_DUT_AC,
			UTL_DSP_PR_CONNECT_STATE_ABUS_AC,
			UTL_DSP_PR_CONNECT_STATE_DUT_ABUS_AC,
			UTL_DSP_PR_CONNECT_STATE_LOOPBACK_AC,
			UTL_DSP_PR_CONNECT_STATE_DUT_DC,
			UTL_DSP_PR_CONNECT_STATE_ABUS_DC,
			UTL_DSP_PR_CONNECT_STATE_DUT_ABUS_DC,
			UTL_DSP_PR_CONNECT_STATE_LOOPBACK_DC,
			UTL_DSP_PR_CONNECT_DZ,
        UTL_DSP_PR_CONNECT_DZ_AC,
        UTL_DSP_PR_CONNECT_DZ_DC,
			UTL_DSP_PR_ABUS_CONNECT_QUERY,
			UTL_DSP_PR_ABUS_CONNECT_SETUP,
			UTL_DSP_PR_RESOLUTION,
			UTL_DSP_PR_OFFSET_MODE,
			UTL_DSP_PR_OFFSET_MODE_AC,
			UTL_DSP_PR_OFFSET_MODE_DC,
			UTL_DSP_PR_GAIN,
			UTL_DSP_PR_ANALOG_GAIN,
			UTL_DSP_PR_DIGITAL_GAIN,
			UTL_DSP_PR_DUT_IMPEDANCE,
        UTL_DSP_PR_DUT_IMPEDANCE_AC,
        UTL_DSP_PR_DUT_IMPEDANCE_DC,
			UTL_DSP_PR_SAMPLE_CLOCK,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_AC,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_DC,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF_AC,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCREF_DC,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE_AC,
			UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_SYNCLINE_DC,
			UTL_DSP_PR_SAMPLE_CLOCK_FREQUENCY,
			UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE,
        UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_AC,
        UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_DC,
			UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_SYNCREF,
			UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_SYNCLINE,
			UTL_DSP_PR_INTERPOLATION_MODE,
			UTL_DSP_PR_INTERPOLATION_RATIO,
			UTL_DSP_PR_INTERPOLATION_RATIO_SW,
			UTL_DSP_PR_OUTPUT_CLOCK,
			UTL_DSP_PR_OUTPUT_CLOCK_MODE,
			UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY,
			UTL_DSP_PR_UPCONVERSION,
			UTL_DSP_PR_Q_INVERSION,
			UTL_DSP_PR_UPCONVERSION_STATUS,
			UTL_DSP_PR_DOWNCONVERSION,
			UTL_DSP_PR_DOWNCONVERSION_STATUS,
			UTL_DSP_PR_CARRIER,
			UTL_DSP_PR_CARRIER_READ,
			UTL_DSP_PR_IF,
			UTL_DSP_PR_IF_READ,
			UTL_DSP_PR_DECIMATION_RATIO,
			UTL_DSP_PR_DECIMATION_RATIO_READ,
			UTL_DSP_PR_LOW_PRECISION_MODE,
			UTL_DSP_PR_LOW_SAMPLING_MODE,
			UTL_DSP_PR_EXTENDED_FREQ_MODE,
			UTL_DSP_PR_TRIGGER_CONNECT,
			UTL_DSP_PR_TRIGGER_STATUS_START,
        UTL_DSP_PR_TRIGGER_STATUS_START_AC,
        UTL_DSP_PR_TRIGGER_STATUS_START_DC,
			UTL_DSP_PR_TRIGGER_STATUS_STEP,
			UTL_DSP_PR_TRIGGER_STATUS_STOP,
			UTL_DSP_PR_TRIGGER_STATUS_NEXT,
			UTL_DSP_PR_TRIGGER_STATUS_LOOP,
			UTL_DSP_PR_TRIGGER_STATUS_GATE,
			UTL_DSP_PR_TRIGGER_STATUS_MARKER_1,
			UTL_DSP_PR_TRIGGER_STATUS_MARKER_2,
			UTL_DSP_PR_TRIGGER_STATUS_ENVELOPE,
			UTL_DSP_PR_TRIGGER_EVENT_START,
			UTL_DSP_PR_TRIGGER_EVENT_STEP,
			UTL_DSP_PR_TRIGGER_EVENT_STOP,
			UTL_DSP_PR_TRIGGER_EVENT_NEXT,
			UTL_DSP_PR_TRIGGER_EVENT_LOOP,
			UTL_DSP_PR_TRIGGER_EVENT_GATE,
			UTL_DSP_PR_TRIGGER_EVENT_MARKER_1,
			UTL_DSP_PR_TRIGGER_EVENT_MARKER_2,
			UTL_DSP_PR_TRIGGER_SOURCE_START,
			UTL_DSP_PR_TRIGGER_SOURCE_STEP,
			UTL_DSP_PR_TRIGGER_SOURCE_STOP,
			UTL_DSP_PR_TRIGGER_SOURCE_NEXT,
			UTL_DSP_PR_TRIGGER_SOURCE_LOOP,
			UTL_DSP_PR_TRIGGER_SOURCE_GATE,
			UTL_DSP_PR_TRIGGER_SOURCE_MARKER_1,
			UTL_DSP_PR_TRIGGER_SOURCE_MARKER_2,
			UTL_DSP_PR_TRIGGER_SYNCREF_START,
			UTL_DSP_PR_TRIGGER_SYNCREF_STEP,
			UTL_DSP_PR_TRIGGER_SYNCREF_STOP,
			UTL_DSP_PR_TRIGGER_SYNCREF_NEXT,
        		UTL_DSP_PR_TRIGGER_SYNCREF_LOOP,   
			UTL_DSP_PR_TRIGGER_SYNCREF_GATE,
			UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_1,
			UTL_DSP_PR_TRIGGER_SYNCREF_MARKER_2,
			UTL_DSP_PR_TRIGGER_SYNCLINE_START,
        UTL_DSP_PR_TRIGGER_SYNCLINE_START_AC,  
        UTL_DSP_PR_TRIGGER_SYNCLINE_START_DC,  
			UTL_DSP_PR_TRIGGER_SYNCLINE_STEP,
			UTL_DSP_PR_TRIGGER_SYNCLINE_STOP,
			UTL_DSP_PR_TRIGGER_SYNCLINE_NEXT,
			UTL_DSP_PR_TRIGGER_SYNCLINE_GATE,
			UTL_DSP_PR_TRIGGER_SYNCLINE_MARKER_1,
			UTL_DSP_PR_TRIGGER_SYNCLINE_MARKER_2,
			UTL_DSP_PR_TRIGGER_COUNT_START,
			UTL_DSP_PR_TRIGGER_COUNT_STEP,
			UTL_DSP_PR_TRIGGER_COUNT_STOP,
			UTL_DSP_PR_TRIGGER_COUNT_NEXT,
			UTL_DSP_PR_TRIGGER_COUNT_GATE,
			UTL_DSP_PR_TRIGGER_PERIOD_START,
			UTL_DSP_PR_TRIGGER_PERIOD_STEP,
			UTL_DSP_PR_TRIGGER_PERIOD_STOP,
			UTL_DSP_PR_TRIGGER_PERIOD_NEXT,
			UTL_DSP_PR_TRIGGER_PERIOD_GATE,
			UTL_DSP_PR_TRIGGER_DELAY,
        UTL_DSP_PR_TRIGGER_DELAY_AC,
        UTL_DSP_PR_TRIGGER_DELAY_DC,
			UTL_DSP_PR_SEQUENCER,
			UTL_DSP_PR_SEQUENCER_WAIT_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_1_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_2_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_3_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_4_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_5_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_6_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_7_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAG_8_VALUE,
			UTL_DSP_PR_SEQUENCER_FLAGS_VALUE,
			UTL_DSP_PR_SEQUENCER_JUMP,
			UTL_DSP_PR_SEQUENCE,
			UTL_DSP_PR_INVALID_MEASURE_VALUE,
        UTL_DSP_PR_INVALID_MEASURE_VALUE_AC,
        UTL_DSP_PR_INVALID_MEASURE_VALUE_DC,
			UTL_DSP_PR_STATIC_DC,
			UTL_DSP_PR_WAVEFORM_NAME,
			UTL_DSP_PR_WAVEFORM_SETUP_READ,
			UTL_DSP_PR_WAVEFORM_LOAD,
			UTL_DSP_PR_WAVEFORM_READ,
			UTL_DSP_PR_WAVEFORM_DATA,
			UTL_DSP_PR_WAVEFORM,
			UTL_DSP_PR_PREPARE,
			UTL_DSP_PR_POINTS,
			UTL_DSP_PR_SAMPLES_PER_POINT,
			UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE,
			UTL_DSP_PR_SAMPLE_RATE,
        UTL_DSP_PR_SAMPLE_RATE_AC,
        UTL_DSP_PR_SAMPLE_RATE_DC,
			UTL_DSP_PR_BAND_REJECT_FILTER,
			UTL_DSP_PR_FILTER,
			UTL_DSP_PR_FILTER_AC,
			UTL_DSP_PR_FILTER_DC,
			UTL_DSP_PR_FILTER_FREQUENCY,
			UTL_DSP_PR_RANGE,
			UTL_DSP_PR_RANGE_AC,
			UTL_DSP_PR_RANGE_DC,
			UTL_DSP_PR_UTP_AVERAGES,
			UTL_DSP_PR_OFFSET,
			UTL_DSP_PR_OFFSET_AC,
			UTL_DSP_PR_OFFSET_DC,
			UTL_DSP_PR_LOOP_COUNT,
			UTL_DSP_PR_START,
			UTL_DSP_PR_STOP,
			UTL_DSP_PR_TIMEOUT,
			UTL_DSP_PR_OVERRANGE_FLAG,
			UTL_DSP_PR_OVERRANGE_MODE,
		UTL_DSP_PR_OVERRANGE_MODE_AC,
        UTL_DSP_PR_OVERRANGE_MODE_DC,
			UTL_DSP_PR_STATUS,
			UTL_DSP_PR_WAIT,
			UTL_DSP_PR_MARKER,
			UTL_DSP_PR_MARKER_CONNECT,
			UTL_DSP_PR_MARKER_STATE,
			UTL_DSP_PR_MARKER_STATE_1,
			UTL_DSP_PR_MARKER_STATE_2,
			UTL_DSP_PR_MARKER_DATA,
			UTL_DSP_PR_CONFIGURATION,
			UTL_DSP_PR_CONFIGURATION_AC,
			UTL_DSP_PR_CONFIGURATION_DC,
			UTL_DSP_PR_FUNCTION,
        UTL_DSP_PR_FUNCTION_AC,
        UTL_DSP_PR_FUNCTION_DC,
			UTL_DSP_PR_AMPLITUDE,
			UTL_DSP_PR_FREQUENCY,
			UTL_DSP_PR_PHASE,
			UTL_DSP_PR_DC_OFFSET,
			UTL_DSP_PR_START_LEVEL,
			UTL_DSP_PR_STOP_LEVEL,
			UTL_DSP_PR_STEPS,
			UTL_DSP_PR_GENERATE_TRIGGERS,
			UTL_DSP_PR_DIVIDER_VALUE,
			UTL_DSP_PR_VCO_DIVIDER_VALUE,
			UTL_DSP_PR_SYNCHRONIZE_DDC,
			UTL_DSP_PR_ENABLE_UTP_SYNC,
			UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY,
			UTL_DSP_PR_DIGITAL_FILTER,
			UTL_DSP_PR_SELECTED_PATTERN_NAME,
			UTL_DSP_PR_SELECTED_PATTERN_NAME_AC,
			UTL_DSP_PR_SELECTED_PATTERN_NAME_DC,
			UTL_DSP_PR_CONVERTER_RATE,
			UTL_DSP_PR_PT_INTR,
			UTL_DSP_PR_MEASURE_MODE,
			UTL_DSP_PR_RELAY_STATUS,
			UTL_DSP_PR_CLOCK_PHASE,
			//Added for Nighthawk
			UTL_DSP_PR_OFFSET_RANGE,
			UTL_DSP_PR_CONNECT_MODE_IF,
			UTL_DSP_PR_CONNECT_STATE_IF,


			UTL_DSP_PR_RF_SETUP,      ///Nighthawk
			UTL_DSP_PR_DRIVER,        //Nighthawk "hook"
			UTL_DSP_PR_TRIGGER_SKEW,     //For Nighthawk
			UTL_DSP_PR_NCO_FREQ,        //For Nighthawk
			UTL_DSP_PR_AUTO_GAIN,       //For Nighthawk
			UTL_DSP_PR_EXECUTE_DC_SRC_CAL,
			UTL_DSP_PR_DCV_DISPATCH,
			UTL_DSP_PR_TRIGGER_TIME_OFFSET,
			UTL_DSP_PR_RELAY,
			UTL_DSP_PR_REGISTER,
			UTL_DSP_PR_TEST_PATTERN,
			UTL_DSP_PR_GDT_HOOK,
			UTL_DSP_PR_WAVEFORM_INTEGER_DATA,
			UTL_DSP_PR_SELECTED_WAVEFORM,
			UTL_DSP_PR_CLEAR_INSTRUMENT_PTR,
			UTL_DSP_PR_TUNING_WORD,
			UTL_DSP_PR_ENVELOPE_POWER,
			UTL_DSP_PR_ENVELOPE_POWER_HOLD,
			UTL_DSP_PR_ENVELOPE_POWER_RATIO,
			UTL_DSP_PR_ENVELOPE_POWER_SET,
			UTL_DSP_PR_ENVELOPE_POWER_WINDOW,
			UTL_DSP_PR_ENVELOPE_TRIGGER_THRESHOLD,
			UTL_DSP_PR_ENVELOPE_TRIGGER_EDGE,
			UTL_DSP_PR_ENVELOPE_TRIGGER_FILTER,
			UTL_DSP_PR_FIR_FILTER,
			UTL_DSP_PR_FIR_FILTER_LOAD,
			UTL_DSP_PR_READ_SETUP,
			UTL_DSP_PR_ADJUSTED_RANGE,
			UTL_DSP_PR_CONVERTER_SELECTION,
			UTL_DSP_PR_TIME_DOMAIN_CALIBRATION,

			UTL_DSP_PR_EXTRN_DOWRITE, // PinML Write const UTL_TOKENVAL_NEST 
			UTL_DSP_PR_EXTRN_DOREAD,  // PinML Read data into UTL_TOKENVAL_NEST
			UTL_DSP_PR_EXTRN_READM1D, // Read M1D property:  PinML Read Maps to DSP driver
			UTL_DSP_PR_EXTRN_READM2D, // Read M2D property:  PinML Read Maps to DSP driver

			UTL_DSP_PR_READ_IQ_DATA,  //Keysight
			UTL_DSP_PR_UPDATE_IQ_DATA,  //Keysight


			UTL_DSP_PR_DIAGNOSTIC,
			UTL_DSP_PR_CAPTURE_STATUS,
			UTL_DSP_PR_CLOCK_PARAMS,
			UTL_DSP_PR_FIR_FILTER_SAMPLES,
			UTL_DSP_PR_CALC_CAPTURE_TIME,
            UTL_DSP_PR_DATABUFF_READ,
            UTL_DSP_PR_CLEANUP_RF_AWGS,
            UTL_DSP_PR_MEASURE_DESCRIPTION,
            UTL_DSP_PR_SYNC_MODE,

            UTL_DSP_PR_DECIMATION_STAGES,

			UTL_DSP_PR_NUM
	 }; 
    
	/// Task list for the UTL_DSP_CONNECT_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_CONNECT_TASK_ENUM
    {
        /// Task for the Connect statement
        UTL_DSP_CONNECT_TASK,

        /// Task for the Disconnect statement
        UTL_DSP_DISCONNECT_TASK,

				/// Task for the Connect statement
				UTL_DSP_CONNECT_ALT_TASK,

				/// Task for the Disconnect statement
				UTL_DSP_DISCONNECT_ALT_TASK
    };
    
	/// Task list for the UTL_DSP_SAMPLE_CLOCK_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_SAMPLE_CLOCK_TASK_ENUM
    {
        /// Task for the SetClockSource statement
        UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK,

        /// Task for the SetClockreference statement
        UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK,

        /// Task for the SetClockSourceSyncRef statement
        UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK,

        /// Task for the SetClockReferenceSyncRef statement
        UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK
    };
    
	/// Task list for the UTL_DSP_OUTPUT_CLOCK_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_OUTPUT_CLOCK_TASK_ENUM
    {
// @cond INTERNAL
        UTL_DSP_OUTPUT_CLOCK_FREQUENCY_TASK,
// @endcond

        /// Task for the SetOutputClock statement
        UTL_DSP_OUTPUT_CLOCK_MODE_TASK
    };
    
	/// Task list for the UTL_DSP_UPCONVERSION_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_UPCONVERSION_TASK_ENUM
    {
        /// Task for the EnableUpconversionMode statement
        UTL_DSP_UPCONVERSION_ENABLE_TASK,

        /// Task for the DisableUpconversionMode statement
        UTL_DSP_UPCONVERSION_DISABLE_TASK
    };
    
	/// Task list for the UTL_DSP_DOWNCONVERSION_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_DOWNCONVERSION_TASK_ENUM
    {
        /// Task for the EnableDownconversionMode statement
        UTL_DSP_DOWNCONVERSION_ENABLE_TASK,

        /// Task for the DisableDownconversionMode statement
        UTL_DSP_DOWNCONVERSION_DISABLE_TASK,
        
        /// Task for the SetNcoTuning word statement
        UTL_DSP_DOWNCONVERSION_TUNE_NCO_TASK
    };
    
	/// Task list for the UTL_DSP_TRIGGER_CONNECT_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_TRIGGER_CONNECT_TASK_ENUM
    {
        /// Task for the ConnectTrigger statement
        UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK,

        /// Task for the ConnectDUTTrigger statement
        UTL_DSP_TRIGGER_CONNECT_DUT_TASK,

        /// Task for the ConnectTrigger statement for internal triggers
        UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK,

        /// Task for the DisconnectTrigger statement
        UTL_DSP_TRIGGER_DISCONNECT_TASK,

	/// Task for the ConnectTrigger statement for Nighthawk
	UTL_DSP_TRIGGER_CONNECT_TASK,

	/// Task for the SetEnvelopeThresholdLevel statement for Nighthawk
	UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK,
    };
    
	/// Task list for the UTL_DSP_SEQUENCER_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_SEQUENCER_TASK_ENUM
    {
        /// Task for the SetSequencerFlag statement
        UTL_DSP_SEQUENCER_SET_TASK,

        /// Task for the WaitForSequencerFlag statement
        UTL_DSP_SEQUENCER_WAIT_TASK,

// @cond INTERNAL
        UTL_DSP_SEQUENCER_GET_TASK
// @endcond
    };
    
	/// Task list for the UTL_DSP_WAVEFORM_SETUP_READ_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_WAVEFORM_SETUP_READ_TASK_ENUM
    {
        /// Task for the GetSampleRate statement
        UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK,

        /// Task for the GetBandRejectFilter statement
        UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK,

        /// Task for the GetFilter statement
        UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK,

        /// Task for the GetFilterFrequency statement
        UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK,

        /// Task for the WaitForSequencerFlag statement
        UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK
    };
    
	/// Task list for the UTL_DSP_WAVEFORM_READ_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_WAVEFORM_READ_TASK_ENUM
    {
        /// Task for the ReadWaveform statement for a waveform
        UTL_DSP_WAVEFORM_READ_TASK,

// @cond INTERNAL
        UTL_DSP_WAVEFORM_READ_HIGH_TASK,
        UTL_DSP_WAVEFORM_READ_LOW_TASK,
        UTL_DSP_WAVEFORM_READ_SOURCE_TASK,
        UTL_DSP_WAVEFORM_READ_FLOAT_TASK,
        UTL_DSP_WAVEFORM_READ_DOUBLE_TASK,
        UTL_DSP_WAVEFORM_READ_INTEGER_TASK,
// @endcond
        /// Task for the ReadWaveform statement for a sequence
        UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK
    };
    
	/// Task list for the UTL_DSP_SEQUENCE_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_SEQUENCE_TASK_ENUM
    {
        /// Task for the DefineSequence statement
        UTL_DSP_SEQUENCE_DEFINE_TASK,

        /// Task for the DeleteSequence statement
        UTL_DSP_SEQUENCE_DELETE_TASK,

        /// Task for the DeleteAllSequences statement
        UTL_DSP_SEQUENCE_DELETE_ALL_TASK
    };
    
	/// Task list for the UTL_DSP_WAVEFORM_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_WAVEFORM_TASK_ENUM
    {
        /// Task for the DefineWaveform statement
        UTL_DSP_WAVEFORM_DEFINE_TASK,

        /// Task for the DeleteWaveform statement
        UTL_DSP_WAVEFORM_DELETE_TASK,

        /// Task for the DeleteAllWaveforms statement
        UTL_DSP_WAVEFORM_DELETE_ALL_TASK
    };
    
	/// Task list for the UTL_DSP_WAVEFORM_LOAD_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_WAVEFORM_LOAD_TASK_ENUM
    {
        /// Task for the LoadWaveform statement without data
        UTL_DSP_WAVEFORM_LOAD_TASK,

        /// Task for the LoadWaveform statement with data
        UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK,

        /// Task for the LoadNormalizedWaveform statement
        UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK,

        /// Task for the LoadWaveform statement with Individual Pin data
        UTL_DSP_WAVEFORM_LOAD_PINS_WITH_DATA_TASK,

        /// Task for the LoadNormalizedWaveform statement
        UTL_DSP_WAVEFORM_LOAD_PINS_NORMALIZED_TASK,

        /// Task for loading from a file
        UTL_DSP_WAVEFORM_LOAD_FROM_FILE_TASK

    };
    
	/// Task list for the UTL_DSP_UPDATE_IQ_DATA_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_UPDATE_IQ_DATA_TASK_ENUM
    {
        /// Task to do the update
        UTL_DSP_UPDATE_IQ_DATA_TASK

    };
    
	/// Task list for the UTL_DSP_MARKER_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_MARKER_TASK_ENUM
    {
        /// Task for the EnableMarker statement
        UTL_DSP_MARKER_ENABLE_TASK,

        /// Task for the DisableMarker statement
        UTL_DSP_MARKER_DISABLE_TASK,

        /// Task for the LoadMarkers statement
        UTL_DSP_MARKER_LOAD_TASK,

        /// Task for the GetMarkerState statement
        UTL_DSP_MARKER_GET_STATE_TASK,

        /// Task for the ReadMarkers statement
        UTL_DSP_MARKER_READ_TASK,

        /// Task for the ClearMarker statement
        UTL_DSP_MARKER_CLEAR_TASK
    };
    
// @cond INTERNAL
    enum UTL_DSP_MARKER_CONNECT_TASK_ENUM
    {
        UTL_DSP_MARKER_CONNECT_TASK,
        UTL_DSP_MARKER_DISCONNECT_TASK
    };
// @endcond
    
	/// Task list for the UTL_DSP_GAIN_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_GAIN_TASK_ENUM
    {
        /// Task for the SetGain statement for the analog gain type
        UTL_DSP_GAIN_ANALOG_TASK,

        /// Task for the SetGain statement for the digital gain type
        UTL_DSP_GAIN_DIGITAL_TASK,

	    /// Task for the SetGain statement for driver to select combination of Analog & Digital gain
	    UTL_DSP_GAIN_AUTO_TASK,

        /// Task for the SetGain statement for the unspecified gain type
        UTL_DSP_GAIN_NO_TYPE_TASK,
    };

	/// Task list for the UTL_DSP_READ_SEQ_FLAG_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_READ_SEQ_FLAG_TASK_ENUM
    {
        /// Task for the ReadSequencerFlag statement 
        UTL_DSP_READ_FLAG_TASK,

        /// Task for reading the timeout status in the ReadSequencerFlag statement 
        UTL_DSP_READ_TIMEOUT_TASK
    };

	/// Task list for the UTL_DSP_STOP_STRUCT structure
	/** For backward compatability add new enums to the end of the list. */
    enum UTL_DSP_STOP_TASK_ENUM
    {
        /// Task for the Stop statement 
        UTL_DSP_STOP_TASK
    };
     
    // Primarily for use in Nighthawk for CW Source to setup AWG
    // Could be used for other purposes
    enum UTL_DSP_RF_SETUP_TASK_ENUM
    {
      UTL_DSP_RF_SETUP_AWG_IQ_TASK,
      UTL_DSP_RF_SETUP_AWG_CORR_TASK,
      UTL_DSP_RF_SETUP_MODULATION_TASK,
    };

    enum UTL_DSP_DRIVER_TASK_ENUM
      {
	UTL_DSP_DRIVER_EX_COMMAND
      };

    /// Task list for the UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT structure
    enum UTL_DSP_TRIGGER_TIME_OFFSET_TASK_ENUM
    {
      /// Task for setting the trigger time offset
      UTL_DSP_SET_TRIGGER_TIME_OFFSET_TASK,

      /// Task for getting the trigger time offset
      UTL_DSP_GET_TRIGGER_TIME_OFFSET_TASK,
    };

		enum UTL_DSP_RELAY_TASK_ENUM
		{
			UTL_DSP_RELAY_CLOSE_TASK,
			UTL_DSP_RELAY_OPEN_TASK,
			UTL_DSP_RELAY_LOAD_SWITCH_COUNT_TASK, // force driver load switch count from EEPROM
			UTL_DSP_RELAY_GET_SWITCH_COUNT_TASK, // get current switch count task from driver
			UTL_DSP_RELAY_WRITE_SWITCH_COUNT_TASK // write input switch count to the driver
		};

		struct UTL_DSP_RELAY_STRUCT : public UTL_GENERIC_STRUCT
		{
			UTL_DSP_RELAY_TASK_ENUM	Task;
			const unsigned int			Relays;
			UnsignedS2D& currentSwitchCount;
			UTL_DSP_RELAY_STRUCT(UTL_DSP_RELAY_TASK_ENUM task, const unsigned int relays, 
                                                    UnsignedS2D& outputSwitchCount) : Task(task), Relays(relays), currentSwitchCount(outputSwitchCount) {}
		};

		enum UTL_DSP_REGISTER_TASK_ENUM
		{
			UTL_DSP_REGISTER_WRITE_TASK,
			UTL_DSP_REGISTER_READ_TASK,
			UTL_DSP_REGISTER_DUMP_TASK,
			UTL_DSP_REGISTER_DUMP_DDS_TASK,
			UTL_DSP_REGISTER_DUMP_ADC_TASK,
			UTL_DSP_REGISTER_DUMP_CACHE_TASK,
		};

		struct UTL_DSP_REGISTER_STRUCT : public UTL_GENERIC_STRUCT
		{
			UTL_DSP_REGISTER_TASK_ENUM	Task;
			const unsigned short				Address;
			unsigned int 							Value;							
			UTL_DSP_REGISTER_STRUCT(UTL_DSP_REGISTER_TASK_ENUM task, const unsigned short address, const unsigned int value) : Task(task), Address(address), Value(value) {}
		};

		enum UTL_DSP_CAPTURE_STATUS_TASK_ENUM
		{
			UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK,
		};

		struct UTL_DSP_CAPTURE_STATUS_STRUCT : public UTL_GENERIC_STRUCT
		{
			// Input variables
			UTL_DSP_CAPTURE_STATUS_TASK_ENUM Task;
			unsigned NumTriggersSent;
			unsigned NumTriggersExp;
			double   TimeOutSec;

			// Output variables
			BoolM1D  Status; // true  = capture completed and did not timeout. Caller is responsible for setting size
			UTL_DSP_CAPTURE_STATUS_STRUCT(UTL_DSP_CAPTURE_STATUS_TASK_ENUM task, unsigned numTriggersSent, unsigned numTriggersExp, double timeOutSec) :
				Task(task), NumTriggersSent(numTriggersSent), NumTriggersExp(numTriggersExp), TimeOutSec(timeOutSec), Status(true) {}
		};


		enum UTL_DSP_TUNING_WORD_TASK_ENUM
		{
			UTL_DSP_TUNING_WORD_WRITE_TASK,
			UTL_DSP_TUNING_WORD_READ_TASK,
			UTL_DSP_TUNING_WORD_DUMP_TASK,
			UTL_DSP_TUNING_WORD_CACHE_TASK,
			UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK,
			UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK,
			UTL_DSP_TUNING_WORD_GET_FTW_TASK
		};

    enum UTL_DSP_DATABUFF_TASK_ENUM
    {
        /// Task for the DATABUFF task
        UTL_DSP_DATABUFF_READ_TASK,
    };
    
    struct UTL_DSP_TUNING_WORD_STRUCT : public UTL_GENERIC_STRUCT
    {
      UTL_DSP_TUNING_WORD_TASK_ENUM	Task;
      unsigned64               &TuningWord; // output variable (back to caller)
      const double              Frequency;
      const unsigned            Points;
      const unsigned            UtpAvgs;
      const unsigned            Loops;
      unsigned                  &MaxUtpAvgs; // output variable (back to caller)
      const std::vector<double> &FirFilterCoeffs; // reference for efficiency

      // Used by UTL_DSP_TUNING_WORD_GET_FTW_TASK
      UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_TASK_ENUM task, unsigned64 &tuningWord, const double frequency,
                                 unsigned &maxUtpAvgs, const std::vector<double> &firFilterCoeffs) : 
        Task(task), TuningWord(tuningWord), Frequency(frequency), Points(1), 
        UtpAvgs(1), Loops(1), MaxUtpAvgs(maxUtpAvgs), FirFilterCoeffs(firFilterCoeffs) {}

      // Used by UTL_DSP_TUNING_ENABLE TASK
      UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_TASK_ENUM task, unsigned64 &tuningWord, const unsigned points, 
                                 const unsigned utpAvgs, const unsigned loops, unsigned &maxUtpAvgs, const std::vector<double> &firFilterCoeffs) : 
        Task(task), TuningWord(tuningWord), Frequency(0.0), Points(points), 
        UtpAvgs(utpAvgs), Loops(loops), MaxUtpAvgs(maxUtpAvgs), FirFilterCoeffs(firFilterCoeffs) {}

      // Used by UTL_DSP_TUNING_WORD_WRITE and UTL_DSP_TUNING_DISABLE TASK and general purpose constructor
      UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_TASK_ENUM task, unsigned64 &tuningWord, 
                                 unsigned &maxUtpAvgs, const std::vector<double> &firFilterCoeffs) : 
        Task(task), TuningWord(tuningWord), Frequency(0.0), Points(1), 
        UtpAvgs(1), Loops(1), MaxUtpAvgs(maxUtpAvgs), FirFilterCoeffs(firFilterCoeffs) {}
    };

		enum UTL_DSP_TEST_PATTERN_TASK_ENUM
		{
			UTL_DSP_TEST_PATTERN_TASK,
		};

		struct UTL_DSP_TEST_PATTERN_STRUCT : public UTL_GENERIC_STRUCT
		{
			UTL_DSP_TEST_PATTERN_TASK_ENUM	Task;
			const unsigned char							Mode;
			const unsigned short						Pattern1;							
			const unsigned short						Pattern2;							
			UTL_DSP_TEST_PATTERN_STRUCT(UTL_DSP_TEST_PATTERN_TASK_ENUM task, const unsigned char mode, const unsigned short pattern1, const unsigned short pattern2) : Task(task), Mode(mode), 
				                          Pattern1(pattern1), Pattern2(pattern2) {}
		};

    /// A structure for passing to the UTL_DSP_PR_CONNECT property.
    struct UTL_DSP_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_CONNECT_TASK_ENUM               Task;
        
        /// Connect path (DUT, coax, etc.)
        const DSPConnectPathM1D&                Path;
        
        /// Connect mode (SE, DIFF)
        const DSPConnectModeS&                  Mode;
        
        /// Connect method (add or replace)
        const ConnectMethodS&                   Method;
        
		/// SmartMatrix control flag.  True = Matrix not affected. False = whole path is controlled.
		const bool InstrToMatrixOnly;

        /// Constructor - saves the values
        UTL_DSP_CONNECT_STRUCT
        (
            UTL_DSP_CONNECT_TASK_ENUM           task,
            const DSPConnectPathM1D&            path,
            const DSPConnectModeS&              mode,
            const ConnectMethodS&               method,
			bool iToMOnly = false
        ) 
			: Task(task), Path(path), Mode(mode), Method(method), InstrToMatrixOnly(iToMOnly)
        {}

		/// Constructor for UTL_TMU_DISCONNECT_TASK
		UTL_DSP_CONNECT_STRUCT (UTL_DSP_CONNECT_TASK_ENUM task):
		    Task (task), Path(UTL_VOID), Mode(UTL_VOID), Method(UTL_VOID), InstrToMatrixOnly(false) {}

		UTL_DSP_CONNECT_STRUCT ():
		    Task (UTL_DSP_DISCONNECT_TASK), Path(UTL_VOID), Mode(UTL_VOID), Method(UTL_VOID), InstrToMatrixOnly(false) {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_SAMPLE_CLOCK property.
    struct UTL_DSP_SAMPLE_CLOCK_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_SAMPLE_CLOCK_TASK_ENUM	Task;
        
        /// Clock source (internal, external, from sync reference)
        const DSPClockSourceS& 		Source;
        
        /// Clock reference (auto, DDS1/2)
        const DSPClockRefS&		Reference;
        
        /// Clock source sync reference
        const StringS&			SourceSyncRef;
        
        /// Clock source sync line
        const IntM1D&			SourceSyncLine;
        
        /// Clock reference sync reference
        const StringS&			ReferenceSyncRef;
        
        /// Clock reference sync line
        const IntM1D&			ReferenceSyncLine;
        
        /// Constructor - saves the values        
        UTL_DSP_SAMPLE_CLOCK_STRUCT
        (
    	    UTL_DSP_SAMPLE_CLOCK_TASK_ENUM	task,
    	    const DSPClockSourceS& 		source,
    	    const DSPClockRefS&		        reference,
    	    const StringS&			sourceSyncRef,
    	    const IntM1D&			sourceSyncLine,
    	    const StringS&			referenceSyncRef,
    	    const IntM1D&			referenceSyncLine
        ) 
        : Task(task), Source(source), Reference(reference), 
          SourceSyncRef(sourceSyncRef), SourceSyncLine(sourceSyncLine),
          ReferenceSyncRef(referenceSyncRef), ReferenceSyncLine(referenceSyncLine)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_OUTPUT_CLOCK property.
    struct UTL_DSP_OUTPUT_CLOCK_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_OUTPUT_CLOCK_TASK_ENUM	Task;
        
        /// Output clock mode (sine, square, off)
        const DSPClockModeS& 		Mode;
        
        /// Output clock frequency
        const FloatM1D&			Frequency;
        
        /// Constructor - saves the values
        UTL_DSP_OUTPUT_CLOCK_STRUCT
        (
            UTL_DSP_OUTPUT_CLOCK_TASK_ENUM	task,
            const DSPClockModeS& 		mode,
            const FloatM1D&			frequency
        ) 
        : Task(task), Mode(mode), Frequency(frequency)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_UPCONVERSION property.
    struct UTL_DSP_UPCONVERSION_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_UPCONVERSION_TASK_ENUM	        Task;
        
        /// Carrier frequency
        const FloatM1D&			        Carrier;
        
        /// Q inversion (inverted/non-inverted)
        const DSPQInversionM1D&		        QInversion;
        
        /// Constructor - saves the values
        UTL_DSP_UPCONVERSION_STRUCT
        (
            UTL_DSP_UPCONVERSION_TASK_ENUM	task,
            const FloatM1D& 		        carrier,
            const DSPQInversionM1D&		qInversion
        ) 
        : Task(task), Carrier(carrier), QInversion(qInversion)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_DOWNCONVERSION property.
    struct UTL_DSP_DOWNCONVERSION_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_DOWNCONVERSION_TASK_ENUM	Task;

        /// Carrier frequency
        const FloatM1D&			        Carrier;
        
        /// Intermediate frequency
        const FloatM1D&			        IF;
        
        /// Constructor - saves the values
        UTL_DSP_DOWNCONVERSION_STRUCT
        (
            UTL_DSP_DOWNCONVERSION_TASK_ENUM	task,
            const FloatM1D& 			carrier,
            const FloatM1D&			intermediateFrequency
        ) 
        : Task(task), Carrier(carrier), IF(intermediateFrequency)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_TRIGGER_CONNECT property.
    struct UTL_DSP_TRIGGER_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_TRIGGER_CONNECT_TASK_ENUM	   Task;
        
        /// Trigger type (start, stop, step, next, marker, etc.)
        const DSPTriggerTypeS&	         	   Type;
        
        /// Trigger event (rising, falling, high, low, etc.)
        const DSPTriggerEventS&			       Event;
        
        /// Sync reference
        const StringS&				           SyncRef;
        
        /// Sync line
        const IntM1D&				           SyncLine;
        
        /// Number of triggers to produce
        const UnsignedS&                        Count;
        
        /// Trigger period
        const FloatS&                           Period;
        
        /// EnvelopeDetector Threshold in (milli?)volts (for Nighthawk)
         const FloatM&                          Threshold;

        /// EnvelopeDetector FilterParam (for Nighthawk)
         const FloatM&                          FilterParam;

        /// EnvelopeDetector RfCalFactor (for Nighthawk)
         const FloatM&                          RfCalFactor;
         
        // Envelope Detector filter type: Frequency(Hz) specifies bandwidth of filter
        //                             or Time(seconds) specifies wiidth in seconds of sinc filter
        const bool                              FilterTypeFreq;

        /// Tells driver if command is from RF Generic driver or DSP Generic driver
        /// Used to prevent Dignh from being triggered by Envelop detector in DSP mode.
        /// True = from RF driver
        const bool                              RfAPI;

        /// Constructor - saves the values
        UTL_DSP_TRIGGER_CONNECT_STRUCT
        (
            UTL_DSP_TRIGGER_CONNECT_TASK_ENUM	task,
            const DSPTriggerTypeS& 		        type,
            const DSPTriggerEventS&		        event,
            const StringS&			            syncRef,
            const IntM1D&			            syncLine,
            const UnsignedS&                    count,
            const FloatS&                       period
        ) 
	  : Task(task), Type(type), Event(event), SyncRef(syncRef), SyncLine(syncLine), Count(count), Period(period), RfAPI(false),
	    Threshold(UTL_VOID), FilterParam(UTL_VOID), RfCalFactor(UTL_VOID), FilterTypeFreq(false)
    	{}

        UTL_DSP_TRIGGER_CONNECT_STRUCT
        (
            UTL_DSP_TRIGGER_CONNECT_TASK_ENUM	task,
	        const DSPTriggerTypeS&              type,
            const DSPTriggerEventS&		        event,
	        bool                                Rf
        ) 
	  : Task(task), Type(type), Event(event), SyncRef(UTL_VOID), SyncLine(UTL_VOID), Count(UTL_VOID), Period(UTL_VOID), RfAPI(Rf),
	    Threshold(UTL_VOID), FilterParam(UTL_VOID), RfCalFactor(UTL_VOID), FilterTypeFreq(false)
     	{}

        //Constructor for Envelope Level Trigger
        UTL_DSP_TRIGGER_CONNECT_STRUCT
        (
            UTL_DSP_TRIGGER_CONNECT_TASK_ENUM	task,
            const DSPTriggerEventS&		        event,
	        const FloatM&                       threshold,
	        const FloatM&                       filterParam,
	        const FloatM&                       rfCalFactor,
            const BoolS&                        filterType,
	        bool                                Rf
        ) 
	  : Task(task), Type(UTL_VOID), Event(event), SyncRef(UTL_VOID), SyncLine(UTL_VOID), Count(UTL_VOID), Period(UTL_VOID), RfAPI(Rf),
	    Threshold(threshold),FilterParam(filterParam), RfCalFactor(rfCalFactor), FilterTypeFreq(filterType)
    	{}
    };
    
    /// A structure for passing to the UTL_DSP_PR_SEQUENCER property.
    struct UTL_DSP_SEQUENCER_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_SEQUENCER_TASK_ENUM		Task;

        /// Sequencer flag
        const DSPSequencerFlagS&		Flag;
        
        /// Flag value
        const BoolM1D&			        Value;
        
        /// Constructor - saves the values
        UTL_DSP_SEQUENCER_STRUCT
        (
            UTL_DSP_SEQUENCER_TASK_ENUM	        task,
            const DSPSequencerFlagS& 	        flag,
            const BoolM1D&			value
        ) 
        : Task(task), Flag(flag), Value(value)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_WAVEFORM_SETUP_READ property.
    struct UTL_DSP_WAVEFORM_SETUP_READ_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_WAVEFORM_SETUP_READ_TASK_ENUM	Task;
        
        /// Waveform pointer
        UTL_DSP_WAVEFORM*				Waveform;

        /// Sample rate
        FloatM1D&					SampleRate;
        
        /// Band-regect filter (on/off)
        DSPFilterTypeM1D&				BandRejectFilter;
        
        /// Flter type (low-pass, band-pass, bypass)
        DSPFilterTypeM1D&				Filter;

        /// Filter frequency
        FloatM1D&					FilterFrequency;
        
        /// Range
        FloatM1D&					Range;
        
        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_SETUP_READ_STRUCT
        (
            UTL_DSP_WAVEFORM_SETUP_READ_TASK_ENUM	task,
            UTL_DSP_WAVEFORM* 		        	waveform,
            FloatM1D&			        	sampleRate,
            DSPFilterTypeM1D& 		        	bandRejectFilter,
            DSPFilterTypeM1D& 		        	filter,
            FloatM1D&			        	filterFrequency,
            FloatM1D&			        	range
        ) 				        
        : Task(task), Waveform(waveform), SampleRate(sampleRate), 
	  BandRejectFilter(bandRejectFilter), Filter(filter), FilterFrequency(filterFrequency), Range(range)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_WAVEFORM_LOAD property.
    struct UTL_DSP_WAVEFORM_LOAD_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	 Task;

        /// Waveform pointer (use for I when loading both I and Q)  
        UTL_DSP_WAVEFORM*	  Waveform;		
        
        /// Waveform data to load (use for I when loading both I and Q)  
        const FloatM1D&		  Data;			

        /// Data scaling enable/disable
        const BoolM&		  Scaling;
        
        /// Q waveform pointer
        UTL_DSP_WAVEFORM*	  WaveformQ;	
        
        /// Q waveform data to load
        const FloatM1D&		  DataQ;	
        
        /// I/Q Skew enable/disable
        const BoolS&		  ApplyIQSkew;
				static BoolS ApplyIQSkewDefault;

        /// Pin list. Used when loading separate data on individual pins in the same waveform
        const PinML&              Pins;

        /// Pin Data when loading separate pin data on diffent pins
        const FloatM2D&           PinData;
        
        /// Minimum Interpolation
        const BoolS&		  MinInterpolation;

        /// Zero Order Hold
        const BoolS&		  ZeroOrderHold;

        /// Filename
        const StringS& Filename;


        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_LOAD_STRUCT
        (
            UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	task,
            UTL_DSP_WAVEFORM*	waveform,
            const FloatM1D&		data,
            const BoolM&		scaling,
            UTL_DSP_WAVEFORM*	waveformQ = NULL,
            const FloatM1D&		dataQ 	  = UTL_VOID,
	    const PinML&                pins = UTL_VOID,
	    const FloatM2D&            pin_data = UTL_VOID
        ) 
        : Task(task), Waveform(waveform), Data(data), Scaling(scaling),
	  WaveformQ(waveformQ), DataQ(dataQ), ApplyIQSkew(ApplyIQSkewDefault),
	  Pins(pins), PinData(pin_data), MinInterpolation(false), 
            ZeroOrderHold(false), Filename(UTL_VOID)

        {}
        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_LOAD_STRUCT
        (
            UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	task,
            UTL_DSP_WAVEFORM*	waveform,
            const FloatM1D&		data,
            const BoolM&		scaling,
            const BoolS&		applyIQSkew,
						const BoolS&		min_interpolation = false,
						const BoolS&		zero_order_hold = false
        ) 
        : Task(task), Waveform(waveform), Data(data), Scaling(scaling),
	  WaveformQ(NULL), DataQ(UTL_VOID), ApplyIQSkew(applyIQSkew),
	  Pins(UTL_VOID),PinData(UTL_VOID), MinInterpolation(min_interpolation), 
					ZeroOrderHold(zero_order_hold), Filename(UTL_VOID)

        {}
        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_LOAD_STRUCT
        (
            UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	task,
            UTL_DSP_WAVEFORM*	waveform,
            const FloatM1D&		data,
            const BoolM&		scaling,
            UTL_DSP_WAVEFORM*	waveformQ, 
            const FloatM1D&		dataQ, 	  
            const BoolS&		applyIQSkew,
						const BoolS&		min_interpolation = false,
						const BoolS&		zero_order_hold = false
        ) 
        : Task(task), Waveform(waveform), Data(data), Scaling(scaling),
	  WaveformQ(waveformQ), DataQ(dataQ), ApplyIQSkew(applyIQSkew),
	  Pins(UTL_VOID),PinData(UTL_VOID), MinInterpolation(min_interpolation), 
					ZeroOrderHold(zero_order_hold), Filename(UTL_VOID)
        {}   
  
        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_LOAD_STRUCT
        (
            UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	task,
            UTL_DSP_WAVEFORM*	waveform,
	    const PinML&                pins,
            const FloatM2D&		pin_data,
            const BoolM&		scaling,
            const BoolS&		applyIQSkew 
        ) 
        : Task(task), Waveform(waveform), Pins(pins), PinData(pin_data), Scaling(scaling),
	  Data(UTL_VOID), WaveformQ(NULL), DataQ(UTL_VOID), ApplyIQSkew(applyIQSkew), 
					MinInterpolation(false), ZeroOrderHold(false), Filename(UTL_VOID)
        {}  

        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_LOAD_STRUCT
        (
            UTL_DSP_WAVEFORM_LOAD_TASK_ENUM	task,
            UTL_DSP_WAVEFORM*	waveform,
            const StringS&      filename
        ) 
        : Task(task), Waveform(waveform), Data(UTL_VOID), Scaling(UTL_VOID),
        WaveformQ(NULL), DataQ(UTL_VOID), ApplyIQSkew(false),
        Pins(UTL_VOID), PinData(UTL_VOID), MinInterpolation(false), 
        ZeroOrderHold(false), Filename(filename)

        {}
 
    };
    
    /// A structure for passing to the UTL_DSP_PR_WAVEFORM_READ property.
    struct UTL_DSP_WAVEFORM_READ_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_WAVEFORM_READ_TASK_ENUM         Task;
        /// Waveform pointer
        UTL_DSP_WAVEFORM*                       Waveform;
        /// Sequence pointer
        UTL_DSP_SEQUENCE*                       Sequence;
        /// Waveform offset
        const UnsignedM1D&                      OffsetM1D;
        /// Number of points to read
        const UnsignedM1D&                      CountM1D;
        /// Store data here
        const FloatM2D&                         DataM2D;
        /// Or here
        const IntM2D&                           IDataM2D;
        /// Slot to read for per channel access
        const unsigned                          Slot;
        /// Channel to read for per channel access
        const unsigned                          Channel;
        /// Waveform offset for per channel access
        const unsigned                          Offset;
        /// Number of points to read for per channel access
        const unsigned                          Count;
        const float*                            FloatPtr;
        /// Store double data here for per channel access
        const double*                           DoublePtr;
        /// Data type (DCTM) - high, low, source, all        
        const DSPDataTypeS&                     DataType;
        static DSPDataTypeS                     DataTypeDefault;
        /// Integer read factor
        const IntS&                             ScaleFactor;
        /// Enable FIR filter
        const bool                              EnableFIR; 
        /// Multiplication Factor
        const FloatM1D&                         MultFactor;
        
        /// Constructor (DragonRF)
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM task,
                                      UTL_DSP_WAVEFORM* waveform,
                                      const UnsignedM1D& offsetM1D,
                                      const UnsignedM1D& countM1D,
                                      const FloatM2D& dataM2D,
                                      const DSPDataTypeS& data_type,
                                      const bool enable_fir) :
            Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), DataType(data_type), EnableFIR(enable_fir), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), 
            Count(0), FloatPtr(NULL), ScaleFactor(UTL_VOID), DoublePtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM task,
                                      UTL_DSP_WAVEFORM* waveform,
                                      const UnsignedM1D& offsetM1D,
                                      const UnsignedM1D& countM1D,
                                      const FloatM2D& dataM2D,
                                      const DSPDataTypeS& data_type,
                                      const bool enable_fir,
                                      const FloatM1D& multFactor) :
            Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), DataType(data_type), EnableFIR(enable_fir), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), 
            Count(0), FloatPtr(NULL), ScaleFactor(UTL_VOID), DoublePtr(NULL), Sequence(NULL), MultFactor(multFactor)
        { /* Intentionally left blank */ }
                        
        /// Constructor for per channel access
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM task,
                                      UTL_DSP_WAVEFORM* waveform,
                                      const UnsignedM1D& offsetM1D,    // used for SV read
                                      const UnsignedM1D& countM1D,     // used for SV read
                                      const FloatM2D&    dataM2D,      // used for SV read
                                      const unsigned&    slot,         // used for direct float read
                                      const unsigned&    channel,      // used for direct float read
                                      const unsigned&    offset,       // used for direct float read
                                      const unsigned&    count,        // used for direct float read
                                      const float*       floatPtr,     // used for direct float read
                                      const DSPDataTypeS& data_type) :
            Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(slot), Channel(channel), Offset(offset), Count(count),
            FloatPtr(floatPtr), DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM task,
                                      UTL_DSP_WAVEFORM* waveform,
                                      const UnsignedM1D& offsetM1D,    // used for SV read
                                      const UnsignedM1D& countM1D,     // used for SV read
                                      const FloatM2D&    dataM2D,      // used for SV read
                                      const unsigned&    slot,         // used for direct float read
                                      const unsigned&    channel,      // used for direct float read
                                      const unsigned&    offset,       // used for direct float read
                                      const unsigned&    count,        // used for direct float read
                                      const float*       floatPtr,     // used for direct float read
                                      const DSPDataTypeS& data_type,
                                      const FloatM1D& multFactor) :
            Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(slot), Channel(channel), Offset(offset), Count(count),
            FloatPtr(floatPtr), DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(multFactor)
        { /* Intentionally left blank */ }

        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_WAVEFORM*                   waveform,
                                      const UnsignedM1D&                  offsetM1D,    // used for SV read
                                      const UnsignedM1D&                  countM1D,     // used for SV read
                                      const FloatM2D&                     dataM2D,      // used for SV read
                                      const DSPDataTypeS&                 data_type) :
               Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), Count(0), FloatPtr(NULL),
               DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_WAVEFORM*                   waveform,
                                      const UnsignedM1D&                  offsetM1D,    // used for SV read
                                      const UnsignedM1D&                  countM1D,     // used for SV read
                                      const FloatM2D&                     dataM2D,      // used for SV read
                                      const DSPDataTypeS&                 data_type,
                                      const FloatM1D&                     multFactor) :
               Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), Count(0), FloatPtr(NULL),
               DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(multFactor)
        { /* Intentionally left blank */ }

        /// Constructor - saves the values (for Sequence support)
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_SEQUENCE*                   sequence,
                                      const UnsignedM1D&                  offsetM1D,    // used for SV read
                                      const UnsignedM1D&                  countM1D,     // used for SV read
                                      const FloatM2D&                     dataM2D,      // used for SV read
                                      const DSPDataTypeS&                 data_type) :
               Task(task), Waveform(NULL), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), Count(0), FloatPtr(NULL),
               DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(sequence), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_SEQUENCE*                   sequence,
                                      const UnsignedM1D&                  offsetM1D,    // used for SV read
                                      const UnsignedM1D&                  countM1D,     // used for SV read
                                      const FloatM2D&                     dataM2D,      // used for SV read
                                      const DSPDataTypeS&                 data_type,
                                      const FloatM1D&                     multFactor) :
               Task(task), Waveform(NULL), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(dataM2D), IDataM2D(UTL_VOID), Slot(0), Channel(0), Offset(0), Count(0), FloatPtr(NULL),
               DataType(data_type), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(sequence), MultFactor(multFactor)
        { /* Intentionally left blank */ }

        /// Constructor - for Integer readback
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_WAVEFORM*                   waveform,
                                      const UnsignedM1D&                  offsetM1D,    // used for SV read
                                      const UnsignedM1D&                  countM1D,     // used for SV read
                                      const IntM2D&                       idataM2D,      // used for SV read
                                      const IntS&                         scaleFactor) :
            Task(task), Waveform(waveform), OffsetM1D(offsetM1D), CountM1D(countM1D), DataM2D(UTL_VOID), IDataM2D(idataM2D), Slot(0), Channel(0), Offset(0), Count(0), FloatPtr(NULL),
            DataType(UTL_VOID), ScaleFactor(scaleFactor), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        /// Constructor for per channel access
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_WAVEFORM*                   waveform,
                                      const unsigned&                     slot,         // used for direct float read
                                      const unsigned&                     channel,      // used for direct float read
                                      const unsigned&                     offset,       // used for direct float read
                                      const unsigned&                     count,        // used for direct float read
                                      const float*                        floatPtr) :   // used for direct float read
            Task(task), Waveform(waveform), OffsetM1D(UTL_VOID), CountM1D(UTL_VOID), DataM2D(UTL_VOID), IDataM2D(UTL_VOID), Slot(slot), Channel(channel), Offset(offset), Count(count),
            FloatPtr(floatPtr), DataType(DSP_DATA_TYPE_ALL), ScaleFactor(UTL_VOID), EnableFIR(false), DoublePtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }

        /// Constructor for per channel access
        UTL_DSP_WAVEFORM_READ_STRUCT (UTL_DSP_WAVEFORM_READ_TASK_ENUM     task,
                                      UTL_DSP_WAVEFORM*                   waveform,
                                      const unsigned&                     slot,         // used for direct float read
                                      const unsigned&                     channel,      // used for direct float read
                                      const unsigned&                     offset,       // used for direct float read
                                      const unsigned&                     count,        // used for direct float read
                                      const double*                       doublePtr) :  // used for direct float read
            Task(task), Waveform(waveform), OffsetM1D(UTL_VOID), CountM1D(UTL_VOID), DataM2D(UTL_VOID), IDataM2D(UTL_VOID), Slot(slot), Channel(channel), Offset(offset), Count(count),
            DoublePtr(doublePtr), DataType(DSP_DATA_TYPE_ALL), ScaleFactor(UTL_VOID), EnableFIR(false), FloatPtr(NULL), Sequence(NULL), MultFactor(UTL_VOID)
        { /* Intentionally left blank */ }
    };
    
    /// A structure for passing to the UTL_DSP_PR_WAVEFORM property.
    struct UTL_DSP_WAVEFORM_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_WAVEFORM_TASK_ENUM	        Task;
        
        /// Waveform pointer
        UTL_DSP_WAVEFORM*			Waveform;
        
        /// Constructor - saves the values
        UTL_DSP_WAVEFORM_STRUCT
        (
            UTL_DSP_WAVEFORM_TASK_ENUM	        task,
            UTL_DSP_WAVEFORM*		        waveform
        ) 
        : Task(task), Waveform(waveform)
        {}
    };

    /// A structure for passing to the UTL_DSP_PR_UPDATE_IQ_DATA property.
    struct UTL_DSP_UPDATE_IQ_DATA_STRUCT : public UTL_GENERIC_STRUCT
    {  
        /// Task to execute
        UTL_DSP_UPDATE_IQ_DATA_TASK_ENUM Task;
        
        /// Waveform pointer
        UTL_DSP_WAVEFORM* Waveform;		
        
        /// Waveform data to load
        const FloatM2D& Data;			
        
        /// Constructor - saves the values
        UTL_DSP_UPDATE_IQ_DATA_STRUCT
        (
            UTL_DSP_UPDATE_IQ_DATA_TASK_ENUM task,
            UTL_DSP_WAVEFORM*	  waveform,
            const FloatM2D&		  data	
        ) 
        : Task(task), Waveform(waveform), Data(data)
        {}
    };




    /// A structure for passing to the UTL_DSP_PR_SEQUENCE property.
    struct UTL_DSP_SEQUENCE_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_SEQUENCE_TASK_ENUM	        Task;
        
        /// Sequence pointer
        UTL_DSP_SEQUENCE*			Sequence;
        
        /// Constructor - saves the values
        UTL_DSP_SEQUENCE_STRUCT
        (
            UTL_DSP_SEQUENCE_TASK_ENUM	        task,
            UTL_DSP_SEQUENCE*		        sequence
        ) 
        : Task(task), Sequence(sequence)
        {}
    };
    
    /// A structure for passing to the UTL_DSP_PR_MARKER property.
    struct UTL_DSP_MARKER_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_MARKER_TASK_ENUM            Task;

		/// Waveform pointer
        const UTL_DSP_WAVEFORM*             Waveform;
        
        /// Marker selection
        const DSPMarkerS&                   Marker;
        
        /// Marker data
        const UnsignedM2D&                  Data;
        
        /// Single shot flag 
        const BoolS&                        SingleShot;   // AWGHSB only
    	
        /// Constructor - saves the values
        UTL_DSP_MARKER_STRUCT
        (
            UTL_DSP_MARKER_TASK_ENUM        task,
            const UTL_DSP_WAVEFORM*         waveform,
            const DSPMarkerS&               marker,
            const UnsignedM2D&              data,
            const BoolS&                    singleShot
        ) 
        : Task(task), Waveform(waveform), Marker(marker), Data(data), SingleShot(singleShot)
        {}
    };
    
    
// @cond INTERNAL
    struct UTL_DSP_MARKER_CONNECT_STRUCT : public UTL_GENERIC_STRUCT
    {
        UTL_DSP_MARKER_CONNECT_TASK_ENUM        Task;
        const StringS&                          SyncRef;
        const IntM1D&                           SyncLine;    
    	
        UTL_DSP_MARKER_CONNECT_STRUCT
        (
            UTL_DSP_MARKER_CONNECT_TASK_ENUM        task,
            const StringS&                          syncRef,
            const IntM1D&                           syncLine
        ) 
        : Task(task), SyncRef(syncRef), SyncLine(syncLine)
        {}
    };
// @endcond
    
    
    /// A structure for passing to the UTL_DSP_PR_GAIN property.
    struct UTL_DSP_GAIN_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_GAIN_TASK_ENUM	Task;
        
        /// Gain
        const FloatM1D&             Gain;
    	
        /// Constructor - saves the values
      UTL_DSP_GAIN_STRUCT
      (
           UTL_DSP_GAIN_TASK_ENUM	task,
           const FloatM1D&	        gain
      ) 
      : Task(task), Gain(gain)
      {}
    };
    
    
    /// A structure for passing to the UTL_DSP_PR_SEQUENCER_FLAG_VALUE property.
    struct UTL_DSP_READ_SEQ_FLAG_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_READ_SEQ_FLAG_TASK_ENUM Task;
        
        /// Sequencer flag
        DSPSequencerFlagS& Flag;
        
        /// Sequencer flags
        DSPSequencerFlagM1D& Flags;
        
        /// Flag return value
        BoolM1D&             ReturnValue;
    	
        /// Constructor - saves the values
        UTL_DSP_READ_SEQ_FLAG_STRUCT
        (
            UTL_DSP_READ_SEQ_FLAG_TASK_ENUM task,
            DSPSequencerFlagS& flag,
            DSPSequencerFlagM1D& flags,
            BoolM1D&             returnValue
        ) 
            : Task(task), Flag(flag), Flags(flags), ReturnValue(returnValue)
            {}
    };


    /// A structure for passing to the UTL_DSP_PR_STOP property.
    struct UTL_DSP_STOP_STRUCT : public UTL_GENERIC_STRUCT
    {
        /// Task to execute
        UTL_DSP_STOP_TASK_ENUM Task;
        
        /// Hold last value flag
        BoolM1D&               HoldLastValue;
    	
        /// Constructor - saves the values
        UTL_DSP_STOP_STRUCT
        (
            UTL_DSP_STOP_TASK_ENUM task,
            BoolM1D&               holdLastValue
        ) 
            : Task(task), HoldLastValue(holdLastValue)
            {}
    };
  
    // A structure for passing AWG setup information on Nighthawk when sourcing unmodulated waveform
    struct  UTL_DSP_RF_SETUP_STRUCT : public UTL_GENERIC_STRUCT
    {
      UTL_DSP_RF_SETUP_TASK_ENUM Task;
      
      unsigned Brick;
      double OffsetFreq;
      double I_PeakVoltage;
      double Q_PeakVoltage;
      double I_OffsetVoltage;
      double Q_OffsetVoltage;
      double I_DCOutput;
      double Q_DCOutput;
      bool ModulationEnabled;
      double GainImbalance;
      double QuadPhaseError;
      
      UTL_DSP_RF_SETUP_STRUCT
      (
	UTL_DSP_RF_SETUP_TASK_ENUM task,
	unsigned brick, 
	double offsetFreq,
	double I_Peak,
	double Q_Peak,
	double I_Offset,
	double Q_Offset,
	double I_DCOut,
	double Q_DCOut,
	double gainImbalance,
	double quadPhaseError,
	bool Modulation

	)
	: Task(task),Brick(brick),OffsetFreq(offsetFreq),I_PeakVoltage(I_Peak),Q_PeakVoltage(Q_Peak),
	  I_OffsetVoltage(I_Offset),Q_OffsetVoltage(Q_Offset),I_DCOutput(I_DCOut),Q_DCOutput(Q_DCOut),
	  GainImbalance(gainImbalance),QuadPhaseError(quadPhaseError), ModulationEnabled(Modulation)
      {}

      UTL_DSP_RF_SETUP_STRUCT(UTL_DSP_RF_SETUP_TASK_ENUM task,unsigned brick, bool Modulation)
	: Task(task),Brick(brick),OffsetFreq(0),I_PeakVoltage(0),Q_PeakVoltage(0),
	  I_OffsetVoltage(0),Q_OffsetVoltage(0),I_DCOutput(0),Q_DCOutput(0),
	  GainImbalance(0),QuadPhaseError(0),ModulationEnabled(Modulation)
      {}
   };
    struct UTL_DSP_DRIVER_STRUCT : public UTL_GENERIC_STRUCT
    {
      UTL_DSP_DRIVER_TASK_ENUM Task;
      const StringS& Command;

      UTL_DSP_DRIVER_STRUCT(UTL_DSP_DRIVER_TASK_ENUM task, const StringS& command): Task(task), Command(command)
      {}
    };

    // A structure for passing trigger time offset
    struct UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT : public UTL_GENERIC_STRUCT
    {
      UTL_DSP_TRIGGER_TIME_OFFSET_TASK_ENUM Task;
      const DSPTriggerTypeS&  Type;
      const FloatM1D&         Offset;

      UTL_DSP_TRIGGER_TIME_OFFSET_STRUCT(UTL_DSP_TRIGGER_TIME_OFFSET_TASK_ENUM task, const DSPTriggerTypeS&  type, const FloatM1D& offset): Task(task), Type(type), Offset(offset)
      {}
    };


		// digitizer measure setup structure
		enum UTL_DSP_READ_SETUP_ENUM
		{
			UTL_DSP_READ_SETUP_TASK,
		};
		struct UTL_DSP_READ_SETUP_STRUCT : public UTL_GENERIC_STRUCT
		{
			UTL_DSP_READ_SETUP_ENUM	Task;
			const UnsignedS&        DecimationRatio;
			const FloatS&           Carrier;
			const FloatS&           IFFrequency;
			const UnsignedS&        UndersamplingFactor;
			const UnsignedS&        ResequenceModulo;

			UTL_DSP_READ_SETUP_STRUCT (UTL_DSP_READ_SETUP_ENUM task, const UnsignedS& decimation_ratio, const FloatS& carrier, const FloatS& if_frequency, const UnsignedS& undersampling_factor, 
																 const UnsignedS& resequence_modulo) :
				DecimationRatio(decimation_ratio), Carrier(carrier), IFFrequency(if_frequency), UndersamplingFactor(undersampling_factor), ResequenceModulo(resequence_modulo)
			{
			}
		};

        enum UTL_DSP_PR_DIAGNOSTIC_ENUM
        {
            UTL_DSP_PR_DIAGNOSTIC_SELFTEST_TASK,
            UTL_DSP_PR_DIAGNOSTIC_NUM,
        };

        struct UTL_DSP_PR_DIAGNOSTIC_STRUCT: public UTL_GENERIC_STRUCT
        {
            UTL_DSP_PR_DIAGNOSTIC_ENUM Task;
            const UnsignedS& Slot;
            BoolS& Result;
            StringS& Comment;

            UTL_DSP_PR_DIAGNOSTIC_STRUCT(UTL_DSP_PR_DIAGNOSTIC_ENUM task, const UnsignedS& slot, BoolS& result, StringS& comment) :
                                            Task(task), Slot(slot), Result(result), Comment(comment)
            {
            }
        };

    struct UTL_DSP_CLOCK_PARAMS_STRUCT : public UTL_GENERIC_STRUCT
    {
        // Input values
        FloatS    const &SampleRate;
        UnsignedS const &DecimationRatio;
        UnsignedS const &Samples;
        bool             IsDdc;
        bool             IsSweptS;

        // Computed values
        FloatM    ComputedSampleRate;
        FloatM    ComputedConverterRate;
        UnsignedM ComputedDecimationRatio;
        unsigned  ComputedModulo; // for undersampling with sample reorder support

        // Constructor
        UTL_DSP_CLOCK_PARAMS_STRUCT(FloatS const &sampleRate, UnsignedS const &decimationRatio, UnsignedS const &samples, bool isDdc, bool isSweptS) :
            SampleRate(sampleRate), DecimationRatio(decimationRatio), Samples(samples), IsDdc(isDdc), IsSweptS(isSweptS),
            ComputedSampleRate(0.0), ComputedConverterRate(0.0), ComputedDecimationRatio(1), ComputedModulo(1) {
        }

        // Constructor if SweptS is not needed
        UTL_DSP_CLOCK_PARAMS_STRUCT(FloatS const &sampleRate, UnsignedS const &decimationRatio, UnsignedS const &samples, bool isDdc) :
            SampleRate(sampleRate), DecimationRatio(decimationRatio), Samples(samples), IsDdc(isDdc), IsSweptS(false),
            ComputedSampleRate(0.0), ComputedConverterRate(0.0), ComputedDecimationRatio(1), ComputedModulo(1) {
        }
    };

    struct UTL_DSP_DECIMATION_STAGES_STRUCT : public UTL_GENERIC_STRUCT
    {
        // Input values
        unsigned total;
        unsigned firstStage;
        unsigned secondStage;

        // Constructor
        UTL_DSP_DECIMATION_STAGES_STRUCT(unsigned &Total, unsigned &FirstStage, unsigned &SecondStage) :
            total(Total), firstStage(FirstStage), secondStage(SecondStage) {
        }
    };

    struct UTL_DSP_CALC_CAPTURE_TIME_STRUCT : public UTL_GENERIC_STRUCT
    { 
        // Input variables
        bool IsDdc;
        bool IsUtpSync;
        unsigned long Samples;
        unsigned Averages;
        double EffectiveSampleRate;

        // Output variables
        FloatM1D DigitizerCaptureTimeSec; // Caller is responsible for setting size

        UTL_DSP_CALC_CAPTURE_TIME_STRUCT(bool isDdc, bool isUtpSync, unsigned long samples, unsigned averages, double effectiveSampleRate) :
            IsDdc(isDdc), IsUtpSync(isUtpSync), Samples(samples), Averages(averages), EffectiveSampleRate(effectiveSampleRate), DigitizerCaptureTimeSec(0.0) 
        { /* Intentionally left blank */ }
    };

    // named data buffer read structure
    struct UTL_DSP_DATABUFF_READ_STRUCT : public UTL_GENERIC_STRUCT
    {
        
        UTL_DSP_DATABUFF_TASK_ENUM  Task; // For future updates
        const StringS&          BuffName;
        const FloatM1D&         MultFactor;
        
        UTL_DSP_DATABUFF_READ_STRUCT (UTL_DSP_DATABUFF_TASK_ENUM task, const StringS& buffName, const FloatM1D &mfac=UTL_VOID) :
            Task(task), BuffName(buffName), MultFactor(mfac)
        {
        }
    };

    /// GDT class for use in DSP drivers 
    class DSP_GDT_Instrument : public UTL_GDT_INSTRUMENT
    {
    public:
    
        /// Constructor
        DSP_GDT_Instrument(int hw_type)  
          : UTL_GDT_INSTRUMENT("DSP", hw_type)
        { 
        }
    
        /// Destructor
        ~DSP_GDT_Instrument()
        { 
        }
    
        /// Initializes the GDT properties;
        int Initialize();	

        /// Updates the GDT properties from the hardware.
        void GetProperties(const PinML& pins);

        /// Checks for interrelated GDT properties upon user interaction.
        void CheckProperties(const PinM&  pin);

        /// Updates the hardware from the GDT properties.
        void ApplyProperties(const PinM&  pin);

        /// Executes a GDT operation.
        void DoOperation(const PinML& pins, int operation);
        
        /// Loads the enumerations and the panel XMLs. 
        /** Must be implemented in derived classes. */
        virtual void InitializeSpecific();	
    
    private:
    
        void GetWaveformProperties(const PinML& pins);
        void SetEditable(int prop_id, const PinML&, const BoolM&);
        void SetEditable(int prop_id, const PinML&, const BoolM1D&);
        void SetEditable(int prop_id, int pinIdx, int siteNum, bool);
    };
    
    /// DSP GDT property IDs.
    /** For backwards compatability add new enums to the end of the list. */



    ///////////////////////////////////////////////////////////////////////////////
    // DSP DCTM GDT Instrument Class
    ///////////////////////////////////////////////////////////////////////////////
    //
    class DSP_DCTM_GDT_Instrument : public UTL_GDT_INSTRUMENT
    {
    public:
    
        DSP_DCTM_GDT_Instrument(int hw_type)  
          : UTL_GDT_INSTRUMENT("DSP", hw_type)
        { 
        }
    
        ~DSP_DCTM_GDT_Instrument()
        { 
        }
    
        int Initialize();	
        void GetProperties(const PinML& pins);
        void GetDCProperties(const PinML& pins);
        void GetACProperties(const PinML& pins);
        void CheckProperties(const PinM&  pin);
        void ApplyProperties(const PinM&  pin);
        void ApplyACProperties(const PinM&  pin);
        void ApplyDCProperties(const PinM&  pin);
        void DoOperation(const PinML& pins, int operation);
        
        // Virtual method that is overridden by derived physical instrument classes	
        virtual void InitializeSpecific();	
    
    private:
    
        void GetWaveformProperties(const PinML& pins);

        void SetEditable(int prop_id, const PinML&, const BoolM&);
        void SetEditable(int prop_id, const PinML&, const BoolM1D&);

        void SetEditable(int prop_id, int pinIdx, int siteNum, bool);
    };
    
    ///////////////////////////////////////////////////////////////////////////////

    enum DSP_GDT_PR
    {
        DSP_GDT_PR_CONNECT_MODE_DUT,		
        DSP_GDT_PR_CONNECT_MODE_DUT_TO_ABUS,		
        DSP_GDT_PR_CONNECT_MODE_COAX1,		
        DSP_GDT_PR_CONNECT_MODE_COAX2,		
        DSP_GDT_PR_CONNECT_MODE_COAX3,		
        DSP_GDT_PR_CONNECT_MODE_LOOPBACK,		
        DSP_GDT_PR_CONNECT_METHOD,				    
        DSP_GDT_PR_CONNECT_DZ,				        
        DSP_GDT_PR_RELAY_DSP_TO_DUT,  	            
        DSP_GDT_PR_RELAY_DSP_TO_ABUS,			//	so it does not show in the spreadsheet
        DSP_GDT_PR_RELAY_ABUS_TO_DUT,				
        DSP_GDT_PR_RELAY_DSP_TO_COAX1,			    
        DSP_GDT_PR_RELAY_DSP_TO_COAX2,			    
        DSP_GDT_PR_RELAY_DSP_TO_COAX3,			    
        DSP_GDT_PR_RELAY_LOOPBACK, 			    
        DSP_GDT_PR_DUT_IMPEDANCE,					
        
        DSP_GDT_PR_ANALOG_GAIN,					        
        DSP_GDT_PR_DIGITAL_GAIN,					        
        DSP_GDT_PR_CONFIGURATION,					
        DSP_GDT_PR_RESOLUTION,					    
        DSP_GDT_PR_OFFSET_MODE,					
        DSP_GDT_PR_OFFSET,			                
        
        DSP_GDT_PR_CLOCK_SOURCE,					
        DSP_GDT_PR_CLOCK_SOURCE_SYNCREF,			
        DSP_GDT_PR_CLOCK_REFERENCE,					    
        DSP_GDT_PR_RESOLVED_CLOCK_FREQ,					    
        DSP_GDT_PR_OUTPUT_CLOCK_MODE,				
        DSP_GDT_PR_OUTPUT_CLOCK_FREQ,				
        
        DSP_GDT_PR_INTERPOLATION,			        
        DSP_GDT_PR_INTERPOLATION_RATIO,			
        DSP_GDT_PR_UPCONVERSION,			        
        DSP_GDT_PR_UPCONVERSION_CARRIER,			
        DSP_GDT_PR_UPCONVERSION_Q,			        
        DSP_GDT_PR_DOWNCONVERSION,			        
        DSP_GDT_PR_DOWNCONVERSION_CARRIER,		    
        DSP_GDT_PR_DOWNCONVERSION_IF,			    
        DSP_GDT_PR_DOWNCONVERSION_LO,			    
        DSP_GDT_PR_DECIMATION,	    
        DSP_GDT_PR_DIVIDER,	    
        DSP_GDT_PR_POINT_CLOCK_DIVIDER,	    
		DSP_GDT_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY,
		DSP_GDT_PR_DOWN_DIGITAL_FILTER,
		DSP_GDT_PR_DIGITAL_FILTER,
        DSP_GDT_PR_LOW_PRECISION,			        
        DSP_GDT_PR_LOW_SAMPLING,			        
        DSP_GDT_PR_EXTENDED_FREQ_MODE,
        
        DSP_GDT_PR_TRIGGER_START_STATE,			
        DSP_GDT_PR_TRIGGER_START_SOURCE,	        
        DSP_GDT_PR_TRIGGER_START_EVENT,			
        DSP_GDT_PR_TRIGGER_START_SYNCREF,		    
        
        DSP_GDT_PR_TRIGGER_STEP_STATE,			    
        DSP_GDT_PR_TRIGGER_STEP_SOURCE,	        
        DSP_GDT_PR_TRIGGER_STEP_EVENT,			    
        DSP_GDT_PR_TRIGGER_STEP_SYNCREF,		    
        DSP_GDT_PR_TRIGGER_STEP_INTERNAL_TRIGGER,		    
        DSP_GDT_PR_TRIGGER_STEP_INTERNAL_PERIOD,		    
        
        DSP_GDT_PR_TRIGGER_STOP_STATE,			    
        DSP_GDT_PR_TRIGGER_STOP_SOURCE,	        
        DSP_GDT_PR_TRIGGER_STOP_EVENT,			    
        DSP_GDT_PR_TRIGGER_STOP_SYNCREF,		    
        
        DSP_GDT_PR_TRIGGER_NEXT_STATE,			    
        DSP_GDT_PR_TRIGGER_NEXT_SOURCE,	        
        DSP_GDT_PR_TRIGGER_NEXT_EVENT,			    
        DSP_GDT_PR_TRIGGER_NEXT_SYNCREF,		    
        
        DSP_GDT_PR_TRIGGER_GATE_STATE,			    
        DSP_GDT_PR_TRIGGER_GATE_SOURCE,	        
        DSP_GDT_PR_TRIGGER_GATE_EVENT,			    
        DSP_GDT_PR_TRIGGER_GATE_SYNCREF,		    
        
        DSP_GDT_PR_TRIGGER_DELAY,		            
        DSP_GDT_PR_STATUS,			            
        DSP_GDT_PR_OVERRANGE,			            
        DSP_GDT_PR_OVERRANGE_MODE,			            
        DSP_GDT_PR_RELAY_STATIC_DC,	            
        DSP_GDT_PR_STATIC_DC_VALUE,                
        DSP_GDT_PR_FUNCTION,                       
        DSP_GDT_PR_SEQUENCER_FLAGS,               
        DSP_GDT_PR_WAVEFORM_NAME,		        
        DSP_GDT_PR_WAVEFORM_TYPE,		        
        DSP_GDT_PR_WAVEFORM_RANGE,			        
        DSP_GDT_PR_WAVEFORM_FILTER_TYPE,			
        DSP_GDT_PR_WAVEFORM_FILTER_FREQ,			
        DSP_GDT_PR_WAVEFORM_POINTS,				
        DSP_GDT_PR_WAVEFORM_SAMPLE_RATE,			
        DSP_GDT_PR_WAVEFORM_LOOP_COUNT,			
        DSP_GDT_PR_WAVEFORM_UTP_AVERAGES,			
        DSP_GDT_PR_WAVEFORM_SEL_OFFSET,			
        DSP_GDT_PR_WAVEFORM_SEL_COUNT,		        
        DSP_GDT_PR_WAVEFORM_BAND_REJECT,			
        DSP_GDT_PR_SEQUENCE_WAVELET_NAME,
        DSP_GDT_PR_SEQUENCE_REPEAT_COUNT,
        DSP_GDT_PR_SEQUENCE_EXTRA_SAMPLES,
        DSP_GDT_PR_SEQUENCE_JUMP_TO_LABEL,
        DSP_GDT_PR_SEQUENCE_JUMP_MODE,
        DSP_GDT_PR_RESOLVED_RANGE,	                
        DSP_GDT_PR_RESOLVED_FILTER_FREQ,	        
        DSP_GDT_PR_RESOLVED_SAMPLE_RATE,           
        DSP_GDT_PR_HARDWARE_RANGE,	                
        DSP_GDT_PR_HARDWARE_FILTER_FREQ,	        
        DSP_GDT_PR_HARDWARE_SAMPLE_RATE,           
        DSP_GDT_PR_MARKER1,                        
        DSP_GDT_PR_MARKER2,
        DSP_GDT_PR_SEQUENCE_WAVELET_IN_PHASE,                        
        DSP_GDT_PR_SEQUENCE_WAVELET_ENABLE_MARKER,
        
        // DCTM DC SOURCE/MEASURE
        
        DSP_DCTM_GDT_DMSR_WAVE_NAME,
        DSP_DCTM_GDT_DMSR_CAPTURE_HI,
        DSP_DCTM_GDT_DMSR_CAPTURE_HI_LO,
        DSP_DCTM_GDT_DMSR_CAPTURE_LO,
        DSP_DCTM_GDT_DMSR_FILTER,
        DSP_DCTM_GDT_DMSR_RANGE,
        DSP_DCTM_GDT_DMSR_POINTS,
        DSP_DCTM_GDT_DMSR_CAPTURE_MODE,
        DSP_DCTM_GDT_DMSR_SAMPLES,
        DSP_DCTM_GDT_DMSR_DELAY,
        DSP_DCTM_GDT_DMSR_TRIGGER,
        DSP_DCTM_GDT_DMSR_TRIGGER_SYNC,
        DSP_DCTM_GDT_DMSR_MODE,
        DSP_DCTM_GDT_DMSR_CONN,
        DSP_DCTM_GDT_DMSR_CAPTURE_MH,
        DSP_DCTM_GDT_DMSR_CAPTURE_MH_ML,
        DSP_DCTM_GDT_DMSR_CAPTURE_ML,
        DSP_DCTM_GDT_DSRC_WAVE_NAME,
        DSP_DCTM_GDT_DSRC_OUTPUT,
        DSP_DCTM_GDT_DSRC_RANGE,
        DSP_DCTM_GDT_DSRC_OFFSET_MODE,
        DSP_DCTM_GDT_DSRC_OFFSET,
        DSP_DCTM_GDT_DSRC_START,
        DSP_DCTM_GDT_DSRC_STOP,
        DSP_DCTM_GDT_DSRC_STEPS,
        DSP_DCTM_GDT_DSRC_STEP,
        DSP_DCTM_GDT_DSRC_TRIGGER,
        DSP_DCTM_GDT_DSRC_TRIGGER_SYNC,
        DSP_DCTM_GDT_DSRC_DIFF_MODE,
        DSP_DCTM_GDT_DSRC_CONN,
    
        // DCTM Relays
        DSP_DCTM_GDT_PR_RELAY_BMH_DMHD,
        DSP_DCTM_GDT_PR_RELAY_BML_DMLD,
        DSP_DCTM_GDT_PR_RELAY_DSHS_BHS,
        DSP_DCTM_GDT_PR_RELAY_DSHF_BHF,
        DSP_DCTM_GDT_PR_RELAY_DSLF_BLF,
        DSP_DCTM_GDT_PR_RELAY_DSLS_BLS,
        DSP_DCTM_GDT_PR_RELAY_DSDZ_BDZ,
        DSP_DCTM_GDT_PR_RELAY_AB_BML,
        DSP_DCTM_GDT_PR_RELAY_AB_BHF,
        DSP_DCTM_GDT_PR_RELAY_AB_BMH,
        DSP_DCTM_GDT_PR_RELAY_AB_BLF,
        DSP_DCTM_GDT_PR_RELAY_DMHD_DMHP,
        DSP_DCTM_GDT_PR_RELAY_DMHP_DMLP,
        DSP_DCTM_GDT_PR_RELAY_DMLD_DMLP ,
        DSP_DCTM_GDT_PR_RELAY_DMLP_DSDZ,
        DSP_DCTM_GDT_PR_RELAY_DSLS_DMLP,
        DSP_DCTM_GDT_PR_RELAY_DSHS_DMHP,
        DSP_DCTM_GDT_PR_RELAY_DSHF_DSHS,
        DSP_DCTM_GDT_PR_RELAY_DSLF_DSLS,
        DSP_DCTM_GDT_PR_RELAY_DSDZ_GND,
        DSP_DCTM_GDT_PR_RELAY_AB1_AB12,
        DSP_DCTM_GDT_PR_RELAY_AB2_AB12,
        DSP_DCTM_GDT_PR_RELAY_AB3_AB34,
        DSP_DCTM_GDT_PR_RELAY_AB4_AB34,
        DSP_DCTM_GDT_PR_RELAY_AB1_AB2,
        DSP_DCTM_GDT_PR_RELAY_AB3_AB4,
        
        // DCTM_AC_SOURCE/MEASURE

        DSP_DCTM_GDT_AMSR_WAVE_NAME,
        DSP_DCTM_GDT_AMSR_FILTER,
        DSP_DCTM_GDT_AMSR_RANGE,
        DSP_DCTM_GDT_AMSR_CLOCK,
        DSP_DCTM_GDT_AMSR_RATE,
        DSP_DCTM_GDT_AMSR_POINTS,
        DSP_DCTM_GDT_AMSR_DELAY,
        DSP_DCTM_GDT_AMSR_TRIGGER,
        DSP_DCTM_GDT_AMSR_TRIGGER_SYNC,
        DSP_DCTM_GDT_AMSR_CONFIG,
        DSP_DCTM_GDT_AMSR_CONN,
        DSP_DCTM_GDT_ASRC_WAVE_NAME,
        DSP_DCTM_GDT_ASRC_RANGE,
        DSP_DCTM_GDT_ASRC_OFFSET,
        DSP_DCTM_GDT_ASRC_FREQUENCY,
        DSP_DCTM_GDT_ASRC_AMPLITUDE,
        DSP_DCTM_GDT_ASRC_PHASE,
        DSP_DCTM_GDT_ASRC_TRIGGER,
        DSP_DCTM_GDT_ASRC_TRIGGER_SYNC,
        DSP_DCTM_GDT_ASRC_CONN,

        DSP_DCTM_GDT_PR_RELAY_AMH_MH,
        DSP_DCTM_GDT_PR_RELAY_AML_ML,
        DSP_DCTM_GDT_PR_RELAY_AHF_HF,
        DSP_DCTM_GDT_PR_RELAY_ALF_LF,
        DSP_DCTM_GDT_PR_RELAY_ADZ_DZ,
        DSP_DCTM_GDT_PR_RELAY_AMH_DUT,
        DSP_DCTM_GDT_PR_RELAY_AML_DUT,
        DSP_DCTM_GDT_PR_RELAY_AHF_DUT,
        DSP_DCTM_GDT_PR_RELAY_ALF_DUT,
        DSP_DCTM_GDT_PR_RELAY_ACM_LF,
        DSP_DCTM_GDT_PR_RELAY_ANH_HF,
        DSP_DCTM_GDT_PR_RELAY_ANL_LF,
        DSP_DCTM_GDT_PR_RELAY_AMH_MX,
        DSP_DCTM_GDT_PR_RELAY_AML_MX,
        DSP_DCTM_GDT_PR_RELAY_AMH_AB,
        DSP_DCTM_GDT_PR_RELAY_AML_AB,
        DSP_DCTM_GDT_PR_RELAY_AHF_AB,
        DSP_DCTM_GDT_PR_RELAY_ALF_AB,
        DSP_DCTM_GDT_PR_RELAY_AMX_GND,
        DSP_DCTM_GDT_PR_RELAY_AMX_DZ,
        DSP_DCTM_GDT_PR_RELAY_AMX_CM,
        DSP_DCTM_GDT_PR_RELAY_ADZ_GND,
        DSP_DCTM_GDT_PR_RELAY_AAB1_DAB1,
        DSP_DCTM_GDT_PR_RELAY_AAB2_DAB2,
        DSP_DCTM_GDT_PR_RELAY_AAB3_DAB3,
        DSP_DCTM_GDT_PR_RELAY_AAB4_DAB4,
        DSP_DCTM_GDT_PR_RELAY_AAB1_AAB2,
        DSP_DCTM_GDT_PR_RELAY_AAB3_AAB4,
        DSP_DCTM_GDT_PR_RELAY_DAB1_AB1,
        DSP_DCTM_GDT_PR_RELAY_DAB2_AB2,
        DSP_DCTM_GDT_PR_RELAY_DAB3_AB3,
        DSP_DCTM_GDT_PR_RELAY_DAB4_AB4,

        // Indicates total number of GDT properties
        DSP_GDT_PR_NUMBER	
    };
    
    /// DSP GDT operation IDs.
    /** For backwards compatability add new enums to the end of the list. */
    enum DSP_GDT_OP
    {
        DSP_GDT_OP_INITIALIZE,
        DSP_GDT_OP_START,
        DSP_GDT_OP_STOP,
        DSP_GDT_OP_GEN_INTERNAL_TRIGGERS,
        DSP_GDT_OP_APPLY_SEQUENCER_FLAGS,
        DSP_GDT_OP_APPLY_STATIC_DC_OUTPUT,
        DSP_GDT_OP_PREPARE,
    
        // Indicates total number of GDT operations
        DSP_GDT_OP_NUMBER
    };
    
    
    /// DSP GDT pannels.
    enum DSP_GDT_PANEL
    {
        /// Main DSP GDT panel
        DSP_GDT_PANEL_MAIN,
    };
          
    
    enum DCTM_GDT_PANEL
    {
        DSP_GDT_PANEL_DCTM_DC,
        DSP_GDT_PANEL_DCTM_AC
    };

    enum DCTM_DC_MS_TRIGGER
        {
            DCTM_DC_MS_TRIGGER_NONE,
            DCTM_DC_MS_TRIGGER_SYNC,
            DCTM_DC_MS_TRIGGER_SELF,
            DCTM_DC_MS_TRIGGER_NUM,
            DCTM_DC_MS_TRIGGER_UNKNOWN
        };
    
    enum DCTM_DC_SRC_TRIGGER
        {
            DCTM_DC_SRC_TRIGGER_NONE,
            DCTM_DC_SRC_TRIGGER_SYNC,
            DCTM_DC_SRC_TRIGGER_SELF,
            DCTM_DC_SRC_TRIGGER_NUM,
            DCTM_DC_SRC_TRIGGER_UNKNOWN
        };
    
    enum DCTM_DC_CONN
        {
            DCTM_DC_CONN_NONE,
            DCTM_DC_CONN_DUT_DIFF,
            DCTM_DC_CONN_DUT_PSEUDO_DIFF,
            DCTM_DC_CONN_DUT_SE_NEG,
            DCTM_DC_CONN_DUT_SE_POS,
            DCTM_DC_CONN_AB_DIFF,
            DCTM_DC_CONN_AB_PSEUDO_DIFF,
            DCTM_DC_CONN_AB_SE,
            DCTM_DC_CONN_AB_SE_SHORT,
            DCTM_DC_CONN_LOOP_DIFF,
            DCTM_DC_CONN_LOOP_PSEUDO_DIFF,
            DCTM_DC_CONN_LOOP_SE_NEG,
            DCTM_DC_CONN_LOOP_SE_POS,
            DCTM_DC_CONN_NUM,
            DCTM_DC_CONN_UNKNOWN
        };

    enum DCTM_AC_CONN
        {
            DCTM_AC_CONN_NONE,
            DCTM_AC_CONN_DUT_DIFF,
            DCTM_AC_CONN_DUT_PSEUDO_DIFF,
            DCTM_AC_CONN_DUT_SE,
            DCTM_AC_CONN_AB_DIFF,
            DCTM_AC_CONN_AB_PSEUDO_DIFF,
            DCTM_AC_CONN_AB_SE,
            DCTM_AC_CONN_AB_SE_SHORT,
            DCTM_AC_CONN_LOOP_DIFF,
            DCTM_AC_CONN_LOOP_PSEUDO_DIFF,
            DCTM_AC_CONN_LOOP_SE,
            DCTM_AC_CONN_NUM,
            DCTM_AC_CONN_UNKNOWN
        };

    enum DCTM_AC_MS_TRIGGER
        {
            DCTM_AC_MS_TRIGGER_NONE,
            DCTM_AC_MS_TRIGGER_CPU,
            DCTM_AC_MS_TRIGGER_SYNC,
            DCTM_AC_MS_TRIGGER_NUM,
            DCTM_AC_MS_TRIGGER_UNKNOWN
        };
    
    enum DCTM_AC_SRC_TRIGGER
        {
            DCTM_AC_SRC_TRIGGER_NONE,
            DCTM_AC_SRC_TRIGGER_CPU,
            DCTM_AC_SRC_TRIGGER_SYNC,
            DCTM_AC_SRC_TRIGGER_NUM,
            DCTM_AC_SRC_TRIGGER_UNKNOWN
        };
    
    // clock source
    enum DCTM_AC_MS_CLOCK
        {
            DCTM_AC_MS_CLOCK_MEASURE,
            DCTM_AC_MS_CLOCK_SOURCE,
            DCTM_AC_MS_CLOCK_NUM,
            DCTM_AC_MS_CLOCK_UNKNOWN
        };

    
}     

