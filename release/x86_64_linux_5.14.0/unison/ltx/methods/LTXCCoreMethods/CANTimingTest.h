// *************************************************************************************
//  Module      : CANTimingTest.h
//  Description : CAN Timing test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2018.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include <vector>
#include "CoreFamily.h"

namespace AUTO
{
    /** @file
        @brief Defines @ref CANTimingTestMethod "CANTimingTest" Test Method */
    /** @brief %Test method used to measure common CAN timing tests */
    class CANTimingTest : public LTXC::CoreFamily
    {
     public:
        /** CANTimingTest method Connection enum */
        enum CONNECTION_CTRL {
            NO_CHANGE,           ///< Test method makes no changes to connection state of the pins for measurements
            AUTOMATIC            ///< Test method makes connection of pins before the measurements and disconnection of pins after the measurements
        };

        /** CANTimingTest method TimeReference enum */
        enum TIME_REF_ENUM {
            TXD_AS_TIME_REF,     ///< Use the TXD pins as time reference signal for applicable measurements
            INSTRUMENT_TIME_REF  ///< Use external digital edge as time reference signal (TIME_REF) for applicable measurements
        };

        /** CANTimingTest method CANBusDirection enum */
        enum CAN_BUS_DIRECTION_ENUM {
            INPUT,               ///< CAN bus in INPUT mode
            OUTPUT               ///< CAN bus in OUTPUT mode
        };

        /** CANTimingTest method WaveformType enum */
        enum WAVEFORM_TYPE_ENUM {
            REPETITIVE,          ///< Repetitive waveform 
            SINGLE_SHOT          ///< Non-repetitive (singls-shot) waveform
        };

        /** CANTimingTest method MethodOfTest enum */
        enum METHOD_OF_TEST_ENUM {
            ASYNCHRONOUS_DYNAMIC,                ///< Performs a dynamic asynchronous measurement. User is responsible for having a pattern running in a CPU loop, with the measurement performed regardless of the present point in the pattern execution.
            SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER  ///< Performs a dynamic synchronous measurement by executing the supplied TestPattern and connecting SyncReferenceName trigger for initiating a synchronous measurement.
        };

        /** CANTimingTest method Rload enum */
        enum RLOAD_ENUM {
            RLOAD_NONE,          ///< No resistive load selected between CANH and CANL bus pins
            RLOAD_45,            ///< Resistive load of 45ohm between CANH and CANL bus pins
            RLOAD_60,            ///< Resistive load of 60ohm between CANH and CANL bus pins
        };

        /** CANTimingTest method Cload enum */
        enum CLOAD_ENUM {
            CLOAD_NONE,          ///< No capacitive load selected between CANH and CANL bus pins
            CLOAD_100pF          ///< Capacitive load of 100pF between CANH and CANL bus pins
        };

