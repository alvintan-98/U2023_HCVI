// PropertyPageNet.cpp : implementation file
//

#include "stdafx.h"
#include "fasim2.h"
#include "PropertyPageNet.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageNet property page

IMPLEMENT_DYNCREATE(CPropertyPageNet, CPropertyPage)

CPropertyPageNet::CPropertyPageNet() : CPropertyPage(CPropertyPageNet::IDD)
{
	//{{AFX_DATA_INIT(CPropertyPageNet)
	m_EqID = 0;
	m_Port = 5010;
	//}}AFX_DATA_INIT

    m_bEnable = TRUE;
    m_pEqCfgData = NULL;
}

CPropertyPageNet::~CPropertyPageNet()
{
}

void CPropertyPageNet::DoDataExchange(CDataExchange* pDX)
{
	CPropertyPage::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CPropertyPageNet)
	DDX_Control(pDX, IDC_IPADDRESS1, m_IPAddress);
	DDX_Text(pDX, IDC_EDIT_ID, m_EqID);
	DDV_MinMaxInt(pDX, m_EqID, 0, 32767);
	DDX_Text(pDX, IDC_EDIT_PORT, m_Port);
	DDV_MinMaxUInt(pDX, m_Port, 0, 65535);
	//}}AFX_DATA_MAP
}


BEGIN_MESSAGE_MAP(CPropertyPageNet, CPropertyPage)
	//{{AFX_MSG_MAP(CPropertyPageNet)
	ON_WM_SHOWWINDOW()
	ON_EN_CHANGE(IDC_EDIT_ID, OnChangeEditId)
	ON_NOTIFY(IPN_FIELDCHANGED, IDC_IPADDRESS1, OnFieldchangedIpaddress1)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CPropertyPageNet message handlers

BOOL CPropertyPageNet::OnInitDialog() 
{
	CPropertyPage::OnInitDialog();
	
	// TODO: Add extra initialization here

    BYTE nField0, nField1, nField2, nField3;
    if (m_pEqCfgData)
    {
        m_EqID = m_pEqCfgData->GetID();
        const char* pNetAddress = m_pEqCfgData->GetNetAddress();
        sscanf(pNetAddress , "%d.%d.%d.%d",
            &nField0, &nField1, &nField2, &nField3);

        m_IPAddress.SetAddress(nField0,nField1,nField2,nField3);
        strcpy(m_szIPAddress, pNetAddress);
        
        m_Port = m_pEqCfgData->GetNetPort();

        UpdateData(FALSE);
    }
    else
    {
        m_IPAddress.SetAddress(127,0,0,1);
        sprintf(m_szIPAddress, "127.0.0.1");
    }
    //	
	return TRUE;  // return TRUE unless you set the focus to a control
	              // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPropertyPageNet::OnApply() 
{
	// TODO: Add your specialized code here and/or call the base class
	UpdateData(TRUE);

    BYTE nField0, nField1, nField2, nField3;
    //The number of non-blank fields in the IP Address Control.
    int nFields = m_IPAddress.GetAddress(nField0,nField1,nField2,nField3);
    if (nFields == 4)
    {
        sprintf(m_szIPAddress, "%d.%d.%d.%d",
            nField0,nField1,nField2,nField3);
    }

    //
	return CPropertyPage::OnApply();
}

void CPropertyPageNet::OnShowWindow(BOOL bShow, UINT nStatus) 
{
    CPropertyPage::OnShowWindow(bShow, nStatus);
	// TODO: Add your message handler code here
    
    EnableWindow(m_bEnable);

    GetDlgItem(IDC_EDIT_ID)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_IPADDRESS1)->EnableWindow(m_bEnable);
    GetDlgItem(IDC_EDIT_PORT)->EnableWindow(m_bEnable);
}

void CPropertyPageNet::OnCancel() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CPropertyPage::OnCancel();
}

void CPropertyPageNet::OnOK() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CPropertyPage::OnOK();
}

void CPropertyPageNet::OnChangeEditId() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CPropertyPage::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here

}

void CPropertyPageNet::OnFieldchangedIpaddress1(NMHDR* pNMHDR, LRESULT* pResult) 
{
	// TODO: Add your control notification handler code here
	
	//
    *pResult = 0;
}
