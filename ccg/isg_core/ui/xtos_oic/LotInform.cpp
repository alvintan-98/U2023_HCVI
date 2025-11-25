// LotInform.cpp : implementation file
//

#include <afxsock.h>
#include <io.h>
#include "oic.h"
#include "stdafx.h"
#include "SimaxTK.h"
#include "LotInform.h"
#include "EqControl.h"

// CLotInform dialog

IMPLEMENT_DYNAMIC(CLotInform, CDialog)
CLotInform::CLotInform(CWnd* pParent /*=NULL*/)
	: CDialog(CLotInform::IDD, pParent)
    , m_handler(_T(""))
	, m_equip(_T(""))
	, m_operator(_T(""))
	, m_lotid(_T(""))
	, m_lotsize(_T(""))
	, m_board(_T(""))
	, m_cur_lot(_T(""))
	, m_allrt(FALSE)
{
}

CLotInform::~CLotInform()
{
}

void CLotInform::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Text(pDX, IDC_EDIT_HD, m_handler);
	DDX_Text(pDX, IDC_EDIT_EQUIP, m_equip);
	DDX_Text(pDX, IDC_EDIT_OPERATOR, m_operator);
	DDX_Text(pDX, IDC_EDIT_LOT, m_lotid);
	DDX_Text(pDX, IDC_EDIT_LOTSIZE, m_lotsize);
	DDX_Text(pDX, IDC_EDIT_BOARD, m_board);
	DDX_Text(pDX, IDC_EDIT_CUR_LOT, m_cur_lot);

	DDX_Check(pDX, IDC_CHK_ALLRT, m_allrt);
}


BEGIN_MESSAGE_MAP(CLotInform, CDialog)
	ON_BN_CLICKED(IDOK, OnBnClickedOk)	
	ON_BN_CLICKED(IDC_BTN_OPERATOR, OnBnClickedBtnOperator)
	ON_BN_CLICKED(IDC_BTN_HD, OnBnClickedBtnHd)
	ON_BN_CLICKED(IDC_RADIO_P, OnBnClickedRadioP)
	ON_BN_CLICKED(IDC_RADIO_E, OnBnClickedRadioE)
	ON_BN_CLICKED(IDC_RADIO_Q, OnBnClickedRadioQ)
	ON_BN_CLICKED(IDC_RADIO_R, OnBnClickedRadioR)
	ON_BN_CLICKED(IDC_RADIO_M, OnBnClickedRadioM)
	ON_BN_CLICKED(IDC_RADIO_X, OnBnClickedRadioX)
	ON_BN_CLICKED(IDC_RADIO_ER, OnBnClickedRadioEr)
	ON_BN_CLICKED(IDC_CHK_ALLRT, OnCheckAllrt)

	ON_BN_CLICKED(IDC_BTN_LOTDISPLAY, OnBnClickedBtnLotdisplay)
	ON_BN_CLICKED(IDCANCEL, OnBnClickedCancel)
END_MESSAGE_MAP()

BOOL CLotInform::OnInitDialog()
{
	int RetVal;

	CDialog::OnInitDialog();

    if((RetVal = InitStatus()) < 0) return FALSE;      // File Exist : HandlerList.dat OpList.dat CodeText.dat
	if((RetVal = ReadDataSetup1()) < 0) return FALSE;  // DATASETUP_INI
	if((RetVal = SummaryVarSet()) < 0) return FALSE;   // TESTERTABLE_INI, DATAID_INI

    /*  DataSetup1.ini => SumInfo.    
    1. PGMNAME     2. PARA       3. PART-MASK  4. SALE-CODE  5.Path-List,
    6. PmgLoadMode 7. FULL Part  8. StepId     9. FabSite   10.AssySite
    11. LineId     12. Prodid    13. RunID
    */

	/*  testertable.ini   
    1. idtester
    */

	/*  dataid1.ini   
    1. idstep     	2.idjig    	3.idsocket    	4.iddpkgqty
    */

	
	m_allrt = FALSE;
    m_handler="";
	m_equip = idtester;
	m_operator = "";
	m_lotid= "";
	m_lotsize = "";
	m_board=idjig;	
    
    CheckRadioButton(IDC_RADIO_P,IDC_RADIO_X,IDC_RADIO_P );   
	UpdateData(FALSE);	

	if(m_allrt) allrt_selected = 1;
	else  allrt_selected = 0;

	mode_selected = 1; // P mode		
	SetTestMode(mode_selected);
	UpdateData(FALSE);
	
	return TRUE;  // return TRUE  unless you set the focus to a control
}

// CLotInform message handlers

void CLotInform::OnBnClickedBtnOperator()
{
	UpdateData(TRUE);

    OPListDlg.m_operator = "";
	INT_PTR nResponse = OPListDlg.DoModal();
	if (nResponse == IDOK)
	{ 
		m_operator = OPListDlg.select_operator;
	}
	else if (nResponse == IDCANCEL)
	{ 
		m_operator = OPListDlg.select_operator;
	}
	UpdateData(FALSE);

}

