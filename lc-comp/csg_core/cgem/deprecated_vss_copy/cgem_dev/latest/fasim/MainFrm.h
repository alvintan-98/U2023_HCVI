//*****************************************************************************
//
//  Revision Information:
//
//  $Revision:      1 $
//  $Date:          16.01.03 17:17 $
//  $Author:        Victor Dallakyan $
//
//*****************************************************************************
//
//  $Workfile:      MainFrm.h $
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
//  Description:    Interface of the CMainFrame class
//
//-----------------------------------------------------------------------------

#if !defined(AFX_MAINFRM_H__53425ED2_6600_4784_A8CA_1AB0CD9E1018__INCLUDED_)
#define AFX_MAINFRM_H__53425ED2_6600_4784_A8CA_1AB0CD9E1018__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define MAX_DEVICE_COUNT        200
#define MAX_DEVICE_NAME_LEN     10
#define MAX_VID_STR_LEN         1024
#define MAX_VID_NAME_LEN        2048

#include "GemHost.h"
#include <vector>

#include "HostCfg.h"

#include "FrameBar.h"
#include "EquipmentDlg.h"
#include "CommandEditor.h"
#include "SmartConsole.h"
#include "SessionLogDlg.h"

class CMainFrame : public CMDIFrameWnd
{
	DECLARE_DYNAMIC(CMainFrame)
public:
	CMainFrame();

// Attributes
public:
/**
* list of predefined commands and command templates to be sent to
* Equipments.
*/
	CList<CString, CString>	    m_listCommands;

/**
* list of Equipments which may be connected to the Host.
*/
    //CList<CString, CString>*	m_plistEquipments;
CList<CString, CString>	m_listEquipments;	//	Equipment list
VECTOR_GEMHOST          m_gemObjects;
CMapPtrToPtr		m_mapEquipment;	//	map HEQUIPMENT to equip_info*

// Operations
public:
/**
* Add text message to Log. Text is coloured in a given colour.
*
* @param szText A pointer to text string to be added to Log.
*
* @param dwColour Specifies the COLORREF value for text colour.
*/    
    void            AddLog(const char* szText, COLORREF dwColour);

/**
* Get the first active Equipment position in the active Equipments list.
*
* @return POSITION type position value.
*/
	POSITION		GetFirstActiveEquipmentPos();

private:
    int InitDevices(void);
    void InitEquipmentMap(void);

	HEQUIPMENT		GetNextActiveEquipment(POSITION& pos);
    POSITION        GetNextActiveEquipment(HEQUIPMENT& nEquipment);
	POSITION		GetFirstEquipmentPos();
	equip_info_S*	GetNextEquipment(POSITION& pos);
	equip_info_S*	GetEquipment(HEQUIPMENT hEquipment);
    
public:
/** 
* Get pointer to the Equipments window.
*
* @return The pointer to the Equipments window.
*/
    CWnd*	GetEquipmentDlg();

private:
    BOOL GetEquipmentInfo(UINT uiEquipmentNo, EquipmentInfo*& pEquipment);

    unsigned int OnProcessMsgT(WPARAM wParam, LPARAM lParam);

public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CMainFrame)
    public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CMainFrame();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // control bar embedded members
	CStatusBar          m_wndStatusBar;
	CToolBar            m_wndToolBar;
	CFrameBar			m_wndEquipmentBar;
	CEquipmentDlg		m_EquipmentDlg;
	CFrameBar			m_wndConsole;
	CSmartConsole*		m_pConsole;
	CFrameBar			m_wndLog;
	CSessionLogDlg		m_LogDlg;
    CMapPtrToPtr*		m_pMapEquipment; //	map HEQUIPMENT to equip_info*
	BOOL				m_bCmdChanged;

// Generated message map functions
protected:
	//{{AFX_MSG(CMainFrame)
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnViewEquipments();
	afx_msg void OnUpdateViewEquipment(CCmdUI* pCmdUI);
	afx_msg void OnViewConsole();
	afx_msg void OnClose();
	afx_msg void OnViewSessionlog();
	afx_msg void OnUpdateViewSessionlog(CCmdUI* pCmdUI);
	afx_msg void OnSessionlogClear();
	afx_msg void OnUpdateSessionlogClear(CCmdUI* pCmdUI);
	afx_msg void OnSessionlogSave();
	afx_msg void OnUpdateSessionlogSave(CCmdUI* pCmdUI);
	afx_msg void OnUpdateViewConsole(CCmdUI* pCmdUI);
	afx_msg void OnViewCurrentEquipment();
	afx_msg void OnUpdateViewCurrentEquipment(CCmdUI* pCmdUI);
	afx_msg void OnHelpUsermanual();
	afx_msg void OnEditCut();
	afx_msg void OnEditCopy();
	afx_msg void OnEditPaste();
	afx_msg void OnEditMessageeditor();
	afx_msg void OnEditClearContent();
	afx_msg void OnEditSelectAll();
	afx_msg void OnUpdateEditCopy(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditCut(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditPaste(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditSelectAll(CCmdUI* pCmdUI);
	afx_msg void OnUpdateEditClearContent(CCmdUI* pCmdUI);
	afx_msg void OnUpdateWindowArrange(CCmdUI* pCmdUI);
	//}}AFX_MSG
	LRESULT	OnEquipmentDetails(WPARAM wParam, LPARAM lParam);
    LRESULT	OnCommandIsSelected(WPARAM wParam, LPARAM lParam);
	LRESULT	OnChildClosed(WPARAM wParam, LPARAM lParam);
//	LRESULT	OnCmdListChanged(WPARAM wParam, LPARAM lParam);

	LRESULT	OnUserInput(WPARAM wParam, LPARAM lParam);
//	LRESULT	OnCommStateChanged(WPARAM wParam, LPARAM lParam);
    LRESULT OnAddTextToLog(WPARAM wParam, LPARAM lParam);
    LRESULT OnAddSMLToLog(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()

protected:
    BOOL SendSMLMsg(HEQUIPMENT	hEquipment, 
                    CString sCmd, 
                    UINT* uiTicket); //,                     bool bIsRequest);

};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_MAINFRM_H__53425ED2_6600_4784_A8CA_1AB0CD9E1018__INCLUDED_)
