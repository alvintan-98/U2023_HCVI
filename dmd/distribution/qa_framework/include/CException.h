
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
//   $Workfile: CSCException.h $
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
//   Description: This is the base class for exception handle. All common 
//   method defined in the class. 
//
//-----------------------------------------------------------------------------

#ifndef CSCEXCEPTION_H
#define CSCEXCEPTION_H

#include <stdexcept>

#include <fstream>
#include <iostream>
#include <string>
#include <stdarg.h>
#include <map>
//#include "CSCAPIs.h"


///////////////////////////////////////////////////////////////////////////////
// Macros for credence exception throw
///////////////////////////////////////////////////////////////////////////////

// just throw the simple message. no formatter needed.
#define THROW(className, message) {className e(message);  e.setFile(__FILE__); \
           e.setLine(__LINE__);   \
         throw e;}
         
// throw the exception message need formatted.
#define THROW_FORMAT(e) { e.setFile(__FILE__); e.setLine(__LINE__); \
         throw e;}

const std::string LINKER_NAME = "Linker";
const std::string COMPILER_NAME = "Compiler";
const std::string TESTEXECUTIVE_NAME = "TestExec";

const std::string MESSAGE_FILE = "sys/userMessage.txt";

//##ModelId=3EBAEC830070
//##Documentation
//## *****************************************************************
//## Class 
//##           CSCException
//## Description:
//## This is base class for exception handle. It defines all major methods. All
//## derived exception class can directly use them. Mostly, the sub class only
//## need define the constructor to pass in the message and/or re-throw
//## exception object.
//## 
//## Example:
//## main() {
//##     CSCDebugMessage *msg = CSCDebugMessage::getInstance();
//##     try {
//##      //do something;
//##     }
//##     catch (CSCFatalException &e) {
//##         shutdown();
//##         msg->output(csc::Error_T, e.getMessage().c_str());
//##         exit(-1);
//##     }
//##     catch (CSCErrorException &e) {
//##         shutdown();
//##         msg->output(csc::Error_T, e.getMessage().c_str());
//##     }
//##     catch (std::exception &e) {
//##           string message; 
//##           CSCErrorTstExecInvalidFileNameException cscExp(message);
//##           cscExp.setStdExceptionMessage(e.what());
//##           // this is the message to interprete the stl exception.
//##           THROW_FORMAT(cscExp)
//##     }
//## 
//## *************************************************************************************
class CSCException : public std::exception
{
 public:
    //##ModelId=3EBAEC83010C
  CSCException(const std::string &message_in);

   //##ModelId=3F1C800C0261
  //##Documentation
  //## this is for user message only or internal message is same as user message.
  CSCException();
    //##ModelId=3EBAEC83010E
  ~CSCException() throw();
   //##ModelId=3F1336D80060
   //##Documentation
   //## *********************************************************************************
   //## Name
   //##          getMessage()
   //## Synopsis
   //##          std::string getMessage()
   //## Description
   //##          Get the messages. This will get user message and/or internal message.
   //## if the generate report flag is on, the internal message will be added in the 
   //## the returned message. If not, it only returns the user message. The generate
   //## report flag can be set at testexecutive command line- report on/off.
   //## 
   //## Example
   //## main() {
   //##       try {
   //##        // do something;
   //##           THROW( CSCTstExecInvalidKeyword, message);
   //##       }
   //##       catch (CSCErrorException &e) {
   //##            msg->output(csc::Error_T, e.getMessage().c_str());
   //##       }
   //## 
   //## *******************************************************************************
   virtual std::string getMessage();


