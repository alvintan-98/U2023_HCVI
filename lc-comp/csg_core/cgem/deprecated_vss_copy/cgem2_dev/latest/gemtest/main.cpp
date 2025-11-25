//-----------------------------------------------------------------------------
//
//  Workfile:       main.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        27/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    Executes all scripts .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           27/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#define _WIN32_WINNT 0x0400

#include "HDrvMgr.h"
#include <cassert>
#include <iostream>

#include "TestCfgItem.h"
#include "TestCfg.h"
#include "Conlogger.h"
#include "scriptutils.h"
#include "ResCfgItem.h"
#include "ResCfg.h"
using namespace cgem;
using namespace amcl::mt;


/**
* Globals.
*/
const int   ERR_OK      = 0;
const int   ERR_EXCEP   = 1;

const char SCRIPT_DESC_BRIEF[] = "gt" ;

MultiCustomProc g_multiCustProc;
MultiLockParam g_multiLockParam;

TCHAR tchBuf[512];

struct DataSetParam
{
	char szDSName[MAX_DSNAME_STR];
	SECS_U4 uiChkPnt;
	FILE* pFileDS;
};
typedef std::map<SECS_U4, DataSetParam> U4ToDSParam;
U4ToDSParam mapDS;

struct ScriptIF
{
    const char* (*pfn_fahGetScriptVersion)(void);
    const char* (*pfn_fahGetScriptDescBrief)(void);
    const char* (*pfn_fahGetScriptDescFull)(void);
    bool (*pfn_fahRunScript)(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
		MultiCustomProc& multiCustProc, MultiLockParam& multiLockParam);
	
    ScriptIF()
    {   
        pfn_fahGetScriptVersion		= NULL;
        pfn_fahGetScriptDescBrief	= NULL;
        pfn_fahGetScriptDescFull	= NULL;
        pfn_fahRunScript			= NULL;
       
    }
};

struct ScriptParam
{
    HDrv* m_pDrv;
    const TestCfgItem* m_pTestCfg;
	Logger* m_pLog;
	ResCfgItem* m_pResCfg;
	ScriptParam()
    {
        m_pDrv		= NULL;
        m_pTestCfg	= NULL;
		m_pLog      = NULL;
		m_pResCfg   = NULL;
	 }

    ScriptParam(HDrv* pDrv,
        const TestCfgItem* pTestCfg, ResCfgItem* pResCfg, Logger* pLog,
		std::string& sEnvCfg)
    {
        m_pDrv		 = pDrv;
		m_pTestCfg	 = pTestCfg;
		m_pLog		 = pLog;
		m_pResCfg    = pResCfg;
	}
};

namespace facon
{
    const char szGemConfPath[]			   = "GEMTEST_CONF_PATH";

	const char  szDefaultConfigFile[]       =   "\\hcfg.xml"; 
	const char  szTestConfigFile[]          =   "\\testcfg.xml";
	const char  szResConfigFile[]			=   "\\rescfg.xml" ;

	const char szDSFile[]					=   "\\libxml2.dll";

    const char  szSCRIPT_IF_VERSION[]       = "fahGetScriptVersion";
    const char  szSCRIPT_IF_DESC_BRIEF[]    = "fahGetScriptDescBrief";
    const char  szSCRIPT_IF_DESC_FULL[]     = "fahGetScriptDescFull";
    const char  szSCRIPT_IF_RUN_SCRIPT[]    = "fahRunScript";
    const char  szSCRIPT_IF_PROC_MSG[]      = "fahProcMsg";

    const char  szSCRIPT_CUR_VERSION[]      = "1.0.0";
    
    const int   ERR_OK                      = 0;
    const int   ERR_EXCEP                   = 1;
    const int	ERR_INCORRECT_ARG_COUNT		= 2;
	const int   ERR_SCRIPT_IF_ERR           = 3;

    ConLogger   logger("gemtest.log");
}

/**
* Functions declarations.
*/
void cancelWait();
void prepareWait(unsigned int S, unsigned int F);
void releaseProcessFinishedSemaphore();


bool sendS1F13(HDrv& drv);
void sendS1F15(HDrv& drv);
void sendS6F23(HDrv& drv);
void sendS1F151(HDrv& drv);

void processS1F1(const SMsg& msgRecv, CDataItem& diSendData);
void processS1F13(const SMsg& msgRecv, CDataItem& diSendData);
void processS5F1(const SMsg& msgRecv, CDataItem& diSendData);
void processS6F11(const SMsg& msgRecv, CDataItem& diSendData);
bool processPrimary(const SMsg& msgRecv, CDataItem& diSendData);
void afterProcessPrimary(HDrv& drv, const SMsg& msgRecv);
void processAllPrimaries(HDrv& drv);
bool processOfflineAck(HDrv& drv);
bool isCustomProcRequired(const SMsg& msgRecv);

