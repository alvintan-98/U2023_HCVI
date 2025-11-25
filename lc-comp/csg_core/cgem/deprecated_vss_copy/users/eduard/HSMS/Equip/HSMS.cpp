#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <iostream.h>
#include "HSMS.h"
#include "HSMShelper.h"
#include "Thread.h"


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

bool operator <(HSMSMsg first,HSMSMsg second)
{
	if (first.isDataMsg)
		return true;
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
			pt = ((HSMS*)ptr)->m_msgQueue.top();			
			((HSMS*)ptr)->m_msgQueue.pop();
			((HSMS*)ptr)->msgSendLog("Sending Something",strlen("Sending Something"));
			((HSMS*)ptr)->msgSendLog(pt.msg,14);
			if (((HSMS*)ptr)->m_msgQueue.empty())
				((HSMS*)ptr)->msgSendLog("Queue is empty",strlen("Queue is empty"));
			else
				((HSMS*)ptr)->msgSendLog("Queue is not empty",strlen("Queue is not empty"));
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
			
				mp->id = ((HSMS*)ptr)->m_dataMsgTimer.timeout(&Timer::drop,mp,((HSMS*)ptr)->m_timeForAnswerMsg);
			}

		}
	}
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


HSMSequip::HSMSequip(int port,int timeReq,int answerTime)
{
	m_timeForWaitingReqMsg = timeReq;

	m_timeForAnswerMsg = answerTime;

	m_port = port;

	allInformLog("Equipment Starts , Now openning ConnectToHost ..",
		         strlen("Equipment Starts , Now openning ConnectToHost .."));

	Thread thConn(&HSMSequip::connectToHost, this);
	
}

HSMSequip::~HSMSequip()
{
}

void* HSMSequip::connectToHost(void* ptr)
{
	((HSMSequip*)ptr)->allInformLog("ConnectToHost is Starting ..",
									strlen("ConnectToHost is Starting .."));

	while (1)
	{			
		if (((HSMSequip*)ptr)->m_state == HSMS_NOT_CONNECTED)
		{
			((HSMSequip*)ptr)->allInformLog("From Not Connected To Not Selected",
										strlen("From Not Connected To Not Selected"));			
			((HSMSequip*)ptr)->setState(HSMS_CONNECTED_NOT_SELECTED);
		}
		
		if (((HSMSequip*)ptr)->m_state == HSMS_CONNECTED_NOT_SELECTED)
		{
			((HSMSequip*)ptr)->allInformLog("From Not Selected To Selected",
								           strlen("From Not Selected To Selected"));
			((HSMSequip*)ptr)->setState(HSMS_SELECTED);
		}
		
	}
            
	return ptr;
}

