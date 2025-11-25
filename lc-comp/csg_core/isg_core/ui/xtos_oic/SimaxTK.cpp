#include "stdafx.h"
#include "oic.h"
#include "SimaxTK.h"

CSimaxTK::CSimaxTK(void)
{
}

CSimaxTK::~CSimaxTK(void)
{
}

bool CSimaxTK::ConnectToServer()
{   
	int err;
	char MyMessage[50];

   if((hSocket = socket(AF_INET,SOCK_STREAM,0)) == INVALID_SOCKET)
	{
		hSocket = INVALID_SOCKET;
		err = WSAGetLastError();

		sprintf(MyMessage,"Socket Error :%d",err);
		AfxMessageBox(MyMessage);

		return FALSE;
	}

	if(connect(hSocket,(LPSOCKADDR)&addr,sizeof(addr)) != SOCKET_ERROR)
	{
		pStatus.SocketInit = TRUE;
		return TRUE;
	}
	else
	{
		err = WSAGetLastError();
		sprintf(MyMessage,"SOCKET CONNECT ERROR : %d %d ",err,WSANOTINITIALISED);
		AfxMessageBox(MyMessage);
	}
	return FALSE;
}

void CSimaxTK::MakeSocketEnvironment(void)
{
	WORD wVersionRequested;
	WSADATA wsaData;
	int err = 0;

	wVersionRequested = MAKEWORD( 2, 0 );
 	err = WSAStartup( wVersionRequested, &wsaData );

	if ( err != 0 )    /* Error 발생 */
		pStatus.SocketInit = FALSE;
	else
		pStatus.SocketInit = TRUE;

	return;
}

void CSimaxTK::MakeSocketInformation(int SimaxModule)
{
	char* HostIp = NULL;
	DWORD dWord = 0;

	char Dir[MAX_PATH+20];
	char szBuf[10];
	

//	char device[15];
//	char program[15];

	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;

	::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
	::ZeroMemory((WIN32_FIND_DATA*)&FileData,sizeof(FileData));


	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,SERVER_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find SERVER INITIALIZATION FILE. ... \nPlease call TEST Engineer.");
		exit(-1);
    }
	::FindClose(FileHandle); // close File Find Handle

	addr.sin_family = AF_INET;

	dWord = ::GetPrivateProfileString("SIMAXINFO","SIMAXPORT","SIMAXPORT",szBuf,sizeof(szBuf),Dir);
	
	if(SimaxModule == 1) dWord = ::GetPrivateProfileString("SIMAXINFO","SIMAXPORT","SIMAXPORT",szBuf,sizeof(szBuf),Dir);
	else if(SimaxModule == 2) dWord = ::GetPrivateProfileString("SIMAXINFO","ST_SIMAXPORT","ST_SIMAXPORT",szBuf,sizeof(szBuf),Dir);

	if(dWord != 0)
	{
		pUser.PortNo = (USHORT)atoi(szBuf);
		addr.sin_port = htons(pUser.PortNo);
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		if(SimaxModule == 1) AfxMessageBox("I DON'T KNOW SiMAX Service PORT");
		if(SimaxModule == 2) AfxMessageBox("I DON'T KNOW STACK SiMAX Service PORT");
		exit(-1);
	}

	if(SimaxModule == 1) dWord = ::GetPrivateProfileString("SIMAXINFO","SIMAXSERVER","SIMAXSERVER",pUser.ServerName,sizeof(pUser.ServerName),Dir) ;
    else if(SimaxModule == 2) dWord = ::GetPrivateProfileString("SIMAXINFO","ST_SIMAXSERVER","ST_SIMAXSERVER",pUser.ServerName,sizeof(pUser.ServerName),Dir) ;

	if(dWord != 0)
	{
		// We Get the suitable Host Name,so convert it to the suitable IP address format
		//HostIp = GetHostIPUsingHostName(pUser.ServerName);
		//addr.sin_addr.s_addr = inet_addr(HostIp);

		addr.sin_addr.s_addr = inet_addr(pUser.ServerName);
		delete HostIp;
		HostIp = NULL;
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		if(SimaxModule == 1) AfxMessageBox("I don't know SIMAX server ip");
		if(SimaxModule == 2) AfxMessageBox("I don't know STACK SIMAX server ip");

		exit(-1);
	}
	
}

