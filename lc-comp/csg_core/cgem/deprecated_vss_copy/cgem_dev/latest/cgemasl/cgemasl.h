// cgemasl.h : main header file for the CGEMASL application
//

#if !defined(AFX_CGEMASL_H__1B7A48E9_3043_41A4_A722_36630E81C392__INCLUDED_)
#define AFX_CGEMASL_H__1B7A48E9_3043_41A4_A722_36630E81C392__INCLUDED_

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
// cgemaslApp:
// See cgemasl.cpp for the implementation of this class
//

class cgemaslApp : public CWinApp
{
public:
	cgemaslApp();
	HACCEL m_haccel;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(cgemaslApp)
	public:
	virtual BOOL InitInstance();
	virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg);
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(cgemaslApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CGEMASL_H__1B7A48E9_3043_41A4_A722_36630E81C392__INCLUDED_)
