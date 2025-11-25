// *************************************************************************************
//  Module      : FreqTest.h
//  Description : Frequency test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef FREQTEST_H
#define FREQTEST_H

#include <Unison.h>
#include "CoreFamily.h"

/** @file
@brief Defines @ref FreqTestMethod "FreqTest" Test Method */

/** @defgroup FreqTestMethod FreqTest Frequency Test Method
@ingroup Methods
*/

namespace LTXC
{

    /** @brief %Test method used to measure frequency */
    class FreqTest : public LTXC::CoreFamily
    {
     public:
	    // local enumerated types
        /** @addtogroup FreqTestMethod
        @{
        @ingroup Methods
        */
        /** FreqTest method measure enum */
        enum FREQ_TEST_METHOD_ENUM { 
            ASYNCHRONOUS,   ///< Frequency measurement is not required to be stimulated by a digital pattern 
            SYNCHRONOUS     ///< Frequency measurement is triggered as defined in an associated test pattern or burst
        };
        /** @} */
        
        FreqTest();
        virtual ~FreqTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        /** @addtogroup FreqTestMethod
        @{
        @ingroup Methods
        The FreqTest method is used to measure frequencies on pins
        connected to instruments capable of measuring frequencies using
        a pulse count method. 
	               
        Pins must all be of PinType #PINTYPE_DIGITAL_PIN.

        Frequency measurements may be made in an asynchronous or
        synchronous manner.

        - For asynchronous measurements, the frequency is not required
        to be stimulated by a digital pattern, although the pattern may
        be in a CPU loop. This normally applies to DUT pins that
        maintain an output signal, independent of the tester execution
        of patterns (such as clock outputs, Voltage Controlled
        Oscillators, etc.). The ASYNCHRONOUS selection requires user to
        call TMU.Connect() before, and TMU.Disconnect() after the 
        execution of the FreqTest method.

        - For synchronous measurements, the measurement is triggered as
        defined in an associated test pattern or burst.

        For both type of measurements, the user is expected to make sure
        the pattern finishes and comes to IDLE or Keep Alive State before
        TMU.Disconnect() gets called. This can be done in the CallAtEnd.
                                
        @par Return values

        The test result of the Execute method is returned in the block
        Result field.

        The individual measurements for the tested pins are returned in
        PerPinMeasurements.

        @par Exceptions

        CallAfterSetup, CallAfterPreset, and CallAtEnd are the
        available exception points.

        @par Datalogging

        The PresetPattern may be optionally datalogged.

        The results of the FreqTest are datalogged.

        The MinorID may be user-defined for both the PresetPattern and
        the FreqTest portions of the datalog.

        @par Characterization support

        FreqTest supports run-time characterization of the
        measurement.                 

        */
        /** @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup FreqTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodShowPresetArgs */
        BoolS                            ShowPresetArgs;
        /** @copydetails MethodDisableDatalog */
        BoolS                            DisableDatalog;
        /** @copydetails MethodExecuteSitesSerially */
        BoolS                            ExecuteSitesSerially;
        /** @copydetails MethodEnablePerPinMeasurements */
        BoolS                            EnablePerPinMeasurements;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** 
        TriggerLocation - The trigger location is used to trigger the measurement at
        a specific location within a pattern burst.
        */
        StringS                           TriggerLocation;
        /** @copydetails MethodPresetPatterns */
        StringS                          PresetPatterns;
        /** @copydetails MethodPresetTestPins */
        PinML                            PresetTestPins;
        /** @copydetails MethodOverridePatternFails */
        BoolS                            OverridePatternFails;
        /** @copydetails MethodDisablePatternDatalog */
        BoolS                            DisablePatternDatalog;
        /** @copydetails MethodPresetLimitSource */
        EnumS<LIMITS_TYPE_ENUM>          PresetLimitSource;
        /** @copydetails MethodPresetExpectedResult */
        ExpectedResultS                  PresetExpectedResult;
        /** @copydetails MethodPresetLimitStructure */
        LimitStruct                      PresetLimitStructure;
        /** @copydetails MethodPresetPatternMinorID */
        IntS                             PresetPatternMinorID;
        /** @copydetails MethodPresetDatalogText */
        StringS                          PresetDatalogText;
        /** @copydetails MethodPresetFailBin */
        Bin                              PresetFailBin;
        /** @copydetails MethodPresetPinsHigh */
        PinML                            PresetPinsHigh;
        /** @copydetails MethodPresetPinsLow */
        PinML                            PresetPinsLow;
        /** @copydetails MethodCallAfterPreset */
        FunctionCall                     CallAfterPreset;
        /** @copydetails MethodTestLimitSource */
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        /** @copydetails MethodLimitStructure */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails MethodLowLimit
        This expression is of type Hertz.
        */
        FloatM                           LowLimit;
        /** @copydetails MethodHighLimit
        This expression is of type Hertz.
        */
        FloatM                           HighLimit;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        MethodOfTest - #FREQ_TEST_METHOD_ENUM expression selects test measurement type.
        Available methods are:
                
