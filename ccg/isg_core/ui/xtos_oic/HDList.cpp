// HDList.cpp : implementation file
//

#include "stdafx.h"
#include "oic.h"
#include "HDList.h"
#include <io.h>
#include <direct.h>
#include "SimaxTK.h"


// CHDList dialog

IMPLEMENT_DYNAMIC(CHDList, CDialog)
CHDList::CHDList(CWnd* pParent /*=NULL*/)
	: CDialog(CHDList::IDD, pParent)
	, select_handler(_T(""))
	, m_handler(_T(""))
{
}

CHDList::~CHDList()
{
}

void CHDList::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_HANDLER, m_hdlist);
	DDX_Text(pDX, IDC_EDIT_HANDLER, m_handler);
}


BEGIN_MESSAGE_MAP(CHDList, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
	ON_LBN_SELCHANGE(IDC_LIST_HANDLER, OnLbnSelchangeListHandler)
	ON_BN_CLICKED(IDC_BTN_REFRESH, OnBnClickedBtnRefresh)
	ON_BN_CLICKED(IDC_BTN_GET, OnBnClickedBtnGet)
	ON_BN_CLICKED(IDC_BTN_FILTER, OnBnClickedBtnFilter)
END_MESSAGE_MAP()

void CHDList::OnBnClickedOk()
{
	OnOK();
}

void CHDList::OnBnClickedCancel()
{
	select_handler = "";
	OnCancel();
}
BOOL CHDList::OnInitDialog()
{
	FILE *fp;
	char c_temp[20];
	CString temp;

    CDialog::OnInitDialog();

	m_hdlist.ResetContent();

	if(_access("C:\\BASIC\\HandlerList.dat",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\HandlerList.dat", "r");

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

            m_hdlist.AddString(temp);
			::ZeroMemory(c_temp, sizeof(c_temp));
		}
        fclose(fp);
	} 

	UpdateData(FALSE);
	return TRUE;
}

void CHDList::OnLbnSelchangeListHandler()
{
	CString data;
	int num;

	num = m_hdlist.GetCurSel();
	m_hdlist.GetText(num,data);

	select_handler = data;
}

void CHDList::OnBnClickedBtnRefresh()
{
	FILE *fp;
	char c_temp[20];
	CString temp;

	m_hdlist.ResetContent();

	if(_access("C:\\BASIC\\HandlerList.dat",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\HandlerList.dat", "r");
		while( ( fgets(c_temp,20,fp)) != NULL)
		{
			temp = c_temp; 
			if( strlen(temp) < 5) break;

            m_hdlist.AddString(temp);
		}
        fclose(fp);
	} 

	UpdateData(FALSE);

}

void CHDList::OnBnClickedBtnGet()
{
    CString SummaryHost;
	long procID = -1;
	FILE *fp;

	DWORD dWord = 0;
	char Dir[MAX_PATH+20];
	char szBuf[20];
	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;

	::ZeroMemory((WIN32_FIND_DATA*)&FileData,sizeof(FileData));

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,SERVER_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find BASIC SERVER INITIALIZATION FILE. ... \nPlease call TEST Engineer.");
		return ;
    }

    // Close File Find Handle
	::FindClose(FileHandle); 
	dWord = ::GetPrivateProfileString("SUMINFO","SUMSERVER","SUMSERVER",szBuf,sizeof(szBuf),Dir);

	if(dWord != 0)
	{
		SummaryHost = szBuf;
	}
	else 
	{   AfxMessageBox("Error : Check INI File [ Servinfo.Ini ]  ");
	    return;
	}


    fp = fopen( "C:\\BASIC\\DataTransHand.bat", "w");
	fprintf(fp,"open %s\n",SummaryHost);
	fprintf(fp,"oratest\n");
	fprintf(fp,"oratest/99\n");
	fprintf(fp,"cd /LOG/BASIC\n");
	fprintf(fp,"bin\n");
	fprintf(fp,"get HandlerList.dat\n");
	fprintf(fp,"bye\n");
		
    fclose(fp);


	_chdir("c:\\BASIC");	
	system("ftp -s:DataTransHand.bat");

}

void CHDList::OnBnClickedBtnFilter()
{
	FILE *fp;
	char c_temp[20];
	CString temp;

	UpdateData(TRUE);  
	m_hdlist.ResetContent();

	if(_access("C:\\BASIC\\HandlerList.dat",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\HandlerList.dat", "r");
		while( ( fgets(c_temp,20,fp)) != NULL)
		{
			temp = c_temp; 
			if( strlen(temp) < 5) break;

			if(strstr(c_temp,m_handler) != NULL)
			{
               m_hdlist.AddString(temp);
			}
            
		}
        fclose(fp);
	} 

	UpdateData(FALSE);
	return ;

}


// CHDList message handlers
