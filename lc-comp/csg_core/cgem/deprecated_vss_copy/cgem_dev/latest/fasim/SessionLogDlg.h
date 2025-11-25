// Added context menu. Dec, 24, 2004
// Added function SaveAs() Dec, 24, 2004



//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      SessionLogDlg.h $
//
//-----------------------------------------------------------------------------
//
//  Copyright(c) Credence Systems Armenia, 2004
//
//  Version:        0.0.0.1
//
//  Date:           16/02/04
//
//  Author:         Victor Dallakyan
//
//  Description:    Header file of the CSessionLogDlg class for the 
//                  Session Log Dialog.
//
//-----------------------------------------------------------------------------

#if !defined(AFX_SESSIONLOGDLG_H__EECA10C5_6017_4410_B16A_84E86E32DC05__INCLUDED_)
#define AFX_SESSIONLOGDLG_H__EECA10C5_6017_4410_B16A_84E86E32DC05__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// SessionLogDlg.h : header file
//

#define MAX_TIME_BUF_LEN    128
/////////////////////////////////////////////////////////////////////////////
// CSessionLogDlg dialog

class CSessionLogDlg : public CDialog
{
	int	    m_nTextLen;

	void	ScrollToEnd();
    
// Construction
public:
/**
* Standard constructor.
*
* @param pParent A pointer to the parent window.
*/ 
	CSessionLogDlg(CWnd* pParent = NULL);

/**
* Function adds text to the log window with Red or Blue colour.
*
* @param szText A pointer to the adding text.
*
* @param crColour A specifier an RGB colour of the being added text.
*/
    void	AddLog(const char* szText, COLORREF dwColour);

//    void	SetLog(const char* szText);

/**
* Function clears session log window.
*/
	void	Clear(void);

/**
* Function saves session log text in the file.
*/
    void	SaveAs(void);

private:
/**
* Function saves session log text in the file.
*
* @param szFileName A pointer to file name character buffer.
*/
	void	Save(const char* szFileName);
    
// Dialog Data
	//{{AFX_DATA(CSessionLogDlg)
	enum { IDD = IDD_SESSIONLOG };
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CSessionLogDlg)
	public:
	virtual BOOL Create(CWnd* pParentWnd);
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CSessionLogDlg)
	afx_msg void OnSize(UINT nType, int cx, int cy);
    	virtual void OnOK();
    	virtual void OnCancel();
	virtual BOOL OnInitDialog();
	afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
	afx_msg void OnPopupClear();
	afx_msg void OnPopupSaveas();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_SESSIONLOGDLG_H__EECA10C5_6017_4410_B16A_84E86E32DC05__INCLUDED_)