void* fnProcMsg(void* pvParam);
void* fnDefProcMsg(void* pvParam);
void defProc(HDrv& drv, const SMsg& msgRecv);

BOOL CtrlHandler(DWORD fdwCtrlType) ;
/**
* Functions definitions.
*/


void prepareWait(int S, int F)
{
	std::list<pairSF> lstSF;
	pairSF pSF;
	pSF.first = S;
	pSF.second = F;
	lstSF.push_back(pSF);
	
	DWORD dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc, 
		INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}
	std::list<pairSF>::iterator iter;
	pairSF waitSF;	
	for(iter = lstSF.begin(); iter != lstSF.end(); iter++)
	{
		waitSF.first = (*iter).first;
		waitSF.second = (*iter).second;
		g_multiCustProc.m_lstPairWaitSF.push_back(waitSF);
	}
	g_multiCustProc.m_enabled = true;
	ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
}
void releaseProcessFinishedSemaphore()
{
	memset(&g_multiLockParam.m_msgRecv, 0, sizeof(g_multiLockParam.m_msgRecv));	
	ReleaseSemaphore(g_multiLockParam.m_hSemProcessFinished, 1, NULL);
}
void cancelWait()
{	
	DWORD dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc, INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return;
	}
	if(g_multiCustProc.m_lstCustProcMsg.size())
	{
		g_multiCustProc.m_lstCustProcMsg.erase(g_multiCustProc.m_lstCustProcMsg.begin(),
			g_multiCustProc.m_lstCustProcMsg.end());
	}
	if(g_multiCustProc.m_lstPairWaitSF.size())
	{
		g_multiCustProc.m_lstPairWaitSF.erase(g_multiCustProc.m_lstPairWaitSF.begin(), 
			g_multiCustProc.m_lstPairWaitSF.end());
	}
	g_multiCustProc.m_enabled = false;
	ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
}
/**
* Sends S1F13 (Establish communications) and processes reply.
*/
bool sendS1F13(HDrv& drv)
{
    bool bRet = false;
	try
    {
        //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 13, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
            return bRet;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError,SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
            return bRet;
        }

        //Decode message
        SECS_B COMACK = 0;
        SECS_COUNT nCount = 0;
        char szMDLN[7] = {0};
        char szSOFTREV[7] = {0};

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        nCount = diRecv.GetFirstValue(SEMI_L, NULL);
        nCount = diRecv.GetNextValue(SEMI_B, &COMACK);
        nCount = diRecv.GetNextValue(SEMI_L);
        nCount = diRecv.GetNextValue(SEMI_A, szMDLN);
        nCount = diRecv.GetNextValue(SEMI_A, szSOFTREV);
            
		facon::logger.add(DiagL06, SCRIPT_DESC_BRIEF, 
			"MDLN: %s SOFTRev: %s", szMDLN, szSOFTREV) ;
        
		//Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"Drop primary failed: %s", getSMsgDesc(ret)) ;
            return bRet;
        }
		bRet = true;
        
    }
    catch(SECSError::SECS_error& SErr)
    {
        
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,
			"SECSII error: %s", SErr.ExDescription()) ;
    }
    catch(CGEMErr& GErr)
    {
        
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"GEM error: %s", GErr.what() ) ;
    }
    catch(...)
    {
        facon::logger.add(OtherError, SCRIPT_DESC_BRIEF, 
			"Unknown error: %s" , "" ) ;
    }
	return bRet;
}

/**
* Sends S6F23 (Purge/Transmit spool) and processes reply.
*/
void sendS6F23(HDrv& drv)
{
    try
    {
        //Encode message
        SECS_U1 RSDC = 1;// 0 - Transmit, 1 - Purge
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_U1, &RSDC, 1);

        //Create message header
        SMsg msgSend(6, 23, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"Poll failed: %s", getSMsgDesc(ret)) ;
			return;
        }

        //Decode message
        SECS_B RSDA = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &RSDA, 1);

        if(RSDA == 0)
        {
          facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF,"Spool is purged") ;
        }
        else if(RSDA == 1)
        {
			facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF,
				"Purge spool denied, busy") ;
		}
        else if(RSDA == 2)
        {
			facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF,
				"Purge spool denied, no data") ;
			
        }
             
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"Drop primary failed: %s",
				getSMsgDesc(ret) );
            return;
        }
        
    }
    catch(SECSError::SECS_error& SErr)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "SECSII error: %s",
			SErr.ExDescription());
	 }
    catch(CGEMErr& GErr)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "GEM error: %s",
			GErr.what());
	}
    catch(...)
	{
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "Unknown error:");
    }
}


