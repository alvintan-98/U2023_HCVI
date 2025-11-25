// dyLoadExe.h : main header file for the DYLOADEXE application
//

#if !defined(AFX_DYLOADEXE_H__0FCDC1B7_9552_422B_8305_11EB96D9E4AE__INCLUDED_)
#define AFX_DYLOADEXE_H__0FCDC1B7_9552_422B_8305_11EB96D9E4AE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CDyLoadExeApp:
// See dyLoadExe.cpp for the implementation of this class
//

class CDyLoadExeApp : public CWinApp
{
public:
	CDyLoadExeApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDyLoadExeApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CDyLoadExeApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DYLOADEXE_H__0FCDC1B7_9552_422B_8305_11EB96D9E4AE__INCLUDED_)
