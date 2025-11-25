/////////////////////////////////////////////////////////////////////////////
//@doc CODPosSizeCompPP
//@module OdPosSizeCompPP.h | Interface of the <c CODPosSizeCompPP> class.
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
// <nl>Created: 5/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODPOSSIZECOMPPP_H__
#define __ODPOSSIZECOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@struct OD_POSSIZEPPDATA | Used for passing data to a CODLineCompPP property page.
typedef struct
{
	CODMeasure left;        //@field Left position.
	CODMeasure top;         //@field Top position.
	CODMeasure width;       //@field Width measurement.
	CODMeasure height;      //@field Height measurement.
} OD_POSSIZEPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODPosSizeCompPP dialog

//@class Displays the position and size of an object.
//@base public | CPropertyPage
class CODPosSizeCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODPosSizeCompPP)

// Construction
public:

	//@cmember
	/* CODPosSizeCompPP constructor */
	CODPosSizeCompPP(OD_POSSIZEPPDATA* pInitData = NULL);

	//@cmember
	/* CODPosSizeCompPP destructor */
	~CODPosSizeCompPP();

	void SetData(OD_POSSIZEPPDATA* pData);

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_POSSIZE	//@@emem ID of Position and Size properties dialog resource.
	};

	//{{AFX_DATA(CODPosSizeCompPP)
	float m_fLeft;
	CString m_strLeftUnits;
	float m_fTop;
	CString m_strTopUnits;
	float m_fWidth;
	CString m_strWidthUnits;
	float m_fHeight;
	CString m_strHeightUnits;
	//}}AFX_DATA

// Operations
public:

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);   // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODPosSizeCompPP)
	//}}AFX_VIRTUAL

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CODPosSizeCompPP)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPOSSIZECOMPPP_H__
