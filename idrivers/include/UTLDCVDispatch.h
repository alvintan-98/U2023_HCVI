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
//		UTL DCV DISPATCH
//
//	The internal standard DCV dispatcher class
///////////////////////////////////////////////////////

#pragma once

#include "dev/DcvTaskBase.h"
#include "UTLProperty.h"

using LTXC::DCVAPI::DcvTaskBase;

namespace UTL {

class UTL_DCV_DISPATCH
{

public:
	static UTL_DCV_DISPATCH* GetInstance();
	// Used to call UTL_DCV_INIT_PARAMS, UTL_DCV_TASK_SETUP, UTL_DCV_TASK_EXECUTE, 
	// UTL_DCV_TASK_CLEANUP, UTL_DCV_UPDATE_CHAR_PARAMS actions
	LTXC::DCVAPI::DiagStatus Dispatch (const utl_IPinML& pins, UTL_DISPATCH_ACTION Action, const char* LibName, const char* TaskName, const char* HardwareType);
	void CloseLibrary();  //163665

	// find diagnostic DLL file in the standard locations. Returns
	// an empty string if the file is not found.
	std::string FindLib(std::string const &fileName, std::string const &hwTypes);


private:
	UTL_DCV_DISPATCH () 
	{
		m_previousLibName = "";
		m_libHandle = 0;
		// set the LTXC_UTL_DISPATCH_TRACE env variable
		// to enable debug output for this DISPATCH class
		m_dispatchTrace = ( getenv("LTXC_UTL_DISPATCH_TRACE") !=NULL );
	}

	//copy constructor and assigment operator are all private to ensure that the 
	//only one instance of the singleton class can be created.
	UTL_DCV_DISPATCH(const UTL_DCV_DISPATCH&);
	UTL_DCV_DISPATCH& operator = (const UTL_DCV_DISPATCH&);

private:
	static UTL_DCV_DISPATCH* m_instance;
	std::string m_previousLibName;          // Will store previously opened lib full path
	void * m_libHandle;                     // Currently opened lib handle
	TaskFactory<DcvTaskBase> m_taskFactory;     // Factory of task classes
	bool m_dispatchTrace;

	void DebugPrint(const char *Message);
	bool OpenLibrary(const char * LibName, const char *hwType);
	bool UpdateLibrary(const char * LibName, const char *hwType);

	std::string GetFirstHwTypeName(const char * hwTypeName);

	std::string &getInstallDir(const char *hwtype);

	// find diagnostic DLL file in the given path. Returns
	// an empty string if the file is not found. Path can be
	// multiple directories separated by colons.
	std::string FindLibInPath (std::string path, std::string libName);
};

} // end of UTL
