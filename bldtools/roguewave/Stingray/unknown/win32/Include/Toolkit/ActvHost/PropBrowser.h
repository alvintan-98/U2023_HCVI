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

// PropBrowser.h : header file
//

#ifndef __SECPROPBROWSER_H_
#define __SECPROPBROWSER_H_

#include "toolkit\ActvHost\PropListBox.h"
#include "toolkit\ActvHost\PropList.h"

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

#define CONT_PROP_BASE		30000

class SECACtrlItem;

/////////////////////////////////////////////////////////////////////////////
// SECAPropBrowser dialog

class SECAPropBrowser : public CDialog
{
public:
	SECAPropBrowser(CWnd* pParent, SECACtrlItem *pRectItem);
	~SECAPropBrowser();

	//{{AFX_DATA(SECAPropBrowser)
	enum { IDD = SECAH_IDD_PropertiesDlg };
	CComboBox	m_EnumItems;
	SECAPropList	m_PropList;
	//}}AFX_DATA

	static CString StringFromColor( COLORREF color );

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAPropBrowser)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

	enum refreshType { Rfr_Cancel,
					   Rfr_RefreshThisItem,
					   Rfr_RefreshAll,
					   Rfr_NoOptions };

	int			RefreshListItem	  ( int   nPropIndex = Rfr_RefreshAll );
	CString		GetPropStringValue( const SECABrowseProp &bp, long &usrDefIndex  ); //a value of some property and maybe an index of a user type
	CString		GetStockPropValue ( const SECABrowseProp &bp, long &usrDefIndex  ); //a value of some stock property
	CString		GetOleColorString ( const OLE_COLOR &usrDefColor );
	CString		FormatEnumItem	  ( const SECA_EnumType, 
									const CString &strUserDefined );

	void		SetupEditArea	  ( const SECABrowseProp &bp, const CString &strValue );   //sets up either an edit box or a combo
	BOOL		IsEditable		  ( const SECABrowseProp &bp );    //can we press [...] ?
	refreshType EditStockProperty ( const SECABrowseProp &bp );
	BOOL		LoadUserDefinedPicture( CPictureHolder &NewPictureHolder ); //FALSE if failed
	BOOL		LoadUserDefinedIcon	  ( CPictureHolder &NewIconHolder	 ); //FALSE if failed		

	//container properties
	void		AddContainerProperties( SECAPropList &PropList )	const;
	CString		GetContPropStringValue( int propID, CString &strPropName, VARTYPE &vt)const;
	void		ApplyContainerProperty( int propID, int nComboIsSource );

protected:
	SECACtrlItem  *m_pRectItem;
	LPDISPATCH  m_pItemDisp;
	BOOL		m_fPropModified;

	PROPARRAY	m_BrowsedProperties;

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

#endif 		// __SECPROPBROWSER_H_