        /**
            CANTimingTest method MeasureType enum <br>
            Refer to @ref can_transceiver_timing_diagram "CAN transceiver timing diagram" for more details.
        */
        enum MEAS_ENUM {
            TD_TXD_BUSDOM,        ///< Delay time from TXD to bus dominant<br>td(TXD-busdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CAN bus signal crossing the dominant state level (defined by ToLevel)
            TD_TXD_BUSREC,        ///< Delay time from TXD to bus recessive<br>td(TXD-busrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CAN bus signal crossing the recessive state level (defined by ToLevel)
            TD_BUSDOM_RXD,        ///< Delay time from bus dominant to RXD<br>td(busdom-RXD)<br>From the rising edge CAN bus signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)
            TD_BUSREC_RXD,        ///< Delay time from bus recessive to RXD<br>td(busrec-RXD)<br>From the falling edge CAN bus signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)
            TD_TXDL_RXDL,         ///< Delay time from TXD low to RXD low (for recessive to dominant propagation delay)<br>td(TXDL-RXDL)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)
            TD_TXDH_RXDH,         ///< Delay time from TXD high to RXD high (for dominant to recessive propagation delay)<br>td(TXDH-RXDH)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)
            BUS_RISE_TIME,        ///< Rise time of the CAN differential bus signal<br>tR(bus)<br>For the given FromLevel and ToLevel on the rising edge of the CAN differential bus signal
            BUS_FALL_TIME,        ///< Fall time of the CAN differential bus signal<br>tF(bus)<br>For the given FromLevel and ToLevel on the falling edge of the CAN differential bus signal
            TD_TXD_CANHDOM,       ///< Delay time from TXD to single-ended CANH dominant<br>td(TXD-CANHdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CANH single-ended signal crossing the dominant state level (defined by ToLevel)
            TD_TXD_CANHREC,       ///< Delay time from TXD to single-ended CANH recessive<br>td(TXD-CANHrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CANH bus signal crossing the recessive state level (defined by ToLevel)
            TD_CANHDOM_RXD,       ///< Delay time from single-ended CANH dominant to RXD<br>td(CANHdom-RXD)<br>From the rising edge CANH single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)
            TD_CANHREC_RXD,       ///< Delay time from single-ended CANH recessive to RXD<br>td(CANHrec-RXD)<br>From the falling edge CANH single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)
            CANH_RISE_TIME,       ///< Rise time of the single-ended CANH signal<br>tR(CANH)<br>For the given FromLevel and ToLevel on the rising edge of the CANH single-ended signal
            CANH_FALL_TIME,       ///< Fall time of the single-ended CANH signal<br>tF(CANH)<br>For the given FromLevel and ToLevel on the falling edge of the CANH single-ended signal
            TD_TXD_CANLDOM,       ///< Delay time from TXD to single-ended CANL dominant<br>td(TXD-CANLdom)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge CANL single-ended signal crossing the dominant state level (defined by ToLevel)
            TD_TXD_CANLREC,       ///< Delay time from TXD to single-ended CANL recessive<br>td(TXD-CANLrec)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge CANL bus signal crossing the recessive state level (defined by ToLevel)
            TD_CANLDOM_RXD,       ///< Delay time from single-ended CANL dominant to RXD<br>td(CANLdom-RXD)<br>From the falling edge CANL single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)
            TD_CANLREC_RXD,       ///< Delay time from single-ended CANL recessive to RXD<br>td(CANLrec-RXD)<br>From the rising edge CANL single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)
            CANL_RISE_TIME,       ///< Rise time of the single-ended CANL signal<br>tR(CANL)<br>For the given FromLevel and ToLevel on the rising edge of the CANL single-ended signal
            CANL_FALL_TIME        ///< Fall time of the single-ended CANL signal<br>tF(CANL)<br>For the given FromLevel and ToLevel on the falling edge of the CANL single-ended signal
        };

        CANTimingTest();
        virtual ~CANTimingTest() { }

        // method entry points
        /** @defgroup CANTimingTestMethod CANTimingTest Test Method
            @{
            @ingroup Methods
        */
        /**
           @}
        */

