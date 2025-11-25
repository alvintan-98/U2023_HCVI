/////////////////////////////////////////////////////////////////////////////
//@doc CODComponentDlg
//@module OdComponentDlg.h | Interface of the <c CODComponentDlg> class.
// 
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
// 
// Author: William Loeb
// <nl>Created: 11/97
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCOMPONENTDLG_H__
#define __ODCOMPONENTDLG_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include "Views\OdComponentLb.h"

/////////////////////////////////////////////////////////////////////////////
// CODComponentDlg dialog

//@class A dialog showing a list of components. The properties may be shown
//    for components, the viewport may be centered over selected components,
//    or components may be deleted.
//@base public | CDialog
class CODComponentDlg : public CDialog
{
// Construction
public:
	// Constructor.
	CODComponentDlg(CWnd* pParent = NULL);
	// Destructor.
	virtual ~CODComponentDlg();

// Dialog Data
	//@cmember,menum
	/* Component list dialog resource ID. */
		enum {
		IDD = IDD_OD_COMPONENT_LIST   //@@emem ID of component list dialog resource.
	};
	//@cmember
	/* The list box showing the components. */
	CODComponentLB m_lbComponents;
	//@cmember
	/* The "Go To" button. */
	CButton		m_btnGoto;
	//@cmember
	/* The "Properties..." button. */
	CButton		m_btnProperties;
	//@cmember
	/* The "Delete" button. */
	CButton		m_btnDelete;

	//{{AFX_DATA(CODComponentDlg)
	//}}AFX_DATA

// Overrides
protected:
	//@cmember
	/* Do dialog data exchange. */
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODComponentDlg)
	//}}AFX_VIRTUAL

// Atrtibutes
protected:
	//@cmember
	/* A pointer to the model the components are a part of. */
	CODModel* m_pModel;
	//@cmember
	/* A pointer to the viewport (for the GoTo command). */
	CODViewport* m_pViewport;
	//@cmember
	/* The set of components to display in the list box. */
	CODComponentSet m_setComponents;

public:
	//@cmember
	/* Gets the model the components are a part of. */
	CODModel* GetModel();
	//@cmember
	/* Sets the model the components are a part of. */
	void SetModel(CODModel* pModel);
	//@cmember
	/* Gets the viewport (for the GoTo command). */
	CODViewport* GetViewport();
	//@cmember
	/* Sets the viewport (for the GoTo command). */
	void SetViewport(CODViewport* pViewport);

	//@cmember
	/* Gets a pointer to the set of components. */
	CODComponentSet* GetComponents();
	//@cmember
	/* Sets the components to be listed. */
	void SetComponents(CODComponentSet* pCompSet);

// Implementation
protected:

	// Generated message map functions
	//{{AFX_MSG(CODComponentDlg)
	//@cmember
	/* Initializes the dialog. */
	virtual BOOL OnInitDialog();
	//@cmember
	/* Shows the properties of a component. */
	afx_msg void OnProperties();
	//@cmember
	/* Deletes a component. */
	afx_msg void OnDelete();
	//@cmember
	/* Centers the viewport on the component. */
	afx_msg void OnGoTo();
	//}}AFX_MSG

	//@cmember
	/* Flag set to non-zero after component is initialized. */
	BOOL m_bInitialized;

	//@cmember
	/* Handle WM_SIZE message. */
	afx_msg void OnSize(UINT /*nType*/, int cx, int cy);
	//@cmember
	/* Handle WM_SIZING message. */
	afx_msg void OnSizing(UINT nSide, LPRECT lpRect);

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
// CODComponentDlg inline methods

//@mfunc Gets the model the components are a part of.
//@rdesc A pointer to the model.
inline CODModel* CODComponentDlg::GetModel()
{
	return m_pModel;
}

//@mfunc Gets the viewport the components are a part of.
//@rdesc A pointer to the viewport.
inline CODViewport* CODComponentDlg::GetViewport()
{
	return m_pViewport;
}

//@mfunc Gets the set of components listed in the dialog.
//@rdesc A pointer to the component set.
inline CODComponentSet* CODComponentDlg::GetComponents()
{
	return &m_setComponents;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPONENTDLG_H__

/////////////////////////////////////////////////////////////////////////////
