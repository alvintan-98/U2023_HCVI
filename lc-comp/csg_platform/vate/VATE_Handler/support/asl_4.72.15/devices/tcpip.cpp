// file: nt_tcp_c.cpp  C based tcp-ip protocol routines

#pragma hdrstop

#undef FD_SETSIZE
#define FD_SETSIZE      2	// For Windows Sockets


//
#define __TCP_IP__
//#include <afxwin.h>         // MFC core and standard components
#include "stdafx.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <io.h>
#include <conio.h>
#include <time.h>
#include <tcpip.h>

#define HANDLER_MGR_EXE
#define TCP_IP_FILE_PTS		500

#define NULL_KEY			0xE0
#define UP_ARROW_KEY		0x48
#define DOWN_ARROW_KEY		0x50

#define TCPIP_LOG_FILENAME "\\asl_nt\\system\\config\\TCPIPLOG.log"

bool done_establish = false;


// ***********************************************************************************

Tcp_ip::Tcp_ip()
{

	err_mess = true;
	err_mess_type = 0;
	CLT_s = -1;
	connected = false;
	poll_error = false;
	listening = false;
	
	log = NULL;
	fil_ptr = NULL;
	strcpy(log_file_name,TCPIP_LOG_FILENAME);
}

// ***********************************************************************************

Tcp_ip::~Tcp_ip()
{

	if(connected)
		Close();
	connected = false;
	if(log)
		fclose(log);
}

// ***********************************************************************************

void Tcp_ip::setup(void)
{
	teardown();

	if((log = fopen(log_file_name,"w+b")) == NULL)
	{

		DisplayError("Error Opening TCP/IP Log File.");
	}

	for(short i=0;i<30;i++)
		printf("\r\n");

	memset(CLT_buf,0,sizeof(CLT_buf));
	
	file_line = disp_line = 0;

	if (!fil_ptr)
	{
		if((fil_ptr = new unsigned long[TCP_IP_FILE_PTS]) == NULL)
			DisplayError("Can't get memory for fil_ptr");
	}

	memset(fil_ptr,0,(sizeof(unsigned long) * TCP_IP_FILE_PTS));

}

// ***********************************************************************************

void Tcp_ip::teardown(void)
{
	if(log)
		fclose(log);
	log = NULL;

	if(fil_ptr)
		delete [] fil_ptr;
	fil_ptr = NULL;
}

// ***********************************************************************************

void Tcp_ip::log_entry(char *str,char *preamble)
{
	char hold[500];
//	time_t secs;
//	struct tm *now;

	if (!log)
		return;

	// write out timestamp preamble+str to TCPIP_LOG_FILENAME file
//	time(&secs);
//	now = localtime(&secs);
//	strftime(hold,9,"%H:%M:%S",now);
	SYSTEMTIME systm;
	GetSystemTime(&systm);
	sprintf(hold,"%d:%d:%d.%d",systm.wHour,systm.wMinute,systm.wSecond,systm.wMilliseconds);
	strcat(hold," ");

	if(preamble)
		strcat(hold,preamble);

	strcat(hold,str);

	if(file_line >= TCP_IP_FILE_PTS)
		file_line = TCP_IP_FILE_PTS-1;
	
	if(file_line < TCP_IP_FILE_PTS)
	{
		fil_ptr[file_line++] = ftell(log);
	}
	else
	{
		memmove(fil_ptr,(fil_ptr + 1),(sizeof(unsigned long) * TCP_IP_FILE_PTS));
		fil_ptr[file_line] = ftell(log);
	}

	if(file_line > 25)
	{
		disp_line = file_line - 25;
	}
	else
	{
		disp_line = 0;
	}

	fprintf(log,"%s\r\n",hold);
	fflush(log);

}

// ***********************************************************************************

short Tcp_ip::CreateSocketClient(char *thehost)
{
    short s;
    char hostname[50],mess[60];
    unsigned short addr=0;
	
    strcpy(hostname, thehost);
    

    if ((CLT_hp = gethostbyname(hostname)) == NULL)
    {
        sprintf(mess, "ERROR:client: Unknown host: %s", hostname);
		log_entry(mess);
		if(err_mess)
			DisplayError(mess);
        return(-1);
    }
     
    /* Create a socket in the INET domain */
    if ((s = (short) socket(AF_INET, SOCK_STREAM, PF_UNSPEC)) < 0)
    {
		char *mess = "ERROR:client:socket";
		log_entry(mess);
   		if(err_mess)
			DisplayError(mess);
        return(-1);
    }    


    return(s); 
}

// ***********************************************************************************