/**
* Sends S1F15 (Request offline), processes reply and wait for 
* EquipOffline event report.
*/
void sendS1F15(HDrv& drv)
{
   try
    {
        //Encode message
        CDataItem diSend;

        //Create message header
        SMsg msgSend(1, 15, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //we will wait for S6F11 
		prepareWait(6, 11);
	

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
            //allow common message processing thread to resume 
            //default processing
            cancelWait();
			releaseProcessFinishedSemaphore();
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            std::cerr << "Poll failed:" << 
                getSMsgDesc(ret) << std::endl;

            //allow common message processing thread to resume 
            //default processing
            cancelWait();
			releaseProcessFinishedSemaphore();
            return;
        }

        //Decode message
        SECS_B OFLACK = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &OFLACK, 1);
        
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
   			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;

            //allow common message processing thread to resume 
            //default processing
            cancelWait();
			releaseProcessFinishedSemaphore();
            return;
        }

        if(OFLACK == 0)
        {
			facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Offline acknowledge");
	        if(processOfflineAck(drv))
            {
				facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF,
					"Offline CEID received");
				
            }
        }
        else
        {
				facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF,"Offline error");
		 }

        //allow common message processing thread to resume 
        //default processing
        cancelWait();
		releaseProcessFinishedSemaphore();
    }
    catch(SECSError::SECS_error& SErr)
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"SECSII error: %s" , SErr.ExDescription());
		
    }
    catch(CGEMErr& GErr)
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"GEM error: %s" , GErr.what());
	}
    catch(...)
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "Unknown error:");
		
    }
}

/**
* Sends S1F17 (Request online) and processes reply.
*/
void sendS1F17(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;

        //Create message header
        SMsg msgSend(1, 17, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());
        
        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"Poll failed: %s", getSMsgDesc(ret)) ;
			return;
        }

        //Decode message
        SECS_B ONLACK = 0;

        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
        diRecv.GetFirstValueEx(SEMI_B, &ONLACK, 1);

        if(ONLACK == 0)
        {
			facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF, "Online acknowledge: ") ;
        }
        else
        {
			facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, "Online error: ") ;
        }
        
        //Drop (return back) the primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Drop primary failed: %s ",
				getSMsgDesc(ret) ) ;
			
            return;
        }
    }
    catch(SECSError::SECS_error& SErr)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "SECSII error: %s " ,
			SErr.ExDescription()) ;
		
    }
    catch(CGEMErr& GErr)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "GEM error: %s " ,
			GErr.what()) ;
	}
    catch(...)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "Unknown Error:") ;
    }
}

/**
* Sends unknown S1F151 and processes reply.
*/
void sendS1F151(HDrv& drv)
{
    try
    {
        //Encode message
        CDataItem diSend;
        diSend.SetFirstValue(SEMI_L, NULL, 0);

        //Create message header
        SMsg msgSend(1, 151, 1, 0, diSend.GetBuffer(), 
            diSend.GetActualLength());

        //Send message
        unsigned int uiTicket = 0;
        eSMsgErr ret = drv.sendSECSMsg(msgSend, uiTicket);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
            return;
        }

        //Wait for reply
        SMsg msgRecv;
        ret = drv.pollSecondary(uiTicket, msgRecv);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Poll failed: %s", getSMsgDesc(ret)) ;
			return;
        }

        //Decode message
        CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);

        //Drop (return back) the sent primary message
        ret = drv.dropPrimarySent(uiTicket);
        if (ret != SMSG_OK) 
        {
            facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Drop primary sent failed: %s", getSMsgDesc(ret)) ;
			return;
        }
        
    }
    catch(SECSError::SECS_error& SErr)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"SECSII error: %s", SErr.ExDescription()) ;       
	}
    catch(CGEMErr& GErr)
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"GEM error: %s", GErr.what() ) ; 
	}
    catch(...)
    {
         facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "Unknown error: " ) ; 
    }
}



void processS1F1(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        diSendData.SetFirstValue(SEMI_L, NULL, 0);
    }
}

void processS1F13(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        unsigned char uCommAck = 0;

        diSendData.SetFirstValue(SEMI_L, NULL, 2);
        diSendData.SetNextValue(SEMI_B, &uCommAck, 1);
        diSendData.SetNextValue(SEMI_L, NULL, 0);
    }
}