void CLotInform::OnBnClickedBtnHd()
{
	UpdateData(TRUE);

    HDListDlg.m_handler = "";
	INT_PTR nResponse = HDListDlg.DoModal();
	if (nResponse == IDOK)
	{ 
		m_handler = HDListDlg.select_handler;
	}
	else if (nResponse == IDCANCEL)
	{
        m_handler = HDListDlg.select_handler;
	}
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioP()
{
	mode_selected = 1; // P mode		
	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioR()
{
	mode_selected = 2; // R mode
	SetTestMode(mode_selected);
	UpdateData(FALSE);

}

void CLotInform::OnBnClickedRadioE()
{
	mode_selected = 3; // E mode
	m_allrt = FALSE;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioM()
{
	mode_selected = 4; // M mode
	m_allrt = FALSE;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioQ()
{
	mode_selected = 5; // Q mode
	m_allrt = FALSE;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioX()
{
	mode_selected = 6; // X mode
	m_allrt = FALSE;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedRadioEr()
{
	mode_selected = 7; // ER mode
	m_allrt = FALSE;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnCheckAllrt()
{
	//allrt_selected = m_allrt;
	UpdateData(TRUE);	

	if(m_allrt == TRUE) allrt_selected = 1;
	else if(m_allrt == FALSE) allrt_selected = 0;

	SetTestMode(mode_selected);
	UpdateData(FALSE);
}

void CLotInform::OnBnClickedOk()
{
#if DEBUG_STARTLOT
	OnOK();
#else
	int Received =0;
	int err = 0;
	int Total = 0;
	int nLen = 0;
	int opLen = 0;
	int codeLen = 0;
	int jigLen = 0;
	int count = 0;
	int i =0;
	int RetVal;
	char temp_para[10];
	char temp_pgmname[50];

	UpdateData(TRUE);

	RetVal=0;
	DWORD dWord2=0;
	HANDLE FileHandle2 = NULL;

	// initialize command string for kingdom
	::ZeroMemory(tkin,sizeof(tkin));
	::ZeroMemory(opid,sizeof(opid));
	::ZeroMemory(lotdisplay,sizeof(lotdisplay));
	::ZeroMemory(tkincancel,sizeof(tkincancel));
	::ZeroMemory(eqpid,sizeof(eqpid));
	::ZeroMemory(code,sizeof(code));
	::ZeroMemory(enable,sizeof(enable));
	::ZeroMemory(disable,sizeof(disable));
	::ZeroMemory(maint,sizeof(maint));
	::ZeroMemory(eqipdisplay,sizeof(eqipdisplay));
	::ZeroMemory(totalcnt,sizeof(totalcnt));
	::ZeroMemory(eqpstatuschange,sizeof(eqpstatuschange));
	::ZeroMemory(mode_eqp,sizeof(mode_eqp));
	::ZeroMemory(comment,sizeof(comment));

	::ZeroMemory(cmd,sizeof(cmd));
	::ZeroMemory(LotBuf,sizeof(LotBuf));
	::ZeroMemory(OperatorBuf,sizeof(OperatorBuf));

	::ZeroMemory(temp_para,sizeof(temp_para));
	::ZeroMemory(temp_pgmname,sizeof(temp_pgmname));


	strcpy(tkin,"CMD=TKIN LOTID=");
	strcpy(opid," OPERID=");
	strcpy(lotdisplay,"CMD=LOTDISPLAY LOTID=");
	strcpy(tkincancel,"CMD=TKINCANCEL LOTID=");
	strcpy(eqpid," EQPID=");
	strcpy(code,"CODE=");
	strcpy(enable,"CMD=ENABLE EQPID=");
	strcpy(disable,"CMD=DISABLE EQPID=");
	strcpy(maint,"CMD=MAINT EQPID=");
	strcpy(eqipdisplay,"CMD=EQPDISPLAY EQPID=");
	strcpy(eqpstatuschange,"CMD=EQPSTATUSCHANGE EQPID=");
	strcpy(mode_eqp," MODE=ENABLE ");
	strcpy(comment," COMMENT=\"\"");
	


	if( (RetVal = ReadDataSetup1()) < 0) return;
    if( (RetVal = DataCheck()) < 0) return;



	if(mode_selected == 1)  // P
	{      
        if( (MySimaxTK.BoardCheckBasic(EquipBuf,JigBuf)) == FALSE) return;
        
		::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,tkin,strlen(tkin));					// CMD=TKIN LOTID=
		strncat(cmd,LotBuf,strlen(LotBuf));				// lot name
		strncat(cmd,eqpid,strlen(eqpid));				// EQPID=
		strncat(cmd,EquipBuf,strlen(EquipBuf));	        // systemname
		strncat(cmd,opid,strlen(opid));					// OPERID=
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));	// operator id
		
		if( (RetVal = LotTrackIn(cmd)) < 0 ) return;	
		else
		{
			SInfo.DPkgQty = MySimaxTK.Recv_dpkgqty;
			SInfo.Lot = MySimaxTK.Recv_lot;
			SInfo.LotSize = MySimaxTK.Recv_lotsize;
			SInfo.PartId = MySimaxTK.Recv_partno;
			SInfo.StepId = MySimaxTK.Recv_stepid;
		}

		sprintf(temp_para,"%s",SumInfo.Para);
		sprintf(temp_pgmname,"%s",SumInfo.PgmName);

		AfxMessageBox(MySimaxTK.Recv_partno);

		if( (RetVal = MySimaxTK.PgmCheckBasic(MySimaxTK.Recv_partno, cur_tgroup, MySimaxTK.Recv_stepid, temp_para, temp_pgmname)) == FALSE ) return;	
	}
	else if(mode_selected == 2) // R
	{
        if( (MySimaxTK.BoardCheckBasic(EquipBuf,JigBuf)) == FALSE) return;
        
		::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,tkin,strlen(tkin));					// CMD=TKIN LOTID=
		strncat(cmd,LotBuf,strlen(LotBuf));				// lot name
		strncat(cmd,eqpid,strlen(eqpid));				//  EQPID=
		strncat(cmd,EquipBuf,strlen(EquipBuf));	// systemname
		strncat(cmd,opid,strlen(opid));					// OPERID=
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));	// operator id
		
		if( (RetVal = LotTrackIn(cmd)) < 0) return;
		else
		{
			SInfo.DPkgQty = MySimaxTK.Recv_dpkgqty;
			SInfo.Lot = MySimaxTK.Recv_lot;
			SInfo.LotSize = MySimaxTK.Recv_lotsize;
			SInfo.PartId = MySimaxTK.Recv_partno;
			SInfo.StepId = MySimaxTK.Recv_stepid;
		}

		
		sprintf(temp_para,"%s",SumInfo.Para);
		sprintf(temp_pgmname,"%s",SumInfo.PgmName);

		if( (RetVal = MySimaxTK.PgmCheckBasic(MySimaxTK.Recv_partno, cur_tgroup, MySimaxTK.Recv_stepid, temp_para, temp_pgmname)) == FALSE ) return;	
	}
	else if(mode_selected == 3) // E
	{
		::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));
		strncat(cmd,EquipBuf,strlen(EquipBuf));
		strncat(cmd,opid,strlen(opid));
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));
		strcat(cmd," MODE=DISABLE ");
		strcat(cmd," CODE=E20 ");	

        if( (RetVal = EquipDisable(3, cmd)) < 0) return;  // 3: EQSTATUSCHANGE
        
	}
	else if(mode_selected == 4) // M
	{
        ::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));
		strncat(cmd,EquipBuf,strlen(EquipBuf));
		strncat(cmd,opid,strlen(opid));
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));
		strcat(cmd," MODE=DISABLE ");
		strcat(cmd," CODE=E20 ");	

        if( (RetVal = EquipDisable(3, cmd)) < 0) return; // 3: EQSTATUSCHANGE
	    
	}
	else if(mode_selected == 5) // Q
	{
        ::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));
		strncat(cmd,EquipBuf,strlen(EquipBuf));
		strncat(cmd,opid,strlen(opid));
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));
		strcat(cmd," MODE=DISABLE ");
		strcat(cmd," CODE=E30 ");	

        if( (RetVal = EquipDisable(3, cmd)) < 0) return;  // 3: EQSTATUSCHANGE
	} 
	else if(mode_selected == 7) // ER
	{
        ::ZeroMemory(cmd,sizeof(cmd));
		strncat(cmd,eqpstatuschange,strlen(eqpstatuschange));
		strncat(cmd,EquipBuf,strlen(EquipBuf));
		strncat(cmd,opid,strlen(opid));
		strncat(cmd,OperatorBuf,strlen(OperatorBuf));
		strcat(cmd," MODE=DISABLE ");
		strcat(cmd," CODE=E20 ");	

        if( (RetVal = EquipDisable(3, cmd)) < 0) return; // 3: EQSTATUSCHANGE
	}
	else if(mode_selected == 6) // X
	{
        WriteSummaryData(2);     
		OnCancel();
		return;
	}
	else
	{
        AfxMessageBox("Check Test Mode");		
		return;
	}
	

     InfoDlg.I_MODE = SumInfo.Mode;
	 InfoDlg.I_STEPID = SInfo.StepId;  //SIMAX
	 InfoDlg.I_TESTER = SumInfo.Equip;
	 InfoDlg.I_STATION = TEST_HEAD_NUM;
	 InfoDlg.I_PARA = SumInfo.Para;
	 InfoDlg.I_HANDLER = SumInfo.Handler;
	 InfoDlg.I_DEVICE = SumInfo.Device;
	 InfoDlg.I_SALECODE = SumInfo.SaleCode;
	 InfoDlg.I_PROGRAM = SumInfo.PgmName;
	 InfoDlg.I_LOT = SInfo.Lot;         //SIMAX
	 InfoDlg.I_LOTSIZE = SInfo.LotSize; //SIMAX
	 InfoDlg.I_DPKGQTY = SInfo.DPkgQty; //SIMAX
	 InfoDlg.I_PARTNO = SInfo.PartId;   //SIMAX 


     INT_PTR nResponse = InfoDlg.DoModal();
	 if (nResponse == IDOK) 
	 {
		 WriteSummaryData(1);
		 FileIdWrite();

         OnOK();	
	 }
	 else WriteSummaryData(2);
