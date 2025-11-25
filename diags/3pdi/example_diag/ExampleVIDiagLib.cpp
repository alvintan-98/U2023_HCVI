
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
/// \file     ExampleVIDiagLib.cpp
/// \brief    Example code of OnLibraryLoad and OnLibraryUnload
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include "ExampleVIDiag.h"
#include "dev/TaskFactory.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
	taskFactory.Register<ExampleVIDiag /*diagnostic class*/>
		("ExampleVIDiag");	// String that associated with diagnostic class. 
							// This string appears in xml file in DCV_TEST_CLASS field.
	return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
	return true;
}
