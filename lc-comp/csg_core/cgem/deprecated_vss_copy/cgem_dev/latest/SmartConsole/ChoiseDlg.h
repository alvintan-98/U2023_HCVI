#ifndef ChoiseDlg_h_included
#define ChoiseDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ChoiseDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/01/2003 (dd/mm/yyyy)
//
//  Author:         Victor Dallakyan
//
//  Description:    .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/01/2003
//  Author:         Victor Dallakyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "resource.h"
#include "CmdInterface.h"

/////////////////////////////////////////////////////////////////////////////
// CChoiseDlg dialog

class CChoiseDlg : public CDialog
{
protected:
	CICmd*				m_pChoise;
	CICmdList*			m_pCommands;
	CICmdCollection*	m_pCmdCollection;

POINT       m_Pos;
// Construction
public:
	CChoiseDlg(CWnd* pParent = NULL);   // standard constructor

public:
    /**
    * Set list of the commands
    * 
    * @param pCommands A pointer to the command list.
    *
    * @param pCmdCollection A pointer to the command collection..
    */
	void SetList(CICmdList* pCommands, CICmdCollection*	pCmdCollection)
    {
        m_pCommands = pCommands;
        m_pCmdCollection = pCmdCollection;
    }

    /**
    * Set position to show Commands list window.
    * 
    * @param pPos A position to show Commands list window.
    */
    void CChoiseDlg::SetPosition(POINT* pPos);

    /**
    * Get selected command
    * 
    * @return A pointer at the selected command. 
    */
	CICmd*	GetSelectedCmd()
        { return m_pChoise; }

// Dialog Data
	//{{AFX_DATA(CChoiseDlg)
	enum { IDD = IDD_CHOISELIST };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChoiseDlg)
	public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CChoiseDlg)
	afx_msg void OnDblclkChoiselist();
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // #ifndef ChoiseDlg_h_included
