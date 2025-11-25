#pragma once
// ******************************************************************
// Class
//      CSCFatalException
// Description
//      The fatal exception is the exception that can not recover. It needs
// quit test executive enironment.  When catch it, it needs shutdown the device
// and exit(-1).
// 
// *******************************************************************

#ifndef CSCFATAL_EXCEPTION_H
#define CSCFATAL_EXCEPTION_H

#include "CException.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on

class CSCFatalException : public CSCException
{
	virtual const char *getBaseName() const;
 public:
    CSCFatalException(const std::string &message_in="", const char *ename="CSCFatalException");
    CSCFatalException(const CSCFatalException&);
    virtual ~CSCFatalException() throw();
	virtual CSCException* duplicate();
	virtual void reThrow();

 private: // Disallow assignment.
	CSCFatalException &operator=(const CSCFatalException&);
};

#endif
