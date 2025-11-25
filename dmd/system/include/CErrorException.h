#pragma once
// ***********************************************************************
// Class
//     CSCErrorException
// Description
//     This is an error base class. This is an error base class. Items in this class must be caught,
// the device must be shut down, and the test executive must be restarted.
// **********************************************************************

#ifndef CSCERROR_EXCEPTION_H
#define CSCERROR_EXCEPTION_H

#include "CException.h"
#include <fstream> // For printf, scanf definitions, many files are dependent on

class CSCErrorException : public CSCException
{
	const char *getBaseName() const;
 public:
    CSCErrorException(const std::string &message_in="", const char *ename="CSCErrorException");
    CSCErrorException(const CSCErrorException&);
    virtual ~CSCErrorException() throw();
	virtual CSCException* duplicate();
	virtual void reThrow();

 private: // Disallow assignment 
	CSCErrorException &operator=(const CSCErrorException&);
};

#endif