        /** @addtogroup CANTimingTestMethod
        @{
        @ingroup Methods

        The CANTimingTest method is used to measure one or more standard CAN timing parameters in user
        defined order. Each row can specify type of CAN timing measurement to perform along with the
        compare voltage values to use for those measurements. User can enable/disable CAN timing
        measurements on per-row basis for ease of debug and customization.

        @anchor can_transceiver_timing_diagram
        @image html can_transceiver_timing_diagram.gif "CAN transceiver timing diagram"

        The following table describes the various #MEAS_ENUM measurements supported by the test method:<br>
        <table border=1><tr><td><b>MeasureType</b></td><td><b>Description</b></td></tr>
        <tr><td>TD_TXD_BUSDOM</td><td>Delay time from TXD to bus dominant<br>td(TXD-busdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CAN bus signal crossing the dominant state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_TXD_BUSREC</td><td>Delay time from TXD to bus recessive<br>td(TXD-busrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CAN bus signal crossing the recessive state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_BUSDOM_RXD</td><td>Delay time from bus dominant to RXD<br>td(busdom-RXD)<br>From the rising edge CAN bus signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>TD_BUSREC_RXD</td><td>Delay time from bus recessive to RXD<br>td(busrec-RXD)<br>From the falling edge CAN bus signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>TD_TXDL_RXDL</td><td>Delay time from TXD low to RXD low (for recessive to dominant propagation delay)<br>td(TXDL-RXDL)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>TD_TXDH_RXDH</td><td>Delay time from TXD high to RXD high (for dominant to recessive propagation delay)<br>td(TXDH-RXDH)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>BUS_RISE_TIME</td><td>Rise time of the CAN differential bus signal<br>tR(bus)<br>For the given FromLevel and ToLevel on the rising edge of the CAN differential bus signal</td></tr><br>
        <tr><td>BUS_FALL_TIME</td><td>Fall time of the CAN differential bus signal<br>tF(bus)<br>For the given FromLevel and ToLevel on the falling edge of the CAN differential bus signal</td></tr><br>
        <tr><td>TD_TXD_CANHDOM</td><td>Delay time from TXD to single-ended CANH dominant<br>td(TXD-CANHdom)<br>From the falling edge TXD signal (defined by FromLevel) to the rising edge CANH single-ended signal crossing the dominant state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_TXD_CANHREC</td><td>Delay time from TXD to single-ended CANH recessive<br>td(TXD-CANHrec)<br>From the rising edge TXD signal (defined by FromLevel) to the falling edge CANH bus signal crossing the recessive state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_CANHDOM_RXD</td><td>Delay time from single-ended CANH dominant to RXD<br>td(CANHdom-RXD)<br>From the rising edge CANH single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>TD_CANHREC_RXD</td><td>Delay time from single-ended CANH recessive to RXD<br>td(CANHrec-RXD)<br>From the falling edge CANH single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>CANH_RISE_TIME</td><td>Rise time of the single-ended CANH signal<br>tR(CANH)<br>For the given FromLevel and ToLevel on the rising edge of the CANH single-ended signal</td></tr><br>
        <tr><td>CANH_FALL_TIME</td><td>Fall time of the single-ended CANH signal<br>tF(CANH)<br>For the given FromLevel and ToLevel on the falling edge of the CANH single-ended signal</td></tr><br>
        <tr><td>TD_TXD_CANLDOM</td><td>Delay time from TXD to single-ended CANL dominant<br>td(TXD-CANLdom)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge CANL single-ended signal crossing the dominant state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_TXD_CANLREC</td><td>Delay time from TXD to single-ended CANL recessive<br>td(TXD-CANLrec)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge CANL bus signal crossing the recessive state level (defined by ToLevel)</td></tr><br>
        <tr><td>TD_CANLDOM_RXD</td><td>Delay time from single-ended CANL dominant to RXD<br>td(CANLdom-RXD)<br>From the falling edge CANL single-ended signal crossing the dominant state level (defined by FromLevel) to the falling edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>TD_CANLREC_RXD</td><td>Delay time from single-ended CANL recessive to RXD<br>td(CANLrec-RXD)<br>From the rising edge CANL single-ended signal crossing the recessive state level (defined by FromLevel) to the rising edge RXD signal (defined by ToLevel)</td></tr><br>
        <tr><td>CANL_RISE_TIME</td><td>Rise time of the single-ended CANL signal<br>tR(CANL)<br>For the given FromLevel and ToLevel on the rising edge of the CANL single-ended signal</td></tr><br>
        <tr><td>CANL_FALL_TIME</td><td>Fall time of the single-ended CANL signal<br>tF(CANL)<br>For the given FromLevel and ToLevel on the falling edge of the CANL single-ended signal</td></tr></table><br>

        This method is valid for pins designated as #PINTYPE_DIGITAL_PIN and #PINTYPE_TMU_PIN
        in the Adapterboard PinType. However, the PinTypes cannot be a mix of types in a single call.

        The test method is currently restricted to operate only on AT1x resource pins.

        @par Return Values
        The test result of the Execute method is returned in the block Result field.
        The test result of individual row execution is returned in the RowResult field.
        The individual row measurements for the tested pins are returned in PinMeasurement field.

        @par Exceptions
        CallAfterSetup and CallAtEnd are the available exception points

        @par Datalogging
        The results of individual row measurements of the CANTimingTest are datalogged.
        User can optionally disable the datalog and still get the pass/fail result by setting DisableDatalog control.

        @par Characterization Support
        CANTimingTest supports run-time characterization of the measurement for all measurement types.

        */

