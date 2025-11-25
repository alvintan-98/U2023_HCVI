// PropSheet.cpp : implementation file
//

#include "stdafx.h"
#include "cgemkalos.h"
#include "PropSheet.h"

#include "PropStartupDlg.h"
#include "PropOtherDlg.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// PropSheet

IMPLEMENT_DYNAMIC(PropSheet, CPropertySheet)

PropSheet::PropSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

PropSheet::PropSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
    // Create the pagee
	m_pPropPage[0] = new PropStartupDlg;
    m_pPropPage[1] = new PropOtherDlg;
	
    // Add them to the property sheet.
	AddPage(m_pPropPage[0]);
    AddPage(m_pPropPage[1]);

	// Default active page.
	m_uiLastActivePage = 0;
}

PropSheet::~PropSheet()
{
    for (int i = 0; i < NUM_SHEETS; ++i)
	{
		delete m_pPropPage[i];
		m_pPropPage[i] = NULL;
	}
}


BEGIN_MESSAGE_MAP(PropSheet, CPropertySheet)
	//{{AFX_MSG_MAP(PropSheet)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// PropSheet message handlers

BOOL PropSheet::OnInitDialog() 
{
	BOOL bResult = CPropertySheet::OnInitDialog();
	
    // Make sure the OK button is the default selection
    GetDlgItem(IDOK)->SetFocus();

	// Remember the last active page
	SetActivePage(m_uiLastActivePage);
    
	return bResult;
}

BOOL PropSheet::OnCommand(WPARAM wParam, LPARAM lParam) 
{
	m_uiLastActivePage = GetPageIndex(GetActivePage());
	return CPropertySheet::OnCommand(wParam, lParam);
}
