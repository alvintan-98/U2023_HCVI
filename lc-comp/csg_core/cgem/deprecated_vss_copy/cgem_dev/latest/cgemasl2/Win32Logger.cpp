//-----------------------------------------------------------------------------
//
//  Workfile:       Win32Logger.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           12/7/2004
//
//  Author:         Armen Margaryan
//
//  Description:    
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/7/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "stdafx.h"
#include "Win32Logger.h"
#include "WndMsg.h"
#include "CGEMErr.h"

Win32Logger::Win32Logger() : Logger()
{
    m_hwnd = NULL;
    m_bClosing = false;
     
    
    //this is a temporary solution, we will remove it later
    if((m_hLogFile = fopen( "cgem.log", "wr" )) == NULL)
    {
        CGEMErr err("Unable to open cgem.log file for read/write");
        throw(err);
    }
}

Win32Logger::~Win32Logger()
{
    //this is a temporary solution, we will remove it later
    fclose(m_hLogFile);
}

bool Win32Logger::output(prm& logData)
{
    bool bRet = false;
    if (IsWindow(m_hwnd) && !m_bClosing)
    {
      
        //this is a temporary solution, we will remove it later
        std::string sErrMsg;
        
        format(sErrMsg, "%s %s %s %s \r\n", logData.szDateTime, 
            logData.sFrom.c_str(), (char*)Logger::getLogTypeDesc(logData.type),
            logData.sMsg.c_str());

        fwrite(sErrMsg.c_str(), sizeof(char) , sErrMsg.size(), m_hLogFile);
        fflush(m_hLogFile);
        

        //app's main wnd is responsible for object deletion
	    Logger::prm* pPrm = new Logger::prm;
	
		*pPrm = logData;
	    pPrm->pLogger = this;
        
        SendNotifyMessage(m_hwnd, WM_ADDTOLOG, (WPARAM)pPrm, NULL);
    }
	
    return bRet;
}