bool CSimaxTK::SendDataToServer(char * pStr, int nLen)
{
	int Received = 0;
	int nTotal = 0;
	int err = 0;

	pStatus.Idle = 1; // send process
					  // so any process can't use socket handle
	//	Received = send(hSocket,pStr,nLen,0);

	if((Received= send(hSocket,pStr,nLen,0))  < 0 ) // Socket Send Error has happened
	{
		err = WSAGetLastError();
		return FALSE;
	}
	else
	{
		if(Received >= nLen) // OK,We Sended String
		{
			//AfxMessageBox("Send OK");

			if(SOCK_DEBUG) AfxMessageBox(pStr);
			return TRUE;
		}
		else  {
			// We don't send every string we want,so re-send the remaining string to server
			return FALSE;
		}
	}
   
	
	return TRUE;
}


//cmdmode 1: TKIN, 2:LOTDISPLAY, 3: EQSTATUSCHANGE, 4:EQDISPLAY
int CSimaxTK::ReceiveDataFromServer(int cmdmode, int nLen) 
{
	int nTotal = 0;
	int Received = 0;
	int err = 0;
	int i=0;
	char *pStr = new char [RECEIVELEN];
	char *result;
	char stValue[150];
	char yesno[20];

	::ZeroMemory(pStr,RECEIVELEN);

	if((Received = recv(hSocket,pStr,RECEIVELEN,0)) > 0)
	{
		nTotal += Received;
	}
	
	if(Received == SOCKET_ERROR) // socket error has happend
	{
		err = GetLastError();
		return -1;
	}
	closesocket(hSocket);

	// PROCESSING LOT INFORMATION 
    // for debug

	//AfxMessageBox(cmdmode);
	if(SOCK_DEBUG) AfxMessageBox(pStr);  // return string from Simax
	
	
    
	strcpy(yesno,(char *)GetstValue(pStr,"IMS_OK=",stValue,sizeof(stValue)));

    if(!strcmp(yesno,"YES"))
	{   
		
		Recv_ok = 1;    //1:YES, 2:NO
		result=(char *)GetstValue(pStr,"IMS_MSG=\"",stValue,sizeof(stValue));
        strcpy(Recv_ims_msg,result);

		
		if(cmdmode==1)        // 1:TRACKIN
		{    
			if(!strncmp(Recv_ims_msg,"TR",2))
			{
   				/* LOT SIZE */
   				result=(char *)GetstValue(pStr,"LOTSIZE=",stValue,sizeof(stValue));
    			strcpy(Recv_lotsize,result);

    			/* part id */                    
				result=(char *)GetstValue(pStr,"PART=",stValue,sizeof(stValue));
				strcpy(Recv_partno,result);
				
				/* step id */                    
				result=(char *)GetstValue(pStr,"STEPSEQ=",stValue,sizeof(stValue));
				strcpy(Recv_stepid,result);

			    /* dpkgqty */                    
				result=(char *)GetstValue(pStr,"DPKGQTY=",stValue,sizeof(stValue));
				strcpy(Recv_dpkgqty,result);
				if(!strcmp(Recv_dpkgqty,"-")) strcpy(Recv_dpkgqty,"0");

				/* lot */                    
				result=(char *)GetstValue(pStr,"LOTID=",stValue,sizeof(stValue));
				strcpy(Recv_lot,result);
			}
			else
			{
                /* LOT SIZE */
				result=(char *)GetstValue(pStr,"QTY=",stValue,sizeof(stValue));
    			strcpy(Recv_lotsize,result);
		    	
				/* part id */
				result=(char *)GetstValue(pStr,"PARTID=",stValue,sizeof(stValue));
    			strcpy(Recv_partno,result);
				
				/* step id 04-SEP-03 */                    
				result=(char *)GetstValue(pStr,"STEPSEQ=",stValue,sizeof(stValue));
				strcpy(Recv_stepid,result);

				/* dpkgqty */                    
				result=(char *)GetstValue(pStr,"DPKGQTY=",stValue,sizeof(stValue));
				strcpy(Recv_dpkgqty,result);
				if(!strcmp(Recv_dpkgqty,"-")) strcpy(Recv_dpkgqty,"0");

				/* lot */                    
				result=(char *)GetstValue(pStr,"LOTID=",stValue,sizeof(stValue));
				strcpy(Recv_lot,result);
			}
   		}
		else if(cmdmode==2)    // LOTDISPLAY
		{
    			/* LOT SIZE */
				result=(char *)GetstValue(pStr,"QTY=",stValue,sizeof(stValue));
    			strcpy(Recv_lotsize,result);
		    	
				/* part id */
				result=(char *)GetstValue(pStr,"PARTID=",stValue,sizeof(stValue));
    			strcpy(Recv_partno,result);
				
				/* step id 04-SEP-03 */                    
				result=(char *)GetstValue(pStr,"STEPSEQ=",stValue,sizeof(stValue));
				strcpy(Recv_stepid,result);

				/* dpkgqty */                    
				result=(char *)GetstValue(pStr,"DPKGQTY=",stValue,sizeof(stValue));
				strcpy(Recv_dpkgqty,result);

				/* lot */                    
				result=(char *)GetstValue(pStr,"LOTID=",stValue,sizeof(stValue));
				strcpy(Recv_lot,result);
  		}	
		else if(cmdmode==3)    // EQSTATUSCHANGE
		{
    			/* EQ CODE */
				result=(char *)GetstValue(pStr,"CODE=",stValue,sizeof(stValue));
    			strcpy(Recv_code,result);
		    	
				/* EQ MODE */
				result=(char *)GetstValue(pStr,"MODE=",stValue,sizeof(stValue));
    			strcpy(Recv_mode,result);
				
				/* EQ EQUIPMENTSTATE */                    
				result=(char *)GetstValue(pStr,"EQUIPMENTSTATE=",stValue,sizeof(stValue));
				strcpy(Recv_equipmentstate,result);				
  		}	
		else if(cmdmode==4)    // EQPDISPLAY
		{
    			/* EQ CODE */
				result=(char *)GetstValue(pStr,"CODE=",stValue,sizeof(stValue));
    			strcpy(Recv_code,result);
		    	
				/* EQ MODE */
				result=(char *)GetstValue(pStr,"MODE=",stValue,sizeof(stValue));
    			strcpy(Recv_mode,result);
				
				/* EQ EQUIPMENTSTATE */                    
				result=(char *)GetstValue(pStr,"EQPSTATUS=",stValue,sizeof(stValue));
				strcpy(Recv_equipmentstate,result);		
  		}	
		

        if(cmdmode == 1 )
		{
		    result=(char *)GetstValue(pStr,"EQUIPMENTSTATE=",stValue,sizeof(stValue));
			strcpy(Recv_equipmentstate,result);

			if(!strcmp(result,"DISABLE") || !strcmp(result,"MAINT"))
			{
				Recv_disabled=1;	
   			}
			else
			{
				Recv_disabled=0;
			}
		}
		else if(cmdmode == 3 || cmdmode == 4)
		{
            result=(char *)GetstValue(pStr,"EQPSTATUS=",stValue,sizeof(stValue));
			strcpy(Recv_equipmentstate,result);

			if(!strcmp(result,"DISABLE") || !strcmp(result,"MAINT"))
			{
				Recv_disabled=1;	
   			}
			else
			{
				Recv_disabled=0;
			}
		}


		delete pStr;
	    return 0;
	}
	else if(!strcmp(yesno,"NO")){	

		Recv_ok = 2;    //1:YES, 2:NO
		result=(char *)GetstValue(pStr,"IMS_MSG=\"",stValue,sizeof(stValue));
        strcpy(Recv_ims_msg,result);

		result=(char *)GetstValue(pStr,"IMS_ERR_NO=",stValue,sizeof(stValue));
        strcpy(Recv_ims_err_no,result);

		

		if(cmdmode == 1 )
		{
		    result=(char *)GetstValue(pStr,"EQUIPMENTSTATE=",stValue,sizeof(stValue));
			strcpy(Recv_equipmentstate,result);

			if(!strcmp(result,"DISABLE") || !strcmp(result,"MAINT"))
			{
				Recv_disabled=1;	
   			}
			else
			{
				Recv_disabled=0;
			}
		}
		else if(cmdmode == 3 || cmdmode ==4)
		{
            result=(char *)GetstValue(pStr,"EQPSTATUS=",stValue,sizeof(stValue));
			strcpy(Recv_equipmentstate,result);

			if(!strcmp(result,"DISABLE") || !strcmp(result,"MAINT"))
			{
				Recv_disabled=1;	
   			}
			else
			{
				Recv_disabled=0;	
			}
		}
		

     	delete pStr;
	    return -1;
    }    

	return 0;
}

