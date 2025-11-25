/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

///////////////////////////////////////////////////////
//
//		EXAMPLE VI DCV CUSTOM DISPATCH
//
//	replace "dummy" below with the name of your driver
//
//	This class is only an example and should be modified 
//	and added to the driver being created
///////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "UTLPropertyPM1D.h"
#include "UTLViSupport.h"

using LTXC::DCVAPI::DcvTaskBase;

namespace dummy_VI {

class dummy_VI_DCV_CUSTOM_DISPATCH : public UTL_PROPERTY_STRUCT_PINML
{
public:
	dummy_VI_DCV_CUSTOM_DISPATCH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
	: UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) 
	{
		m_previousLibName = "";
		m_libHandle = 0;
		// set the LTXC_DUMMY_VI_DISPATCH_TRACE env variable
		// to enable debug output for this DISPATCH class
		m_dispatchTrace = ( getenv("LTXC_DUMMY_VI_DISPATCH_TRACE") !=NULL );
	}

	// Called when Unison needs to execute UTL_DCV_INIT_PARAMS, UTL_DCV_TASK_SETUP, 
	// UTL_DCV_TASK_EXECUTE, UTL_DCV_TASK_CLEANUP, UTL_DCV_UPDATE_CHAR_PARAMS actions
	// for the task specified in 'value' struct
	void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
private:
	std::string m_previousLibName;           // Will store previously opened lib full path
	void * m_libHandle;                      // Currently opened lib handle
	TaskFactory<DcvTaskBase> m_taskFactory;  // Factory of task classes
	bool m_dispatchTrace;                    // 

	void DebugPrint(const char *Message);
	bool OpenLibrary(const char * LibName, const char *hwType);
	void CloseLibrary();
	bool UpdateLibrary(const char * LibName, const char *hwType);
	std::string GetFirstHwTypeName(const char * hwTypeName);
	std::string &getInstallDir(const char *hwtype);
};

} // end of namespace dummy_VI
