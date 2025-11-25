//################################################################################
//
//   Copyright (C) LTX 1999.  All rights reserved.
//
//   File:  isDatalogOn.cxx
//
//   Created:  Buddy Pfeifer
//
//   Purpose:  UserFunction file isDatalogOn.
//             Returns TRUE, if (evc_RunTime::GetDatalogState() == EVC_DATALOG_ON)
//             otherwise returns FALSE.
//
//   History:
//      7-21-93  -JFA-  Modified all Test Method functions to start with EVt_.
//
//################################################################################

                                                                                           
#include "isDatalogOn.hxx"
#include "isDatalogOn.mid"

//EV_SCCS_STRINGS(SCCS_isDatalogOn_CXX, "@(#) 4/1/94 8.3 isDatalogOn.cxx LTX");


//################################################################# Execute
//#                                                                       #
//#  This is the actual main Userfunction, where execution starts.        #
//#                                                                       #
//#########################################################################
boolean isDatalogOn::Execute(void)
{

    return(EVt_DATALOG_ON);
}


//############################################################# CompileDate
//#                                                                       #
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#                                                                       #
//#########################################################################
#ifndef __DATE__
#define __DATE__ "NoDate"
#endif
#ifndef __TIME__
#define __TIME__ "NoTime"
#endif

const char* isDatalogOn::CompileDate()  
{

	return __DATE__ " " __TIME__;
} // End of isDatalogOn::Execute::CompileDate
