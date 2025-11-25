// PropSheet.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"
#include "PropSheet.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropSheet

IMPLEMENT_DYNAMIC(CPropSheet, CPropertySheet)

CPropSheet::CPropSheet(UINT nIDCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(nIDCaption, pParentWnd, iSelectPage)
{
}

CPropSheet::CPropSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
	:CPropertySheet(pszCaption, pParentWnd, iSelectPage)
{
    m_bEnable = TRUE;
    m_pEqCfgData = NULL;
    
    AddPage(&m_PropertyPageNet);
    AddPage(&m_PropertyPageTO);
    AddPage(&m_PropertyPageBuf);
}

CPropSheet::~CPropSheet()
{
}


BEGIN_MESSAGE_MAP(CPropSheet, CPropertySheet)
	//{{AFX_MSG_MAP(CPropSheet)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropSheet message handlers


void CPropSheet::OnShowWindow(BOOL bShow, UINT nStatus) 
{
    m_PropertyPageNet.m_bEnable = m_bEnable;
    m_PropertyPageTO.m_bEnable  = m_bEnable;
    m_PropertyPageBuf.m_bEnable = m_bEnable;

    //EnableWindow(m_bEnable);
    
	CPropertySheet::OnShowWindow(bShow, nStatus);
	// TODO: Add your message handler code here
}

BOOL CPropSheet::OnInitDialog() 
{
    m_PropertyPageNet.m_bEnable = m_bEnable;
    m_PropertyPageTO.m_bEnable  = m_bEnable;
    m_PropertyPageBuf.m_bEnable = m_bEnable;

    m_PropertyPageNet.m_pEqCfgData = m_pEqCfgData;
    m_PropertyPageTO.m_pEqCfgData  = m_pEqCfgData;
    m_PropertyPageBuf.m_pEqCfgData = m_pEqCfgData;

    BOOL bResult = CPropertySheet::OnInitDialog();
	
	// TODO: Add your specialized code here
	
	return bResult;
}
