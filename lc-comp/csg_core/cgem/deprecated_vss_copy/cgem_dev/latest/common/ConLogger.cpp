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
#include <iostream>


ConLogger::ConLogger() : Logger()
{

}


ConLogger::~ConLogger()
{

}


bool ConLogger::output(prm& logData)
{
	selectColor(logData.type);

    std::cout << logData.szDateTime << " " 
		      << logData.sFrom << " " 
			  << Logger::getLogTypeDesc(logData.type) << " "
			  << logData.sMsg << std::endl;

	selectColor(Info);

    return true;
}

void ConLogger::setOutputColor(unsigned long ulColorAttrib)
{
#ifdef WIN32
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 
		(WORD)ulColorAttrib);	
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

    case DiagL04:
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
                       FOREGROUND_RED | 
					   FOREGROUND_BLUE);
		break;
	}
#endif
}