void processS5F1(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        SECS_BYTE ACKC5 = 0;
        diSendData.SetFirstValue(SEMI_B, &ACKC5, 1);
    }
}

void processS6F11(const SMsg& msgRecv, CDataItem& diSendData)
{
    if(msgRecv.m_W)
    {
        SECS_BYTE ACKC6 = 0;
        diSendData.SetFirstValue(SEMI_B, &ACKC6, 1);
    }
}

bool processOfflineAck(HDrv& drv)
{
    bool bRet = false;
		
	DWORD dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc,
		INFINITE);
	if (dwRet != WAIT_OBJECT_0) 
	{
		return false;
	}
   
    //we will wait for CEID 2 - GemEquipOfflie
    //process the message, create the reply data
  
	SMsg msgRecv; 
	std::list<SMsg>::iterator iter;
	for (iter = g_multiCustProc.m_lstCustProcMsg.begin();  
		iter !=  g_multiCustProc.m_lstCustProcMsg.end();
		iter++)
	{
		if( ((*iter).m_S == 6) && ((*iter).m_F == 11))
		{
			msgRecv = (*iter);
			break;
		}
	}
	
    ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
    CDataItem diSendData;
	SECS_COUNT nCount = 0;
    SECS_U4 nDATAID = 0;
    SECS_U4 nCEID = 0;

    //decode the received message
    CDataItem diRecvData(msgRecv.m_pBuf, msgRecv.m_BufSize);
    nCount = diRecvData.GetFirstValue(SEMI_L);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nDATAID, 1);
    nCount = diRecvData.GetNextValueEx(SEMI_U4, &nCEID, 1);
    
    if(nCEID == 2)
    {
        //the received message contains expected CEID
        bRet = true;
    }
    //encode the reply
    processS6F11(msgRecv, diSendData);    
    eSMsgErr ret;
    //the message is processed(known) and reply is requested
    if(msgRecv.m_W)
    {
		//prepare reply message header 
        SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
            diSendData.GetBuffer(), diSendData.GetActualLength());
        
        //send the reply message header
        unsigned int uiSecTicket = 0;
        ret = drv.sendSECSMsg(msgSend, uiSecTicket);
        if (ret != SMSG_OK) 
        {
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
				"GEM error: %s", getSMsgDesc(ret)) ;
			return false;
        }
	}

    //Drop (return back) the received primary message
    ret = drv.dropPrimaryRecv(msgRecv.m_T);
    if (ret != SMSG_OK) 
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"Drop primary recv failed: %s", getSMsgDesc(ret)) ;	
        return false;
	}

    return bRet;
}


bool processPrimary(const SMsg& msgRecv, CDataItem& diSendData)
{
    bool bRet = true;

    if(msgRecv.m_S == 1)
    {
        if(msgRecv.m_F == 1)
        {
            processS1F1(msgRecv, diSendData);
        }
        else if(msgRecv.m_F == 13)
        {
            processS1F13(msgRecv, diSendData);
        }
        else
        {
            bRet = false;
        }
    }
    else if(msgRecv.m_S == 5)
    {
        if(msgRecv.m_F == 1)
        {
            processS5F1(msgRecv, diSendData);
        }
    }
    else if(msgRecv.m_S == 6)
    {
        if(msgRecv.m_F == 11)
        {
            processS6F11(msgRecv, diSendData);
        }
    }
    else
    {
        bRet = false;
    }

    return bRet;    
}

void afterProcessPrimary(HDrv& drv, const SMsg& msgRecv)
{
    if(msgRecv.m_S == 1 && msgRecv.m_F == 13)
    {
        Thread::sleep(500);
        sendS6F23(drv);
    }
}


bool isCustomProcRequired(const SMsg& msgRecv)
{
	std::list<pairSF>::iterator iterCustProc;
	
	if(g_multiCustProc.m_bAny)//any primary message is waited
	{
			return true;
	}
	for(iterCustProc =  g_multiCustProc.m_lstPairWaitSF.begin(); 
		iterCustProc !=  g_multiCustProc.m_lstPairWaitSF.end(); 
		iterCustProc++)
	{
		if((msgRecv.m_S == (*iterCustProc).first) && 
			(msgRecv.m_F == (*iterCustProc).second))
		{
			return true;
		}
	}
	
	return false;
}


