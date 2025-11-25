#include <cmos_curi_platform.h>
#include <cmos_curi_communications.h>

#if (defined(WIN32) || defined(_WINDOWS))
//#include <sys/termio.h>
#else
#include <unistd.h>
#include <fcntl.h>
#include <termio.h>
#include <sys/termios.h>
#include <sys/ioctl.h>
#include <sys/errno.h>
#include <sys/types.h>
#include <sys/time.h>
#include <stddef.h>
#include <sys/uio.h>
typedef unsigned long DWORD;
typedef bool BOOL;
#endif

CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl); 
CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr);

#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)

class comm_link : public curi::plugins::comms {
public:
	enum enumStopBitsType { oneStopBit = 0, onePointFiveStopBit =1, twoStopBit =2};
	enum enumParityType { noneParity = 0, oddParity=1, evenParity =2, markParity=3,spaceParity =4};
	void printfDEBUG(char *stringInfo) { if (this->printDebugInfo) printf("%s",stringInfo);}
typedef struct __commPortStType
{
	unsigned long baudRate;
	unsigned char dataByteSize;
	enumParityType		parity;
	enumStopBitsType	stopBits;
	short portNumber;
	std::string portPathString;

}commPortStType;

struct timeval {
	long tv_sec; // seconds
	long tv_use; // and microseconds
};
private:
	curi::plugins::comms_controller& m_ctrl;
	std::string m_termString;
	std::string toolIDString;
	bool usingRDPProtocol;
	bool usingP849Protocol;
	bool usingLowerCase;
	bool specialDeltaCastleQueryCmd;
	bool printDebugInfo;
	DWORD queryTimeoutVal_ms;
	DWORD charTimeoutVal_ms;
private:
	int portChannelID;
	unsigned long myLastError;
	unsigned long dwBytesRead;
	unsigned long dwBytesWritten;
	commPortStType localPortSettings;
#if (defined(WIN32) || defined(_WINDOWS))
	COMMTIMEOUTS timeOUTpars;
	HANDLE hSerial;
	HANDLE hReadEvent;
	OVERLAPPED ovRead; // NOT USED
	OVERLAPPED ovWrite;  // NOT USED
#else
        struct termio myTdes;
#endif
public:
	comm_link(curi::plugins::comms_controller& ctrl);
        ~comm_link(){
#if (defined(WIN32) || defined(_WINDOWS))
#else
              close(portChannelID);
#endif
              };
	
	// Overloaded curi::plugins::comms class functions.
	bool initComms(void);
	bool clearComms(bool fullClear);
	bool settingUpdated(const std::string& token);

	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsQuery(const std::string& command, std::string& reply);

	bool directCommand(const std::string& command, long& reply);
	bool directCommand(const std::string& command, unsigned char& reply);
public:
	virtual std::string convertFromIntToStdStr(int value)
	{
		char buffer[128];
		sprintf(buffer,"%d",value);
		{
			std::string myStdStr = buffer;
			return (myStdStr);
		}
	}

	virtual std::string setToolIDstr(std::string valueStr)
	{
		toolIDString = valueStr;
		return (toolIDString);
	};
	std::string getToolIDstr(void)
	{
		return (toolIDString);
	};
};

#if (defined(WIN32) || defined(_WINDOWS))
#else
	void sleep_us(unsigned int nusecs)
	{
		struct timeval tval;
		tval.tv_sec = nusecs / 1000000;
		tval.tv_usec = nusecs % 1000000;
		select(0,NULL,NULL,NULL,&tval);
	}
#endif
comm_link::comm_link(curi::plugins::comms_controller& ctrl) : m_ctrl(ctrl) 
{
	myLastError = 0;
	dwBytesRead =0;
	dwBytesWritten=0;
	usingRDPProtocol = false;
	usingP849Protocol=false;
	//toolType= MT9510tool;
#if (defined(WIN32) || defined(_WINDOWS))
	hReadEvent=NULL;
	hSerial = NULL;
	memset(&ovRead,0,sizeof(ovRead));
	memset(&ovWrite,0,sizeof(ovWrite));
#endif
}


CMOS_CURI_REGISTER_COMMS curi_register_communications(curi::plugins::comms_controller& ctrl)
{
	comm_link *cLink = new comm_link(ctrl);

	return cLink;
}

CMOS_CURI_CLEAR_COMMS curi_clear_communications(curi::plugins::comms* commPtr)
{
	if (commPtr == NULL) return false;
	comm_link *cPtr = (comm_link *)(commPtr);
	delete cPtr;

	return true;
}


