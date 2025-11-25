// *************************************************************************************
//  Module      : DCTest.h
//  Description : DC test include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#pragma once
#include <Unison.h>
#include "CoreFamily.h"

/** @file
@brief Defines @ref DCTestMethod "DCTest" Test Method */

namespace LTXC
{
    
    /** @brief %Test method used for DC test measurements */
    class DCTest : public LTXC::CoreFamily
    {
     public:
        /** @defgroup DCTestMethod DCTest Method
        @{
        @ingroup Methods
        */
        enum DC_LIMITS_TYPE_ENUM { USE_LOCAL_LIMITS, USE_LIMIT_STRUCT, USE_LEVELS_SETUP };
        /** @} */
    
        DCTest();
        virtual ~DCTest() { }

        // method entry points

        // To translate the block ascii string
        virtual StringS TranslateMethodArguments(const StringS &blockStr) const;

        /** @addtogroup DCTestMethod
        @{
        @ingroup Methods
        @par DCTest Description 

        The DCTest test method is used to perform DC tests on pins that
        have a valid VI resource connection.     

        Test setups may be configured in two ways:

        - Locally by setting the TestLimitSource parameter to
        USE_LOCAL_LIMITS and defining the necessary setup parameters
        locally in the block. In this case, the test setup will be
        asserted and tested on all of the pins defined in TestPins,
        with any previous setup being ignored.

        - The setup may be previously defined in a Levels object %DCTest
        column, either in a previous TestGroup object, an Entry Object in
        the current test, or as a Levels object entry in the current
        test block. The test limits for the Levels object DCTest column setup
        can either be defined in the DCTest column by setting TestLimitSource
        to USE_LEVELS_SETUP or defined in a LimitStructure by setting
        TestLimitSource to USE_LIMIT_STRUCT.
        
        DCTest optionally allows the device to be preconditioned by
        executing a PresetPattern, by statically setting pinstates high
        and/or low, or both.

        This method allows pins to be tested in parallel (subject to
        instrument limitations) and allows unique test setups and
        limits across pins.                

        This method is valid for pins designated as
        #PINTYPE_DIGITAL_PIN, #PINTYPE_DSP_PIN, #PINTYPE_SERDES_PIN,
        and #PINTYPE_VI_PIN in the Adapterboard PinType.
        However, the PinTypes cannot be a mix of types in a single call.
        
        @note
        Using DCTest for FVMV or FIMI may require extra setup:
        - For the case of force voltage and measure voltage (FVMV) on certain
        instruments, the current clamp range is tied to the instrument current
        measure range. The current measure range is not set by the DCTest
        method in this case; the programmed current clamps will not be
        realized if the existing measure current range is lower than the
        programmed current clamps. For details see @ref UTL_VI::SetClampsI()
        "VI.SetClampsI()". For FVMV, problems with the current clamps will be
        avoided if the current measure range is set large enough to
        accommodate the programmed current clamp values.
        - For the case of force current and measure current (FIMI) on certain
        instruments, the voltage clamp range is tied to the instrument voltage
        measure range. The voltage measure range is not set by the DCTest
        method in this case; the programmed voltage clamps will not be
        realized if the existing measure voltage range is lower than the
        programmed voltage clamps. For details see @ref UTL_VI::SetClampsV()
        "VI.SetClampsV()". For FIMI, problems with the voltage clamps will be
        avoided if the voltage measure range is set large enough to
        accommodate the programmed voltage clamp values.
	@par

        @note The #CallAfterSetup or #CallAfterPreset can be used to execute a
        FunctionCall to set the seemingly unused measure range as needed.
	@note <B>One example</B> of where the use of the #CallAfterPreset could be used is in a
	case where a PPMU's measurement mode is set to <B>serial</B> due to some device
	restrictions, and the load current for the output voltage requires the use of
	the <B>mA</B> range.
	@note If, however, previous functional tests placed the PPMU on the uA range,
	there would be a test time hit per pin as the current range changed from
	uA to mA as the serial measurement is made. By using a function call in
	#CallAfterPreset to set the current range to the mA for all test pins in
	<B>parallel</B>,  the serial measurement can take place without a per-pin
	test time penalty due to switching current ranges.
        @par

        @note
        For digital pins, the DCTest test method does not change the 
        load mode of the pin. Proper measurements may require the user 
        first turn off the pin load mode. In particular, the DPIN96 must be
        taken out of RLoad mode before executing the DCTest, because the PPMU
        is used to implement RLoad.
        
        @code
DIGITAL.SetLoadMode("DPIN_Pins",DIGITAL_LD_MODE_OFF);
        @endcode
        */

        /** @copydetails MethodCommonEntryExecute */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();
        /** @} */

