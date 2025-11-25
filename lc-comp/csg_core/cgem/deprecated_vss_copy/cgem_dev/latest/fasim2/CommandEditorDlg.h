//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          12.02.05 16:20 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The handler for the user message GM_SETCELLTEXT is added.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Suren Baghdasaryan $
//  $Reason:        Initial Submission $
//
//*****************************************************************************
//
//  $Workfile:      CommandEditorDlg.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2003
//
//  Version:        0.0.0.1
//
//  Date:           16/01/03
//
//  Author:         Suren Baghdasaryan,Victor Dallakyan.
//
//  Description:    Interface for the CommandEditorDlg class.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_COMMANDEDITORDLG_H__B9FD9AC1_1A3D_4A4E_9E4E_CFBA49F903FA__INCLUDED_)
#define AFX_COMMANDEDITORDLG_H__B9FD9AC1_1A3D_4A4E_9E4E_CFBA49F903FA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// CommandEditorDlg.h : header file
//

#include "AdvGrid.h"
#include "Commands.h"

#include "fasimDef.h"

#include "secsapi.h"

class CControlStates
{
public:
    CControlStates()
    {   
        Init();
    };

    ~CControlStates()
    {};

    void CControlStates::Init(void)
    {
        bIDC_LIST_COMMANDS  = TRUE;
        bIDC_LIST_SCND_MSG  = TRUE;

        bIDC_EDIT_CMDNAME   = TRUE;
        bIDC_EDIT_CMDDESC   = TRUE;
        bGridParams         = FALSE;
        bIDC_EDIT_MSG       = TRUE;

        bIDC_BUTTON_PRM_ADD = FALSE;
        bIDC_BUTTON_PRM_EDIT= FALSE;
        bIDC_BUTTON_PRM_DEL = FALSE;
        
        bIDC_BUTTON_ADD     = TRUE;
        bIDC_BUTTON_EDIT    = FALSE;
        bIDC_BUTTON_DELETE  = FALSE;
        bIDC_BUTTON_COPY    = FALSE;

        bIDOK               = TRUE;
        bIDCANCEL           = TRUE;
        bIDC_APPLY          = FALSE;
    };

    void CControlStates::Invert(void)
    {
        bIDC_LIST_COMMANDS  = !bIDC_LIST_COMMANDS;
        bIDC_LIST_SCND_MSG  = !bIDC_LIST_SCND_MSG;
        bIDC_EDIT_CMDNAME   = !bIDC_EDIT_CMDNAME;
        bIDC_EDIT_CMDDESC   = !bIDC_EDIT_CMDDESC;
        bGridParams         = !bGridParams;
        bIDC_EDIT_MSG       = !bIDC_EDIT_MSG;
        
        bIDC_BUTTON_PRM_ADD = !bIDC_BUTTON_PRM_ADD;
        bIDC_BUTTON_PRM_EDIT= !bIDC_BUTTON_PRM_EDIT;
        bIDC_BUTTON_PRM_DEL = !bIDC_BUTTON_PRM_DEL;
        
        bIDC_BUTTON_ADD     = !bIDC_BUTTON_ADD;
        bIDC_BUTTON_EDIT    = !bIDC_BUTTON_EDIT;
        bIDC_BUTTON_DELETE  = !bIDC_BUTTON_DELETE;
        bIDC_BUTTON_COPY    = !bIDC_BUTTON_COPY;

        bIDOK               = !bIDOK;
        bIDCANCEL           = !bIDCANCEL;
        bIDC_APPLY          = !bIDC_APPLY;
    };

    BOOL bIDC_LIST_COMMANDS;    //Enable/Disable
    BOOL bIDC_LIST_SCND_MSG;    //Enable/Disable

    BOOL bIDC_EDIT_CMDNAME;     //SetReadOnly
    BOOL bIDC_EDIT_CMDDESC;     //SetReadOnly
    BOOL bGridParams;           //Enable/Disable
    BOOL bIDC_EDIT_MSG;         //SetReadOnly

    BOOL bIDC_BUTTON_PRM_ADD;   //Enable/Disable
    BOOL bIDC_BUTTON_PRM_EDIT;  //Enable/Disable
    BOOL bIDC_BUTTON_PRM_DEL;   //Enable/Disable
        
    BOOL bIDC_BUTTON_ADD;       //Enable/Disable
    BOOL bIDC_BUTTON_EDIT;      //Enable/Disable
    BOOL bIDC_BUTTON_DELETE;    //Enable/Disable
    BOOL bIDC_BUTTON_COPY;      //Enable/Disable

    BOOL bIDOK;                 //Enable/Disable
    BOOL bIDCANCEL;             //Enable/Disable
    BOOL bIDC_APPLY;            //Enable/Disable
};


/////////////////////////////////////////////////////////////////////////////
// CCommandEditorDlg dialog

class CCommandEditorDlg : public CDialog
{
public:
    const char* m_pCmdFileName;

protected:
	enum edit_mode { none, add, edit, copy} m_mode;
	CAdvGrid		m_gridParams;
	CStringArray    m_arrTypes;

    int m_nLastCmdIndex;  // Last Command Index
    CControlStates m_ControlStates;

    unsigned int    m_uiControlsStatus;
  //  bool m_bIsModified;

protected:
    CCommand* GetCommand(int nIndex);
	CCommand* GetCurCommand();
	void ClearParameterFields();

    void EnableChanges(void);

    bool isExistedCommand(const char* pszCmdName);

// Updating of the list box of the message names
    void listBoxUpdate(edit_mode mode, CCommand* pCmd, CListBox* pListBox, 
        CCommands* pCommands);
    
    CFont       m_fontMsg;

    BOOL        m_bIsSaved;

// Construction
public:
	CCommandEditorDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(CCommandEditorDlg)
	enum { IDD = IDD_MSGEDITOR };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommandEditorDlg)
	public:
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
public:
    bool IsModified(void);


protected:
	BOOL Save(void);

    void SetValidateCmd(CCommand* pCmd) throw (FAHSErrCode);

protected:

	// Generated message map functions
	//{{AFX_MSG(CCommandEditorDlg)
	virtual void OnOK();
	virtual void OnCancel();
	afx_msg void OnApply();
	afx_msg void OnButtonAdd();
	afx_msg void OnButtonEdit();
	afx_msg void OnButtonDelete();
	afx_msg void OnButtonPrmAdd();
	afx_msg void OnButtonPrmEdit();
	afx_msg void OnButtonPrmDel();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeListCommands();
	afx_msg void OnDblclkListCommands();
	afx_msg void OnChangeEditCmdname();
	afx_msg void OnChangeEditCmddesc();
	afx_msg void OnChangeEditMsg();
	afx_msg void OnButtonCopy();
	//}}AFX_MSG
	LRESULT OnGetOptions(WPARAM wParam, LPARAM lParam);
    LRESULT OnSelChanged(WPARAM wParam, LPARAM lParam);
    LRESULT OnSetCellText(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COMMANDEDITORDLG_H__B9FD9AC1_1A3D_4A4E_9E4E_CFBA49F903FA__INCLUDED_)