void* HSMSequip::rcvMsg(void* ptr)
{	 	
	((HSMSequip*)ptr)->allInformLog("Receiving messages from Host ",
							strlen("Receiving messages from Host "));


	char inBuff[MAX_BUF_LENGTH];

	int rct = 0;

	fd_set allreads;
	fd_set readmask;

	FD_ZERO(&allreads);
	FD_SET(((HSMSequip*)ptr)->m_sockDescr,&allreads);
    
    while (((HSMSequip*)ptr)->m_state != HSMS_NOT_CONNECTED)
    {      		
		for (int u = 0;u<MAX_BUF_LENGTH;u++)
			inBuff[u] = 0;

		readmask = allreads;
		
		rct = ((HSMSequip*)ptr)->m_dataMsgTimer.tselect(((HSMSequip*)ptr)->m_sockDescr + 1,
												  &readmask, NULL, NULL);

			int res = HSMS::rcv(((HSMSequip*)ptr)->m_sockDescr, inBuff, sizeof(inBuff));		
			
			if (res < 0)
			{
				((HSMSequip*)ptr)->msgGetLog("Recieve Error",strlen("Recieve Error"));				
				((HSMSequip*)ptr)->setState(HSMS_NOT_CONNECTED);
				return ptr;
			}
			if (res != 0)
			{
				
				HSMSmsgType tp = findType(inBuff,strlen(inBuff));				
				char cmt[13];
				itoa(tp,cmt,10);				
				((HSMSequip*)ptr)->msgGetLog(inBuff,HSMS_HEADER_LENGTH);
				((HSMSequip*)ptr)->msgGetLog("Type of message ",strlen("Type of message "));				
				((HSMSequip*)ptr)->msgGetLog(cmt,strlen(cmt));				
							
				if (tp == Select_req && ((HSMSequip*)ptr)->m_state == HSMS_CONNECTED_NOT_SELECTED)
				{
					MutexLocker lck(&(((HSMSequip*)ptr)->m_conditionSelectMutex));
					
					
						((HSMSequip*)ptr)->m_messageBox = 1;				
						((HSMSequip*)ptr)->m_messagePtr = inBuff;
						(((HSMSequip*)ptr)->m_conditionCond).CondSignal();

				} else
				if (tp != Select_req && ((HSMSequip*)ptr)->m_state != HSMS_SELECTED)
				{
					createMessage(Reject_req,inBuff,0,((HSMSequip*)ptr)->m_numberOfMessages);
					((HSMSequip*)ptr)->stateChangeLog("Sending message Reject.req",
												strlen("Sending message Reject.req"));
					
					int err = ((HSMSequip*)ptr)->sendControlMsg(inBuff,HSMS_MSG_LENGTH);					
					if (err == SOCKET_ERROR)
					{
						((HSMSequip*)ptr)->msgSendLog("Sending Error during sending Reject.req",
											strlen("Sending Error during sending Reject.req"));						
						((HSMSequip*)ptr)->setState(HSMS_NOT_CONNECTED);
						return ptr;
					}
				} else
				if (tp == Separate_req && ((HSMSequip*)ptr)->m_state == HSMS_SELECTED)
				{
					((HSMSequip*)ptr)->setState(HSMS_NOT_CONNECTED);		
					return ptr;
				} else
				if (tp == Linktest_req && ((HSMSequip*)ptr)->m_state == HSMS_SELECTED)
				{
					createMessage(Linktest_rsp,inBuff,0,((HSMSequip*)ptr)->m_numberOfMessages);
					((HSMSequip*)ptr)->stateChangeLog("Sending message Linktest.rsp",
												strlen("Sending message Linktest.rsp"));	
					
					int err = ((HSMSequip*)ptr)->sendControlMsg(inBuff,HSMS_MSG_LENGTH);					
					if (err == SOCKET_ERROR)
					{
						((HSMSequip*)ptr)->msgSendLog("Sending Error during sending Linktest.rsp",
												strlen("Sending Error during sending Linktest.rsp"));												
						((HSMSequip*)ptr)->setState(HSMS_NOT_CONNECTED);
						return ptr;
					}
				} else
				{

					((HSMSequip*)ptr)->dataMsgLog("Get Data Message",
											strlen("Get Data Message"));

					int tickNumber = findTicket(inBuff);
					char cmt[13];
					itoa(tickNumber,cmt,10);
					((HSMSequip*)ptr)->dataMsgLog("Data msg Ticket Number is ",
											strlen("Data msg Ticket Number is "));
					((HSMSequip*)ptr)->dataMsgLog(cmt,strlen(cmt));
					msgrec_t *mp;
					mp = ((HSMSequip*)ptr)->m_dataMsgTimer.findmsgrec(tickNumber);
					if (mp!= NULL)
					{
						((HSMSequip*)ptr)->m_dataMsgTimer.untimeout(mp->id);
						Timer::freemsgrec(mp);
						// Memorize this message !
					}

					((HSMSequip*)ptr)->m_isMsg[tickNumber] = true;
					for (int i=0;i<strlen(inBuff);i++)
						((HSMSequip*)ptr)->m_messages[tickNumber].msg[i] = inBuff[i];	
					
					((HSMSequip*)ptr)->HSMSequipAnalyse(inBuff,res);
				}
			}
    }

	return ptr;
}

void HSMSequip::SeparateConnection()
{
	char buff[MAX_BUF_LENGTH];
	
	createMessage(Separate_req,buff,0,m_numberOfMessages);

	sendControlMsg(buff,HSMS_MSG_LENGTH);
}

