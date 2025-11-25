#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
namespace UTL
{
    class UTL_DSP_WAVEFORM;
}

#include "dev/UTLXferProperty.h"
#include "dev/UTLRFSupport.h"

namespace mmWave_HMM
{
    //--------------------------------------------------------------------------------------------------------------------------------------------------
	// Called via RF.SetMeasureUser(pinml, ...) 
	//   RFSetupManager contains Setup pinMl pins must be part of the RF_SETUP_MEASURE
	class UTL_HMM_PR_USER_MEASURE_SETUP : public Xfer_PROPERTY_STRUCT_PINML {
        RF_IF_PATH m_if_path;
	public:
	    UTL_HMM_PR_USER_MEASURE_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description, const UTL::XferPropInfo::Helper&);
		bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
		void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
	};
}