bool comm_link::initComms(void)
{
#if (defined(WIN32) || defined(_WINDOWS))
	DCB dcb;
#endif
	char buffer[128]; 
	std::string value;

	this->printDebugInfo = false;
	localPortSettings.baudRate = 9600;
	localPortSettings.dataByteSize = 8;
	localPortSettings.stopBits = oneStopBit;
	localPortSettings.parity = noneParity;
	localPortSettings.portNumber = 1;
	queryTimeoutVal_ms = 10*200; // 30 seconds
	charTimeoutVal_ms = 500; // 300 ms

	m_ctrl.getS("PrintDebugInfo",value);
	if(value.length() > 0)
	{
		sprintf(buffer,"\nPrintDebugInfo:%s.",value.c_str());
		if(value.compare("true")==0 ||value.compare("TRUE")==0)
			this->printDebugInfo = true;
		
	}

	sprintf(buffer,"\nCOM:%d",	localPortSettings.portNumber );
	printfDEBUG(buffer);

	m_ctrl.getS("Termination", value);
	if(value.length() > 0)
	{
		sprintf(buffer,"\nTERMINATION:%s.",value.c_str());
		printfDEBUG(buffer);
	}
	
	m_ctrl.getS("BaudValue", value);
	if(value.length() > 0)
	{
		sprintf(buffer,"\nBaud:%s.",value.c_str());
		printfDEBUG(buffer);

		if(value == convertFromIntToStdStr(9600))
			localPortSettings.baudRate = ((unsigned long) 9600);
		else 
		if(value == convertFromIntToStdStr(4800))
			localPortSettings.baudRate = ((unsigned long) 4800);
		else 
		if(value == convertFromIntToStdStr(2400))
			localPortSettings.baudRate = ((unsigned long) 2400);
	}
	m_ctrl.getS("Port", value);
	if(value.length() > 0)
	{	
		sprintf(buffer,"\nPortID:%s.",value.c_str());
		printfDEBUG(buffer);
		localPortSettings.portNumber = atoi(value.c_str());
		if(value == convertFromIntToStdStr(1))
			localPortSettings.portNumber = ((unsigned long) 1);
		else 
		if(value == convertFromIntToStdStr(2))
			localPortSettings.portNumber = ((unsigned long) 2);
		else 
		if(value == convertFromIntToStdStr(3))
			localPortSettings.portNumber = ((unsigned long) 3);
		else 
		if(value == convertFromIntToStdStr(4))
			localPortSettings.portNumber = ((unsigned long) 4);
	}

	m_ctrl.getS("DataBit", value);
	if(value.length() > 0)
	{	
		sprintf(buffer,"\nDataBit:%s.",value.c_str());
		printfDEBUG(buffer);

		localPortSettings.dataByteSize = atoi(value.c_str());
		if(value == convertFromIntToStdStr(8))
			localPortSettings.dataByteSize = ((unsigned long) 8);
		else 
		if(value.c_str() == convertFromIntToStdStr(7))
			localPortSettings.dataByteSize = ((unsigned long) 7);
		else 
		if(value.c_str() == convertFromIntToStdStr(6))
			localPortSettings.dataByteSize = ((unsigned long) 6);
		else 
		if(value.c_str() == convertFromIntToStdStr(5))
			localPortSettings.dataByteSize = ((unsigned long) 5);
	}

	m_ctrl.getS("Handler",value);
	setToolIDstr(value);

	m_ctrl.getS("StopBit", value);
	if(value.length() > 0)
	{
		if(value.c_str() == std::string("ONE"))
			localPortSettings.stopBits = oneStopBit;
		else 
		if(value.c_str() == std::string("ONEPOINTFIVE"))
			localPortSettings.stopBits = onePointFiveStopBit;
		else 
		if(value.c_str() == std::string("TWO"))
			localPortSettings.stopBits = twoStopBit;
		else 
			localPortSettings.stopBits = oneStopBit;
	}

	this->usingLowerCase = false;
	m_ctrl.getS("UsingLowerCase",value);
	if(value.length() > 0)
	{	sprintf(buffer,"\n UsingLowerCase:%s.",value.c_str());
		printfDEBUG(buffer);
		if(value.c_str() == std::string("TRUE")||value.c_str() == std::string("true"))
		{	this->usingLowerCase = true;
		}
	}

	m_ctrl.getS("Protocol",value);
	this->usingRDPProtocol = true;
	if(value.length() > 0)
	{
		sprintf(buffer,"\nHandler4:%s.",value.c_str());
		printfDEBUG(buffer);

		if(value.c_str() == std::string("RDP"))
		{
			this->usingRDPProtocol = true;
			sprintf(buffer,"\nRDP is TRUE.:%s.",value.c_str());
			printfDEBUG(buffer);

		}
		else
		{
			this->usingRDPProtocol = false;
		}

		if(value.compare("P849") == 0 )
		{
			this->usingP849Protocol = true;
		}
		else
			this->usingP849Protocol = false;
	}
	m_ctrl.getS("Parity", value);
	if(value.length() > 0)
	{
		sprintf(buffer,"\nParity:%s.",value.c_str());
		printfDEBUG(buffer);
	}
	if(value.length() > 0)
	{
		if(value.c_str() == std::string("NONE"))
			localPortSettings.parity = noneParity;
		else 
		if(value.c_str() == std::string("ODD"))
			localPortSettings.parity = oddParity;
		else 
		if(value.c_str() == std::string("EVEN"))
			localPortSettings.parity = evenParity;
		else 
		if(value.c_str() == std::string("MARK"))
			localPortSettings.parity = markParity;
		else 
		if(value.c_str() == std::string("SPACE"))
			localPortSettings.parity = spaceParity;
		else
			localPortSettings.parity = noneParity;
	}
		sprintf(buffer,"\nParity:%d.",localPortSettings.parity );
		printfDEBUG(buffer);
#if (defined(WIN32) || defined(_WINDOWS))
	sprintf(buffer,"COM%d",localPortSettings.portNumber);
	hSerial = CreateFile(buffer,
			GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_NO_BUFFERING,NULL);

	if(hSerial == INVALID_HANDLE_VALUE)
	{	myLastError=GetLastError();
	printf("\nERROR:initComms. Error Code is %d.\n",myLastError);
		Sleep(30000);
		exit(1);
		return false;
	}

	memset (&dcb,0,sizeof(dcb));
	dcb.DCBlength=sizeof(dcb);
	if(!GetCommState(hSerial,&dcb))
		return false;
	dcb.BaudRate =	localPortSettings.baudRate ;
	dcb.ByteSize =	localPortSettings.dataByteSize;
	dcb.StopBits =	localPortSettings.stopBits;
	dcb.Parity =	localPortSettings.parity;

	if(!SetCommState(hSerial,&dcb))
	{
		myLastError=GetLastError();
		return false;
	}

	if(!GetCommTimeouts(hSerial,&timeOUTpars ))
	{	myLastError=GetLastError();
		return false;
	}
	else 
	{	timeOUTpars.ReadIntervalTimeout= MAXDWORD;
		timeOUTpars.ReadTotalTimeoutConstant = 0; 
		timeOUTpars.ReadTotalTimeoutMultiplier = 0;
		if(!SetCommTimeouts(hSerial,&timeOUTpars ))
		{
			myLastError=GetLastError();
			return false;
		}
	}

	hReadEvent = CreateEvent(NULL,TRUE,FALSE,"RxEvent");
	ovRead.hEvent = hReadEvent;	
#else
// LINUX  PORTIONS
    int valueIOCTL;
	char bufPath[128];
	m_ctrl.getS("Port", value);
	if(value.length() > 0)
	{	
		localPortSettings.portPathString=value;
	}
    sprintf(bufPath,"%s",localPortSettings.portPathString.c_str());
	sprintf(buffer,"BUf   fPath:::%s.\n",bufPath);
	printfDEBUG(buffer);  
	
        if ((portChannelID = open(bufPath,  // localPortSettings.portPathString.c_str(), 
			O_RDWR| O_NOCTTY | O_NDELAY))==-1)   /* If this device can be opened  */
	{					         /* then there is no test program */
	    printf("\nFAILED TO OPEN PORT %d.\n",portChannelID);  /* running on the tester => FAIL */
		return 0;
	}
        // fcntl(portChannelID, F_SETFL, FNDELAY);
    fcntl(portChannelID, F_SETFL, 0);

    unsigned int linuxBaudRate=B9600;	
    unsigned int linuxDataSize=CS8;
    unsigned int linuxStopBits=0;
       
    if(localPortSettings.stopBits == twoStopBit)
		linuxStopBits = CSTOPB;
	switch (localPortSettings.dataByteSize)
	{
		case 5:
			linuxDataSize = CS5;
			break;
		case 6:
			linuxDataSize = CS6;
			break;
		case 7:
			linuxDataSize = CS7;
			break;
		case 8:
			linuxDataSize = CS8;
			break;
		default:
			linuxDataSize = CS8;
			break;
	}

	switch (localPortSettings.baudRate)
	{
		case 9600:
			linuxBaudRate = B9600;
			break;
		case 4800:
			linuxBaudRate = B4800;
			break;
		case 2400:
			linuxBaudRate = B2400;
			break;
		default:
			linuxBaudRate = B9600;
			break;
	}
    
    if((valueIOCTL=ioctl(portChannelID,TCGETA, &myTdes)) < 0)
    {
        printf("Can not get port settings.\n");
        printf("IOCTL value(%d) path(%s).\n",valueIOCTL,bufPath);
        close(portChannelID);
        return(0);
    }
	
	linuxBaudRate = B9600;
	linuxDataSize = CS8;
        linuxStopBits = CSTOPB;

    myTdes.c_cflag = 0;	myTdes.c_cflag =linuxBaudRate|linuxDataSize|linuxStopBits|CREAD|CLOCAL;
    myTdes.c_lflag = 0; myTdes.c_oflag = 0;
    myTdes.c_iflag = IGNPAR|ICRNL;
	{if(this->printDebugInfo) printf("\n BAUD %d Size %d Stop %d\n",linuxBaudRate,linuxDataSize,linuxStopBits);}
	{if(this->printDebugInfo) printf("\n BAUD %d Size %d Stop %d\n",B9600,CS8,linuxStopBits);}
 //  myTdes.c_cflag &= (~ISIG);
    // myTdes.c_cflag &= (~CRTSCTS); // to return control immediately during the read command
 // myTdes.c_lflag &= ~(ICANON|ECHO|ECHOE|ISIG); // disable canonical input 
	// myTdes.c_lflag &=  (~ECHO); //Enable echoing of input characters
	myTdes.c_cc[VMIN] = 0;  // specifies the minimum number of characters to read
	//	myTdes.c_cc[VTIME] = 0; // specifies the amount of time to wait for incoming characters in tenths of seconds
	myTdes.c_cc[VTIME] = 1; // charTimeoutVal_ms/100; // specifies the amount of time to wait for incoming characters in tenths of seconds

    if ((ioctl(portChannelID, TCSETA, &myTdes)) < 0)
    {			  
        printf("Could not Set portChannelID port settings\n");
        close(portChannelID);
        return 0;
    }
#endif
	return true;
}