#endif
}

void CLotInform::FileIdWrite(void)
{
	    FILE *fp_out;
		char idfilename[100];

		strcpy(idfilename,"");
		strcpy(idfilename,BASIC_DIR);
		strcat(idfilename,DATAID_INI);        
		
	    fp_out=fopen(idfilename,"w");
		// IDINFO STEPID BOARDID SOCKETID DPKGQTY
        fprintf(fp_out,"[IDINFO]\n");
		fprintf(fp_out,"STEPID=%s\n",SInfo.StepId);
		fprintf(fp_out,"BOARDID=%s\n",JigBuf);
		fprintf(fp_out,"SOCKETID=%s\n",idsocket);
		fprintf(fp_out,"DPKGQTY=%s\n",SInfo.DPkgQty);
	    fclose(fp_out);
}

bool CLotInform::DeleteGabageFile(void)
{
	HANDLE			hSearch;
	WIN32_FIND_DATA FileData;
	char			tmpdir[100];
	int				i=0,k=0;
	BOOL			fFinished;
	char			DelFileList[50][100];

	SetCurrentDirectory("c:\\BASIC\\");

	strcpy(tmpdir,"monit_*");
	hSearch = FindFirstFile(tmpdir,&FileData);
	if(hSearch == INVALID_HANDLE_VALUE)return FALSE;
	else{
		k=0;
		lstrcpy(DelFileList[k],FileData.cFileName);
		k++;
		fFinished=FALSE;
		while(!fFinished){
			if(!FindNextFile(hSearch,&FileData)){
				lstrcpy(DelFileList[k],FileData.cFileName);
				k++;
			}
			if(GetLastError() == ERROR_NO_MORE_FILES){
						fFinished = TRUE;
						SetLastError(0L);
			}
		}
	}
	FindClose(hSearch);
	for(i=0;i<k;i++){
//		AfxMessageBox(DelFileList[i]);
		DeleteFile(DelFileList[i]);
	}

	strcpy(tmpdir,"summary_*");
	hSearch = FindFirstFile(tmpdir,&FileData);
	if(hSearch == INVALID_HANDLE_VALUE)return FALSE;
	else{
		k=0;
		lstrcpy(DelFileList[k],FileData.cFileName);
		k++;
		fFinished=FALSE;
		while(!fFinished){
			
			if(!FindNextFile(hSearch,&FileData)){
				lstrcpy(DelFileList[k],FileData.cFileName);
				k++;
			}
			if(GetLastError() == ERROR_NO_MORE_FILES){
						fFinished = TRUE;
						SetLastError(0L);
			}
		}
	}
	FindClose(hSearch);

	for(i=0;i<k;i++){
//		AfxMessageBox(DelFileList[i]);
		DeleteFile(DelFileList[i]);
	}
	return TRUE;
}

