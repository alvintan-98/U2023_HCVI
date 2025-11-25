/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITFINDREPLACEDLG_H__
#define __SECEDITFINDREPLACEDLG_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditFindReplaceDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SECEditFindReplaceDlg dialog

#include "SECEditAll.h"

/////////////////////////////
// AutoDuck tag block block for SECEditFindReplaceDlg 

//@doc SECEditFindReplaceDlg
//@mdata BOOL  | SECEditFindReplaceDlg | m_bFindOnly | Indicates whether the dialog is to be 
// used only for finding text.  A value of 0 indicates that the dialog can be used
// for finding and replacing text.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata BOOL  | SECEditFindReplaceDlg | m_bRegExpSupported | Indicates whether regular 
// expressions are supported.  This variable is assigned and utilized internally.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata ISECEditFindReplaceNotify*  | SECEditFindReplaceDlg | m_pNotify | 
// Points to an object that implements the 
// ISECEditFindReplaceNotify interface (usually the controller, <c SECEditController>).  
// This pointer allows the dialog to communicate when actions (find, replace, etc.) 
// are to be handled.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata CStringList*  | SECEditFindReplaceDlg | m_pFindList | 
// Points to a CStringList, representing 
// the history of previous find strings.  The user can select from these strings using 
// a combobox on the dialog.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata CStringList*  | SECEditFindReplaceDlg | m_pReplaceList |
// Points to a CStringList containing
// the history of previous replace strings.  The user can select from these strings
// using a combobox on the dialog.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata CMenu  | SECEditFindReplaceDlg | m_RegExpMenu | 
// Menu containing the regular expression choices available to the user.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata BOOL  | SECEditFindReplaceDlg | m_bModal | Indicates whether the dialog is modal
// This variable is set to true when DoModal() is called
// and is used to allow the dialog to handle ID_OK appropriately.
//@xref <c SECEditFindReplaceDlg>

//@doc SECEditFindReplaceDlg
//@mdata BOOL  | SECEditFindReplaceDlg | m_bEnableReplaceInSelection | 
// Indicates whether selected text is available so that the dialog can enable the
// "Selection" button (allowing text to be searched/replaced within the selection).
//@xref <c SECEditFindReplaceDlg>

// adinsert AutoDuck insertion point for SECEditFindReplaceDlg 
//@doc SECEditFindReplaceDlg 
//@class The SECEditFindReplaceDlg class displays a dialog that provides the user
// with either find-only or find-and-replace functionality.  It can be instantiated
// either as a modeless dialog, or as a modal dialog using the DoModal() method.  
//@comm The dialog notifies a single object as actions are requested by the user.  
// This object must implement the <c ISECFindReplaceNotify> interface.  Typically, 
// it is the controller (specifically, <c SECEditController>) which acts as the 
// target of notifications.
class SECEditFindReplaceDlg : public CDialog
{
public:

	//@cmember,menum
	/* Find/Replace actions */
	enum SECEditFindReplaceAction
	{
		secFR_IsTerminating,	//@@emem Find/replace dialog is terminating (cancelled)
		secFR_FindNext,			//@@emem Find next occurrance of the find string
		secFR_MarkAll,			//@@emem Mark all occurrances of the find string
		secFR_ReplaceCurrent,	//@@emem Replace the current word with the replace string
		secFR_ReplaceAll		//@@emem Replace all occurrances with the replace string
	} m_Action;

public:
	//@access Construction

	//@cmember
	/* Constructor */
	SECEditFindReplaceDlg();   // standard constructor

#ifdef _DEBUG
	virtual void AssertValid() const;
#endif

	//@access Attributes

	//@cmember
	/* Retrieves the current find string. */
	CString GetFindString() const;

	//@cmember
	/* Retrieves the current replace string */
	CString GetReplaceString() const;

	//@cmember
	/* Queries whether the user wants to mark all found text. */
	BOOL MarkAll() const;

	//@cmember
	/* Queries whether the user wants to match the case of the find string exactly. */
	BOOL MatchCase() const;

	//@cmember
	/* Queries whether the user wants to match entire words only.  */
	BOOL MatchWholeWord() const;

	//@cmember
	/* Queries whether the user wants to find the next match. */
	BOOL FindNext()const;

