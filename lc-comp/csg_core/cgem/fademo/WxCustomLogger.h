#ifndef ConLogger_h_included
#define ConLogger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       WxCustomLogger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    WxCustomLogger class represent a logger for wxWidgets 
//                  GUI applications
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012
//  Author:         Hakob Nalbandyan
//  Comment:        Updated output() function to call postLogSMLMsg() function also
//                  Added postLogSMLMsg() function to support logging out in SML format
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Logger.h"
#include "WxMsg.h"
#include <algorithm>

/**
* WxCustomLogger class represent a logger for wxWidgets GUI applications
*/
class WxCustomLogger : public Logger  
{
public:
    
    /**
    * Constructor
    */
	WxCustomLogger();
    
    /**
    * Destructor
    */
	virtual ~WxCustomLogger();

protected:
    virtual bool output(prm& logData);
private:
	bool postLogMsg(prm& logData);
	bool postLogSMLMsg(prm& logData);
	wxFrame* m_pFrame;
    FILE* m_hLogFile;

};

#endif // #ifndef ConLogger_h_included
