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

// CustToolBoxDlg.h : header file
//

#ifndef __SECCUSTOMIZETOOLBOXDLG_H_
#define __SECCUSTOMIZETOOLBOXDLG_H_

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
// SECACustTBDlg dialog

class SECACustTBDlg : public CDialog
{
// Construction
public:
	SECACustTBDlg(CArray < CString, CString& > & , CWnd* pParent = NULL);   // standard constructor

	CArray < CString, CString& > &GetUserPickedItems() { return m_UserPickedClassIDs; }
// Dialog Data
	//{{AFX_DATA(SECACustTBDlg)
	enum { IDD = SECAH_IDD_CustomizeToolbox };
	CCheckListBox m_controls;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECACustTBDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	CArray < CString, CString& > &m_initialllySelected;
	CArray < CString, CString& >  m_ClassIDs;
	CArray < CString, CString& >  m_UserPickedClassIDs;
	// Generated message map functions
	//{{AFX_MSG(SECACustTBDlg)
	virtual BOOL OnInitDialog();
	virtual void OnOK();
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

#endif		// __SECCUSTOMIZETOOLBOXDLG_H_
