// ChildFrm.h : interface of the CChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CHILDFRM_H__F8133C58_3D89_48DD_A00F_9B90F6E3033D__INCLUDED_)
#define AFX_CHILDFRM_H__F8133C58_3D89_48DD_A00F_9B90F6E3033D__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EqCfgData.h"

#include "SessionLogView.h"
#include "SmartConsoleView.h"

#include "PropSheet.h"
#include "HDrvSim.h"
#include "SimLogger.h"



class CChildFrame : public CMDIChildWnd
{
	DECLARE_DYNCREATE(CChildFrame)

public:
	CChildFrame();

// Attributes
public:

    fah::HostCfgItem* m_pHostCfgItem;

/**
* list of the commands and command templates to be sent to Equipments.
*/
	CList<CString, CString>	    m_listCommands;

protected:
	CSplitterWnd    m_wndSplitter;
    
private:
    bool            m_bIsNewEqDoc;
    CEqCfgData*     m_pEqCfgData;
    fah::HDrvSim*   m_pDrv;
    SimLogger       m_logger;
    //SimLogger*      m_pSimlogger;

// Operations
public:
    void SetLogFont();

    void SaveAsSessionLog();
    void SetLogOptions();

/**
* Get the configuration data the Equipment 	
*
* @return 
*/
    CEqCfgData* GetEqCfgData();

    void		SetConsole();

    HWND GetConsoleHWND();

    BOOL GetConsoleSelEditing();

private:
    int InitDevice();

    int SetDevice();

/*
* Set Current Equipment information structure.
*
* @param pEquipment A pointer to the  Equipment information structure. 	
*/
	void SetEquipment();

    void InitLog();

    void SetLogPrefixFilters();
    
    void SetLogTypeFilters();

    BOOL SendSMLMsg(CString sCmd);

private:
    void	    ArrangeControls();

//    fah::HostCfgItem* CreateNewHostCfgItem();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void ActivateFrame(int nCmdShow = -1);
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
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
    LRESULT OnUserInput(WPARAM wParam, LPARAM lParam);
    LRESULT OnAddToLog(WPARAM wParam, LPARAM lParam);
    LRESULT OnControlLog(WPARAM wParam, LPARAM lParam);
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CHILDFRM_H__F8133C58_3D89_48DD_A00F_9B90F6E3033D__INCLUDED_)
