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
//   Subclassed from Cosmos BaseException to work coherently with the 
//    LTXC::CosmLib threading environment.
//
//-----------------------------------------------------------------------------

#ifndef CSCEXCEPTION_H
#define CSCEXCEPTION_H

#include "cosmlib/exception/BaseException.h"

//#include <stdexcept>
//#include <iostream>
//#include <string>
//#include <stdarg.h>
//#include <map>
//#include "CSCAPIs.h"

///////////////////////////////////////////////////////////////////////////////
// Macros for credence exception throw
///////////////////////////////////////////////////////////////////////////////

// just throw the simple message. no formatter needed.
#define THROW(className, message) {className e(message); e.setWhere(__FILE__, __LINE__);				 \
         throw e;}
         
// throw the exception message need formatted.
#define THROW_FORMAT(e) { e.setWhere(__FILE__, __LINE__);	\
         throw e;}

const std::string LINKER_NAME = "Linker";
const std::string COMPILER_NAME = "Compiler";
const std::string TESTEXECUTIVE_NAME = "TestExec";

const std::string MESSAGE_FILE = "sys/userMessage.txt";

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
//##     CSCException::clearException(); // Clear OS related exception state / blocks.
//## 
//## *************************************************************************************
class CSCException : public LTXC::Cosmos::BaseException
{
 public:
	CSCException(const std::string &message_in="", const char *ename="CSCException");
	CSCException(const CSCException&);
	virtual ~CSCException() throw();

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
	virtual const std::string &getMessage() const;
	virtual const char* what() const throw();

	//## ******************************************************************************
	//##Documentation
	// ClassName used to look up message format from external message file.
	virtual bool getClassName() { return false; } 
	// Returns format string (printf style) based on className, to be used in setFormattedString message.
	const char * getFormat() const;

	//## Sets userMessage content using printf style argv list.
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
	void setFormattedMessage(const char *format, ...);

	// Set File / Line# to describe where exception occured at.
	void setWhere(char const* file, signed int line);

	// Internal message from given construction string.  Include file:line# info when available.
	std::string getInternalMessage() const;

	//----------------------------------------------
	// Threading support interface: 
	//  Provide a thread-crossing interface to allow rethrowing of the exception.
	virtual CSCException *duplicate();
	virtual void reThrow();

 protected:
	virtual const char *getBaseName() const; // Prepended name for getMessage return string.

 private: // Our data is in the Cosmos::BaseException.ExceptionData class.

	void _buildMessage() const;

 private: // Disallow assignment.
	CSCException &operator=(const CSCException&);
 };

//====================================================================================
// Build derived exceptions with macro to assure they properly support threadCrossing.
#define CSC_DEFINE_EXCEPTION(derivedClass,baseClass) \
	class derivedClass: public baseClass			 \
	{ \
	public: \
	    derivedClass(const std::string &msg="", const char *ename="CSCMacroGen") : baseClass(msg, #derivedClass) { \
		}																\
		derivedClass(const derivedClass &d) : baseClass(d) {} \
		virtual ~derivedClass() throw() {} \
		virtual CSCException* duplicate() { return new derivedClass(*this); } \
		virtual void reThrow() { startException(); throw *this; } /* throw DERIVED exception */ \
	private: \
		derivedClass &operator=(const derivedClass&); \
	};

#endif
