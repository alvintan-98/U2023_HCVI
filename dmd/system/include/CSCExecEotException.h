#pragma once
#ifndef INCLUDE_COMMON_CSCEXECEOTEXCEPTION1_H_HEADER_INCLUDED_C0D0522F
#define INCLUDE_COMMON_CSCEXECEOTEXCEPTION1_H_HEADER_INCLUDED_C0D0522F

#include "CException.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on

// *********************************************************************
// class 
//         CSCExecEotException
// Description
//         This is the Test executive EOT exception. It is the case when need
// jump to EOT. Like override fails, reset is pushed..
// This can not belong to FATAL, ERROR, or WARNING. It is a special case for
// changing the excution flow. 
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  if (testStatus & FAIL && !(overrideMode & testStatus)) {
//                      THROW(CSCExecEotException, "Override mode is off, stop
// on fail");
// 
//              
//               }
//               catch (CSCExecEotException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Message_T, e.getMessage());
//               }
// }
// 
// ********************************************************************
CSC_DEFINE_EXCEPTION(CSCExecEotException, CSCException)

// *********************************************************************
// class 
//         CSCExecStopException
// Description
//         This is the Test executive stop exception. It is the case when need
// terminate test program execution and return to prompt.
// This can not belong to FATAL, ERROR, or WARNING. It is a special case for
// changing the excution flow. 
// 
// ********************************************************************
CSC_DEFINE_EXCEPTION(CSCExecStopException, CSCException)

#endif /* INCLUDE_COMMON_CSCEXECEOTEXCEPTION1_H_HEADER_INCLUDED_C0D0522F */
