// TestWizard.h : main header file for the TESTWIZARD application
//

#if !defined(AFX_TESTWIZARD_H__5F6AC1A5_05AD_11D4_9260_0050DA7B2038__INCLUDED_)
#define AFX_TESTWIZARD_H__5F6AC1A5_05AD_11D4_9260_0050DA7B2038__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CDriverWizardApp:
// See TestWizard.cpp for the implementation of this class
//

class CDriverWizardApp : public CWinApp
{
public:
	CDriverWizardApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDriverWizardApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDriverWizardApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTWIZARD_H__5F6AC1A5_05AD_11D4_9260_0050DA7B2038__INCLUDED_)
