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

// EventBar.h : header file
//

#ifndef __SECEVENTBAR_H_
#define __SECEVENTBAR_H_

#include "toolkit\ActvHost\EventList.h"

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

class SECScriptHostDoc;
/////////////////////////////////////////////////////////////////////////////
// SECAEventBar 

class SECAEventBar : public CDialogBar
{
public:
	SECAEventBar(SECScriptHostDoc *pDoc, CWnd *pParent, UINT nIDTemplate);
	//information fillup
	void ReleaseAllObjects(BOOL fClearCombos=TRUE); //release previous series
    void AddDesignedObject( const CString& strItem, IUnknown *pObj );
	void InitItems(); //brute force initialization
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAEventBar)
	//}}AFX_VIRTUAL
public:
	virtual ~SECAEventBar();
protected:
	//{{AFX_MSG(SECAEventBar)
	afx_msg void OnSelchangeItems();
	afx_msg void OnSelchangeEvents();
	afx_msg LRESULT HandleInitDialog(WPARAM, LPARAM);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	SECA_EventArray	 m_ItemEvents; //a list of events for a picked item
	CString      m_strSelectedItem; //the name of a currently picked item
	virtual void PopulateEventsCombo(); //uses m_ItemEvents to polulate combo	
	BOOL		 m_fInitialized;

	SECScriptHostDoc *m_pDoc;
	CTypedPtrMap<CMapStringToPtr, CString, IUnknown *> m_DesignItems;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECEVENTBAR_H_


/////////////////////////////////////////////////////////////////////////////