    protected:
        // locally defined parameter variables
        /** @defgroup DCTestMethod DCTest Method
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
        /**
        TestLimitSource - This enumerated type defines the test setup and limits
        used. If USE_LOCAL_LIMITS is selected, the test setup and limits are
        defined locally. If USE_LEVELS_SETUP is selected, the test setup and limits
        are defined by the Levels object DCTest column. If USE_LIMIT_STRUCT is 
        selected, the Levels object DCTest column is used for the test setup and
        the limits are defined in the selected limit structure.
        The default value for this parameter is USE_LEVELS_SETUP.
        */
        EnumS<DC_LIMITS_TYPE_ENUM>       TestLimitSource;
        /** @copydetails MethodLimitStructure */
        LimitStruct                      LimitStructure;
        /** @copydetails MethodMinorID */
        IntS                             MinorID;
        /** @copydetails MethodLowLimit
        This must be of type Volts or Amps. If specified, the units for LowLimit
        must be the same as those of MeasureRange.
        */
        FloatM                           LowLimit;
        /** @copydetails MethodHighLimit
        This must be of type Volts or Amps. If specified, the units for HighLimit
        must be the same as those of MeasureRange.
        */
        FloatM                           HighLimit;
        /** @copydetails MethodDatalogText */
        StringS                          DatalogText;
        /** @copydetails MethodFailBin */
        Bin                              FailBin;
        /** @copydetails MethodMeasurementDelay */
        FloatS                           MeasurementDelay;
        /** @copydetails MethodMethodOfTest */
        EnumS<MEASURE_METHOD>            MethodOfTest;
        /**
        MakeBeforeBreakRelays - #VI_CONNECT_SEQUENCE expression selects relay connection sequencing (as applicable).
        Available sequences are:
        <table border=1><tr><td><b>Value</b></td><td><b>Sequencing</b></td></tr>
        <tr><td>#VI_MAKE_BEFORE_BREAK</td><td>Connects the VI before disconnecting the DCL</td></tr>
        <tr><td>#VI_BREAK_BEFORE_MAKE</td><td>Disconnects the DCL before connecting the VI</td></tr>
        <tr><td>#VI_NO_BREAK</td><td>Does not change the VI connection before making the measurement</td></tr></table>
        The default value for this parameter is #VI_MAKE_BEFORE_BREAK.
        The #VI_MAKE_BEFORE_BREAK and #VI_BREAK_BEFORE_MAKE choices are
        only valid for use with digital pins. For all other types use
        #VI_NO_BREAK.
        @note
        Other connections to the pins (such as to the CPMU), if any exist, are 
        ignored. Other connections are neither explicitly disconnected nor
        reconnected afterwards.

        */
        EnumS<VI_CONNECT_SEQUENCE>       MakeBeforeBreakRelays;
        /**
        OptimizationMethod - #OPTIMIZATION_METHOD expression selects optimization methodology.<br>
        Available methods are:
        <table border=1><tr><td><b>Value</b></td><td><b>Method</b></td></tr>
        <tr><td>#OPTIMIZE_FOR_SPEED</td><td>Performs tests using the fastest instrument available</td></tr>
        <tr><td>#OPTIMIZE_FOR_ACCURACY</td><td>Performs tests using the most accurate instrument available</td></tr></table>
        The default value for this parameter is #OPTIMIZE_FOR_SPEED.
        */
        EnumS<OPTIMIZATION_METHOD>       OptimizationMethod;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        ForceValue - A required floating point expression of type Volts or Amps that
        specifies the forcing function and magnitude for the locally defined test setup.
        */
        FloatM                           ForceValue;
        /**
        ForceRange - An optional floating point expression of type Volts or Amps that
        specifies the forcing range for the locally defined test setup. If specified,
        the units for ForceRange must be the same as those of ForceValue. Omission of
        ForceRange will result in automatic range selection.
        */
        FloatM                           ForceRange;
        /**
        MeasureRange - A required floating point expression of type Volts or Amps that 
        specifies the measurement range for the locally defined test setup. The closest
        instrument measurement range will be selected. In the case where the specified 
        value exceeds the maximum instrument measurement range, the closest measurement
        will be selected and no fault will be set.
        */
        FloatM                           MeasureRange;
        /**
        LowClamp - An optional floating point expression of type Volts or Amps that
        specifies the low clamp for the locally defined test setup. If specified,
        the units for LowClamp must be opposite those of ForceValue.
        */
        FloatM                           LowClamp;
        /**
        HighClamp - An optional floating point expression of type Volts or Amps that
        specifies the high clamp for the locally defined test setup. If specified,
        the units for HighClamp must be opposite those of ForceValue.
        */
        FloatM                           HighClamp;
        /**
        InterSampleDelay - An optional floating point expression of type seconds that
        specifies the user delay forced between measurements when multiple samples are
        taken. If omitted, the minimum instrument delay will be asserted.
        */
        FloatS                           InterSampleDelay;
        /** @copydetails MethodMeasurementAverages */
        UnsignedS                        MeasurementAverages;
        /** @copydetails MethodPerPinMeasurements */
        FloatM1D                         PerPinMeasurements;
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
        /** @endcond */

    private:
        // characterization support
        static DCTest    *ParamPtr;
        void             SetParamPtr() { ParamPtr = this; }
        /** @defgroup DCTestMethod DCTest Method
        @{
        @ingroup Methods
        */
        /** @copydetails MethodCallback() */
        static TMResultM Callback();
        /** @} */
        
    };

} // namespace LTXC
