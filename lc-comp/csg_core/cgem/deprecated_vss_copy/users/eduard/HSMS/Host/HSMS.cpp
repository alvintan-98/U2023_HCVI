#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <iostream.h>
#include "HSMS.h"
#include "HSMShelper.h"
#include "Thread.h"

#define MAX_LISTEN 3	
#define MAX_BUF_LENGTH 80
#define HSMS_HEADER_LENGTH 14

#define HSMS_NOT_CONNECTED 1
#define HSMS_CONNECTED_NOT_SELECTED 2
#define HSMS_SELECTED 3


HSMS::HSMS()
{	
	m_numberOfDataMsg = 0;
	m_state = HSMS_NOT_CONNECTED;
}

bool HSMS::rcvDataMsg(int ticket,HSMSMsg msg)
{
	if (m_isMsg[ticket])
	{
		msg = m_messages[ticket];
		return true;
	}
	return false;
}


int HSMS::sendControlMsg(const char* arr, int length)
{
	if (m_isConnected)
	{
		HSMSMsg pt;
		pt.length = length;
		for (int i = 0;i<length;i++)
			pt.msg[i] = arr[i];
		pt.isDataMsg = false;
		m_msgQueue.push(pt);
		return 0;
	}
	return SOCKET_ERROR;
}

int HSMS::sendDataMsg(char SECSWandStream,char SECSfunction,
					   const char* arr, int length)
{	
	int ticket = m_numberOfDataMsg;
	m_numberOfDataMsg ++;
	HSMSMsg pt;
	*(pt.msg) = (int)(HSMS_HEADER_LENGTH + length);
	*(pt.msg + 6) = SECSWandStream;
	*(pt.msg + 7) = SECSfunction;
	*(pt.msg + 8) = 0;
	*(pt.msg + 9) = 0;
	*(pt.msg + 10) = ticket;
	pt.length = (HSMS_HEADER_LENGTH + length);
	for (int i = 0;i<length;i++)
		pt.msg[14 + i] = arr[i];
	pt.isDataMsg = true;
	pt.ticketNum = ticket;
	m_msgQueue.push(pt);
	return ticket;
}

int HSMS::sendDataReplyMsg(const char* headerMsg,char* arr,int length)
{
	int ticket = *((int*)(headerMsg + 10));		
	HSMSMsg pt;
	*(pt.msg) = (int)(HSMS_HEADER_LENGTH + length);
	*(pt.msg + 6) = *(headerMsg + 6);
	*(pt.msg + 7) = (*(headerMsg + 7)) + 1;
	*(pt.msg + 8) = 0;
	*(pt.msg + 9) = 0;
	*((int*)(pt.msg + 10)) = ticket;
	pt.length = (HSMS_HEADER_LENGTH + length);
	for (int i = 0;i<length;i++)
		pt.msg[14 + i] = arr[i];
	pt.isDataMsg = true;
	pt.ticketNum = ticket;	
	m_msgQueue.push(pt);
	return ticket;
}

