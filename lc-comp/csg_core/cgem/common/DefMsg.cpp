//-----------------------------------------------------------------------------
//
//  Workfile:       DefMsg.h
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
//  Description:    Default primary SECS messages processing functions 
//					implementation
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

#include "DefMsg.h"
#include <sys/timeb.h>
#include <ctime>
#include <sys/time.h>

bool ProcessS1F1(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    if(recvMsg.hdr.W)
    {
        sendMsg.data.SetFirstValue(SEMI_L, NULL, 0);
    }

    return bRet;
}

bool ProcessS1F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;

    
    //receive message
    recvMsg.data.GetFirstValue(SEMI_L, NULL);

    char MDLN[7] = {0};
    char SOFTREV[7] = {0};
    recvMsg.data.GetNextValue(SEMI_A, MDLN);
    recvMsg.data.GetNextValue(SEMI_A, SOFTREV);


    //send message
    if(recvMsg.hdr.W)
    {
        sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);

        SECS_BYTE COMMACK = 0;
        sendMsg.data.SetNextValue(SEMI_B, &COMMACK, 1);
        sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
    }

    return bRet;
}

bool ProcessS2F17(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;

    //receive message
    
    //this message has no data items
    
    //send message
    if(recvMsg.hdr.W)
    {
        time_t currentTime;
        struct timeval currentTimeval;

        // Get the current time in seconds since the epoch
        time(&currentTime);

        // Convert the time to a local time representation
        struct tm* localTime = localtime(&currentTime);

        // Get the current time with microsecond precision
        gettimeofday(&currentTimeval, NULL);

        char chDate[85];
        sprintf(chDate, "%04d%02d%02d%02d%02d%02d%02ld", 
            localTime->tm_year + 1900,
            localTime->tm_mon + 1,
            localTime->tm_mday,
            localTime->tm_hour,
            localTime->tm_min,
            localTime->tm_sec,
            currentTimeval.tv_usec / 1000);

        sendMsg.data.SetFirstValue(SEMI_A, &chDate, 16);
    }
   
    return bRet;
}

bool ProcessS5F1(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteAlarmReport* pAlarmReport = (NoteAlarmReport*)pvNotify;

    //receive message
    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        
        SECS_ALCD ALCD;
        recvMsg.data.GetNextValue(SEMI_B, &ALCD);

        SECS_ALID ALID;
        recvMsg.data.GetNextValue(SEMI_U4, &ALID);
       
        char ALTX[MAX_ALARM_TEXT_STR + 1];
        nCount = recvMsg.data.GetNextValue(SEMI_A, ALTX);
        ALTX[nCount] = '\0';
        
        //notify user
        if (pAlarmReport)
        {
            bool bSet = (ALCD & 0x80) ? true : false;
            pAlarmReport->notify(iHandle, bSet, ALCD, ALID, ALTX);
        }
        bRet = true;
    }

    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC5 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC5, 1);
    }
   
    return bRet;
}

bool ProcessS6F1 (int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
	//receive message
	//currently we do not process trace data send message

	//send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC6 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC6, 1);
    }

	return true;
}

bool ProcessS6F3(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteEventReport* pEventReport = (NoteEventReport*)pvNotify;

    //receive message

    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        
        SECS_U4 DATAID;
        recvMsg.data.GetNextValue(SEMI_U4, &DATAID);

        SECS_U4 CEID;
        recvMsg.data.GetNextValue(SEMI_U4, &CEID);

        CDataItem diRpt = recvMsg.data;
        diRpt.DeleteFirstDataItems(3);
        
        //notify user
        if (pEventReport)
        {
            pEventReport->notify(iHandle, true, CEID, DATAID, diRpt);
        }
        bRet = true;
    }

    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC6 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
   
    return bRet;
}

bool ProcessS6F9(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteEventReport* pEventReport = (NoteEventReport*)pvNotify;

    //receive message

    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
    if (nCount == 4)
    {
        SECS_B PFCD;
        recvMsg.data.GetNextValue(SEMI_B, &PFCD);

        SECS_U4 DATAID;
        recvMsg.data.GetNextValue(SEMI_U4, &DATAID);

        SECS_U4 CEID;
        recvMsg.data.GetNextValue(SEMI_U4, &CEID);

        CDataItem diRpt = recvMsg.data;
        diRpt.DeleteFirstDataItems(3);
        
        //notify user
        if (pEventReport)
        {
            pEventReport->notify(iHandle, false, CEID, DATAID, diRpt);
        }
        bRet = true;
    }

    
    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC6 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
  
    return bRet;
}

bool ProcessS6F11(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteEventReport* pEventReport = (NoteEventReport*)pvNotify;

    //receive message

    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        
        SECS_U4 DATAID;
        recvMsg.data.GetNextValue(SEMI_U4, &DATAID);

        SECS_U4 CEID;
        recvMsg.data.GetNextValue(SEMI_U4, &CEID);

        CDataItem diRpt = recvMsg.data;
        diRpt.DeleteFirstDataItems(3);
        
        //notify user
        if (pEventReport)
        {
            pEventReport->notify(iHandle, false, CEID, DATAID, diRpt);
        }
        bRet = true;
    }

    
    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC6 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
  
    return bRet;
}

bool ProcessS6F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteEventReport* pEventReport = (NoteEventReport*)pvNotify;

    //receive message

    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        
        SECS_U4 DATAID;
        recvMsg.data.GetNextValue(SEMI_U4, &DATAID);

        SECS_U4 CEID;
        recvMsg.data.GetNextValue(SEMI_U4, &CEID);

        CDataItem diRpt = recvMsg.data;
        diRpt.DeleteFirstDataItems(3);
        
        //notify user
        if (pEventReport)
        {
            pEventReport->notify(iHandle, true, CEID, DATAID, diRpt);
        }
        bRet = true;
    }

    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC6 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
   
    return bRet;
}

bool ProcessS9F1(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;

    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eUDN);
    }
    
    return bRet;
}
bool ProcessS9F3(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eUSN);
    }

    return bRet;
}
bool ProcessS9F5(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eUFN);
    }

    return bRet;
}
bool ProcessS9F7(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eIDN);
    }

    return bRet;
}
bool ProcessS9F9(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eTTN);
    }

    return bRet;
}
bool ProcessS9F11(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eDLN);
    }

    return bRet;
}
bool ProcessS9F13(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = true;
    
    NoteS9Error* pS9Error = (NoteS9Error*)pvNotify;
    //notify user
    if (pS9Error)
    {
        pS9Error->notify(iHandle, eCTN);
    }

    return bRet;
}
bool ProcessS10F1(int iHandle, ASMsg& recvMsg, ASMsg& sendMsg, void* pvNotify)
{
    bool bRet = false;

    NoteTerminalMsg* pTerminalMsg = (NoteTerminalMsg*)pvNotify;

    //receive message

    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        SECS_B TID;
        recvMsg.data.GetNextValue(SEMI_B, &TID);
		// hardcode MAX_TERMINAL_TEXT value  to 160
        char szText[160 + 1] = {0};
        
        if (recvMsg.data.GetNextDataCount() <= 160)
        {
            recvMsg.data.GetNextValue(SEMI_A, szText);

            //notify user
            if (pTerminalMsg)
            {
                pTerminalMsg->notify(iHandle, szText);
            }
            bRet = true;
        }
    }

    //send message
    if(recvMsg.hdr.W)
    {
        SECS_BYTE ACKC10 = 0;
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC10, 1);
    }

    return bRet;
}

