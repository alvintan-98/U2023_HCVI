//-----------------------------------------------------------------------------
//
//  Workfile:       ConLogger.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           10/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Console logger
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           10/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "ConLogger.h"
#include "HostAPI.h"
#include <iostream>

using namespace cgem;

ConLogger::ConLogger(const char* pszLogFileName) : Logger()
{
    assert(pszLogFileName != NULL);

    //this is a temporary solution, we will remove it later
    if((m_hLogFile = fopen(pszLogFileName, "wr")) == NULL)
    {
        CGEMErr err("Unable to open a log file");
        throw(err);
    }
}


ConLogger::~ConLogger()
{
    //this is a temporary solution, we will remove it later
    fclose(m_hLogFile);
}


bool ConLogger::output(prm& logData)
{
    //this is a temporary solution, we will remove it later
    std::string sLogMsg;
    
    format(sLogMsg, "%s %s %s %s\r\n", logData.szDateTime, 
        logData.sFrom.c_str(), (char*)Logger::getLogTypeDesc(logData.type),
        logData.sMsg.c_str());

    fwrite(sLogMsg.c_str(), sizeof(char) , sLogMsg.size(), m_hLogFile);
    fflush(m_hLogFile);

	selectColor(logData.type);

    std::cout << sLogMsg;

	selectColor(Info);

    return true;
}

void ConLogger::setOutputColor(long lColorAttrib)
{
#ifdef WIN32
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 
		(WORD)lColorAttrib);	
#endif
}
	
void ConLogger::selectColor(LogType lt)
{
#ifdef WIN32
	switch(lt)
	{
	case Info:
		setOutputColor(FOREGROUND_GREEN | 
					   FOREGROUND_BLUE | 
					   FOREGROUND_RED);
		break;
	case Warning:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_RED | 
					   FOREGROUND_GREEN);
		break;
	case PrgError:
	case OtherError:
	case SysError:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_RED);
		break;

	case DiagL01:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_GREEN);
		break;

	case DiagL05:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_BLUE | 
					   FOREGROUND_GREEN | 
					   FOREGROUND_RED);
		break;

    case DiagL06:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_BLUE | 
					   FOREGROUND_GREEN);
		break;
	
    case DiagL07:
		setOutputColor(FOREGROUND_INTENSITY | 
					   FOREGROUND_BLUE | 
					   FOREGROUND_RED);
		break;

	}
#endif
}
