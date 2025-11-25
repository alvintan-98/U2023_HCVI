// *************************************************************************************
//  Module      : SequencedLeakageTest.h
//  Description : Sequenced Leakage test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2018.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

namespace AUTO
{
    /** @file
        @brief Defines @ref SequencedLeakageTestMethod "SequencedLeakageTest" Test Method */
    /** @brief %Test method used to measure leakage current in user defined sequenced order */
    class SequencedLeakageTest : public LTXC::CoreFamily
    {
     public:
        /** SequencedLeakageTest method Connection enum */
        enum CONNECTION_CTRL {
            NO_CHANGE,        ///< Test method makes no changes to connection state of the pins for measurements
            AUTOMATIC         ///< Test method makes connection of pins before the measurements and disconnection of pins after the measurements
        };

        SequencedLeakageTest();
        virtual ~SequencedLeakageTest() { }

        // method entry points
        /** @defgroup SequencedLeakageTestMethod SequencedLeakageTest Test Method
            @{
            @ingroup Methods
        */
        /**
           @}
        */

        /** @addtogroup SequencedLeakageTestMethod
        @{
        @ingroup Methods

        The SequencedLeakageTest method is used to measure device leakage current over one or
        more wavelets in user defined sequence order. Each wavelet can specify a forced voltage,
        duration, number of measurements to take and current limit per wavelet.

        This method is valid for pins designated as #PINTYPE_DIGITAL_PIN and #PINTYPE_VI_PIN
        in the Adapterboard PinType. However, the PinTypes cannot be a mix of types in a single call.

        The test method is currently limited to force voltage, measure current (FVMI) and restricted
        to operate only on AT1x resource pins.

        @par Return Values
        The test result of the Execute method is returned in the block Result field.
        The test result of individual wavelet execution is returned in the RowResult field.
        The individual wavelet average and peak measurements for the tested pins are returned in
        AverageResult and PeakResult field.

        @par Exceptions
        CallAfterSetup and CallAtEnd are the available exception points

        @par Datalogging
        The results of individual wavelets of the SequencedLeakageTest are datalogged.

        @par Characterization Support
        SequencedLeakageTest supports run-time characterization of the measurement
        for all measurement types.

        */