char * CSimaxTK::GetstValue(char *msg, char *title, char *stValue, int nSize)
{
	char    *ptr, *sp_ptr;
	char    *tmp_ptr;
	int     len = 0;

	memset(stValue,NULL,nSize);

	ptr = strstr(msg, title);
	if(ptr == NULL) return  stValue;

    ptr = ptr+strlen(title);
	if( *ptr == '(' )  ++ptr;

    len = (int)strlen(title); 
    if(title[len-1] == '"')
		sp_ptr = strstr(ptr,MARK);
    else
    {
		sp_ptr = strstr(ptr,SPACE);

                if(sp_ptr != NULL)
		   for(tmp_ptr=ptr; tmp_ptr<sp_ptr; tmp_ptr ++)
                       if( isspace(*tmp_ptr) )
			    sp_ptr = tmp_ptr;
    }

	if(sp_ptr == NULL)
  		sp_ptr = msg + strlen(msg);

	len = (int)(sp_ptr - ptr);

	if( len >= nSize )
		len = --nSize;
	if( *(ptr+len-1) == ')' ) --len;		

    if(len < 1) return stValue;

/* if value = '-' then retrun NULL  1998/06/03  */ 

    if( 1 == len && '-' == *ptr  && strncmp(title,"CUSTOMER=",9) ){
      strcpy(stValue,"-");
    }
	memcpy(stValue,ptr,len);
/*
	printf("[%s] [%s] len=%d\n",title,stValue,len);
*/
	return stValue;
}

