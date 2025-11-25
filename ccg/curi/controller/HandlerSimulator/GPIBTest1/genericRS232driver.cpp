#include "StdAfx.h"
#include <string>
#include <constants.h>
#include ".\genericrs232driver.h"

#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)
#define LONG_STRING_COUNT (2000)
genericRS232driver::genericRS232driver(void)
{
	localPortSettings.baudRate = 9600;
	localPortSettings.dataByteSize = 8;
	localPortSettings.stopBits = oneStopBit;
	localPortSettings.parity = noneParity;
	localPortSettings.portNumber = 1;

	hSerial = NULL;
	memset(&ovRead,0,sizeof(ovRead));
	memset(&ovWrite,0,sizeof(ovWrite));
	usingMT9510tool=true;
}

int genericRS232driver::setMyCommSettings(commPortStType myPortSettings)
{
	myPortSettings= this->localPortSettings;
	return 1;
}
int genericRS232driver::initComms(void)
{
	char buffer[STRING_LEN1];
	sprintf(buffer,"COM%d",localPortSettings.portNumber);

	hSerial = CreateFile(buffer,
		GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_NO_BUFFERING,NULL);

	if(hSerial == INVALID_HANDLE_VALUE || hSerial < 0)
	{	
		myLastError=GetLastError();
		return -1;
	}

	memset (&dcb,0,sizeof(dcb));
	dcb.DCBlength=sizeof(dcb);
	if(!GetCommState(hSerial,&dcb))
		return -1;
	dcb.BaudRate =	localPortSettings.baudRate ;
	dcb.ByteSize =	localPortSettings.dataByteSize;
	dcb.StopBits =	localPortSettings.stopBits;
	dcb.Parity =	localPortSettings.parity;

	if(!SetCommState(hSerial,&dcb))
	{
		myLastError=GetLastError();
		return  -1;
	}

	if(!GetCommTimeouts(hSerial,&timeOUTpars ))
	{	myLastError=GetLastError();
		return -1;
	}
	else 
	{	timeOUTpars.ReadIntervalTimeout= MAXDWORD;
		timeOUTpars.ReadTotalTimeoutConstant = 0; 
		timeOUTpars.ReadTotalTimeoutMultiplier = 0;
		if(!SetCommTimeouts(hSerial,&timeOUTpars ))
		{
			myLastError=GetLastError();
			return -1;
		}
	}

	return 1;
}

bool genericRS232driver::commsRead(std::string& reply)
{
	bool result=false;
	char *buffer;
	char myBuffer[LONG_STRING_COUNT];
	buffer = myBuffer;
	unsigned long lengthLimit=LONG_STRING_COUNT;
	unsigned long* pBytesRead,localBytesRead;
	pBytesRead = &localBytesRead;
	DWORD  dwBytesRead = 0;
	int intResult;
	memset(buffer,0,sizeof(char)*lengthLimit);
	printf("DOING READ commsRead.\n");

	intResult= (ReadFile(hSerial, buffer,lengthLimit,&dwBytesRead, NULL));

	if(this->usingMT9510tool == true)
	{
		if(buffer[0] == CHAR_ENQ)
		{
			char replyAck[STRING_LEN1];
			memset(replyAck,0,sizeof(char)*5);
			replyAck[0]= CHAR_ACK ;
			std::string replyStdStr(replyAck);
			commsDirectWrite(replyStdStr);
			return true;
		}
		else
		if(buffer[0] == CHAR_STX)
		{
			*pBytesRead = (unsigned long) dwBytesRead ;
			unsigned long countL=0;
			while(buffer[countL] != CHAR_ETX && countL<=*pBytesRead)countL++;
			if(buffer[countL] == CHAR_ETX) buffer[countL]=0x00; // remove the CHAR_ETX
			buffer= (char*)(&buffer[1]); // = &(buffer+1); // remove the CHAR_STX
			dwBytesRead = countL-2; // 2 character were removed need to decrease by 2
		};
	}

	*pBytesRead = (unsigned long) dwBytesRead ;
	if(intResult !=0 && *pBytesRead <= lengthLimit)
		result=true;
	if(buffer[0] < ' ')
	  printf(" CHAR %d %d.\n",buffer[0],dwBytesRead);
        else 
          printf("String %s.\n",buffer);

	if(result == true)
	{
		std::string localStdString = buffer;
		reply = localStdString;
	}
	return result;
}