void processAllPrimaries(HDrv& drv)
{
	
	//wait until primary message(s) received
	std::list<SMsg*> lstMsg; 
	eSMsgErr ret = drv.waitPrimary(lstMsg);
	if (ret != SMSG_OK) 
	{
		std::cerr << "Wait failed:" << getSMsgDesc(ret) << std::endl;
		return;
	}

	//iterate through received primary messages list and process them
	std::list<SMsg*>::iterator iter;
	DWORD dwRet;
	static bool bCust = false;
	for (iter = lstMsg.begin(); iter != lstMsg.end(); ++iter)
	{

			SMsg& msgRecv = *(*iter);
			
			char buf[255] = {0};
			sprintf(buf, "Received S%uF%u T%u", msgRecv.m_S,
				msgRecv.m_F, msgRecv.m_T);
			facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF, buf) ;
			// waiting to change processing type
			dwRet = WaitForSingleObject(g_multiLockParam.m_hSemCustProc, 0);
			if(dwRet == WAIT_OBJECT_0) // processing condition is changed
			{
				DWORD dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc, 
					INFINITE);
				if (dwRet != WAIT_OBJECT_0) 
				{
					return ;
				}
				bCust = g_multiCustProc.m_enabled ;
				ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			}
			DWORD dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc, 
				INFINITE);
			if (dwRet != WAIT_OBJECT_0) 
			{
				return ;
			}
		
			g_multiLockParam.m_msgRecv = msgRecv;	
			
			char szBuf[255] = {0};
			if(bCust && isCustomProcRequired(msgRecv))
			{				
				sprintf(szBuf, "CustProc S%uF%u T%u", msgRecv.m_S,
					msgRecv.m_F, msgRecv.m_T);
				facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF, szBuf) ;
				g_multiLockParam.m_bCustomRecv = true;
				SetEvent(g_multiLockParam.m_hEvtCustomProc);			
			}
			else
			{
				sprintf(szBuf, "DefProc S%uF%u T%u", msgRecv.m_S,
					msgRecv.m_F, msgRecv. m_T);
				facon::logger.add(DiagL08, SCRIPT_DESC_BRIEF, szBuf) ;
				SetEvent(g_multiLockParam.m_hEvtDefProc);
			}
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);		
			//waiting for processors to process messages
			WaitForSingleObject(g_multiLockParam.m_hSemProcessFinished, INFINITE);	
	}
}



