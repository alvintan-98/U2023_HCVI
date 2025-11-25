// EqControl.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "SimaxTK.h"
#include "EqControl.h"

// CEqControl dialog

IMPLEMENT_DYNAMIC(CEqControl, CDialog)
CEqControl::CEqControl(CWnd* pParent /*=NULL*/)
	: CDialog(CEqControl::IDD, pParent)
	, EQ_EQUIP(_T(""))
	, EQ_OPERATOR(_T(""))
	, EQ_CODE(_T(""))
	, EQ_VIEW_CODE(_T(""))
	, EQ_VIEW_MODE(_T(""))
	, EQ_MODE_SELECTED(0)
	, EQ_MESSAGE(_T(""))
	, EQ_COMMENT(_T(""))
{
}

CEqControl::~CEqControl()
{
}

void CEqControl::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_EQUIP, EQ_EQUIP);
	DDX_Text(pDX, IDC_EDIT_OPERATOR, EQ_OPERATOR);
	DDX_CBString(pDX, IDC_CBO_CODE, EQ_CODE);
	DDX_Text(pDX, IDC_EDIT_CODE, EQ_VIEW_CODE);
	DDX_Text(pDX, IDC_EDIT_MODE, EQ_VIEW_MODE);
	DDX_Text(pDX, IDC_EDIT_MESSAGE, EQ_MESSAGE);
	DDX_Text(pDX, IDC_EDIT_COMMENT, EQ_COMMENT);
	DDX_Control(pDX, IDC_CBO_CODE, m_cbo_code);
}


BEGIN_MESSAGE_MAP(CEqControl, CDialog)
	ON_BN_CLICKED(IDC_RADIO_ENABLE, OnBnClickedRadioEnable)
	ON_BN_CLICKED(IDC_RADIO_DISABLE, OnBnClickedRadioDisable)
	ON_BN_CLICKED(IDC_RADIO_MAINT, OnBnClickedRadioMaint)
	ON_BN_CLICKED(IDC_RADIO_VIEW, OnBnClickedRadioView)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
//	ON_CBN_SELCHANGE(IDC_CBO_CODE, OnCbnSelchangeCboCode)
//ON_CBN_SETFOCUS(IDC_CBO_CODE, OnCbnSetfocusCboCode)
//ON_CBN_SELCHANGE(IDC_CBO_CODE, OnCbnSelchangeCboCode)
END_MESSAGE_MAP()


// CEqControl 메시지 처리기입니다.

void CEqControl::OnBnClickedRadioEnable()
{   
	EQ_MODE_SELECTED = 1;   // ENABLE

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CEqControl::OnBnClickedRadioDisable()
{
	EQ_MODE_SELECTED = 2;   // DISABLE

	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CEqControl::OnBnClickedRadioMaint()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	EQ_MODE_SELECTED = 3;   // MAINT

}

void CEqControl::OnBnClickedRadioView()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	EQ_MODE_SELECTED = 4;   // VIEW

}

