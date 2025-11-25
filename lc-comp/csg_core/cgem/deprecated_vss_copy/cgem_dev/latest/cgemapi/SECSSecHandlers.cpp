//-----------------------------------------------------------------------------
//
//  Workfile:       SECSSecHandlers.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           7/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Secondary SECS message handler functions definition.
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------


#include "SECSSecHandlers.h"

void ProcessS1F14(EquipDrvMgr& mgr, ASMsg& recvMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    bool bCorrect = false;
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);

    if (nCount == 2)
    {
        SECS_BYTE COMMACK = 0;
        nCount = recvMsg.data.GetNextValue(SEMI_B, &COMMACK);
        if (nCount == 1)
        {
            nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);    
            if (nCount == 0)
            {
                mgr.getLinkSM().signalEstablishComm(COMMACK);
                bCorrect = true;
            }
        }
    }

    if (!bCorrect)
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

}

void ProcessS5F2(EquipDrvMgr& mgr, ASMsg& recvMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B ACKC5 = 0;
    recvMsg.data.GetFirstValue(SEMI_B, &ACKC5);
}

void ProcessS6F2(EquipDrvMgr& mgr, ASMsg& recvMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B ACKC6 = 0;
    recvMsg.data.GetFirstValue(SEMI_B, &ACKC6);
}