   //##ModelId=3F1340650273
   //##Documentation
   //## ******************************************************************************
   //## Name
   //##         setFormattedMessage()
   //## Synopsis
   //##         void setFormattedMessage(...)
   //## Description
   //##         Set the formatted message. The format is defined in user message text 
   //## file. Caller need get the format, then pass it in with arguments. It will set
   //## the m_userMessage. 
   //## Example
   //##  main() {
   //##         try {
   //##         //do something;
   //##             string command;
   //##             
   //##             CSCErrorTstExecInvalidCommandException e();
   //##             e.setFormattedMessage(e.getFormat(), command);
   //##             THROW_FORMAT(e);
   //##         }
   //##         catch (CSCErrorTstExecException &e) {
   //##              msg->output(csc::Error_T,  e.getMessage().c_str());
   //##           
   //##         }
   //## **********************************************************************************
   void setFormattedMessage(const char *format, ...);

   //##ModelId=3F1C800C03B6
   //##Documentation
   //## ******************************************************************************
   //## Name
   //##         setStdExceptionMessage()
   //## Synopsis
   //##         void setStdExceptionMessage(...)
   //## Description
   //##         Get the formatted message. This message is generated by the
   //## format and the arguments. It returns one string.
   //## Example
   //##  main() {
   //##         try {
   //##         //do something;
   //##          throw range_error("Invalid range");   
   //##         }
   //##         catch (std::exception &stdExcept) {
   //##              CSCTstExecStdErrorException e;
   //##              e.setStdExceptionMessage(stdExcept.what());
   //##              THROW_FORMAT(e);
   //##           
   //##         }
   //## **********************************************************************************
   void setStdExceptionMessage(const char *msg);
   //##ModelId=3F1336EA0143
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##          getInternalMessage()
   //## Synopsis
   //##          std::string getInternalMessage()
   //## Description
   //##          Get the internal log message. This message is passed in when
   //## throw the exception. This is more system specific message. It also
   //## includes the file name and line number. User will not see it. One user
   //## message may corresponding multiple internal messages.The internal
   //## message has to be passed at the throw time.  There is no
   //## getInternalFormattedMessage() because the message has been built before
   //## the catch.
   //## 
   //## Example
   //## main() {
   //##        try {
   //##         // do something;
   //##         THROW (CSCErrorTstExecInvalidArgument, message);
   //##        }
   //##        catch (CSCErrorException &e) {
   //##               msg->output(csc::Error_T,  e.getInternalMessage().c_str());
   //##       }
   //## }
   //## **********************************************************************************
   //##  
   std::string getInternalMessage();
   //##ModelId=3F1C800D00A0
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##          getUserMessage()
   //## Synopsis
   //##          std::string getUserMessage()
   //## Description
   //##          Get the user message. This message is read from a text file which 
   //## includes all user messages. The classname for each exception is the identity
   //## for the message. So the class name has to unique. If the message need formatted,
   //## it has to be formatted before throw. Before at the catch time, not all 
   //## information will be avaliable. Caller need call 
   //##  e.setFormattedMessage(e.getFormat(), params). For some reason, if caller 
   //## likes to override the message in the text file, setFormattedMessage() takes 
   //## the priority. 
   //## 
   //## Example
   //## main() {
   //##        try {
   //##         // do something;
   //##         THROW( CSCErrorTstExecInvalidArgument, message);
   //##        }
   //##        catch (CSCErrorException &e) {
   //##               msg->output(csc::Error_T,  e.getUserMessage().c_str());
   //##       }
   //## }
   //## **********************************************************************************
   //##  

   std::string getUserMessage();

   //##ModelId=3F1C800D00DC
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##          getFormat()
   //## Synopsis
   //##          const char * getFormat()
   //## Description
   //##          Get the user message format. This is defined in the message text file.
   //## 
   //## Example
   //## main() {
   //##        try {
   //##         // do something;
   //##         UT_ErrorException e(internalMessage);
   //##         e.setFormattedMessage(e.getFormat(), arg);
   //##         THROW_FORMAT(e);
   //##        }
   //##        catch (CSCErrorException &e) {
   //##               msg->output(csc::Error_T, e.getMessage().c_str());
   //##       }
   //## }
   //## **********************************************************************************
   //##  

