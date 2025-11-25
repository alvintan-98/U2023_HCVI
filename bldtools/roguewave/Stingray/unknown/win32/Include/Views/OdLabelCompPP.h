/////////////////////////////////////////////////////////////////////////////
//@doc CODLabelCompPP
//@module OdLabelCompPP.h | Interface of the <c CODGeneralCompPP> class.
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
#ifndef __ODLABELCOMPPP_H__
#define __ODLABELCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif //_OVDLL

//@struct OD_LABELPPDATA | Used for passing data to and from a CODLabelCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_LABELPPDATA
{
	BOOL bModify;                   //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	BOOL bOrientationEnabled;       //@field Flag indicating if label orientation is on or off
	OD_CONTROL_POINT nCtlPoint;     //@field Control point for bounds orientation (9 enumerated possible values).
	int nXOffset;                   //@field X offset from calculated orientation point.
	int nYOffset;                   //@field Y offset from calculated orientation point.
	int nPctAlong;                  //@field Percentage along line for line orientation.
	int nLineDistance;              //@field Distance from line for line orientation.

	BOOL bSelOrientationEnabled;    //@field When passing data to CODLabelCompPP, indicates whether the orientation flag is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the orientation flag has been changed by the user.
	BOOL bSelOrientation;           //@field When passing data to CODLabelCompPP, indicates whether the label orientation is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the label orientation has been changed by the user.
	BOOL bSelXOffset;               //@field When passing data to CODLabelCompPP, indicates whether the X offset from the label control point is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the X offset from the label control point has been changed by the user.
	BOOL bSelYOffset;               //@field When passing data to CODLabelCompPP, indicates whether the Y offset from the label control point is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the Y offset from the label control point has been changed by the user.
	BOOL bSelPctAlong;              //@field When passing data to CODLabelCompPP, indicates whether the percent field is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the percent field has been changed by the user.
	BOOL bSelLineDistance;          //@field When passing data to CODLabelCompPP, indicates whether the line distance field is shared amongst components.  When receiving data from CODLabelCompPP, indicates whether the line distance field has been changed by the user.
} OD_LABELPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODLabelCompPP dialog
//
//@class Label orientation property page
//@base public | CPropertyPage
//
class CODLabelCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODLabelCompPP)

// Construction
public:
	//@cmember
	/* CODLabelCompPP Constructor. */
	CODLabelCompPP(OD_LABELPPDATA* pInitData=NULL);

	//@cmember
	/* CODLabelCompPP Destructor. */
	~CODLabelCompPP();

	//@cmember
	/* CODLabelCompPP initialization data. */
	OD_LABELPPDATA* m_pInitData;

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_LABEL	//@@emem ID of Name properties dialog resource.
	};

	const enum {
		MinXOffset = -999,
		MaxXOffset = 999,
		MinYOffset = -999,
		MaxYOffset = 999,
	};

	//@cmember
	/* Flag that indicates if label orientation is on or off. */
	BOOL m_bOrientationEnabled;

	//@cmember
	/* The orientation of the label. */
	OD_CONTROL_POINT m_nCtlPoint;

	//@cmember
	/* The horizontal offset of the label. */
	int m_nXOffset;

	//@cmember
	/* The vertical offset of the label. */
	int m_nYOffset;

	//@cmember
	/* Percentage along line. */
	int m_nPctAlong;

	//@cmember
	/* Distance from line. */
	int m_nLineDistance;

	//@cmember
	/* Flag indicating if line orientation fields are to be shown. */
	BOOL m_bEnableLineOrientation;

	//{{AFX_DATA(CODLabelCompPP)
	//}}AFX_DATA

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);	 // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODLabelCompPP)
	//}}AFX_VIRTUAL

	//@cmember
	/* Called on dialog initialization. */
	virtual BOOL OnInitDialog();

// Implementation
public:

	//@cmember
	/* Initializes property page with values passed in <t OD_LABELPPDATA> structure. */
	void InitializePP(OD_LABELPPDATA* pData);

	//@cmember
	/* Retrieves user selections in passed <t OD_LABELPPDATA> structure. */
	void GetData(OD_LABELPPDATA& changes);

	//@cmember
	/* Resets all property-changed flags. */
	void ResetChgFlags();

	//@cmember
	/* Examines data and enables or disables controls accordingly. */
	void SetControlState();

protected:

	//@cmember
	/* CODLabelCompPP exit data (saved here after dialog window is closed). */
	OD_LABELPPDATA* m_pExitData;

	//@cmember
	/* Top left radio button value. */
	BOOL m_bTopLeft;
	//@cmember
	/* Top center radio button value. */
	BOOL m_bTopCenter;
	//@cmember
	/* Top right radio button value. */
	BOOL m_bTopRight;
	//@cmember
	/* Center left radio button value. */
	BOOL m_bCenterLeft;
	//@cmember
	/* Center radio button value. */
	BOOL m_bCenter;
	//@cmember
	/* Center right radio button value. */
	BOOL m_bCenterRight;
	//@cmember
	/* Bottom left radio button value. */
	BOOL m_bBottomLeft;
	//@cmember
	/* Bottom center radio button value. */
	BOOL m_bBottomCenter;
	//@cmember
	/* Bottom right radio button value. */
	BOOL m_bBottomRight;

	//@cmember
	/* Flag that indicates if orientation flag field has been changed. */
	BOOL m_bOrientationEnabledChanged;
	//@cmember
	/* Flag that indicates if orientation has been changed. */
	BOOL m_bCtlPointChanged;
	//@cmember
	/* Flag that indicates if x-offset field has been changed. */
	BOOL m_bXOffsetChanged;
	//@cmember
	/* Flag that indicates if y-offset field has been changed. */
	BOOL m_bYOffsetChanged;
	//@cmember
	/* Flag that indicates if percent along field has been changed. */
	BOOL m_bPctAlongChanged;
	//@cmember
	/* Flag that indicates if line distance field has been changed. */
	BOOL m_bLineDistanceChanged;

	// Generated message map functions
	//{{AFX_MSG(CODLabelCompPP)
	//@cmember
	/* Called on WM_DESTROY message. */
	afx_msg void OnDestroy();
	//@cmember
	/* Called on WM_KILLFOCUS message. */
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	//@cmember
	/* Called when orientation enabled checkbox is clicked. */
	afx_msg void OnOrientationFlagClick();
	//@cmember
	/* Called when orientation radio button is clicked. */
	afx_msg void OnCtlPointClick();
	//@cmember
	/* Called when x-offset field is changed. */
	afx_msg void OnXOffsetChg();
	//@cmember
	/* Called when y-offset field is changed. */
	afx_msg void OnYOffsetChg();
	//@cmember
	/* Called when percent along line field is changed. */
	afx_msg void OnPctAlongChg();
	//@cmember
	/* Called when line distance field is changed. */
	afx_msg void OnLineDistanceChg();
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLABELCOMPPP_H__
