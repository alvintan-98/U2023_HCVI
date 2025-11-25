//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSSheet.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS data sheet.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "cgemK3.h"
#include "PropARAMSSheet.h"
#include "PropARAMSData.h"
#include "PropARAMSAccum.h"
#include "PropARAMSConf.h"
#include "PropARAMSMeas.h"

IMPLEMENT_DYNAMIC(PropARAMSSheet, CPropertySheet)
PropARAMSSheet::PropARAMSSheet(UINT nIDCaption, CWnd* pParentWnd, 
                               UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

PropARAMSSheet::PropARAMSSheet(LPCTSTR pszCaption, CWnd* pParentWnd, 
                               UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
    // Create the pages
    m_pPropPage[0] = new PropARAMSData;
    m_pPropPage[1] = new PropARAMSAccum;
    m_pPropPage[2] = new PropARAMSMeas;
    m_pPropPage[3] = new PropARAMSConf;
    
    // Add them to the property sheet.
    AddPage(m_pPropPage[0]);
    AddPage(m_pPropPage[1]);
    AddPage(m_pPropPage[2]);
    AddPage(m_pPropPage[3]);

    // Default active page.
    m_uiLastActivePage = 0;
}

PropARAMSSheet::~PropARAMSSheet()
{
    for (int i = 0; i < NUM_SHEETS; ++i)
    {
        delete m_pPropPage[i];
        m_pPropPage[i] = NULL;
    }
}

BEGIN_MESSAGE_MAP(PropARAMSSheet, CPropertySheet)
END_MESSAGE_MAP()

BOOL PropARAMSSheet::OnInitDialog()
{
    BOOL bResult = CPropertySheet::OnInitDialog();

    // Make sure the OK button is the default selection
    GetDlgItem(IDOK)->SetFocus();

    // Remember the last active page
    SetActivePage(m_uiLastActivePage);

    return bResult;
}

BOOL PropARAMSSheet::OnCommand(WPARAM wParam, LPARAM lParam)
{
    m_uiLastActivePage = GetPageIndex(GetActivePage());
    return CPropertySheet::OnCommand(wParam, lParam);
}
