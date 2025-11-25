#pragma once
#include "stdafx.h"
// #include "termio.h"

#define DEBUG_INFO (true)
#define CHAR_ENQ (0x05)
#define CHAR_ACK (0x06)
#define CHAR_STX (0x02)
#define CHAR_ETX (0x03)
#define CHAR_NAK (0x0F)

class genericRS232driver
{
public:
		DCB dcb;
	enum enumStopBitsType { oneStopBit = 0, onePointFiveStopBit =1, twoStopBit =2};
	enum enumParityType { noneParity = 0, oddParity=1, evenParity =2, markParity=3,spaceParity =4};
	void printfDEBUG(char *stringInfo) { if (DEBUG_INFO) printf("%s",stringInfo);}

	typedef struct __commPortStType
	{
		unsigned long baudRate;
		unsigned char dataByteSize;
		enumParityType		parity;
		enumStopBitsType	stopBits;
		short portNumber;

	}commPortStType;

private:
	commPortStType localPortSettings;
	HANDLE hSerial;
	OVERLAPPED ovRead; // NOT USED
	OVERLAPPED ovWrite;  // NOT USED
	COMMTIMEOUTS timeOUTpars;

	bool usingMT9510tool;
	int portChannelID;
	unsigned long myLastError;
	unsigned long dwBytesRead;
	unsigned long dwBytesWritten;

public:
	genericRS232driver(void);
	int genericRS232driver::initComms(void);
	bool commsQuery(const std::string& command, std::string& reply);
	bool commsRead(std::string& reply);
	bool commsWrite(const std::string& command);
	bool commsDirectWrite(const std::string& command);
	int setMyCommSettings(commPortStType myPortSettings);

	~genericRS232driver(void){ CloseHandle(this->hSerial);};
};
