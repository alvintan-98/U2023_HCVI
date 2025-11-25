/////////////////////////////////////////////////////////////////////////////
// StartDragCore.h : Declaration of SECStartDragCore_T
//
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author:       Mark Isham
// Description:  Declaration of SECStartDragCore_T 
//

#ifndef __SEC_START_DRAG_CORE_H__
#define __SEC_START_DRAG_CORE_H__

#ifdef WIN32

// Header Includes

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

// Warning 4211 (redefined extern to static) is an intentional byproduct
// of the SECBEGIN_MESSAGE_MAP macro usage in StartDragCore.cpp that
// allows usage of the message map in a templatized CWnd decorator.
// Disable this warning only during reference to this 1 header 
// (restored below)
#pragma warning(disable : 4211)

// Constants
#define SEC_STARTDRAGCORE_DEFAULT_DRAG_THRESHOLD_DIST	1.0f

// Macros

// Types

// Forward Declarations

extern CPoint SecGetScreenMousePoint(HWND hWnd,LPARAM lParam);

/////////////////////////////////////////////////////////////////////////////
// SECStartDragCore_T

// Templatized base class passed in should be SECWndListener derived!

template <class ListenerBaseClass>
class SECStartDragCore_T : public ListenerBaseClass
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECStartDragCore_T() {
		m_bPossibleDrag=FALSE;
		m_ptScreenLastLButtonDown=CPoint(0,0);
		m_fDragThresholdDistance=SEC_STARTDRAGCORE_DEFAULT_DRAG_THRESHOLD_DIST;
	}
	virtual ~SECStartDragCore_T() {}

	// Attributes
	//	...Publicly accessible member variables...
	
	// Distance to drag the mouse before initiating drag/drop sequence
	double m_fDragThresholdDistance;

	// Accessors
	//	...Get and Set functions...

	// Operations
	virtual BOOL RelayEvent(MSG* pMsg);

	// Overrides

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECStartDragCore_T)
	//}}AFX_VIRTUAL

protected:

	// override to test the initiation of a drag
	virtual BOOL TestDragStartPoint(UINT  /* nKeyFlags */,
								const CPoint& /* ptScreenTest */) 
		{ return TRUE; }

	// Override this function to handle a drag initiation
	virtual BOOL OnStartDragDrop(UINT nKeyFlags,
								const CPoint& ptScreenLButtonDown,
								const CPoint& ptScreenMouseMove);

	// Override this function for custom behavior on a toggle event
	// that occurs in response to a double click operation
	virtual BOOL OnDragDropToggleEvent(UINT nKeyFlags,
								const CPoint& ptScreenEvent);

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	BOOL m_bPossibleDrag;
	CPoint m_ptScreenLastLButtonDown;

	// Implementation Member Functions
	virtual BOOL HandleLButtonDown(UINT nFlags,const CPoint& ptScreen);
	virtual BOOL HandleLButtonUp(UINT nFlags,const CPoint& ptScreen);
	virtual BOOL HandleLButonDblClk(UINT nFlags,const CPoint& ptScreen);	
	virtual BOOL HandleMouseMove(UINT nFlags,const CPoint& ptScreen);
	virtual CPoint ScreenPtFromMSG(MSG* pMsg);

	// Generated message map functions
	//{{AFX_MSG(SECStartDragCore_T)
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonUp(UINT nHitTest, CPoint point);
	afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point);
	afx_msg void OnNcMouseMove(UINT nFlags, CPoint point);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

protected:

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:

};

// Restore compilation warning 4211 (see comments at top of file)
// Note: compiler pop will only occur correctly on VC version 6.0 and above
#if _MFC_VER >= 0x0600
#pragma warning(default : 4211)
#endif

/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif	// WIN32

#endif  //__SEC_START_DRAG_CORE_H__
