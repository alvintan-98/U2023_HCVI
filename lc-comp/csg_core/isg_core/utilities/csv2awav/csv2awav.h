// csv2awav.h : main header file for the CSV2AWAV application
//

#if !defined(AFX_CSV2AWAV_H__94CD38CC_0261_428D_A02D_A61DAF144839__INCLUDED_)
#define AFX_CSV2AWAV_H__94CD38CC_0261_428D_A02D_A61DAF144839__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// CCsv2awavApp:
// See csv2awav.cpp for the implementation of this class
//

class CCsv2awavApp : public CWinApp
{
public:
	CCsv2awavApp();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCsv2awavApp)
	public:
	virtual BOOL InitInstance();
	//}}AFX_VIRTUAL

// Implementation

	//{{AFX_MSG(CCsv2awavApp)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CSV2AWAV_H__94CD38CC_0261_428D_A02D_A61DAF144839__INCLUDED_)