bool CSimaxTK::BoardCheckBasic(char* systemname, char* jig)
{
	//MakeSocketEnviornment();
    WORD wVersionRequested;
	WSADATA wsaData;
	int err = 0;

	wVersionRequested = MAKEWORD( 2, 0 );
 	err = WSAStartup( wVersionRequested, &wsaData );

	if ( err != 0 )    /* Error 발생 */
		pStatus.SocketInit = FALSE;
	else
		pStatus.SocketInit = TRUE;

	//MakeSocketInformation();
	char* HostIp = NULL;
	DWORD dWord = 0;
	char Dir[MAX_PATH+20];
	char szBuf[10];
	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;

	::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
	::ZeroMemory((WIN32_FIND_DATA*)&FileData,sizeof(FileData));

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,SERVER_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find BASIC SERVER INITIALIZATION FILE. ... \nPlease call TEST Engineer.");
		return FALSE;
    }

    // Close File Find Handle
	::FindClose(FileHandle); 
	addr.sin_family = AF_INET;
	dWord = ::GetPrivateProfileString("BASICINFO","BASICPORT","BASICPORT",szBuf,sizeof(szBuf),Dir);

	if(dWord != 0)
	{
		pUser.PortNo = (USHORT)atoi(szBuf);
		addr.sin_port = htons(pUser.PortNo);
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		AfxMessageBox("I DON'T KNOW BASIC Service PORT");
		return FALSE;
	}

	dWord = ::GetPrivateProfileString("BASICINFO","BASICSERVER","BASICSERVER",pUser.ServerName,sizeof(pUser.ServerName),Dir) ;

    if(dWord != 0)
	{
		addr.sin_addr.s_addr = inet_addr(pUser.ServerName);
		delete HostIp;
		HostIp = NULL;
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		AfxMessageBox("i don't know BASIC server ip");
		return FALSE;
	}

	// ConnectToServer()
	if(!ConnectToServer())
	{
    	AfxMessageBox("BASIC Server Connection Failed ..");
		return FALSE;
	}

	// SendDataToServer
   	::ZeroMemory(cmd,sizeof(cmd));
	sprintf(cmd,"%s",jig);
	strcat(cmd," BOARD ");
	strcat(cmd,systemname);
	SendDataToServer(cmd,SENDLEN);

	//ReceiveDataFromServer
    int nTotal = 0;
	int Received = 0;
	int i=0;
	char *pStr = new char [RECEIVELEN];

	::ZeroMemory(pStr,RECEIVELEN);
	if((Received = recv(hSocket,pStr,RECEIVELEN,0)) > 0)
	{
		nTotal += Received;
	}

	if(Received == SOCKET_ERROR) // socket error has happend
	{
		err = GetLastError();
		return FALSE;
	}
	closesocket(hSocket);
	
    // return string from BASICSERVER
	// Normal Case : pStr : BOARD T6501A
	// AbNormal Case : pStr : NODATA
	if(SOCK_DEBUG) AfxMessageBox(pStr);
	

	char keyval[20],keyitem[20];
	char MyMessage[100];

	sscanf(pStr,"%s%s",keyitem,keyval);

	if(!strcmp(keyitem,"NODATA"))
	{
		sprintf(MyMessage,"Board ID Error");
		AfxMessageBox(MyMessage);
	    return FALSE;
	}
	else
	{	
		if(strncmp(systemname,keyval,6) != 0)
		{
			sprintf(MyMessage,"Board ID Error : Board ID[%s] => TESTER[%s]",jig,keyval);
		    AfxMessageBox(MyMessage);
			return FALSE;
	    }
		else
			return TRUE;
	}
}