bool Tcp_ip::ConnectSocketClient(void)
{
    short len;

    /* Create the address of the server */
    memset(&CLT_socket, 0, sizeof(struct sockaddr_in));
    
    CLT_socket.sin_family = AF_INET;
    CLT_socket.sin_port = htons(CLT_PORTNUMBER);

    memcpy(&CLT_socket.sin_addr, CLT_hp->h_addr_list[0], CLT_hp->h_length);
 
    len = sizeof(struct sockaddr_in);
    
    /* Connect to the server */

    if (connect(CLT_s, (struct sockaddr *) &CLT_socket, len) < 0)
    {
		char mess[80];
		strcpy(mess,"ERROR:client:connect");

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }
    return(true);
}

// ***********************************************************************************

bool Tcp_ip::CloseSocketClient()
{

    if (closesocket(CLT_s) != 0)
    {
		char *mess = "ERROR:CloseSocketClient:close";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }

    return(true);
}

// ***********************************************************************************

bool Tcp_ip::CloseConnectionClient(void)
{
	char sctrlc[10];

    short n;

    strcpy(CLT_buf, "ETX\3");
    n = strlen(CLT_buf);

	int sc;
    if ((sc=send(CLT_s, CLT_buf, n, 0)) < 0)
    {
		char mess[80];
		sprintf(mess,"ERROR:CloseConnectionClient:send sc:%d WSAGetLastError():%d",
			sc,WSAGetLastError());

		// there's a close error so send ctrl-c
		sctrlc[0] = CTRL_C;
		sctrlc[1] = NULL;
		strcpy(CLT_buf, sctrlc);
		n = strlen(CLT_buf);
		send(CLT_s, CLT_buf, n, 0);
		Sleep(50);

		log_entry(mess);
//		if(err_mess)
//			DisplayError(mess);
        closesocket(CLT_s);
        return(false);
    }

    while ((n = recv(CLT_s, CLT_buf, sizeof(CLT_buf), 0)) > 0)
    {
        /* write(1, CLT_buf, n); */ 

        if((CLT_buf[n - 1] == '\n') || (CLT_buf[n - 1] == '\r'))
        {
            break;
        }
		Sleep(0);
    }

    if (strncmp(CLT_buf, "ETX", 3) == 0)
    {
		char *mess = "client: Server acknowledges close connection";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(true);
    }
    else
    {
		char *mess = "ERROR:CloseConnectionClient:no server response";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }

}

// ***********************************************************************************

bool Tcp_ip::SendDataClient(char *endchar)
{
    short n;
	int sc;

    /* Copy the data from test file to the socket */
    
	log_entry(CLT_buf,"Sending - ");
	
    strcat(CLT_buf, endchar);      
    
    n = strlen(CLT_buf);

	// call winsock routine to send out data
    if ((sc=send(CLT_s, CLT_buf, n, 0)) < 0)
    {
		char mess[80];
		sprintf(mess,"ERROR:Client:send sc:%d WSAGetLastError():%d",
			sc,WSAGetLastError());

		log_entry(mess);
		if(err_mess)
			DisplayError(mess);
        closesocket(CLT_s);
        return(false);
    }


    return(true);
}

// ***********************************************************************************

short Tcp_ip::ReceiveDataClient(void)
{
    short n = 0;

	log_entry("Getting Data.");


    while ((n = recv(CLT_s, CLT_buf, sizeof(CLT_buf), 0)) > 0)
    {
        /* write(1, CLT_buf, n); */

        if((CLT_buf[n - 1] == '\n') || (CLT_buf[n - 1] == '\r'))
        {
            CLT_buf[n - 1] = '\0';
        }
        CLT_buf[n] = 0; 
        break; 
    }
    
	log_entry(CLT_buf,"Got :-");
    
    return(n);
}

// ***********************************************************************************

/* Opens a socket-based channel for ethernet communications
   between host and remote Unix client */
   
