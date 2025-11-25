#pragma once
//****************************************************************************
//
//   Revision Information:
//
//   $Revision: 7 $
//   $Date: 07/19/03 3:25p $
//   $Author: Hsun $
//
//****************************************************************************
//
//   $Workfile: CSCTstExecException.h $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2003
//
//   Version:        1.0
//
//   Date:           07/19/03
//
//   Author:         Hong Sun
//
//   Description: This is the file includes all testexecutive exception
//   class defined. There is no .cpp file. All function is inline. Only 
//   need define the constructors and getClassName().
//
//-----------------------------------------------------------------------------

//##ModelId=3F18678902D0
#ifndef INCLUDE_COMMON_CSCTSTEXECEXCEPTION_H_HEADER_INCLUDED_C0E7ECCB
#define INCLUDE_COMMON_CSCTSTEXECEXCEPTION_H_HEADER_INCLUDED_C0E7ECCB
#include "CErrorException.h"

//##Documentation
//## ******************************************************************
//## class
//##        CSCErrorExecOutOfMemoryException
//## Description
//##       Run out of memory exception. This will be threw by new. 
//## And stdexception will catch it. Here is rethrow to credence exception, so
//## user will see the friendly message. This will be used when std throw
//## exception from new. And re-throw to this exception.
//## Example
//##      main()
//##      {
//##          try {
//##               new CSCTstExecCmd;
//##               // do something.
//##           }
//##           catch  (std::exception &stdE) {
//##                  CSCErrorExecOutOfMemoryException e();
//##                  e.setStdExceptionMessage(stdE.what());
//##                  THROW_FORMAT(e);
//##          }
//## }
//## 
//## ********************************************************************
CSC_DEFINE_EXCEPTION(CSCErrorExecOutOfMemoryException, CSCErrorException)


//##Documentation
//## *********************************************************************
//## class 
//##         CSCErrorExecInvalidCommandException
//## Description
//##         This is the Test executive invalid command exception. It needs
//## pass the command in the message.
//## Example
//##         main ()
//##         {
//##              try {
//##                 // do something
//##                  std::string command;
//## 
//##                  CSCErrorExecInvalidCommandException e();
//##                  e.setFormattedMessage(e.getFormat(), command);
//##                  THROW_FORMAT(e);
//##               }
//##               catch (CSCErrorException &e) {
//##                         CSCOutputImpl *msg =
//## CSCOutputImpl::getInstance();
//##                         msg->output(csc::Error_T, e.getMessage());
//##               }
//## }
//## 
//## ********************************************************************
//##ModelId=3F18651601D9
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidCommandException, CSCErrorException)


// --------------------------------------------------------------------------
// class
//         CSCErrorStdException
// Description
//         This is the Test executive invalid command exception. It needs
// pass the command in the message.
// Example
//         main ()
//         {
//              try {
//                 // do something
//               }
//               catch (CSCErrorStdException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
// --------------------------------------------------------------------------
//##ModelId=3F33E016038D
CSC_DEFINE_EXCEPTION(CSCErrorStdException, CSCErrorException)


// --------------------------------------------------------------------------
// class
//         CSCErrorExecInvalidArgsException
// Description
//         This is the Test executive invalid arguments exception. It needs
// pass the command usage.
// Example
//         main () 
//         {
//              try {
//                 // do something
//                 CSCErrorExecInvalidArgsException e("CSCTstExecBin::3 args needed");
//                 e.setFormattedMessage(e.getFormat(), getUsage());
//                 THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }  
// }                
//                  
// --------------------------------------------------------------------------
//##ModelId=3F3A8BB90008
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidArgsException, CSCErrorException)

// --------------------------------------------------------------------------
// class
//        CSCErrorExecInvalidBinNumException 
// Description
//         This is the Test executive invalid bin number exception. It needs
// pass the bin type(soft/hard) , bin number and valid range.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                 CSCErrorExecInvalidBinNumException e("CSCTstExecBin::invalid bin num");
//                 e.setFormattedMessage(e.getFormat(), bin, "hard", 1, KMAX_HARDBIN);
//                 THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
//
// --------------------------------------------------------------------------
//##ModelId=3F3A8BB90044
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidBinNumException, CSCErrorException)


// --------------------------------------------------------------------------
// class
//       CSCErrorExecInvalidCtrlFlagsException 
// Description
//         This is the Test executive invalid control mode exception. 
// Example
//         main ()
//         {
//              try {
//                 // do something
//                 THROW(CSCErrorExecInvalidCtrlFlagsException, "internal message");
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
//
// --------------------------------------------------------------------------
//##ModelId=3F3AE5970014
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidCtrlFlagsException, CSCErrorException)


// Invalid override mode. This flag is the subset of pause flag.
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidOverrideMode, CSCErrorException)

