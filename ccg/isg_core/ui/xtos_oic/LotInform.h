#pragma once
// CLotInform dialog
#include <afxsock.h>
#include "SimaxTK.h"
#include "OPList.h"
#include "HDList.h"
#include "EqControl.h"
#include "LotConfirm.h"

#define SUMMARY_INI			 "\\summary.ini"
#define  SPACE   " "
#define  MARK    "\""
#define  COMMA   ","
#define  COLON   ":"
#define DEBUG_STARTLOT	1

class CLotInform : public CDialog
{
	DECLARE_DYNAMIC(CLotInform)

public:
	int mode_selected;
	int allrt_selected;
	
    char tkin[26];
	char opid[20];
	char lotdisplay[30];
	char tkincancel[30];
	char eqpid[30];
	char code[16];
	char enable[27];
	char disable[28];
	char maint[26];
	char eqipdisplay[25];

	char LotBuf[100];
    char OperatorBuf[20];
	char HandlerBuf[10];
    char EquipBuf[10];
	char LotSizeBuf[10];
	char JigBuf[10];
	

	char mode_eqp[15];
	char mode[20];  // test mode display production, engineer, ...
	char tmode[5];  // test mode WP,WR,WE,WQ,WM,ER *
	char systemname[10];  // system *
	char msystemname[20]; // system+head
	char head[2];   // A,B,C,D *
	char jig[10];	// *
	char device[25]; // device name *
	char partno[25]; // part num *
	char totalcnt[5]; // *
	int  failcnt; // *
	char bin1cnt[5]; 
	char starttime[15]; // *
	char endtime[15];  // * 
	char bincount[10000];
	char eqpstatuschange[35];
	char totaltime[10];
	char comment[10];
	char enable_code[4];
	char holdtime[10];
	char program[25]; //
	char cur_tgroup[10]; // AD%, CA%..

	CString stepid;
	
	int  disabled;
	int  SimaxModule;


	int Index;	char cmd[1024];

 	UserInfo pUser;
	SocketStatus pStatus;	
	SOCKADDR_IN addr;
	SOCKET hSocket;

    CLotConfirm InfoDlg;
	CEqControl  EqControlDlg;
	CSimaxTK    MySimaxTK;	
	COPList     OPListDlg;
    CHDList     HDListDlg;

    TSInfo      SInfo;
	TSumInfo    SumInfo;

	CLotInform(CWnd* pParent = NULL);   // standard constructor
	virtual ~CLotInform();
// Dialog Data
	enum { IDD = IDD_LOTINFORM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnBnClickedOk();	
	afx_msg void OnEnChangeEditHandler();
	CString m_handler;
	CString m_equip;
	CString m_operator;
	CString m_lotid;
	CString m_lotsize;
	CString m_board;	
    CString m_cur_lot;
	CString idtester,idjig,idstep,idsocket,iddpkgqty;
		
	afx_msg void OnBnClickedBtnHandler();
	afx_msg void OnEnChangeEditHd();
	BOOL OnInitDialog();
	afx_msg void OnBnClickedBtnOperator();
	afx_msg void OnBnClickedBtnHd();
	afx_msg void OnBnClickedRadioP();
	afx_msg void OnBnClickedRadioE();
	afx_msg void OnBnClickedRadioQ();
	afx_msg void OnBnClickedRadioR();
	afx_msg void OnBnClickedRadioM();
	afx_msg void OnBnClickedRadioX();
	afx_msg void OnBnClickedRadioEr();
	afx_msg void OnCheckAllrt();
	
	void FileIdWrite(void);
	bool DeleteGabageFile(void);
	int  InitStatus(void);
	int  ReadDataSetup1(void);
	int  SummaryVarSet(void);

	
	int DataCheck(void);
	int LotTrackIn(char * cmd);
	int EquipDisable(int cmdmode, char * cmd);
	int WriteSummaryData(int wmode);
	
	afx_msg void OnBnClickedBtnLotdisplay();
	afx_msg void OnBnClickedCancel();
	int SetTestMode(int mode_num);
	
	BOOL m_allrt;
};
