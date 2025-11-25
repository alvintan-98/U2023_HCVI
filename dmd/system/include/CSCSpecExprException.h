#pragma once
#ifndef INCLUDE_COMMON_CSCSPECEXPREXCEPTION1_H_HEADER_INCLUDED_C0D0522F
#define INCLUDE_COMMON_CSCSPECEXPREXCEPTION1_H_HEADER_INCLUDED_C0D0522F

#include "CErrorException.h"
#include "CWarningException.h"

// *********************************************************************
// class 
//         CSCErrorSpecExprInvalidOperand
// Description
//         This is the spec invalid operator the current data type.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  CSCErrorSpecExprInvalidOperand e("< operator is invalid for boolean type");
//                  e.setFormattedMessage(e.getFormat(), "<", "boolean");
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                    msg->output(csc::Message_T, e.getMessage());
//               }
// }
// 
// ********************************************************************

CSC_DEFINE_EXCEPTION(CSCErrorSpecExprInvalidOperand, CSCErrorException)

// *********************************************************************
// class 
//         CSCErrorSpecExprInvalidConversion
// Description
//         This is the spec invalid conversion in the current data type.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  CSCErrorSpecExprInvalidConversion e("< Invalid conversion int to boolean.");
//                
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                    msg->output(csc::Message_T, e.getMessage());
//               }
// }
// 
// ********************************************************************

CSC_DEFINE_EXCEPTION(CSCErrorSpecInvalidConversion, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorSpecInterpreterException, CSCErrorException)

// *********************************************************************
// class 
//         CSCErrorSpecDuplicateVar
// Description
//         This is the spec duplicate variable defined.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  CSCErrorSpecDuplicateVar e("Invalid conversion int to boolean.");
//                  e.setFormattedMessage(e.getFormat(), "sp1");
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                    msg->output(csc::Message_T, e.getMessage());
//               }
// }
// 
// ********************************************************************

CSC_DEFINE_EXCEPTION(CSCErrorDuplicateDefine, CSCErrorException)


// *********************************************************************
// class 
//         CSCErrorSpecInvalidValueType
// Description
//         This is the spec value type (MIN, MAX, MEAS) is not defined.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                  CSCErrorSpecInvalidValueType e("Invalid valid type MIN.");
//                  e.setFormattedMessage(e.getFormat(), "MIN");
//                  THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                    CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//                    msg->output(csc::Message_T, e.getMessage());
//               }
// }
// 
// ********************************************************************

CSC_DEFINE_EXCEPTION(CSCErrorSpecInvalidValueType, CSCErrorException)


// spec variable does not exist.
CSC_DEFINE_EXCEPTION(CSCErrorSpecSymbolNotExist, CSCErrorException)


// spec block/category name is invalid.
CSC_DEFINE_EXCEPTION(CSCErrorSpecInvalidName, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorSpecConflicDefines, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorSpecRecusiveDefines, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCWarningSameTimingBlockNameUsedInPatExec, CSCWarningException)


// conflic defines in same block.  For example HDVI/VIS, PAS can not defined
// in same block.
CSC_DEFINE_EXCEPTION(CSCErrorConflicDefines, CSCErrorException)


// selector can only be specified for final valiable, not intermediate
// valiable. For example, a = b + c. User can only set selector for variable
// a, not b and c. b and c always use Typical value.
//
CSC_DEFINE_EXCEPTION(CSCWarningInvalidSelector, CSCWarningException)

#endif
