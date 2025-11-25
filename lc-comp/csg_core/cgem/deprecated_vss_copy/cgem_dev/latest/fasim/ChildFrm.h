//*****************************************************************************
//
//  Revision Information:
//
//-----------------------------------------------------------------------------
//
//  $Revision:      2 $
//  $Date:          27.01.05 16:00 $
//  $Author:        Victor Dallakyan $
//  $Reason:        The class CChildFrame is updated and can be used in two 
//                  modes:
//                  Splitter mode when the SPLITTER is defined on two parts 
//                   and CChildFrame window are devided on two parts for 
//                   Equipment detail information with its session log;
//                  and without Splitter when the SPLITTER is not defined and 
//                   window contains only Equipment session log.$
//  ---------------------------------------------------------------------------
//
//  $Revision:      1 $
//  $Date:          16.02.04 17:17 $
//  $Author:        Victor Dallakyan $
//  $Reason:        Initial Submission $
//*****************************************************************************
//
//  $Workfile:      ChildFrm.h $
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
//  Description:    interface of the CChildFrame class
//
//-----------------------------------------------------------------------------

// ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHILDFRM_H__FF6E3DE5_7F7B_4D24_9FD1_674F9BA7EECF__INCLUDED_)
#define AFX_CHILDFRM_H__FF6E3DE5_7F7B_4D24_9FD1_674F9BA7EECF__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "commondefs.h"

//#define SPLITTER

#ifdef SPLITTER
#include "CommandView.h"
#include "DetailsView.h"
#else
#include "SessionLogDlg.h"
#endif  // SPLITTER

class CChildFrame : public CMDIChildWnd
{
	DECLARE_DYNCREATE(CChildFrame)
        
protected:
#ifdef SPLITTER
	CSplitterWnd	m_wndSplitter;
    CCommandView*   m_pCmdView;
#else
    CSessionLogDlg* m_pLogDlg;
#endif  // SPLITTER

	equip_info_S*	m_pEquipment;		/*	equipment information	*/

public:
	CChildFrame();

// Attributes
public:

// Operations
public:
/*
* Get pointer to the Equipment information structure.
*
* @return The pointer to the  Equipment information structure. 	
*/
	equip_info_S*	GetEquipment();

/*
* Set Current Equipment information structure.
*
* @param pEquipment A pointer to the  Equipment information structure. 	
*/
	void			SetEquipment(equip_info_S* pEquipment);

/*
* Add Equipment log text to Equipment window.
*
* @param posEquipment A text position in the Equipment log buffer.
*
* @param crColour Specifies the COLORREF value for text colour.	
*/
    void		    AddLog(POSITION pos,   COLORREF crColour);

private:
    void        SetLog(CLogBuf* pLog);
    void	    ArrangeControls();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CChildFrame();
    
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CChildFrame)
	afx_msg void OnFileClose();
	afx_msg void OnSetFocus(CWnd* pOldWnd);
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	//}}AFX_MSG
	LRESULT OnClose(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHILDFRM_H__FF6E3DE5_7F7B_4D24_9FD1_674F9BA7EECF__INCLUDED_)
