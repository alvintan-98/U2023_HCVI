/////////////////////////////////////////////////////////////////////////////
//@doc CODCompPropSheet
//@module OdCompPropSheet.h | Interface of the <c CODCompPropSheet> class.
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
#ifndef __ODCOMPPROPSHEET_H__
#define __ODCOMPPROPSHEET_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@enum OD_PROPPAGESEL | Property sheet flags; used to select which of the
//    available property pages are to be made available to the user when
//    using a CODCompPropSheet property sheet.
const enum OD_PROPPAGESEL {
	OD_PROPPAGE_NAME           = 0x00000001, //@emem Show the component name property page.
	OD_PROPPAGE_TEXT           = 0x00000002, //@emem Show the component text field in the name property page.
	OD_PROPPAGE_TRANSPARENCY   = 0x00000004, //@emem Show the bitmap transparency field in the name property page.
	OD_PROPPAGE_EDIT           = 0x00000008, //@emem Show the component edit properties property page.
	OD_PROPPAGE_LABELS         = 0x00000010, //@emem Show the label orientation property page.
	OD_PROPPAGE_LINE           = 0x00000020, //@emem Show the line properties property page.
	OD_PROPPAGE_FILL           = 0x00000040, //@emem Show the fill properties property page.
	OD_PROPPAGE_FONT           = 0x00000080, //@emem Show the font properties property page.
	OD_PROPPAGE_POSSIZE        = 0x00000100, //@emem Show the position and size page.
	OD_PROPPAGE_ACTIVEX        = 0x00000200, //@emem Show the ActiveX properties.
	OD_PROPPAGE_ALL            = 0xFFFFFFFF, //@emem Show all applicable property pages.
};

#ifdef _OVPRO
class CODAxPP;  // forward declaration
#endif


//////////////////////
//@class IODCustomPP
//
//This class is an interface class that all custom
//property pages should inheritate from
//the Property Sheet class casts customized property pages
//into IODCustomPP to call read data and apply data
class IODCustomPP  
{
public:

	virtual void ReadData(CODComponentSet* pSet) = 0;
	virtual void ApplyData(CODComponentSet* pSet, CODPropertyCommand* pCmd) = 0; 
	virtual BOOL IsModified() = 0;
};


/////////////////////////////////////////////////////////////////////////////
// CODCompPropSheet
//
//@class Generates a property sheet for setting diagram component properties.
//@base public | CPropertySheet
//
class CODCompPropSheet : public CPropertySheet, public sfl::IMvcUndoRedo
{
	DECLARE_DYNAMIC(CODCompPropSheet)

// Construction
public:

	//@cmember
	/* Constructor */
	CODCompPropSheet(CODComponentSet* pCompSet, CODViewport* pViewport,
		LPCTSTR pszCaption, UINT nPageFlags = OD_PROPPAGE_ALL,
		CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

	//@cmember
	/* Constructor */
	CODCompPropSheet(CODComponentSet* pCompSet, CODViewport* pViewport,
		UINT nIDCaption, UINT nPageFlags = OD_PROPPAGE_ALL,
		CWnd* pParentWnd = NULL, UINT iSelectPage = 0);

// Attributes
public:

// Operations
protected:

	//@cmember
	/* Recursive routine which gets the child components of the passed */
	//    components.
	void GetCompList(CODComponent* pComp, CODComponentSet* pSet, BOOL bCheckReadOnly = FALSE);

	/////////////////////////////////////////////////////////////////////////
	// IMvcUndoRedo interface

	//@cmember
	/* Execute and log a command */
	virtual BOOL Do(sfl::MvcCommand* pCmd);
	//@cmember
	/* Undo a command */
	virtual sfl::MvcCommand* Undo();
	//@cmember
	/* Redo a command */
	virtual sfl::MvcCommand* Redo();
	//@cmember
	/* What is the next command on the undo stack */
	virtual sfl::MvcCommand* PeekUndo();
	//@cmember
	/* What is the next command on the redo stack */
	virtual sfl::MvcCommand* PeekRedo();

// Overrides
public:

	//@cmember
	/* Creates a modal component property sheet. */
	virtual SEC_INT DoModal();

	//@cmember
	/* Creates a modeless component property sheet. */
	virtual BOOL Create(CWnd* pParentWnd = NULL, DWORD dwStyle = (DWORD)1, DWORD dwExStyle = 0);

	void SetComponents(CODComponentSet* pCompSet);

protected:

	//@cmember
	/* Process control command messages. */
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CODCompPropSheet)
	//}}AFX_VIRTUAL

// Implementation
public:

	//@cmember
	/* Set the referenced diagram viewport. */
	void SetViewport(CODViewport* pViewport);

	//@cmember
	/* Get the referenced diagram model. */
	CODModel* GetModel() const;

	//@cmember
	/* CODCompPropSheet destructor. */
	virtual ~CODCompPropSheet();

	//@cmember
	/* Add a custom PP to the custom Page array*/
	virtual void AddCustomPage(CPropertyPage* pPage);

	//@cmember
	/* Add all custom pages, called by DoModal() */
	virtual void AddCustomPages();

	//@cmember
	/* Apply all the custom pages at the end of DoApply() */
	virtual BOOL ApplyCustomPages(CODMacroCommand* pMacroCmd);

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
	/* WM_DESTROY event handler. */
	afx_msg void OnDestroy();

