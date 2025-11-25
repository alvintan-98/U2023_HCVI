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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Logger.h"
#include "WxMsg.h"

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
	wxFrame* m_pFrame;
    FILE* m_hLogFile;

};

#endif // #ifndef ConLogger_h_included