bool comm_link::clearComms(bool fullClear)
{
	return true;
}

bool comm_link::settingUpdated(const std::string& token)
{
	// if (_STRNICMP_("termination", token.c_str()) == 0) return m_ctrl.getS("Termination", m_termString);
	if (_STRNICMP_("BaudValue", token.c_str()) == 0) return m_ctrl.getS("BaudValue", m_termString);
	if (_STRNICMP_("Port", token.c_str()) == 0) return m_ctrl.getS("Port", m_termString);
	if (_STRNICMP_("DataBit", token.c_str()) == 0) return m_ctrl.getS("DataBit", m_termString);
	if (_STRNICMP_("Parity", token.c_str()) == 0) return m_ctrl.getS("Parity", m_termString);
	if (_STRNICMP_("StopBit", token.c_str()) == 0) return m_ctrl.getS("StopBit", m_termString);

	return true;
}

bool comm_link::directCommand(const std::string& command, long& reply)
{
	bool ok = false;

	if   (_STRNICMP_("SERIAL_POLL", command.c_str()) == 0) {
		reply = 0x41;
		ok=true;
	}

	return ok;
}

bool comm_link::directCommand(const std::string& command, unsigned char& reply)
{
	bool ok = true;

	if   (_STRNICMP_("DIRECT_RSP", command.c_str()) == 0) {
		reply = 0x41;
	}
	else ok = false;

	return ok;
}

