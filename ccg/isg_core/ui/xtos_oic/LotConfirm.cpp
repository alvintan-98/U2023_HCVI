// LotConfirm.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "LotConfirm.h"


// CLotConfirm dialog

IMPLEMENT_DYNAMIC(CLotConfirm, CDialog)
CLotConfirm::CLotConfirm(CWnd* pParent /*=NULL*/)
	: CDialog(CLotConfirm::IDD, pParent)
	, I_MODE(_T(""))
	, I_TESTER(_T(""))
	, I_STATION(_T(""))
	, I_PARA(_T(""))
	, I_HANDLER(_T(""))
	, I_DEVICE(_T(""))
	, I_SALECODE(_T(""))
	, I_PROGRAM(_T(""))
	, I_LOT(_T(""))
	, I_LOTSIZE(_T(""))
	, I_PARTNO(_T(""))
	, I_STEPID(_T(""))
	, I_DPKGQTY(_T(""))
{
}

CLotConfirm::~CLotConfirm()
{
}

void CLotConfirm::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_ST_MODE, I_MODE);
	DDX_Text(pDX, IDC_ST_TESTER, I_TESTER);
	DDX_Text(pDX, IDC_ST_STATION, I_STATION);
	DDX_Text(pDX, IDC_ST_PARA, I_PARA);
	DDX_Text(pDX, IDC_ST_HANDLER, I_HANDLER);
	DDX_Text(pDX, IDC_ST_DEVICE, I_DEVICE);
	DDX_Text(pDX, IDC_ST_SALECODE, I_SALECODE);
	DDX_Text(pDX, IDC_ST_PROGRAM, I_PROGRAM);
	DDX_Text(pDX, IDC_ST_LOTNAME, I_LOT);
	DDX_Text(pDX, IDC_ST_LOTSIZE, I_LOTSIZE);
	DDX_Text(pDX, IDC_ST_PARTNO, I_PARTNO);
	DDX_Text(pDX, IDC_ST_STEPID, I_STEPID);
	DDX_Text(pDX, IDC_ST_DPKGQTY, I_DPKGQTY);
}


BEGIN_MESSAGE_MAP(CLotConfirm, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()


// CLotConfirm 

void CLotConfirm::OnBnClickedOk()
{
	// TODO: 

    FILE *fp_out;
	char ConfirmFileName[100];
    
	sprintf(ConfirmFileName,"c:\\BASIC\\DataConf1.txt");
	fp_out=fopen(ConfirmFileName,"w");
	fprintf(fp_out,"YES\n");
	fclose(fp_out);
    
	OnOK();
}



void CLotConfirm::OnBnClickedCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	FILE *fp_out;
	char ConfirmFileName[100];
    
	sprintf(ConfirmFileName,"c:\\BASIC\\DataConf1.txt");
	fp_out=fopen(ConfirmFileName,"w");
	fprintf(fp_out,"NO\n");
	fclose(fp_out);

	OnCancel();
}