bool genericRS232driver::commsWrite(const std::string& command)
{
	bool ok = false;
	char *buffer; 
	unsigned int lengthLimit;
	unsigned long dwBytesWritten;
	int intResult;
	std::string reply;
	buffer = (char*) malloc(sizeof(char)* command.length()+10) ;
	if(buffer != NULL)
	{
		if(this->usingMT9510tool == true)
		{
			sprintf(buffer,"%c",CHAR_ENQ);
			lengthLimit = 1;
			intResult=WriteFile(hSerial,buffer,lengthLimit, &dwBytesWritten, &ovWrite);

			if(!(intResult != 0 && dwBytesWritten >= lengthLimit)) // check for Write results
				return false;
			else
			{
				short loopCount=0;
				ok=false;
				while(loopCount++ < 5 && ok ==false)
				{
#if (defined(WIN32) || defined(_WINDOWS))
					Sleep(300);
#else
					sleep_us(1000000);
#endif
					ok=commsRead(reply); // Write Successfull check for reply input
					if(reply.length() == 0) 
						ok =false;
				}
				if(ok != true || reply[0] != CHAR_ACK) // check if reply equal to ACK.
					return false;
			}
			sprintf(buffer,"%c%s%c",CHAR_STX,command.c_str(),CHAR_ETX);
		}
		else
		{
			sprintf(buffer,"%s",command.c_str());
		}

		lengthLimit = (unsigned int)command.length();
		if(this->usingMT9510tool == true)
			lengthLimit= lengthLimit +2; // 2 extra characters
#if (defined(WIN32) || defined(_WINDOWS))
		intResult=WriteFile(hSerial,buffer,lengthLimit, &dwBytesWritten, &ovWrite);
#else
		intResult=write(portChannelID,buffer,lengthLimit);
		dwBytesWritten = intResult;
#endif
		ok = false;
		if(intResult != 0 && dwBytesWritten >= lengthLimit)
			ok = true;
		if(ok)
			printf("commsWrite %s.\n",buffer);
	}
	return ok;
}

bool genericRS232driver::commsQuery(const std::string& command, std::string& reply)
{	// NOTE: More work to do : I need to add a timeout for this QUERY
	BOOL okTimeOUTS = false;
	bool ok = false;
	char *buffer; char bufferCopy[STRING_LEN1];
	buffer = bufferCopy;
	int intResult;
	int loopCnt=0;
	unsigned int lengthLimit;
	std::string replyForEnq;

printf("DOING READ commsQuery %s.\n",command.c_str());
	ok = commsWrite(command);
	if (!ok) 
		return false;
	if(this->usingMT9510tool == true)
	{	short localCount = 0;
		ok = false;
		while(ok == false && localCount++ < 10)
		{
#if (defined(WIN32) || defined(_WINDOWS))
		Sleep(100);
#else
	    sleep_us(100000);
#endif
		ok= commsRead(replyForEnq); // Successfull check for reply input
			if(replyForEnq.length() == 0) 
				ok =false;
		}
		if(ok == false)
			return false;
		if(replyForEnq[0] != CHAR_ENQ)
			return false;		
		sprintf(buffer,"%c",CHAR_ACK);
		lengthLimit = 1;
#if (defined (WIN32) || defined(_WINDOWS))
		intResult=WriteFile(hSerial,buffer,lengthLimit, &dwBytesWritten, &ovWrite);
#else
                intResult=write(portChannelID,buffer,lengthLimit);
                dwBytesWritten=intResult; 
#endif
		if(!(intResult != 0 && dwBytesWritten >= lengthLimit)) // check for Write results
			return false;
	}
	ok = false;
	while(ok == false &&  okTimeOUTS ==false)
	{
	    loopCnt++;	    
		std::string replyForText;
	    ok = commsRead(replyForText);
#if (defined(WIN32) || defined(_WINDOWS))
		if(replyForText.length() == 0) 
			ok =false;
		Sleep(100);
	    if(loopCnt > (int)10) // (queryTimeoutVal_ms/200 ))
	      okTimeOUTS =true;
#else
	    sleep_us(100000);
	    if(loopCnt > (int)10) // (queryTimeoutVal_ms/100 ))
	      okTimeOUTS =true;
#endif
		if(this->usingMT9510tool == true)
		{
			sprintf(buffer,"%s",replyForText.c_str()); 
			//buffer[replyForText.length()-1] = 0x0; //removing Termination
			//buffer= &(buffer[1]);  //removing Header
		}
		else
			sprintf(buffer,"%s",replyForText.c_str()); 
	}

	std::string ProcessedString(buffer);
	reply = ProcessedString;
	return (bool) ok;
}

bool genericRS232driver::commsDirectWrite(const std::string& command)
{
	bool ok = false;
	char *buffer; 
	unsigned int lengthLimit;
	lengthLimit = STRING_LEN1;
	unsigned long dwBytesWritten;
	int intResult;
	lengthLimit = (int) command.length();
	buffer = (char*) malloc(sizeof(char)* command.length()+10) ;
	if(buffer != NULL)
	{
		sprintf(buffer,"%s",command.c_str());
	    intResult=WriteFile(hSerial,buffer,lengthLimit, &dwBytesWritten, &ovWrite);
		if(!(intResult != 0 && dwBytesWritten >= lengthLimit)) // check for Write results
		    return false;
	}
	 return true;
}