BOOL Tcp_ip::Open(char *thehost)
{    
    char MyBuff[150];
    WSADATA wsaData;
	int nYesNo;
	int count;
	BOOL connect_socket;

	if(connected)
		return(true);

    /* Initiate sockets dll */
    if (WSAStartup(MAKEWORD(2,1),&wsaData) != 0)
    {
		char mess[40];			
        sprintf(mess,"WSAStartup failed: %d\n",GetLastError());
		
		log_entry(mess);
		if(err_mess)
			DisplayError(mess);
		return(false);
    }
    
    DWORD BufferSize = 0;       // size of InstalledProtocols buffer 
    if ((CLT_s = CreateSocketClient(thehost)) < 0)
    {
		char *mess = "ERROR:Open:CreateSocketClient";

		log_entry(mess);
		if(err_mess)
			DisplayError(mess);
        return(false);
    }

	// only try to connect 3 times, each time asking user if they want to keep trying
	count=0;
	connect_socket = false;
	while ((count < 3) && !connect_socket)
	{
		// if this app is listening then do a listensocketclient
		// else do connectsocketclient
		if (listening)
		{
			if (!(connect_socket=ListenSocketClient()))
			{
				char *mess = "ERROR:Open:ListenSocketClient";

				log_entry(mess);
				if(err_mess)
				{
					nYesNo = ::MessageBox(NULL, "Trouble accepting connections with Socket Server. Try Again?", "TCP/IP", MB_YESNO|MB_ICONQUESTION|MB_SYSTEMMODAL);
					if(IDYES != nYesNo)
					{
						connected = false;
						return(false);
					}
				}
			}
			else
				count = 3;
		}
		else
		{
			if (!(connect_socket=ConnectSocketClient()))
			{
				char *mess = "ERROR:Open:ConnectSocketClient";

				log_entry(mess);
				if(err_mess)
				{
					nYesNo = ::MessageBox(NULL, "Trouble Connecting with Socket Client. Try Again?", "TCP/IP", MB_YESNO|MB_ICONQUESTION|MB_SYSTEMMODAL);
					if(IDYES != nYesNo)
					{
						connected = false;
						return(false);
					}
				}
			}
			else
				count = 3;
		}
		count++;
    }
	if (!connect_socket)
	{
		sprintf(MyBuff,"connect error:%d WSAGetLastError():%d",connect_socket,WSAGetLastError());
		DisplayError(MyBuff);
		connected = false;
		return(false);
	}
    
    // Check connection by sending a PING
	count=0;
	while ((count < 3) && !done_establish)
	{
		MyBuff[0] = '\0';
		if (!listening)
			Write("PING");
//		if (!Read(MyBuff,20))
		if (!Read(MyBuff,7))
		{
			nYesNo = ::MessageBox(NULL, "Trouble Connecting. Try Again?", "TCP/IP", MB_YESNO|MB_ICONQUESTION|MB_SYSTEMMODAL);
			if(IDYES != nYesNo)
			{
				count = 3;
				break;
			}
		}
		
//		if (strcmp(MyBuff, "OK") == 0) 
		if (MyBuff[0] != '\0') 
		{
			if (listening)
				// send over the OK
				Write("OK");

			done_establish = true;
		}
		else
			Sleep(10);
		count++;
	}
	if (!done_establish)
	{
		CloseConnectionClient();
		connected = false;
		return(false);
	}

	connected = true;

	return (true);

}

// ***********************************************************************************

/* Closes communications channel opened with 'Open' */
BOOL Tcp_ip::Close(void)
{

    if (!CloseConnectionClient())
    {
		char *mess = "ERROR:Close:CloseConnectionClient";

		log_entry(mess);
//		if(err_mess)
//	        DisplayError(mess);
        return(false);
    }

    if (!CloseSocketClient())
    {
		char *mess = "ERROR:Close:CloseSocketClient";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }
    /* A 1ms wait for socket to clean up */
    Sleep(3);

	connected = false;
	done_establish = false;


    return(true);    
}

// ***********************************************************************************

bool Tcp_ip::Read(char *buf, unsigned short timeout)
{   
	char optval[80];
	int optlen = 80;

    strcpy(CLT_buf, "");

	if(timeout)
	{
		unsigned char kb;
		time_t now,end;

		time(&now);
		end = now + timeout;
		
		while(true)
		{
			time(&now);
			
			if(now >= end)
			{
				log_entry("Read:Timeout");
				// clear the error
				getsockopt(CLT_s, SOL_SOCKET, SO_ERROR, &optval[0], &optlen);
				return(false);
			}

			if(ScanForData(kb))
				break;
			
			if(kb)
			{
				switch(kb)
				{
					case ESCAPE:
					{
						log_entry("Read:User Hit ESCAPE");
						return(false);
					}
					break;
				}
			}
			// let the OS switch processes, needed ???
			Sleep(0);
		}
	}

    if (ReceiveDataClient() < 0)
    {
		char *mess = "ERROR:Read:ReceiveDataClient";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }
        
    strcpy(buf, CLT_buf);

    return(true);
}

// ***********************************************************************************

bool Tcp_ip::Write(char *buf)
{   
	// if the file is too big now start over
	if (_filelength (fileno (log)) > 100000) // trim the file if necessary
	{
		teardown();
		// make sure the file doesn't get too big
		setup();
	}

	strcpy(CLT_buf, buf);


    if (!SendDataClient("\n"))
    {
		char *mess = "ERROR:Write:SendDataClient";

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }
   

    return(true);
}

// ***********************************************************************************

