#if !defined(AFX_ODSYSCOLORLIST_H__6D1941A1_D248_11D2_B376_006008AFB3D7__INCLUDED_)
#define AFX_ODSYSCOLORLIST_H__6D1941A1_D248_11D2_B376_006008AFB3D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ODSysColorList.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CODSysColorList window
interface IODWindowNotifySink;

class CODSysColorList : public CListBox
{
// Construction
public:
	CODSysColorList();

// Attributes
public:
	int m_cxImage;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODSysColorList)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void PreSubclassWindow();
	//}}AFX_VIRTUAL

// Implementation
public:
	void AdviseWindow(IODWindowNotifySink* pSink);
	BOOL SetColorIndex(DWORD nIndex);
	virtual void AddDefaultColors();
	void AddColor(DWORD dwIndex, LPCTSTR strColor);
	virtual ~CODSysColorList();
	virtual void DrawItem(LPDRAWITEMSTRUCT lpDIS);

	// Generated message map functions
protected:
	IODWindowNotifySink* m_pSink;
	//{{AFX_MSG(CODSysColorList)
	afx_msg void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ODSYSCOLORLIST_H__6D1941A1_D248_11D2_B376_006008AFB3D7__INCLUDED_)
