//-----------------------------------------------------------------------------
//
//  Workfile:       main.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/12/2004 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Factory automation host console application demo.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/12/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#ifdef WIN32
    #pragma warning (disable : 4251)
    #pragma warning (disable : 4786)
    #pragma warning (disable : 4290)
#endif

#include <cassert>
#include <iostream>
#include "HostCfg.h"
#include "HostAPI.h"
#include "HDrvCon.h"
#include "ConLogger.h"
#include "TestCfg.h"

using namespace fah;

namespace facon
{
    const char  szDefaultConfigFile[]       = "hcfg/hcfg.xml";
    const char  szTestConfigFile[]          = "hcfg/testcfg.xml";

    const char  szSCRIPT_IF_VERSION[]       = "fahGetScriptVersion";
    const char  szSCRIPT_IF_DESC_BRIEF[]    = "fahGetScriptDescBrief";
    const char  szSCRIPT_IF_DESC_FULL[]     = "fahGetScriptDescFull";
    const char  szSCRIPT_IF_RUN_SCRIPT[]    = "fahRunScript";

    const char  szSCRIPT_CUR_VERSION[]      = "1.0.0";
    
    const int   ERR_OK                      = 0;
    const int   ERR_EXCEP                   = 1;
    const int   ERR_SCRIPT_IF_ERR           = 2;

    ConLogger   logger;
}

struct ScriptParam
{
    HDrv* m_pDrv;
    const TestCfgItem* m_pTestCfg;
    Logger* m_pLog;


    ScriptParam()
    {
        m_pDrv		= NULL;
        m_pTestCfg	= NULL;
        m_pLog		= NULL;
    }

    ScriptParam(HDrv* pDrv, 
        const TestCfgItem* pTestCfg, Logger* pLog)
    {
        m_pDrv		= pDrv;
        m_pTestCfg	= pTestCfg;
        m_pLog		= pLog;
    }
};

struct ScriptIF
{
    const char* (*pfn_fahGetScriptVersion)(void);
    const char* (*pfn_fahGetScriptDescBrief)(void);
    const char* (*pfn_fahGetScriptDescFull)(void);
    bool (*pfn_fahRunScript)(HDrv* pDrv, const TestCfgItem* pTestCfg, 
        Logger* pLog, Event* pEvent);

    ScriptIF()
    {   
        pfn_fahGetScriptVersion		= NULL;
        pfn_fahGetScriptDescBrief	= NULL;
        pfn_fahGetScriptDescFull	= NULL;
        pfn_fahRunScript			= NULL;
    }
};

