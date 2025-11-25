// sdockfrm.h : header file
//

#ifdef WIN32

#ifndef __SBARFRM_H__
#define __SBARFRM_H__

#ifndef __SBARCORE_H__
#include "toolkit\sbarcore.h"
#endif

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL


/////////////////////////////////////////////////////////////////////////////
// SECFrameBar frame

class SECFrameBar : public SECControlBar
{
	DECLARE_DYNCREATE(SECFrameBar)

protected:
	SECFrameBar();           // protected constructor used by dynamic creation


// Operations
public:

	CFrameWnd* GetDockedFrame() const;

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECFrameBar)
	virtual BOOL PreTranslateMessage( MSG* pMsg );
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~SECFrameBar();

	// Generated message map functions
	//{{AFX_MSG(SECFrameBar)
	afx_msg void OnDestroy();
	afx_msg void OnParentNotify(UINT message, LPARAM lParam);
	afx_msg int OnMouseActivate( CWnd* pDesktopWnd, UINT nHitTest, UINT message );
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

/////////////////////////////////////////////////////////////////////////////

#endif __SBARFRM_H__

#endif WIN32