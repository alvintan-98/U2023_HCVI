// PropertyPageBuf.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"
#include "PropertyPageBuf.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageBuf property page

IMPLEMENT_DYNCREATE(CPropertyPageBuf, CPropertyPage)

CPropertyPageBuf::CPropertyPageBuf() : CPropertyPage(CPropertyPageBuf::IDD)
{
	//{{AFX_DATA_INIT(CPropertyPageBuf)
	m_BufSize = 120000;
	m_VectorSize = 10;
	//}}AFX_DATA_INIT

    m_bEnable = TRUE;
    m_pEqCfgData = NULL;
}

CPropertyPageBuf::~CPropertyPageBuf()
{
}

void CPropertyPageBuf::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropertyPageBuf)
	DDX_Text(pDX, IDC_EDIT_BUF_SIZE, m_BufSize);
	DDV_MinMaxUInt(pDX, m_BufSize, 0, 8388607);
	DDX_Text(pDX, IDC_EDIT_VECTOR_SIZE, m_VectorSize);
	DDV_MinMaxUInt(pDX, m_VectorSize, 1, 100);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropertyPageBuf, CPropertyPage)
	//{{AFX_MSG_MAP(CPropertyPageBuf)
	ON_WM_SHOWWINDOW()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageBuf message handlers

void CPropertyPageBuf::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CPropertyPage::OnShowWindow(bShow, nStatus);
	// TODO: Add your message handler code here
    EnableWindow(m_bEnable);
    
    GetDlgItem(IDC_EDIT_BUF_SIZE)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_EDIT_VECTOR_SIZE)->EnableWindow(m_bEnable);
}

BOOL CPropertyPageBuf::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here
    
    if (m_pEqCfgData)
    {
        m_BufSize = m_pEqCfgData->GetSECSMsgBufferSize();
        m_VectorSize = m_pEqCfgData->GetSECSMsgBufferCount();
        UpdateData(FALSE);
    }

    //
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}