void* HSMS::sendingMsg(void* ptr)
{	
	msgrec_t *mp;
	int i;
	((HSMS*)ptr)->m_isConnected = true;
	HSMSMsg pt;
	while (1)
	{			
		while (!((HSMS*)ptr)->m_msgQueue.empty())
		{
			pt = ((HSMS*)ptr)->m_msgQueue.front();						
			((HSMS*)ptr)->m_msgQueue.pop();
			if (sendMsg(((HSMS*)ptr)->m_sockDescr,pt.msg,pt.length) == SOCKET_ERROR)
			{
				((HSMS*)ptr)->m_isConnected = false;
				return ptr;
			}

			if (pt.isDataMsg)
			{
				mp = ((HSMS*)ptr)->m_dataMsgTimer.getfreerec();

				mp->pkt.buf[pt.length] = '\0';
				mp->pkt.cookie = pt.ticketNum;
				mp->pkt.len = htonl(pt.length);
				for (i=0;i<pt.length;i++)
					mp->pkt.buf[i] = pt.msg[i];	
			
				mp->id = ((HSMS*)ptr)->m_dataMsgTimer.timeout(&Timer::drop,mp,((HSMS*)ptr)->m_timeForAnswerMsg); // &drop
			}

		}
	}
	return ptr;
}
void* HSMShost::linktest(void* ptr)
{
	((HSMShost*)ptr)->allInformLog("Starting Linktest",strlen("Starting Linktest"));	
	
	Mutex mt;
	Cond cd;

	int res;
	do
	{
		struct timeval now;
		struct timespec ts;		  
		gettimeofday(&now);	 
		int timeMSec = ((HSMShost*)ptr)->m_timeForSendingLinktestReq;
				
		ts.tv_sec = now.tv_sec + timeMSec/60;
		ts.tv_nsec = now.tv_usec + timeMSec;
				  
		{
			MutexLocker lc(&(((HSMShost*)ptr)->m_conditionSelectMutex));	

			res = -1;
			((HSMShost*)ptr)->m_messageBox = -1;
			while (res != TIME_OUT_ERROR && ((HSMShost*)ptr)->m_messageBox == -1)
				res = CondTimeWait(&(((HSMShost*)ptr)->m_conditionCond),
								   &(((HSMShost*)ptr)->m_conditionSelectMutex),ts);
		}

		if (((HSMShost*)ptr)->m_messageBox == 2)
		{
			((HSMShost*)ptr)->allInformLog("Linktest is Closing",strlen("Linktest is Closing"));			
			return ptr;
		}

		char message[HSMS_HEADER_LENGTH];

		createMessage(Linktest_req,message,0,((HSMShost*)ptr)->m_numberOfMessages);
		
		((HSMShost*)ptr)->m_msgWaitingFor = Linktest_rsp;

		((HSMShost*)ptr)->m_messageBox = -1;
		
		{
			MutexLocker lc(&(((HSMShost*)ptr)->m_conditionSelectMutex));

			int err = HSMS::sendMsg(((HSMShost*)ptr)->m_sockDescr,message,HSMS_HEADER_LENGTH);

			if (err == SOCKET_ERROR)
			{
				
				((HSMShost*)ptr)->setState(HSMS_NOT_CONNECTED);

				return ptr;
			}
			
			res = -1;

			
			((HSMShost*)ptr)->m_msgWaitingFor = Linktest_rsp;

			((HSMShost*)ptr)->m_messageBox = -1;


			gettimeofday(&now);	 

			timeMSec = ((HSMShost*)ptr)->m_timeForWaitingRspMsg;
					
			ts.tv_sec = now.tv_sec + timeMSec/60;
			ts.tv_nsec = now.tv_usec + timeMSec;
				  
			res = -1;
			while (res != TIME_OUT_ERROR && ((HSMShost*)ptr)->m_messageBox == -1)	
			{
				res = CondTimeWait(&(((HSMShost*)ptr)->m_conditionCond),
									 &(((HSMShost*)ptr)->m_conditionSelectMutex),
									 ts);				
			}
		}
		if (((HSMShost*)ptr)->m_messageBox == 2)
		{
			((HSMShost*)ptr)->allInformLog("Linktest is Closing",strlen("Linktest is Closing"));						
			return ptr;
		}
		((HSMShost*)ptr)->stateChangeLog("Linktest.rsp ",strlen("Linktest.rsp "));		
		if (res == TIME_OUT_ERROR)
		{
			((HSMShost*)ptr)->stateChangeLog("Time Outs",strlen("Time Outs"));
			((HSMShost*)ptr)->setState(HSMS_NOT_CONNECTED);
			return ptr;
		}
		else
			((HSMShost*)ptr)->stateChangeLog("Finish with Signal",strlen("Finish with Signal"));
	} while (1);

	return ptr;
}


int HSMS::rcv(SOCKET sockDescr,char* arr,int length)
{
	int reclen;
	int rc;
	rc = recv(sockDescr,(char*)&reclen,sizeof(int),0);	
	if (rc != sizeof(int))
		return rc < 0 ? -1 : 0;
	reclen = ntohl(reclen);
	
	*(int*)arr = htonl(length);

	reclen -= sizeof(int);
	
	if (reclen > length)
	{
		// Not Enough memory in buffer.
		while (reclen > 0)
		{
			rc = recv(sockDescr,arr,length,0);
			if (rc != length)
				return rc < 0 ? -1 : 0;
			reclen -= length;
		}
		return -1;
	}	
	int index = sizeof(int),rcc = 1;
	rc = 0;
	while (rcc>0 && rc < reclen)
	{
		rcc = recv(sockDescr,arr + index,reclen,0);		
		index += rcc;
		rc += rcc;
	}		
	if (rc != reclen)			
		return rcc < 0 ? -1 : 0;	
	return rc + sizeof(int);

}