bool verifyIFAndRun(const char* pszLibName, ScriptParam* pPrm, int iRunCount)
{

	assert(pPrm != NULL);
	assert(pszLibName != NULL);

	ScriptIF scriptIf;	
	char chLog[1024];
	
    /**
    * Loading the library containing predetermined interface functions.
    */
	HINSTANCE hLib = LoadLibrary(pszLibName); 
	DWORD err = GetLastError();
    if (!hLib)
    {
		sprintf(chLog, "Unable to locate %s library.",pszLibName);
		facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, chLog);
		return false;
	}
	
    /**
    * Determining the address of fahGetScriptVersion function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptVersion = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_VERSION);

    if (!scriptIf.pfn_fahGetScriptVersion)
    {  
          sprintf( chLog, "Unable to find %s() function in %s",
				facon::szSCRIPT_IF_VERSION, pszLibName);
		  facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, chLog);
        return false;
    }
	
    /**
    * Determining the address of fahGetScriptDescBrief function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptDescBrief = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_DESC_BRIEF);

    if(!scriptIf.pfn_fahGetScriptDescBrief)
    {
        sprintf(chLog, "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_DESC_BRIEF, pszLibName);
		facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, chLog);        
        return false;
    }
	
    /**
    * Determining the address of fahGetScriptDescFull function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptDescFull = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_DESC_FULL);

    if(!scriptIf.pfn_fahGetScriptDescFull)
    {
        sprintf(chLog, "Unable to find %s() function in %s",
                 facon::szSCRIPT_IF_DESC_FULL, pszLibName);
		facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, chLog);
		return false;
    }
	
    /**
    * Determining the address of fahRunScript function.
    */
    (FARPROC&)scriptIf.pfn_fahRunScript = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_RUN_SCRIPT);
    
    if(!scriptIf.pfn_fahRunScript)
    {
		sprintf(chLog , "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_RUN_SCRIPT, pszLibName);                        
		 facon::logger.add(DiagL07, SCRIPT_DESC_BRIEF, chLog);
         return false;
    }

	
    /**
    * Running the actual script.
    */
   sprintf(chLog,"Running SUPER Script %s\n\n"\
        "===============================================================================\n"\
        "%s (%s)\n"\
        "Version %s\n"
        "Total iterations requested = %d\n" \
        "===============================================================================\n", 
        scriptIf.pfn_fahGetScriptDescBrief(),
        scriptIf.pfn_fahGetScriptDescBrief(), 
        scriptIf.pfn_fahGetScriptDescFull(),
        scriptIf.pfn_fahGetScriptVersion(),
        iRunCount);

	facon::logger.add(DiagL01, scriptIf.pfn_fahGetScriptDescBrief(), chLog);

	int iPassCount = 0;
    int iFailCount = 0;	
	int i;
    for (i = 0; i < iRunCount; ++i)
    {
          sprintf(chLog, "SUPER Script %s iteration %d started\n" \
            "-------------------------------------------------------------------------------\n"\
            "%s iteration %d, STARTED\n" \
            "-------------------------------------------------------------------------------\n",
           scriptIf.pfn_fahGetScriptDescBrief(),
           i + 1,
           scriptIf.pfn_fahGetScriptDescBrief(), 
           i + 1);                       
        
		  facon::logger.add(DiagL01, scriptIf.pfn_fahGetScriptDescBrief(), 
			  chLog);
		  
        if(scriptIf.pfn_fahRunScript(pPrm->m_pDrv,pPrm->m_pTestCfg,pPrm->m_pLog , 
			g_multiCustProc, g_multiLockParam))
        {
             sprintf(chLog,"SUPER Script %s iteration %d finished\n" \
                "-------------------------------------------------------------------------------\n"\
                "%s iteration %d, PASSED\n" \
                "-------------------------------------------------------------------------------\n", 
                scriptIf.pfn_fahGetScriptDescBrief(),
                i + 1,
                scriptIf.pfn_fahGetScriptDescBrief(), 
                i + 1);                        
            ++iPassCount;
			facon::logger.add(DiagL01, scriptIf.pfn_fahGetScriptDescBrief(), 
				chLog);
        }
        else
        {
             sprintf(chLog,"SUPER Script %s iteration %d finished\n" \
                "-------------------------------------------------------------------------------\n"\
                "%s iteration %d, FAILED\n" \
                "-------------------------------------------------------------------------------\n", 
                scriptIf.pfn_fahGetScriptDescBrief(),
                i + 1,
                scriptIf.pfn_fahGetScriptDescBrief(), 
                i + 1);
            ++iFailCount;
			facon::logger.add(DiagL02, scriptIf.pfn_fahGetScriptDescBrief(), 
				chLog);
        }	
    }
	
	ResCfgParam param;
	param.m_sName = scriptIf.pfn_fahGetScriptDescBrief();
	param.m_iExecCount = iRunCount;
	param.m_iPassCount = iPassCount;
	param.m_iFailCount = iFailCount;
	
	pPrm->m_pResCfg->insertParam(param);


	FreeLibrary(hLib);
    return true;
}


void* fnProcMsg(void* pvParam)
{
    HDrv* pDrv = (HDrv*)pvParam;
    assert(pDrv != NULL);
	
	try
    {
        while(!g_multiLockParam.m_bQuit)
        {
           
			//process incoming primary messages,
            //Note: this function will block the thread
            //      until some message(s) are received         
			processAllPrimaries(*pDrv);
        }
    }
    catch(SECSError::SECS_error& SErr)
    {        
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, "SECSII error: %s", 
			SErr.ExDescription()) ;		
    }
    catch(CGEMErr& GErr)
    {
        facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"GEM error: %s", GErr.what()) ;		
    }
    catch(...)
    {
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,"Unknown error" ) ;		
    }
    return NULL;
}

void* fnDefProcMsg(void* pvParam)
{
	HDrv* pDrv = (HDrv*)pvParam;
	assert(pDrv != NULL);
	
	HANDLE h[2];
	h[0] = g_multiLockParam.m_hEvtDefProc;
	h[1] =  g_multiLockParam.m_hEvtQuit;
	DWORD dwRet;
	int iIndex;
	try
	{
		while(true)
		{
			//wait for message for default processing
			dwRet = WaitForMultipleObjects(2, h, FALSE, INFINITE);
			iIndex = dwRet - WAIT_OBJECT_0;
			if(iIndex == 0)
			{
				dwRet = WaitForSingleObject(g_multiLockParam.m_hMutCustomProc, 
					INFINITE);
				if(dwRet == WAIT_OBJECT_0)
				{
					defProc(*pDrv, g_multiLockParam.m_msgRecv);				
					releaseProcessFinishedSemaphore();
					ReleaseMutex(g_multiLockParam.m_hMutCustomProc);	
				}
			}
			else if(iIndex == 1)
			{
				
				break;
			}		
		}
	}
	catch(SECSError::SECS_error& SErr)
	{        
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,"SECSII error: %s",
			SErr.ExDescription()) ;		
	}
	catch(CGEMErr& GErr)
	{
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,
			"GEM error: %s",GErr.what() ) ;		
	}
	catch(...)
	{
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,"Unknown error" ) ;		
	}
	return NULL;
}