int CLotInform::InitStatus(void)
{

 char Dir[100];
 int FileOK;
 HANDLE FileHandle = NULL;
 WIN32_FIND_DATA FileData;


  /***************************************
   Existing File Check
  ------------------------------------
   HandlerList.dat
   OpList.dat   
   CodeText.dat
   initialize SumInfo
  *****************************************/

  FileOK = 1;

  strcpy(Dir,"");
  strcpy(Dir,BASIC_DIR);
  strcat(Dir,"HandlerList.dat");
  if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find File  [HandlerList.dat]. ... \nPlease call TEST Engineer.");
		FileOK = 0;
	}
	::FindClose(FileHandle); // close File Find HandlerList.dat

  if( FileOK == 0 ) return(-1);  



  strcpy(Dir,"");
  strcpy(Dir,BASIC_DIR);
  strcat(Dir,"OpList.dat");
  if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find File [OpList.dat]. ... \nPlease call TEST Engineer.");
		FileOK = 0;
	}
	::FindClose(FileHandle); // close File Find OpList.dat
  if( FileOK == 0 ) return(-2); 


  strcpy(Dir,"");
  strcpy(Dir,BASIC_DIR);
  strcat(Dir,"CodeText.dat");
  if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find File [CodeText.dat]. ... \nPlease call TEST Engineer.");
		FileOK = 0;
	}
	::FindClose(FileHandle); // close File Find CodeText.dat
  if( FileOK == 0 ) return(-3);
   
	SumInfo.Mode = "";
	SumInfo.Equip = "";
	SumInfo.Para = "";
	SumInfo.Handler = "";
	SumInfo.Device = "";
	SumInfo.SaleCode = "";
	SumInfo.PgmName = "";
	SumInfo.LotName = "";
	SumInfo.LotSize = "";
	SumInfo.Operator = "";
	SumInfo.PgmLoadMode = "";
	SumInfo.Path = "";
	SumInfo.LineId = "";
	SumInfo.FullPartId = "";
	SumInfo.StepId = "";
	SumInfo.FabSite = "";
	SumInfo.AssySite = "";
	SumInfo.ProdId = "";
	SumInfo.RunId = "";
	SumInfo.DPkgQty = "";   
   
    return 0;

}

   /*  DataSetup1.ini     
    1. PGMNAME     2. PARA       3. PART-MASK  4. SALE-CODE  5.Path-List,
    6. PmgLoadMode 7. FULL Part  8. StepId     9. FabSite   10.AssySite
    11. LineId     12. Prodid    13. RunID
    */

