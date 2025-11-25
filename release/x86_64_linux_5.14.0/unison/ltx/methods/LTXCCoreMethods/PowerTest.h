// *************************************************************************************
//  Module      : PowerTest.h
//  Description : Power test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once

#include <Unison.h>
#include "CoreFamily.h"

// local enumerated types
/** @file
@brief Defines @ref PowerTestMethod "PowerTest" Test Method */
namespace LTXC
{

    /** @brief %Test method used to measure DUT power supply current */
    class PowerTest : public LTXC::CoreFamily
    {
     public:
        /** @defgroup PowerTestMethod PowerTest Test Method
        @{
        @ingroup Methods
        */
        /** PowerTest method measure mode enum */
        enum POWER_TEST_METHOD_ENUM { 
            STATIC,                              ///< The power supply current is measured regardless of present
                                                 ///< pattern execution mode
            ASYNCHRONOUS_DYNAMIC,                ///< The pattern is expected to be in a CPU loop, with the measurement 
                                                 ///< performed regardless of the present point in the pattern execution
            SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER, ///< The measurement is triggered as defined in an associated test pattern or burst
            SYNCHRONOUS_DYNAMIC_PIN_TRIGGER      ///< The measurement is triggered as defined in an associated SyncTable pin trigger setup
        //    SYNCHRONOUS_DYNAMIC_USER_TRIGGER     ///< The measurement is triggered as defined in an associated FunctionCall
        };
        /** @} */

        PowerTest();
        virtual ~PowerTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        /** @addtogroup PowerTestMethod
        @{
        @ingroup Methods

        The PowerTest method is used to measure device power supply
        current.

        The method is capable of making measurements in static,
        asynchronous dynamic, and synchronous dynamic modes. 

        For static measurements, the power supply current is measured
        regardless of present pattern execution mode. 

        For asynchronous dynamic measurements, the pattern is expected
        to be in a CPU loop, with the measurement performed regardless
        of the present point in the pattern execution.

        For synchronous dynamic measurements, the measurement is
        triggered as defined in an associated test pattern or burst.

        The allowable test mode is currently limited to force voltage,
        measure current (FVMI).

        This method is valid for pins designated as #PINTYPE_POWER_PIN
        and #PINTYPE_VI_PIN in the Adapterboard PinType. However, the
        PinTypes cannot be a mix of types in a single call.

        @par Return Values

        The test result of the Execute method is returned in the block
        Result field

        The individual measurements for the tested pins are returned in
        PerPinMeasurements

        @par Exceptions

        CallAfterSetup, CallAfterPreset, and CallAtEnd are the
        available exception points

        @par Datalogging

        The PresetPattern may be optionally datalogged

        The results of the PowerTest are datalogged.

        The MinorID may be user-defined for both the PresetPattern and
        the PowerTest portions of the datalog.

        @par Characterization Support

        PowerTest supports run-time characterization of the measurement
        for all measurement types. 

        */
        /** @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
        /** @} */

     protected:
        // locally defined parameter variables
        /** @addtogroup PowerTestMethod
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
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodCallAfterSetup */
        FunctionCall                     CallAfterSetup;
        /** @copydetails MethodPresetTestPins */
        PinML                            PresetTestPins;
        /** @copydetails MethodPresetPatterns */
        StringS                          PresetPatterns;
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
        /**
        PresetSupplyPins - A pin expression listing pins that are connected in
        parallel to the device power supply pins. These pins are used to supply
        additional current capability to the device during preset activities 
        and are disconnected prior to the current measurement.
        */
        PinML                            PresetSupplyPins;
        /**
        SetupRangeAfterPreset - A boolean expression that causes the measurement
        range to be programmed after preset pattern and pinstates have been 
        executed if TRUE. If this parameter is FALSE, the range is programmed 
        prior to the preset activities. The default for this parameter is FALSE.
        */
        BoolS                            SetupRangeAfterPreset;
        /**
        PresetDelay - An optional floating point expression of type seconds that
        specifies the user delay forced after completion of the preset setup. If omitted,
        no delay will be asserted.
        */
        FloatS                           PresetDelay;
        /** @copydetails MethodCallAfterPreset */
        FunctionCall                     CallAfterPreset;
        /** @copydetails MethodTestLimitSource */
        EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        /** @copydetails MethodLimitStructure */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails MethodLowLimit
        This is of type Amps.
        */
        FloatM                           LowLimit;
        /** @copydetails MethodHighLimit
        This is of type Amps.
        */
        FloatM                           HighLimit;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        MethodOfTest - #POWER_TEST_METHOD_ENUM expression selects test methodology.
        