void CEqControl::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
    char eqpdisplay[200];
	char eqpstatuschange[200];
	char cmd[200];
	int  RetVal;


	UpdateData(TRUE);

    if(EQ_MODE_SELECTED==0)
	{
       AfxMessageBox("Select Equipment Status...");
	   return;
	}
	else if(EQ_MODE_SELECTED==1)
	{
		::ZeroMemory(eqpstatuschange,sizeof(eqpstatuschange));
		::ZeroMemory(cmd,sizeof(cmd));

		
		strcpy(eqpstatuschange,"CMD=EQPSTATUSCHANGE OPERID=");
		strcat(eqpstatuschange, EQ_OPERATOR);
		strcat(eqpstatuschange, " EQPID=");
		strcat(eqpstatuschange, EQ_EQUIP);
		strcat(eqpstatuschange, " MODE=ENABLE");
		strcat(eqpstatuschange, " CODE=");
		strcat(eqpstatuschange, EQ_CODE);
		strcat(eqpstatuschange, " COMMENT=\"");
		strcat(eqpstatuschange, EQ_COMMENT);
		strcat(eqpstatuschange, "\"");

		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));

        RetVal = EqStatusChange(EQ_MODE_SELECTED,cmd);

		if(RetVal == -1) 
		{	   
		   EQ_MESSAGE = MySimaxTK.Recv_ims_msg;
		}
		else
		{
           AfxMessageBox("EQUIP ENABLE ... OK... ");
		   UpdateData(FALSE);
		}

	}
    else if(EQ_MODE_SELECTED==2)
	{
		::ZeroMemory(eqpstatuschange,sizeof(eqpstatuschange));
		::ZeroMemory(cmd,sizeof(cmd));

		
		strcpy(eqpstatuschange,"CMD=EQPSTATUSCHANGE OPERID=");
		strcat(eqpstatuschange, EQ_OPERATOR);
		strcat(eqpstatuschange, " EQPID=");
		strcat(eqpstatuschange, EQ_EQUIP);
		strcat(eqpstatuschange, " MODE=DISABLE");
		strcat(eqpstatuschange, " CODE=");
		strcat(eqpstatuschange, EQ_CODE);
		strcat(eqpstatuschange, " COMMENT=\"");
		strcat(eqpstatuschange, EQ_COMMENT);
		strcat(eqpstatuschange, "\"");	

		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));

        RetVal = EqStatusChange(EQ_MODE_SELECTED,cmd);

		if(RetVal == -1) 
		{	   
		   EQ_MESSAGE = MySimaxTK.Recv_ims_msg;
		}
		else
		{
           AfxMessageBox("EQUIP DISABLE ... OK... ");
		   UpdateData(FALSE);
		}
	}
	else if(EQ_MODE_SELECTED==3)
	{
		::ZeroMemory(eqpstatuschange,sizeof(eqpstatuschange));
		::ZeroMemory(cmd,sizeof(cmd));

		
		strcpy(eqpstatuschange,"CMD=EQPSTATUSCHANGE OPERID=");
		strcat(eqpstatuschange, EQ_OPERATOR);
		strcat(eqpstatuschange, " EQPID=");
		strcat(eqpstatuschange, EQ_EQUIP);
		strcat(eqpstatuschange, " MODE=MAINT");
		strcat(eqpstatuschange, " CODE=");
		strcat(eqpstatuschange, EQ_CODE);
		strcat(eqpstatuschange, " COMMENT=\"");
		strcat(eqpstatuschange, EQ_COMMENT);
		strcat(eqpstatuschange, "\"");

		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));

        RetVal = EqStatusChange(EQ_MODE_SELECTED,cmd);

		if(RetVal == -1) 
		{	   
		   EQ_MESSAGE = MySimaxTK.Recv_ims_msg;
		}
		else
		{
           AfxMessageBox("EQUIP MAINT ... OK... ");		
		   UpdateData(FALSE);
		}
	}
	else if(EQ_MODE_SELECTED==4)
	{
		::ZeroMemory(eqpdisplay,sizeof(eqpdisplay));
		::ZeroMemory(cmd,sizeof(cmd));

		
		strcpy(eqpdisplay,"CMD=EQPDISPLAY OPERID=");
		strcat(eqpdisplay, EQ_OPERATOR);
		strcat(eqpdisplay, " ");
		strcat(eqpdisplay, "EQPID=");
		strcat(eqpdisplay, EQ_EQUIP);

		strncat(cmd,eqpdisplay,strlen(eqpdisplay));	
        RetVal = EqStatusChange(EQ_MODE_SELECTED,cmd);

		if(RetVal == -1) 
		{	   
		   EQ_MESSAGE = MySimaxTK.Recv_ims_msg;
		}
		else
		{
           EQ_VIEW_CODE = MySimaxTK.Recv_code;
		   EQ_VIEW_MODE = MySimaxTK.Recv_mode;

		   UpdateData(FALSE);

		}
	}	
}

int CEqControl::EqStatusChange(int cmdmode, char* cmd)
{
    int RetVal;
	int disabled;

	MySimaxTK.MakeSocketEnvironment();
	MySimaxTK.MakeSocketInformation(SimaxModule);
	if(!MySimaxTK.ConnectToServer())
	{
		AfxMessageBox("Simax Server Connection Failed when ENABLE...");
		return -1;
	}
	MySimaxTK.SendDataToServer(cmd,SENDLEN);
	RetVal=MySimaxTK.ReceiveDataFromServer(cmdmode,RECEIVELEN);
    disabled = MySimaxTK.Recv_disabled;

	return RetVal;   // -1: Error, 0 :OK
	
}

//void CEqControl::OnCbnSelchangeCboCode()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//
//    
//
//}

//void CEqControl::OnCbnSetfocusCboCode()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//	char c_temp[20];
//	CString temp;
//	FILE *fp;
//
//    m_cbo_code.ResetContent();
//
//	
//		fp = fopen( "C:\\BASIC\\codetext.dat", "r");
//		while( ( fgets(c_temp,20,fp)) != NULL)
//		{
//			temp = c_temp; 
//			if( strlen(temp) < 5) break;
//
//            m_cbo_code.AddString(temp);
//		}
//        fclose(fp);
//	
//
//	UpdateData(FALSE);	
//}

BOOL CEqControl::OnInitDialog()
{
	char c_temp[20];
	CString temp;
	FILE *fp;

	CDialog::OnInitDialog();

    m_cbo_code.ResetContent();

	fp = fopen( "C:\\BASIC\\codetext.dat", "r");
	while( ( fgets(c_temp,20,fp)) != NULL)
	{
		temp = c_temp; 
		if( strlen(temp) < 1) break;

        m_cbo_code.AddString(temp);
		AfxMessageBox(temp);
	}
    fclose(fp);

	UpdateData(FALSE);

	return TRUE;
}

// CEqControl message handlers
