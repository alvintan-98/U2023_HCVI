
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
#include "CWarningException.h"
#include "CFatalException.h"
#include "CSCGenericException.h"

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
class CSCErrorExecOutOfMemoryException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F18685402CA
   std::string getClassName() { return "CSCErrorExecOutOfMemoryException"; }

   //##ModelId=3F1868760032
   CSCErrorExecOutOfMemoryException() {};

   //##ModelId=3F1D7ED703AC
   CSCErrorExecOutOfMemoryException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidCommandException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F18663303B8
   std::string getClassName() { return "CSCErrorExecInvalidCommandException"; }
   //##ModelId=3F18676600C8
   CSCErrorExecInvalidCommandException() {};

   //##ModelId=3F1D7EC80184
   CSCErrorExecInvalidCommandException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorStdException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F33E01700A1
   std::string getClassName() { return "CSCErrorStdException"; }
   //##ModelId=3F33E01700AA
   CSCErrorStdException() {};

   //##ModelId=3F33E01700B4
   CSCErrorStdException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidArgsException : public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F3A8BB901AE
   std::string getClassName() { return "CSCErrorExecInvalidArgsException"; }
   //##ModelId=3F3A8BB901B7
   CSCErrorExecInvalidArgsException() {};

   //##ModelId=3F3A8BB901B8
   CSCErrorExecInvalidArgsException(const std::string &message):CSCErrorException(message) {};

};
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
class CSCErrorExecInvalidBinNumException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F3A8BB901C2
   std::string getClassName() { return "CSCErrorExecInvalidBinNumException"; }
   //##ModelId=3F3A8BB901C3
   CSCErrorExecInvalidBinNumException() {};

   //##ModelId=3F3A8BB901C4
   CSCErrorExecInvalidBinNumException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidCtrlFlagsException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F3AE597016A
   std::string getClassName() { return "CSCErrorExecInvalidCtrlFlagsException"; }
   //##ModelId=3F3AE5970173
   CSCErrorExecInvalidCtrlFlagsException() {};

   //##ModelId=3F3AE5970174
   CSCErrorExecInvalidCtrlFlagsException(const std::string &message):CSCErrorException(message) {};

};

// Invalid override mode. This flag is the subset of pause flag.
class CSCErrorExecInvalidOverrideMode: public CSCErrorException
{
   public:
      std::string getClassName() { return "CSCErrorExecInvalidOverrideMode"; }
      CSCErrorExecInvalidOverrideMode() {}
      CSCErrorExecInvalidOverrideMode(const std::string &message):CSCErrorException(message) {}
};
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
class CSCErrorExecInvalidNumArgsException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F3A8BB901FF
   std::string getClassName() { return "CSCErrorExecInvalidNumArgsException"; }
   //##ModelId=3F3A8BB90207
   CSCErrorExecInvalidNumArgsException() {};

   //##ModelId=3F3A8BB90208
   CSCErrorExecInvalidNumArgsException(const std::string &message):CSCErrorException(message) {};

};