void defProc(HDrv& drv, const SMsg& msgRecv)
{
	CDataItem diSendData;
	bool bProcessed = processPrimary(msgRecv, diSendData);
	eSMsgErr ret;
	//the message is processed(known) and reply is requested
	if(bProcessed && msgRecv.m_W)
	{
		//prepare reply message header 
		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		//send the reply message header
		unsigned int uiSecTicket = 0;
		ret = drv.sendSECSMsg(msgSend, uiSecTicket);
		if (ret != SMSG_OK) 
		{
			facon::logger.add(PrgError, SCRIPT_DESC_BRIEF,
				"GEM error: %s", getSMsgDesc(ret)) ;
			return;
		}
	}
	//Drop (return back) the received primary message
	ret = drv.dropPrimaryRecv(msgRecv.m_T);
	if (ret != SMSG_OK) 
	{
		facon::logger.add(PrgError, SCRIPT_DESC_BRIEF, 
			"Drop primary recv failed: %s (%u)", getSMsgDesc(ret),
			msgRecv.m_T) ;
		return;
	}
}

void*  runAllScripts(void* pvParam)
{
   
	ScriptParam* pPrm = (ScriptParam*)pvParam;
    assert(pPrm != NULL);

	const std::list<ScriptExecCount>& lstParams = 
		pPrm->m_pTestCfg->getScriptParamsList();
	std::list<ScriptExecCount>::const_iterator iter;
	unsigned long ulAllExecCount = pPrm->m_pTestCfg->getAllExecCount();

	char chLog[1024];
	sprintf(chLog,
		"Total iterations requested for specified script(s) = %d\n" 
		"\n===============================================================================", 
		ulAllExecCount);
	facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, chLog);
	for(unsigned long i = 0 ; i < ulAllExecCount; i++)
	{	
		sprintf(chLog, 
		"\n==============================================================================="
		"\nIteration %d started\n"
		"===============================================================================" 
		, i + 1);
		facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, chLog);
		for (iter = lstParams.begin(); iter != lstParams.end(); iter++)
		{
			const ScriptExecCount& scriptPrm = (*iter);
			if(strcmp(scriptPrm.m_sDllName.c_str(), "i_spool") != 0)
			{
				sendS6F23(*pPrm->m_pDrv);
			}
			verifyIFAndRun(scriptPrm.m_sDllName.c_str(), pPrm, 
				scriptPrm.m_ulExecCount);
		}  
		sprintf(chLog, 
			"\n==============================================================================="
			"\nIteration %d finished\n"
			"===============================================================================" 
			, i + 1);
		facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, chLog);
	}

	
	const std::list<ResCfgParam> lstResParams = pPrm->m_pResCfg->getResCfgParams();
	int iAllRunScriptsCount = lstResParams.size();
	int iPassCount = 0;
	int iFailCount = 0;
	
	std::list<ResCfgParam>::const_iterator iterResParams;
	for(iterResParams = lstResParams.begin(); iterResParams != lstResParams.end(); 
		iterResParams++)
	{
		iPassCount += (*iterResParams).m_iPassCount;
		iFailCount += (*iterResParams).m_iFailCount;
	}

	
	//Results file path
	TCHAR tchConfBuf[1024];
	strcpy(tchConfBuf, tchBuf);
	strcat(tchConfBuf, facon::szResConfigFile);		 

	//Final output message
	sprintf(chLog, "Executed script(s) count: %d.\nTotal iteration requested:"
		" %d\nPassed: %d.\n"
		"Failed: %d.\nSee file %s for detailed information\n"\
		"==========================================================================================", 
		iAllRunScriptsCount,
		ulAllExecCount, 
		iPassCount, 
		iFailCount,
		tchConfBuf);
	facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, chLog);
	
	//Save results file
	facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, "Starting results file %s"
		" saving", tchConfBuf);
	pPrm->m_pResCfg->saveAsXML(tchConfBuf);
	facon::logger.add(DiagL01, SCRIPT_DESC_BRIEF, "Finished results file %s"
		" saving", tchConfBuf);

	return NULL;
}
int main(int argc, char* argv[])
{
	int iRet = ERR_OK;
    try
    {
		//read configuration path from environment variable
		
		DWORD dwRet = GetEnvironmentVariable(facon::szGemConfPath, tchBuf, 512);
		if(dwRet == 0)
		{
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}

		TCHAR tchConfBuf[1024];
		
		//read test configuration.
		strcpy(tchConfBuf, tchBuf);
		strcat(tchConfBuf, facon::szTestConfigFile);		 
        TestCfg testCfg(tchConfBuf, tchBuf);

		 //read results configuration
		strcpy(tchConfBuf, tchBuf);
		strcat(tchConfBuf, facon::szResConfigFile);		 
		ResCfg resCfg(facon::szResConfigFile);
		
		//read drivers configuration.
		strcpy(tchConfBuf, tchBuf);
		strcat(tchConfBuf, facon::szDefaultConfigFile);		
        HostCfg hostCfg(tchConfBuf);
		
		g_multiLockParam.m_hMutCustomProc = CreateMutex(NULL, FALSE, NULL);
		if(g_multiLockParam.m_hMutCustomProc == NULL)
		{
			DWORD err = GetLastError();
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hTimer = CreateWaitableTimer(NULL, TRUE, NULL);
		if(g_multiLockParam.m_hTimer == NULL)
		{
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hEvtCustomProc = CreateEvent(NULL, FALSE, FALSE, NULL);
		if(g_multiLockParam.m_hEvtCustomProc == NULL)
		{
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hEvtQuit = CreateEvent(NULL, TRUE, FALSE, NULL);
		if(g_multiLockParam.m_hEvtQuit == NULL)
		{
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hEvtDefProc = CreateEvent(NULL, FALSE, FALSE, NULL);
		if(g_multiLockParam.m_hEvtDefProc == NULL)
		{
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hSemCustProc = CreateSemaphore(NULL, 1, 1, NULL);
		if(g_multiLockParam.m_hSemCustProc == NULL)
		{                         
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}
		g_multiLockParam.m_hSemProcessFinished = CreateSemaphore(NULL, 0, 1, NULL);
		if(g_multiLockParam.m_hSemProcessFinished == NULL)
		{                         
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		}

		
			//Set handler
		if(!SetConsoleCtrlHandler((PHANDLER_ROUTINE)CtrlHandler, TRUE )) 
		{ 
			ReleaseMutex(g_multiLockParam.m_hMutCustomProc);
			return ERR_EXCEP;
		} 
		
		//Create HSMS HOST driver.
        HDrvMgr drv(facon::logger);
        Thread* pthProcMsg = new Thread(fnProcMsg, &drv);
		Thread* pthDefProcMsg = new Thread(fnDefProcMsg, &drv);
        drv.init(hostCfg.getHostCfgAt(0));			

		bool bRet = false;
		while (!bRet)
		{
			bRet = sendS1F13(drv);			           
			Thread::sleep(1000);

		}			
		//Create script parameters
        ScriptParam* pScriptPrm = new ScriptParam;
        pScriptPrm->m_pDrv = &drv;
        pScriptPrm->m_pTestCfg = testCfg.getTestCfgAt(0);
		pScriptPrm->m_pLog = &facon::logger ;
		pScriptPrm->m_pResCfg = resCfg.getResCfgAt(0);
			
		//start the runAllScripts thread.
        Thread* pThScripts = new Thread(runAllScripts, pScriptPrm);        
  	    do 
        {
			int ch = getchar();
            if(ch == 'q' || ch == 'Q')
            {
                SetEvent(g_multiLockParam.m_hEvtQuit);				
				g_multiLockParam.m_bQuit = true;
				delete pThScripts;
                delete pScriptPrm;
            }
			if(ch == 'd' || ch == 'D')
			{
				drv.disableLink();
			}
			else if(ch == 'e' || ch == 'E')
			{
			   drv.enableLink();
			}    
        } while(!g_multiLockParam.m_bQuit);
       
		CloseHandle(g_multiLockParam.m_hMutCustomProc ) ;
		CloseHandle(g_multiLockParam.m_hTimer);
		CloseHandle(g_multiLockParam.m_hEvtCustomProc);
		CloseHandle(g_multiLockParam.m_hEvtQuit);
		CloseHandle(g_multiLockParam.m_hSemCustProc); 
		drv.done();
        delete pthProcMsg;
		delete pthDefProcMsg;
    }
    catch (CGEMErr& GErr) 
    {
        std::cerr << GErr.what() << std::endl;
        iRet = ERR_EXCEP;
    }                
    return iRet;
}

BOOL CtrlHandler( DWORD fdwCtrlType ) 
{ 
	switch( fdwCtrlType ) 
	{
		case CTRL_CLOSE_EVENT: 
			return TRUE ; 
		default: 
			return FALSE; 
	} 
} 


