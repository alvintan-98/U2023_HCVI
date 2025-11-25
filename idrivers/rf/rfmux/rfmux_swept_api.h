/*
 * @file rfmux_swept_api.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          07/23/2023           Created, Only add swept specific API's into this file.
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
	// UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM2D
	{
		public:
            UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RF_PR_SWEPT_1PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
	{
		public:
            UTL_RFMUX_PR_SWEPT_1PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
	};
	
    //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_READ
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_READ : public Xfer_PROPERTY_FLOAT_PM2D
	{
		public:
            UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_READ(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_FLOAT_PM2D(property_id, description, xfrHlpr) {}
			void Read (const utl_IPinML& pins, FloatM2D& value);
	};

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	// UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_SETUP
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
	class UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML
	{
		public:
            UTL_RFMUX_PR_SWEPT_2PORT_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const XferPropInfo::Helper &xfrHlpr) : Xfer_PROPERTY_STRUCT_PINML(property_id, description, xfrHlpr) {}
			bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
			void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 
            PinML m_pins; //this is a storage of the forwardpin thats going to be used in the Read2PortVector data

	};	
}