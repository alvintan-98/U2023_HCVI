/*
 * @file rfmux_noise_api.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2022, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          05/23/2023           Created, Only add noise specific API's into this file.
 *
 */

#pragma once
#include "rfmux_driver.h" // first include to assure can build standalone
#include "UTLPropertyPM1D.h"
#include "UTLPropertyPM2D.h"
#include "UTLPropertyS.h"
#include "UTLRFSupport.h" // requires include UTLWaveformManager.h first
#include "UTLXferProperty.h"

namespace RFMUX
{
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_SOURCE_NOISE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_SOURCE_NOISE_SETUP : public Xfer_PROPERTY_FLOAT_PM1D
	{
		public:
            UTL_RFMUX_PR_SOURCE_NOISE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_FLOAT_PM1D (property_id, description, xfrHlpr, max_chans, 0.0) {}
			void GetConstraints(double& mini, double& maxi) const;
			void Write(const utl_IPinML& pins, const FloatM1D& frequency);
			double GetNoiseSourceDSACalfactor (const int port, const double freq);
			void SetNoiseSourcePath(const utl_IPinML& pins, const FloatM1D& frequency);
	};
	
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_NOISE_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    class UTL_RFMUX_PR_NOISE_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM2D
	{
		public:
            UTL_RFMUX_PR_NOISE_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
			//FloatM2D m_td_data;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_NOISE_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_NOISE_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
	{
		public:
            UTL_RFMUX_PR_NOISE_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
			//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
			//PinML m_pins;
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_NOISE_SOURCE
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_NOISE_SOURCE : public Xfer_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE>
	{
		public:
			UTL_RFMUX_PR_NOISE_SOURCE(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr, int max_chans) : Xfer_PROPERTY_ENUM_PM1D<RF_NOISE_SOURCE> (property_id, description, xfrHlpr, max_chans, RF_NOISE_OFF)
			{
			}
			void Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise);
	};


}