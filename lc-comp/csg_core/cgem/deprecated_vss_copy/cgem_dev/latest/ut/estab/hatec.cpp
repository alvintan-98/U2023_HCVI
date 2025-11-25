//-----------------------------------------------------------------------------
//
//  Workfile:       hatec.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        15/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HATEC - Host Attempts to Establish Communications.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           15/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "hatec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "HATEC";
const char SCRIPT_DESC_FULL[] = "Host Attempts to Establish Communications";

using namespace fah;

bool s1f3(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, Event* pEvent)
{
    bool bRet = false;
    const char* pszDesc = pDrv->getCfg()->getDesc().c_str();

    try
    {
        pLog->add(DiagL06, pszDesc, "Scenario script %s started", "S1F3");

		//Create SECS message
        ASMsg msgSend(1, 3, 1, 0);
        ASMsg msgRecv;
    
        CDataItem* pDISend = msgSend.getData();
        pDISend->SetFirstValue(SEMI_L, NULL, 0);

        //Send SECS message
        eSMStat ret = pDrv->sendSECSMsg(msgSend, msgRecv);
        if(ret == SM_OK)
        {
            //Decode received message
            pLog->add(DiagL06, pszDesc, "Scenario script %s passed", "S1F3");
            bRet = true;
        }
        else
        {
            pLog->add(DiagL07, pszDesc, "Scenario script %s failed: %s",
                "S1F3", HDrv::getSendStatusDesc(ret));
        }
    }
    catch (FAHErr& FErr) 
    {
        pLog->add(PrgError, pszDesc, "Scenario script %s error: %s", 
            "S1F3", FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, pszDesc, "Scenario script %s error: %s", 
            "S1F3", SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, pszDesc, "Scenario script %s unknown error",
            "S1F3");
    }
    return bRet;   
}

bool hatec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, Event* pEvent)
{
    bool bRet = false;
    const char* pszDesc = pDrv->getCfg()->getDesc().c_str();

    try
    {
        pLog->add(DiagL06, pszDesc, "Scenario script %s started", SCRIPT_DESC_BRIEF);

		//Create SECS message
        ASMsg msgSend(1, 13, 1, 0);
        ASMsg msgRecv;
    
        CDataItem* pDISend = msgSend.getData();
        pDISend->SetFirstValue(SEMI_L, NULL, 0);

        //Send SECS message
        eSMStat ret = pDrv->sendSECSMsg(msgSend, msgRecv);
        if(ret == SM_OK)
        {
            //Decode received message
            SECS_B COMMACK = -1;
            CDataItem* pDIResv = msgRecv.getData();
            processS1F14(pDIResv, COMMACK);
            
            if(COMMACK == 0)
            {
                pLog->add(DiagL06, pszDesc, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
                bRet = s1f3(pDrv, pTestCfg, pLog, pEvent);
            }
            else
            {
                pLog->add(DiagL07, pszDesc, "Scenario script %s failed, %s: %d", 
                    SCRIPT_DESC_BRIEF, "non-zero COMMACK received", COMMACK);
            }
        }
        else
        {
            pLog->add(DiagL07, pszDesc, "Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF, HDrv::getSendStatusDesc(ret));
        }
    }
    catch (FAHErr& FErr) 
    {
        pLog->add(PrgError, pszDesc, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, pszDesc, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, pszDesc, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return bRet;   
}