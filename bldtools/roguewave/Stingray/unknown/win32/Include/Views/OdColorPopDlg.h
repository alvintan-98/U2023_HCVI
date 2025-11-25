#if !defined(AFX_ODCOLORPOPDLG_H__A3B86904_D309_11D2_B377_006008AFB3D7__INCLUDED_)
#define AFX_ODCOLORPOPDLG_H__A3B86904_D309_11D2_B377_006008AFB3D7__INCLUDED_

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include "ODSysColorList.h"
#include <ocidl.h>
#include "ODPropDefs.h"
#include "ODPopColorTabs.h"
#include "ODPopColorWell.h"

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


// ODColorPopDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CODColorPopDlg dialog

class CODColorPopDlg : public CDialog, public IODWindowNotifySink
{
// Construction
public:
	void Init(OLE_COLOR color, IODColorChangeSink* pSink);

// IUnknown
	STDMETHOD(QueryInterface)(REFIID iid, void ** ppvObject);
	STDMETHOD_(ULONG, AddRef)() { return 2; }
	STDMETHOD_(ULONG, Release)() {return 1; }
// IODWindowNotifySink
	virtual HRESULT OnChildKillFocus(HWND hwndChild, HWND hwndNew);

	
	CODColorPopDlg(CWnd* pParent = NULL);   // standard constructor

public:


// Dialog Data
	//{{AFX_DATA(CODColorPopDlg)
	enum { IDD = IDD_OD_POPCOLOR };
	CODSysColorList	m_syscolors;
	CODPopColorTabs	m_tabs;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODColorPopDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL
	virtual void OnCancel( );
// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CODColorPopDlg)
	afx_msg void OnSelchangeColortab(NMHDR* pNMHDR, LRESULT* pResult);
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnCancelMode();
	afx_msg void OnSelchangeOdSyscolors();
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG
	afx_msg LRESULT OnColorChange(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnCustomColor(WPARAM wParam, LPARAM lParam);

	DECLARE_MESSAGE_MAP()
protected:
	IODColorChangeSink* m_pParentSink;
	BOOL m_bInhibitCancel;
	BOOL IsContainedWindow(HWND hwnd);
	OLE_COLOR m_startColor;
	CODPopColorWell m_well;
};


// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // !defined(AFX_ODCOLORPOPDLG_H__A3B86904_D309_11D2_B377_006008AFB3D7__INCLUDED_)