bool verifyIFAndRun(const char* pszLibName, 
                    ScriptParam* pPrm, int iRunCount,
                    Event* pEvent)
{
    assert(pPrm != NULL);
    assert(pszLibName != NULL);

    ScriptIF scriptIf;
    const char* pszFrom = pPrm->m_pDrv->getCfg()->getDesc().c_str();
    
    /**
    * Loading the library containing predetermined interface functions.
    */
    HINSTANCE hLib = LoadLibrary(pszLibName); 
    if (!hLib)
    {
        pPrm->m_pLog->add(PrgError, pszFrom, 
            "Unable to locate %s library.",pszLibName);

        return false;
    }

    /**
    * Determining the address of fahGetScriptVersion function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptVersion = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_VERSION);

    if (!scriptIf.pfn_fahGetScriptVersion)
    {
        pPrm->m_pLog->add(PrgError, pszFrom, 
            "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_VERSION, pszLibName);

        return false;
    }

    /**
    * Determining the address of fahGetScriptDescBrief function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptDescBrief = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_DESC_BRIEF);

    if(!scriptIf.pfn_fahGetScriptDescBrief)
    {
        pPrm->m_pLog->add(PrgError, pszFrom, 
            "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_DESC_BRIEF, pszLibName);
        
        return false;
    }

    /**
    * Determining the address of fahGetScriptDescFull function.
    */
    (FARPROC&)scriptIf.pfn_fahGetScriptDescFull = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_DESC_FULL);

    if(!scriptIf.pfn_fahGetScriptDescFull)
    {
        pPrm->m_pLog->add(PrgError, pszFrom, 
            "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_DESC_FULL, pszLibName);   

        return false;
    }

    /**
    * Determining the address of fahRunScript function.
    */
    (FARPROC&)scriptIf.pfn_fahRunScript = GetProcAddress(hLib, 
        facon::szSCRIPT_IF_RUN_SCRIPT);
    
    if(!scriptIf.pfn_fahRunScript)
    {
        pPrm->m_pLog->add(PrgError, pszFrom, 
            "Unable to find %s() function in %s",
            facon::szSCRIPT_IF_RUN_SCRIPT, pszLibName);                        

        return false;
    }

    /**
    * Running the actual script.
    */
    pPrm->m_pLog->add(DiagL06, pszFrom, "Running SUPER Script %s\n\n"\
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
    int iPassCount = 0;
    int iFailCount = 0;

	int i;
    for (i = 0; i < iRunCount; ++i)
    {
        pPrm->m_pLog->add(DiagL06, pszFrom, "SUPER Script %s iteration %d started\n" \
            "-------------------------------------------------------------------------------\n"\
            "%s iteration %d, STARTED\n" \
            "-------------------------------------------------------------------------------\n",
           scriptIf.pfn_fahGetScriptDescBrief(),
           i + 1,
           scriptIf.pfn_fahGetScriptDescBrief(), 
           i + 1);                       
        
        if(scriptIf.pfn_fahRunScript(pPrm->m_pDrv, pPrm->m_pTestCfg, 
            pPrm->m_pLog, pEvent))
        {
            pPrm->m_pLog->add(DiagL06, pszFrom, "SUPER Script %s iteration %d finished\n" \
                "-------------------------------------------------------------------------------\n"\
                "%s iteration %d, PASSED\n" \
                "-------------------------------------------------------------------------------\n", 
                scriptIf.pfn_fahGetScriptDescBrief(),
                i + 1,
                scriptIf.pfn_fahGetScriptDescBrief(), 
                i + 1);                        
            ++iPassCount;
        }
        else
        {
            pPrm->m_pLog->add(DiagL07, pszFrom, "SUPER Script %s iteration %d finished\n" \
                "-------------------------------------------------------------------------------\n"\
                "%s iteration %d, FAILED\n" \
                "-------------------------------------------------------------------------------\n", 
                scriptIf.pfn_fahGetScriptDescBrief(),
                i + 1,
                scriptIf.pfn_fahGetScriptDescBrief(), 
                i + 1);
            ++iFailCount;
        }
		if(pEvent->wait(0))
		{
			pPrm->m_pLog->add(DiagL07, pszFrom, "SUPER Script %s terminated by user",
				scriptIf.pfn_fahGetScriptDescBrief());
			break;
		}
    }

    pPrm->m_pLog->add(DiagL06, pszFrom, "SUPER Script %s finished\n"\
        "-------------------------------------------------------------------------------\n"\
        "%s total iterations = %d, PASSED = %d, FAILED = %d\n" \
        "-------------------------------------------------------------------------------\n", 
        scriptIf.pfn_fahGetScriptDescBrief(),
        scriptIf.pfn_fahGetScriptDescBrief(),
		i == iRunCount ? iRunCount : i + 1,
        iPassCount, 
        iFailCount);

    FreeLibrary(hLib);

    return true;
}


int runAllScripts(void* pvParam, Event* pEvent)
{
    ScriptParam* pPrm = (ScriptParam*)pvParam;
    assert(pPrm != NULL);
    
    while (!pEvent->wait(10))
    {
        if (pPrm->m_pDrv->isConnected())
        {
            //Purging the spool first. All specific actions 
            //needed to be done before actual script begins
            //can be performed here or can be a part of script.
            
            std::string sReply;
            pPrm->m_pDrv->sendSMLMsg("S6F23W <U1 0>.", sReply);
            
            //The dll name is hardcoded, however it is planned to 
            //pass dll names and runCount parameters through command line
            //so the application will be able to execute any number of scripts 
            //in desired sequence
            //verifyIFAndRun("estab.dll", pPrm, 5, pEvent);
            break;
        }
    }
    return 0;
}

int main(int argc, char* argv[])
{
	int iRet = facon::ERR_OK;
        
    std::vector<HDrv*> arrDrv;
    std::vector<Thread*> arrThread;
    std::vector<ScriptParam*> arrScriptPrm;
    
    try
    {
        //this event will be used to terminate each driver's
        //runAllScripts thread.
        Event termEvent(true);

        //read drivers configuration.        
        HostCfg hostCfg(facon::szDefaultConfigFile);

        //read test configuration.        
        TestCfg testCfg(facon::szTestConfigFile);

        //we want to receive the following reports 
        //from each host driver.
        HDrvCon::RepStat repStat;
        repStat.m_bDiagReport = false;
        repStat.m_bSECSReport = true;
        repStat.m_bSMLReport  = false;

        for (unsigned long i = 0; i < hostCfg.getHostCfgCount(); ++i)
        {
            //get configuration.
            HostCfgItem* pCfg = hostCfg.getHostCfgAt(i);

            //Create HSMS HOST driver.
            HDrvCon* pDrv  = new HDrvCon(pCfg, repStat, &facon::logger);
            arrDrv.push_back(pDrv);

            //Create script parameters
            ScriptParam* pScriptPrm = new ScriptParam;
            pScriptPrm->m_pDrv = pDrv;
            pScriptPrm->m_pTestCfg = testCfg.getTestCfgAt(i);
            pScriptPrm->m_pLog = &facon::logger;

            arrScriptPrm.push_back(pScriptPrm);
           
            try
            {
                //start the runAllScripts thread.
                Thread* pThread = new Thread(runAllScripts, pScriptPrm, &termEvent);
                arrThread.push_back(pThread);
            }
            catch (SyncError::SyncError)
            {
                std::string sErrDesc;
                format(sErrDesc, "runAllScripts() thread start failed for %s", 
                    pCfg->getDesc().c_str());

                throw FAHErr(sErrDesc);
            }
        }
      
        bool bQuit = false;
        do 
        {
            int ch = getchar();

            if(ch == 'q' || ch == 'Q')
            {
                //signal to terminate all threads.
                termEvent.signal();

                //wait until all threads are terminated
                std::vector<Thread*>::iterator iter;
                for(iter = arrThread.begin(); 
                    iter != arrThread.end(); 
                    ++iter)
                {
                    //wait until the thread is finished
                    (*iter)->lock();
                    delete (*iter);
                }

                bQuit = true;
            }
            else if(ch == 'r' || ch == 'R')
            {
                std::vector<HDrv*>::iterator iter;
                for(iter = arrDrv.begin(); 
                    iter != arrDrv.end(); 
                    ++iter)
                {

                    HDrv* pDrv = *iter;
                    std::string sReply;
                    pDrv->sendSMLMsg("S13F9W.", sReply);
                }
            }
            else if(ch == 's' || ch == 'S')
            {
                std::vector<HDrv*>::iterator iter;
                for(iter = arrDrv.begin(); 
                    iter != arrDrv.end(); 
                    ++iter)
                {

                    HDrv* pDrv = *iter;
                    std::string sReply;
                    pDrv->sendSMLMsg("S13F1W <L <A \"test.txt\">>.", sReply);
                }
            }
			else if(ch == 'v' || ch == 'V')
            {
                std::vector<HDrv*>::iterator iter;
                for(iter = arrDrv.begin(); 
                    iter != arrDrv.end(); 
                    ++iter)
                {

                    HDrv* pDrv = *iter;
                    std::string sReply;
                    pDrv->sendSMLMsg("S1F11W <L>.", sReply);
					
					facon::logger.add(Info, "MAIN", sReply.c_str());
                }
            }
            else
            {
                facon::logger.add(PrgError, "MAIN", 
                    "Command does not exist" );
            }

            fflush(stdin);
            
            Thread::sleep(10);

        } while (!bQuit);
    }
    catch (FAHErr& err) 
    {
        std::cerr << err.what() << std::endl;
        iRet = facon::ERR_EXCEP;
    }

    //cleanup the array of drivers
    std::vector<HDrv*>::iterator iter;
    for(iter = arrDrv.begin(); 
        iter != arrDrv.end(); 
        ++iter)
    {
        delete (*iter);
    }

     //cleanup the array of Script Parameters
    std::vector<ScriptParam*>::iterator iter1;
    for(iter1 = arrScriptPrm.begin(); 
        iter1 != arrScriptPrm.end(); 
        ++iter1)
    {
        delete (*iter1);
    }
                
    return iRet;
}
