/////////////////////////////////////////////////////////////////////////////
//@doc CODDefPropSheet
//@module OdDefPropSheet.h | Interface of the <c CODDefPropSheet> class.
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
// <nl>Created: 3/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDEFPROPSHEET_H__
#define __ODDEFPROPSHEET_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDefPropSheet

//@class Generates a property sheet for setting default component properties.
//@base public | CODCompPropSheet
class CODDefPropSheet : public CODCompPropSheet
{
	DECLARE_DYNAMIC(CODDefPropSheet)

// Construction
public:

	//@cmember
	/* Constructor */
	CODDefPropSheet(CODPropertySet* pPropSet, CODViewport* pViewport,
		LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

	//@cmember
	/* Constructor */
	CODDefPropSheet(CODPropertySet* pPropSet, CODViewport* pViewport,
		UINT nIDCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:

// Operations
protected:

// Overrides
public:

	//@cmember
	/* Creates a modal component property sheet. */
	virtual SEC_INT DoModal();

	//@cmember
	/* Creates a modeless component property sheet. */
	virtual BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)1, DWORD dwExStyle = 0);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODDefPropSheet)
	//}}AFX_VIRTUAL

// Implementation
public:

	//@cmember
	/* CODDefPropSheet destructor. */
	virtual ~CODDefPropSheet();

protected:
	//@cmember
	/* OK button event handler. */
	virtual void OnOK();

	//@cmember
	/* Cancel button event handler. */
	virtual void OnCancel();

	//@cmember
	/* Apply-Now button event handler. */
	virtual void OnApply();

	//@cmember
	/* A pointer to the properties to be changed by this command. */
	CODPropertySet* m_pProperties;

	// Generated message map functions
protected:

	//{{AFX_MSG(CODDefPropSheet)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDEFPROPSHEET_H__
