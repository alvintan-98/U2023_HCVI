//-----------------------------------------------------------------------------
//
//  Workfile:       HSMSEquipImp.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        5/9/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    HSMS Equipment.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           5/9/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "HSMSEquipImp.h"
#include "amcl_logger.h"

using namespace amcl::util;
using namespace amcl::sock::hsms;

HSMSEquipImp::HSMSEquipImp()
{
}

HSMSEquipImp::~HSMSEquipImp() 
{
}

eInitStatus HSMSEquipImp::init(const HSMSEntityPrm& prm)
{
    if(isInitialized())
    {
        //already initialized
        return INIT_FAIL_AI;
    }

    eInitStatus ret = INIT_ERR;

    try
    {
        ret = HSMSEquip::init(prm);
    }
    catch(...)
    {
        done();
    }

    return ret;
}

void HSMSEquipImp::done()
{
    if(isTerminated())
    {
        //already done
        return;
    }

    HSMSEquip::done();
}

void HSMSEquipImp::onHSMSInfo(const char* pszText)
{
    Logger* pLog = Logger::getInst();
    pLog->out(Logger::INFO, "[prot]", pszText);
}

void HSMSEquipImp::onHSMSErrr(const char* pszText)
{
    Logger* pLog = Logger::getInst();
    pLog->out(Logger::ERRR, "[errr]", pszText);
}

void HSMSEquipImp::onHSMSState(eHSMSState hsmsState)
{
    HSMSEquip::onHSMSState(hsmsState);

    if(hsmsState == HSMS_NOT_CONNECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_NOT_CONNECTED");           
        );
    }
    else if(hsmsState == HSMS_NOT_SELECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_NOT_SELECTED");           
        );
    }
    else if(hsmsState == HSMS_SELECTED)
    {
        DBG_HSMS_DIAG(
            onHSMSInfo("HSMS_SELECTED");           
        );
    }
}

void HSMSEquipImp::onPrimaryMsg()
{
    DBG_HSMS_DIAG(
        onHSMSInfo("Wait for primary messages thread started");           
    );

    while(true)
    {
        const char* pBuf = NULL;
        int iBufLen = -1;
        ticket recvBufID = waitDataMsg(pBuf, iBufLen);
        if(recvBufID == WRONG_TICKET)
        {
            DBG_HSMS_DIAG(
                onHSMSInfo("Wait for primary messages thread stopped");
            );

            break;
        }

        u_char S = HSMSMsgHelper::getMsgStream(pBuf);
        u_char F = HSMSMsgHelper::getMsgFunction(pBuf);

        eMsgStatus ret = MSST_ERR;
        /*
        if(S == 1)
        {
            if(F == 1)
            {
                ret = onS1F1(pBuf, iBufLen);
            }
            else if(F == 13)
            {
                ret = onS1F13(pBuf, iBufLen);
            }
        }
        */

        if(ret != MSST_OK)
        {
            //since the host can not send the S9 messages, we need to 
            //abort the message, because something goes wrong
            sendAbortMsg(pBuf);
        }

        freeBufRecv(recvBufID);
    }
}