// Dialog_GPIB_Properties.cpp : implementation file
//

#include "stdafx.h"
#include "GPIBTest1.h"
#include "Dialog_GPIB_Properties.h"
#include ".\dialog_gpib_properties.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
// CDialog_GPIB_Properties dialog

CDialog_GPIB_Properties::CDialog_GPIB_Properties(CWnd* pParent /*=NULL*/)
	: CDialog(CDialog_GPIB_Properties::IDD, pParent)
{
}

CDialog_GPIB_Properties::~CDialog_GPIB_Properties()
{
}

void CDialog_GPIB_Properties::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialog_GPIB_Properties, CDialog)
	ON_BN_CLICKED(IDC_BUTTON_OK, OnBnClickedButton_OK)
	ON_BN_CLICKED(IDC_BUTTON_CANCEL, OnBnClickedButtonCancel)
END_MESSAGE_MAP()


// CDialog_GPIB_Properties message handlers

void CDialog_GPIB_Properties::OnBnClickedButton_OK()
{
	EndDialog(IDOK);
	// TODO: Add your control notification handler code here
}

void CDialog_GPIB_Properties::OnBnClickedButtonCancel()
{
	EndDialog(IDCANCEL);
	// TODO: Add your control notification handler code here
}
