#ifndef ConLogger_h_included
#define ConLogger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ConLogger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           10/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Console logger.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           10/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Logger.h"

class ConLogger : public Logger  
{
public:
	explicit ConLogger(const char* pszLogFileName);
	virtual ~ConLogger();

protected:
    virtual bool output(prm& logData);

private:

	void setOutputColor(long lColorAttrib);
	void selectColor(LogType lt);

    FILE* m_hLogFile;
};

#endif // #ifndef ConLogger_h_included

