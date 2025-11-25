// DlgProxy.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "DlgProxy.h"
#include "cgemkalosDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cgemkalosDlgAutoProxy

IMPLEMENT_DYNCREATE(cgemkalosDlgAutoProxy, CCmdTarget)

cgemkalosDlgAutoProxy::cgemkalosDlgAutoProxy()
{
	EnableAutomation();
	
	// To keep the application running as long as an automation 
	//	object is active, the constructor calls AfxOleLockApp.
	AfxOleLockApp();

	// Get access to the dialog through the application's
	//  main window pointer.  Set the proxy's internal pointer
	//  to point to the dialog, and set the dialog's back pointer to
	//  this proxy.
	ASSERT (AfxGetApp()->m_pMainWnd != NULL);
	ASSERT_VALID (AfxGetApp()->m_pMainWnd);
	ASSERT_KINDOF(cgemkalosDlg, AfxGetApp()->m_pMainWnd);
	m_pDialog = (cgemkalosDlg*) AfxGetApp()->m_pMainWnd;
	m_pDialog->m_pAutoProxy = this;
}

cgemkalosDlgAutoProxy::~cgemkalosDlgAutoProxy()
{
	// To terminate the application when all objects created with
	// 	with automation, the destructor calls AfxOleUnlockApp.
	//  Among other things, this will destroy the main dialog
	if (m_pDialog != NULL)
		m_pDialog->m_pAutoProxy = NULL;
	AfxOleUnlockApp();
}

void cgemkalosDlgAutoProxy::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CCmdTarget::OnFinalRelease();
}

BEGIN_MESSAGE_MAP(cgemkalosDlgAutoProxy, CCmdTarget)
	//{{AFX_MSG_MAP(cgemkalosDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(cgemkalosDlgAutoProxy, CCmdTarget)
	//{{AFX_DISPATCH_MAP(cgemkalosDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_Icgemkalos to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {A208E051-A74C-451E-AA09-9486279635ED}
static const IID IID_Icgemkalos =
{ 0xa208e051, 0xa74c, 0x451e, { 0xaa, 0x9, 0x94, 0x86, 0x27, 0x96, 0x35, 0xed } };

BEGIN_INTERFACE_MAP(cgemkalosDlgAutoProxy, CCmdTarget)
	INTERFACE_PART(cgemkalosDlgAutoProxy, IID_Icgemkalos, Dispatch)
END_INTERFACE_MAP()

// The IMPLEMENT_OLECREATE2 macro is defined in StdAfx.h of this project
// {19241634-1112-4AEA-AAFA-7EAA58D7FA32}
IMPLEMENT_OLECREATE2(cgemkalosDlgAutoProxy, "cgemkalos.Application", 0x19241634, 0x1112, 0x4aea, 0xaa, 0xfa, 0x7e, 0xaa, 0x58, 0xd7, 0xfa, 0x32)

/////////////////////////////////////////////////////////////////////////////
// cgemkalosDlgAutoProxy message handlers
