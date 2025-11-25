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

/////////////////////////////////////////////////////////////////////
//
// This file contains API intended to test that we have no mess
// when physical driver library is loaded by ldopen() with RTLD_LOCAL
// flag and also as linked to diagnostic library.
//
/////////////////////////////////////////////////////////////////////

#include <iostream>
#include "vi_DiagApiTemplate.h"

int UTDiagApi_GlobalFunction(int iParam)
{
	std::cout<<"API test:  UTDiagApi_GlobalFunction(" << iParam << ") - success" <<std::endl;
	return iParam;
}

int UTDiagApi_Class::MemberFunc(int iParam)
{
    std::cout <<"API test:  UTDiagApi_Class::MemberFunc(" << iParam << ") - success" << std::endl;
    return iParam;
}

UTDiagApi_Class& UTDiagApi_Class::GetInstance()
{
	static UTDiagApi_Class utDiagApiobj;
	return utDiagApiobj;
}

// This variable is used to make sure we have no mess in internal variables
// when physical driver is loaded with dlopen() and as a result of being
// linked to diagnostics library.
//
// It is declared in physical driver (here).
//
// The variable is modified (incremented) from dummy_VI_READ_MEASURE_AVERAGE:Read()
// property call initiated from VI.ReadMeasureAverage() call from ExampleVIDiag::Execute().
//
// The value is printed then from example diagnostics library
// using UTDiagApi_PrintTotalMeasurementsDone() function directly.

int  g_ApiCheck_TotalMeasurmentsCounter = 0;


void UTDiagApi_PrintTotalMeasurementsDone()
{
	std::cout << "---------------------------------------------------------\n"
				 "API test:  Total number of measurements done in this task\n"
				 "           during whole current SMC+ session = " 
			  << g_ApiCheck_TotalMeasurmentsCounter << std::endl;
}

