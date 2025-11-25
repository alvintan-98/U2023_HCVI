
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     RFNH_CheckLib.cpp
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include "RFNH_Check.h"
#include "RFNH_Check_Timestamp.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
	taskFactory.Register<RFNH_Check /*diagnostic class*/>
		("RFNH_Check");	// String that associated with diagnostic class. 
							// This string appears in xml file in DCV_TEST_CLASS field.
	taskFactory.Register<RFNH_Check_Timestamp> ("RFNH_Check_Timestamp");
	return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
	return true;
}  

 
