//-----------------------------------------------------------------------------
//
//  Workfile:       WxCustomLogger.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           31/3/2004
//
//  Author:         Armen Margaryan
//
//  Description:    WxCustomLogger class implements logger facilities for 
//					wxWidgets based GUI applications
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           31/3/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           12/11/2012
//  Author:         Hakob Nalbandyan
//  Comment:        Updated output() function to call postLogSMLMsg() function also
//                  Added postLogSMLMsg() function to support logging out in SML format
//
//-----------------------------------------------------------------------------

#include "stdwx.h"
#include "WxCustomLogger.h"
#include "fademoApp.h"

WxCustomLogger::WxCustomLogger() : Logger()
{
	m_pFrame = NULL;
    
    //this is a temporary solution, we will remove it later
    if((m_hLogFile = fopen( "fademo.log", "wr" )) == NULL)
    {
        throw("Unable to open a fademo.log file for read/write");
    }
}

WxCustomLogger::~WxCustomLogger()
{
    //this is a temporary solution, we will remove it later
    fclose(m_hLogFile);
}

bool WxCustomLogger::output(prm& logData)
{
	if(logData.szDateTime[0] != '\0')
		return postLogMsg(logData);
	else
		return postLogSMLMsg(logData);
}

bool WxCustomLogger::postLogMsg(prm& logData)
{
	//this will be deleted in the appropriate handler of wxFrame
	Logger::prm* pPrm = new Logger::prm;
	*pPrm = logData;
	pPrm->pLogger = this;
    
    fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
        //this is a temporary solution, we will remove it later
        std::string sErrMsg;
        
        format(sErrMsg, "%s %s %s %s \r\n", logData.szDateTime, 
            logData.sFrom.c_str(), (char*)Logger::getLogTypeDesc(logData.type),
            logData.sMsg.c_str());

        fwrite(sErrMsg.c_str(), sizeof(char) , sErrMsg.size(), m_hLogFile);
        fflush(m_hLogFile);

        WxMsg msg;
        msg.setID(wxMSG_UPDATE_LOG);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }

	return true;
}

bool WxCustomLogger::postLogSMLMsg(prm& logData)
{
	//this will be deleted in the appropriate handler of wxFrame
	Logger::prm* pPrm = new Logger::prm;
	*pPrm = logData;
	pPrm->pLogger = this;
    
    fademoFrame* pFrame = wxGetApp().getMainWnd();
    if (pFrame)
    {
		fwrite(pPrm->sMsg.c_str(), sizeof(char) , pPrm->sMsg.size(), m_hLogFile);
        fflush(m_hLogFile);

        wxString msgStr(pPrm->sMsg);
        msgStr.Replace("\n", "");
        msgStr.Replace("\r", "");
        pPrm->sMsg = (std::string)msgStr;

        WxMsg msg;
        msg.setID(wxMSG_UPDATE_LOG);
        msg.setData(pPrm);

        pFrame->addPendingMsg(msg);
    }
    else
    {
        delete pPrm;
    }

	return true;
}

