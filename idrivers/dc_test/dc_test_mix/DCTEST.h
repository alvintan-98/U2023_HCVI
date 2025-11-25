#pragma once
/*************************************************************************\
* (c) Copyright 2009-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////
// 	Todor Petrov
//	DCTEST APPS DRIVER
//
//
//	NOTE:	Nothing should be placed in this file that is
//			not directly needed by the test developer. 
//
////////////////////////////////////////////////////////////////////////////////

#ifndef		DCTEST_APPS_DRVR_H
#define		DCTEST_APPS_DRVR_H
#include "EnumVars.h"
#include "UnisonDriversCommon.h"
#include "FloatVars.h"
#include "GlobalEnums.h"

namespace UTL
{
    /** @file
    @brief Defines @ref DCTESTAPIs "DCTEST.*" driver API calls */
    /** @defgroup DCTESTAPIs DC Test
    @ingroup Drivers
        The DCTEST statements allow performing DC measurements using setups defined in a
        Levels object. Procedural setup definition is also available. This is
        advantageous for the digital pins where DCTEST automatically selects a PPMU or
        CPMU resource based on the specified setup.

    @anchor DCTESTsupport        
    @par Supported Platforms and DCTEST Instruments

    There are DCTEST APIs defined in the Unison language for use in the 
    Diamond<sub>X</sub>, DxV, and X-Series test systems. The
    following table gives the supported hardware.

    @starttable
      @startrow
         @header{ @ref DCTESTAPIs "DCTEST" }
         @stackheaderVI16VI16B
         @stackheaderOVI
         @stackheaderHCOVI
         @stackheaderHVVI
         @stackheaderAWGHSBSWG
         @stackheaderDIGHSB
         @stackheaderQFVI
         @stackheaderDPS16
         @stackheaderDPS1x
         @stackheaderHDVI
         @stackheaderVIS16
         @stackheaderVI1x
         @stackheaderVI100
         @stackheaderMW_PPMU
         @stackheaderHPVIx
         @stackheaderFPVIxFPVI
         @stackheaderPMVIx
         @stackheaderPD3x
         @stackheaderFX1
         @stackheaderFXHV
         @stackheaderFX2
         @stackheaderFXHS
         @stackheaderDPIN96
         @stackheaderGX1
         @stackheaderMP1
         @stackheaderHSIO_PPMU
         @stackheaderHSI2x_DCTEST
      @endrow
      @startrow
       @cell{ Diamond<sub>X</sub> }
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
         @cell{ X }
         @cell{ X }
         @cell{ X }
      @endrow
      @startrow
       @cell{ DxV }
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
         @cell{ X }
         @cell{ X }
         @cell{ X }
         @emptycell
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
         @cell{ X }
      @endrow
      @startrow
       @cell{ X-Series }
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
         @emptycell
         @cell{ X }
         @emptycell
      @endrow
    @endtable
    */
    /** @defgroup DCTEST_vars DC Test Support Structs and Enums
    @{
    @ingroup DCTESTAPIs
    @par Info Struct

    The #DCTESTInfoStruct is used as a container for instrument set-up
    information.
    @par Enum Typedefs
               
    The typedefs supply ready-made EnumS, EnumM, and EnumS1D
    variable types that can only contain values legal for the specific
    enumerations.

    For example, the UTL Function code below only allows the user to
    enter #VI_RESOURCE_TYPE values to the my_type argument.

    @code
IntS MyRoutine(VIResourceTypeM my_type)
{
    
    @endcode
    */
	enum VI_RESOURCE_TYPE
    {
        VI_RESOURCE_LOCAL,                  ///< Local resource, e.g., PPMU	
        VI_RESOURCE_CENTRAL                 ///< Central resource, e.g., CPMU
    };

	typedef EnumS<VI_RESOURCE_TYPE>       	VIResourceTypeS;
	typedef EnumM<VI_RESOURCE_TYPE>         VIResourceTypeM;
	typedef EnumS1D<VI_RESOURCE_TYPE>       VIResourceTypeS1D;


	//	DCTEST Setup and Measure Info
    /** @brief Struct for @ref DCTESTAPIs "DCTEST.*" driver API setups */
	struct	DCTESTInfoStruct
	{
		VIResourceTypeS1D	ResourceTypes;	///<	Resource types used to test each pin

		VIForceTypeM1D		ForceTypes;		///<	Force type for each pin
		FloatM1D			ForceValues;	///<	Force value for each pin
		FloatM1D			ForceRanges;	///<	Force range for each pin

		VIMeasureTypeM1D	MeasureTypes;	///<	Measure type for each pin
		FloatM1D			MeasureRanges;	///<	Measure range for each pin

		FloatM1D			ClampMinValues;	///<	Low clamp value for each pin
		FloatM1D			ClampMaxValues;	///<	High clamp value for each pin

		FloatS				SettlingDelay;	///<	Settling delay
		FloatM1D			MeasureDelays;	///<	Inter-sample delay for each pin
        
		VIConnectSequenceS  Sequence;		///<  Connect sequence

        DCTESTInfoStruct& operator=(const DCTESTInfoStruct& other)
        {
        	ResourceTypes = other.ResourceTypes;
        	ForceTypes = other.ForceTypes;
        	ForceValues = other.ForceValues;
        	ForceRanges = other.ForceRanges;
        	MeasureTypes = other.MeasureTypes;
        	MeasureRanges = other.MeasureRanges;
        	ClampMinValues = other.ClampMinValues;
        	ClampMaxValues = other.ClampMaxValues;
        	SettlingDelay = other.SettlingDelay;
        	MeasureDelays = other.MeasureDelays;
            Sequence = other.Sequence;
            return *this;
        }

        DCTESTInfoStruct () {}

        DCTESTInfoStruct (const DCTESTInfoStruct& other)
        {(*this) = other;}

        void Resize (unsigned pin_count)
        {
            if (pin_count > (unsigned) ForceValues.GetSize())
            {
            	ResourceTypes.Resize 	(pin_count, SV_CONTENT_LOSE); 
            	ForceTypes.Resize 		(pin_count, SV_CONTENT_LOSE); 
            	ForceValues.Resize 		(pin_count, SV_CONTENT_LOSE); 
                ForceRanges.Resize 		(pin_count, SV_CONTENT_LOSE);
            	MeasureTypes.Resize 	(pin_count, SV_CONTENT_LOSE); 
                MeasureRanges.Resize 	(pin_count, SV_CONTENT_LOSE);
            	ClampMaxValues.Resize 	(pin_count, SV_CONTENT_LOSE);
            	ClampMinValues.Resize 	(pin_count, SV_CONTENT_LOSE);
                MeasureDelays.Resize 	(pin_count, SV_CONTENT_LOSE);
            }
        }    
	};
  /** @} end DCTEST_vars */

	// User API class - methods only; no data
    /** @brief Class for @ref DCTESTAPIs "DCTEST.*" driver API calls */
	class UTL_DCTEST
	{
    /** @defgroup DCTEST_API DC Test API
    @{
    @ingroup DCTESTAPIs
    */
	public:
        /**
        @par Synopsis

        - void DCTEST.Setup (Pins,
        ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue,
        ClampMinValue);
        - void DCTEST.Setup (Pins,
        ForceType, ForceValue, ForceRange, MeasureType, MeasureRange, ClampMaxValue,
        ClampMinValue, HighLimit, LowLimit);
        
        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI or digital pins }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ VIForceTypeS ForceType }
             @cell{ I }
             @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @cell{ X }
             @cell{ X }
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
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
          @endrow
          @startrow
             @cell{ FloatM1D ForceValue }
             @cell{ I }
             @cell{ Voltage or current to force }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D ForceRange }
             @cell{ I }
             @cell{ Force voltage or current range }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ VIMeasureTypeS MeasureType }
             @cell{ I }
             @stackcell2{ #VI_MEASURE_V, #VI_MEASURE_I }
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
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
          @endrow
          @startrow
             @cell{ FloatM1D MeasureRange }
             @cell{ I }
             @cell{ Measure voltage or current range }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D ClampMaxValue }
             @cell{ I }
             @cell{ Upper current or voltage clamp }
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
             @cell{ X }
             @cell{ ^ }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ X }
             @cell{ ^ }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D ClampMinValue }
             @cell{ I }
             @cell{ Lower current or voltage clamp }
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
             @cell{ X }
             @cell{ ^ }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ ^ }
             @cell{ X }
             @cell{ ^ }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D HighLimit }
             @cell{ I }
             @cell{ High measurement limit }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D LowLimit }
             @cell{ I }
             @cell{ Low measurement limit }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable
        ^ - Current clamps not supported, but no fault will be set. 

        @par Description

        These statements define a DCTEST setup for the specified pins.
        It's an alternative to declaring the setup in a Levels object. Note that the
        setup is neither validated nor executed at this point. That is done by the Measure()
        statement.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups or combinations of the valid
                    tester resources. }
          @endrow
          @startrow
             @cell{ ForceType }
             @cell{ #VI_FORCE_TYPE }
             @cell{ Force type:
                    - #VI_FORCE_V will put the instrument
                    into force-voltage mode.
                    - #VI_FORCE_I
                    will put the instrument into force-current mode. }
          @endrow
          @startrow
             @cell{ ForceValue }
             @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
             @cell{ The voltage or current to be forced.  }
          @endrow
          @startrow
             @cell{ ForceRange }
             @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
             @cell{ The maximum positive or minimum negative force value
                    the range should accommodate. The actual range
                    is chosen to be as close as possible but encompassing
                    this value. In the case when the value exceeds
                    the specification of the instrument\, the closest
                    range is chosen and no fault is set. Passing #UTL_VOID will cause automatic ranging. }
          @endrow
          @startrow
             @cell{ MeasureType }
             @cell{ #VI_MEASURE_TYPE }
             @cell{ Measure type:
                    - #VI_MEASURE_V will put the
                    instrument into measure-voltage mode.      
                    - #VI_MEASURE_I will put the instrument into measure-current mode. }
          @endrow
          @startrow
             @cell{ MeasureRange }
             @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
             @cell{ The maximum positive or minimum negative value the
                    range should accommodate. The actual range is
                    chosen to be as close as possible but encompassing
                    this value. In the case when the value exceeds
                    the specification of the instrument\, the closest range is chosen and no fault is set.  }
          @endrow
          @startrow
             @cell{ ClampMaxValue }
             @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_VMAX_SPEC }
             @cell{ This is a positive value that indicates the source
                    current clamp in force-voltage mode or a voltage
                    indicating the upper voltage clamp in force
                    current mode. If #UTL_VOID is passed in for both clamps\,
                    the instrument clamps will be left unchanged.
                    If #UTL_VOID is passed in for only one of the clamps\, it 
                    will be programmed to the inverted value of the other. }
          @endrow
          @startrow
             @cell{ ClampMinValue }
             @cell{ VI_CLAMP_IMIN_SPEC }
             @cell{ This is a negative value that indicates the sink
                    current clamp in force-voltage mode or a voltage
                    indicating the lower voltage clamp in force
                    current mode. For instruments that don't support
                    separate clamps the absolute value of this parameter
                    must be equal to <i>ClampMaxValue</i>\, otherwise
                    a fault will be generated. If #UTL_VOID is passed in for both clamps\,
                    the instrument clamps will be left unchanged.
                    If #UTL_VOID is passed in for only one of the clamps\, it 
                    will be programmed to the inverted value of the other. }
          @endrow
          @startrow
             @cell{ HighLimit }
             @emptycell
             @cell{ This is the high limit against which the measurement
                    will be tested. Passing #UTL_VOID will cause no high limit check to be performed. }
          @endrow
          @startrow
             @cell{ LowLimit }
             @emptycell
             @cell{ This is the low limit against which the measurement
                    will be tested. Passing #UTL_VOID will cause no low limit check to be performed. }
          @endrow
        @endtable

        @par Range Setting Precedence

        In order to allow writing programs compatible across multiple
        instruments, VI's use the following precedence order to resolve
        conflicts between the uses of instrument ranges:
        -# force
        -# measure
        -# clamps
 
        This means if a measure range setting is in conflict with a force range setting,
        the force range setting wins. If a clamp setting is in conflict with a
        measure range setting, the measure range setting wins.

        @par Context
        Not context dependent.

        @par Restrictions
        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN - An attempt is made to pass pins which are not applicable to this syntax.

        @par Examples
        @code
        
        DCTEST.Setup
          (MyPins, VI_FORCE_V, 2V, 2V, VI_MEASURE_I,
          10mA, 100mA, -100mA); 
        FloatM1D MyMeasure;
        DCTEST.Measure (MyPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,
          VI_MAKE_BEFORE_BREAK, 1msec, 0, 100, 
          MyMeasure, MySimulatedArray);
        @endcode

        @par See Also

        - Measure() - Performs a DCTEST measurement.
        - #Levels.Execute() - Also performs a Setup when using DCTest type Levels.
        */
		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM1D&			ForceValue,
                             const FloatM1D&			ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM1D&			MeasureRange,
                             const FloatM1D&			ClampMaxValue,
                             const FloatM1D&			ClampMinValue,
                             const FloatM1D&			HighLimit,
                             const FloatM1D&			LowLimit);

        /** See @ref Setup() */
		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM1D&			ForceValue,
                             const FloatM1D&			ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM1D&			MeasureRange,
                             const FloatM1D&			ClampMaxValue,
                             const FloatM1D&			ClampMinValue);

        /** See @ref Setup() */
		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM&				ForceValue,
                             const FloatM&				ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM&				MeasureRange,
                             const FloatM&				ClampMaxValue,
                             const FloatM&				ClampMinValue,
                             const FloatM&				HighLimit,
                             const FloatM&				LowLimit);

        /** See @ref Setup() */
		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM&				ForceValue,
                             const FloatM&				ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM&				MeasureRange,
                             const FloatM&				ClampMaxValue,
                             const FloatM&				ClampMinValue);

        /**
        @par Synopsis
        
        - void DCTEST.Measure (Pins, MeasureMethod,
        OptimizationMethod, Sequence, SettlingDelay, MeasureDelay, Average, Results, SimulatedValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI or digital pins }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ MeasureMethodS MeasureMethod }
             @cell{ I }
             @stackcell2{ #MEASURE_PARALLEL, #MEASURE_SERIAL }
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
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
          @endrow
          @startrow
             @cell{ OptimizationMethodS OptimizationMethod }
             @cell{ I }
             @stackcell2{ #OPTIMIZE_FOR_SPEED, #OPTIMIZE_FOR_ACCURACY }
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ X,X}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
             @stackcell2{ *,*}
          @endrow
          @startrow
             @cell{ VIConnectSequenceS Sequence }
             @cell{ I }
             @stackcell3{ #VI_MAKE_BEFORE_BREAK, #VI_BREAK_BEFORE_MAKE, #VI_NO_BREAK }
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ , ,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ X,X,X}
             @stackcell3{ , ,X}
          @endrow
          @startrow
             @cell{ FloatS SettlingDelay }
             @cell{ I }
             @cell{ A settling delay after establishing the force settings }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D MeasureDelay }
             @cell{ I }
             @cell{ An inter-sample delay }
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
             @cell{ X }
             @cell{ X }
             @cell{ * }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ X }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
             @cell{ * }
          @endrow
          @startrow
             @cell{ UnsignedM1D Average }
             @cell{ I }
             @cell{ A number of samples to average }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D Results }
             @cell{ O }
             @cell{ Measurement results }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ FloatM1D SimulatedValue }
             @cell{ I }
             @cell{ A simulated value }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable * - Not applicable, but no fault will be set.

        @par Description

        This statement performs a measurement on the specified pins
        using the DCTEST setup in scope. The setup must have been defined through a
        Levels object in the current context or with a Setup() statement.

        In the case of the Levels object, for every pin there has to be a
        DCTEST column indicating what force value, force range, measure range, low clamp,
        and high clamp should be used in the test. The type (voltage or current) of the
        measurement and the setup parameters is determined from the expression units.

        The pins must have been previously connected to the DUT.

        For each digital pin a decision is made based on the force value
        whether the PPMU or the CPMU (OVI on the X-series) will be used to accomplish
        the task.

        @note The DPIN96 pins must be taken out of RLoad mode before
        executing the @ref Measure() "DCTEST.Measure()", because the PPMU is used to
        implement RLoad.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups or combinations of the valid tester resources. }
          @endrow
          @startrow
             @cell{ MeasureMethod }
             @cell{ #MEASURE_METHOD }
             @cell{ Measurement method.
                    - #MEASURE_PARALLEL - indicates
                    that the measurements should be taken in parallel
                    where possible for optimal performance.
                    - #MEASURE_SERIAL - indicates that the measurements should be serialized. }
          @endrow
          @startrow
             @cell{ OptimizationMethod }
             @cell{ #OPTIMIZATION_METHOD }
             @cell{ Optimization method. Ignored for all but FX pins.
                    This argument has a meaning
                    when the measurement can be done in more than
                    one way and it helps the driver make a decision.
                    An example is when a measurement can be done
                    on a digital pin using the PPMU and the CPMU.
                    - #OPTIMIZE_FOR_SPEED - indicates that the
                    measurements should be optimized for speed\,
                    i.e. the PPMU is preferred.
                    - #OPTIMIZE_FOR_ACCURACY -
                    indicates that the measurements should be optimized
                    for accuracy\, i.e. the CPMU is preferred. }
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ #VI_CONNECT_SEQUENCE }
             @cell{ Connection sequence. It applies to the digital pins
                    and indicates the order in which the VI (PPMU
                    or CPMU) and the DCL will be connected and disconnected.
                    - #VI_MAKE_BEFORE_BREAK - indicates that
                    the VI resource will be connected before the
                    DCL is disconnected and the reverse sequence
                    will be applied after the measurement.
                    - #VI_BREAK_BEFORE_MAKE - indicates that the
                    DCL will be disconnected before the VI resource
                    is connected and the reverse sequence will be
                    applied after the measurement.
                    - #VI_NO_BREAK -
                    indicates that the DCL connection will not be touched or
                    is not applicable.

                    @note
                    When using #VI_MAKE_BEFORE_BREAK or #VI_BREAK_BEFORE_MAKE\,
                    other connections to the pins (such as to the CPMU)\, if any exist\, are
                    ignored. Other connections are neither explicitly disconnected nor
                    reconnected afterwards. }
          @endrow
          @startrow
             @cell{ SettlingDelay }
             @emptycell
             @cell{ A settling delay to be performed right before taking
                    the measurement. A default settling delay is
                    added to this user-defined value so that a zero
                    will result into the minimum settling delay assuming a minimum load at the VI pin. }
          @endrow
          @startrow
             @cell{ MeasureDelay }
             @emptycell
             @cell{ A non-negative value representing the delay between samples in a measurement.
             		Passing #UTL_VOID will cause the minimum constraints for the given pins to be used. }
          @endrow
          @startrow
             @cell{ Average }
             @cell{ @ref VI_MEASURE_SAMPLES_AVERAGE_COUNT_SPEC "Limits on Sample Averages" }
             @cell{ A number of samples to average. }
          @endrow
          @startrow
             @cell{ Results }
             @emptycell
             @cell{ The measurements as a one-dimensional multi-site array. }
          @endrow
          @startrow
             @cell{ SimulatedValue }
             @emptycell
             @cell{ A simulated value. In simulator mode this value is
                    returned back as a measurement result if it's
                    not overridden by an active simulator database.
                    If #UTL_VOID is passed\, the instrument drivers
                    will be called to produce a simulated result (typically zero). }
          @endrow
        @endtable

        If OptimizationMethod #OPTIMIZE_FOR_ACCURACY is used with FX
        pins, the CPMU resources (OVI in slot 2 of each crate) will be
        used instead of the PPMU. If #OPTIMIZE_FOR_SPEED is specified,
        the CPMU will be used only if the DCTEST setup has values that
        are greater than the PPMU capabilities, otherwise the
        measurements will be done with the PPMU.

        @par Context
        Requires a DCTEST setup
        to have been defined for the given pins through a levels object in the current
        context or through a Setup() call.

        @par Restrictions
        This command is not valid in bus sequence recordings.

        @par Errors

        - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

        - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
        for the specified pins.

        - #ERR_INVALID_SETUP     - No valid DCTEST setup has been found for the given pins in the current
        context.

        @par Examples
        @code
        FloatM1D MyMeasure;
        DCTEST.Measure (MyPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,
          VI_MAKE_BEFORE_BREAK, 1msec, 0, 100, MyMeasure, MySimulatedArray);
        @endcode

        @par See Also

        - GetInfo() - Returns the DCTEST setup.

        - Setup() - Defines a DCTEST setup.
        */
		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM1D&				MeasureDelay,
							 const UnsignedM1D&				Average,
                             	   FloatM1D&				Result,
							 const FloatM1D&				SimulatedValue);

        /** See @ref Measure() */
		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM1D&				Result,
							 const FloatM1D&				SimulatedValue);

        /** See @ref Measure() */
		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM1D&				Result,
							 const FloatM&					SimulatedValue);

        /** See @ref Measure() */
		static void		Measure (const PinM&					Pin,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM&					Result,
							 const FloatM&					SimulatedValue);

        /**
        @par Synopsis

        - void DCTEST.Measure (Pins,
        ForceType, ForceValue, ForceRange, ClampMaxValue, ClampMinValue,
        MeasureType, MeasureRange, Samples, SettlingDelay, Sequence, Results, SimulatedValue);

        @starttable
          @startrow
             @header{ Argument }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI pins }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ VI_FORCE_TYPE ForceType }
             @cell{ I }
             @stackcell2{ #VI_FORCE_V, #VI_FORCE_I }
             @emptycell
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
             @stackcell2{ X,X}
             @emptycell
             @emptycell
             @emptycell
             @stackcell2{ X*,X*}
             @stackcell2{ X,X}
             @emptycell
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
             @cell{ double ForceValue }
             @cell{ I }
             @cell{ Voltage or current to force }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ double ForceRange }
             @cell{ I }
             @cell{ Force voltage or current range }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ double ClampMaxValue }
             @cell{ I }
             @cell{ Upper current or voltage clamp }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ double ClampMinValue }
             @cell{ I }
             @cell{ Lower current or voltage clamp }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ VI_MEASURE_TYPE MeasureType }
             @cell{ I }
             @stackcell2{ #VI_MEASURE_V, #VI_MEASURE_I }
             @emptycell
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
             @stackcell2{ X,X}
             @emptycell
             @emptycell
             @emptycell
             @stackcell2{ X*,X*}
             @stackcell2{ X,X}
             @emptycell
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
             @cell{ double MeasureRange }
             @cell{ I }
             @cell{ Measure voltage or current range }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ unsigned Samples }
             @cell{ I }
             @cell{ A number of samples to average }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ double SettlingDelay }
             @cell{ I }
             @cell{ A settling delay to be performed at the end of the connection sequence }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ VI_CONNECT_SEQUENCE Sequence }
             @cell{ I }
             @stackcell4{ #VI_CONNECT_BEFORE, #VI_DISCONNECT_AFTER, #VI_CONNECT_AND_DISCONNECT, #VI_NO_CONNECT }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @stackcell4{X,X,X,X}
             @stackcell4{X,X,X,X}
             @stackcell4{X,X,X,X}
             @emptycell
             @emptycell
             @emptycell
             @stackcell4{X*,X*,X*,X*}
             @stackcell4{X,X,X,X}
             @emptycell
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
             @cell{ FloatM1D Results }
             @cell{ O }
             @cell{ Measurement results }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
             @cell{ FloatM SimulatedValue }
             @cell{ I }
             @cell{ A simulated value }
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
             @emptycell
             @emptycell
             @emptycell
             @cell{ X*}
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
        @endtable * - Not applicable, but no fault will be set.
        <br>X* - FPVI only.

        @par Description

        This form of the statement will setup the force and measure conditions;
        handle the connection (without hot switching) and settling time;
        make the measurement using the #MEASURE_PARALLEL MeasureMethod and return the averaged result.
        The connect sequence is gate off, set force and measure conditions, connect and gate on. 
        The disconnect sequence is gate off (using #VI_GATE_OFF_LOZ) and disconnect. 
        The connect sequence will result in a connection equivalent to the command @ref UTL_VI::Connect() "VI.Connect"(Pins, #VI_TO_DUT, #VI_MODE_REMOTE).
        Users have no control over these settings. If a different connection is required, 
        make the connection/disconnection via VI APIs and call @ref Measure(const PinML&, const VI_FORCE_TYPE, const double, const double, const double, const double, const VI_MEASURE_TYPE, const double, const unsigned, const double, const VI_CONNECT_SEQUENCE, FloatM1D&, const FloatM&) "DCTEST.Measure()" with Sequence set to #VI_NO_CONNECT.

        @note This form of the statement, does not force or measure based on external
        trigger events and is not valid in bus sequence recordings. Measure filter
        and sample rates should be setup prior to executing this statement.

        @starttable
          @startrow
             @header{ Argument }
             @header{ %Spec Name }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @emptycell
             @cell{ Pins\, pin groups or combinations of the valid tester resources. }
          @endrow
          @startrow
             @cell{ ForceType }
             @cell{ #VI_FORCE_TYPE }
             @cell{ Force type:
                    - #VI_FORCE_V will put the instrument into force-voltage mode.
                    - #VI_FORCE_I will put the instrument into force-current mode. }
          @endrow
          @startrow
             @cell{ ForceValue }
             @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
             @cell{ The voltage or current to be forced. }
          @endrow
          @startrow
             @cell{ ForceRange }
             @cell{ VI_FORCE_V_SPEC VI_FORCE_I_SPEC }
             @cell{ The maximum positive or minimum negative force value
                    the range should accommodate. The actual range
                    is chosen to be as close as possible but encompassing
                    this value. In the case when the value exceeds
                    the specification of the instrument\, the closest
                    range is chosen and no fault is set. }
          @endrow
          @startrow
             @cell{ ClampMaxValue }
             @cell{ VI_CLAMP_IMAX_SPEC VI_CLAMP_VMAX_SPEC }
             @cell{ This is a positive value that indicates the source
                    current clamp in force-voltage mode or a voltage
                    indicating the upper voltage clamp in force current mode. }
          @endrow
          @startrow
             @cell{ ClampMinValue }
             @cell{ VI_CLAMP_IMIN_SPEC VI_CLAMP_VMIN_SPEC }
             @cell{ This is a negative value that indicates the sink
                    current clamp in force-voltage mode or a voltage
                    indicating the lower voltage clamp in force
                    current mode. For instruments that don't support
                    separate clamps the absolute value of this parameter
                    must be equal to <i>ClampMaxValue</i>\, otherwise
                    a fault will be generated. }
          @endrow
          @startrow
             @cell{ MeasureType }
             @cell{ #VI_MEASURE_TYPE }
             @cell{ Measure type:
                    - #VI_MEASURE_V will put the instrument into measure-voltage mode.
                    - #VI_MEASURE_I will put the instrument into measure-current mode. }
          @endrow
          @startrow
             @cell{ MeasureRange }
             @cell{ VI_MEASURE_V_SPEC VI_MEASURE_I_SPEC }
             @cell{ The maximum positive or minimum negative value the
                    range should accommodate. The actual range is
                    chosen to be as close as possible but encompassing
                    this value. In the case when the value exceeds
                    the specification of the instrument\, the closest range is chosen and no fault is set.  }
          @endrow
          @startrow
             @cell{ Samples }
             @cell{ @ref VI_MEASURE_SAMPLES_AVERAGE_COUNT_SPEC "Limits on Sample Averages" }
             @cell{ A number of samples to average. }
          @endrow
          @startrow
             @cell{ SettlingDelay }
             @emptycell
             @cell{ A settling delay to be performed right before taking the measurement. 
                    For some instruments a default settling delay may be added to this user-defined value 
                    so that a zero will result in the minimum settling delay assuming a minimum load at the VI pin.}
          @endrow
          @startrow
             @cell{ Sequence }
             @cell{ #VI_CONNECT_SEQUENCE }
             @cell{ Connection sequence:
                    - #VI_CONNECT_BEFORE - indicates the connect will occur prior to the measurement being made.
                    - #VI_DISCONNECT_AFTER - indicates the disconnect will occur after the measurement is made.
                    - #VI_CONNECT_AND_DISCONNECT - indicates the connect before measurement is made and
                        disconnect after the measurement is made will occur.
                    - #VI_NO_CONNECT - indicates that the connection state will not be changed
                        by the execution of this measure command. }
          @endrow
          @startrow
             @cell{ Results }
             @emptycell
             @cell{ The measurements as a one-dimensional multi-site array. }
          @endrow
          @startrow
             @cell{ SimulatedValue }
             @emptycell
             @cell{ A simulated value. In simulator mode this value is
                    returned back as a measurement result if it's
                    not overridden by an active simulator database.
                    If #UTL_VOID is passed\, the instrument drivers
                    will be called to produce a simulated result (typically zero). }
          @endrow
        @endtable
        
        @par Context
        This form of the statement, does not have any interaction with the other DCTEST API's,
        e.g. GetInfo(), GetLowLimits(), GetHighLimits(), Setup().
        It does not require a DCTEST setup
        to have been defined for the given pins through a levels object in the current
        context or through a Setup() call.

        @par Restrictions
        This command is not valid in bus sequence recordings.
        This command is not supported on X-Series testers.

        @par Errors

        - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

        - #ERR_PARAMETER_OUT_OF_RANGE     - An attempt is made to set a parameter to a value that is outside of the range
        for the specified pins.

        @par Examples
        @code
        DCTEST.Measure(MyPins, VI_FORCE_V, 1V, 5V, 10mA, -10mA,
         VI_MEASURE_I, 1mA, 100, 1ms, VI_CONNECT_AND_DISCONNECT, MyMeasure, 500uA);
        @endcode

        */
        static void     Measure (const PinML&               Pins,
                             const VI_FORCE_TYPE            ForceType,
                             const double                   ForceValue,
                             const double                   ForceRange,
                             const double                   ClampMaxValue,
                             const double                   ClampMinValue,
                             const VI_MEASURE_TYPE          MeasureType,
                             const double                   MeasureRange,
                             const unsigned                 Samples,
                             const double                   SettlingDelay,
                             const VI_CONNECT_SEQUENCE      Sequence,
                                   FloatM1D&                Result,
                             const FloatM&                  SimulatedValue);

        /** See @ref Measure() */

        /**
        @par Synopsis
        
        - Info = DCTEST.GetInfo (Pins);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI or digital pins. }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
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
             @cell{ DCTESTInfoStruct  }
             @cell{ O }
             @cell{ A structure to hold the setup and measurement information from the last DCTest for all pins. }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable

        @par Description

        This statement returns information for the last DCTEST measurement
        executed on the specified pins. This routine should normally be called
        immediately after the DCTEST execution, otherwise the information in the ResourceTypes,
        MeasureDelays, SettlingDelay, and Sequence fields would be irrelevant. However,
        the user may call this routine to obtain the relevant parts of the DCTEST setup
        even if the measurement has not been executed. The #UTL_VOID_VALUE is returned
        for optional clamps and limits.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups or combinations of the valid
                    tester resources. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ A structure containing the following for each of
                    the specified pins.
                    - ResourceTypes -
                    the type of resource used to measure each pin
                        - #VI_RESOURCE_LOCAL - local resource (e.g. PPMU or VI)
                        - #VI_RESOURCE_CENTRAL - central parametric measurement unit (OVI in
                            X series)
                    - ForceTypes
                        - #VI_FORCE_V - indicates a force voltage mode for the given
                          pin.
                        - #VI_FORCE_I - indicates a force current
                            mode for the given pin.
                    - ForceValues - the force value for each pin.
                    - ForceRanges - the force range for each pin.
                    - MeasureTypes
                        - #VI_MEASURE_V - indicates a measure voltage
                        mode for the given pin.
                        - #VI_MEASURE_I - 
                        indicates a measure current mode for the given
                        pin.
                    - MeasureRanges - the measure range for each pin.
                    - ClampMinValues - the low clamp value for each pin.
                    - ClampMaxValues - The high clamp value for each pin.         
                    - SettlingDelay - the user settling delay applied
                    before the measure.
                    - MeasureDelays - the inter-sample delay for each pin.       
                    - Sequence - the connect sequence for the last
                    measure:
                        - #VI_MAKE_BEFORE_BREAK - indicates
                        that the VI resource has been connected before
                        the DCL has been disconnected and the reverse
                        sequence has been applied after the measurement.
                        - #VI_BREAK_BEFORE_MAKE - indicates that
                        the DCL has been disconnected before the VI
                        resource has been connected and the reverse
                        sequence has been applied after the measurement.
                        - #VI_NO_BREAK - indicates that the DCL
                        connection has not been touched or that this 
                        parameter is not applicable. }
          @endrow
        @endtable

        @par Context
        Requires a DCTEST setup
        to have been defined for the given pins through a levels object in the current
        context or through a Setup() call.

        @par Restrictions
        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

        - #ERR_INVALID_SETUP     - No valid DCTEST setup has been found for the given pins in the current
        context.

        @par Examples
        @code
        DCTESTInfoStruct = DCTEST.GetInfo(MyPins);
        @endcode

        @par See Also

        - Measure() - Performs a DCTEST measurement.
        */
		static DCTESTInfoStruct	GetInfo	(const PinML& 	Pins); 

        /**
        @par Synopsis
        
        - LowLimits = DCTEST.GetLowLimits(Pins);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI or digital pins. }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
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
             @cell{ Low limits for the DCTEST setup in scope }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable

        @par Description

        This statement returns the low limits from the DCTEST setup in
        scope for the specified pins.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups or combinations of the valid
                    tester resources. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The low limits for the DCTEST setup in the current context }
          @endrow
        @endtable

        @par Context
        Requires a DCTEST setup
        to have been defined for the given pins through a levels object in the current
        context or through a Setup() call.

        @par Restrictions
        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

        - #ERR_INVALID_SETUP     - No valid DCTEST setup has been found for the given pins in the current
        context.

        @par Examples
        @code
        FloatM1D MyMeasure;
        DCTEST.Measure (MyPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,
          VI_MAKE_BEFORE_BREAK, 1msec, 0, 100, MyMeasure, 
          MySimulatedArray);
        FloatM1D LowLimits = DCTEST.GetLowLimits (MyPins);
        FloatM1D HighLimits = DCTEST.GetHighLimits (MyPins);
        DLOG.Value (MyPins, MyMeasure, LowLimits, HighLimits);
        @endcode

        @par See Also

        - Measure() - Performs a DCTEST measure.
        */
		static FloatM1D			GetLowLimits	(const PinML&	Pins);

        /** See @ref GetLowLimits() */
		static FloatM			GetLowLimits	(const PinM&	Pin);

        /**
        @par Synopsis
        
        - HighLimits = DCTEST.GetHighLimits (Pins);
        
        @starttable
          @startrow
             @header{ Arguments }
             @header{ In/Out }
             @header{ Acceptable Values }
             @stackheaderVI16VI16B
             @stackheaderOVI
             @stackheaderHCOVI
             @stackheaderHVVI
             @stackheaderAWGHSBSWG
             @stackheaderDIGHSB
             @stackheaderQFVI
             @stackheaderDPS16
             @stackheaderDPS1x
             @stackheaderHDVI
             @stackheaderVIS16
             @stackheaderVI1x
             @stackheaderVI100
             @stackheaderMW_PPMU
             @stackheaderHPVIx
             @stackheaderFPVIxFPVI
             @stackheaderPMVIx
             @stackheaderPD3x
             @stackheaderFX1
             @stackheaderFXHV
             @stackheaderFX2
             @stackheaderFXHS
             @stackheaderDPIN96
             @stackheaderGX1
             @stackheaderMP1
             @stackheaderHSIO_PPMU
             @stackheaderHSI2x_DCTEST
          @endrow
          @startrow
             @cell{ PinML Pins }
             @cell{ I }
             @cell{ VI or digital pins. }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
          @startrow
             @cell{ Return }
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
             @emptycell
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
             @cell{ High limits for the DCTEST setup in scope }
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
             @cell{ X }
             @cell{ X }
             @cell{ X }
          @endrow
        @endtable

        @par Description

        This statement returns the high limits from the DCTEST setup in
        scope for the specified pins.

        @starttable
          @startrow
             @header{ Argument }
             @header{ Description }
          @endrow
          @startrow
             @cell{ Pins }
             @cell{ Pins\, pin groups or combinations of the valid
                    tester resources. }
          @endrow
          @startrow
             @cell{ Return }
             @cell{ The high limits for the DCTEST setup in the current context }
          @endrow
        @endtable

        @par Context
        Requires a DCTEST setup
        to have been defined for the given pins through a Levels object in the current
        context or through a Setup() call.

        @par Restrictions
        No restrictions apply.

        @par Errors

        - #ERR_INVALID_PIN     - An attempt is made to pass pins which are not applicable to this syntax.

        - #ERR_INVALID_SETUP     - No valid DCTEST setup has been found for the given pins in the current
        context.

        @par Examples
        @code
        FloatM1D MyMeasure;
        DCTEST.Measure (MyPins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED,
          VI_MAKE_BEFORE_BREAK, 1msec, 0, 100, MyMeasure,
          MySimulatedArray);
        FloatM1D LowLimits = DCTEST.GetLowLimits (MyPins);
        FloatM1D HighLimits = DCTEST.GetHighLimits (MyPins);
        DLOG.Value (MyPins, MyMeasure, LowLimits, HighLimits);
        @endcode

        @par See Also

        - Measure() - Performs a DCTEST measure.
        */
		static FloatM1D			GetHighLimits	(const PinML&	Pins);

        /** See @ref GetHighLimits() */
		static FloatM			GetHighLimits	(const PinM&	Pin);
    /** @} end DCTEST_API */
	};

	// Instance name to be used by the apps developer
	extern	UTL_DCTEST	DCTEST;     /**< Instantiated class for @ref DCTESTAPIs "DCTEST.*" driver API calls */
}


#endif
