// DialogPropertiesForGPIB.cpp : implementation file
//

#include "stdafx.h"
#include <string>
#include <constants.h>
#include "GPIBTest1.h"
#include "DialogPropertiesForGPIB.h"


// CDialogPropertiesForGPIB dialog

IMPLEMENT_DYNAMIC(CDialogPropertiesForGPIB, CDialog)
CDialogPropertiesForGPIB::CDialogPropertiesForGPIB(CWnd* pParent /*=NULL*/)
	: CDialog(CDialogPropertiesForGPIB::IDD, pParent)
{
}

CDialogPropertiesForGPIB::~CDialogPropertiesForGPIB()
{
}

void CDialogPropertiesForGPIB::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CDialogPropertiesForGPIB, CDialog)
END_MESSAGE_MAP()


// CDialogPropertiesForGPIB message handlers
