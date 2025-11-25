// OPList.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "UserDefine.h"
#include "OPList.h"
#include "EqControl.h"
#include <io.h>


// COPList dialog

IMPLEMENT_DYNAMIC(COPList, CDialog)
COPList::COPList(CWnd* pParent /*=NULL*/)
	: CDialog(COPList::IDD, pParent)
	, select_operator(_T(""))
	, m_operator(_T(""))
{
}

COPList::~COPList()
{
}

void COPList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_OP_LIST_OPERATOR, m_oplist);
	DDX_Text(pDX, IDC_OP_EDIT_OPERATOR, m_operator);
}


BEGIN_MESSAGE_MAP(COPList, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_LBN_SELCHANGE(IDC_OP_LIST_OPERATOR, OnLbnSelchangeListOperator)
	ON_BN_CLICKED(IDC_OP_BTN_ADD, OnBnClickedBtnAdd)
	ON_BN_CLICKED(IDC_OP_BTN_DELETE, OnBnClickedBtnDelete)
END_MESSAGE_MAP()


// COPList message handlers
void COPList::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	OnOK();
}


BOOL COPList::OnInitDialog()
{
	FILE *fp;
	char c_temp[20];
	CString temp;

    CDialog::OnInitDialog();

	m_oplist.ResetContent();

	if(_access("C:\\BASIC\\OpList.dat",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\OpList.dat", "r");

		::ZeroMemory(c_temp, sizeof(c_temp));
		while( ( fgets(c_temp,20,fp)) != NULL)
		{
			
			if( strlen(c_temp) < 5) break;

			int i;
			for(i=0;i<(int)strlen(c_temp);i++)
			{
				if(c_temp[i]== 0x20) c_temp[i] = '\0';     // SPACE
				if(c_temp[i]== 0x0D) c_temp[i] = '\0';     // CR
				if(c_temp[i]== 0x0A) c_temp[i] = '\0';     // LF
			}
			temp = c_temp;        

            m_oplist.AddString(temp);
			::ZeroMemory(c_temp, sizeof(c_temp));
		}
        fclose(fp);
	} 

	UpdateData(FALSE);
	return TRUE;
}

void COPList::OnBnClickedCancel()
{
	select_operator = "";
	OnCancel();
}

void COPList::OnLbnSelchangeListOperator()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString data;
	int num;

	num = m_oplist.GetCurSel();
	m_oplist.GetText(num,data);

	select_operator = data;
	m_operator = select_operator;
	UpdateData(FALSE);
}

void COPList::OnBnClickedBtnAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int opLen;
	char OpBuf[20];

	::ZeroMemory(OpBuf,sizeof(OpBuf));
	opLen = GetDlgItemText(IDC_OP_EDIT_OPERATOR,OpBuf,sizeof(OpBuf));
    
	if(opLen < 5 || opLen > 10)
	{
		AfxMessageBox("Check Operator");
	}
	else
	{
		select_operator = "";
	    m_oplist.AddString(OpBuf);
		WriteListFile();
	}
}

int COPList::WriteListFile(void)
{

	FILE *fp;
	CString data;
	char c_data[20];
	int i;
	

	if(_access("C:\\BASIC\\OpList.dat",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\OpList.dat", "w");
		for(i=0;i<m_oplist.GetCount();i++)
		{
		    m_oplist.GetText(i,data);

			::ZeroMemory(c_data,sizeof(c_data));
			sscanf(data,"%s",c_data);
            fprintf(fp,"%s\n",c_data);
		}
        fclose(fp);

		return 0;
	} 
	else
	{ return -1;
	}
	
	return 0;
}

void COPList::OnBnClickedBtnDelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int opLen,  i;
	char OpBuf[20];
	CString data;

	::ZeroMemory(OpBuf,sizeof(OpBuf));
	opLen = GetDlgItemText(IDC_OP_EDIT_OPERATOR,OpBuf,sizeof(OpBuf));
    
	if(opLen < 5 || opLen > 10)
	{
		AfxMessageBox("Check Operator");
	}
	else
	{
		select_operator = "";

		for(i=0;i<m_oplist.GetCount();i++)
		{
		    m_oplist.GetText(i,data);

			if(data == OpBuf)
			{
                m_oplist.DeleteString(i);
			}
		}

        WriteListFile();

	}

}
