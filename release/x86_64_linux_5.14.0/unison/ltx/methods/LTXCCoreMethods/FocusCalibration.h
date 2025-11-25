// *************************************************************************************
//  Module      : FocusCalibration.h
//  Description : Focus calibration include file
//
//  Copyright (C) LTX-Credence Corporation 2007-2010.  All rights reserved.
// *************************************************************************************

#ifndef FOCUSCALIBRATION_H
#define FOCUSCALIBRATION_H

#include <Unison.h>
#include "CoreFamily.h"

// local enumerated types
/** @file
@brief Defines @ref FocusCal "FocusCalibration" Test Method */
/** @defgroup FocusCal FocusCalibration Method
@ingroup Methods
*/


namespace LTXC
{

    /** @brief %Test method used for calibrating digital pins */
    class FocusCalibration : public LTXC::CoreFamily
    {
     public:
        /** @addtogroup FocusCal
        @{
        FocusCalibration method type enum */
        enum FOCUS_CAL_TYPE_ENUM { 
            CALIBRATE_TIMING,   ///< Calibrate system timing with user defined levels (GX1x, HSI2x, and X-series only)
            CALIBRATE_FIXTURE   ///< Measure adapterboard trace lengths
        };
        /** @} */    
        
        FocusCalibration();
        virtual ~FocusCalibration() { }

        // method entry points
       
        /** @defgroup FocusCal FocusCalibration Method
        @{
        @ingroup Methods

        The FocusCalibration method is used to measure Adapterboard
        trace lengths referred to as CalibrateFixture. This is supported on GX1<sub>x</sub>, HSI2<sub>x</sub>, and X-series.
        The method can also be used to calibrate system timing with user defined
        levels on GX1<sub>x</sub> and X-series only.

        Pins must all be of PinType #PINTYPE_DIGITAL_PIN or PinType #PINTYPE_SERDES_PIN.

        This test method is simply a wrapper around the
        DIGITAL.CalibrateFixture, SERDES.CalibrateFxture, and DIGITAL.CalibrateTiming drivers to
        provide a convenient block-level interface for use in the
        UsrCal flow.
        
        @par Usage
        
        The FocusCalibration method is normally called once to perform
        fixture calibration, which is a TDR trace length measure for all
        of the DUT board pins. When TDR measurements are not feasible, the system 
        supports the ability to provide trace length values in the Adapterboard calibration section.

        On GX1<sub>x</sub> and X-Series FX digital, the FocusCalibration method is called
        again with #CalibrationType set to #CALIBRATE_TIMING to
        calibrate the system timing markers based on the user specified
        levels and modes. This timing calibration is normally performed
        for each of the user setups, to set up a calibration object per
        setup.
        
        @note
        When performing timing calibration (#CalibrationType is
        #CALIBRATE_TIMING), fixture calibration (#CalibrationType is
        #CALIBRATE_FIXTURE) is required, and <b>the fixture calibration
        must be performed first</b>.

        @par Return values

        The test result of the Execute method is returned in the block
        Result field.

        @par Exceptions

        There are no exception points available.

        @par Datalogging

        This method does not support datalogging.

        @par Characterization support

        Not supported.

        */
        /** 
        @par Execute Entry Point

        The Execute entry point is the routine which is run to perform
        the calibration. 

        @par Result Returned

        All of the Unison-supplied methods return a Result to the Test
        Tool block Result cell for the block from which they are called.

        @par Execution Sequence
        
        If LevelsSetup has a valid Levels object, the object is executed. Then the method calls
        DIGITAL.CalibrateFixture or SERDES.CalibrateFixture (based on TestPins) if #CalibrationType is 
        #CALIBRATE_FIXTURE. In case #CalibrationType equals #CALIBRATE_TIMING it calls DIGITAL.CalibrateTiming.

        */
        TM_RETURN        Execute();
        /** @copydetails MethodCommonEntryParamCheck */
        BoolM            ParamCheck();

     protected:
        // locally defined parameter variables
        /** @copydetails MethodShowAdditionalArgs */
        BoolS                            ShowAdditionalArgs;
        /** @copydetails MethodLevelsSetup */
        Levels                           LevelsSetup;
        /** @copydetails MethodTestPins */
        PinML                            TestPins;
        /**
        CalibrationType - #FOCUS_CAL_TYPE_ENUM expression selects type of calibration to be performed.
        
        Available methods are:
        
        @starttable
          @startrow
             @header{ Value }
             @header{ Method }
             @stackheader2{ F,X }
             @stackheaderDPIN963264
             @stackheaderGX1
             @stackheaderHSI2x_TX
             @stackheaderHSI2x_RX
             @stackheaderMP1
          @endrow
          @startrow
             @cell{ #CALIBRATE_FIXTURE }
             @cell{ Performs trace length calibration of Adapterboard }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ #CALIBRATE_TIMING }
             @cell{ Calibrates timing with current timing and levels setup }
             @cell{ X }
             @emptycell
             @cell{ X }
             @emptycell
             @emptycell
             @emptycell
          @endrow
        @endtable
        The default value for this parameter is #CALIBRATE_TIMING.
        
        @note
        When performing timing calibration (#CalibrationType is
        #CALIBRATE_TIMING), <b>fixture calibration</b> (#CalibrationType is
        #CALIBRATE_FIXTURE) <b>is required</b>, and <b>the fixture calibration
        must be performed first</b>.
        */
        EnumS<FOCUS_CAL_TYPE_ENUM>       CalibrationType;
        /**
        CalibrationObject - String parameter containing name of calibration object to store or load timing
        calibration values to/from. Only valid when #CalibrationType is set to #CALIBRATE_TIMING.
        */
        StringS                          CalibrationObject;
        /**
        TimingCalFileName - Optional string parameter containing the name of the timing calibration file to store
        or load length calibration values to/from. Only valid when #CalibrationType is set to #CALIBRATE_TIMING.
        */
        StringS                          TimingCalFileName;
        /**
        FixtureCalFileName - String parameter containing name of calibration file to store or load length
        calibration values to/from. Only valid when #CalibrationType is set to #CALIBRATE_FIXTURE.
        */
        StringS                          FixtureCalFileName;
        /**
        LoadFromFile - Boolean expression that causes calibration values to be loaded from 
        file if set to TRUE. The default value for this parameter is FALSE.
        */
        BoolS                            LoadFromFile;
        /** @copydetails MethodSimulatedTestResult */
        TMResultM                        SimulatedTestResult;
        /** @copydetails MethodCallAtEnd */
        FunctionCall                     CallAtEnd;
        /** @} */
    };
} // namespace LTXC

#endif  // FOCUSCALIBRATION_H
