// dlltest.h : main header file for the DLLTEST application
//

#if !defined(AFX_DLLTEST_H__27365FC7_FC19_11D3_A935_0090271C6ABE__INCLUDED_)
#define AFX_DLLTEST_H__27365FC7_FC19_11D3_A935_0090271C6ABE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CDlltestApp:
// See dlltest.cpp for the implementation of this class
//

class CDlltestApp : public CWinApp
{
public:
	CDlltestApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlltestApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDlltestApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLLTEST_H__27365FC7_FC19_11D3_A935_0090271C6ABE__INCLUDED_)