void HSMSequip::setState(int newState)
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

void HSMSequip::notConnToNotSelected()
{
	stateChangeLog("Waiting...",strlen("Waiting..."));
	socketInit();

    SOCKET serverSock;
    // Server Internet address
    sockaddr_in serverAddr;
    
	// Create a socket 
    serverSock = socket(AF_INET, SOCK_STREAM, 0);	
    
    // Fill-in socket's address information and bind the socket        	
    serverAddr.sin_family = AF_INET; // Address family to use
    serverAddr.sin_port = htons(m_port); // Port number to use
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY); // Listen on any IP addr.
    
	bind(serverSock, (struct sockaddr *)&serverAddr, sizeof(serverAddr));

	// Client Internet address
    sockaddr_in clienAddr;
    // Internet address length
	
	SOCKET clientSock;

    int addrLen;    

    // Listen for connections (queueing up to MAX_LISTEN)
    listen(serverSock, MAX_LISTEN);

    // Accept a connection. The accept() will block and then return with
    // clienAddr filled-in.
    addrLen = sizeof(clienAddr);

    clientSock = accept(serverSock, (struct sockaddr *)&clienAddr, &addrLen);

	allInformLog("Accept Host",strlen("Accept Host"));

	m_sockDescr = clientSock;

	//m_sockDescr = serverSock;

	m_state = HSMS_CONNECTED_NOT_SELECTED;

	Thread thRCV(&HSMSequip::rcvMsg, this);

	Thread thSND(&HSMS::sendingMsg, this);

}

void HSMSequip::notSelectedToSelected()
{
	int res = -1;

	struct timeval now;
	struct timespec ts;		  
	gettimeofday(&now);	 
	int timeMSec = m_timeForWaitingReqMsg;
			
	ts.tv_sec = now.tv_sec + timeMSec/60;
	ts.tv_nsec = now.tv_usec + timeMSec;
			  
	{
		MutexLocker lc(&m_conditionSelectMutex);	
	
		m_messageBox = -1;

		res = -1;
		while (res != TIME_OUT_ERROR && m_messageBox == -1)	
			res = CondTimeWait(&m_conditionCond,&m_conditionSelectMutex,ts);
	}
	
	if (res == TIME_OUT_ERROR)
	{
		stateChangeLog("Select.req Time Outs",strlen("Select.req Time Outs"));
		setState(HSMS_NOT_CONNECTED);		
		return;
	}
	else
		stateChangeLog("Select.req Finish with Signal",
					strlen("Select.req Finish with Signal"));

	if (m_messageBox == 1)
	{

		m_state = HSMS_SELECTED;

		createMessage(Select_rsp,m_messagePtr,0,m_numberOfMessages);
		
		stateChangeLog("Sending message Select.rsp with Select Status 0",
			strlen("Sending message Select.rsp with Select Status 0"));
		
		int err = sendControlMsg(m_messagePtr,HSMS_MSG_LENGTH);
		
		if (err == SOCKET_ERROR)
		{
			setState(HSMS_NOT_CONNECTED);
			return;
		}
	}
	else
	{
		createMessage(Select_rsp,m_messagePtr,1,m_numberOfMessages);
		
		stateChangeLog("Sending message Select.rsp with non zero Select Status",
			strlen("Sending message Select.rsp with non zero Select Status"));
		
		int err = sendControlMsg(m_messagePtr,HSMS_MSG_LENGTH);

		if (err == SOCKET_ERROR)
		{
			setState(HSMS_NOT_CONNECTED);
			return;
		}
	}

}

void HSMSequip::notSelectedToNotConnected()
{
	   	
    WSACleanup();

	m_state = HSMS_NOT_CONNECTED;
    
}

void HSMSequip::selectedToNotConnected()
{
	
	closesocket(m_sockDescr);	
    	
    WSACleanup();

	m_state = HSMS_NOT_CONNECTED;
}

void HSMSequip::HSMSequipAnalyse(char *inBuff,int length)
{	
}