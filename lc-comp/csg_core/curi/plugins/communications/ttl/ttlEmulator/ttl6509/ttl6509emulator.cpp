#include <stdio.h>
#include <string.h>
#include "NIDAQmx.h"


static char g_szErrorBuffer[2002];


void SetNonDAQError(const char* szErrorMsgPrefixFormat, const char* arg1 = 0, const char* arg2 = 0)
{
	strcpy(g_szErrorBuffer, "ERROR");

	if(szErrorMsgPrefixFormat  &&  *szErrorMsgPrefixFormat)
	{
		g_szErrorBuffer[5] = ':';
		g_szErrorBuffer[6] = ' ';
		g_szErrorBuffer[7] = '\0';

		if(arg1  &&  *arg1)
		{
			if(arg2  &&  *arg2)
				sprintf(g_szErrorBuffer + 7, szErrorMsgPrefixFormat, arg1, arg2);
			else
				sprintf(g_szErrorBuffer + 7, szErrorMsgPrefixFormat, arg1);
		}
		else
			strcpy(g_szErrorBuffer + 7, szErrorMsgPrefixFormat);
	}

	int len = (int)strlen(g_szErrorBuffer);
	g_szErrorBuffer[len] = ':';
	g_szErrorBuffer[++len] = ' ';
	g_szErrorBuffer[++len] = '\0';
}


bool ProcessDAQ(int result, const char* szErrorMsgPrefixFormat, const char* arg1 = 0, const char* arg2 = 0)
{
	if(result < 0)
	{
		SetNonDAQError(szErrorMsgPrefixFormat, arg1, arg2);

		int len = (int)strlen(g_szErrorBuffer);
		DAQmxGetExtendedErrorInfo( g_szErrorBuffer + len,   2000 - len );

		return false;
	}

	return true;
}


const char* GetLastDAQmxError()
{
	return g_szErrorBuffer;
}


void OutputError()
{
	fprintf(stderr, "\n%s\n", g_szErrorBuffer);
}


const TaskHandle  INVALID_TASK = (TaskHandle)(-1);


int StartTTLHandler();

int main(int argc, char *argv[])
{
	char szBuffer[200];
	DAQmxGetDevProductType("Dev1", szBuffer, 200);
	if(0 == strstr(szBuffer, "6509"))
	{
		printf("This emulator supports only NI 6509 card\n");
		return -1;
	}
	else
		printf("TTL Emulator: \"%s\" board detected.\n", szBuffer);

	DAQmxResetDevice("Dev1");

	if(0 > StartTTLHandler())
	{
		printf("\n\nEmulator stopped.");
		return -1;
	}

	return 0;
}