        @starttable
          @startrow
             @header{ Value }
             @header{ Method }
          @endrow
          @startrow
             @cell{ #ASYNCHRONOUS }
             @cell{ Performs an asynchronous measurement }
          @endrow
          @startrow
             @cell{ #SYNCHRONOUS }
             @cell{ Performs a measurement synchronous to a pattern execution }
          @endrow
        @endtable
        The default value for this parameter is #ASYNCHRONOUS.
        */
        EnumS<FREQ_TEST_METHOD_ENUM>     MethodOfTest;
        /**
        MaxExpectedFrequency - A floating point expression of type Hertz that is used 
        to select the frequency measurement range.
         
        The default for this parameter is 0Hz which results in automatic selection of the 
        measurement range. The user is highly encouraged to specify the expected measurement 
        value because automatic range selection may result in non-optimal measurement.
        If the default value for this parameter is selected, the user-specified PulseCount 
        will be ignored.
        */
        FloatM                           MaxExpectedFrequency;
        /**
        SampleSize - An integer expression that specifies the number of pulses to be
        considered when measuring the frequency. The default for this parameter is 0
        which results in automatic selection of the number of pulses.
        
        If the MaxExpectedFrequency parameter is defaulted or otherwise set 
        to zero, this parameter will be ignored.
        */
        UnsignedM                        SampleSize;
        /** @copydetails MethodPerPinMeasurements */
        FloatM1D                         PerPinMeasurements;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodSimulatedPerPinMeasurements */
        FloatM1D                         SimulatedPerPinMeasurements;
        /**
        SimulatedNumberOfPulses - Multisite integer array of values
        to be returned in NumberOfPulses when in simulation mode.
        */
        UnsignedM1D                      SimulatedNumberOfPulses;
        /**
        SimulatedGateTime - Multisite floating point array of values
        to be returned in GateTime when in simulation mode.
        */
        FloatM1D                         SimulatedGateTime;                            
        /**
        SimulatedMeasureResolution - Multisite floating point array of values ";
        to be returned in MeasureResolution when in simulation mode.";
        */
        FloatM1D                         SimulatedMeasureResolution;
        /**
        NumberOfPulses - Output multisite integer array containing
        per pin pulse counts.
        */
        UnsignedM1D                      NumberOfPulses;
        /**
        GateTime - Output multisite floating point array containing
        per pin gate times used.
        */
        FloatM1D                         GateTime;                            
        /**
        MeasureResolution - Output multisite floating point array containing
        per pin measurement resolution.
        */
        FloatM1D                         MeasureResolution;
        /** @copydetails MethodCharacterizationEnable */
        BoolS                            CharacterizationEnable;
        /** @copydetails MethodCharacterizationObject */
        Margin                           CharacterizationObject;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */

        // class variables
        /** @cond OMIT */
        BoolS                            run_time_characterization;
        /** @endcond */
        
    private:
        // characterization support
        static FreqTest *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        /** @addtogroup FreqTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodCallback() */
        static TMResultM Callback();
        /** @} */
        
    };

} // namespace LTXC

#endif  // FREQTEST_H
