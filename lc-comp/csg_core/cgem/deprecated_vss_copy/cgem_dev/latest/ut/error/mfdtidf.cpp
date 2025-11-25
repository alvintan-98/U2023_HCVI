//-----------------------------------------------------------------------------
//
//  Workfile:       mfdtidf.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    MFDTIDF - Message Fault Due to Illegal Data Format.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "mfdtidf.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "MFDTIDF";
const char SCRIPT_DESC_FULL[] = "Message Fault Due to Illegal Data Format";


using namespace fah;

bool mfdtidf(HDrv* pDrv, const TestCfgItem* pTestCfg, 
             Logger* pLog, Event* pEvent)
{
    bool bRet = false;
    const char* pszDesc = pDrv->getCfg()->getDesc().c_str();

    try
    {
        pLog->add(DiagL06, pszDesc, "Scenario script %s started", SCRIPT_DESC_BRIEF);

        //Create SECS message
        ASMsg msgSend(1, 3, 1, 0);
        ASMsg msgRecv;

        CDataItem* pDISend = msgSend.getData();

        const char szBAD_DATA[] = "Bad SECS data";
        pDISend->SetFirstValue(SEMI_A, szBAD_DATA, strlen(szBAD_DATA));
    
        //Send SECS message
        eSMStat ret = pDrv->sendSECSMsg(msgSend, msgRecv);
        if(ret == SM_OK)
        {
            //Decode received message
            CDataItem* pDIResv = msgRecv.getData();
            processS1F2(pDIResv);
            
            pLog->add(DiagL06, pszDesc, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
            bRet = true;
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