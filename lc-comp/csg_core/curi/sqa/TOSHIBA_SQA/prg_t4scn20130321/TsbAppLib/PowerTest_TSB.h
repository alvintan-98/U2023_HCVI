// *************************************************************************************
//  Module      : PowerTest.h
//  Description : Power test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef POWERTEST_H
#define POWERTEST_H

#include <Unison.h>
#include "CoreFamily.h"

//enum LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT };

// local enumerated types
enum POWER_TEST_METHOD_ENUM { 
    STATIC,                              // The power supply current is measured regardless of present
                                         // pattern execution mode
    ASYNCHRONOUS_DYNAMIC,                // The pattern is expected to be in a CPU loop, with the measurement 
                                         // performed regardless of the present point in the pattern execution
    SYNCHRONOUS_DYNAMIC_PATTERN_TRIGGER, // The measurement is triggered as defined in an associated test pattern or burst
    SYNCHRONOUS_DYNAMIC_PIN_TRIGGER      // The measurement is triggered as defined in an associated SyncTable pin trigger setup
//    SYNCHRONOUS_DYNAMIC_USER_TRIGGER     // The measurement is triggered as defined in an associated FunctionCall
};

using namespace LTXC;

namespace TSB
{
    class PowerTest : public CoreFamily
    {
     public:
        PowerTest();
        virtual ~PowerTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        TM_RETURN        Execute();
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        PinML                            TestPins;
//      EnumS<LIMITS_TYPE_ENUM>          TestLimitSource;
        Levels                           LevelsSetup;
        FloatS                           SetupDelay;
        FunctionCall                     CallAfterSetup;
        FloatM                           ForcedVoltage;
        FloatM                           MaxAllowedCurrent;
        FloatM                           MinAllowedCurrent;
        FloatM                           MaxExpectedCurrent;
        FloatS                           MeasurementDelay;
        EnumS<POWER_TEST_METHOD_ENUM>    MethodOfTest;
        StringS                          SyncReferenceName;
        PinM                             TriggerPin;
        DigitalCmpPathS                  ComparePath;
        EdgeTypeS                        EdgeType;
        DigitalTriggerModeS              TriggerMode;
        BoolS                            ShowPresetArgs;
        PinML                            PresetTestPins;
        StringS                          PresetPatterns;
        BoolS                            OverridePatternFails;
        PinML                            PresetPinsHigh;
        PinML                            PresetPinsLow;
        BoolS                            SetupRangeAfterPreset;
        PinML                            PresetSupplyPins;
        FloatS                           PresetDelay;
        FunctionCall                     CallAfterPreset;
        FloatM                           LowLimit;
        FloatM                           HighLimit;
        LimitStruct                      LimitStructure;
        FunctionCall                     CallAtEnd;
        Bin                              FailBin;
        BoolS                            ShowAdditionalArgs;
        TMResultM                        SimulatedTestResult;
        IntS                             PresetPatternMinorID;
        BoolS                            DisablePatternDatalog;
        IntS                             MinorID;
        BoolS                            DisableDatalog;
        BoolS                            ExecuteSitesSerially;
        UnsignedS                        MeasurementAverages;
        FloatM1D                         PerPinMeasurements;
        FloatM1D                         SimulatedPerPinMeasurements;
        BoolS                            CharacterizationEnable;
        Margin                           CharacterizationObject;
        // class variables
        BoolS                            run_time_characterization;
        FloatM                           inter_sample_delay;
        
    private:
        // characterization support
        static PowerTest *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        static TMResultM AsynchronousCallback();
        static TMResultM SynchronousCallback();

        // Other internal-use-only functions
        void RestoreConditions();

    };

} // namespace TSB

#endif  // POWERTEST_H