int HSMS::sendMsg(SOCKET sockDescr, const char* arr, int length)
{		
	//Sending length bytes.
		
	*(int*)arr = htonl(length);
	if (SOCKET_ERROR == send(sockDescr, arr, HSMS_HEADER_LENGTH, 0))
	{
		printf("Failed to send 1. Error (%d)", GetLastError());	   
		closesocket(sockDescr);
		WSACleanup();
		return SOCKET_ERROR;
    }


	int index = HSMS_HEADER_LENGTH,L = 0;
	while (index < length)
	{
		if (length - index < SEND_MSG_MAX_LENGTH)		
			L = length - index;					
		else
			L = SEND_MSG_MAX_LENGTH;
		if (SOCKET_ERROR == send(sockDescr, arr + index, L, 0))
		{
			printf("Failed to send . Error (%d)", GetLastError());	   
			closesocket(sockDescr);
			WSACleanup();
			return SOCKET_ERROR;
		}

		index += L;
	}

	return 0;
}

HSMShost::HSMShost(hostParam hs)
{	 		
	m_separate = false;

	m_timeForWaitingRspMsg = hs.timeRsp;
	
	m_timeForWaitingReqMsg = hs.timeReq;
	
	m_timeForSendingLinktestReq = hs.timeLinktest;

	m_timeForAnswerMsg = hs.answerTime;
	
	m_port = hs.port;
	m_ip = new char[strlen(hs.ip)];	 
	
	for (int i = 0; i <= strlen(hs.ip); i++)
		m_ip[i] = hs.ip[i];
	
	Thread thConn(&HSMShost::connectToEquip, this);
	 	 
}

HSMShost::~HSMShost()
{
	delete [] m_ip;
}

void* HSMShost::connectToEquip(void* ptr)
{
	((HSMShost*)ptr)->allInformLog("ConnectToEquip starts ..",strlen("ConnectToEquip starts .."));	
	while (1)
	{
		if (((HSMShost*)ptr)->m_state == HSMS_NOT_CONNECTED && !((HSMShost*)ptr)->m_separate)		
			((HSMShost*)ptr)->setState(HSMS_CONNECTED_NOT_SELECTED);

		if (((HSMShost*)ptr)->m_state == HSMS_CONNECTED_NOT_SELECTED)
			((HSMShost*)ptr)->setState(HSMS_SELECTED);
	}


	return ptr;
}

void* HSMShost::rcvMsg(void* ptr)
{
    char inBuff[MAX_BUF_LENGTH];	

    while (((HSMShost*)ptr)->m_state != HSMS_NOT_CONNECTED)
    {                
		for (int u = 0;u<MAX_BUF_LENGTH;u++)
			inBuff[u] = 0;
		
		int res = rcv(((HSMShost*)ptr)->m_sockDescr, inBuff, sizeof(inBuff));
		
		if (res < 0)
		{							
			
			((HSMShost*)ptr)->setState(HSMS_NOT_CONNECTED);
			return ptr;
		}

		if (res != 0)
		{			
		
			HSMSmsgType tp =  findType(inBuff,HSMS_HEADER_LENGTH);

			((HSMShost*)ptr)->msgGetLog("Recieve Something ",strlen("Recieve Something "));
			((HSMShost*)ptr)->msgGetLog(inBuff,HSMS_HEADER_LENGTH);
			if (((HSMShost*)ptr)->m_msgWaitingFor == tp)
			{				
				if (tp == Select_rsp || tp == Linktest_rsp)
				{
					MutexLocker lck(&(((HSMShost*)ptr)->m_conditionSelectMutex));

					if (tp == Linktest_rsp)
						((HSMShost*)ptr)->m_messageBox = 1;
					else
						((HSMShost*)ptr)->m_messageBox = (int)inBuff[7];
					((HSMShost*)ptr)->m_messagePtr = inBuff;
					(((HSMShost*)ptr)->m_conditionCond).CondSignal();				
				}
			}
			else
			if (tp == Separate_req && ((HSMShost*)ptr)->m_state == HSMS_SELECTED)
			{
				((HSMShost*)ptr)->setState(HSMS_NOT_CONNECTED);
			}
			else				
			{
				((HSMShost*)ptr)->msgGetLog("Get Data Msg from Equipment",strlen("Get Data Msg from Equipment"));				
				((HSMShost*)ptr)->HSMShostAnalyse(inBuff,res);			
			}
		}
		
        
    }
 
	return ptr;
}

