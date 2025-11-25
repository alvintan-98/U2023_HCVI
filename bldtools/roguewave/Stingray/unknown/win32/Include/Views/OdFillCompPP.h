/////////////////////////////////////////////////////////////////////////////
//@doc CODFillCompPP
//@module OdFillCompPP.h | Interface of the <c CODFillCompPP> class.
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
#ifndef __ODFILLCOMPPP_H__
#define __ODFILLCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@struct OD_FILLPPDATA | Used for passing data to and from a CODFillCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_FILLPPDATA
{
	BOOL bModify;           //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	COLORREF clrFG;         //@field Fill foreground color.
	COLORREF clrBG;         //@field Fill background color.
	int nHatch;             //@field Fill hatch style.
	BOOL bTransparent;      //@field Indicates whether transparent fill is to be used.
	BOOL bBGTransparent;    //@field Indicates whether fill background is transparent or contains the background fill color.

	BOOL bSelFGColor;       //@field When passing data to CODFillCompPP, indicates whether foreground fill color is shared amongst components.  When receiving data from CODFillCompPP, indicates whether foreground fill color has been changed by the user.
	BOOL bSelBGColor;       //@field When passing data to CODFillCompPP, indicates whether background fill color is shared amongst components.  When receiving data from CODFillCompPP, indicates whether background fill color has been changed by the user.
	BOOL bSelHatch;         //@field When passing data to CODFillCompPP, indicates whether fill hatch style is shared amongst components.  When receiving data from CODFillCompPP, indicates whether fill hatch style has been changed by the user.
	BOOL bSelTransparent;   //@field When passing data to CODFillCompPP, indicates whether transparent fill is shared amongst components.  When receiving data from CODFillCompPP, indicates whether transparent fill flag has been changed by the user.
	BOOL bSelBGTransparent; //@field When passing data to CODFillCompPP, indicates whether background fill transparency is shared amongst components.  When receiving data from CODFillCompPP, indicates whether background fill transparency has been changed by the user.
} OD_FILLPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODFillCompPP dialog

//@class Generates a component fill property page.
//@base public | CPropertyPage
class CODFillCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODFillCompPP)

// Construction
public:
	//@cmember
	/* CODFillCompPP Constructor. */
	CODFillCompPP(OD_FILLPPDATA* pInitData=NULL);

	//@cmember
	/* CODFillCompPP Destructor. */
	~CODFillCompPP();

	//@cmember
	/* CODFillCompPP initialization data. */
	OD_FILLPPDATA* m_pInitData;

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_FILL	//@@emem ID of Fill properties dialog resource.
	};

	//@cmember
	/* Foreground color well button. */
	sfl::SECWellButton m_wndFGColor;

	//@cmember
	/* Background color well button. */
	sfl::SECWellButton m_wndBGColor;

	//@cmember
	/* Current fill transparency value. */
	BOOL	m_bTransparent;

	//@cmember
	/* Current fill background transparency value. */
	BOOL	m_bBGTransparent;

	//@cmember
	/* Current fill hatch style. */
	int m_nHatch;

	//@cmember
	/* Index of hatch listbox current selection. */
	int m_nHatchSel;

	//{{AFX_DATA(CODFillCompPP)
	//}}AFX_DATA

	//@cmember
	/* Hatch owner-draw listbox. */
	CODHatchLB m_wndHatchLB;

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODFillCompPP)
	//}}AFX_VIRTUAL

	//@cmember
	/* Called on dialog box initialization (i.e. on activation of property page). */
	virtual BOOL OnInitDialog();

// Implementation
public:

	//@cmember
	/* Initializes property page based on data contained in passed 
	   <t OD_FILLPPDATA> structure. */
	void InitializePP(OD_FILLPPDATA* pData);

	//@cmember
	/* Returns user property selections 
	   (see <t OD_FILLPPDATA> for more information). */
	void GetData(OD_FILLPPDATA& changes);

	//@cmember
	/* Resets the property page changed flags
	   (generally called after an Apply-Now operation). */
	void ResetChgFlags();

protected:

	//@cmember
	/* CODFillCompPP exit data (saved here after dialog window is closed). */
	OD_FILLPPDATA* m_pExitData;

	//@cmember
	/* Current fill foreground color. */
	COLORREF m_clrFG;

	//@cmember
	/* Current fill background color. */
	COLORREF m_clrBG;

	//@cmember
	/* Indicates if fill foreground color has been changed by user. */
	BOOL m_bFGColorChanged;

	//@cmember
	/* Indicates if fill background color has been changed by user. */
	BOOL m_bBGColorChanged;

	//@cmember
	/* Indicates if fill hatch style has been changed by user. */
	BOOL m_bHatchChanged;

	//@cmember
	/* Indicates if fill transparency has been changed by user. */
	BOOL m_bTranspChanged;

	//@cmember
	/* Indicates if background fill transparency has been changed by user. */
	BOOL m_bBGTranspChanged;

	//@cmember
	/* Called when user selects new foreground or background color. */
	afx_msg LRESULT OnColorChange(WPARAM wParam, LPARAM lParam);

	//@cmember
	/* Called when fill transparency has been selected/deselected. */
	afx_msg void OnTranspBtn();

	//@cmember
	/* Called when background fill transparency has been selected/deselected. */
	afx_msg void OnTranspBGBtn();

	//@cmember
	/* Called when user changes the current fill hatch style. */
	afx_msg void OnHatchSelect();

	//@cmember
	/* Called when dialog window is destroyed. */
	afx_msg void OnDestroy();

	// Generated message map functions
	//{{AFX_MSG(CODFillCompPP)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODFILLCOMPPP_H__
