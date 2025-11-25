/////////////////////////////////////////////////////////////////////////////
//@doc CODZoomDlg
//@module OdFilledDlg.h | Interface of the <c CODZoomDlg> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Jeff Boenig
// <nl>Created: 2/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODZOOMDLG_H__
#define __ODZOOMDLG_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODZoomDlg
//
//@class Dialog to select zoom magnification.
//
//@base public | CDialog
//
class CODZoomDlg : public CDialog
{
// Construction
public:
	//@cmember
	/* Standard constructor. */
	CODZoomDlg(CWnd* pParent = NULL);
	//@cmember
	/* Constructor. */
	CODZoomDlg(UINT nID, CWnd* pParent = NULL);
	//@cmember
	/* Destructor. */
	virtual ~CODZoomDlg();

// Dialog Data

	//@cmember,menum
	/* Zoom dialog resource ID. */
	enum {
		IDD = IDD_OD_ZOOM   //@@emem ID of zoom dialog resource.
	};

	//{{AFX_DATA(CODZoomDlg)
	//@cmember
	/* Selected magnification value. */
	UINT m_nMagnification;
	//}}AFX_DATA

// Attributes
public:
	//@cmember
	/* Gets the magnification */
	int GetMagnification() const;
	//@cmember
	/* Sets the magnification */
	void SetMagnification(const int nMagnification);
	//@cmember
	/* Sets the range of acceptable values */
	void SetRange(const int nMin, const int nMax);

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODZoomDlg)
	protected:
	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	//@cmember
	/* The minimum allowable magnification value. */
	UINT m_nMinMagnification;
	//@cmember
	/* The maximum allowable magnification value. */
	UINT m_nMaxMagnification;

	// Generated message map functions
	//{{AFX_MSG(CODZoomDlg)
	//@cmember
	/* Called when the dialog is initialized. */
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODZoomDlg inline methods

//@mfunc Gets the currently selected magnification
//@rdesc The currently selected magnification.
inline int CODZoomDlg::GetMagnification() const
{
	return m_nMagnification;
}

//@mfunc Sets the current magnification
//@rdesc void
//@parm The new magnification value.
inline void CODZoomDlg::SetMagnification(const int nMagnification)
{
	m_nMagnification = nMagnification;
}

//@mfunc Sets the allowable magnification range.
//@rdesc void
//@parm The minimum allowable magnification value.
//@parm The maximum allowable magnification value.
inline void CODZoomDlg::SetRange(const int nMin, const int nMax)
{
	m_nMinMagnification = nMin;
	m_nMaxMagnification = nMax;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODZOOMDLG_H__

/////////////////////////////////////////////////////////////////////////////
