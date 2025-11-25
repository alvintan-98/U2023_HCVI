#ifndef Win32Logger_h_included
#define Win32Logger_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       Win32Logger.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           12/7/2004
//
//  Author:         Armen Margaryan
//
//  Description:    
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/7/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Logger.h"

class Win32Logger : public Logger  
{
public:
	Win32Logger();
	virtual ~Win32Logger();

    void setRecieverWnd(HWND hwnd)
    {
        m_hwnd = hwnd;
    }
    
    void prepareToClose()
    {
        m_bClosing = true;
    }

protected:
    virtual bool output(prm& logData);

private:
    HWND  m_hwnd;
    FILE* m_hLogFile;
    bool m_bClosing;

};

#endif // #ifndef Win32Logger_h_included