        Available methods are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Method }
          @endrow
          @startrow
             @cell{ #STATIC }
             @cell{ The power supply current is measured regardless of present pattern execution mode.
                     The method performs tests in parallel if supported by the instrument. }
          @endrow
          @startrow
             @cell{ #ASYNCHRONOUS_DYNAMIC }
             @cell{ Performs a dynamic measurement asynchronous to the looping pattern execution }
          @endrow
          @startrow
             @cell{ #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER }
             @cell{ Performs a dynamic measurement synchronous to the SyncTable pin reference }
          @endrow
          @startrow
             @cell{ #SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER }
             @cell{ Performs a dynamic measurement synchronous to the pattern execution }
          @endrow
        @endtable

        The default value for this parameter is #STATIC.
        */
        EnumS<POWER_TEST_METHOD_ENUM>    MethodOfTest;
        /**
        MaxExpectedCurrent - A required floating point expression of type Amps that is used
        to select the power supply current measurement range.
        */
        FloatM                           MaxExpectedCurrent;
        /**
        MinAllowedCurrent - A required floating point expression of type Amps that is used
        to select the power supply low current clamp. 
        */
        FloatM                           MinAllowedCurrent;
        /**
        MaxAllowedCurrent - A required floating point expression of type Amps that is used
        to select the power supply high current clamp.
        */
        FloatM                           MaxAllowedCurrent;
        /**
        SetupDelay - An optional floating point expression of type seconds that
        specifies the user delay forced after completion of the test setup. If omitted,
        no delay will be asserted.
        */
        FloatS                           SetupDelay;
        /**
        ForcedVoltage - A required floating point expression of type Volts that
        specifies the power supply voltage to be forced when measuring the current.
        */
        FloatM                           ForcedVoltage;
        /**
        MeasurementDelay - An optional floating point expression of type seconds that
        specifies the user delay forced before the measurement is performed. If
        omitted, no delay will be asserted.
        */
        FloatS                           MeasurementDelay;
        /**
        MeasurementAverages - An optional unsigned expression that specifies the number
        of samples to average to calculate the measurement. If omitted, the default of
        5 samples will be asserted.
        */
        UnsignedS                        MeasurementAverages;
        /** @copydetails MethodPerPinMeasurements */
        FloatM1D                         PerPinMeasurements;
        /** SyncReferenceName - A String name of the SyncRef to be used 
        to provide a trigger to the measurement instrument, only needed if 
        @ref MethodOfTest is set to #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER or 
        #SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER. The SyncRef must be named in the
        active SyncTable, and must be set up to provide a trigger
        for the method call to 
        VI.ConnectMeasureTrigger(TestPins, VI_TRIGGER_START, SyncReferenceName)
        */
        StringS                          SyncReferenceName;
        /** When @ref MethodOfTest is set to #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER,
        this sets the digital pin comparator to be used to #DIGITAL_CMP_VOL or #DIGITAL_CMP_VOH
        on the #SyncReferenceName SyncRef source digital pin. */
        DigitalCmpPathS                  ComparePath;
        /** When @ref MethodOfTest is set to #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER,
        this sets the compare edge to be used to #EDGE_RISING or #EDGE_FALLING
        on the #SyncReferenceName SyncRef source digital pin. */
        EdgeTypeS                        EdgeType;
        /** When @ref MethodOfTest is set to #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER,
        this sets the compare trigger mode to be used to #DIGITAL_TRIGGER_EDGE,
        #DIGITAL_TRIGGER_PULSE or #DIGITAL_TRIGGER_LATCH
        on the #SyncReferenceName SyncRef source digital pin. */
        DigitalTriggerModeS              TriggerMode;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodSimulatedPerPinMeasurements */
        FloatM1D                         SimulatedPerPinMeasurements;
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
        FloatM                           inter_sample_delay;
        /** @endcond */
        
    private:
        PinM                             TriggerPin;
        // characterization support
        static PowerTest *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        /** @addtogroup PowerTestMethod
        @{
        @ingroup Methods
        */
        /** @copydetails MethodCallback() 
        AsynchronousCallback() is used when the PowerTest is called in a
        search or characterization, and the #ASYNCHRONOUS_DYNAMIC
        MethodOfTest has been selected.
        */
        static TMResultM AsynchronousCallback();
        /** @copydetails MethodCallback() 
        SynchronousCallback() is used when the PowerTest is called in a
        search or characterization, and the #SYNCHRONOUS_DYNAMIC_PIN_TRIGGER
        or #SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER MethodOfTest has been selected.
        */
        static TMResultM SynchronousCallback();
        /** @} */

        // Other internal-use-only functions
        void RestoreConditions();

    };

} // namespace LTXC
