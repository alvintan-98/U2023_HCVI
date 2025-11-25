// sdockfrm.h : header file
//

#ifdef WIN32

#ifndef __SDOCKFRM_H__
#define __SDOCKFRM_H__

#ifndef __SWINFRM_H__
#include "toolkit\swinfrm.h"
#endif

#ifndef __SMSGFILT_H__
#include "toolkit\smsgfilt.h"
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
// SECDockableFrame frame

class SECDockableFrame : public SECFrameWnd
{
	DECLARE_DYNCREATE(SECDockableFrame)
protected:
	SECDockableFrame();           // protected constructor used by dynamic creation

// Creation
public:

	// dynamic creation - load frame and associated resources
	virtual BOOL LoadFrame(UINT nIDResource,
				DWORD dwDefaultStyle = WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE,
				CWnd* pParentWnd = NULL,
				CCreateContext* pContext = NULL);


// Implementation
protected:
	HMENU m_hMenuShared;        // menu when we are active

public:
	virtual void OnUpdateFrameMenu(BOOL bActivate, CWnd* pActivateWnd,	HMENU hMenuAlt);
	virtual void OnUpdateFrameTitle(BOOL bAddToTitle);
	virtual BOOL DestroyWindow();

// Attributes
public:
     virtual BOOL IsFloating() const; // returns whether parent SECControlBar is in a floating state

// operation:  enabling handler for WM_SYSCOMMANDEX
//   WM_SYSCOMMANDEX is an OTPRO extension to WM_SYSCOMMAND that allows the
//   frame type to change dynamically (mdi child, docking, floating).  An extra
//   caption button is used to automatically generate WM_SYSCOMMANDEX messages
//   for the user.  Turn on WM_SYSCOMMANDEX handling with flag SCXOPT_ENABLED.
//   Turn off the caption button with SCXOPT_ENABLED|SCXOPT_NO_CAPTION_BUTTON.  
//   Similarly, use the flag SCXOPT_NO_HANDLE_RDBLCLK to disable right double
//   click firing of WM_SYSCOMMANDEX.
//   All flags are ignored unless SCXOPT_ENABLED is used.
//   The SCXOPT_ constants are from the namespace nsSysCommandEx.
public:
     virtual void EnableSysCommandEx(DWORD dwScxFlags);

// advanced properties:  message handling filter
//   m_pMsgFilter               -- a generic container that can have multiple sub-filters added.
//   m_pScxMsgFilterDescriptors -- table of descriptors for the msg filters needed for the WM_SYSCOMMANDEX handler
//                                 See implementation of EnableSysCommandEx() for example usage.
public:
     SECMsgFilter * m_pMsgFilter;
     SECMsgFilter::DescriptorTable m_pScxMsgFilterDescriptors;
     
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECDockableFrame)
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL PreTranslateMessage( MSG* pMsg );
	//}}AFX_VIRTUAL
     #ifdef OTPRO
     // overridden to provide default handling for WM_SYSCOMMANDEX
     virtual LRESULT DefWindowProc(UINT uiMsg, WPARAM wParam, LPARAM lParam); 
     #endif // #ifdef OTPRO

// Implementation
protected:
	virtual ~SECDockableFrame();

	// Generated message map functions
	//{{AFX_MSG(SECDockableFrame)
	afx_msg void OnActivate(UINT nState, CWnd* pWndOther, BOOL bMinimized);
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
    afx_msg void OnNcRButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg BOOL OnNcActivate(BOOL bActive);
    afx_msg void OnParentNotify( UINT message, LPARAM lParam );
	afx_msg void OnDestroy();
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnNcPaint();
    afx_msg LRESULT OnSetText(WPARAM wParam, LPARAM lParam);
    afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnNcRButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcRButtonUp(UINT nFlags, CPoint point);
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

#endif __SDOCKFRM_H__

#endif WIN32
