#pragma once

#include "afxwin.h"
#include "stdlib.h"
#include "StdAfx.h"
#include "UserDefine.h"

#include <afxsock.h>
#define SUMMARY_INI			 "\\summary.ini"
#define  SPACE   " "
#define  MARK    "\""
#define  COMMA   ","
#define  COLON   ":"
#define  SOCK_DEBUG 0

class CSimaxTK
{
public:
	//disabled,lotsize,partnoo,stepid,jig,
	
	
	int     Recv_disabled;
	char    Recv_lotsize[10];
	char    Recv_partno[30]; 
	char    Recv_dpkgqty[10];
    char    Recv_stepid[10];
	char    Recv_lot[15];

	char    Recv_mode[10];
	char    Recv_code[10];	
	char    Recv_equipmentstate[10]; 

	char    Recv_ims_msg[100];
	char    Recv_ims_err_no[10];

	int     Recv_ok;


	int Index;	char cmd[1024];

 	UserInfo pUser;
	SocketStatus pStatus;	
	SOCKADDR_IN addr;
	SOCKET hSocket;  

public:
	CSimaxTK(void);
	~CSimaxTK(void);


    bool ConnectToServer(void);
	void MakeSocketEnvironment(void);
	void MakeSocketInformation(int SimaxModule);
	bool SendDataToServer(char * pstr, int len);
	int ReceiveDataFromServer(int cmdmode, int nLen);


	char * GetstValue(char * msg, char * title, char * stValue, int nSize);
	bool BoardCheckBasic(char* systemname, char* jig);
	
	bool PgmCheckBasic(char * partid, char * tgroup, char * stepid, char* c_para, char * pgmname);
};
