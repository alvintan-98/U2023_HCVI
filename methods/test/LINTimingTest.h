// *************************************************************************************
//  Module      : LINTimingTest.h
//  Description : LIN Timing test include file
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
        @brief Defines @ref LINTimingTestMethod "LINTimingTest" Test Method */
    /** @brief %Test method used to measure common LIN timing tests */
    class LINTimingTest : public LTXC::CoreFamily
    {
     public:
        /** LINTimingTest method Connection enum */
        enum LIN_CONNECTION_CTRL {
            NO_CHANGE,           ///< Test method makes no changes to connection state of the pins for measurements
            AUTOMATIC            ///< Test method makes connection of pins (LIN path and TMU) before the measurements and disconnection of pins after the measurements
        };

        /** LINTimingTest method TimeReference enum */
        enum LIN_TIME_REF_ENUM {
            TXD_AS_TIME_REF,     ///< Use the TXD pins as time reference signal for applicable measurements
            INSTRUMENT_TIME_REF  ///< Use external digital edge as time reference signal (TIME_REF) for applicable measurements
        };

        /** LINTimingTest method LINBusDirection enum */
        enum LIN_BUS_DIRECTION_ENUM {
            INPUT,               ///< LIN bus in the input mode
            OUTPUT               ///< LIN bus in the output mode
        };

        /** LINTimingTest method LINLoads enum */
        enum LIN_BUS_LOADS_ENUM {
            DISABLE,             ///< Disable LIN bus loads (Rload, Cload)
            ENABLE               ///< Enable LIN bus loads (Rload, Cload)
        };

        /** LINTimingTest method WaveformType enum */
        enum LIN_WAVEFORM_TYPE_ENUM {
            REPETITIVE,          ///< Measurement signal is of repetitive waveform type (repetition rate defined by SignalFrequency)
            SINGLE_SHOT          ///< Measurement signal is of non-repetitive (single-shot) waveform type
        };

        /** LINTimingTest method MethodOfTest enum */
        enum LIN_METHOD_OF_TEST_ENUM {
            ASYNCHRONOUS_DYNAMIC,                ///< Performs a dynamic asynchronous measurement. User is responsible for having a pattern running in a CPU loop, with the measurement performed regardless of the present point in the pattern execution.
            SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER  ///< Performs a dynamic synchronous measurement by executing the supplied TestPattern and connecting SyncReferenceName trigger for initiating a synchronous measurement.
        };

        /** LINTimingTest method Rload enum */
        enum LIN_RLOAD_ENUM {
            RLOAD_500,           ///< LIN resistive load of 500 ohm
            RLOAD_1k             ///< LIN resistive load of 1k ohm
        };

        /** LINTimingTest method Cload enum */
        enum LIN_CLOAD_ENUM {
            CLOAD_10nF,          ///< LIN capacitive load of 10nF
            CLOAD_1nF            ///< LIN capacitive load of 1nF
        };

        /**
            LINTimingTest method MeasureType enum <br>
            Refer to @ref lin_transceiver_timing_diagram "LIN transceiver timing diagram" for more details.
         */
        enum LIN_MEAS_ENUM {
            T_TX_PDR,                  ///< Transmit propagation delay rising edge (dominant to recessive)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)
            T_TX_PDF,                  ///< Transmit propagation delay falling edge (recessive to dominant)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)
            T_RX_PDR,                  ///< Receiver propagation delay rising edge (dominant to recessive)<br>From the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by FromLevel) to the rising edge RXD signal (defined by ToLevel in absolute voltage level)
            T_RX_PDF,                  ///< Receiver propagation delay falling edge (recessive to dominant)<br>From the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by FromLevel) to the falling edge RXD signal (defined by ToLevel in absolute voltage level)
            DUTY_CYCLE,                ///< Duty cycle D1, D2, D3 and D4 as defined in the LIN specification 2.x.<br>Measured using T_BUS_REC.
            T_BUS_DOM,                 ///< Time duration for the dominant state of the LIN bus signal<br>From the falling edge dominant state level (V_th_dom, defined by FromLevel) to the rising edge recessive state level (V_th_rec, defined by ToLevel in absolute voltage level)
            T_BUS_REC,                 ///< Time duration for the recessive state of the LIN bus signal<br>From the rising edge recessive state level (V_th_rec, defined by FromLevel) to the falling edge dominant state level (V_th_dom, defined by ToLevel in absolute voltage level)
            T_BUS_RISE,                ///< Rise time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the rising edge of the LIN bus signal (in absolute voltage or percentage of V_BUS_SWING level)
            T_BUS_FALL,                ///< Fall time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the falling edge of the LIN bus signal (in absolute voltage or percentage of V_BUS_SWING level)
            SLEW_RATE_RISE,            ///< Slew rate of the LIN bus rising signal<br>Measured by taking the (ToLevel-FromLevel)/T_BUS_RISE in V/us unit (in absolute voltage or percentage of V_BUS_SWING level)
            SLEW_RATE_FALL,            ///< Slew rate of the LIN bus falling signal<br>Measured by taking the (FromLevel-ToLevel)/T_BUS_FALL in V/us unit (in absolute voltage or percentage of V_BUS_SWING level)
            T_TRANS_PDR,               ///< Transmit propagation delay rising edge (dominant to recessive as defined by LIN specification 1.x)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal from V_BUS_DOM level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 0%, if empty).
            T_TRANS_PDF,               ///< Transmit propagation delay falling edge (recessive to dominant as defined by LIN specification 1.x)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal from V_BUS_REC level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 100%, if empty).
            T_SLOPE_RISE,              ///< Rise time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the rising edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.
            T_SLOPE_FALL,              ///< Fall time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the falling edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.
            V_BUS_DOM,                 ///< Dominant voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.
            V_BUS_REC,                 ///< Recessive voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.
            V_BUS_SWING,               ///< Voltage swing of the measured LIN bus signal (V_BUS_REC - V_BUS_DOM)<br>Empty FromLevel and ToLevel required.
        };

        LINTimingTest();
        virtual ~LINTimingTest() { }

        // method entry points
        /** @defgroup LINTimingTestMethod LINTimingTest Test Method
            @{
            @ingroup Methods
        */
        /**
           @}
        */

        /** @addtogroup LINTimingTestMethod
        @{
        @ingroup Methods

        The LINTimingTest method is used to measure one or more standard LIN timing parameters in user
        defined order. Each row can specify type of LIN timing measurement to perform along with the
        compare voltage values to use for those measurements. User can enable/disable LIN timing
        measurements on per-row basis for ease of debug and customization.

        @anchor lin_transceiver_timing_diagram
        The following timing diagram identifies the typical LIN bus measurement supported for the transmitter, receiver, and duty-cycle timing:<br>
        @image html lin_transceiver_transmit_timing.gif "LIN bus driver timing diagram"
        @image html lin_transceiver_receiver_timing.gif "LIN bus receiver timing diagram"
        @image html lin_transceiver_duty_cycle_bus_timing.gif "LIN bus driver duty-cycle timing diagram (LIN specification 2.x)"
        @image html lin_bus_driver_slope_timing.gif "LIN bus driver slope timing diagram (LIN specification 1.x)"
        @image html lin_bus_driver_slope_timing_example.gif "LIN bus driver slope timing (example)"

        The following table describes the various #LIN_MEAS_ENUM measurements supported by the test method along with supported FromLevel and ToLevel types (Voltage(V), Percentage(%), Empty):<br>
        <table border=1><tr><td><b>MeasureType</b></td><td><b>Description</b></td><td><b>FromLevel</b></td><td><b>ToLevel</b></td></tr>
        <tr><td>T_TX_PDR</td><td>Transmit propagation delay rising edge (dominant to recessive)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)</td><td>V</td><td>V, \%</td></tr><br>
        <tr><td>T_TX_PDF</td><td>Transmit propagation delay falling edge (recessive to dominant)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by ToLevel in absolute voltage or percentage of V_BUS_SWING level)</td><td>V</td><td>V, \%</td></tr><br>
        <tr><td>T_RX_PDR</td><td>Receiver propagation delay rising edge (dominant to recessive)<br>From the rising edge LIN bus signal crossing the recessive state level (V_th_rec, defined by FromLevel) to the rising edge RXD signal (defined by ToLevel in absolute voltage level)</td><td>V</td><td>V</td></tr><br>
        <tr><td>T_RX_PDF</td><td>Receiver propagation delay falling edge (recessive to dominant)<br>From the falling edge LIN bus signal crossing the dominant state level (V_th_dom, defined by FromLevel) to the falling edge RXD signal (defined by ToLevel in absolute voltage level)</td><td>V</td><td>V</td></tr><br>
        <tr><td>DUTY_CYCLE</td><td>Duty cycle D1, D2, D3 and D4 as defined in the LIN specification 2.x.<br>Measured using T_BUS_REC.</td><td>V</td><td>V</td></tr><br>
        <tr><td>T_BUS_DOM</td><td>Time duration for the dominant state of the LIN bus signal<br>From the falling edge dominant state level (V_th_dom, defined by FromLevel) to the rising edge recessive state level (V_th_rec, defined by ToLevel in absolute voltage level)</td><td>V</td><td>V</td></tr><br>
        <tr><td>T_BUS_REC</td><td>Time duration for the recessive state of the LIN bus signal<br>From the rising edge recessive state level (V_th_rec, defined by FromLevel) to the falling edge dominant state level (V_th_dom, defined by ToLevel in absolute voltage level)</td><td>V</td><td>V</td></tr><br>
        <tr><td>T_BUS_RISE</td><td>Rise time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the rising edge of the LIN bus signal (FromLevel and ToLevel in either absolute voltage or percentage of V_BUS_SWING level)</td><td>V, \%</td><td>V, \%</td></tr><br>
        <tr><td>T_BUS_FALL</td><td>Fall time of the LIN bus signal<br>Measured for the given FromLevel and ToLevel on the falling edge of the LIN bus signal (FromLevel and ToLevel in either absolute voltage or percentage of V_BUS_SWING level)</td><td>V, \%</td><td>V, \%</td></tr><br>
        <tr><td>SLEW_RATE_RISE</td><td>Slew rate of the LIN bus rising signal<br>Measured by taking the (ToLevel-FromLevel)/T_BUS_RISE in V/us unit (FromLevel and ToLevel in either absolute voltage or percentage of V_BUS_SWING level)</td><td>V, \%</td><td>V, \%</td></tr><br>
        <tr><td>SLEW_RATE_FALL</td><td>Slew rate of the LIN bus falling signal<br>Measured by taking the (FromLevel-ToLevel)/T_BUS_FALL in V/us unit (FromLevel and ToLevel in either absolute voltage or percentage of V_BUS_SWING level)</td><td>V, \%</td><td>V, \%</td></tr><br>
        <tr><td>T_TRANS_PDR</td><td>Transmit propagation delay rising edge (dominant to recessive as defined by LIN specification 1.x)<br>From the rising edge TXD signal (defined by FromLevel) to the rising edge LIN bus signal from V_BUS_DOM level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 0%, if empty).</td><td>V</td><td>Empty(=0\%) or \%</td></tr><br>
        <tr><td>T_TRANS_PDF</td><td>Transmit propagation delay falling edge (recessive to dominant as defined by LIN specification 1.x)<br>From the falling edge TXD signal (defined by FromLevel) to the falling edge LIN bus signal from V_BUS_REC level by extrapolation of 40% to 60% of the LIN bus signal. Optional ToLevel percentage allows user to define the point on the extrapolation line to use for measurement (defaults to 100%, if empty).</td><td>V</td><td>Empty(=100\%) or \%</td></tr><br>
        <tr><td>T_SLOPE_RISE</td><td>Rise time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the rising edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.</td><td>Empty(=40\%) or \%</td><td>Empty(=60\%) or \%</td></tr><br>
        <tr><td>T_SLOPE_FALL</td><td>Fall time of the LIN bus signal (as defined by LIN specification 1.x)<br>By default (with empty FromLevel and ToLevel) measured by extrapolation of 40% to 60% of the falling edge of the LIN bus signal across V_BUS_SWING. Optional FromLevel and ToLevel percentage allows user to define the points to use for the extrapolation.</td><td>Empty(=60\%) or \%</td><td>Empty(=40\%) or \%</td></tr><br>
        <tr><td>V_BUS_DOM</td><td>Dominant voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.</td><td>Empty</td><td>Empty</td></tr><br>
        <tr><td>V_BUS_REC</td><td>Recessive voltage level of the measured LIN bus signal<br>Empty FromLevel and ToLevel required.</td><td>Empty</td><td>Empty</td></tr><br>
        <tr><td>V_BUS_SWING</td><td>Voltage swing of the measured LIN bus signal (V_BUS_REC - V_BUS_DOM)<br>Empty FromLevel and ToLevel required.</td><td>Empty</td><td>Empty</td></tr><br></table><br>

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
        The results of individual row measurements of the LINTimingTest are datalogged.
        User can optionally disable the datalog and still get the pass/fail result by setting DisableDatalog control.

        @par Characterization Support
        LINTimingTest supports run-time characterization of the measurement for all measurement types.

        */

        /**
        For LINTimingTest, the primary task is to iterate through the rows of entered LIN timing measurements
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
           In LINTimingTest the Initialize is used to initialize the local variables based on the test method parameters.
        */
        BoolM Initialize();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup LINTimingTestMethod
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
           Connection - Required #LIN_CONNECTION_CTRL expression identifying the control of connection and/or disconnection of test pins (TXD, LIN, RXD).<br>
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
               @cell{ Test method makes connection of pins (LIN path and TMU) before the measurements and disconnection of pins after the measurements }
             @endrow
           @endtable

           The default value for this parameter is #AUTOMATIC.
        */
        EnumS<LIN_CONNECTION_CTRL>       Connection;


        // Parameter Group: SetupPins
        /**
           A required pin expression that contains the list of pins connected to the TXD pins of the DUT for making the LIN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            TXD;

        /**
           A required pin expression that contains the list of pins connected to the LIN bus pins of the DUT for making the LIN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            LIN;

        /**
           A required pin expression that contains the list of pins connected to the RXD pins of the DUT for making the LIN timing test in this block.
           Only allowed pin types are TMU_PINS and DIGITAL_PINS. The pins must all be of the same PinType.
        */
        PinML                            RXD;

        /**
           TimeReference - #LIN_TIME_REF_ENUM expression selects time reference pin to use for the measurement.<br>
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
        EnumS<LIN_TIME_REF_ENUM>         TimeReference;

        /**
           LINBusDirection - #LIN_BUS_DIRECTION_ENUM expression defines the LIN bus direction for timing measurements.<br>
           Available LIN bus direction selections are:

           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #INPUT }
               @cell{ LIN bus in the input mode }
             @endrow
             @startrow
               @cell{ #OUTPUT }
               @cell{ LIN bus in the output mode }
            @endrow
          @endtable

          The default value for this parameter is #OUTPUT.
        */
        EnumS<LIN_BUS_DIRECTION_ENUM>    LINBusDirection;

        /**
           LINLoads - #LIN_BUS_LOADS_ENUM expression defines the enabling/disabling of LIN bus Rload, Cload for timing measurements.<br>
           Available LIN bus load selections are:

           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #DISABLE }
               @cell{ Disable LIN bus loads (Rload, Cload) }
             @endrow
             @startrow
               @cell{ #ENABLE }
               @cell{ Enable LIN bus loads (Rload, Cload) }
            @endrow
          @endtable

          The default value for this parameter is #DISABLE.
        */
        EnumS<LIN_BUS_LOADS_ENUM>        LINLoads;


        // Parameter Group: Measurement\nSetup
        /**
           MethodOfTest - #LIN_METHOD_OF_TEST_ENUM expression selects test methodology.<br>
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
        EnumS<LIN_METHOD_OF_TEST_ENUM>   MethodOfTest;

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
           SyncRef (must be named in the active SyncTable) will be used to provide a measurement trigger using method call TMU.SetTrigger(TestPins, TMU_TRIGGER_ON_SYNCREF, SyncReferenceName);<br>
           Valid only with MethodOfTest set to SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER.
        */
        StringS                          SyncReferenceName;

        /**
           WaveformType - #LIN_WAVEFORM_TYPE_ENUM expression identifying the waveform type received for the timing measurements.<br>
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
        EnumS<LIN_WAVEFORM_TYPE_ENUM>    WaveformType;

        /**
           A floating point expression of type Hz that defines the repeating waveform frequency for an undersampling measurement.<br>
           Valid only when WaveformType set to #REPETITIVE.<br>
           The default value for this parameter is 10KHz.
        */
        FloatS                           SignalFrequency;

        /**
           A floating point expression of type second that defines the duration of the waveform to capture for performing the timing measurements.<br>
           Valid only with WaveformType set to #SINGLE_SHOT.<br>
           The default value for this parameter is 100us.
        */
        FloatS                           CaptureDuration;

        /**
           A required floating point expression of type second that defines the minimum waveform capture sample rate resolution to use for performing the timing measurements.<br>
           The default value for this parameter is 100ns.
        */
        FloatS                           Resolution;

        /**
           Rload - #LIN_RLOAD_ENUM expression identifying the resistive load selection for the timing measurements.<br>
           Valid only with LINLoads set to #ENABLE.<br>
           Available resistive load selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #RLOAD_500 }
               @cell{ LIN resistive load of 500 ohm }
             @endrow
             @startrow
               @cell{ #RLOAD_1k }
               @cell{ LIN resistive load of 1k ohm }
             @endrow
           @endtable

           The default value for this parameter is #RLOAD_1k.
        */
        EnumS<LIN_RLOAD_ENUM>            Rload;

        /**
           Cload - #LIN_CLOAD_ENUM expression identifying the capacitive load selection for the timing measurements.<br>
           Valid only with LINLoads set to #ENABLE.<br>
           Available capacitive load selections are:
        
           @starttable
             @startrow
               @header{ Value }
               @header{ Description }
             @endrow
             @startrow
               @cell{ #CLOAD_10nF }
               @cell{ LIN capacitive load of 10nF }
             @endrow
             @startrow
               @cell{ #CLOAD_1nF }
               @cell{ LIN capacitive load of 1nF }
             @endrow
           @endtable

           The default value for this parameter is #CLOAD_1nF.
        */
        EnumS<LIN_CLOAD_ENUM>            Cload;

        /**
           A floating point expression of type Volts that defines the LIN supply voltage.<br>
           Valid only when LINBusDirection set to #OUTPUT and LINLoads set to #ENABLE.<br>
        */
        FloatS                           LIN_Vsup;

        /**
           A floating point expression of type Volts that defines the LIN bus drive high voltage.<br>
           Valid only when LINBusDirection set to #INPUT.<br>
           The default value for this parameter is 13V.
        */
        FloatS                           LIN_Vih;

        /**
           A floating point expression of type Volts that defines the LIN bus drive low voltage.<br>
           Valid only when LINBusDirection set to #INPUT.<br>
           The default value for this parameter is 0V.
        */
        FloatS                           LIN_Vil;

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
           A required #LIN_MEAS_ENUM expression identifying the LIN timing measurement to perform per row.<br>
           Uses the FromLevel and ToLevel values for making the identified measurement.<br>
           Refer to @ref lin_transceiver_timing_diagram "LIN transceiver timing diagram" for more details.
        */
        ArrayOfEnumS< LIN_MEAS_ENUM >    MeasureType;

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
           Output array of TM_RESULT type returned by PinMeasurementLimit tests.<br>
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
        static FloatM1D extrapolate(const FloatM1D y, const FloatM1D x1, const FloatM1D y1, const FloatM1D x2, const FloatM1D y2);
        static void ReadWaveformMinAndMax(const PinML& pins, FloatM1D& minVal, FloatM1D& maxVal);

        static LINTimingTest *ParamPtr;
        void SetParamPtr() { ParamPtr = this; }

        TMResultM DoExecute(ArrayOfFloatM1D& measurement, bool run_time_characterization = false);

        PinML usedPins;
        PinML userPins;
        PinML linPins;
        std::vector<PinML> measurePins;

        bool usingTxd;
        bool usingRxd;
        bool usingLin;
        bool usingVswing;
        bool usingTref;

        int numSamples;
        int numPins;
        int numRows;

        FloatM1D txd2linDelay;
        FloatM1D lin2rxdDelay;

        enum LevelType
        {
            UNDEFINED, VOLTAGE, PERCENTAGE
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

            void finalize();
            bool canMerge(const PinLevel& other) const;
            void merge(const PinLevel& other);
        };

        struct LevelSetup
        {
            LevelSetup();
            PinLevel txd;
            PinLevel rxd;
            PinLevel lin;
            std::vector<int> rows;

            void finalize();
            bool canMerge(const LevelSetup& other) const;
            void merge(const LevelSetup& other);
        };

        struct LevelSetupMgr
        {
            std::vector<LevelSetup> levelSetups;
            void finalize();
            void merge(const LevelSetup& rowLevelSetup);
        };
        LevelSetupMgr levelSetupMgr;

        /** @endcond */
    };

}  // namespace AUTO
