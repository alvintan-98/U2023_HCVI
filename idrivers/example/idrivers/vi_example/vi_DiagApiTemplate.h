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

#pragma once

// A global function 
int UTDiagApi_GlobalFunction(int iParam);

// A class
class UTDiagApi_Class
{
// The constructor, copy constructor and assignment operator are all private 
// to ensure that the programmer using the singleton class can only create
// a single instance of the class using only the GetInstance() function. 
private:
	UTDiagApi_Class() {}
	UTDiagApi_Class(const UTDiagApi_Class&);
	UTDiagApi_Class& operator=(const UTDiagApi_Class&);
public:

	static UTDiagApi_Class& GetInstance();
	int MemberFunc(int);

};


// Print the value of g_ApiCheck_TotalMeasurmentsCounter global variable
// declared and modified in physical driver example to test that we have 
// no mess in internal variables when physical driver is loaded with dlopen()
// and as a result of being linked to the diagnostics library.
void UTDiagApi_PrintTotalMeasurementsDone();
