#if !defined(AFX_ODPROPLISTBOX_H__7080B620_D71A_11D2_B37A_006008AFB3D7__INCLUDED_)
#define AFX_ODPROPLISTBOX_H__7080B620_D71A_11D2_B37A_006008AFB3D7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ODPropListBox.h : header file
//

#include "Views\OdPropDefs.h"

/////////////////////////////////////////////////////////////////////////////
// CODPropListBox window

class CODPropListBox : public CListBox
{
// Construction
public:
	CODPropListBox();

public:
	virtual ~CODPropListBox();
	virtual void Init(IODEnumChangeSink* pSink, HWND hwndExclude = NULL);

	// Generated message map functions
protected:
	//{{AFX_MSG(CODPropListBox)
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()

protected:
	IODEnumChangeSink* m_pSink;
	HWND m_hwndExclude;
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ODPROPLISTBOX_H__7080B620_D71A_11D2_B37A_006008AFB3D7__INCLUDED_)
