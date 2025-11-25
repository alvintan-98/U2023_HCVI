// PropertyPageTO.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"
#include "PropertyPageTO.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageTO property page

IMPLEMENT_DYNCREATE(CPropertyPageTO, CPropertyPage)

CPropertyPageTO::CPropertyPageTO() : CPropertyPage(CPropertyPageTO::IDD)
{
	//{{AFX_DATA_INIT(CPropertyPageTO)
	m_CA = 15;
	m_T3 = 30;
	m_T5 = 10;
	m_T6 = 5;
	//}}AFX_DATA_INIT
    m_bEnable = TRUE;
    m_pEqCfgData = NULL;
}

CPropertyPageTO::~CPropertyPageTO()
{
}

void CPropertyPageTO::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropertyPageTO)
	DDX_Text(pDX, IDC_EDIT_CA, m_CA);
	DDV_MinMaxUInt(pDX, m_CA, 1, 30);
	DDX_Text(pDX, IDC_EDIT_T3, m_T3);
	DDV_MinMaxUInt(pDX, m_T3, 1, 120);
	DDX_Text(pDX, IDC_EDIT_T5, m_T5);
	DDV_MinMaxUInt(pDX, m_T5, 1, 240);
	DDX_Text(pDX, IDC_EDIT_T6, m_T6);
	DDV_MinMaxUInt(pDX, m_T6, 1, 240);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropertyPageTO, CPropertyPage)
	//{{AFX_MSG_MAP(CPropertyPageTO)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageTO message handlers

void CPropertyPageTO::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertyPage::OnShowWindow(bShow, nStatus);
	
	// TODO: Add your message handler code here
    EnableWindow(m_bEnable);

    GetDlgItem(IDC_EDIT_T3)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_EDIT_T5)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_EDIT_T6)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_EDIT_CA)->EnableWindow(m_bEnable);
}

BOOL CPropertyPageTO::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here

    if (m_pEqCfgData)
    {
        m_CA = m_pEqCfgData->GetCAValue();
        m_T3 = m_pEqCfgData->GetT3Value();
        m_T5 = m_pEqCfgData->GetT5Value();
        m_T6 = m_pEqCfgData->GetT6Value();
        
        UpdateData(FALSE);
    }
	//
    return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