void HSMShost::SeparateConnection()
{
	char buff[MAX_BUF_LENGTH];	

	m_separate = true;

	createMessage(Separate_req,buff,0,m_numberOfMessages);

	HSMS::sendMsg(m_sockDescr,buff,HSMS_HEADER_LENGTH);

	setState(HSMS_NOT_CONNECTED);
}
void HSMShost::setState(int newState)
{
	if (m_state == HSMS_NOT_CONNECTED && newState == HSMS_CONNECTED_NOT_SELECTED)	
	{		
		notConnToNotSelected();
		return;
	}

	if (m_state == HSMS_CONNECTED_NOT_SELECTED && newState == HSMS_SELECTED)	
	{		
		notSelectedToSelected();
		return;
	}

	if (m_state == HSMS_CONNECTED_NOT_SELECTED && newState == HSMS_NOT_CONNECTED)	
	{		
		notSelectedToNotConnected();
		return;
	}
	
	if (m_state == HSMS_SELECTED && newState == HSMS_NOT_CONNECTED)	
	{		
		selectedToNotConnected();
		return;
	}

}

void HSMShost::notConnToNotSelected()
{
	socketInit();

	SOCKET serverSock;
	sockaddr_in serverAddr;
	
	
	// Create a socket
    // - AF_INET is Address Family Internet and SOCK_STREAM is streams

    serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (INVALID_SOCKET == serverSock)
	{		
		WSACleanup();		
		throw SocketCreateError();
	}
	
	serverAddr.sin_family = AF_INET; // Address family to use
    serverAddr.sin_port = htons(m_port); // Port number to use
    serverAddr.sin_addr.S_un.S_addr = inet_addr(m_ip); // Ip address to use
	
	// Connecting ...
	
	if (SOCKET_ERROR == connect(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)))
	{     					
		WSACleanup();
		throw TCPConnectError();
	}

	m_sockDescr = serverSock;

	m_state = HSMS_CONNECTED_NOT_SELECTED;

	Thread thRCV(&HSMShost::rcvMsg, this);
	
	Thread thSND(&HSMS::sendingMsg, this);

}

void HSMShost::notSelectedToSelected()
{
	char message[HSMS_HEADER_LENGTH];

	createMessage(Select_req,message,0,m_numberOfMessages);

	
	{
		MutexLocker lc(&m_conditionSelectMutex);	

		stateChangeLog("Sending message From host to equipment Select.req",
			    strlen("Sending message From host to equipment Select.req"));
		int err = HSMS::sendMsg(m_sockDescr,message,HSMS_HEADER_LENGTH);
			
		if (err == SOCKET_ERROR)			
		{
			setState(HSMS_NOT_CONNECTED);		
			return;
		}
				
		int res = -1;


		m_msgWaitingFor = Select_rsp;

		m_messageBox = -1;

		struct timeval now;
		struct timespec ts;		  
		gettimeofday(&now);	 
		int timeMSec = m_timeForWaitingRspMsg;
				
		ts.tv_sec = now.tv_sec + timeMSec/60;
		ts.tv_nsec = now.tv_usec + timeMSec;
				  
		res = -1;
		while (res != TIME_OUT_ERROR && m_messageBox == -1)	
			res = CondTimeWait(&m_conditionCond,&m_conditionSelectMutex,ts);

		stateChangeLog("Select.rsp ",strlen("Select.rsp "));		
		if (res == TIME_OUT_ERROR)
		{
			stateChangeLog("Time Outs",strlen("Time Outs"));
			setState(HSMS_NOT_CONNECTED);
			return;
		}
		else
			stateChangeLog("Finish with Signal",strlen("Finish with Signal"));		

		stateChangeLog("Host is SELECTED",strlen("Host is SELECTED"));				

		m_state = HSMS_SELECTED;
	
	}
	// Creating thread linktest.			
	Thread thLinkTest(&HSMShost::linktest,this);

}

void HSMShost::notSelectedToNotConnected()
{

	closesocket(m_sockDescr);

    WSACleanup();
	
	m_state = HSMS_NOT_CONNECTED;

}

void HSMShost::selectedToNotConnected()
{
	{
		MutexLocker lck(&m_conditionSelectMutex);
		
		m_messageBox = 2;								

		m_conditionCond.CondSignal();

	}

	closesocket(m_sockDescr);

    WSACleanup();
	
	m_state = HSMS_NOT_CONNECTED;	

}

void HSMShost::Connect()
{
	m_separate = false;
}

void HSMShost::HSMShostAnalyse(char *inBuff,int length)
{	
	msgGetLog("Recieve Data Message ",strlen("Recieve Data Message "));		
	if (*(inBuff + 7) % 2 == 1)
	{
		if (rand() % 100 < 30)
			return;		
		msgSendLog("Sending Reply",strlen("Sending Reply"));
		sendDataReplyMsg(inBuff,inBuff,length - 14);
	}
}
