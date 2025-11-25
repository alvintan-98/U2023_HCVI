// TestINF.h : main header file for the TESTINF application
//

#if !defined(AFX_TESTINF_H__29BDF08F_1F9C_4AEB_8984_FAA666E66F76__INCLUDED_)
#define AFX_TESTINF_H__29BDF08F_1F9C_4AEB_8984_FAA666E66F76__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CTestINFApp:
// See TestINF.cpp for the implementation of this class
//

class CTestINFApp : public CWinApp
{
public:
	CTestINFApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CTestINFApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CTestINFApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTINF_H__29BDF08F_1F9C_4AEB_8984_FAA666E66F76__INCLUDED_)
