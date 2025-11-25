#pragma once

#define SERVER_INI           "servinfo.ini"
#define INFORM_INI			 "information1.ini"
#define MONIT_INI			 "monitdata1.ini"
#define DATASETUP_INI		 "datasetup1.ini"
#define DATAID_INI   		 "dataidA.ini"
#define TESTERTABLE_INI   	 "testertable.ini"
#define PGMLOAD_INI   	     "pgmload.ini"

#define BASIC_DIR			 "c:\\BASIC\\"
#define TEST_HEAD_STR		 "A"
#define TEST_HEAD_NUM		 "1"
#define MAX_BIN              130

#define RECEIVELEN			 2000
#define SENDLEN				 1000
#define ADDRESS_SIZE         4
#define HOSTNAME_LEN         100
#define MAX_BUFFER           256
#define USERNAMELEN			 100
#define MAX_MESSAGE_LEN		 2000


typedef struct __SocketStatusTag2
{
	BOOL SocketInit;     // WSAStartup() is Failed or Not
	int Idle;            // Socket is Idle or Not
	                     // 0: idle,1: send,2: receive

	BOOL FileCopy;       // Remain Data of sending to server
	                     // if this variable is true,suspend sending data to server process
	                     // process send data to server,
	                     // and right after it,send remaining data to server
}SocketStatus,*LPSocketStatus2;

typedef struct __UserInfoTag2
{
	char UserName[USERNAMELEN];   // current user name for running this lot
	char PassWord[USERNAMELEN];   // current pass word
	char ServerIp[USERNAMELEN+1]; // Server IP Address
	char ServerName[USERNAMELEN]; // Server Name
	USHORT PortNo;  // Server Port Number
}UserInfo;



typedef struct SummaryInformation
{
    CString Mode;
	CString Equip;
	CString Para;
	CString Handler;
	CString Device;
	CString SaleCode;

	CString PgmName;
	CString LotName;
	CString LotSize;
	CString Operator;
	CString PgmLoadMode;
    CString Path;
    CString LineId;
	CString FullPartId;
	CString StepId;
	CString FabSite;
	CString AssySite;
	CString ProdId;
	CString RunId;
	CString DPkgQty;
	CString JigId;
	CString StartTime;

} TSumInfo;


typedef struct  SimaxLotInformation
{
	CString PartId;
	CString Lot;
	CString LotSize;
	CString StepId;
	CString DPkgQty;
} TSInfo;