	//@cmember
	/* Queries whether the user wants to replace all occurrences of the string to be replaced.  */
	BOOL ReplaceAll() const;

	//@cmember
	/* Queries whether the user wants the current word to be replaced. */
	BOOL ReplaceCurrent() const;

	//@cmember
	/* Queries whether the user wants find/replace operations to occur in selected text only. */
	BOOL ReplaceInSelection();

	//@cmember
	/* Queries whether the direction the user wants to search. */
	BOOL SearchDown() const;

	//@cmember
	/* Queries whether the dialog is terminating (i.e., cancelling). */
	BOOL IsTerminating() const;


	//@cmember
	/* Sets whether find/replace operations should occur in selected text only. */
	void EnableReplaceInSelection();

	//@cmember
	/* Sets the current find string. */
	void SetFindString(LPCTSTR lpszFindWhat);

	//@cmember
	/* Sets whether to match the case of the find string exactly. */
	void SetMatchCase(BOOL bMatchCase);

	//@cmember
	/* Sets whether to match entire words only.  */
	void SetMatchWholeWord(BOOL bMatchWholeWord);

	//@cmember
	/* Sets whether find/replace operations should occur in selected text only. */
	void SetReplaceInSelection(BOOL bEnable);

	//@cmember
	/* Sets the current replace string. */
	void SetReplaceString(LPCTSTR lpszReplaceWith);

	//@cmember
	/* Sets the direction to search. */
	void SetSearchDown(BOOL bSearchDown);

protected:

	//@access Protected methods
		
	//@cmember
	/* Updates dialog options when regular expressions are enabled. */
	virtual void UpdateRegExpParams();

	//@cmember
	/* Updates the string lists based on the find/replace comboboxes. */
	virtual void UpdateStringLists();

	//@cmember
	/* Updates the string list combo boxes with lastest find/replace strings. */
	virtual void UpdateCombos();

	//@cmember
	/* Enables the buttons based on the state on the dialog. */
	virtual BOOL EnableFindButton();


public:
	//@access Public data members

// Dialog Data
	//{{AFX_DATA(SECEditFindReplaceDlg)
	enum { IDD = IDD_SECEDIT_REPLACE_DLG };
	CComboBox	m_cboReplaceWith;
	CComboBox	m_cboFindWhat;
	CString	m_strComboFindWhat;
	CString	m_strComboReplaceWith;
	BOOL	m_bMatchCase;
	BOOL	m_bMatchWholeWord;
	BOOL	m_bRegularExpression;
	int		m_nRadioButton;
	//}}AFX_DATA

	//@cmember
	/* Indicates whether the dialog is to be used only for finding text. */
	BOOL m_bFindOnly;

	//@cmember
	/* Indicates whether regular expressions are supported. */
	BOOL m_bRegExpSupported;

	//@cmember
	/* Points to the object to be notified of actions. */
	ISECEditFindReplaceNotify* m_pNotify;

	//@cmember
	/* The history of find strings. */
	CStringList* m_pFindList;

	//@cmember
	/* The history of replace strings. */
	CStringList* m_pReplaceList;

	//@cmember
	/* The menu of regular expressions. */
	CMenu m_RegExpMenu;

	// These are placeholders if we decide to implement a menu button
	// with regular expression options like DevStudio
	//SECMenuButton m_btnFindWhatRegExp;
	//SECMenuButton m_btnReplaceWithRegExp;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditFindReplaceDlg)
	public:
	virtual SEC_INT DoModal();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation

protected:

	//@cmember
	/* Indicates whether the dialog is modal. */
	BOOL m_bModal;

	//@cmember
	/* Indicates whether "replace in selection only" is enabled. */
	BOOL m_bEnableReplaceInSelection;

	// Generated message map functions
	//{{AFX_MSG(SECEditFindReplaceDlg)
	afx_msg void OnEditChangeComboFindWhat();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelChangeComboFindWhat();
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnReplace();
	afx_msg void OnReplaceAll();
	afx_msg void OnMarkAll();
	afx_msg void OnReplaceInSelection();
	afx_msg void OnReplaceInWholeFile();
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg void OnRegularExpression();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITFINDREPLACEDLG_H__