	//@cmember
	/* Initializes property sheet with component properties. */
	virtual void Init(UINT nPageInitFlags = OD_PROPPAGE_ALL);

	//@cmember
	/* Initializes property sheet with properties from property set. */
	virtual void Init(CODPropertySet* pPropSet, UINT nPageInitFlags = OD_PROPPAGE_ALL);

	//@cmember
	/* Create a command object to update the components with the current changes. */
	CODCommand* CreateChangeCommand();

	//@cmember
	/* Apply user selections to property set. */
	virtual void ChangeProperties(CODPropertySet* pPropSet);

	// Property pages

#ifdef _OVPRO
	//@cmember
	/* ActiveX property page. */
	CODAxPP* m_pwndAxPage;
#endif

	/* Name property page. */
	CODGeneralCompPP* m_pwndGenPage;

	//@cmember
	/* Edit property page. */
	CODEditCompPP* m_pwndEditPage;

	//@cmember
	/* Text property page. */
	CODTextCompPP* m_pwndTextPage;

	//@cmember
	/* Label property page. */
	CODLabelCompPP* m_pwndLabelPage;

	//@cmember
	/* Line property page. */
	CODLineCompPP* m_pwndLinePage;

	//@cmember
	/* Fill property page. */
	CODFillCompPP* m_pwndFillPage;

	//@cmember
	/* Font property page. */
	CODFontCompPP* m_pwndFontPage;

	//@cmember
	/* Position and size property page. */
	CODPosSizeCompPP* m_pwndPosSizePage;

	//@cmember
	/* Flag set if Apply-Now changes have been made. */
	BOOL m_bApplyMade;			// Signals if apply-now has been performed

	//@cmember
	/* Undoes changes to components made after Apply-Now command handling. */
	void UndoApplyChanges();	// Undo changes made on Apply-Now

	//@cmember
	/* Undoes changes to properties made after Apply-Now command handling. */
	void UndoApplyChanges(CODPropertySet* pPropSet);	// Undo changes made on Apply-Now

	//@cmember
	/* Diagram viewport that owns this property sheet. */
	CODViewport* m_pViewport;

	//@cmember
	/* Diagram model containing components. */
	CODModel* m_pModel;		 // Diagram model

	//@cmember
	/* Components acted upon by property sheet. */
	CODComponentSet m_setComponents;

	//@cmember
	/* Options to be presented on property sheet. */
	UINT m_nPageFlags;

	// Structures through which prop page data will be loaded/recovered
	//@cmember
	/* Used to set/retrieve Name property page data. */
	OD_GENERALPPDATA* m_pGenData;
	//@cmember
	/* Used to set/retrieve Edit property page data. */
	OD_EDITPPDATA* m_pEditData;
	//@cmember
	/* Used to set/retrieve Text property page data. */
	OD_TEXTPPDATA* m_pTextData;
	//@cmember
	/* Used to set/retrieve Edit property page data. */
	OD_LABELPPDATA* m_pLabelData;
	//@cmember
	/* Used to set/retrieve Line property page data. */
	OD_LINEPPDATA* m_pLineData;
	//@cmember
	/* Used to set/retrieve Fill property page data. */
	OD_FILLPPDATA* m_pFillData;
	//@cmember
	/* Used to set/retrieve Font property page data. */
	OD_FONTPPDATA* m_pFontData;
	//@cmember
	/* Used to set/retrieve Position and size property page data. */
	OD_POSSIZEPPDATA* m_pPosSizeData;

	//@cmember
	/* Component name, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strName;
	//@cmember
	/* Old component name, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strOldName;
	//@cmember
	/* Component type, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strType;
	//@cmember
	/* Old component type, used to initialize property sheet when a 
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strOldType;
	//@cmember
	/* Component text, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strText;
	//@cmember
	/* Old component text, used to initialize property sheet when a 
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	CString m_strOldText;
	//@cmember
	/* Component transparency, used to initialize property sheet when a 
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	BOOL m_bTransparent;
	//@cmember
	/* Old component transparency, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	BOOL m_bOldTransparent;
	//@cmember
	/* Component transparency color, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	COLORREF m_clrTransparent;
	//@cmember
	/* Old component transparency color, used to initialize property sheet when a
	   property set is used rather than a component set (this value is
	   not actually an OD property). */
	COLORREF m_clrOldTransparent;

	//@cmember
	/* Maps components to their saved names. */
	CMap<CODComponent*,CODComponent*,BOOL,BOOL> m_mapReadOnly;

	//@cmember
	/* Maps saved properties to their respective components. */
	CMap<CODProperty*,CODProperty*,CODComponent*,CODComponent*> m_mapOldProps;
	//@cmember
	/* Maps saved properties to their counterpart properties. */
	CMap<CODProperty*,CODProperty*,CODProperty*,CODProperty*> m_mapOldPropToProp;
	//@cmember
	/* Array of Custom Propertie Pages */
	CArray<CPropertyPage*, CPropertyPage*> m_CustomPages;

	//@cmember
	/* Transaction model used for apply. */
	sfl::MvcTransactionModel m_tm;

	// Generated message map functions
protected:

	//{{AFX_MSG(CODCompPropSheet)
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

#endif // __ODCOMPPROPSHEET_H__
