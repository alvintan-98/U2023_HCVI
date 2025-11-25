/////////////////////////////////////////////////////////////////////////////
//@doc CODEditCompPP
//@module OdEditCompPP.h | Interface of the <c CODEditCompPP> class.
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

#ifndef __ODEDITCOMPPP_H__
#define __ODEDITCOMPPP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@struct OD_EDITPPDATA | Used for passing data to and from a CODEditCompPP property page.
//@comm   When passing data to the property page, the bSelX members are set to
//          FALSE if their corresponding initialization values are not shared
//          amongst all the components being modified to which the value
//          applies.  When data is passed back from the property page, the
//          bSelX members indicate whether their corresponding values were
//          changed by the user.  If no values have been changed, the bModified
//          field will be set to FALSE and no other values will be passed back
//          (i.e. if bModified is FALSE when data is passed back, the remainder
//          of the data contained in the structure should be ignored).
typedef struct tagOD_EDITPPDATA
{
	BOOL bModify;           //@field When passing data to property page, indicates if component selection is to be enabled.  When retrieving data from property page, indicates if values have been changed (values are invalid in this case if the flag is set to FALSE).

	BOOL bAllowPropChg;     //@field Allow property changes.
	BOOL bReadOnly;         //@field Read-only mode.
	BOOL bAllowMove;        //@field Allow component to be moved.
	BOOL bAllowRotate;      //@field Allow component to be rotated.
	BOOL bAllowScale;       //@field Allow component to be scaled.
	BOOL bAllowSelect;      //@field Allow component to be selected.
	BOOL bAllowStretch;	    //@field Allow component to be stretched.
	BOOL bAllowVertexEdit;  //@field Allow editing of component vertices.
	BOOL bAllowContainment; //@field Allow component to contain other components.

	BOOL bSelPropChg;       //@field When passing data to CODEditCompPP, indicates whether the allow-property-change field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-property-change field has been changed by the user.
	BOOL bSelReadOnly;      //@field When passing data to CODEditCompPP, indicates whether the read-only field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the read-only field has been changed by the user.
	BOOL bSelMove;          //@field When passing data to CODEditCompPP, indicates whether the allow-move field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-move field has been changed by the user.
	BOOL bSelRotate;        //@field When passing data to CODEditCompPP, indicates whether the allow-rotate field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-rotate field has been changed by the user.
	BOOL bSelScale;         //@field When passing data to CODEditCompPP, indicates whether the allow-scale field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-scale field has been changed by the user.
	BOOL bSelSelect;        //@field When passing data to CODEditCompPP, indicates whether the allow-stretch field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-select field has been changed by the user.
	BOOL bSelStretch;       //@field When passing data to CODEditCompPP, indicates whether the allow-stretch field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the allow-stretch field has been changed by the user.
	BOOL bSelVertexEdit;    //@field When passing data to CODEditCompPP, indicates whether the vertex-edit field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the vertex-edit field has been changed by the user.
	BOOL bSelContainment;   //@field When passing data to CODEditCompPP, indicates whether the containment field is shared amongst components.  When receiving data from CODEditCompPP, indicates whether the containment field has been changed by the user.
} OD_EDITPPDATA;

/////////////////////////////////////////////////////////////////////////////
// CODEditCompPP dialog

//@class Generates a component edit properties property page.
//@base public | CPropertyPage
class CODEditCompPP : public CPropertyPage
{
	DECLARE_DYNCREATE(CODEditCompPP)

// Construction
public:

	//@cmember
	/* CODEditCompPP constructor */
	CODEditCompPP(OD_EDITPPDATA* pInitData=NULL);

	//@cmember
	/* CODEditCompPP destructor */
	~CODEditCompPP();

	//@cmember
	/* CODEditCompPP initialization data structure. */
	OD_EDITPPDATA* m_pInitData;

// Dialog Data

	//@cmember,menum
	/* Property page resource ID. */
	enum {
		IDD = IDD_OD_COMPPROPPAGE_EDIT	//@@emem ID of Edit properties dialog resource.
	};

	//@cmember
	/* Allow moves (current selection). */
	BOOL	m_bAllowMove;

