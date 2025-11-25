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

// FactoryPpg.h : Declaration of the SECAFactoryPropPage property page class.

#ifndef __SECFACTORYPROPPAGE_H_
#define __SECFACTORYPROPPAGE_H_

#include <afxctl.h>		// for COlePropertyPage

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
// SECAFactoryPropPage : See FactoryPpg.cpp.cpp for implementation.

class SECAFactoryPropPage : public COlePropertyPage
{
	DECLARE_DYNCREATE(SECAFactoryPropPage)
	DECLARE_OLECREATE_EX(SECAFactoryPropPage)

// Constructor
public:
	SECAFactoryPropPage();

// Dialog Data
	//{{AFX_DATA(SECAFactoryPropPage)
	enum { IDD = SECAH_IDD_PROPPAGE_FACTORY };
		// NOTE - ClassWizard will add data members here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_DATA

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

// Message maps
protected:
	//{{AFX_MSG(SECAFactoryPropPage)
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

#endif 		// __SECFACTORYPROPPAGE_H_
