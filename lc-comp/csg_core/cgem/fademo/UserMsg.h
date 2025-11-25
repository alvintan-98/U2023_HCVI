#ifndef UserMsg_h_included
#define UserMsg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       UserMsg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           2/5/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Represents user-defined SECS and SML messages
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           2/5/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "HostCntl.h"
#include "EquipInfo.h"
#include "SECSHelper.h"

/**
* Represents user-defined SECS and SML messages
*/
class UserMsg  
{
public:
    
    /**
    * Structure used to pass process program download data
    * to the sender thread function
    */
    struct prmPPDown
    {
        HostCntl* pHostCntl;
        std::string sPPID;
        unsigned char* pPPBody;
        uint32 uiPPSize;
    };

    /**
    * Structure used to pass process program ID data
    * to the sender thread function
    */
    struct prmPPID
    {
        HostCntl* pHostCntl;
        std::string sPPID;
    };

    /**
    * Structure used to pass SML message
    * to the sender thread function
    */
    struct prmSML
    {
        HostCntl* pHostCntl;
        std::string sSMLMsg;
    };
    
    /**
    * Structure used to pass remote command in SML form
    * to the sender function
    */
    struct prmRCMD
    {
        HostCntl* pHostCntl;
        std::string sSMLMsg;
        std::string sRCMDName;
    };
    
    /**
    * Constructor
    */
	UserMsg();

    /**
    * Destructor
    */
	virtual ~UserMsg();
    
    static void secsOutputErr(Logger* pLogger, const ASMsg msgSend, 
        const char* sEquipDesc, smError err);
    
    static void secsOutputErrSML(Logger* pLogger, const char* pszSMLMessage, 
                 const char* sEquipDesc, smError err);
  
    static int secsInitialProcess(void* pvParam, Event* pEvent = NULL);
    static int secsPurgeSpool(void* pvParam, Event* pEvent = NULL);
    static int secsGetStates(void* pvParam, Event* pEvent = NULL);
    static int secsGetPPList(void* pvParam, Event* pEvent = NULL);
    static int secsDownloadPP(void* pvParam, Event* pEvent = NULL);
    static int secsUploadPP(void* pvParam, Event* pEvent = NULL);
    static int secsDeletePP(void* pvParam, Event* pEvent = NULL);
    static int secsSendSML(void* pvParam, Event* pEvent = NULL);
    static int secsRemoteCommandSML(void* pvParam, Event* pEvent = NULL);

};

#endif // #ifndef UserMsg_h_included