bool comm_link::commsRead(std::string& reply)
{
	bool result=false;
	char buffer[1024*8];
	unsigned long lengthLimit=1024*8;
	unsigned long* pBytesRead,localBytesRead;
	pBytesRead = &localBytesRead;
	DWORD  dwBytesRead = 0;
	int intResult;
	memset(buffer,0,sizeof(char)*lengthLimit);
	{if(this->printDebugInfo) printf("DOING READ commsRead.\n");}
#if (defined(WIN32) || defined(_WINDOWS))
	intResult= (ReadFile(hSerial, buffer,lengthLimit,&dwBytesRead, NULL));
	{if(this->printDebugInfo) printf("DOING READ2:%s.\n",buffer);}
#else // Reads all inside the buffer
	char* bufptr; bufptr = buffer;
    while((intResult=
			read(portChannelID,bufptr,buffer+sizeof(buffer)-bufptr-1)) > 0)
	  {
		{if(this->printDebugInfo) printf("LENGTHww: %d :: %s %d.\n",intResult,buffer,(char)buffer[0]);}
	    bufptr +=intResult; }
	dwBytesRead = (unsigned long)(bufptr-buffer-1);
	if(bufptr>buffer)
                intResult = 1;
        else 
		intResult = 0;
#endif

	*pBytesRead = (unsigned long) dwBytesRead ;
	if(intResult !=0 && *pBytesRead <= lengthLimit)
		result=true;
	if(buffer[0] < ' ')
	    {if(printDebugInfo) printf(" CHAR %d %ld.\n",buffer[0], (DWORD) dwBytesRead);
		if(printDebugInfo) printf("String %s.\n",buffer);
		}
    else 
	    {if(printDebugInfo) printf("String %s.\n",buffer);}

	if(result == true)
	{
		std::string localStdString = buffer;
		reply = localStdString;
	}
	return result;
}