bool Tcp_ip::ScanForData(unsigned char& keyb_char)
{
	short i;
	fd_set rd;
	timeval tim;

	// First check to see if any data in socket

	FD_ZERO(&rd);
	FD_SET(CLT_s,&rd);
	tim.tv_sec = 1;

	i = select(CLT_s + 1,&rd,NULL,NULL,&tim);
//	unsigned long pending = 0;
//	i = ioctlsocket(CLT_s,FIONREAD,&pending);

	if(i == SOCKET_ERROR)
	{
		if(!poll_error)
		{
			static char *err_mess[] =
			{
				"Socket Not Initialized",
				"Socket Allocation Error",
				"Socket Network Subsystem Failed",
				"Socket Parameter Error",
				"Socket Blocking Canceled",
				"Socket Blocking In Progress",
				"Socket Descriptor Not Socket",
			};

			poll_error = true;

			i = WSAGetLastError ();

			switch(i)
			{
				case WSANOTINITIALISED:
				{
					log_entry(err_mess[0]);
				}
				break;

				case WSAEFAULT: 
				{
					log_entry(err_mess[1]);
				}
				break;

				case WSAENETDOWN: 
				{
					log_entry(err_mess[2]);
				}
				break;

				case WSAEINVAL: 
				{
					log_entry(err_mess[3]);
				}
				break;

				case WSAEINTR: 
				{
					log_entry(err_mess[4]);
				}
				break;

				case WSAEINPROGRESS: 
				{
					log_entry(err_mess[5]);
				}
				break;

				case WSAENOTSOCK:
				{
					log_entry(err_mess[6]);
				}
				break;
			}
		}
	}
	else
	{
		poll_error = false;
//		if(pending)
		if(i)		// ??? Ready
			return(true);
	}

	return(false);

}

// ***********************************************************************************

BOOL Tcp_ip::IsConnected(void)
{
	return(connected);
}

// ***********************************************************************************

void Tcp_ip::ErrorMessOn(void)
{
	err_mess = true;
}

// ***********************************************************************************

void Tcp_ip::ErrorMessOff(void)
{
	err_mess = false;
}


BOOL Tcp_ip::GetStatus(char *err_str)
{
	if (!err_str)
		return(FALSE);
	else
	{
		if (connected)
			strcpy(err_str,"Connected");
		else
			strcpy(err_str,"Disconnected");
	}
	return(TRUE);
}

void Tcp_ip::SetLogFilename(char *logfn)
{
	if (!logfn)
		return;
	strcpy(log_file_name,logfn);
}

bool Tcp_ip::ListenSocketClient(void)
{

    int len;

    /* Create the address of the server */
    
    memset(&CLT_socket, 0, sizeof(struct sockaddr_in));
    
    CLT_socket.sin_family = AF_INET;
    CLT_socket.sin_port = htons(CLT_PORTNUMBER);
//    CLT_socket.sin_addr.s_addr = 0;

    memcpy(&CLT_socket.sin_addr, CLT_hp->h_addr_list[0], CLT_hp->h_length);
 
    len = sizeof(struct sockaddr_in);
    
	short  cn;

	// first bind the host addr to this socket
    if ((cn=bind(CLT_s, (struct sockaddr *) &CLT_socket, len)) < 0)
    {
		char mess[80];
		sprintf(mess,"ERROR:client:bind status:%d WSAGetLastError:%d",cn,WSAGetLastError());

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }


	// do the listen next
    if ((cn=listen(CLT_s,5)) < 0)
    {
		char mess[80];
		sprintf(mess,"ERROR:client:listen status:%d WSAGetLastError:%d",cn,WSAGetLastError());

		log_entry(mess);
		if(err_mess)
	        DisplayError(mess);
        return(false);
    }
	// check the socket options
	char optval[80];
	int optlen = 80;
	strcpy(optval,"200");
	optlen = 80;
	cn=setsockopt(CLT_s, SOL_SOCKET, SO_RCVBUF, &optval[0], optlen);
	cn=setsockopt(CLT_s, SOL_SOCKET, SO_SNDBUF, &optval[0], optlen);

    /* accept connections on this socket  */
    if ((cn=accept(CLT_s, (struct sockaddr *) &CLT_socket, &len)) < 0)
    {
		char mess[80];
		sprintf(mess,"ERROR:client:accept status:%d WSAGetLastError:%d",cn,WSAGetLastError());

		log_entry(mess);
		if(err_mess)
		    DisplayError(mess);
        return(false);
    }
	// update the socket now with the one thats actually connected
	CLT_s = cn;

    return(true);

}

void Tcp_ip::SetListening(bool bflag)
{
	listening = bflag;
}