/////////////////////////////////////////////////////////////////////////////
//@doc CODLineCompPP
//@module OdLineCompPP.h | Interface of the <c CODLineCompPP> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: Matthew Mead
// <nl>Created: 2/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODLINECOMPPP_H__
#define __ODLINECOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@struct OD_LINEPPDATA | Used for passing data to and from a CODLineCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_LINEPPDATA
{
	BOOL bModify;          //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	COLORREF clrLine;      //@field Component line color.
	int nLineStyle;        //@field Component line style.
	int nLineSize;         //@field Component line size.
	BOOL bTransparent;     //@field Component line transparency.

	BOOL bSelColor;        //@field When passing data to CODLineCompPP, indicates whether the line color is shared amongst components.  When receiving data from CODLineCompPP, indicates whether the line color has been changed by the user.
	BOOL bSelStyle;        //@field When passing data to CODLineCompPP, indicates whether the line style is shared amongst components.  When receiving data from CODLineCompPP, indicates whether the line style has been changed by the user.
	BOOL bSelSize;         //@field When passing data to CODLineCompPP, indicates whether the line size is shared amongst components.  When receiving data from CODLineCompPP, indicates whether the line size has been changed by the user.
	BOOL bSelTransparent;  //@field When passing data to CODLineCompPP, indicates whether the line transparency is shared amongst components.  When receiving data from CODLineCompPP, indicates whether the line transparency has been changed by the user.
} OD_LINEPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODLineCompPP dialog

//@class Component line style property page.
//@base public | CPropertyPage
class CODLineCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODLineCompPP)

// Construction
public:

	//@cmember
	/* CODLineCompPP Constructor. */
	CODLineCompPP(OD_LINEPPDATA* pInitData=NULL);

	//@cmember
	/* CODLineCompPP Destructor. */
	~CODLineCompPP();

	//@cmember
	/* CODLineCompPP initialization data. */
	OD_LINEPPDATA* m_pInitData;

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_LINE	//@@emem ID of Line properties dialog resource.
	};

	//@cmember
	/* Current line style selection. */
	int m_nStyleSel;

	//@cmember
	/* Current line size selection. */
	int m_nSizeSel;

	//@cmember
	/* Current transparency selection. */
	int m_bTransparent;

	//@cmember
	/* Line color well button. */
	sfl::SECWellButton m_wndColor;

	//{{AFX_DATA(CODLineCompPP)
	//}}AFX_DATA

// Overrides
protected:

	// Do dialog data exchange.
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODLineCompPP)
	//}}AFX_VIRTUAL

// Implementation
public:

	//@cmember
	/* Initializes property page based on data contained in passed <t OD_LINEPPDATA> structure. */
	void InitializePP(OD_LINEPPDATA* pData);

	//@cmember
	/* Returns user property selections (see <t OD_LINEPPDATA> for more information). */
	void GetData(OD_LINEPPDATA& changes);

	//@cmember
	/* Resets the property page changed flags (generally called after an Apply-Now operation). */
	void ResetChgFlags();

protected:

	//@cmember
	/* CODLineCompPP exit data (saved here after dialog window is closed). */
	OD_LINEPPDATA* m_pExitData;

	//@cmember
	/* Line style owner-draw list box. */
	CODLineStyleLB m_wndLineStyle;

	//@cmember
	/* Line size owner-draw list box. */
	CODLineSizeLB m_wndLineSize;

	//@cmember
	/* Currently selected line size. */
	int m_nLineSize;

	//@cmember
	/* Currently selected line style. */
	int m_nLineStyle;

	//@cmember
	/* Currently selected line color. */
	COLORREF m_clrLine;

	//@cmember
	/* Indicates if line color has been changed by user. */
	BOOL m_bColorChanged;

	//@cmember
	/* Indicates if line style has been changed by user. */
	BOOL m_bStyleChanged;

	//@cmember
	/* Indicates if line size has been changed by user. */
	BOOL m_bSizeChanged;

	//@cmember
	/* Indicates if line transparency has been changed by user. */
	BOOL m_bTransparentChanged;

	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();

	//@cmember
	/* Called on line style selection. */
	afx_msg void OnStyleSelect();

	//@cmember
	/* Called on line size change. */
	afx_msg void OnSizeChange();

	//@cmember
	/* Called on line size change. */
	afx_msg void OnTransparentChange();

	//@cmember
	/* Called on window destroy. */
	afx_msg void OnDestroy();

	// Generated message map functions
	//{{AFX_MSG(CODLineCompPP)
	//}}AFX_MSG

	//@cmember
	/* Called when user selects new line color */
	LRESULT OnColorChange(WPARAM /*wParam*/, LPARAM lParam);

	DECLARE_MESSAGE_MAP()

};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINECOMPPP_H__