        /**
        For CANTimingTest, the primary task is to iterate through the rows of entered CAN timing measurements
        and perform the measurement test based on row parameters.
        For ease of debug and customization, each row measurement has their own independent row enable/disable control.

        If a row has PinMeasurementLimit test defined, it is used to validate the PinMeasurement using it.
        The RowResult per row is updated with PinMeasurementLimit test result.
        If PinMeasurementLimit is not defined, it results in NO_TEST as RowResult.
        The overall test method result will be accumulation of all the row RowResult (see DLOG::AccumulateResults()).

        The output pin measurement results per row are made available as PinMeasurement parameter.
        @note Use View -\> "Tag Names" in TestTool to display the "Tag Name" column to have access to PinMeasurement
        as a named expression (as \<TestGroupName\>.\<BlockName\>.PinMeasurement.\<TagName\>) for
        post-processing and data analysis outside of the test block.

        The pin measurement will return UTL_FAIL_VALUE, if it fails to perform the specified measurement.
        User can define a different invalid measurement value to return using TMU.SetInvalidMeasureValue() API.
        
        A breakpoint named AfterSetup is available after execution of Setup object, before actual row measurements and tests are performed.
        A breakpoint named AfterTest is available after execution of all row measurements in given row order.
        A breakpoint named OnFail is available if test result for any active site results in TM_FAIL state.
        
        @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();

        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();

        /**
           In CANTimingTest the Initialize is used to initialize the local variables based on the test method parameters.
        */
        BoolM Initialize();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup CANTimingTestMethod
        @{
        @ingroup Methods
        */

        // Parameter Group: Display
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;

        /**
           Boolean expression that enables display of measurement results if set to TRUE.<br>
           The default value for this parameter is FALSE.
        */
        BoolS                            ShowMeasurementResult;


        // Parameter Group: Execution
        /** @copydetails MethodDisableDatalog */
        BoolS                            DisableDatalog;

        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;

        /**
           Connection - Required #CONNECTION_CTRL expression identifying the control of connection and/or disconnection of test pins (TXD, CANH, CANL, RXD).<br>
           Available connection control selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #NO_CHANGE }
               @cell{ Test method makes no changes to connection state of the pins for measurements }
             @endrow
             @startrow
               @cell{ #AUTOMATIC }
               @cell{ Test method makes connection of pins before the measurements and disconneciton of pins after the measurements }
             @endrow
           @endtable

           The default value for this parameter is #AUTOMATIC.
        */
        EnumS<CONNECTION_CTRL>           Connection;


        // Parameter Group: SetupPins
        /**
           A required pin expression that contains the list of pins connected to the TXD pins of the DUT for making the CAN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            TXD;

        /**
           A required pin expression that contains the list of pins connected to the CANH bus pins of the DUT for making the CAN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            CANH;

        /**
           A required pin expression that contains the list of pins connected to the CANL bus pins of the DUT for making the CAN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            CANL;

        /**
           A required pin expression that contains the list of pins connected to the RXD pins of the DUT for making the CAN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            RXD;

        /**
           TimeReference - #TIME_REF_ENUM expression selects time reference pin to use for the measurement.<br>
           Available time reference selections are:

           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #TXD_AS_TIME_REF }
               @cell{ Use the TXD pins as time reference signal for applicable measurements }
             @endrow
             @startrow
               @cell{ #INSTRUMENT_TIME_REF }
               @cell{ Use external digital edge as time reference signal (TIME_REF) for applicable measurements }
            @endrow
          @endtable

          The default value for this parameter is #TXD_AS_TIME_REF.
        */
        EnumS<TIME_REF_ENUM>             TimeReference;

        /**
           CANBusDirection - #CAN_BUS_DIRECTION_ENUM expression defines the CAN bus direction for timing measurements.<br>
           Available CAN bus direction selections are:

           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #INPUT }
               @cell{ CAN bus in the input mode }
             @endrow
             @startrow
               @cell{ #OUTPUT }
               @cell{ CAN bus in the output mode }
            @endrow
          @endtable

          The default value for this parameter is #OUTPUT.
        */
        EnumS<CAN_BUS_DIRECTION_ENUM>    CANBusDirection;


        // Parameter Group: Measurement\nSetup
        /**
           MethodOfTest - #METHOD_OF_TEST_ENUM expression selects test methodology.<br>
           Available methods of test selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #ASYNCHRONOUS_DYNAMIC }
               @cell{ Performs a dynamic asynchronous measurement. User is responsible for having a pattern running in a CPU loop, with the measurement performed regardless of the present point in the pattern execution. }
             @endrow
             @startrow
               @cell{ #SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER }
               @cell{ Performs a dynamic synchronous measurement by executing the supplied TestPattern and connecting SyncReferenceName trigger for initiating a synchronous measurement. }
             @endrow
           @endtable

           The default value for this parameter is #ASYNCHRONOUS_DYNAMIC.
        */
        EnumS<METHOD_OF_TEST_ENUM>       MethodOfTest;

        /**
           TestPattern - String expression specifying the Pattern or PatternBurst to
           be executed. The Pattern or PatternBurst must exist in the PatternSetup
           object specified in the TestGroup object Entry Objects fields.
           Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.
        */
        StringS                          TestPattern;

        /**
           SyncReferenceName - A String name of the SyncRef to be used 
           to provide a trigger to the measurement instrument, only needed if 
           the measurement needs to be synchronized using trigger.<br>
           With SyncRef defined (must be named in the active SyncTable), it will be used to provide a measurement trigger using method call TMU.SetTrigger(TestPins, TMU_TRIGGER_ON_SYNCREF, SyncReferenceName);<br>
           With SyncRef left empty, it will result in an immediate (non-triggered) measurement using method call TMU.SetTrigger(TestPins, TestPins, TMU_TRIGGER_IMMEDIATE);<br>
           Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.
        */
        StringS                          SyncReferenceName;

        /**
           WaveformType - #WAVEFORM_TYPE_ENUM expression identifying the waveform type received for the timing measurements.<br>
           Available waveform type selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #REPETITIVE }
               @cell{ Measurement signal is of repetitive waveform type (repetition rate defined by SignalFrequency) }
             @endrow
             @startrow
               @cell{ #SINGLE_SHOT }
               @cell{ Measurement signal is of non-repetitive (single-shot) waveform type }
             @endrow
           @endtable

           The default value for this parameter is #REPETITIVE.
        */
        EnumS<WAVEFORM_TYPE_ENUM>        WaveformType;

        /**
           A floating point expression of type Hz that defines the repeating waveform frequency for an undersampling measurement.<br>
           Valid only when WaveformType set to #REPETITIVE.<br>
           The default value for this parameter is 2MHz.
        */
        FloatS                           SignalFrequency;

        /**
           A floating point expression of type second that defines the duration of the waveform to capture for performing the timing measurements.<br>
           Valid only with WaveformType set to #SINGLE_SHOT.<br>
           The default value for this parameter is 500ns.
        */
        FloatS                           CaptureDuration;

        /**
           A required floating point expression of type second that defines the minimum waveform capture sample rate resolution to use for performing the timing measurements.<br>
           The default value for this parameter is 1ns.
        */
        FloatS                           Resolution;

        /**
           Rload - #RLOAD_ENUM expression identifying the resistive load selection for the timing measurements.<br>
           Available resistive load selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #RLOAD_NONE }
               @cell{ No resistive load selected between CANH and CANL bus pins }
             @endrow
             @startrow
               @cell{ #RLOAD_45 }
               @cell{ Resistive load of 45ohm between CANH and CANL bus pins }
             @endrow
             @startrow
               @cell{ #RLOAD_60 }
               @cell{ Resistive load of 60ohm between CANH and CANL bus pins }
             @endrow
           @endtable

           The default value for this parameter is #RLOAD_60.
        */
        EnumS<RLOAD_ENUM>                Rload;

        /**
           Cload - #CLOAD_ENUM expression identifying the capacitive load selection for the timing measurements.<br>
           Available capacitive load selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #CLOAD_NONE }
               @cell{ No capacitive load selected between CANH and CANL bus pins }
             @endrow
             @startrow
               @cell{ #CLOAD_100pF }
               @cell{ Capacitive load of 100pF between CANH and CANL bus pins }
             @endrow
           @endtable

           The default value for this parameter is #CLOAD_NONE.
        */
        EnumS<CLOAD_ENUM>                Cload;

        /**
           Optional user defined FunctionCall object to start the pattern sub-system for initiating the measurement.
           In absence of this function definition (by default), DIGITAL.StartPattern() API will be called to initiate the pattern sub-system.
           User can use this optional callback function to pre-condition the DUT to any specific mode / state it requires, before starting the pattern sub-system.

           If the CallToStartPattern routine has a return type of TMResultM or EnumM<#TM_RESULT>, its return value will be included in the block test result (see CoreFamily::AccumulateResults()).

           If the block test return type is other than TMResultM or EnumM<#TM_RESULT>, it will be ignored.

           If ExecuteSitesSerially is enabled, the FunctionCall will be executed for each site prior to the test.
        */
        FunctionCall CallToStartPattern;

        /**
           Optional user defined FunctionCall object to stop (or park) the pattern sub-system after the measurements are made.
           In absence of this function definition (by default), DIGITAL.AbortPattern() API will be called to stop the pattern sub-system.
           User can use this optional callback function to safely stop the pattern sub-system, so it does not leave the DUT in some unknown state.

           If the CallToStopPattern routine has a return type of TMResultM or EnumM<#TM_RESULT>, its return value will be included in the block test result (see CoreFamily::AccumulateResults()).

           If the block test return type is other than TMResultM or EnumM<#TM_RESULT>, it will be ignored.

           If ExecuteSitesSerially is enabled, the FunctionCall will be executed for each site prior to the test.
        */
        FunctionCall CallToStopPattern;

        // Parameter Group: PostSetup
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;

        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;


        // Parameter Group: Measurement
        /**
           Each measurement executed in the method has its own enable.<br>
           If the enable is TRUE (the default), the measurement is executed.<br>
           If the enable is FALSE, the execution of that row is skipped.<br>
           A disabled row does not contribute to the result of the method.
        */
        ArrayOfBoolS                     RowEnable;

        /**
           A required #MEAS_ENUM expression identifying the CAN timing measurement to perform per row.<br>
           Uses the FromLevel and ToLevel values for making the identified measurement.<br>
           Refer to @ref can_transceiver_timing_diagram "CAN transceiver timing diagram" for more details.
        */
        ArrayOfEnumS< MEAS_ENUM >        MeasureType;

        /**
           A required floating point expression of type Volts that specifies the comparator level value
           to use for the FROM pin measurement based on the MeasureType selected.
        */
        ArrayOfFloatS                    FromLevel;

        /**
           A required floating point expression of type Volts that specifies the comparator level value
           to use for the TO pin measurement based on the MeasureType selected.
        */
        ArrayOfFloatS                    ToLevel;

        /**
           Output array of multisite floating point array containing per pin timing measurement values.

           Use View -> "Tag Names" in TestTool to display the "Tag Name" column to have access to PinMeasurement as a named expression.
        */
        ArrayOfFloatM1D                   PinMeasurement;

        /**
           Array of optional limit structures which defines the test number, limits, datalog text and fail bin
           for the pass/fail result of MeasureType timing measurement.
        */
        ArrayOfObjectS                    PinMeasurementLimit;

        /**
           Output array of TM_RESULT type returned by PinMeasurementLimit tests.
           If PinMeasurementLimit are not defined, it will be set to TM_NOTEST.
        */
        ArrayOfEnumM< TM_RESULT >         RowResult;


        // Parameter Group: Simulation
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;

        /**
           If set to FALSE (the default) then the value of
           SimulatedTestResult is always used for the method result when
           executed in simulation.  If set to TRUE then the actual result
           of the execution of the rows defined in the method is used for
           the method result.  This allows the user to have
           simulation-specific code in the routines used in the rows, and
           allows the program flow to be tested dependent on those results.
         */
        BoolS                            SimulateRowResults;


        // Parameter Group: Characterization
        /** @copydetails MethodCharacterizationEnable */
        BoolS                            CharacterizationEnable;

        /** @copydetails MethodCharacterizationObject */
        Margin                           CharacterizationObject;


        // Parameter Group: Cleanup
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */

    private:

        /** @copydetails MethodCallback() */
        static TMResultM Callback();

        /** @cond OMIT */
        // class variables and internal methods
        BoolS run_time_characterization;

        static CANTimingTest *ParamPtr;
        void SetParamPtr() { ParamPtr = this; }

        PinML usedPins;
        PinML userPins;
        PinML busPins;
        std::vector<PinML> measurePins;

        TMResultM DoExecute(ArrayOfFloatM1D& measurement);

        bool usingTxd;
        bool usingRxd;
        bool usingCanh;
        bool usingCanl;
        bool usingTref;

        int numSamples;
        int numPins;
        int numRows;

        FloatM1D txd2rxdDelay;
        FloatM1D txd2canhDelay;
        FloatM1D txd2canlDelay;
        FloatM1D txd2busDelay;
        FloatM1D canh2rxdDelay;
        FloatM1D canl2rxdDelay;
        FloatM1D bus2rxdDelay;

        enum LevelType
        {
            UNDEFINED,
            SINGLE_ENDED,
            DIFFERENTIAL,
        };

        struct PinCompareLevel
        {
            PinCompareLevel();
            double high;
            double mid;
            double low;

            bool canMerge(const PinCompareLevel& other) const;
            void merge(const PinCompareLevel& other);
        };

        struct PinLevel
        {
            PinLevel();
            LevelType type;
            PinCompareLevel rise;
            PinCompareLevel fall;

            void finalize(double min, double max);
            bool canMerge(const PinLevel& other) const;
            void merge(const PinLevel& other);
        };

        struct LevelSetup
        {
            LevelSetup();
            PinLevel txd;
            PinLevel rxd;
            PinLevel canh;
            PinLevel canl;
            std::vector<int> rows;

            void finalize(double min, double max);
            bool canMerge(const LevelSetup& other) const;
            void merge(const LevelSetup& other);
        };

        struct LevelSetupMgr
        {
            std::vector<LevelSetup> levelSetups;
            void finalize(double min, double max);
            void merge(const LevelSetup& rowLevelSetup);
        };
        LevelSetupMgr levelSetupMgr;

        /** @endcond */
    };

}  // namespace AUTO
