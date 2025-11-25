// DlgProxy.cpp : implementation file
//

#include "stdafx.h"
#include "cgemasl.h"
#include "DlgProxy.h"
#include "cgemaslDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// cgemaslDlgAutoProxy

IMPLEMENT_DYNCREATE(cgemaslDlgAutoProxy, CCmdTarget)

cgemaslDlgAutoProxy::cgemaslDlgAutoProxy()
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
	ASSERT_KINDOF(cgemaslDlg, AfxGetApp()->m_pMainWnd);
	m_pDialog = (cgemaslDlg*) AfxGetApp()->m_pMainWnd;
	m_pDialog->m_pAutoProxy = this;
}

cgemaslDlgAutoProxy::~cgemaslDlgAutoProxy()
{
	// To terminate the application when all objects created with
	// 	with automation, the destructor calls AfxOleUnlockApp.
	//  Among other things, this will destroy the main dialog
	if (m_pDialog != NULL)
		m_pDialog->m_pAutoProxy = NULL;
	AfxOleUnlockApp();
}

void cgemaslDlgAutoProxy::OnFinalRelease()
{
	// When the last reference for an automation object is released
	// OnFinalRelease is called.  The base class will automatically
	// deletes the object.  Add additional cleanup required for your
	// object before calling the base class.

	CCmdTarget::OnFinalRelease();
}

BEGIN_MESSAGE_MAP(cgemaslDlgAutoProxy, CCmdTarget)
	//{{AFX_MSG_MAP(cgemaslDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

BEGIN_DISPATCH_MAP(cgemaslDlgAutoProxy, CCmdTarget)
	//{{AFX_DISPATCH_MAP(cgemaslDlgAutoProxy)
		// NOTE - the ClassWizard will add and remove mapping macros here.
	//}}AFX_DISPATCH_MAP
END_DISPATCH_MAP()

// Note: we add support for IID_ICgemasl to support typesafe binding
//  from VBA.  This IID must match the GUID that is attached to the 
//  dispinterface in the .ODL file.

// {6861F173-794F-4101-933E-4D81A5364CAD}
static const IID IID_ICgemasl =
{ 0x6861f173, 0x794f, 0x4101, { 0x93, 0x3e, 0x4d, 0x81, 0xa5, 0x36, 0x4c, 0xad } };

BEGIN_INTERFACE_MAP(cgemaslDlgAutoProxy, CCmdTarget)
	INTERFACE_PART(cgemaslDlgAutoProxy, IID_ICgemasl, Dispatch)
END_INTERFACE_MAP()

// The IMPLEMENT_OLECREATE2 macro is defined in StdAfx.h of this project
// {465FFCCD-6940-4501-A15B-8BB888ADC082}
IMPLEMENT_OLECREATE2(cgemaslDlgAutoProxy, "Cgemasl.Application", 0x465ffccd, 0x6940, 0x4501, 0xa1, 0x5b, 0x8b, 0xb8, 0x88, 0xad, 0xc0, 0x82)

/////////////////////////////////////////////////////////////////////////////
// cgemaslDlgAutoProxy message handlers
