#ifndef cgemK3_h_included
#define cgemK3_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       cgemK3.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemK3 application class.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"

class cgemK3App : public CWinApp
{
public:
	cgemK3App();
	virtual BOOL InitInstance();
    virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);
	DECLARE_MESSAGE_MAP()
private:
    HACCEL m_haccel;
};

extern cgemK3App theApp;

#endif // #ifndef cgemK3_h_included