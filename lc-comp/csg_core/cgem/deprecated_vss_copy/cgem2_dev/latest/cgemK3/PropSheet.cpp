//-----------------------------------------------------------------------------
//
//  Workfile:       PropSheet.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Application properties sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "PropSheet.h"
#include "PropStartupDlg.h"
#include "PropOtherDlg.h"
#include "PropLog.h"

IMPLEMENT_DYNAMIC(PropSheet, CPropertySheet)
PropSheet::PropSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

PropSheet::PropSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
    // Create the pages
    m_pPropPage[0] = new PropStartupDlg;
    m_pPropPage[1] = new PropOtherDlg;
    m_pPropPage[2] = new PropLog;

    // Add them to the property sheet.
    AddPage(m_pPropPage[0]);
    AddPage(m_pPropPage[1]);
    AddPage(m_pPropPage[2]);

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
END_MESSAGE_MAP()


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