int CLotInform::ReadDataSetup1(void)
{     
    
	DWORD dWord = 0;
	char Dir[MAX_PATH+20];
	char szBuf[100];
	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;

	SimaxModule = 1;

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,DATASETUP_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox( "NO SetUp FILE ... Please Setup Again !!!");
        return(-1);
    }   
	::FindClose(FileHandle); 

    /*       
    1. PGMNAME     2. PARA        3. DEVICE  4. SALECODE  5.PATH,
    6. PGMLOADMODE 7. FULLPARTID  8. STEPID  9. FABSITE  10.ASSYSITE
   11. LINEID     12. PRODID     13. RUNID
    */

	//PgmName
	dWord = ::GetPrivateProfileString("SETUPINFO","PGMNAME","PGMNAME",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.PgmName = szBuf;
	else SumInfo.PgmName = "NA"; 
	//Para
	dWord = ::GetPrivateProfileString("SETUPINFO","PARA","PARA",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.Para = szBuf;
	else SumInfo.Para = "NA";
	//Device
	dWord = ::GetPrivateProfileString("SETUPINFO","DEVICE","DEVICE",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.Device = szBuf;
	else SumInfo.Device = "NA";
	//Salecode
	dWord = ::GetPrivateProfileString("SETUPINFO","SALECODE","SALECODE",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.SaleCode = szBuf;
	else SumInfo.SaleCode = "NA"; 
	//Path
	dWord = ::GetPrivateProfileString("SETUPINFO","PATH","PATH",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.Path = szBuf;
	else SumInfo.Path = "NA";
	//PgmLoadMode
	dWord = ::GetPrivateProfileString("SETUPINFO","PGMLOADMODE","PGMLOADMODE",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.PgmLoadMode = szBuf;
	else SumInfo.PgmLoadMode = "NA";
	//FullPartId
	dWord = ::GetPrivateProfileString("SETUPINFO","FULLPARTID","FULLPARTID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.FullPartId = szBuf;
	else SumInfo.FullPartId = "NA"; 

	//StepId
	dWord = ::GetPrivateProfileString("SETUPINFO","STEPID","STEPID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) 
	{
		SumInfo.StepId = szBuf;
		if( szBuf[0]== 'S') SimaxModule = 2;
	    else  SimaxModule = 1;
	}
	else SumInfo.StepId = "NA";

	//FabSite
	dWord = ::GetPrivateProfileString("SETUPINFO","FABSITE","FABSITE",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.FabSite = szBuf;
	else SumInfo.FabSite = "NA";
	//AssySite
	dWord = ::GetPrivateProfileString("SETUPINFO","ASSYSITE","ASSYSITE",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.AssySite = szBuf;
	else SumInfo.AssySite = "NA";
	//LineId
	dWord = ::GetPrivateProfileString("SETUPINFO","LINEID","LINEID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.LineId = szBuf;
	else SumInfo.LineId = "NA";
	//ProdId
	dWord = ::GetPrivateProfileString("SETUPINFO","PRODID","PRODID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.ProdId = szBuf;
	else SumInfo.ProdId = "NA";
	//RunId
	dWord = ::GetPrivateProfileString("SETUPINFO","RUNID","RUNID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) SumInfo.RunId = szBuf;
	else SumInfo.RunId = "NA";

    return(0);
 
}

/* Set Summary Variable */
/* TesterName : idtester */
/* BoardID : idjig */
/* idstep, idjig, idsocket, iddpkgqty  */ 



int  CLotInform::SummaryVarSet(void)
{
	DWORD dWord = 0;
	char Dir[MAX_PATH+20];
	char szBuf[100];
	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;


	CString temp;
	char c_temp[20];
	CString MyComupter;
	char strName[20];	
    FILE *fp;	


	::ZeroMemory(strName,sizeof(strName));
	::gethostname(strName,sizeof(strName));
	
    MyComupter = strName;	

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,TESTERTABLE_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox( "NO TesterTable.ini FILE ... !!!");
        return(-1);
    }   
	::FindClose(FileHandle); 


	dWord = ::GetPrivateProfileString("TESTERINFO","HOSTNAME","HOSTNAME",szBuf,sizeof(szBuf),Dir);
	
	if(dWord != 0) 
	{
		if(!strcmp(MyComupter,szBuf)) 
		{
			::ZeroMemory(szBuf,sizeof(szBuf));

           dWord = ::GetPrivateProfileString("TESTERINFO","EQUIP","EQUIP",szBuf,sizeof(szBuf),Dir);
	       
		   if(dWord != 0) idtester = szBuf;
		   else
		   {
               AfxMessageBox( "Can't Find EQUIP in the testertable.ini ");
               return(-1);
		   }
		}
		else
		{
			AfxMessageBox( "Does not match [ComputerName and HOSTNNAME]");
            return(-1);
		}
		
	}
	else 
	{   AfxMessageBox("Can't Find HOSTNAME in the file testertable.ini  ");
	    return(-1);
	}

    

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,DATAID_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox( "NO DataId1.ini FILE ... !!!");
        return(-1);
    }   
	::FindClose(FileHandle); 

/* idstep, idjig, idsocket, iddpkgqty  */  
	dWord = ::GetPrivateProfileString("IDINFO","STEPID","STEPID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) { idstep = szBuf; }
	else idstep = "NA";

	dWord = ::GetPrivateProfileString("IDINFO","BOARDID","BOARDID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) { idjig = szBuf; }
	else idjig = "NA";

	dWord = ::GetPrivateProfileString("IDINFO","SOCKETID","SOCKETID",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) { idsocket = szBuf; }
	else idsocket = "NA";

	dWord = ::GetPrivateProfileString("IDINFO","DPKGQTY","DPKGQTY",szBuf,sizeof(szBuf),Dir);
	if(dWord != 0) { iddpkgqty = szBuf; }
	else iddpkgqty = "0";




	if(_access("C:\\BASIC\\DataLot1.txt",00) != -1)
	{
		fp = fopen( "C:\\BASIC\\DataLot1.txt", "r");
		fgets(c_temp,20,fp); 
		temp = c_temp; 
		if( strlen(temp) > 1)
		{	m_cur_lot = temp;  SInfo.Lot = temp;  }

        fclose(fp);
	} 

	return(0);

}

int CLotInform::DataCheck(void)
{  
	int nLen=0;
	int nSizeLen=0;
	int opLen=0; 
	int jigLen=0; 
	int hdLen=0; 
	int eqLen=0;



	if(mode_selected == 1 || mode_selected == 2)   // Handler,Equip,Operator,Lotname,BoardId Check
	{
		//Lot Name Length
		nLen = GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
		if(nLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		//Operator Name Length
		opLen = GetDlgItemText(IDC_EDIT_OPERATOR,OperatorBuf,sizeof(OperatorBuf)); // operator 사번
		if(opLen==0){ AfxMessageBox("Check Operator Name"); return(-1); }

		//Board ID Length
		jigLen = GetDlgItemText(IDC_EDIT_BOARD,JigBuf,sizeof(JigBuf)); // Board ID 
		if(jigLen==0){ AfxMessageBox("Check Jig Name"); return(-1); }
		
		//Handler ID Length
		hdLen = GetDlgItemText(IDC_EDIT_HD,HandlerBuf,sizeof(HandlerBuf)); // Handler ID
		if(hdLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
		
		//Equip Name Length
		eqLen = GetDlgItemText(IDC_EDIT_EQUIP,EquipBuf,sizeof(EquipBuf)); // Equip Name
		if(eqLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		if(EquipBuf != idtester)
		{
           AfxMessageBox("Can't Change Tester Name"); return(-1);
		}
        
		
		SInfo.Lot = LotBuf; 

		SumInfo.LotName = LotBuf;		
		SumInfo.Equip = EquipBuf;
		SumInfo.Handler = HandlerBuf;
		SumInfo.Operator = OperatorBuf;	
		SumInfo.Mode = tmode;


	}
	else if(mode_selected == 3)   // EMODE: Handler,Equip,Operator,Lotname,BoardId Check
	{
		//Lot Name Length
		nLen = GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
		if(nLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
        
		//LotSize Length
		nSizeLen = GetDlgItemText(IDC_EDIT_LOTSIZE,LotSizeBuf,sizeof(LotSizeBuf)); //lot name size
		if(nSizeLen==0){ AfxMessageBox("Check Lot Size"); return(-1); }


		//Operator Name Length
		opLen = GetDlgItemText(IDC_EDIT_OPERATOR,OperatorBuf,sizeof(OperatorBuf)); // operator 사번
		if(opLen==0){ AfxMessageBox("Check Operator Name"); return(-1); }

		//Board ID Length
		jigLen = GetDlgItemText(IDC_EDIT_BOARD,JigBuf,sizeof(JigBuf)); // Board ID 
		if(jigLen==0){ AfxMessageBox("Check Jig Name"); return(-1); }
		
		//Handler ID Length
		hdLen = GetDlgItemText(IDC_EDIT_HD,HandlerBuf,sizeof(HandlerBuf)); // Handler ID
		if(hdLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
		
		//Equip Name Length
		eqLen = GetDlgItemText(IDC_EDIT_EQUIP,EquipBuf,sizeof(EquipBuf)); // Equip Name
		if(eqLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		if(EquipBuf != idtester)
		{
           AfxMessageBox("Can't Change Tester Name"); return(-1);
		}

		
	    SInfo.PartId = SumInfo.ProdId;
		SInfo.Lot = LotBuf;
		SInfo.LotSize = LotSizeBuf;
		SInfo.DPkgQty = "0";
		SInfo.StepId = SumInfo.StepId;     

		SumInfo.LotName = LotBuf;		
		SumInfo.Equip = EquipBuf;
		SumInfo.Handler = HandlerBuf;
		SumInfo.Operator = OperatorBuf;	
		SumInfo.LotSize = LotSizeBuf;
		SumInfo.Mode = tmode;


	}
	else if(mode_selected == 7)   // ERMODE Handler,Equip,Operator,Lotname,BoardId Check
	{
		//Lot Name Length
		nLen = GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
		if(nLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
        
		//LotSize Length
		nSizeLen = GetDlgItemText(IDC_EDIT_LOTSIZE,LotSizeBuf,sizeof(LotSizeBuf)); //lot name size
		if(nSizeLen==0){ AfxMessageBox("Check Lot Size"); return(-1); }


		//Operator Name Length
		opLen = GetDlgItemText(IDC_EDIT_OPERATOR,OperatorBuf,sizeof(OperatorBuf)); // operator 사번
		if(opLen==0){ AfxMessageBox("Check Operator Name"); return(-1); }

		//Board ID Length
		jigLen = GetDlgItemText(IDC_EDIT_BOARD,JigBuf,sizeof(JigBuf)); // Board ID 
		if(jigLen==0){ AfxMessageBox("Check Jig Name"); return(-1); }
		
		//Handler ID Length
		hdLen = GetDlgItemText(IDC_EDIT_HD,HandlerBuf,sizeof(HandlerBuf)); // Handler ID
		if(hdLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
		
		//Equip Name Length
		eqLen = GetDlgItemText(IDC_EDIT_EQUIP,EquipBuf,sizeof(EquipBuf)); // Equip Name
		if(eqLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		if(EquipBuf != idtester)
		{
           AfxMessageBox("Can't Change Tester Name"); return(-1);
		}

		
		SInfo.PartId = SumInfo.ProdId;
		SInfo.Lot = LotBuf;
		SInfo.LotSize = LotSizeBuf;
		SInfo.DPkgQty = "0"; 
		SInfo.StepId = SumInfo.StepId;      

		SumInfo.LotName = LotBuf;
		SumInfo.LotSize = LotSizeBuf;
		SumInfo.Equip = EquipBuf;
		SumInfo.Handler = HandlerBuf;
		SumInfo.Operator = OperatorBuf;		
		SumInfo.Mode = tmode;

	}
    else if(mode_selected == 4)   // MMODE: Handler,Equip,Operator,Lotname,BoardId Check
	{
		//Lot Name Length
		nLen = GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
		if(nLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
        
		//LotSize Length
		nSizeLen = GetDlgItemText(IDC_EDIT_LOTSIZE,LotSizeBuf,sizeof(LotSizeBuf)); //lot name size
		if(nSizeLen==0){ AfxMessageBox("Check Lot Size"); return(-1); }


		//Operator Name Length
		opLen = GetDlgItemText(IDC_EDIT_OPERATOR,OperatorBuf,sizeof(OperatorBuf)); // operator 사번
		if(opLen==0){ AfxMessageBox("Check Operator Name"); return(-1); }

		//Board ID Length
		jigLen = GetDlgItemText(IDC_EDIT_BOARD,JigBuf,sizeof(JigBuf)); // Board ID 
		if(jigLen==0){ AfxMessageBox("Check Jig Name"); return(-1); }
		
		//Handler ID Length
		hdLen = GetDlgItemText(IDC_EDIT_HD,HandlerBuf,sizeof(HandlerBuf)); // Handler ID
		if(hdLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
		
		//Equip Name Length
		eqLen = GetDlgItemText(IDC_EDIT_EQUIP,EquipBuf,sizeof(EquipBuf)); // Equip Name
		if(eqLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		if(EquipBuf != idtester)
		{
           AfxMessageBox("Can't Change Tester Name"); return(-1);
		}		

		SInfo.PartId = SumInfo.ProdId;
		SInfo.Lot = LotBuf;
		SInfo.LotSize = LotSizeBuf;
		SInfo.DPkgQty = "0"; 
		SInfo.StepId = SumInfo.StepId;      

		SumInfo.LotName = LotBuf;
		SumInfo.LotSize = LotSizeBuf;
		SumInfo.Equip = EquipBuf;
		SumInfo.Handler = HandlerBuf;
		SumInfo.Operator = OperatorBuf;		
		SumInfo.Mode = tmode;


	}
    else if(mode_selected == 5)   // ERMODE Handler,Equip,Operator,Lotname,BoardId Check
	{
		//Lot Name Length
		nLen = GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
		if(nLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
        
		//LotSize Length
		nSizeLen = GetDlgItemText(IDC_EDIT_LOTSIZE,LotSizeBuf,sizeof(LotSizeBuf)); //lot name size
		if(nSizeLen==0){ AfxMessageBox("Check Lot Size"); return(-1); }


		//Operator Name Length
		opLen = GetDlgItemText(IDC_EDIT_OPERATOR,OperatorBuf,sizeof(OperatorBuf)); // operator 사번
		if(opLen==0){ AfxMessageBox("Check Operator Name"); return(-1); }

		//Board ID Length
		jigLen = GetDlgItemText(IDC_EDIT_BOARD,JigBuf,sizeof(JigBuf)); // Board ID 
		if(jigLen==0){ AfxMessageBox("Check Jig Name"); return(-1); }
		
		//Handler ID Length
		hdLen = GetDlgItemText(IDC_EDIT_HD,HandlerBuf,sizeof(HandlerBuf)); // Handler ID
		if(hdLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }
		
		//Equip Name Length
		eqLen = GetDlgItemText(IDC_EDIT_EQUIP,EquipBuf,sizeof(EquipBuf)); // Equip Name
		if(eqLen==0){ AfxMessageBox("Check Lot Name"); return(-1); }

		if(EquipBuf != idtester)
		{
           AfxMessageBox("Can't Change Tester Name"); return(-1);
		}

		
		SInfo.PartId = SumInfo.ProdId;
		SInfo.Lot = LotBuf;
		SInfo.LotSize = LotSizeBuf;
		SInfo.DPkgQty = "0"; 
		SInfo.StepId = SumInfo.StepId;      

		SumInfo.LotName = LotBuf;
		SumInfo.LotSize = LotSizeBuf;
		SumInfo.Equip = EquipBuf;
		SumInfo.Handler = HandlerBuf;
		SumInfo.Operator = OperatorBuf;		
		SumInfo.Mode = tmode;

	}
    else if(mode_selected == 6)   // X mode Handler,Equip,Operator,Lotname,BoardId Check
	{
		return 0;
	}
	else
	{
        AfxMessageBox("Select Test Mode..."); return(-1);
	}


	if(!strncmp(EquipBuf,"CA",2)) strcpy(cur_tgroup,"CA%");
    else if(!strncmp(EquipBuf,"TI",2)) strcpy(cur_tgroup,"TI%");
    else if(!strncmp(EquipBuf,"A5",2)) strcpy(cur_tgroup,"A5%");
    else if(!strncmp(EquipBuf,"FU",2)) strcpy(cur_tgroup,"FU%");
    else if(!strncmp(EquipBuf,"DE",2)) strcpy(cur_tgroup,"DE%");
    else if(!strncmp(EquipBuf,"QU",2)) strcpy(cur_tgroup,"QU%");
    else if(!strncmp(EquipBuf,"T1",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"T2",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"T4",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"T5",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"T6",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"T7",2)) strcpy(cur_tgroup,"AD%");
    else if(!strncmp(EquipBuf,"F8",2)) strcpy(cur_tgroup,"AD%");
    else {  cur_tgroup[0] = EquipBuf[0];
            cur_tgroup[1] = EquipBuf[1];
            cur_tgroup[2] = '%';
            cur_tgroup[3] = '\0';
    }

	return 0;
}

int CLotInform::LotTrackIn(char * cmd)
{
	int RetVal;


	MySimaxTK.MakeSocketEnvironment();
	MySimaxTK.MakeSocketInformation(SimaxModule);
	if(!MySimaxTK.ConnectToServer())
	{
		AfxMessageBox("Simax Server Connection Failed when ENABLE...");
		return -1;
	}
	MySimaxTK.SendDataToServer(cmd,SENDLEN);
	RetVal=0;
	RetVal=MySimaxTK.ReceiveDataFromServer(1,RECEIVELEN); // 1: TRACKIN
    disabled = MySimaxTK.Recv_disabled;

	if(RetVal<0)
	{
		if(disabled == 1) 
		{ 
			
			EqControlDlg.EQ_EQUIP = EquipBuf;
			EqControlDlg.EQ_OPERATOR = OperatorBuf;
			EqControlDlg.SimaxModule = SimaxModule;
            EqControlDlg.DoModal();	

			return -1; 
		}
		else { AfxMessageBox(MySimaxTK.Recv_ims_msg); AfxMessageBox("TRACKIN .. ERROR"); return(-1);}
	}
	else
	{	AfxMessageBox("TRACKIN .. OK");   return 0; }


	return 0;
}

int CLotInform::EquipDisable(int cmdmode, char * cmd)  
{
	int RetVal;


	MySimaxTK.MakeSocketEnvironment();
	MySimaxTK.MakeSocketInformation(SimaxModule);
	if(!MySimaxTK.ConnectToServer())
	{
		AfxMessageBox("Simax Server Connection Failed when ENABLE...");
		return -1;
	}
	MySimaxTK.SendDataToServer(cmd,SENDLEN);
	RetVal=0;
	RetVal=MySimaxTK.ReceiveDataFromServer(3,RECEIVELEN); // 3: EQSTATUSCHANGE

	disabled = MySimaxTK.Recv_disabled;
	if(RetVal<0)
	{
		if(disabled == 1) { AfxMessageBox("EQUIP.. ALREADY DISABLED..OK"); return 0; }
		else { AfxMessageBox("EQUIP.. DISABLED..ERROR"); return(-1);}
	}
	else
	{	AfxMessageBox("EQUIP.. DISABLED..OK");   return 0; }

	return 0;
}

int CLotInform::WriteSummaryData(int wmode)
{

	FILE *fp_out, *fp_out_lot;
	char SumFileName[100];
	CString temp_lotname;
	CString MyDateTime;   // yyyymmddhhmm

        
	SumInfo.StartTime = MyDateTime;

	sprintf(SumFileName,"c:\\BASIC\\DataSummary1.txt");
	fp_out=fopen(SumFileName,"w");
    if(wmode==1){		 

        fprintf(fp_out,"%s\n",SumInfo.Mode);
		fprintf(fp_out,"%s\n",SumInfo.Equip);
		fprintf(fp_out,"%s\n","1");
		fprintf(fp_out,"%s\n",SumInfo.Para);
		fprintf(fp_out,"%s\n",SumInfo.Handler);
		fprintf(fp_out,"%s\n",SumInfo.Device);
		fprintf(fp_out,"%s\n",SumInfo.SaleCode);
		fprintf(fp_out,"%s\n",SumInfo.PgmName);

		if(allrt_selected ==1) temp_lotname = SumInfo.LotName + "_X";
		else temp_lotname = SumInfo.LotName;
		fprintf(fp_out,"%s\n",temp_lotname); 


		fp_out_lot=fopen("C:\\BASIC\\DataLot1.txt","w");
		fprintf(fp_out_lot,"%s\n",SumInfo.LotName); 
		fclose(fp_out_lot);

		fprintf(fp_out,"%s\n",SumInfo.LotSize);
		fprintf(fp_out,"%s\n",SumInfo.ProdId);
		fprintf(fp_out,"%s\n",SumInfo.StartTime);
		fprintf(fp_out,"%s\n",SumInfo.Operator);

	}             
	else 
	{ fprintf(fp_out,"X\n");
	}

        
    fclose(fp_out);
	return 0;
}

void CLotInform::OnBnClickedBtnLotdisplay()
{
	
	int Received =0;
	int err = 0;
	int Total = 0;
	int nLen = 0;
	int opLen = 0;
	int codeLen = 0;
	int jigLen = 0;
	int count = 0;
	int i =0;
	int RetVal;	

	RetVal=0;
	DWORD dWord2=0;
	HANDLE FileHandle2 = NULL;    

	// initialize command string for kingdom
	::ZeroMemory(lotdisplay,sizeof(lotdisplay));
	::ZeroMemory(cmd,sizeof(cmd));
    ::ZeroMemory(LotBuf,sizeof(LotBuf));

	GetDlgItemText(IDC_EDIT_LOT,LotBuf,sizeof(LotBuf)); //lot name size
  
	strcpy(lotdisplay,"CMD=LOTDISPLAY LOTID=");
	strcat(lotdisplay, LotBuf);

	strncat(cmd,lotdisplay,strlen(lotdisplay));	


	MySimaxTK.MakeSocketEnvironment();
	MySimaxTK.MakeSocketInformation(SimaxModule);
	if(!MySimaxTK.ConnectToServer())
	{
		AfxMessageBox("Simax Server Connection Failed when ENABLE...");
		return;
	}
	MySimaxTK.SendDataToServer(cmd,SENDLEN);
	RetVal=0;
	RetVal=MySimaxTK.ReceiveDataFromServer(11,RECEIVELEN);  //11 : BASIC_JIG
	if(RetVal<0)
			AfxMessageBox("ERROR");
	else
	{
		    SInfo.PartId = MySimaxTK.Recv_partno;
			SInfo.LotSize = MySimaxTK.Recv_lotsize;
			SInfo.StepId = MySimaxTK.Recv_stepid;
			SInfo.DPkgQty = MySimaxTK.Recv_dpkgqty;
			SInfo.Lot = MySimaxTK.Recv_lot;

			AfxMessageBox("OK");  
	}
}

void CLotInform::OnBnClickedCancel()
{
	OnCancel();
}

int CLotInform::SetTestMode(int mode_num)
{    		
    ::ZeroMemory(tmode,sizeof(tmode));
    ::ZeroMemory(mode,sizeof(mode));

    switch (mode_num)
	{
	    case 1:
			    strcpy(tmode,"XP");

				strcpy(mode,"PRODUCTION");
				m_lotid = "";
				m_lotsize = "";			

				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_SHOW);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_HIDE);                
				GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_HIDE);
		        break;
		case 2: 
			    strcpy(tmode,"XR");

				strcpy(mode,"PRODUCTION");
				m_lotid = "";
				m_lotsize = "";

				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_SHOW);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_HIDE);  
                GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_HIDE);
		        break;
		case 3:
			    strcpy(tmode,"XE");

				strcpy(mode,"ENGR");
				m_lotid = "ENGLOT";
				m_lotsize = "300";

				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_HIDE);			
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_SHOW);  
                GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_SHOW);
		        break;
		case 4:
			    strcpy(tmode,"XM");
				strcpy(mode,"MAINT");
				m_lotid = "MNTLOT";
				m_lotsize = "300";
			
				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_HIDE);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_SHOW);  
                GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_SHOW);
		        break;
		case 5:
			    strcpy(tmode,"XQ");
				strcpy(mode,"QA");
				m_lotid = "QALOT";
				m_lotsize = "";
			
				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_HIDE);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_SHOW);  
                GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_SHOW);
		        break;
		case 6:
			    strcpy(tmode,"XFR");
				strcpy(mode,"X");
				m_lotid = "NO-LOT";
			
				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_HIDE);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_SHOW);  
                GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_SHOW);
		        break;
		case 7:
			    strcpy(tmode,"XE");
				strcpy(mode,"ER");
				m_lotid = "";
				m_lotsize = "";
			   
				GetDlgItem(IDC_CHK_ALLRT)->ShowWindow(SW_HIDE);	
				GetDlgItem(IDC_ST_LOTSIZE2)->ShowWindow(SW_SHOW);  
				GetDlgItem(IDC_EDIT_LOTSIZE)->ShowWindow(SW_SHOW);

		        break;

		default: 
			    AfxMessageBox("Error : Select Test Mode");
				return -1;
			    break;
	}

	
	return 0;
}