	//@cmember
	/* Allow property changes (current selection). */
	BOOL	m_bAllowPropChg;

	//@cmember
	/* Read-only mode (current selection). */
	BOOL	m_bReadOnly;

	//@cmember
	/* Allow rotation (current selection). */
	BOOL	m_bAllowRotate;

	//@cmember
	/* Allow scale (current selection). */
	BOOL	m_bAllowScale;

	//@cmember
	/* Allow select (current selection). */
	BOOL	m_bAllowSelect;

	//@cmember
	/* Allow stretch (current selection). */
	BOOL	m_bAllowStretch;

	//@cmember
	/* Allow vertex editing (current selection). */
	BOOL	m_bAllowVertexEdit;

	//@cmember
	/* Allow containment (current selection). */
	BOOL	m_bAllowContainment;

	//{{AFX_DATA(CODEditCompPP)
	//}}AFX_DATA

// Operations
public:

	//@cmember
	/* Initializes property page based on data contained in passed <t OD_EDITPPDATA> structure. */
	void InitializePP(OD_EDITPPDATA* pData);

	//@cmember
	/* Returns user property selections (see <t OD_EDITPPDATA> for more information). */
	void GetData(OD_EDITPPDATA& changes);

	//@cmember
	/* Resets the property page changed flags (generally called after an Apply-Now operation). */
	void ResetChgFlags();

	//@cmember
	/* Disables 3-State mode in a button control. */
	void Disable3State(int nID);

// Overrides
protected:

	//@cmember
	/* Performs dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);   // DDX/DDV support

	// ClassWizard generate virtual function overrides
	//{{AFX_VIRTUAL(CODEditCompPP)
	//}}AFX_VIRTUAL

	virtual BOOL OnInitDialog();

// Implementation
protected:

	//@cmember
	/* CODEditCompPP exit data (saved here after dialog window is closed). */
	OD_EDITPPDATA* m_pExitData;

	//@cmember
	/* Indicates if allow-property-change field has been changed by user. */
	BOOL m_bPropChgChanged;

	//@cmember
	/* Indicates if read-only field has been changed by user. */
	BOOL m_bReadOnlyChanged;

	//@cmember
	/* Indicates if allow-move field has been changed by user. */
	BOOL m_bMoveChanged;

	//@cmember
	/* Indicates if allow-rotate field has been changed by user. */
	BOOL m_bRotateChanged;

	//@cmember
	/* Indicates if allow-scale field has been changed by user. */
	BOOL m_bScaleChanged;

	//@cmember
	/* Indicates if allow-selection field has been changed by user. */
	BOOL m_bSelectChanged;

	//@cmember
	/* Indicates if allow-stretch field has been changed by user. */
	BOOL m_bStretchChanged;

	//@cmember
	/* Indicates if allow-vertex-editing field has been changed by user. */
	BOOL m_bVertexEditChanged;

	//@cmember
	/* Indicates if allow-containment field has been changed by user. */
	BOOL m_bContainmentChanged;

	//@cmember
	/* Called when allow-move button is clicked. */
	afx_msg void OnMoveBtn();

	//@cmember
	/* Called when allow-property-change button is clicked. */
	afx_msg void OnPropChgBtn();

	//@cmember
	/* Called when read-only button is clicked. */
	afx_msg void OnReadOnlyBtn();

	//@cmember
	/* Called when allow-rotate button is clicked. */
	afx_msg void OnRotateBtn();

	//@cmember
	/* Called when allow-scale button is clicked. */
	afx_msg void OnScaleBtn();

	//@cmember
	/* Called when allow-selection button is clicked. */
	afx_msg void OnSelectBtn();

	//@cmember
	/* Called when allow-stretch button is clicked. */
	afx_msg void OnStretchBtn();

	//@cmember
	/* Called when allow-vertex-editing button is clicked. */
	afx_msg void OnVertexEditBtn();

	//@cmember
	/* Called when allow-containment button is clicked. */
	afx_msg void OnContainmentBtn();

	//@cmember
	/* Called when window is destroyed. */
	afx_msg void OnDestroy();

	// Generated message map functions
	//{{AFX_MSG(CODEditCompPP)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODEDITCOMPPP_H__
  