// --------------------------------------------------------------------------
// class
//      CSCErrorExecInvalidSiteNumException 
// Description
//         This is the Test executive invalid control mode exception.
// Example
//         main ()
//         {
//              try {
//                 // do something
//                 CSCErrorExecInvalidSiteNumException("internal message");
//                 e.setFormattedMessage(e.getFormat(), getKeyword(), siteNum);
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
//##ModelId=3F3A8BB90095
class CSCErrorExecInvalidSiteNumException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F3A8BB90225
   std::string getClassName() { return "CSCErrorExecInvalidSiteNumException"; }
   //##ModelId=3F3A8BB90226
   CSCErrorExecInvalidSiteNumException() {};

   //##ModelId=3F3A8BB90227
   CSCErrorExecInvalidSiteNumException(const std::string & message):CSCErrorException(message) {};

};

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
class CSCErrorExecDlopenException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B015A
   std::string getClassName() { return "CSCErrorExecDlopenException"; }
   
   //##ModelId=3F45709B0163
   CSCErrorExecDlopenException() {};

   //##ModelId=3F45709B0164
   CSCErrorExecDlopenException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecDlsymException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B0179
   std::string getClassName() { return "CSCErrorExecDlsymException"; }
   
   //##ModelId=3F45709B0182
   CSCErrorExecDlsymException() {};

   //##ModelId=3F45709B0183
   CSCErrorExecDlsymException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecLibraryNotLoadException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B01E7
   std::string getClassName() { return "CSCErrorExecLibraryNotLoadException"; }
   
   //##ModelId=3F45709B01F0
   CSCErrorExecLibraryNotLoadException() {};

   //##ModelId=3F45709B01F1
   CSCErrorExecLibraryNotLoadException(const std::string &message):CSCErrorException(message) {};

};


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
class CSCErrorExecSiteNotEnabledException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B020E
   std::string getClassName() { return "CSCErrorExecSiteNotEnabledException"; }
   
   //##ModelId=3F45709B020F
   CSCErrorExecSiteNotEnabledException() {};

   //##ModelId=3F45709B0218
   CSCErrorExecSiteNotEnabledException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecJobNotLoadException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F720A3A0293
   std::string getClassName() { return "CSCErrorExecJobNotLoadException"; }
   
   //##ModelId=3F720A3A029C
   CSCErrorExecJobNotLoadException() {};

   //##ModelId=3F720A3A029D
   CSCErrorExecJobNotLoadException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecCmdNotAllowedException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F8441EE0312
   std::string getClassName() { return "CSCErrorExecCmdNotAllowedException"; }

   //##ModelId=3F8441EE031B
   CSCErrorExecCmdNotAllowedException() {};

   //##ModelId=3F8441EE031C
   CSCErrorExecCmdNotAllowedException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidPauseAPIException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   //##ModelId=3F45709B01C9
   std::string getClassName() { return "CSCErrorExecInvalidPauseAPIException"; }
   
   //##ModelId=3F45709B01D2
   CSCErrorExecInvalidPauseAPIException() {};
   
   //##ModelId=3F45709B01D3
   CSCErrorExecInvalidPauseAPIException(const std::string& message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidAddCmdException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   
   //##ModelId=3F8441EE0339
   std::string getClassName() { return "CSCErrorExecInvalidAddCmdException"; }

   
   //##ModelId=3F8441EE033A
   CSCErrorExecInvalidAddCmdException() {};

   
   //##ModelId=3F8441EE033B
   CSCErrorExecInvalidAddCmdException(const std::string &message):CSCErrorException(message) {};

};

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
class CSCErrorExecInvalidFileSuffixException: public CSCErrorException
{
 public:
   //##Documentation
   //## ***************************************************
   //## Name
   //##    getClassName()
   //## Synopsis
   //##    std::string getClassName()
   //## Description:
   //##     Return the class name.
   //## ****************************************************
   
   //##ModelId=3F8441EE0362
   std::string getClassName() { return "CSCErrorExecInvalidFileSuffixException"; }

   
   //##ModelId=3F8441EE036B
   CSCErrorExecInvalidFileSuffixException() {};

   
   //##ModelId=3F8441EE036C
   CSCErrorExecInvalidFileSuffixException(const std::string &message):CSCErrorException(message) {};

};

//##ModelId=40214A1A03D0
class CSCErrorExecInvalidPauseCmdException: public CSCErrorException
{
 public:
    //##Documentation
    //## ***************************************************
    //## Name
    //##    getClassName()
    //## Synopsis
    //##    std::string getClassName()
    //## Description:
    //##     Return the class name.
    //## ****************************************************

    //##ModelId=40214A1C03C0
   std::string getClassName() { return "CSCErrorExecInvalidPauseCmdException"; }
   //##ModelId=40214A1C03C9
    CSCErrorExecInvalidPauseCmdException () {};
   //##ModelId=40214A1C03CA
    CSCErrorExecInvalidPauseCmdException(const std::string &message):CSCErrorException(message) {};
};

class CSCErrorExecSiteIsEOSException: public CSCErrorException
{
 public:
    //##Documentation
    //## ***************************************************
    //## Name
    //##    getClassName()
    //## Synopsis
    //##    std::string getClassName()
    //## Description:
    //##     Return the class name.
    //## ****************************************************

   std::string getClassName() { return "CSCErrorExecSiteIsEOSException"; }
    CSCErrorExecSiteIsEOSException () {};
   //##ModelId=40214A1C03CA
    CSCErrorExecSiteIsEOSException(const std::string &message):CSCErrorException(message) {};
};


class CSCErrorResourceLockException: public CSCErrorException
{
 public:
    //##Documentation
    //## ***************************************************
    //## Name
    //##    getClassName()
    //## Synopsis
    //##    std::string getClassName()
    //## Description:
    //##     Return the class name.
    //## ****************************************************

    //##ModelId=40C4F19202DD
   std::string getClassName() { return "CSCErrorResourceLockException"; }
   //##ModelId=40C4F19600C9
    CSCErrorResourceLockException () {};
   //##ModelId=40C4F19600D1
    CSCErrorResourceLockException(const std::string &message):CSCErrorException(message) {};
};

#endif /* INCLUDE_COMMON_CSCTSTEXECEXCEPTION_H_HEADER_INCLUDED_C0E7ECCB */



