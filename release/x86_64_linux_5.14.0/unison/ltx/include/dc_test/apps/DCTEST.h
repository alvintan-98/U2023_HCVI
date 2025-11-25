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



	enum VI_RESOURCE_TYPE
    {
        VI_RESOURCE_LOCAL,                  // Local resource, e.g., PPMU	
        VI_RESOURCE_CENTRAL                 // Central resource, e.g., CPMU
    };

	typedef EnumS<VI_RESOURCE_TYPE>       	VIResourceTypeS;
	typedef EnumM<VI_RESOURCE_TYPE>         VIResourceTypeM;
	typedef EnumS1D<VI_RESOURCE_TYPE>       VIResourceTypeS1D;


	//	DCTEST Setup and Measure Info
	struct	DCTESTInfoStruct
	{
		VIResourceTypeS1D	ResourceTypes;	//	Resource types used to test each pin

		VIForceTypeM1D		ForceTypes;		//	Force type for each pin
		FloatM1D			ForceValues;	//	Force value for each pin
		FloatM1D			ForceRanges;	//	Force range for each pin

		VIMeasureTypeM1D	MeasureTypes;	//	Measure type for each pin
		FloatM1D			MeasureRanges;	//	Measure range for each pin

		FloatM1D			ClampMinValues;	//	Low clamp value for each pin
		FloatM1D			ClampMaxValues;	//	High clamp value for each pin

		FloatS				SettlingDelay;	//	Settling delay
		FloatM1D			MeasureDelays;	//	Inter-sample delay for each pin
        
		VIConnectSequenceS  Sequence;		//  Connect sequence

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

	// User API class - methods only; no data
	class UTL_DCTEST
	{

	public:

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

		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM1D&			ForceValue,
                             const FloatM1D&			ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM1D&			MeasureRange,
                             const FloatM1D&			ClampMaxValue,
                             const FloatM1D&			ClampMinValue);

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

		static void		Setup	(const PinML&				Pins, 
							 const VIForceTypeS&		ForceType,
                             const FloatM&				ForceValue,
                             const FloatM&				ForceRange,
							 const VIMeasureTypeS&		MeasureType,
                             const FloatM&				MeasureRange,
                             const FloatM&				ClampMaxValue,
                             const FloatM&				ClampMinValue);


		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM1D&				MeasureDelay,
							 const UnsignedM1D&				Average,
                             	   FloatM1D&				Result,
							 const FloatM1D&				SimulatedValue);

		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM1D&				Result,
							 const FloatM1D&				SimulatedValue);

		static void		Measure (const PinML&					Pins,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM1D&				Result,
							 const FloatM&					SimulatedValue);

		static void		Measure (const PinM&					Pin,
							 const MeasureMethodS&			MeasureMethod,
							 const OptimizationMethodS&		OptimizationMethod,
							 const VIConnectSequenceS&		Sequence,
							 const FloatS&					SettlingDelay,
							 const FloatM&					MeasureDelay,
							 const UnsignedM&				Average,
                             	   FloatM&					Result,
							 const FloatM&					SimulatedValue);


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



		static DCTESTInfoStruct	GetInfo	(const PinML& 	Pins); 


		static FloatM1D			GetLowLimits	(const PinML&	Pins);

		static FloatM			GetLowLimits	(const PinM&	Pin);


		static FloatM1D			GetHighLimits	(const PinML&	Pins);

		static FloatM			GetHighLimits	(const PinM&	Pin);
	};

	// Instance name to be used by the apps developer
	extern	UTL_DCTEST	DCTEST;     /* Instantiated class for "DCTEST.*" driver API calls */
}


#endif
