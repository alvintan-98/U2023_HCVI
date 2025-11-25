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

// FormPpg.h : Declaration of the SECAFormPropPage property page class.

#ifndef __SECFORMPROPPAGE_H_
#define __SECFORMPROPPAGE_H_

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

////////////////////////////////////////////////////////////////////////////
// SECAFormPropPage : See FormPpg.cpp.cpp for implementation.

class SECAFormPropPage : public COlePropertyPage
{
	DECLARE_DYNCREATE(SECAFormPropPage)
	DECLARE_OLECREATE_EX(SECAFormPropPage)

// Constructor
public:
	SECAFormPropPage();

// Dialog Data
	//{{AFX_DATA(SECAFormPropPage)
	enum { IDD = SECAH_IDD_PROPPAGE_FACTORY };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Message maps
protected:
	//{{AFX_MSG(SECAFormPropPage)
		// NOTE - ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECFORMPROPPAGE_H_