   const char * getFormat();

   // **********************************************************************************
   // Name
   //          appendInternalMessage()
   // Synopsis
   //          appendInternalMessage(std::string &msg)
   // Description
   //          Append the message to current internal message. This is for rethrow the same
   //   object and have the stack information.
   //
   // **********************************************************************************
   //

   //##ModelId=3F439BA10258
   void appendInternalMessage(const std::string &msg);

   // **********************************************************************************
   // Name
   //          addAPIName()
   // Synopsis
   //          addAPIName(std::string &API)
   // Description
   //          Add API name in front of the user message. This is for rethrow the same
   //   object and have the API information in it for user to debug.
   //
   // **********************************************************************************
   //
   //##ModelId=3F439BA102A9
   //   void addAPIName(const std::string &API);


   //##ModelId=3F1C800D0118
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##          setFile()
   //## Synopsis
   //##          std::string setFile(char const *file)
   //## Description
   //##          Set the file name for current exception. This will called in macro MACRO.
   //## 
   //## **********************************************************************************
   //##  
   
   void setFile(char const* file);

   //##ModelId=3F1C800D01F4
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##          setLine()
   //## Synopsis
   //##          std::string setLine(long line)
   //## Description
   //##          Set the line number for current exception. This will called in macro MACRO.
   //## 
   //## **********************************************************************************
   //##
   void setLine(long line);

   //##ModelId=3F13399E01A9
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##      getClassName()
   //## Synopsis
   //##      std::string getClassName()
   //## Description
   //##      Each derived exception class needs to define this method. Here is
   //## abstract method. The class name will be need to identify the message.
   //## 
   //## ***********************************************************************************
   virtual std::string getClassName() { return ("CSCException") ; } 

   //*********************************************************************************
   // Name
   //      removeAPIName
   // Synopsis
   //      void removeAPIName()
   // Description
   //      remove the API name in the user message. This is for compiler and linker
   // which is not using API calls. So when catching the exception, call removeAPIName,
   // then call getMessage() and output.
   //
   //**********************************************************************************
   //##ModelId=3FC292720224
   //   void removeAPIName();

   //*********************************************************************************
   // Name 
   //      setComponentName
   // Synopsis
   //      void setComponentName(std::string componentName)
   // Description
   //      Set the m_component for displaying message.
   //
   //**********************************************************************************
   //##ModelId=3FC292720242
   void setComponentName(std::string componentName);

   //##ModelId=416EF7CD0325
   std::string getComponentName() { return m_component; }

 protected:

	//##ModelId=3EBAEC8300FE
   //##Documentation
   //## To save the internal message.
    std::string m_internalMessage;
   //##ModelId=3F1C800C00A8
    //##Documentation
    //## To save the user message. This is used when need to format the message.
    std::string m_userMessage;
   //##ModelId=3F1C800C0117
    //##Documentation
    //## file name for the current exception. This is for internal message.
    std::string m_file;
   //##ModelId=3F1C800C017B
    //##Documentation
    //## line number for the current exception. This is for internal message.
    long m_line;

   //##ModelId=3F1C800C01E9
    std::string m_stdExceptionMessage;

   //##ModelId=3FC29272008A
    //    std::string m_APIName;

   //##ModelId=3FC292720170
    static std::string m_component;

    std::map<std::string, std::string> m_cache;

private:    
   //##ModelId=3F1C800D02DB
   //##Documentation
   //## **********************************************************************************
   //## Name
   //##      readMessageFile()
   //## Synopsis
   //##      std::string readMessageFile(std::string &className)
   //## Description
   //##      Read the user  message file to find the matched message. The className is
   //## the identifier for the message.
   //## 
   //## ***********************************************************************************
   std::string readMessageFile(std::string &className);

   //##ModelId=4075FBB10159
   //   CSCAPIs *m_APIs;

 };


#endif