        /**
        For SequencedLeakageTest, the primary task is to iterate through the list
        of entered wavelets and perform the FVMI measurement based on wavelet parameters.
        In order to reduce the number of parameters user has to enter per wavelet, default parameters for NumSamples (called DefaultNumSamples) and CurrentLimit (called DefaultCurrentLimit) has been provided.
        Per wavelet parameters Voltage and Duration are manadatory where as NumSamples and CurrentLimit are optional.
        In absence of per wavelet NumSamples parameter, the DefaultNumSamples parameter value is used.
        In absence of per wavelet CurrentLimit parameter, the DefaultCurrentLimit parameter value is used.
        @note Use of zero value as NumSamples allows user to define the Duration period as charging/discharging/settling time before next wavelet is executed).

        If a wavelet has AverageCurrentLimit test defined, it is used to validate the AverageResult using it.
        If a wavelet has PeakCurrentLimit test defined, it is used to validate the PeakResult using it.
        The RowResult per wavelet is accumulation of AverageCurrentLimit test and PeakCurrentLimit test result.
        If AverageCurrentLimit or PeakCurrentLimit are not defined per wavelet, it results in NO_TEST as RowResult.
        The overall test method result will be accumulation of all the wavelet RowResult (see DLOG::AccumulateResults()).

        The output average measurement results per wavelet is made available as AverageResult parameter.
        The output peak measurement results per wavelet is made available as PeakResult parameter.
        @note Use View -\> "Tag Names" in TestTool to display the "Tag Name" column to have access to AverageResult and
        PeakResult as a named expression (as \<TestGroupName\>.\<BlockName\>.\<AverageResult \| PeakResult\>.\<TagName\>) for
        post-processing and data analysis outside of the test block.

        The average and peak measurement will return UTL_FAIL_VALUE, if one or more samples collected are invalid.
        User can define a different invalid measurement value to return using VI.SetInvalidMeasureValue() API.
        
        A breakpoint named AfterSetup is available after execution of Setup object, before actual wavelet tests are performed.
        A breakpoint named AfterTest is available after execution of all wavelets objects in given sequence order.
        A breakpoint named OnFail is available if any active site results in TM_FAIL state.
        
        @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();

        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();

        /**
           In SequencedLeakageTest the Initialize is used to initialize the local variables based on the test method parameters.
        */
        BoolM Initialize();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup SequencedLeakageTestMethod
        @{
        @ingroup Methods
        */

        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;

        /**
           Boolean expression that enables display of measurement results
           if set to TRUE. The default value for this parameter is FALSE.
        */
        BoolS                            ShowMeasurementResult;

        /** @copydetails MethodDisableDatalog */
        BoolS                            DisableDatalog;

        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;

        /**
           Connection - #CONNECTION_CTRL expression identifying the control of connection and/or disconnection of TestPins.<br>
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
               @cell{ Test method makes connection of pins before the measurement and disconneciton of pins after the measurements }
             @endrow
           @endtable

           The default value for this parameter is #AUTOMATIC.
        */
        EnumS<CONNECTION_CTRL>           Connection;

        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;

        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;

        /**
           An optional floating point expression of type Amps that defines the default current limit to use
           for wavelets whose current limit is not defined. This default value can be overwritten by per
           wavelet CurrentLimit parameter. If omitted, the instrument default current limit will be asserted.
        */
        FloatS                           DefaultCurrentLimit;

        /**
           An optional unsigned integer that specifies the default number of samples to use
           for wavelets whose number of samples is not defined. This default value can be overwritten by per
           wavelet NumSamples parameter. If omitted, the default value of 0 samples will be asserted.
        */
        UnsignedS                        DefaultNumSamples;

        /** @copydetails MethodTestPins */
        PinML                            TestPins;

        /**
           Array of required floating point expressions of type Volt that 
           specifies the forcing function and magnitude for the locally defined wavelet setup.
        */
        ArrayOfFloatS                    Voltage;

        /**
           Array of optional floating point expressions of type Amp that
           specifies the absolute current clamp limit for the locally defined wavelet.
           If omitted, the DefaultCurrentLimit will be asserted.
        */
        ArrayOfFloatS                    CurrentLimit;

        /**
           Array of required floating point expressions of type second that
           specifies the duration of the forcing function for the locally defined wavelet setup.
        */
        ArrayOfFloatS                    Duration;

        /**
           Array of optional unsigned integers that specifies the number
           of samples to measure for the test. If omitted, the DefaultNumSamples
           will be asserted. A zero value, will result in zero samples to be collected during
           the Duration period (useful for charging to the Voltage without making any measurements).
        */
        ArrayOfUnsignedS                 NumSamples;

        /**
           Output array of multisite floating point array containing per pin average current measurement values.

           Use View -> "Tag Names" in TestTool to display the "Tag Name" column to have access to AverageResult as a named expression.
        */
        ArrayOfFloatM1D                  AverageResult;

        /**
           Array of optional limit structures which defines the test number, limits, datalog text and fail bin
           for the pass/fail result of an average current measurement of the specified wavelet.
        */
        ArrayOfObjectS                   AverageCurrentLimit;

        /**
           Output array of multisite floating point array containing per pin peak current measurement values.

           Use View -> "Tag Names" in TestTool to display the "Tag Name" column to have access to PeakResult as a named expression.
        */
        ArrayOfFloatM1D                  PeakResult;

        /**
           Array of optional limit structures which defines the test number, limits, datalog text and fail bin
           for the pass/fail result of an peak current measurement of the specified wavelet.
        */
        ArrayOfObjectS                   PeakCurrentLimit;

        /**
           Output array of accumulated result of TM_RESULT type returned by AverageCurrentLimit and PeakCurrentLimit tests.
        */
        ArrayOfEnumM< TM_RESULT >        RowResult;

        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;

        /** If set to FALSE (the default) then the value of
         SimulatedTestResult is always used for the method result when
         executed in simulation.  If set to TRUE then the actual result
         of the execution of the rows defined in the method is used for
         the method result.  This allows the user to have
         simulation-specific code in the routines used in the rows, and
         allows the program flow to be tested dependent on those results.
         */
        BoolS                            SimulateRowResults;

        /** @copydetails MethodCharacterizationEnable */
        BoolS                            CharacterizationEnable;

        /** @copydetails MethodCharacterizationObject */
        Margin                           CharacterizationObject;

        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */

    private:

        /** @copydetails MethodCallback() */
        static TMResultM Callback();

        /** @cond OMIT */
        // class variables and internal methods
        BoolS run_time_characterization;
        StringS SequenceName;
        int NumRowsInSequence;
        int NumSamplesInSequence;
        std::vector<int> WaveletNo;
        VI_RAILS_MODE RailsMode;

        static SequencedLeakageTest *ParamPtr;
        void SetParamPtr() { ParamPtr = this; }

        TMResultM DoExecute(ArrayOfFloatM1D & AverageResults, ArrayOfFloatM1D & PeakResults, ArrayOfEnumM<TM_RESULT>& ArrayOfTestResults);
        void CreateSequence();
        /** @endcond */
    };

} // namespace AUTO
