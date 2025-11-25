#if !defined(AFX_CGEMKALOS_H__D548A570_8E8A_4396_9F39_E0F63F74BDCC__INCLUDED_)
#define AFX_CGEMKALOS_H__D548A570_8E8A_4396_9F39_E0F63F74BDCC__INCLUDED_

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemkalos.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           15/8/2004
//
//  Author:         Armen Margaryan
//
//  Description:    main header file for the CGEMKALOS application
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           15/8/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

#define MSG_TRASACTION_ACTIVE  "The previous operation has not completed!\n"\
							   "Please wait for the T3 timeout then repeat the operation."

/////////////////////////////////////////////////////////////////////////////
// cgemkalosApp:
// See cgemkalos.cpp for the implementation of this class
//

class cgemkalosApp : public CWinApp
{
public:
	cgemkalosApp();
    HACCEL m_haccel;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(cgemkalosApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(cgemkalosApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CGEMKALOS_H__D548A570_8E8A_4396_9F39_E0F63F74BDCC__INCLUDED_)
