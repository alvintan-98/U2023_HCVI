#include <time.h>
#include <sys/timeb.h>
#include <winsock2.h>
#include "HSMShelper.h"

#define HSMS_MSG_LENGTH 14

#ifdef WIN32

	int gettimeofday(struct timeval *tv)
	{
	  FILETIME ft;
	  unsigned __int64 tmpres = 0;
	  static int tzflag;
 
	  if (NULL != tv)
	  {
		GetSystemTimeAsFileTime(&ft);
 
		tmpres |= ft.dwHighDateTime;
		tmpres <<= 32;
		tmpres |= ft.dwLowDateTime;
 
		/*converting file time to unix epoch*/
		tmpres /= 10;  /*convert into microseconds*/
		tmpres -= DELTA_EPOCH_IN_MICROSECS; 
		tv->tv_sec = (long)(tmpres / 1000000UL);
		tv->tv_usec = (long)(tmpres % 1000000UL);
	  }
 
	  return 0;
	}

#endif

int gettimeofday( struct timeval *tvp, struct timezone *tzp )
{

   struct _timeb tb;

   _ftime( &tb );

   if ( tvp )

   {

		 tvp->tv_sec = tb.time;

		 tvp->tv_usec = tb.millitm * 1000;

   }

   if ( tzp )

   {

		 tzp->tz_minuteswest = tb.timezone;

		 tzp->tz_dsttime = tb.dstflag;

   }

   return 1;

}

void createMessage(HSMSmsgType tp ,char *ptr,char opt,int numberOfMessages)
{	
	switch (tp)
	{
	
	case Select_req:
		{
			(*ptr) = HSMS_MSG_LENGTH;
			*(ptr + 4) = (short int)0; ptr[6] = 0; ptr[7] = 0; ptr[8] = 0; ptr[9] = 1;
			*(ptr + 10) = numberOfMessages;
			numberOfMessages ++;
		}
		break;

	case Select_rsp:
		{			
			ptr[6] = 0; ptr[7] = opt; ptr[8] = 0; ptr[9] = 2;						
		}
		break;

	case Deselect_req:
		{			
			(*ptr) = HSMS_MSG_LENGTH;
			*(ptr + 4) = (short int)0; ptr[6] = 0; ptr[7] = 0; ptr[8] = 0; ptr[9] = 3;
			*(ptr + 10) = numberOfMessages;
			numberOfMessages ++;						
		}
		break;

	case Deselect_rsp:
		{					
			ptr[6] = 0; ptr[7] = opt; ptr[8] = 0; ptr[9] = 4;			
		}
		break;

	case Linktest_req:
		{			
			(*ptr) = HSMS_MSG_LENGTH;
			*(ptr + 4) = (short int)0xFFFF; ptr[6] = 0; ptr[7] = 0; ptr[8] = 0; ptr[9] = 5;
			*(ptr + 10) = numberOfMessages;
			numberOfMessages ++;						
		}
		break;

	case Linktest_rsp:
		{					
			*(ptr + 4) = (short int)0xFFFF; ptr[6] = 0; ptr[7] = 0; ptr[8] = 0; ptr[9] = 6;			
		}
		break;

	case Reject_req:
		{			
			(*ptr) = HSMS_MSG_LENGTH;
			ptr[6] = ptr[9]; ptr[7] = opt; ptr[8] = 0; ptr[9] = 7;
		}
		break;

	case Separate_req:
		{			
			(*ptr) = HSMS_MSG_LENGTH;
			*(ptr + 4) = 0; ptr[6] = 0; ptr[7] = 0; ptr[8] = 0; ptr[9] = 9;
			*(ptr + 10) = numberOfMessages;
			numberOfMessages ++;
		}
		break;
	}
}


HSMSmsgType findType(const char* msgPtr,int msgLength)
{
	if(msgLength>HSMS_MSG_LENGTH)
		return Other;
	char buff[HSMS_MSG_LENGTH];
	
	int i;
	bool isEqual = true;

	// Checking if msgPtr is Select.req
	createMessage(Select_req,buff,0,0);

	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Select_req;

	// Checking if msgPtr is Select.rsp
	isEqual = true;
	createMessage(Select_rsp,buff,0,0);

	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Select_rsp;

	// Checking if msgPtr is Deselect.req
	isEqual = true;
	createMessage(Deselect_req,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Deselect_req;

	// Checking if msgPtr is Deselect.rsp
	isEqual = true;
	createMessage(Deselect_rsp,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Deselect_rsp;

	// Checking if msgPtr is Linktest.req
	isEqual = true;
	createMessage(Linktest_req,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Linktest_req;

	// Checking if msgPtr is Linktest.rsp
	isEqual = true;
	createMessage(Linktest_rsp,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Linktest_rsp;

	
	// Checking if msgPtr is Separate.req
	isEqual = true;
	createMessage(Separate_req,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Separate_req;

	// Checking if msgPtr is Separate.rsp
	isEqual = true;
	createMessage(Separate_rsp,buff,0,0);
	for (i=4;i<HSMS_MSG_LENGTH - 4 && isEqual;i++)
		if (buff[i] != msgPtr[i])
			isEqual = false;
	if (isEqual)
		return Separate_rsp;

	return Other;
}

void socketInit()
{

	// for WSA functions
    WORD wVersionRequested = MAKEWORD(2,2);
    // for WSA functions
    WSADATA wsaData;
    // Server socket descriptor

	// Initialize Winsock    
    if (WSAStartup(wVersionRequested, &wsaData) != 0)
	{
		throw winsockInitError();
	}  

}