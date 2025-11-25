/////////////////////////////////////////////////////////////////////////////
// ot_AgentDlg.h : Header file for SECAgentParseDlg
//
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to the
// Stingray Extension Classes 
// See the Stingray Extension Classes help files for 
// detailed information regarding using SEC classes.
//
// Author:       Praveen Ramesh
// Description:  Declaration SECAgentParseDlg
//
#ifndef _SEC_AGENT_PARSEDLG
#define _SEC_AGENT_PARSEDLG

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

using namespace AgentServerObjects;
/////////////////////////////////////////////////////////////////////////////

//@doc SECAgentParseDlg 
//@class The SECAgentParseDlg allows the user to preview the installed agent characters
// and select one.
class SECAgentParseDlg : public CDialog
{
// Construction/Destruction
public:
	SECAgentParseDlg(CWnd* pParent = NULL);	// standard constructor
	virtual ~SECAgentParseDlg();

	// Initialization
	virtual void DefaultInit();

	// 
	//@access Attributes
	//@cmember
	/* Get the chosen character. The returned string is empty if no characters are selected. */
	virtual CString GetSelectedChar(){return m_strCurChar;}

	// virtual overridables
	virtual CStringList* GetAgentFilesInDir(const CString& strChar);
	virtual void ShowNewChar(const CString& strNewChar);

	// Utility functions
	CString GetFilePathFromCharName(CString& strChar);
	CStringList* GetCharNamesFromFileNames(CStringList* pFileList);
	void FillCharsCombo(CStringList* pFilesList);
	

	IAgentExPtr m_ptrAgent;
	CString m_strCurChar;
	long m_lCurCharID;
	CStringList* m_pFilesList;
	CToolTipCtrl m_wndToolTip;

// Dialog Data
	//{{AFX_DATA(SECAgentParseDlg)
	enum { IDD = IDD_AGENTPARSE_DIALOG };
	CButton	m_btnDir;
	CComboBox	m_agentList;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAgentParseDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	// Generated message map functions
	//{{AFX_MSG(SECAgentParseDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeAgentList();
	afx_msg void OnCharsdirBtn();
	afx_msg void OnDefButton();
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


#endif 
