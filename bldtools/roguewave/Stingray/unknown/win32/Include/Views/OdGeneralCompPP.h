/////////////////////////////////////////////////////////////////////////////
//@doc CODGeneralCompPP
//@module OdGeneralCompPP.h | Interface of the <c CODGeneralCompPP> class.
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
#ifndef __ODGENERALCOMPPP_H__
#define __ODGENERALCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif //_OVDLL

//@struct OD_GENERALPPDATA | Used for passing data to and from a CODGeneralCompPP property page.
//@comm    When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_GENERALPPDATA
{
	BOOL bModify;            //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	CString strName;         //@field Component name.
	CString strType;         //@field Component type (not altered by CODGeneralCompPP).
	BOOL bTransparent;       //@field Bitmap transparency.
	COLORREF clrTransparent; //@field Bitmap transparency.substitution color

	BOOL bHasBitmap;         //@field Indicates if text property applies to component(s).

	BOOL bSelName;           //@field When passing data to CODGeneralCompPP, indicates whether the component name is shared amongst components.  When receiving data from CODGeneralCompPP, indicates whether the component name has been changed by the user.
	BOOL bSelType;           //@field When passing data to CODGeneralCompPP, indicates whether the component type is different amongst the components.
	BOOL bSelTransparent;    //@field When passing data to CODGeneralCompPP, indicates whether the component transparency flag is shared amongst components.  When receiving data from CODGeneralCompPP, indicates whether the component transparency flag has been changed by the user.
	BOOL bSelTransparentClr; //@field When passing data to CODGeneralCompPP, indicates whether the component transparency color is shared amongst components.  When receiving data from CODGeneralCompPP, indicates whether the component transparency color has been changed by the user.
} OD_GENERALPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODGeneralCompPP dialog

//@class Component general properties property page
//@base public | CPropertyPage
class CODGeneralCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODGeneralCompPP)

// Construction
public:

	//@cmember
	/* CODGeneralCompPP Constructor. */
	CODGeneralCompPP(OD_GENERALPPDATA* pInitData=NULL);

	//@cmember
	/* CODGeneralCompPP Destructor. */
	~CODGeneralCompPP();

	//@cmember
	/* CODGeneralCompPP initialization data. */
	OD_GENERALPPDATA* m_pInitData;

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_GENERAL   //@@emem ID of Name properties dialog resource.
	};

	//@cmember
	/* Currently selected component name. */
	CString	m_strName;

	//{{AFX_DATA(CODGeneralCompPP)
	//}}AFX_DATA

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODGeneralCompPP)
	//}}AFX_VIRTUAL

	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();

// Implementation
public:

	//@cmember
	/* Initializes property page with values passed in 
	   <t OD_GENERALPPDATA> structure. */
	void InitializePP(OD_GENERALPPDATA* pData);

	//@cmember
	/* Retrieves user selections in passed <t OD_GENERALPPDATA> structure. */
	void GetData(OD_GENERALPPDATA& changes);

	//@cmember
	/* Resets all property-changed flags. */
	void ResetChgFlags();

protected:

	//@cmember
	/* CODGeneralCompPP exit data (saved here after dialog window is closed). */
	OD_GENERALPPDATA* m_pExitData;

	//@cmember
	/* Name edit box. */
	CEdit m_wndName;
	//@cmember
	/* Bitmap transparency color well button. */
	sfl::SECWellButton m_wndTranspClr;

	//@cmember
	/* Bitmap transparency flag (selected). */
	BOOL m_bTransparent;
	//@cmember
	/* Bitmap transparency color (selected). */
	COLORREF m_clrTransparent;

	//@cmember
	/* Indicates if name has been changed by user. */
	BOOL m_bNameChanged;
	//@cmember
	/* Indicates if bitmap transparency has been changed by the user. */
	BOOL m_bTranspChanged;
	//@cmember
	/* Indicates if the bitmap transparency color has been changed by the user. */
	BOOL m_bTranspClrChanged;

	//@cmember
	/* Called when user changes name in name textbox. */
	afx_msg void OnNameChange();
	//@cmember
	/* Called when user changes bitmap transparency. */
	afx_msg void OnTranspChanged();
	//@cmember
	/* Called when user changes bitmap transparency color. */
	LRESULT OnColorChange(WPARAM /*wParam*/, LPARAM /*lParam*/);

	//@cmember
	/* Called on window destroy. */
	afx_msg void OnDestroy();

	// Generated message map functions
	//{{AFX_MSG(CODGeneralCompPP)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODGENERALCOMPPP_H__
