///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

// inctldlg.h : header file
//

#ifndef __SECINCTLDLG_H_
#define __SECINCTLDLG_H_

#include <afxodlgs.h>			// MFC support for Windows Common Controls

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

/////////////////////////////////////////////////////////////////////////////
// SECAOleInsertCtlDlg dialog

class SECAOleInsertCtlDlg : public COleInsertDialog
{
// Construction
public:
	SECAOleInsertCtlDlg(CWnd* pParent = NULL);   // standard constructor


// Overrides

// Implementation
protected:


	// Generated message map functions
	//{{AFX_MSG(SECAOleInsertCtlDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECINCTLDLG_H_