bool CSimaxTK::PgmCheckBasic(char * partid, char * tgroup, char * stepid, char * c_para, char * pgmname)
{
		//MakeSocketEnviornment();
    WORD wVersionRequested;
	WSADATA wsaData;
	int err = 0;

	wVersionRequested = MAKEWORD( 2, 0 );
 	err = WSAStartup( wVersionRequested, &wsaData );

	if ( err != 0 )    /* Error 발생 */
		pStatus.SocketInit = FALSE;
	else
		pStatus.SocketInit = TRUE;

	//MakeSocketInformation();
	char* HostIp = NULL;
	DWORD dWord = 0;
	char Dir[MAX_PATH+20];
	char szBuf[10];
	HANDLE FileHandle = NULL;
	WIN32_FIND_DATA FileData;

	::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
	::ZeroMemory((WIN32_FIND_DATA*)&FileData,sizeof(FileData));

	strcpy(Dir,"");
	strcpy(Dir,BASIC_DIR);
	strcat(Dir,SERVER_INI);
	if((FileHandle = ::FindFirstFile(Dir,&FileData)) == INVALID_HANDLE_VALUE)
	{
		AfxMessageBox("Can't Find BASIC SERVER INITIALIZATION FILE. ... \nPlease call TEST Engineer.");
		return FALSE;
    }

    // Close File Find Handle
	::FindClose(FileHandle); 
	addr.sin_family = AF_INET;
	dWord = ::GetPrivateProfileString("BASICINFO","BASICPORT","BASICPORT",szBuf,sizeof(szBuf),Dir);

	if(dWord != 0)
	{
		pUser.PortNo = (USHORT)atoi(szBuf);
		addr.sin_port = htons(pUser.PortNo);
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		AfxMessageBox("I DON'T KNOW BASIC Service PORT");
		return FALSE;
	}

	dWord = ::GetPrivateProfileString("BASICINFO","BASICSERVER","BASICSERVER",pUser.ServerName,sizeof(pUser.ServerName),Dir) ;

    if(dWord != 0)
	{
		addr.sin_addr.s_addr = inet_addr(pUser.ServerName);
		delete HostIp;
		HostIp = NULL;
	}
	else
	{
		::ZeroMemory((UserInfo*)&pUser,sizeof(pUser));
		hSocket = INVALID_SOCKET;
		AfxMessageBox("i don't know BASIC server ip");
		return FALSE;
	}

	// ConnectToServer()
	if(!ConnectToServer())
	{
    	AfxMessageBox("BASIC Server Connection Failed ..");
		return FALSE;
	}

	// SendDataToServer
	// SendString : Partid PGMCONF tgroup stepid para pgmname
	// RetString  : PGMOK / DENY

   	::ZeroMemory(cmd,sizeof(cmd));
	sprintf(cmd,"%s",partid);
	strcat(cmd," PGMCONF ");
	strcat(cmd, tgroup);
	strcat(cmd, " ");
	strcat(cmd, stepid);
	strcat(cmd, " ");
	strcat(cmd, c_para);
	strcat(cmd, " ");
	strcat(cmd, pgmname);

	SendDataToServer(cmd,SENDLEN);

	//ReceiveDataFromServer
    int nTotal = 0;
	int Received = 0;
	int i=0;
	char *pStr = new char [RECEIVELEN];

	::ZeroMemory(pStr,RECEIVELEN);
	if((Received = recv(hSocket,pStr,RECEIVELEN,0)) > 0)
	{
		nTotal += Received;
	}

	if(Received == SOCKET_ERROR) // socket error has happend
	{
		err = GetLastError();
		return FALSE;
	}
	closesocket(hSocket);
	
    // return string from BASICSERVER
	// Normal Case : pStr : BOARD T6501A
	// AbNormal Case : pStr : NODATA
	if(SOCK_DEBUG) AfxMessageBox(pStr);
	

	char keyval[20];
	char MyMessage[300];

	sscanf(pStr,"%s",keyval);

	if(!strcmp(keyval,"DENY"))
	{
		sprintf(MyMessage,"PROGRAM Error : Test Program is different..\n \
			               Check Device Information \n \
						   PROGRAM[%s]\n  \
						   FULL-PARTID[%s]\n  \
						   TGROUP[%s]\n   \
						   LOCATION[%s]\n  \
						   PARA[%s]\n",pgmname,partid,tgroup,stepid,c_para);

		AfxMessageBox(MyMessage);
	    return FALSE;
	}
	else if(!strcmp(keyval,"PGMOK"))
	{	
		return TRUE;
	}
	else
	{ 
		return FALSE;
	}
}