bool comm_link::commsWrite(const std::string& command)
{
	bool ok = false;
	char *buffer; 
	unsigned int lengthLimit;
	unsigned long dwBytesWritten;
	int intResult;
	std::string reply;

	{if(this->printDebugInfo) printf("DOING READ commsWrite %s.\n",command.c_str());}
	if(this->usingRDPProtocol || usingP849Protocol )
	{ // need to purge any unexpected messages before any write
		std::string inputMesg;
		//while(commsRead(inputMesg));
	}
	buffer = (char*) malloc(sizeof(char)* command.length()+10) ;
	if(buffer != NULL)
	{
		if(usingRDPProtocol || usingP849Protocol)
		{
			sprintf(buffer,"%c",CHAR_ENQ);
			lengthLimit = 1;
#if (defined(WIN32) || defined(_WINDOWS))
		intResult=WriteFile(hSerial,buffer,lengthLimit, &dwBytesWritten, &ovWrite);
#else
		intResult=write(portChannelID,buffer,lengthLimit);
                dwBytesWritten = intResult;
		{if(this->printDebugInfo) printf("write %s result %d.\n",buffer,intResult);}
#endif
		    if(!(intResult != 0 && dwBytesWritten >= lengthLimit)) // check for Write results
				return false;
			else
			{
				short loopCount=0;
				ok=false;
				while(loopCount++ < 5 && ok ==false)
				{
#if (defined(WIN32) || defined(_WINDOWS))
					Sleep(100);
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
			sprintf(buffer,"%s",command.c_str());

		int commandLen = (int)command.length();
		if(buffer[0] == CHAR_STX) commandLen = commandLen + 2;
		if(commandLen > 0 && this->usingLowerCase == true)
		{	for(int i=0; i < commandLen;i++)
				if(buffer[i] > 0x15)
					buffer[i]=tolower(buffer[i]);
		}

		lengthLimit = (unsigned int)command.length();
		if(usingRDPProtocol || usingP849Protocol)
			lengthLimit= lengthLimit +2; // 2 extra characters
		{if(this->printDebugInfo) printf("TO WRITE : %s.\n",buffer);}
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
			{if(this->printDebugInfo) printf("commsWrite %s.\n",buffer);}
	}
	return ok;
}


bool comm_link::commsQuery(const std::string& command, std::string& reply)
{	// NOTE: More work to do : I need to add a timeout for this QUERY
	BOOL okTimeOUTS = false;
	bool ok = false;
	char *buffer; char bufferCopy[100];
	buffer = bufferCopy;
	int intResult;
	int loopCnt=0;
	unsigned int lengthLimit;
	std::string replyForEnq;

	{if(this->printDebugInfo) printf(" DOING READ commsQuery %s.\n",command.c_str());}
	if((int)command.length() > 0) // in this special case there is no real QUERY but a general RDP read command
		ok = commsWrite(command);
	else
		ok = true;
	if (!ok) 
		return false;
	if(usingRDPProtocol )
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
		if(usingRDPProtocol)
		{
			sprintf(buffer,"%s",replyForText.c_str()); 
			buffer= &(buffer[1]);  //removing Header
			int count=0; 
			while(count<(int)replyForText.length())
			{ 
				if ( buffer[count] == CHAR_ETX) 
					buffer[count]=0x00;
				count++;
			}
		}
		else
			sprintf(buffer,"%s",replyForText.c_str()); 
	}

	std::string ProcessedString(buffer);
	reply = ProcessedString;
	return (bool) ok;
}
