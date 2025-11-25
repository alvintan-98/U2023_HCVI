// read_bim.h : main header file for the READ_BIM application
//

#if !defined(AFX_READ_BIM_H__083EFA82_B558_453B_BE02_2D13500009B0__INCLUDED_)
#define AFX_READ_BIM_H__083EFA82_B558_453B_BE02_2D13500009B0__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

#include "ecr_viewer.h"
/////////////////////////////////////////////////////////////////////////////
// CRead_bimApp:
// See read_bim.cpp for the implementation of this class
//

class CRead_bimApp : public CWinApp
{
private:
public:
	CRead_bimApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CRead_bimApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CRead_bimApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_READ_BIM_H__083EFA82_B558_453B_BE02_2D13500009B0__INCLUDED_)
