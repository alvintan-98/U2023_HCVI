#pragma once

typedef struct MessageReplyTable { 
		char receivedMessage[300];
		char replyForThisMessage[300];
		char statusLabelForThisMessage[300];

		short replyType;
}MessageReplyTable;

typedef map<std::string,std::string> StringMapList;
typedef list<std::string> StringList;

class CGeneralParameters
{
public:
		bool newLineOfInfo;
		bool set_newLineOfInfo(bool bolVar) { newLineOfInfo=bolVar; return(bolVar);}
		bool get_newLineOfInfo(void) {return(newLineOfInfo);}
public:
	enum enumStopBitsType { oneStopBit = 0, onePointFiveStopBit =1, twoStopBit =2};
	enum enumParityType { noneParity = 0, oddParity=1, evenParity =2, markParity=3,spaceParity =4};
typedef struct __GPIB_Pars { 
	int boardID; 
	int pad;
	int sad; 
	int tmo;
	int eot; 
	int eos;
}GPIB_Pars;
typedef struct __RS232_Pars { 
	unsigned long baudRate;
	unsigned char dataByteSize;
	enumParityType		parity;
	enumStopBitsType	stopBits;
	short portNumber;
	std::string portPathString;
}RS232_Pars;

	bool stopIT;
	bool STO_request;
	bool AutoStartOnOff;
	bool EOW_request;
	bool forcedStateRequest;
	bool forcedReplyRequest;
	std::string forcedStateRequestString;
	std::string forcedReplyRequestString;
	bool threadRunning;
	HWND main_hWnd;
	StringList currentIncomingMessage;
	std::string lastStatusIncomingMessage; // [STRING_LEN1];
	std::string equipmentType;
	std::string equipmentName;
	std::string currentState;
	bool debugFlag;
	std::string equipmentDevice;
	char terminationString[STRING_LEN1];

	StringList localIncomingMesgMapList;
	StringList localIncomingMesgStringList;

	int lenOftableForMessages;
	GPIB_Pars myGPIB_Parameters;
	RS232_Pars myRS232_Parameters;
public:
	CGeneralParameters(void);
	~CGeneralParameters(void);

	std::string convertFromIntToStdStr(int value)
	{
		char buffer[128];
		sprintf(buffer,"%d",value);
		{
			std::string myStdStr = buffer;
			return (myStdStr);
		}
	}
};
