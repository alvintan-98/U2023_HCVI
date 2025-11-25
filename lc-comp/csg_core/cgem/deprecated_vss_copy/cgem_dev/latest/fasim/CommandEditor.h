//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      3 $
//  $Date:          28.01.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The validation of a SML message before its addition
//                  to the command list is implemented.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          05.12.04 12:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The functions
//                      CCommand* CCommandEditor::GetCommand(int nIndex)
//                  is added.$
//  ---------------------------------------------------------------------------

//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CCommandEditor.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Victor Dallakyan
//
//  Description:    CCommandEditor dialog base class declaration.
//                  Interface for the CCommandEditor class.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_COMMANDEDITOR_H__CBCF16E1_DF1C_40E5_A436_6882FC6C0DC1__INCLUDED_)
#define AFX_COMMANDEDITOR_H__CBCF16E1_DF1C_40E5_A436_6882FC6C0DC1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CommandEditor.h : header file
//

#include "resource.h"
#include "AdvGrid.h"

class CControlStates
{
public:
    BOOL bIDC_COMMANDS;         //Enable/Disable
    BOOL bIDC_LIST_SCND_MSG;    //Enable/Disable

    BOOL bIDC_CMDNAME;          //SetReadOnly
    BOOL bGridParams;           //Enable/Disable
    BOOL bIDC_MSG;              //SetReadOnly
    BOOL bIDC_DESC;             //SetReadOnly

    BOOL bIDC_PRMADD;           //Enable/Disable
    BOOL bIDC_PRMEDIT;          //Enable/Disable
    BOOL bIDC_PRMDEL;           //Enable/Disable
        
    BOOL bIDC_ADD;              //Enable/Disable
    BOOL bIDC_EDIT;             //Enable/Disable
    BOOL bIDC_DEL;              //Enable/Disable

    BOOL bIDOK;                 //Enable/Disable
    BOOL bIDCANCEL;             //Enable/Disable
    BOOL bIDC_APPLY;            //Enable/Disable
    
public:
    CControlStates()
    {   
        Init();
    };

    ~CControlStates()
    {};

    void CControlStates::Init(void)
    {
        bIDC_COMMANDS   = TRUE;
        bIDC_LIST_SCND_MSG= TRUE;

        bIDC_CMDNAME    = TRUE;
        bGridParams     = FALSE;
        bIDC_MSG        = TRUE;
        bIDC_DESC       = TRUE;

        bIDC_PRMADD     = FALSE;
        bIDC_PRMEDIT    = FALSE;
        bIDC_PRMDEL     = FALSE;
        
        bIDC_ADD        = TRUE;
        bIDC_EDIT       = FALSE;
        bIDC_DEL        = FALSE;

        bIDOK         = TRUE;
        bIDCANCEL       = TRUE;
        bIDC_APPLY      = FALSE;
    };

    void CControlStates::Invert(void)
    {
        bIDC_COMMANDS       = !bIDC_COMMANDS ;
        bIDC_LIST_SCND_MSG  = !bIDC_LIST_SCND_MSG;
        bIDC_CMDNAME        = !bIDC_CMDNAME  ;
        bGridParams         = !bGridParams   ;
        bIDC_MSG            = !bIDC_MSG      ;
        bIDC_DESC           = !bIDC_DESC     ;
        
        bIDC_PRMADD         = !bIDC_PRMADD   ;
        bIDC_PRMEDIT        = !bIDC_PRMEDIT  ;
        bIDC_PRMDEL         = !bIDC_PRMDEL   ;
        
        bIDC_ADD            = !bIDC_ADD      ;
        bIDC_EDIT           = !bIDC_EDIT     ;
        bIDC_DEL            = !bIDC_DEL      ;

        bIDOK               = !bIDOK       ;
        bIDCANCEL           = !bIDCANCEL     ;
        bIDC_APPLY          = !bIDC_APPLY    ;
    };

};


/////////////////////////////////////////////////////////////////////////////
// CCommandEditor dialog

class CCommandEditor : public CDialog
{
protected:
	enum edit_mode { none, add, edit } mode;
	CAdvGrid			m_gridParams;
	CStringArray	m_arrTypes;

int m_nLastCmdIndex;  // Last Command Index
CControlStates m_ControlStates;

protected:
    CCommand*   GetCommand(int nIndex);
	CCommand*   GetCurCommand();
	void		ClearParameterFields();

void CCommandEditor::EnableChanges(void);

// Construction
public:
	CCommandEditor(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCommandEditor)
	enum { IDD = IDD_MSGEDITOR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommandEditor)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL Save(void);
BOOL SetValidateCmd(CCommand* pCmd, 
                    CPrmList& list,
                    CString& szErrorDesc);

	// Generated message map functions
	//{{AFX_MSG(CCommandEditor)
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeCommands();
	afx_msg void OnAdd();
	afx_msg void OnEdit();
	afx_msg void OnDel();
	afx_msg void OnApply();
	afx_msg void OnPrmadd();
	afx_msg void OnPrmdel();
	virtual void OnCancel();
	virtual void OnOK();
	afx_msg void OnDblclkCommands();
	afx_msg void OnSelchangeListScndMsg();
	afx_msg void OnChangeCmdname();
	afx_msg void OnChangeDesc();
	afx_msg void OnChangeMsg();
	afx_msg void OnPrmedit();
	//}}AFX_MSG
	LRESULT OnGetOptions(WPARAM wParam, LPARAM lParam);
    LRESULT OnSelChanged(WPARAM wParam, LPARAM lParam);
LRESULT OnSetCellText(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMMANDEDITOR_H__CBCF16E1_DF1C_40E5_A436_6882FC6C0DC1__INCLUDED_)
