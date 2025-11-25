// MiscDialogW.cpp : implementation file
//

#include "stdafx.h"
#include "OIC4.h"
#include "MiscDialogW.h"


// CMiscDialogW dialog

IMPLEMENT_DYNAMIC(CMiscDialogW, CDialog)
CMiscDialogW::CMiscDialogW(CWnd* pParent /*=NULL*/)
	: CDialog(CMiscDialogW::IDD, pParent)
{
}

CMiscDialogW::~CMiscDialogW()
{
}

void CMiscDialogW::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CMiscDialogW, CDialog)
END_MESSAGE_MAP()


// CMiscDialogW message handlers