// --------------------------------------------------------------------------
// class
//       CSCErrorExecInvalidNumArgsException
// Description
//         This is the Test executive invalid control mode exception.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                 CSCErrorExecInvalidNumArgsException e("internal message");
//                 e.setFormattedMessage(e.getFormat(), getKeyword(),arg);
//                 THROW_FORMAT(e);
//               }
//               catch (CSCErrorException &e) {
//                         CSCOutputImpl *msg =
// CSCOutputImpl::getInstance();
//                         msg->output(csc::Error_T, e.getMessage());
//               }
// }
//
// --------------------------------------------------------------------------
//##ModelId=3F3A8BB90076
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidNumArgsException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecDlopenException
// 
// DESCRIPTIONS
//
//      The exception is for dlopen error excpetion
//
// EXAMPLES
//       
// --------------------------------------------------------------------------
//##ModelId=3F45709A0366
CSC_DEFINE_EXCEPTION(CSCErrorExecDlopenException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecDlsymException
// 
// DESCRIPTIONS
//
//      The exception is for dlsym error excpetion
//
// EXAMPLES
//       
// --------------------------------------------------------------------------
//##ModelId=3F45709A0389
CSC_DEFINE_EXCEPTION(CSCErrorExecDlsymException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecLibraryNotLoadException
// 
// DESCRIPTIONS
//
//      The exception is happened when detach a library which
//      is not loaded yet.
//
// EXAMPLES
//       
// --------------------------------------------------------------------------
//##ModelId=3F45709A03D9
CSC_DEFINE_EXCEPTION(CSCErrorExecLibraryNotLoadException, CSCErrorException)



// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecSiteNotEnabledException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if the site is not enabled first
//      before it sets to active/inactive
//
// EXAMPLES
//       
// --------------------------------------------------------------------------
//##ModelId=3F45709B000F
CSC_DEFINE_EXCEPTION(CSCErrorExecSiteNotEnabledException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecJobNotLoadException
// 
// DESCRIPTIONS
//
//      The exception will be thrown if no job file is loaded
//
// EXAMPLES
//       
// --------------------------------------------------------------------------
//##ModelId=3F720A3A003A
CSC_DEFINE_EXCEPTION(CSCErrorExecJobNotLoadException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecCmdNotAllowedException
//
// DESCRIPTIONS
//
//      The exception is for commands that are not allowed in current context.
//
// EXAMPLES
//      try {
//         CSCErrorExecCmdNotAllowedException e("CSCTstExecRetest::execute() - invalid test defined.");
//         e.setFormattedMessage(e.getFormat(), "Retest", "Pause");
//         THROW_FORMAT(e);
//      }
//      catch (CSCErrorException &e) {
//         CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//         msg->output(csc::Error_T, e.getMessage());
//      }
//
// --------------------------------------------------------------------------

//##ModelId=3F8441EE00A5
CSC_DEFINE_EXCEPTION(CSCErrorExecCmdNotAllowedException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//      
//      CSCErrorExecInvalidPauseAPIException
// 
// DESCRIPTIONS
//      
//      The exception is for API can not be paused.
// 
// EXAMPLES
//      main()
//          try {
//                CSCErrorExecInvalidPauseAPIException e("CSCTstExecPauseOnAPIName::execute-Invalid API name");
//                e.setFormattedMessage(e.getFormat(), "cscExec->log->setMode");
//                THROW_FORMAT(e);
//               }
//          catch (CSCErrorException &e) {
//               CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//               msg->output(csc::Error_T, e.getMessage());
//          }
//
// 
// --------------------------------------------------------------------------
//##ModelId=3F45709A03BB
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidPauseAPIException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecInvalidAddCmdException
//
// DESCRIPTIONS
//
//      The exception is for adding a command. This command either is null pointer or 
// It is already exist.
//
// EXAMPLES
//      main()
//          try {
//                CSCErrorExecInvalidAddCmdException e("CSCTstExecCmdManager::addCmd - NULL pointer");
//                e.setFormattedMessage(e.getFormat(), "The command is NULL pointer");
//                THROW_FORMAT(e);
//               }
//          catch (CSCErrorException &e) {
//               CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//               msg->output(csc::Error_T, e.getMessage());
//          }
//
//
// --------------------------------------------------------------------------

//##ModelId=3F8441EE00CC
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidAddCmdException, CSCErrorException)


// --------------------------------------------------------------------------
// CLASS
//
//      CSCErrorExecInvalidFileSuffixException
//
// DESCRIPTIONS
//
//      The exception is for load command if the file suffix is not right.
// Load <my.job> , load prog <my.so>. The suffix is fixed.
//
// EXAMPLES
//      main()
//          try {
//                CSCErrorExecInvalidFileSuffixException e(CSCTstExecLoad::checkValid-Invalid args");
//                e.setFormattedMessage(e.getFormat(), getKeyword().c_str(), suffix.c_str());
//                THROW_FORMAT(e);
//               }
//          catch (CSCErrorException &e) {
//               CSCOutputImpl *msg = CSCOutputImpl::getInstance();
//               msg->output(csc::Error_T, e.getMessage());
//          }
//
//
// --------------------------------------------------------------------------

//##ModelId=3F8441EE00FE
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidFileSuffixException, CSCErrorException)


//##ModelId=40214A1A03D0
CSC_DEFINE_EXCEPTION(CSCErrorExecInvalidPauseCmdException, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorExecSiteIsEOSException, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorAPGVarNotFound, CSCErrorException)


CSC_DEFINE_EXCEPTION(CSCErrorUramLimitException, CSCErrorException)



#endif /* INCLUDE_COMMON_CSCTSTEXECEXCEPTION_H_HEADER_INCLUDED_C0E7ECCB */



