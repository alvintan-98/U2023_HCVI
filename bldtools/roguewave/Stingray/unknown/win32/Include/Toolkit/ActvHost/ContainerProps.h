///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//

#ifndef _CONT_PROPERTIES_H
#define _CONT_PROPERTIES_H
#include "toolkit\ActvHost\PropListBox.h"
#include "toolkit\ActvHost\ahostres.h"

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

class SECScriptHostView;
class SECALangAwareObj;

#ifdef GetWindowStyle
#undef GetWindowStyle
#endif

/////////////////////////////////////////////////////////////////////////
enum { Border_Resizable, Border_Thin };
/////////////////////////////////////////////////////////////////////////
//available container properties
/////////////////////////////////////////////////////////////////////////
enum { cpID, cpColor, cpWidth, cpHeight, cpTitle, cpBorderStyle, cpMinimize, cpMaximize, cpWndRestoreType, cpActiveEngine };
/////////////////////////////////////////////////////////////////////////

class SECAContBrowser;

class SECAContainerProps : public CObject
{
	friend SECAContBrowser; //the only class that can modify this object
	DECLARE_SERIAL( SECAContainerProps )
	SECAContainerProps(); //ctor for de-serialization

public:
	const CSize	  &GetFormSize()     { return m_Size;		  }
	void  SetFormSize(const CSize& size) { m_Size=size; }
	const CString &GetInitialTitle() { return m_initialTitle; }
	void  SetTitle(LPCTSTR title)	 { m_initialTitle = title; }
	const BOOL TitleChangedByUser()	 { return m_fTitleChangedByUser; }
	const CString &GetNameInScript() { return m_nameInScript; }
	COLORREF	   GetColor()		 { return m_color;		  }
	DWORD		   GetWindowStyle();
	void 		   ModifyWindowStyle(DWORD& dwStyle);
	void		   SetWindowPlacement( WINDOWPLACEMENT wp ) { m_wp = wp; }
	const WINDOWPLACEMENT &GetWindowPlacement() { return m_wp; }
	BOOL		   NeedToRestoreWinPos() { return m_fRestoreWinPos; }
	BOOL		   CanRestoreWinPos();
	CString		   StyleFromIndex( int nStyleIndex );
	virtual CLSID  GetActiveEngineCLSID();

	//language specific stuff like function decalarations and syntax via this object
	virtual SECALangAwareObj* CreateLangAwareObject(); //called must delete returning pointer when no longer needed.
												   	  //can be NULL if active language is not supported.
	//methods
	void Serialize(CArchive& ar);
	void ResetToDefault();

protected:
	void ReadWindowPlacement (CArchive& ar);
	void WriteWindowPlacement(CArchive& ar);

protected:
	WORD	 m_wSchema; //MFC's versionable schema is not used
	CString  m_initialTitle;
	BOOL	 m_fTitleChangedByUser;	// User has explicitly modified title
	CString  m_nameInScript;		//same as ID
	COLORREF m_color;
	CSize	 m_Size;
	//window position
	WINDOWPLACEMENT	m_wp;
	BOOL	 m_fRestoreWinPos;
	//window styles
	DWORD	 m_dwWindowStyle;	//not displayed
	WORD	 m_borderStyle;
	WORD	 m_wMin;
	WORD	 m_wMax;
	//active language used
	CString  m_strLangClassID;
	CString  m_strLangName;
};


/////////////////container properties dialog//////////////////////

class SECAContBrowser : public CDialog
{
public:
	SECAContBrowser(SECAContainerProps &contProps,
				 SECScriptHostView *pView);
	~SECAContBrowser();

	//{{AFX_DATA(SECAPropBrowser)
	enum { IDD = SECAH_IDD_PropertiesDlg };
	CComboBox	m_EnumItems;
	SECAPropList	m_PropList;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAPropBrowser)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	int	RefreshListItem	  ( int   nPropIndex = 0 );

protected:
	SECAContainerProps &m_contProps;
	BOOL				  m_fPropModified;
	SECScriptHostView		 *m_pScriptHostView;
	void				  OnApplyProperty(BOOL fRefresh);
	//active scripts
	BOOL					   ObtainActiveEngineList();
	CString					   LangNameFromIndex(int index);
	CString					   CLSIDFromIndex   (int index);
	CArray <CString, CString&> m_activeEnginesCLSIDs;
	CArray <CString, CString&> m_activeEnginesNames;

	// Generated message map functions
	//{{AFX_MSG(SECAPropBrowser)
	virtual BOOL OnInitDialog();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnEditStockProp();
	afx_msg void OnPropListChangedSelection();
	afx_msg void OnApplyProperty();
	afx_msg void OnEntryBoxModified();
	afx_msg void OnEntryBoxLostFocus();
	afx_msg void OnEnumItemsChangedSelection();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
	void SizeContents();
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif
