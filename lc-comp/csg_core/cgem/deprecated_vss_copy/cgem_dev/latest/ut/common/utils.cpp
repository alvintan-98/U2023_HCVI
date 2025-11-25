//-----------------------------------------------------------------------------
//
//  Workfile:       Utils.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/5/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    UT utilities functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "utils.h"

using namespace fah;

void processS1F2(CDataItem* pMsgRecv)
{
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);    
    if(nCount == 2)
    {
        if (pMsgRecv->GetNextCount() <= 6 &&
            pMsgRecv->GetNextDataType() == SEMI_A)
        {
            if (pMsgRecv->GetNextCount() <= 6 &&
                pMsgRecv->GetNextDataType() == SEMI_A)
            {
                //OK
            }
            else
            {
                throw FAHErr("Wrong SOFTREV received");
            }
        }
        else
        {
            throw FAHErr("Wrong MDLN received");
        }       
    }
    else
    {
        throw FAHErr("Wrong S1F12 message received");
    }
}

void processS1F14(CDataItem* pMsgRecv, SECS_B& COMMACK)
{
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);    
    if(nCount == 2)
    {
        eSEMISecsType  type = pMsgRecv->GetNextDataType();
        pMsgRecv->GetNextValue(type, &COMMACK);
       
        //set MDLN and SoftRev if connect request received
        nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
        if(nCount == 2)
        {
            if (pMsgRecv->GetNextCount() <= 6 &&
                pMsgRecv->GetNextDataType() == SEMI_A)
            {
                if (pMsgRecv->GetNextCount() <= 6 &&
                    pMsgRecv->GetNextDataType() == SEMI_A)
                {
                    //OK
                }
                else
                {
                    throw FAHErr("Wrong SOFTREV received");
                }
            }
            else
            {
                throw FAHErr("Wrong MDLN received");
            }       
        }
        else
        {
            throw FAHErr("Wrong S1F14 message received");
        }
    }
    else
    {
        throw FAHErr("Wrong S1F14 message received");
    }
}
