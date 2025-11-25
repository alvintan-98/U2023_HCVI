//-----------------------------------------------------------------------------
//
//  Workfile:       EquipAPIMsg.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/6/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Defines an interface for GEM standard defined
//                  messages processing.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           Oct 4 2012
//  Author:         Andranik Araratyan
//  Comment:        Added changes for ST "standard"
//                  Depending on ECV "ConfigConnect" value S1F1/F2 or S1F65/F66 may be used instead of 
//                  SEMI standard S1F13/F14. Although using S1F1/F2 for this purpose is ambigious this
//                  is ST customer requirement
//
//  Date:           4/5/2007
//  Author:         Armen Margaryan
//  Comment:        Corrected onTableDataRequest and onTableDataSend functions
//                  exceptions specification, 
//                  added SECSError::SECS_error exception. Without this 
//                  the application is terminated unexpectly under Linux 
//                  if table data contains wrong data items in S13F13 message.
//
//  Date:           30/1/2007
//  Author:         Armen Margaryan
//  Comment:        corrected S13F13 message handler, replace rows and replace 
//                  columns are now considered the same operation internally.
//                  see comments in S13F13 handler.
//
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        corrected S1F3, S1F11, S2F15, S2F29 handlers to 
//                  forbid private variable operations.
//
//  Date:           22/6/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "EquipAPIMsg.h"
#include "SMEstabComm.h"
#include "SMControl.h"
#include "SMSpool.h"
#include "CfgEquip.h"
#include "TableMgr.h"
#include "Table.h"
#include "SECSHelper.h"

using namespace cgem;
using namespace amcl::mt;

EquipAPIMsg::EquipAPIMsg()
{
    
}

EquipAPIMsg::~EquipAPIMsg(void)
{
}

eMsgErr EquipAPIMsg::onSECSMsgPrmRecv(const ASMsg& msgRecv, ASMsg& msgSend)
{
    eMsgErr ret = S9_OK;

    unsigned char S = msgRecv.getHeader().S;
    unsigned char F = msgRecv.getHeader().F;

    if(S == 1)
    {
        if (F == 1)
        {
            ret = processS1F1(msgRecv, msgSend);
        }
        else if(F == 3)
        {
            ret = processS1F3(msgRecv, msgSend);
        }
        else if(F == 11)
        {
            ret = processS1F11(msgRecv, msgSend);
        }
        else if(F == 13)
        {
            ret = processS1F13(msgRecv, msgSend);
        }
        else if(F == 15)
        {
            ret = processS1F15(msgRecv, msgSend);
        }
        else if(F == 17)
        {
            ret = processS1F17(msgRecv, msgSend);
        }
        else if(F == 65)   // ST "standard" addition
        {
            // If ECV "ConfigConnect" value is 1 S1F65 is going to be used for establishing communication
            // (instead of SEMI standard S1F13) (aararaty)
            ret = processS1F65(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 2)
    {
        if (F == 13)
        {
            ret = processS2F13(msgRecv, msgSend);
        }
        else if (F == 15)
        {
            ret = processS2F15(msgRecv, msgSend);
        }
        else if (F == 17)
        {
            ret = processS2F17(msgRecv, msgSend);
        }
        else if (F == 23)
        {
            ret = processS2F23(msgRecv, msgSend);
        }
        else if (F == 25)
        {
            ret = processS2F25(msgRecv, msgSend);
        }
        else if (F == 29)
        {
            ret = processS2F29(msgRecv, msgSend);
        }
        else if (F == 31)
        {
            ret = processS2F31(msgRecv, msgSend);
        }
        else if (F == 33)
        {
            ret = processS2F33(msgRecv, msgSend);
        }
        else if (F == 35)
        {
            ret = processS2F35(msgRecv, msgSend);
        }
        else if (F == 37)
        {
            ret = processS2F37(msgRecv, msgSend);
        }
        else if(F == 39)
        {
            // ST "standard" (aararaty)
            // "The host may send this Inquire/Grant transaction preceeding multi-block S2F33 or S2F35.
            // The equipment acepts it,but ignores it. commits  no resources, and initiates no Conversation Timeout. 
            // The equipmrnt accepts multiblock S2F33 or S2F35 even if not preceeded by the Inquire/Grant."
            // (From Gem_HIS_UsrMan_Unison.pdf - ST requirements )
            ret = processS2F39(msgRecv, msgSend);
        }
        else if (F == 41)
        {
            ret = processS2F41(msgRecv, msgSend);
        }
        else if (F == 43)
        {
            ret = processS2F43(msgRecv, msgSend);
        }
        else if (F == 45)
        {
            ret = processS2F45(msgRecv, msgSend);
        }
        else if (F == 47)
        {
            ret = processS2F47(msgRecv, msgSend);
        }
        else if (F == 49)
        {
            ret = processS2F49(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 5)
    {
        if (F == 3)
        {
            ret = processS5F3(msgRecv, msgSend);
        }
        else if (F == 5)
        {
            ret = processS5F5(msgRecv, msgSend);
        }
        else if (F == 7)
        {
            ret = processS5F7(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 6)
    {
        if (F == 15)
        {
            ret = processS6F15(msgRecv, msgSend);
        }
        else if (F == 17)
        {
            ret = processS6F17(msgRecv, msgSend);
        }
        else if (F == 19)
        {
            ret = processS6F19(msgRecv, msgSend);
        }
        else if (F == 21)
        {
            ret = processS6F21(msgRecv, msgSend);
        }
        else if (F == 23)
        {
            ret = processS6F23(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 7)
    {
        if (F == 1)
        {
            ret = processS7F1(msgRecv, msgSend);
        }
        else if (F == 3)
        {
            ret = processS7F3(msgRecv, msgSend);
        }
        else if (F == 5)
        {
            ret = processS7F5(msgRecv, msgSend);
        }
        else if (F == 17)
        {
            ret = processS7F17(msgRecv, msgSend);
        }
        else if (F == 19)
        {
            ret = processS7F19(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 10)
    {
        if (F == 3)
        {
            ret = processS10F3(msgRecv, msgSend);
        }
        else if (F == 5)
        {
            ret = processS10F5(msgRecv, msgSend);
        }
        else if (F == 9)  // ST "standard" added (aararaty)
        {
            ret = processS10F9(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 13)
    {
        if (F == 1)
        {
            ret = processS13F1(msgRecv, msgSend);
        }
        else if (F == 3)
        {
            ret = processS13F3(msgRecv, msgSend);
        }
        else if (F == 5)
        {
            ret = processS13F5(msgRecv, msgSend);
        }
        else if (F == 7)
        {
            ret = processS13F7(msgRecv, msgSend);
        }
        else if (F == 9)
        {
            ret = processS13F9(msgRecv, msgSend);
        }
        else if (F == 13)
        {
            ret = processS13F13(msgRecv, msgSend);
        }
        else if (F == 15)
        {
            ret = processS13F15(msgRecv, msgSend);
        }
        else
        {
            //all other functions of this stream are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else
    {
        //all other streams are undefined, 
        //therefore an error
        ret = S9_USN;
    }


    return ret;
}

eMsgErr EquipAPIMsg::onSECSMsgSecRecv(const ASMsg& msgRecv)
{
    eMsgErr ret = S9_OK;

    unsigned char S = msgRecv.getHeader().S;
    unsigned char F = msgRecv.getHeader().F;

    if(S == 1)
    {
        if (F == 2)
        {
            ret = processS1F2(msgRecv);
        }
        else if (F == 14)
        {
            ret = processS1F14(msgRecv);
        }
        else if (F == 66) // ST "standard" 
        {
            // If ECV "ConfigConnect" value is 1 S1F65/S1F66 is going to be used for establishing communication
            // (instead of SEMI standard S1F13/S1F14) (aararaty)
            ret = processS1F66(msgRecv);
        }
        else
        {
            //all other functions are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else if(S == 6)
    {
        if(F == 4   ||  
           F == 10  ||
           F == 12  ||
           F == 14)
        {
            ret = processS6F12(msgRecv);
        }
        else
        {
            //all other functions are undefined, 
            //therefore an error
            ret = S9_UFN;
        }
    }
    else
    {
        //all other streams are undefined, 
        //therefore an error
        ret = S9_USN;
    }

    return ret;
}

void EquipAPIMsg::afterSECSMsgPrmRecv(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //Post processing of offline request/online request (S1F15/S1F17),
    //We can not do it in the process message functions, since
    //we need first to send reply to the corresponding message
    //and then only to perform these steps

    unsigned char S = msgRecv.getHeader().S;
    unsigned char F = msgRecv.getHeader().F;

    if (S == 1)
    {
        if (F == 15)
        {
            SECS_BYTE OFLACK = onOfflineAck();
            if (OFLACK == 0)
            {
                //SECS_B ACKC6;           
                //m_pCfg->setEvent("GemEquipOffline", ACKC6);
                if (m_pSMControl->signalS1F15Receive() != cgSE_OK)
                {
                    onError("EMSG", "Unable to signal S1F15 receive");
                }
            }
        }
        else if (F == 17)
        {
            SECS_BYTE ONLACK = onOnlineAck();
            if (ONLACK == 0)
            {
                if (m_pSMControl->signalS1F17Receive() != cgSE_OK)
                {
                    onError("EMSG", "Unable to signal S1F17 receive");
                }

                SECS_B ACKC6;
                eCGControlState CntlState = m_pSMControl->getState();
                if (CntlState == cgOnlineLocal)
                {
                    m_pCfg->setEvent("GemControlStateLocal", ACKC6);
                }
                else if (CntlState == cgOnlineRemote)
                {
                    m_pCfg->setEvent("GemControlStateRemote", ACKC6);
                }
            }
        }
    }
    else if(S == 6)
    {
        if(F == 23)
        {
            SECS_U1 RSDC = 0;
            msgRecv.getDataC()->GetFirstValueEx(SEMI_U1, &RSDC, 1);
            eCGSpoolState sstate = m_pSMSpool->getSpoolState();

            if (sstate != cgSpoolInactive &&
                sstate != cgTransmitSpool)
            {
                if (m_pSMSpool->deactivate(RSDC != 0) != cgSE_OK)
                {
                    onError("EMSG", "Unable to deactivate the spool");
                }
            }
        }
    }
    else if(S == 13)
    {
        if(F == 1)
        {
            char szDSName[MAX_DSNAME_STR + 1];
            SECS_COUNT nCount = msgRecv.getDataC()->GetNextValue(SEMI_A, 
                szDSName);
            szDSName[nCount] = '\0';

            SECS_B ACKC13 = onDSSend(szDSName);
            if(ACKC13 != 0)
            {
                onError("EMSG", "Unable to download a data set from host");
            }
        }
    }
}

eMsgErr EquipAPIMsg::processS1F1(const ASMsg& msgRecv, ASMsg& msgSend)
{
    // ST "standard" addition (aararaty)
    //---------------------------------------
    SECS_U1 ecConfigConnect = 0;
    m_pCfg->getVarValue("GemConfigConnect", &ecConfigConnect);
    if(ecConfigConnect == 0)
    {
        // If EC "GemConfigConnect" is 0, then F1/F2 can be used for establish communication
        // To resolve the ambiguity (because it may be sent for other purposes too)
        // we check if communication is currently not established
        if (m_pSMEstabComm->getInitCommState() == cgCommDisabled)
        {
            SECS_B COMMACK = 0;

            //Ask the equipment if communications can be established
            COMMACK = onCommAck();

            //signal, that HOST is connected
            m_pSMEstabComm->signalEstablishComm(COMMACK);
        }
    }
    //---------------------------------------- (aararaty)

    if(msgRecv.getHeader().W)
    {
        //GET the MDLN and SOFTREV variables value
        const char* pszMDLN = getMDLN();
        const char* pszSOFTREV = getSOFTREV();

        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_A, pszMDLN, 
            (SECS_COUNT)strlen(pszMDLN));

        msgSend.getData()->SetNextValue(SEMI_A, pszSOFTREV, 
            (SECS_COUNT)strlen(pszSOFTREV));
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS1F3(const ASMsg& msgRecv, ASMsg& msgSend)
{
    ListVID listVID;
    SECS_U4 nVID;

    //bool bVarTypeCheck = false;

    //received message
    if(SEMI_L == msgRecv.getDataC()->GetDataType())
    {
        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
        if (nCount)
        {
            //bVarTypeCheck = true;
            
            //request specified VID's
            for (SECS_COUNT i = 0; i < nCount; ++i)
            {
                nVID = 0;
                eSEMISecsType  type = msgRecv.getDataC()->GetNextDataType();
    
                if (!isSupportedIDType(type))
                {
                    return S9_IDN;
                }
    
                msgRecv.getDataC()->GetNextValue(type, &nVID);
                listVID.push_back(nVID);
            }
        }
        else
        {
            //request all SVID's
            m_pCfg->getAllVIDList(listVID);
        }
    }
    else if(SEMI_U4 == msgRecv.getDataC()->GetDataType())
    {
        // SECS_COUNT nCount = msgRecv.getDataC()->GetCurDataCount(); //GetCurDataCount();

        // Do not know how safely get nCount from the first DataItem before calling GetFirstValue.
        // As a temporary solution just create us enough long buffer
        SECS_U4  pVIDs[200];  // more than total # variables we have

        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_U4, pVIDs);

        if (nCount)
        {
            for (SECS_COUNT i = 0; i < nCount; ++i)
            {
                listVID.push_back(pVIDs[i]);
            }
        }
        else
        {
            return S9_UNKNOWN;
        }
    }
    else
    {
        return S9_IDN;
    }

    if(msgRecv.getHeader().W)
    {
        //message to be sent
        SECS_COUNT nVarCount = (SECS_COUNT)listVID.size();

        msgSend.getData()->SetFirstValue(SEMI_L, NULL, nVarCount);
         
        for (ListVID::iterator iter = listVID.begin(); 
            iter != listVID.end(); 
            ++iter)
        {
            try
            {
                // ST "standard" support for exceptional behavior of Equipment Constant VID 5 "DeviceName"
                if(*iter == ST_DEVICENAME_EC_VID)
                {
                    char szBuffer[256];
                    SECS_COUNT nPos = m_pCfg->getVarValue(ST_DEVICENAME_EC_VID, szBuffer);
                    szBuffer[nPos] = '\0';  // <-- for debug purposes
                    if(nPos == 0)
                    {
                        // Insert current tester name instead of empty value
                        const std::string& strTesterName = getTesterName();
                        msgSend.getData()->SetNextValue(SEMI_A, strTesterName.c_str(), strTesterName.size());

                        continue;
                    }
                }
                else if(*iter == ST_CLOCK_SV_VID   ||   *iter == ST_TIME_SV_VID)
                {
                    // Force values of "GemTime" and "GemDateTime" be refreshed
                    char szDateTime[MAX_TIMESTAMP_STR + 1];
                    SECS_COUNT nCount = m_pCfg->getVarValue(*iter, szDateTime);
                    szDateTime[nCount] = '\0';  // <-- for debug purposes
                    msgSend.getData()->SetNextValue(SEMI_A, szDateTime, nCount);

                    continue;
                }

                const CfgItemVAR* pVar = m_pCfg->getCfgItemVAR(*iter);
                /*
                if (bVarTypeCheck)
                {
                    if (pVar->getVarType() != cgSV)
                    {
                        msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */

                if(pVar->getAccessType() == cgPUBLIC) //   &&   pVar->getVarType() == cgEC)
                {
                    msgSend.getData()->CatDataItem(&pVar->getValue());
                }
                else
                {
                    throw CGEMErr();
                }
            }
            catch(CGEMErr const&)
            {
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
            }

        }
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS1F11(const ASMsg& msgRecv, ASMsg& msgSend)
{
    ListVID listVID;
    SECS_U4 nVID;

    //bool bVarTypeCheck = false;
    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //bVarTypeCheck = true;
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;
            eSEMISecsType  type = msgRecv.getDataC()->GetNextDataType();

            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }
            msgRecv.getDataC()->GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all VID's
        // m_pCfg->getAllVIDList(listVID);
        m_pCfg->getVIDList(listVID, cgSV, true);
    }

    if(msgRecv.getHeader().W)
    {
        //message to be sent
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 
            (SECS_COUNT)listVID.size());

        for (ListVID::iterator iter = listVID.begin(); 
            iter != listVID.end(); 
            ++iter)
        {
            try
            {
                const CfgItemVAR* pVar = m_pCfg->getCfgItemVAR(*iter);
                /*
                if (bVarTypeCheck)
                {
                    if (pVar->getVarType() != cgSV)
                    {
                        msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */

                if(pVar->getAccessType() == cgPUBLIC) //   &&   pVar->getVarType() == cgSV)
                {
                    VID nID = pVar->getID();
                    const char* pszRefName  = pVar->getRefName();
                    const char* pszUnits    = pVar->getUnits();

                    msgSend.getData()->SetNextValue(SEMI_L, NULL, 3);
                    msgSend.getData()->SetNextValue(SEMI_U4, &nID, 1);
                    msgSend.getData()->SetNextValue(SEMI_A, (void*)pszRefName, 
                        (SECS_COUNT)strlen(pszRefName));
                    msgSend.getData()->SetNextValue(SEMI_A, (void*)pszUnits, 
                        (SECS_COUNT)strlen(pszUnits));
                }
                else
                {
                    throw CGEMErr();
                }
            }
            catch(CGEMErr const&)
            {
                VID nID = 0;
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 3);
                
                msgSend.getData()->SetNextValue(SEMI_U4, &nID, 1);
                msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
            }
        }
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS1F13(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    //A zero length list should be received from host
    if (msgRecv.getDataC()->GetDataType() != SEMI_L ||
        msgRecv.getDataC()->GetCount() != 0)
    {
        return S9_IDN;
    }   

    //GET the MDLN and SOFTREV variables value
    const char* pszMDLN     = getMDLN();
    const char* pszSOFTREV  = getSOFTREV();
    SECS_B COMMACK = 0;

    //ASK the equipment if communications can be established
    COMMACK = onCommAck();
    
    //signal, that HOST is connected
    m_pSMEstabComm->signalEstablishComm(COMMACK);

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &COMMACK, 1);
        msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_A, 
            pszMDLN, (SECS_COUNT)strlen(pszMDLN));
        msgSend.getData()->SetNextValue(SEMI_A, 
            pszSOFTREV, (SECS_COUNT)strlen(pszSOFTREV));
    }
        
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS1F15(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //ASK the equipment if can go off-line
    SECS_BYTE OFLACK = onOfflineAck();

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &OFLACK, 1);
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS1F17(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //ASK the equipment if can go offline
    SECS_B ONLACK = onOnlineAck();
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ONLACK, 1);
    }

    return S9_OK;
}


// ST "standatd" addition
// If ECV "ConfigConnect" value is 1 S1F65 is going to be used for establishing communication
// (instead of SEMI standard S1F13) (aararaty)
// The format and reply are the same as for S1F13, however the equipment should also 
// accept (S1F65 W .)
eMsgErr EquipAPIMsg::processS1F65(const ASMsg& msgRecv, ASMsg& msgSend)
{
    // ST "standatd" addition (aararaty)
    // The equipment should also accept (S1F65 W .) (only header) for this function.
    // So, do not check for empty list (SEMI_L type) data

//    //received message
//    //A zero length list should be received from host
//    if (msgRecv.getDataC()->GetDataType() != SEMI_L ||
//        msgRecv.getDataC()->GetCount() != 0)
//    {
//        return S9_IDN;
//    }

    //GET the MDLN and SOFTREV variables value
    const char* pszMDLN     = getMDLN();
    const char* pszSOFTREV  = getSOFTREV();
    SECS_B COMMACK = 0;

    //ASK the equipment if communications can be established
    COMMACK = onCommAck();
    
    //signal, that HOST is connected
    m_pSMEstabComm->signalEstablishComm(COMMACK);

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &COMMACK, 1);
        msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_A, 
            pszMDLN, (SECS_COUNT)strlen(pszMDLN));
        msgSend.getData()->SetNextValue(SEMI_A, 
            pszSOFTREV, (SECS_COUNT)strlen(pszSOFTREV));
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F13(const ASMsg& msgRecv, ASMsg& msgSend)
{
    ListVID listVID;
    SECS_U4 nVID;

    //bool bVarTypeCheck = false;

    //received message
    if(SEMI_L == msgRecv.getDataC()->GetDataType())
    {
        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
        if (nCount)
        {
            //bVarTypeCheck = true;
            //request specified ECID's
            for (SECS_COUNT i = 0; i < nCount; i++)
            {
                nVID = 0;
                eSEMISecsType  type = msgRecv.getDataC()->GetNextDataType();
    
                if (!isSupportedIDType(type))
                {
                    return S9_IDN;
                }
                msgRecv.getDataC()->GetNextValue(type, &nVID);
                listVID.push_back(nVID);
            }
        }
        else
        {
            //request all ECID's
            m_pCfg->getVIDList(listVID, cgEC);
        }
    }
    else if(SEMI_U4 == msgRecv.getDataC()->GetDataType())
    {
        // SECS_COUNT nCount = msgRecv.getDataC()->GetCurDataCount(); //GetCurDataCount();

        // Do not know how safely get nCount from the first DataItem before calling GetFirstValue.
        // As a temporary solution just create us enough long buffer
        SECS_U4  pVIDs[200];  // more than total # variables we have

        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_U4, pVIDs);

        if (nCount)
        {
            for (SECS_COUNT i = 0; i < nCount; ++i)
            {
                listVID.push_back(pVIDs[i]);
            }
        }
        else
        {
            return S9_UNKNOWN;
        }
    }
    else
    {
        return S9_IDN;
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 
            (SECS_COUNT)listVID.size());

        for (ListVID::iterator iter = listVID.begin(); 
            iter != listVID.end(); 
            ++iter)
        {
            try
            {
                // ST "standard" support for exceptional behavior of Equipment Constant VID 5 "DeviceName"
                if(*iter == ST_DEVICENAME_EC_VID)
                {
                    char szBuffer[256];
                    SECS_COUNT nPos = m_pCfg->getVarValue(ST_DEVICENAME_EC_VID, szBuffer);
                    szBuffer[nPos] = '\0'; // <-- for debug purposes
                    if(nPos == 0)
                    {
                        // Insert current tester name instead of empty value
                        const std::string& strTesterName = getTesterName();
                        msgSend.getData()->SetNextValue(SEMI_A, strTesterName.c_str(), strTesterName.size());

                        continue;
                    }
                }
                else if(*iter == ST_CLOCK_SV_VID   ||   *iter == ST_TIME_SV_VID)
                {
                    // Force values of "GemTime" and "GemDateTime" be refreshed
                    char szDateTime[MAX_TIMESTAMP_STR + 1];
                    SECS_COUNT nCount = m_pCfg->getVarValue(*iter, szDateTime);
                    szDateTime[nCount] = '\0'; // <-- for debug purposes
                    msgSend.getData()->SetNextValue(SEMI_A, szDateTime, nCount);

                    continue;
                }

                const CfgItemVAR* pCfgItemVar = m_pCfg->getCfgItemVAR(*iter);
                /*
                if (bVarTypeCheck)
                {
                    if (pCfgItemVar->getVarType() != cgEC)
                    {
                        msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */
                msgSend.getData()->CatDataItem(&pCfgItemVar->getValue());
            }
            catch(CGEMErr const&)
            {
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
            }
        }
    } 

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F15(const ASMsg& msgRecv, ASMsg& msgSend)
{
    ListVID listVID;
    SECS_U4 nVID;

    SECS_B  EAC = 0;    // return code 
                        // 0 - accepted
                        // 1 - denied, at least one constant does not exist
                        // 2 - denied, busy
                        // 3 - denied, at least one constant out of range
                        // 4-63 - reserved, other equipment specific error


    // first step: checking, if all requested constants exist and 
    // it is possible to set the new value for requested vars

    //received message
    SECS_COUNT nVarCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (!nVarCount)
    {
        return S9_IDN;
    }

    //request specified ECID's
    for (SECS_COUNT i = 0; i < nVarCount; i++)
    {
        SECS_COUNT nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
        if (nCount != 2)
        {
            return S9_IDN;
        }

        //get the ECID
        nVID = 0;
        eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
        SECS_COUNT n = msgRecv.getDataC()->GetNextValue(type, &nVID);

        //get the value
        type = msgRecv.getDataC()->GetNextDataType();
        n = msgRecv.getDataC()->GetNextDataCount();

        char* pBuf = new char[CDataItem::GetSECSTypeSize(type)*n];
        CDataItem diRecvVal;

        try 
        {
            n = msgRecv.getDataC()->GetNextValue(type, pBuf);
            diRecvVal.SetValue(type, pBuf, n);
        }
        catch (SECSError::SECS_error const&)
        {
            delete[] pBuf;
            throw;
        }

        delete[] pBuf;

        EAC = checkECVar(diRecvVal, nVID);

        if (EAC)
        {
            //EAC is not 0, so we need to break message 
            //processing and return the EAC
            //in S2F16
            break;
        }
    }

    // second step: if request is accepted set the variable value
    if (EAC == 0)
    {
        SECS_COUNT nVarCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
        for (SECS_COUNT i = 0; i < nVarCount; i++)
        {
            msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
            //get the ECID
            nVID = 0;
            eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
            SECS_COUNT n = msgRecv.getDataC()->GetNextValue(type, &nVID);

            //get the value
            type = msgRecv.getDataC()->GetNextDataType();
            n = msgRecv.getDataC()->GetNextDataCount();

            char* pBuf = new char[CDataItem::GetSECSTypeSize(type)*n];
            CDataItem diRecvVal;

            try
            {
                n = msgRecv.getDataC()->GetNextValue(type, pBuf);
                diRecvVal.SetValue(type, pBuf, n);
            }
            catch(SECSError::SECS_error const&)
            {
                delete[] pBuf;
                throw;
            }

            delete[] pBuf;

            EAC = m_pCfg->setVarValueHOST(nVID, diRecvVal);
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &EAC, 1);
    }

    return S9_OK;
}

SECS_B EquipAPIMsg::checkECVar(const CDataItem& diRecvVal, VID nVID)
{
    SECS_B  EAC = 0;// return code 
                    // 0 - accepted
                    // 1 - denied, at least one constant does not exist
                    // 2 - denied, busy
                    // 3 - denied, at least one constant out of range
                    // 4-63 - reserved, other equipment specific error
    try
    {
        const CfgItemVAR* pVar = m_pCfg->getCfgItemVAR(nVID);
        //step a: if EC
        if (pVar->getVarType() == cgEC &&
            pVar->getAccessType() == cgPUBLIC)
        {
            //values are compatible
            if (pVar->getDataType() == diRecvVal.GetDataType())
            {
                if (pVar->getDataType() == SEMI_A)
                {
                    //we need to compare the current 
                    //length of data item and length of stored 
                    //ecVar
                    if (pVar->getMinCount() == pVar->getMaxCount())
                    {
                        //min max are equal
                        if (diRecvVal.GetCount() != pVar->getMinCount())
                        {
                            EAC = 3;
                        }
                    }
                    else
                    {   
                        if ((diRecvVal.GetCount() < pVar->getMinCount()) ||
                            (diRecvVal.GetCount() > pVar->getMaxCount()))
                        {
                            EAC = 3;
                        }
                    }
                }
                else
                {
                    if (pVar->getMinCount() == 1 && pVar->getMaxCount() == 1)
                    {
                        if (diRecvVal.GetCount() == 1)
                        {
                            CfgItemEC* pECVar = (CfgItemEC*)pVar;

                            //then we must check if the variable in database
                            //has assigned values by default(value, min value, 
                            //max value)
                            //the count should not be 0

                            const CDataItem& diMin = pECVar->getMinValue();
                            const CDataItem& diMax = pECVar->getMaxValue();

                            if (!diMin.IsEmpty() && 
                                !diMax.IsEmpty() &&
                                 diMin.GetCount() != 0 && 
                                 diMax.GetCount() != 0)
                            {
                                if ((diRecvVal < pECVar->getMinValue()) || 
                                    (diRecvVal > pECVar->getMaxValue()))
                                {
                                    EAC = 3;
                                }
                            }
                        }
                        else
                        {
                            EAC = 3;
                        }
                    }
                    else
                    {
                        if ((diRecvVal.GetCount() < pVar->getMinCount()) ||
                            (diRecvVal.GetCount() > pVar->getMaxCount()))
                        {
                            EAC = 3;
                        }

                    }
                }
            }
            else
            {
                //types are incompatible
                //denied, at least one constant out of range
                EAC = 3;
            }
        }
        else
        {
            //variable with given ID exists in db, but not an EC
            EAC = 1;
        }

    }
    catch(CGEMErr const&)
    {
        //variable with given ID does not exist in db
        EAC = 1;
    }

    return EAC;
}

eMsgErr EquipAPIMsg::processS2F17(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //GET the GemDateTime variable value
        char szDateTime[MAX_TIMESTAMP_STR + 1];
        SECS_COUNT nCount = m_pCfg->getVarValue("GemTime", szDateTime);
        szDateTime[nCount] = '\0';  // <-- for debug purposes
        
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_A, szDateTime, 
            (SECS_COUNT)strlen(szDateTime));
    }   
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F23(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B  TIAACK = 0; // return code 

                        //0 = Everything correct
                        //1 = Too many SVIDs
                        //2 = No more traces allowed
                        //3 = Invalid period
                        //>3 = Equipment-specified error
                        //4-63 Reserved


    

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 5)
    {
        return S9_IDN;
    }

    ListVID listVID;
    eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();

    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }

    unsigned int uiTRID = 0;
    msgRecv.getDataC()->GetNextValue(type, &uiTRID);        

    //received message
    if (msgRecv.getDataC()->GetNextDataType() != SEMI_A ||
        !(msgRecv.getDataC()->GetNextCount() == MIN_DSPER_STR ||
        msgRecv.getDataC()->GetNextCount() == MAX_DSPER_STR))
    {
        return S9_IDN;
    }

    char DSPER[MAX_DSPER_STR + 1]; //time format hhmmsscc or hhmmss
    nCount = msgRecv.getDataC()->GetNextValue(SEMI_A, DSPER);
    DSPER[nCount] = '\0';

    bool bCorrect = true;
    for (size_t i = 0; i < strlen(DSPER); ++i)
    {
        if(!isdigit(DSPER[i]))
        {
            bCorrect = false;
            break;
        }
    }
    
    if(bCorrect)
    {
        //getting the trace period in milliseconds
        unsigned int uiH = 0;
        unsigned int uiM = 0;
        unsigned int uiS = 0;

        sscanf(DSPER, "%2u%2u%2u", &uiH, &uiM, &uiS);

        if((uiH >=0 && uiH <= 23) &&
        (uiM >= 0 && uiM <= 59) &&
        (uiS >= 0 && uiS <= 59))
        {
            //in milliseconds
            unsigned int uiDSPER = 1000 * uiS + 60000 * uiM + 36000000 * uiH;

            type = msgRecv.getDataC()->GetNextDataType();
            
            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }

            unsigned int uiTOTSMP = 0;
            msgRecv.getDataC()->GetNextValue(type, &uiTOTSMP); 

            type = msgRecv.getDataC()->GetNextDataType();
            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }

            unsigned int uiREPGSZ = 0;
            msgRecv.getDataC()->GetNextValue(type, &uiREPGSZ);

            VID uiID;
            bool bAllVIDValid = true;

            // There seem to be a bug in getting correct data type in case of nested list/array in
            // CDataItem object (GetDataType() returns SEMI_L for array in nested case instead of an array type).
            // A temporary work around solution is used at the moment for this case to process non-standard
            // format with U4[] array instead of L[] list.
            type = msgRecv.getDataC()->GetNextDataType();

            if(SEMI_L == msgRecv.getDataC()->GetDataType()  &&  type == SEMI_L)
            {
                nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
                
                for (SECS_COUNT i = 0 ; i < nCount; ++i)
                {
                    uiID = 0;
                    type = msgRecv.getDataC()->GetNextDataType();
                    msgRecv.getDataC()->GetNextValue(type, &uiID);             
                    if (!m_pCfg->isVarExist(uiID))
                    {
                        bAllVIDValid = false;
                        TIAACK = 5;
                        break;
                    }
                    listVID.push_back(uiID);
                }
            }
            else if(SEMI_U4 == type) //msgRecv.getDataC()->GetDataType())
            {
                // SECS_COUNT nCount = msgRecv.getDataC()->GetCurDataCount(); //GetCurDataCount();

                // Do not know how safely get nCount from the first DataItem before calling GetFirstValue.
                // As a temporary solution just create us enough long buffer
                SECS_U4  pVIDs[200];  // more than total # variables we have

                nCount = msgRecv.getDataC()->GetNextValue(SEMI_U4, pVIDs);  // GetFirstValue(SEMI_U4, pVIDs);

                if (nCount)
                {
                    for (SECS_COUNT i = 0; i < nCount; ++i)
                    {
                        if (!m_pCfg->isVarExist(pVIDs[i]))
                        {
                            bAllVIDValid = false;
                            TIAACK = 5;
                            break;
                        }
                        listVID.push_back(pVIDs[i]);
                    }
                }
                else
                {
                    return S9_UNKNOWN;
                }
            }
            else
            {
                return S9_IDN;
            }

            if (bAllVIDValid)
            {
                TIAACK = m_pCfg->traceInitialize(uiTRID,
                    uiDSPER, uiTOTSMP, uiREPGSZ, listVID);
            }
        }
        else
        {
            TIAACK = 3;
        }
    }
    else
    {
        TIAACK = 3;
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &TIAACK, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F25(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    if(msgRecv.getDataC()->GetDataType() != SEMI_B)
    {
        return S9_IDN;
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //received message
        SECS_COUNT nCount = msgRecv.getDataC()->GetCount();
        if (!nCount)
        {
            return S9_IDN;
        }

        SECS_BYTE* pBuf = new SECS_BYTE[nCount];

        nCount = msgRecv.getDataC()->GetFirstValue(SEMI_B, pBuf);
        msgSend.getData()->SetFirstValue(SEMI_B, pBuf, nCount);

        delete[] pBuf;   
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F29(const ASMsg& msgRecv, ASMsg& msgSend)
{
    ListVID listVID;
    SECS_U4 nVID;

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;
            eSEMISecsType  type = msgRecv.getDataC()->GetNextDataType();

            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }

            msgRecv.getDataC()->GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all ECID's
        m_pCfg->getVIDList(listVID, cgEC);
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 
            (SECS_COUNT)listVID.size());

        ListVID::iterator iter;

        for (iter = listVID.begin(); 
            iter != listVID.end(); 
            ++iter)
        {
            try
            {
                const CfgItemVAR* pVar = m_pCfg->getCfgItemVAR(*iter);
                if (pVar->getVarType() == cgEC &&
                    pVar->getAccessType() == cgPUBLIC)
                {
                    CfgItemEC* pECVar = (CfgItemEC*)pVar;

                    VID uiID = pECVar->getID();
                    const char* pszRefName = pECVar->getRefName();
                    const CDataItem& diMinVal = pECVar->getMinValue();
                    const CDataItem& diMaxVal = pECVar->getMaxValue();
                    const CDataItem& diDefVal = pECVar->getDefaultValue();
                    const char* pszUnits =   pECVar->getUnits();

                    msgSend.getData()->SetNextValue(SEMI_L, NULL, 6);
                    msgSend.getData()->SetNextValue(SEMI_U4, &uiID, 1);
                    msgSend.getData()->SetNextValue(SEMI_A, (void*)pszRefName, 
                        (SECS_COUNT)strlen(pszRefName));

                    msgSend.getData()->CatDataItem(&diMinVal);
                    msgSend.getData()->CatDataItem(&diMaxVal);
                    msgSend.getData()->CatDataItem(&diDefVal);

                    msgSend.getData()->SetNextValue(SEMI_A, (void*)pszUnits, 
                        (SECS_COUNT)strlen(pszUnits));
                }
                else
                {
                    throw CGEMErr();
                }
            }
            catch(CGEMErr const&)
            {
                // ST "standard" extension
                // In case of invalid VID ampty list is returned instead of L[6]

                msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);

                #if 0
                    // Former implementation
                    VID uiID = 0;
                    msgSend.getData()->SetNextValue(SEMI_L, NULL, 6);
    
                    msgSend.getData()->SetNextValue(SEMI_U4, &uiID, 1);
                    msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                    msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                    msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                    msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                    msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
                #endif
            }
        }
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F31(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    if (msgRecv.getDataC()->GetDataType() != SEMI_A ||
        !(msgRecv.getDataC()->GetCount() == 16 ||
          msgRecv.getDataC()->GetCount() == 12))
    {
        return S9_IDN;
    }

    char szDateTime[MAX_TIMESTAMP_STR + 1];
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_A, 
        szDateTime);
    szDateTime[nCount] = '\0';

    SECS_BYTE TIACK = 1;    //0 = OK
                            //1 = Error, not done
                            //2-63 Reserved

    //ASK the equipment to set date & time
    TIACK = onTIAC(szDateTime, nCount);
        
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &TIACK, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F33(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_BYTE DRACK = 0;    //0 = Accept
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one RPTID already defined
                            //4 = Denied. At least VID does not exist
                            //>4 = Other errors
                            //5-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    ListVID lstRPTID;
    //STEP 1: reading DATAID
    const SECS_U4* pU4DataID = readDATAID(*msgRecv.getDataC());
    if(pU4DataID) // ST "standard" support for "DataID" SV variable
    {
        m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
    }

    //STEP 2: reports lists
    SECS_COUNT nRepCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    if (nRepCount == 0)
    {
        //need to delete all report definitions and associated links
        try
        {
            m_pCfg->deleteAllReports();
        }
        catch (CGEMErr const&) 
        {
            DRACK = 2;                
        }
    }
    else
    {
        for (SECS_COUNT i = 0; i < nRepCount; ++i)    
        {
            nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
            if (nCount != 2)
            {
                return S9_IDN;
            }

            //STEP 3: reading RPTID(format 20, 3(), 5())
            eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }
            
            RPTID uiRPTID = 0;
            nCount = msgRecv.getDataC()->GetNextValue(type, &uiRPTID);

            //STEP 4: reading VID list
            SECS_COUNT nVIDCount = msgRecv.getDataC()->GetNextValue(SEMI_L, 
                NULL);

            if (nVIDCount == 0)
            {
                //need to delete report definition and associated links
                try
                {
                    MapRep::iterator iterDel;
                    m_pCfg->deleteReport(uiRPTID, iterDel);
                }
                catch(CGEMErr const&)
                {
                    DRACK = 2;
                }
            }
            else
            {
                ListVID lstVID;
                for (SECS_COUNT j = 0; j < nVIDCount; ++j)
                {
                    type = msgRecv.getDataC()->GetNextDataType();
                    if (!isSupportedIDType(type))
                    {
                        return S9_IDN;
                    }
                    
                    VID uiVID = 0; 
                    nCount = msgRecv.getDataC()->GetNextValue(type, &uiVID);

                    if (!m_pCfg->isVarExist(uiVID))
                    {
                        DRACK = 4;
                        break;
                    }
                    else
                    {
                        lstVID.push_back(uiVID);
                    }
                }

                if (DRACK == 0)
                {
                    DRACK = m_pCfg->defineReport(uiRPTID, lstVID);

                    if (DRACK != 0)
                    {
                        break;
                    }
                    else
                    {
                        //store the report id. At the end, we will
                        //examine the DRACK and if it is != 0 all
                        //new reports will be deleted, because
                        //S2F33 does not allow partial report definition
                        lstRPTID.push_back(uiRPTID);
                    }
                }
                else
                {
                    break;
                }
            }
        }
    }

    if (DRACK != 0)
    {
        for (ListVID::iterator iter = lstRPTID.begin(); 
             iter != lstRPTID.end(); 
             ++iter)
        {
            MapRep::iterator iterDel;
            m_pCfg->deleteReport(*iter, iterDel);
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &DRACK, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F35(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_BYTE LRACK = 0;//0 = Accepted
                        //1 = Denied. Insufficient space
                        //2 = Denied. Invalid format
                        //3 = Denied. At least one CEID link already defined
                        //4 = Denied. At least one CEID does not exist
                        //5 = Denied. At least one RPTID does not exist
                        //>5 = Other errors
                        //6-63 Reserved
    
    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    ListVID lstCEID;

    //STEP 1: reading DATAID
    const SECS_U4* pU4DataID = readDATAID(*msgRecv.getDataC());
    if(pU4DataID) // ST "standard" support for "DataID" SV variable
    {
        m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
    }
   
    //STEP 2: CEID lists
    SECS_COUNT nCEIDCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

    if (nCEIDCount == 0)
    {
        return S9_IDN;
    }
        
    for (SECS_COUNT i = 0; i < nCEIDCount; ++i)    
    {
        nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
        if (nCount != 2)
        {
            return S9_IDN;
        }

        //STEP 3: reading CEID(format 20, 3(), 5())
        eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
        if (!isSupportedIDType(type))
        {
            return S9_IDN;
        }
        
        VID uiCEID = 0;
        nCount = msgRecv.getDataC()->GetNextValue(type, &uiCEID);

        if (!m_pCfg->isCEExist(uiCEID))
        {
            LRACK = 4;
            break;    
        }

        //STEP 4: reading RPTID list
        SECS_COUNT nRPTCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
        if (nRPTCount == 0)
        {
            try
            {
                //disable reporting upon removing linked reports
                m_pCfg->setEventStatus(uiCEID, false);                

                //need to delete report definition and associated links
                m_pCfg->deleteCELinkedReport(uiCEID);
            }
            catch (CGEMErr const&) 
            {
                LRACK = 5;
            }
        }
        else
        {
            ListVID lstRPTID;
            for (SECS_COUNT j = 0; j < nRPTCount; ++j)
            {
                type = msgRecv.getDataC()->GetNextDataType();
                if (!isSupportedIDType(type))
                {
                    return S9_IDN;
                }
                
                VID uiRPTID = 0;
                nCount = msgRecv.getDataC()->GetNextValue(type, &uiRPTID);

                if (!m_pCfg->isRptExist(uiRPTID))
                {
                    LRACK = 5;
                    break;
                }

                lstRPTID.push_back(uiRPTID);
            }

            if (LRACK == 0)
            {
                try
                {
                    //disable reporting upon linking
                    m_pCfg->setEventStatus(uiCEID, false);          

                    LRACK = m_pCfg->linkReport(uiCEID, lstRPTID);
                }
                catch(CGEMErr const&)
                {
                    LRACK = 1;
                }

                if (LRACK != 0)
                {
                    break;
                }
                else
                {
                    //store the CE id. At the end, we will
                    //examine the LRACK and if it is != 0 all
                    //new report links will be deleted, because
                    //S2F35 does not allow partial report linking
                    lstCEID.push_back(uiCEID);
                }
            }
            else
            {
                break;
            }
        }
    }
    
    if (LRACK != 0)
    {
        for (ListVID::iterator iter = lstCEID.begin(); 
             iter != lstCEID.end(); 
             ++iter)
        {
            m_pCfg->deleteCELinkedReport(*iter);
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &LRACK, 1);   
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F37(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_BYTE ERACK = 0;//0 = Accepted
                        //1 = Denied. At least one CEID does not exist
                        //>1 = Other Errors
                        //2-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    bool bIsEnable = false;
    msgRecv.getDataC()->GetNextValue(SEMI_BOOL, &bIsEnable);

    SECS_COUNT nCEIDCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

    ListVID lstCEID;
    if (nCEIDCount == 0)
    {
        //all events should be enabled/disabled
        m_pCfg->getCEIDList(lstCEID);
    }
    else
    {
        VID uiCEID = 0;
        for(SECS_COUNT i = 0; i < nCEIDCount; ++i)
        {
            eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
            if (!isSupportedIDType(type))
            {
                return S9_IDN;
            }
            nCount = msgRecv.getDataC()->GetNextValue(type, &uiCEID);
            if (!m_pCfg->isCEExist(uiCEID))
            {
                ERACK = 1;
                break;    
            }
            lstCEID.push_back(uiCEID);
        }
    }
    if (ERACK == 0)
    {
        //we continue only if all given CEID exist.
        for (ListVID::iterator iter = lstCEID.begin(); 
             iter != lstCEID.end(); 
             ++iter)
        {
            m_pCfg->setEventStatus((*iter), bIsEnable);
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ERACK, 1);   
    }
    return S9_OK;
}


// ST "standard" extension (aararaty)
// "The host may send this Inquire/Grant transaction preceeding multi-block S2F33 or S2F35.
// The equipment acepts it,but ignores it. commits  no resources, and initiates no Conversation Timeout. 
// The equipment accepts multiblock S2F33 or S2F35 even if not preceeded by the Inquire/Grant."
// The equipment always sends GRANT value "0" with S2F40
// (From Gem_HIS_UsrMan_Unison.pdf - ST requirements )
eMsgErr EquipAPIMsg::processS2F39(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    //A zero length list should be received from host
    if (msgRecv.getDataC()->GetDataType() != SEMI_L)
    {
        return S9_IDN;
    }

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    // Ignore the data
    #if 0
        SECS_U4 dummy;
        for(SECS_COUNT i = 0; i < nCount; ++i)
        {
            if(SEMI_U4 != msgRecv.getDataC()->GetNextDataType())
            {
                return S9_IDN;
            }

            msgRecv.getDataC()->GetNextValue(SEMI_U4, &dummy);
        }
    #endif

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        SECS_BYTE GRANT = 0;  // Always accepted
        msgSend.getData()->SetFirstValue(SEMI_B, &GRANT, 1);   
    }

    return S9_OK;
}


eMsgErr EquipAPIMsg::processS2F41(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B HCACK = HCACK_OTHER;

    CDataItem diRespond;

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }
    
    //Ask the equipment to perform the remote command
    eMsgErr ret = onHostRemoteCommand(*msgRecv.getDataC(), diRespond, HCACK);
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &HCACK, 1);   

        if (HCACK != HCACK_WRONG_PARAM)
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
        }
        else
        {
            msgSend.getData()->CatDataItem(&diRespond);
        }
    }

    return ret;
}

eMsgErr EquipAPIMsg::processS2F43(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B RSPACK = 0;  //Reset Spooling Acknowledge
                        //0 = Acknowledge, spooling setup accepted
                        //1 = Spooling setup rejected
                        //2-63 Reserved

    std::list<CDataItem> lstErrStreams;

    //received message
    SECS_COUNT nSCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);


    //turn of spooling for all functions of all streams
    try
    {
        m_pSMSpool->setSpoolForAll(false);
    }
    catch (CGEMErr& GErr)
    {
        RSPACK = 1;
        onError("EMSG", GErr.what());
    }

    if (nSCount)
    {
        for(SECS_COUNT i = 0; i < nSCount; ++i)
        {
            SECS_COUNT nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

            if (nCount != 2)
            {
                return S9_IDN;
            }

            SECS_U1 S = 0;
            msgRecv.getDataC()->GetNextValue(SEMI_U1, &S);

            SECS_COUNT nFCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

            if (nFCount == 0)
            {
                //turn on spooling for all functions of stream S
                try
                {
                    eCGSpoolErr ret = m_pSMSpool->setSpoolForStream(S, true);

                    if (ret != cgSP_OK)
                    {
                        CDataItem diErr;
                        diErr.SetFirstValue(SEMI_L, NULL, 3);
                        diErr.SetNextValue(SEMI_U1, &S, 1);
                        diErr.SetNextValue(SEMI_B, &ret, 1);
                        diErr.SetNextValue(SEMI_L, NULL, 0);

                        lstErrStreams.push_back(diErr);

                        continue;
                    }
                }
                catch (CGEMErr& GErr)
                {
                    RSPACK = 1;
                    onError("EMSG", GErr.what());
                }
            }
            else
            {
                //A defined list of functions for a stream will
                //replace any previously selected functions.
                try
                {
                    eCGSpoolErr ret = m_pSMSpool->setSpoolForStream(S, false);

                    if (ret != cgSP_OK)
                    {
                        CDataItem diErr;
                        diErr.SetFirstValue(SEMI_L, NULL, 3);
                        diErr.SetNextValue(SEMI_U1, &S, 1);
                        diErr.SetNextValue(SEMI_B, &ret, 1);
                        diErr.SetNextValue(SEMI_L, NULL, nFCount);

                        for(SECS_COUNT j = 0; j < nFCount; ++j)
                        {
                            SECS_U1 F = 0;
                            msgRecv.getDataC()->GetNextValue(SEMI_U1, &F);
                            diErr.SetNextValue(SEMI_U1, &F, 1);
                        }

                        lstErrStreams.push_back(diErr);   

                        continue;
                    }
                }
                catch (CGEMErr& GErr)
                {
                    RSPACK = 1;
                    onError("EMSG", GErr.what());
                }

                try
                {
                    CDataItem diErr;
                    diErr.SetFirstValue(SEMI_L, NULL, 3);
                    diErr.SetNextValue(SEMI_U1, &S, 1);

                    //we will count the number of functions on which
                    //the setSpoolFor function will fail and we will keep the 
                    //functions number in the list, so at the end, if the list 
                    //is not empty(at least one error is detected) we will 
                    //add the number of list elements to the diErr and 
                    //sequentially the functions number on which setSpoolFor 
                    //fails. And finally, we will add this diErr to the 
                    //errorneus streams lstErrStreams list.

                    std::list<SECS_U1> lstErrFunctions;

                    eCGSpoolErr ret;
                    for(SECS_COUNT j = 0; j < nFCount; ++j)
                    {
                        SECS_U1 F = 0;
                        msgRecv.getDataC()->GetNextValue(SEMI_U1, &F);
                        ret = m_pSMSpool->setSpoolFor(S, F, true);   

                        if (ret != cgSP_OK)
                        {
                            lstErrFunctions.push_back(F);
                        }
                    }

                    if (!lstErrFunctions.empty())
                    {
                        diErr.SetNextValue(SEMI_B, &ret, 1);
                        diErr.SetNextValue(SEMI_L, NULL, 
                            (SECS_COUNT)lstErrFunctions.size());

                        std::list<SECS_U1>::iterator iterErrFn;
                        for(iterErrFn = lstErrFunctions.begin();
                            iterErrFn != lstErrFunctions.end();
                            ++iterErrFn)
                        {
                            diErr.SetNextValue(SEMI_U1, &(*iterErrFn), 1);
                        }

                        lstErrStreams.push_back(diErr);   
                        continue;
                    }
                }
                catch (CGEMErr& GErr)
                {
                    RSPACK = 1;
                    onError("EMSG", GErr.what());
                }
            }
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &RSPACK, 1);

        if (lstErrStreams.empty())
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
        }
        else
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 
                (SECS_COUNT)lstErrStreams.size());

            for(std::list<CDataItem>::iterator iter = lstErrStreams.begin(); 
                iter != lstErrStreams.end(); ++iter)
            {
                msgSend.getData()->CatDataItem(&(*iter));  
            }
        }
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F45(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B VLAACK = 0;  //Variable Limit Attribute Acknowledge Code, 1 byte
                        //  0 = Acknowledge, command will be performed
                        //  1 = Limit attribute definition error
                        //  2 = Cannot perform now
                        //  >2 = Other equipment-specific error
                        //  3-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    //because partial changes are not allowed, we need to keep
    //all limit definitions in temporary data structures.
    MapLimit mapLimitTemp;
    CDataItem diError;
   
    //STEP 1: reading DATAID
    const SECS_U4* pU4DataID = readDATAID(*msgRecv.getDataC());
    if(pU4DataID) // ST "standard" support for "DataID" SV variable
    {
        m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
    }

    //STEP 2: reading the number of variables in the limits definition
    SECS_COUNT nVarCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

    for (SECS_COUNT i = 0; i < nVarCount; ++i)
    {
        //STEP3: reading limits for given VID
        nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
        if (nCount != 2)
        {
            return S9_IDN;   
        }

        eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
        if (!isSupportedIDType(type))
        {
            return S9_IDN;
        }

        VID uiVID = 0;
        msgRecv.getDataC()->GetNextValue(type, &uiVID);

        if (!m_pCfg->isVarExist(uiVID))
        {
            //variable does not exist
            VLAACK = 1;
            ComposeS2F45Error(diError, uiVID, VLAACK, 1);
            break;
        }
        else
        {
            if (!m_pCfg->isVarHasLimitCapability(uiVID))
            {
                //variable has no limits capability
                VLAACK = 1;
                ComposeS2F45Error(diError, uiVID, VLAACK, 2);
                break;
            }
        }

        //because partial changes are not allowed, we need to keep
        //all limit definitions in temporary data structures.
        ListLimit listLimitTemp;

        SECS_COUNT nLimCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
        for (SECS_COUNT j = 0; j < nLimCount; ++j)
        {
            nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
            if (nCount != 2)
            {
                return S9_IDN;
            }

            SECS_B LIMITID = 0;
            msgRecv.getDataC()->GetNextValue(SEMI_B, &LIMITID);
            nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

            //limit definition structure

            //if the limit should be defined, lprm will
            //contain the actual limit values (UPPERDB, LOWERDB),
            //otherwise it will be empty(which means that previously
            //defined limits should be deleted)

            LimitPrm* pLimitPrm = new LimitPrm;
            pLimitPrm->m_LIMITID = LIMITID;
            //pLimitPrm->uiVID = uiVID;

            if (nCount == 2)
            {
                //we are going to define a new limit

                //Reading UPPERDB and LOWERDB
                eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();

                if (type == SEMI_BOOL)
                {
                    SECS_BOOL bVal = false;

                    msgRecv.getDataC()->GetNextValue(type, &bVal);
                    pLimitPrm->m_diUpperDB.SetFirstValue(type, &bVal, 1);

                    bVal = false;
                    msgRecv.getDataC()->GetNextValue(type, &bVal);
                    pLimitPrm->m_diLowerDB.SetFirstValue(type, &bVal, 1);
                }
                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GI))
                {
                    SECS_I8 iVal = 0;

                    msgRecv.getDataC()->GetNextValue(type, &iVal);
                    pLimitPrm->m_diUpperDB.SetFirstValue(type, &iVal, 1);

                    iVal = 0;
                    msgRecv.getDataC()->GetNextValue(type, &iVal);
                    pLimitPrm->m_diLowerDB.SetFirstValue(type, &iVal, 1);

                }
                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GF))
                {
                    if(type == SEMI_F4)
                    {
                        SECS_F4 fVal = 0;

                        msgRecv.getDataC()->GetNextValue(type, &fVal);
                        pLimitPrm->m_diUpperDB.SetFirstValue(type, &fVal, 1);

                        fVal = 0;
                        msgRecv.getDataC()->GetNextValue(type, &fVal);
                        pLimitPrm->m_diLowerDB.SetFirstValue(type, &fVal, 1);
                    }
                    else
                    {
                        SECS_F8 fVal = 0;

                        msgRecv.getDataC()->GetNextValue(type, &fVal);
                        pLimitPrm->m_diUpperDB.SetFirstValue(type, &fVal, 1);

                        fVal = 0;
                        msgRecv.getDataC()->GetNextValue(type, &fVal);
                        pLimitPrm->m_diLowerDB.SetFirstValue(type, &fVal, 1);
                    }

                }
                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GU))
                {
                    SECS_U8 uVal = 0;

                    msgRecv.getDataC()->GetNextValue(type, &uVal);
                    pLimitPrm->m_diUpperDB.SetFirstValue(type, &uVal, 1);

                    uVal = 0;
                    msgRecv.getDataC()->GetNextValue(type, &uVal);
                    pLimitPrm->m_diLowerDB.SetFirstValue(type, &uVal, 1);
                }
                else
                {
                    delete pLimitPrm;
                    return S9_IDN;
                }

                //LIMITACK Format: 10
                //  Acknowledgment code for variable limit attribute set, 
                //  1 byte
                //
                //  1 = LIMITID does not exist
                //  2 = UPPERDB > LIMITMAX
                //  3 = LOWERDB < LIMITMIN
                //  4 = UPPERDB < LOWERDB
                //  5 = Illegal format specified for UPPERDB or LOWERDB
                //  6 = ASCII value cannot be translated to numeric
                //  7 = Duplicate limit definition for this variable
                //  >7 = Other equipment-specific error
                //  8-63 Reserved

                // Here we need to check LIMIT values if they are 
                // acceptable, The limits are acceptable in the following 
                // cases:

                // 1. LIMITMAX >= UPPERDB >= LOWERDB >= LIMITMIN;
                //    
                // 2. If either UPPERDB or LOWERDB is defined, both
                //    must be defined; if either UPPERDB or
                //    LOWERDB is undefined, both must be undefined.

                if (m_pCfg->isLimitIDExist(uiVID, LIMITID))
                {
                    m_pCfg->deleteLimit(uiVID, LIMITID);
                }
                CfgItemSV* pVar = (CfgItemSV*)m_pCfg->getCfgItemVAR(uiVID);

                if (pVar->getDataType() == pLimitPrm->m_diUpperDB.GetDataType() &&
                    pVar->getDataType() == pLimitPrm->m_diLowerDB.GetDataType())
                {
                    if (pLimitPrm->m_diUpperDB <= pVar->getLimitsMax())
                    {
                        if (pLimitPrm->m_diUpperDB >= pLimitPrm->m_diLowerDB)
                        {
                            if (pLimitPrm->m_diLowerDB >= pVar->getLimitsMin())
                            {
                                //everything is ok
                            }
                            else
                            {
                                VLAACK = 1;
                                ComposeS2F45Error(diError, uiVID, VLAACK, 4, 
                                    LIMITID, 3);
                                delete pLimitPrm;
                                break;
                            }
                        }
                        else
                        {
                            VLAACK = 1;
                            ComposeS2F45Error(diError, uiVID, VLAACK, 4, 
                                LIMITID, 4);
                            delete pLimitPrm;
                            break;
                        }

                    }
                    else
                    {
                        VLAACK = 1;
                        ComposeS2F45Error(diError, uiVID, VLAACK, 4, 
                            LIMITID, 2);
                        delete pLimitPrm;
                        break;
                    }
                }
                else
                {   
                    VLAACK = 1;
                    ComposeS2F45Error(diError, uiVID, VLAACK, 4, 
                        LIMITID, 5);
                    delete pLimitPrm;
                    break;
                }
            }
            else if (nCount == 0)
            {
                //we are going to delete previously defined limit
                //we use the SEMI_L(any other type can be used also, 
                //but count should be set to zero) 
                //to figure out later, that the limit for
                //given VID and LIMITID should be deleted

                pLimitPrm->m_diUpperDB.SetFirstValue(SEMI_L, NULL, 0);
                pLimitPrm->m_diLowerDB.SetFirstValue(SEMI_L, NULL, 0);

                if (!m_pCfg->isLimitIDExist(uiVID, LIMITID))
                {
                    //there is no previously defined limitid
                    VLAACK = 1;
                    ComposeS2F45Error(diError, uiVID, VLAACK, 4, 
                        LIMITID, 1);
                    delete pLimitPrm;
                    break;
                }
            }
            else
            {
                delete pLimitPrm;
                return S9_IDN;
            }
            listLimitTemp.push_back(pLimitPrm);
        }

        if (VLAACK != 0)
        {
            //an error detected in LIMITS definition
            break;
        }

        //insert the list of limits to the limits map
        PairLimit val(uiVID, listLimitTemp);
        std::pair<MapLimit::iterator, bool> p1 = mapLimitTemp.insert(val);

        if (!p1.second)
        {
            //variable repeated in message
            VLAACK = 1;
            ComposeS2F45Error(diError, uiVID, VLAACK, 3);
            break;
        }
    }
    

    if (VLAACK == 0)
    {
        //perform updates of limits definition
        if (mapLimitTemp.empty())
        {
            m_pCfg->deleteAllLimits();
        }
        else
        {
            for (MapLimit::iterator iter = mapLimitTemp.begin(); 
                iter != mapLimitTemp.end(); ++iter)
            {
                VID uiVID = (*iter).first;
                ListLimit lstLim = (*iter).second;

                if(lstLim.empty())
                {
                    m_pCfg->deleteLimit(uiVID);
                }
                else
                {
                    for(ListLimit::iterator iterList = lstLim.begin(); 
                        iterList != lstLim.end(); ++iterList)
                    {
                        LimitPrm* pLimitPrm = *iterList;

                        if(pLimitPrm->m_diUpperDB.GetCount() == 0 &&
                            pLimitPrm->m_diLowerDB.GetCount() == 0)
                        {
                            m_pCfg->deleteLimit(uiVID, 
                                pLimitPrm->m_LIMITID);
                        }
                        else
                        {
                            m_pCfg->defineLimit(uiVID, pLimitPrm);
                        }
                    }
                }
            }
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        if (VLAACK != 0)
        {
            msgSend.setData(diError);
        }
        else
        {
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
            msgSend.getData()->SetNextValue(SEMI_B, &VLAACK, 1);
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
        }
    }

    return S9_OK;
}

void EquipAPIMsg::ComposeS2F45Error(CDataItem& diError, SECS_U4 uiVID, 
                                 SECS_B VLAACK, SECS_B LVACK, 
                                 SECS_B LIMITID, SECS_B LIMITACK)
{
    diError.SetFirstValue(SEMI_L, NULL, 2);
    diError.SetNextValue(SEMI_B, &VLAACK, 1);
    diError.SetNextValue(SEMI_L, NULL, 1);

    diError.SetNextValue(SEMI_L, NULL, 3);
    diError.SetNextValue(SEMI_U4, &uiVID, 1);
    diError.SetNextValue(SEMI_B, &LVACK, 1);

    if (LIMITACK == 0)
    {
        diError.SetNextValue(SEMI_L, NULL, 0);
    }
    else
    {
        diError.SetNextValue(SEMI_L, NULL, 2);
        diError.SetNextValue(SEMI_B, &LIMITID, 1);
        diError.SetNextValue(SEMI_B, &LIMITACK, 1);
    }
}

eMsgErr EquipAPIMsg::processS2F47(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    SECS_COUNT nVarCount= msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);

    ListVID lstVID;
    //request specified VID's
    for (SECS_COUNT i = 0; i < nVarCount; ++i)
    {
        VID uiVID = 0;
        eSEMISecsType  type = msgRecv.getDataC()->GetNextDataType();
        msgRecv.getDataC()->GetNextValue(type, &uiVID);
        lstVID.push_back(uiVID);
    }

    if (msgRecv.getHeader().W)
    {
        m_pCfg->prepareLimitReport(lstVID, *msgSend.getData());
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS2F49(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B HCACK = HCACK_OTHER;

    CDataItem diRespond;

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 4)
    {
        return S9_IDN;
    }

    //ASK the equipment to perform the enhanced remote command
    eMsgErr ret = onHostRemoteCommandEnh(*msgRecv.getDataC(), diRespond, HCACK);

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_B, &HCACK, 1);   

        if (HCACK != HCACK_WRONG_PARAM)
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);
        }
        else
        {
            msgSend.getData()->CatDataItem(&diRespond);
        }
    }

    return ret;
}

eMsgErr EquipAPIMsg::processS5F3(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_BYTE ACKC5 = 0;//0 = Accepted
                        //>0 = Error, not accepted
                        //1-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    SECS_B ALED = 0;
    msgRecv.getDataC()->GetNextValue(SEMI_B, &ALED);
    
    bool bEnableAlarm = false;
    if (ALED > 0x79)
    {
        bEnableAlarm = true;
    }

    eSEMISecsType type = msgRecv.getDataC()->GetNextDataType();
    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }
    
    VID uiALID = 0;
    nCount = msgRecv.getDataC()->GetNextValue(type, &uiALID);

    ListVID lstALID;
    if (nCount == 0 || uiALID == 0)
    {
        //set on/off for all alarms
        m_pCfg->getALIDList(lstALID);
    }
    else
    {
        //set on/off for specified alarm
        if (!m_pCfg->isALExist(uiALID))
        {
            ACKC5 = 1;
        }
        else
        {
            lstALID.push_back(uiALID);
        }
    }
    

    if (ACKC5 == 0)
    {
        for (ListVID::iterator iter = lstALID.begin(); 
             iter != lstALID.end(); 
             ++iter)
        {
            m_pCfg->setAlarmStatus(*iter, bEnableAlarm);
        }
    }
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC5, 1);   
    }

    return S9_OK;
}

void EquipAPIMsg::composeS5F6(const std::list<VID>& lstALID, ASMsg& msgSend)
{
    //Create message
    msgSend.getData()->SetFirstValue(SEMI_L, NULL, lstALID.size());   

    std::list<VID>::const_iterator iter;
    for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
    {
        msgSend.getData()->SetNextValue(SEMI_L, NULL, 3);

        const SECS_U4& alid = (*iter);
        SECS_B alcd = 0;
        const char* altx = NULL;

        if (m_pCfg->isALExist(alid))
        {
            const CfgItemAL* pAlarm = m_pCfg->getCfgItemAL(alid);
            alcd = pAlarm->getALCD();
            altx = pAlarm->getALTX();

            msgSend.getData()->SetNextValue(SEMI_B, &alcd, 1);
            msgSend.getData()->SetNextValue(SEMI_U4, &alid, 1);
            msgSend.getData()->SetNextValue(SEMI_A, altx, 
                (SECS_COUNT)strlen(altx));
        }
        else
        {
            msgSend.getData()->SetNextValue(SEMI_B, NULL, 0);
            msgSend.getData()->SetNextValue(SEMI_U4, &alid, 1);
            msgSend.getData()->SetNextValue(SEMI_A, NULL, 0);
        }
    }
}

eMsgErr EquipAPIMsg::processS5F5(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType type = msgRecv.getDataC()->GetDataType();
    if (type != SEMI_U4)
    {
        return S9_IDN;
    }
    
    ListVID lstALID;

    SECS_COUNT nAlCount = msgRecv.getDataC()->GetCount();
    if(nAlCount == 0)
    {
        //request all alarms info
        m_pCfg->getALIDList(lstALID);
    }
    else
    {
        //get specified alarms information
        VID* puiALID = new VID[nAlCount];
        memset(puiALID, 0, nAlCount * sizeof(VID));

        try 
        {
            msgRecv.getDataC()->GetFirstValue(type, puiALID);
        }
        catch(SECSError::SECS_error const&)
        {
            delete[] puiALID;
            throw;
        }

        for(SECS_COUNT i = 0; i < nAlCount; ++i)
        {
            lstALID.push_back(puiALID[i]);
        }

        delete[] puiALID;
    }

    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        composeS5F6(lstALID, msgSend);
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS5F7(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        ListVID lstALIDEnabled;
        m_pCfg->getALIDEnabledList(lstALIDEnabled);

        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 
            (SECS_COUNT)lstALIDEnabled.size());   

        for (ListVID::iterator iter = lstALIDEnabled.begin(); 
            iter != lstALIDEnabled.end(); 
            ++iter)
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 3);

            const CfgItemAL* pAL = m_pCfg->getCfgItemAL(*iter);

            SECS_U4 alid = (*iter);
            SECS_B alcd = pAL->getALCD();;
            const char* altx = pAL->getALTX();

            msgSend.getData()->SetNextValue(SEMI_B, &alcd, 1);
            msgSend.getData()->SetNextValue(SEMI_U4, &alid, 1);
            msgSend.getData()->SetNextValue(SEMI_A, altx, 
                (SECS_COUNT)strlen(altx));
        }
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS6F15(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType type = msgRecv.getDataC()->GetDataType();
    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }

    VID uiCEID = 0;
    msgRecv.getDataC()->GetFirstValue(type, &uiCEID);

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        // ST "standard" extension
        SECS_U1 CfgEvents = 0;      // 0 : use (S6F9 / S6F3)
                                    // 1 : use (S6F11 / S6F13)

        m_pCfg->getVarValue(varEcGemConfigEvents, &CfgEvents);

        m_pCfg->prepareEventReport(uiCEID, *msgSend.getData(), false, (CfgEvents == 0));
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS6F17(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType type = msgRecv.getDataC()->GetDataType();
    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }
    
    VID uiCEID = 0;
    msgRecv.getDataC()->GetFirstValue(type, &uiCEID);
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        // ST "standard" extension
        SECS_U1 CfgEvents = 0;      // 0 : use (S6F9 / S6F3)
                                    // 1 : use (S6F11 / S6F13)

        m_pCfg->getVarValue(varEcGemConfigEvents, &CfgEvents);
        m_pCfg->prepareEventReport(uiCEID, *msgSend.getData(), true, (CfgEvents == 0));
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS6F19(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType type = msgRecv.getDataC()->GetDataType();
    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }
    
    VID uiRPTID = 0;
    msgRecv.getDataC()->GetFirstValue(type, &uiRPTID);
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        m_pCfg->prepareIndividualReport(uiRPTID, *msgSend.getData(), false);
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS6F21(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType type = msgRecv.getDataC()->GetDataType();
    if (!isSupportedIDType(type))
    {
        return S9_IDN;
    }

    VID uiRPTID = 0;
    msgRecv.getDataC()->GetFirstValue(type, &uiRPTID);

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        m_pCfg->prepareIndividualReport(uiRPTID, *msgSend.getData(), true);
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS6F23(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_BYTE RSDA = 0; //0 = OK
                        //1 = Denied, busy try later
                        //2 = Denied, spooled data does not exist
                        //3-63 Reserved

    SECS_U1 RSDC = 0;   //0 = Transmit Spooled Messages
                        //1 = Purge Spooled Messages
                        //2-63 Reserved

    //received message
    msgRecv.getDataC()->GetFirstValue(SEMI_U1, &RSDC);
    if(RSDC > 1)
    {
        return S9_IDN;
    }

    //if (m_pSMSpool->getSpoolConfig() == cgSpoolEnabled)
    //{
        if (m_pSMSpool->getSpoolState() == cgSpoolInactive)
        {
            RSDA = 2;
        }
        else
        {
            if(m_pSMSpool->getSpoolState() != cgSpoolActive)
            {
                RSDA = 1;
            }
        }
    //}
    //else
    //{
        //RSDA = 2;
    //}
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &RSDA, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS7F1(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B PPGNT = 0;   //Process program grant status, 1 byte
                        //0 = OK
                        //1 = Already have
                        //2 = No space
                        //3 = Invalid PPID
                        //4 = Busy, try later
                        //5 = Will not accept
                        //>5 = Other error
                        //6-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    eSEMISecsType typePPID = msgRecv.getDataC()->GetNextDataType();
    if (typePPID != SEMI_A && 
        typePPID != SEMI_B)
    {
        return S9_IDN;
    }

    if (msgRecv.getDataC()->GetNextDataCount() <= MAX_PPID)
    {
        char szPPID[MAX_PPID + 1];
        nCount = msgRecv.getDataC()->GetNextValue(typePPID, szPPID);
        szPPID[nCount] = '\0';

        eSEMISecsType typeLEN = msgRecv.getDataC()->GetNextDataType();

        //checking the format 3() or 5()
        if (CDataItem::IsDataTypeInGroup(typeLEN, SEMI_GU) ||
            CDataItem::IsDataTypeInGroup(typeLEN, SEMI_GI))
        {
            SECS_U8 nLen = 0;
            msgRecv.getDataC()->GetNextValue(typeLEN, &nLen);
            
            //ASK the equipment for Process Program grant status
            PPGNT = onPPGNT(szPPID, nLen);
        }
        else
        {
            return S9_IDN;
        }
    }
    else
    {
        PPGNT = 3;
    }
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &PPGNT, 1);   
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS7F3(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B ACKC7 = 0;   //Acknowledge code, 1 byte
                        //0 = Accepted
                        //1 = Permission not granted
                        //2 = Length error
                        //3 = Matrix overflow
                        //4 = PPID not found
                        //5 = Mode unsupported
                        //>5 = Other error
                        //6-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }
    eSEMISecsType typePPID = msgRecv.getDataC()->GetNextDataType();
    if (typePPID != SEMI_A && 
        typePPID != SEMI_B)
    {
        return S9_IDN;
    }

    if (msgRecv.getDataC()->GetNextDataCount() <= MAX_PPID)
    {
        char szPPID[MAX_PPID + 1];
        nCount = msgRecv.getDataC()->GetNextValue(typePPID, szPPID);
        szPPID[nCount] = '\0';
        
        eSEMISecsType typeBODY = msgRecv.getDataC()->GetNextDataType();

        //warning : only SEMI_B and SEMI_A are allowed
        //          this is not fully comply with SEMI E5
        if (typeBODY == SEMI_B ||
            typeBODY == SEMI_A)
        {
            nCount = msgRecv.getDataC()->GetNextCount();
            SECS_B* pBody = new SECS_B[nCount + 1];

            nCount = msgRecv.getDataC()->GetNextValue(typeBODY, pBody);
            pBody[nCount] = '\0';

            ACKC7 = onHostPPSend(szPPID, pBody, nCount);

            delete[] pBody;

        }
        else
        {
            return S9_IDN;
        }
    }
    else
    {
        return S9_IDN;
    }
   
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC7, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS7F5(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    eSEMISecsType typePPID = msgRecv.getDataC()->GetDataType();
    if (typePPID != SEMI_A &&
        typePPID != SEMI_B)
    {
        return S9_IDN;
    }

    if (msgRecv.getDataC()->GetCount() > MAX_PPID)
    {
        return S9_IDN;
    }

    char szPPID[MAX_PPID + 1];
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(typePPID, szPPID);
    szPPID[nCount] = '\0';
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        unsigned char* PPBODY = NULL;
        int iPPSize = getPPSize(szPPID);
        if (iPPSize > 0)
        {
            PPBODY = new unsigned char[iPPSize];
            if (getPPData(szPPID, PPBODY, iPPSize))
            {
                msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
                msgSend.getData()->SetNextValue(SEMI_A, szPPID, 
                    (SECS_COUNT)strlen(szPPID));
                msgSend.getData()->SetNextValue(SEMI_B, PPBODY, iPPSize);
            } 
            else
            {
                msgSend.getData()->SetFirstValue(SEMI_L, NULL, 0);
            }

            delete[] PPBODY;
        }
        else
        {
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 0);
        }
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS7F17(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B ACKC7 = 0;   //Acknowledge code, 1 byte
                        //0 = Accepted
                        //1 = Permission not granted
                        //2 = Length error
                        //3 = Matrix overflow
                        //4 = PPID not found
                        //5 = Mode unsupported
                        //>5 = Other error
                        //6-63 Reserved

    std::list<std::string> lstPPID;
  

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; ++i)
        {
            eSEMISecsType typePPID = msgRecv.getDataC()->GetNextDataType();
            if (typePPID != SEMI_A &&
                typePPID != SEMI_B)
            {
                return S9_IDN;
            }
            if (msgRecv.getDataC()->GetNextDataCount() > MAX_PPID)
            {
                return S9_IDN;
            }
        
            char szPPID[MAX_PPID + 1];
            SECS_COUNT nCount = msgRecv.getDataC()->GetNextValue(SEMI_A, szPPID);
            szPPID[nCount] = '\0';

            lstPPID.push_back(szPPID);
        }
    }
    else
    {
        //request all PPID's
        getPPList(lstPPID);
    }

    //perform the action of deleting
    for (std::list<std::string>::iterator iter = lstPPID.begin(); 
         iter != lstPPID.end(); ++iter)
    {
        if (!deletePP((*iter).c_str()))
        {
            ACKC7 = 4;
            break;
        }
    }

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC7, 1);   
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS7F19(const ASMsg& msgRecv, ASMsg& msgSend)
{
    std::list<std::string> lstPPID;

    //message to be sent
    if(msgRecv.getHeader().W)
    {
        getPPList(lstPPID);

        //Create message
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 
            (SECS_COUNT)lstPPID.size());   

        std::list<std::string>::iterator iter;
        for (iter = lstPPID.begin(); 
             iter != lstPPID.end(); 
             ++iter)
        {
            msgSend.getData()->SetNextValue(SEMI_A, 
                (*iter).c_str(), (SECS_COUNT)(*iter).size());
        }
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS10F3(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte
                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }

    SECS_B TID = 0;
    msgRecv.getDataC()->GetNextValue(SEMI_B, &TID);

    nCount = msgRecv.getDataC()->GetNextCount();
    char* pBuf =  new char[nCount + 1];
    nCount = msgRecv.getDataC()->GetNextValue(SEMI_A, pBuf);
    pBuf[nCount] = '\0';

    ACKC10 = onTermDispSingle(TID, pBuf);
    delete[] pBuf;
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC10, 1);      
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS10F5(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte
                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 2)
    {
        return S9_IDN;
    }
    
    std::list<std::string> lstTextLines;

    SECS_B TID = 0;
    msgRecv.getDataC()->GetNextValue(SEMI_B, &TID);

    SECS_COUNT nLinesCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);

    for (SECS_COUNT i = 0; i < nLinesCount; ++i)
    {
        nCount = msgRecv.getDataC()->GetNextCount();

        char* pBuf =  new char[nCount + 1];
        nCount = msgRecv.getDataC()->GetNextValue(SEMI_A, pBuf);
        pBuf[nCount] = '\0';

        lstTextLines.push_back(pBuf);
        delete[] pBuf;
    }
    ACKC10 = onTermDispMulti(TID, lstTextLines);
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC10, 1);      
    }

    return S9_OK;
}


// ST "standard" addition (aararaty)
eMsgErr EquipAPIMsg::processS10F9(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received message
    //A single text field is expected
    if (msgRecv.getDataC()->GetDataType() != SEMI_A)
    {
        return S9_IDN;
    }

    //received message
    char szMsg[161];
    try
    {
        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_A, szMsg);
        szMsg[nCount] = '\0';
    }
    catch (...)
    {
        strcpy(szMsg, "Invalid Message Received");
    }


    // ATTENTION!!!  TODO: Do output strMessageToBroadcast in the GUI (Log Window?)
    SECS_B tidDummy = 0;
    onTermDispSingle(tidDummy, szMsg);

    //message to be sent with S10F10
    if(msgRecv.getHeader().W)
    {
        //Create message
        SECS_B ACKC10 = 0;
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC10, 1);
    }

    return S9_OK;
}


eMsgErr EquipAPIMsg::processS13F1(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_B ACKC13 = 0;  //Acknowledge Code, 1 byte
                        //0 = O.K.
                        //1 = ERROR:Try later.
                        //2 = ERROR:Unknown Data Set Name.
    
    //received message
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 1)
    {
        return S9_IDN;
    }

    nCount = msgRecv.getDataC()->GetNextCount();
    if(nCount > MAX_DSNAME_STR)
    {
        return S9_IDN;
    }

    
    
    //message to be sent
    if(msgRecv.getHeader().W)
    {
        //Create message
        msgSend.getData()->SetFirstValue(SEMI_B, &ACKC13, 1);      
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS13F3(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received msg:
    //L[3]
    //  <HANDLE>    3(), 5()
    //  <DSNAME>    20, 200 char max
    //  <CKPNT>     54

    //reply msg;
    //L[5]
    //  <HANDLE>    3(), 5()
    //  <DSNAME>    20, 200 char max
    //  <ACKC13>    10
    //  <RTYPE>     51, will be always 0
    //  <RECLEN>    52, will be always 0

    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount == 3)
    {
        //the next item is  HANDLE
        eSEMISecsType HandleType = msgRecv.getDataC()->GetNextDataType();
        
        if (!isSupportedIDType(HandleType))
        {
            return S9_IDN;
        }

        SECS_U4 uiHandle = 0;
        msgRecv.getDataC()->GetNextValue(HandleType, &uiHandle);

        SECS_COUNT nDSNameCount = msgRecv.getDataC()->GetNextCount();
        if(nDSNameCount > MAX_DSNAME_STR)
        {
             return S9_IDN;
        }
        //the next item is  DSNAME
        char szDSName[MAX_DSNAME_STR + 1];
        msgRecv.getDataC()->GetNextValue(SEMI_A, szDSName);
        szDSName[nDSNameCount] = '\0';

        //the next item is  CKPNT
        SECS_U4 uiCkPnt = 0;
        msgRecv.getDataC()->GetNextValue(SEMI_U4, &uiCkPnt);

        SECS_B ACKC13 = onDSOpen(uiHandle, szDSName, uiCkPnt);

        if(msgRecv.getHeader().W)
        {
            //the first value is list
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 5);

            //the next value is HANDLE
            msgSend.getData()->SetNextValue(HandleType, &uiHandle, 1);

            //the next value is DSNAME
            msgSend.getData()->SetNextValue(SEMI_A, szDSName, nDSNameCount);

            //the next value is ACKC13
            msgSend.getData()->SetNextValue(SEMI_B, &ACKC13, 1);

            //the next value is RTYPE
            SECS_U1 RType = 0;
            msgSend.getData()->SetNextValue(SEMI_U1, &RType, 1);

            //the next value is RECLEN
            SECS_U2 RecLen = 0;
            msgSend.getData()->SetNextValue(SEMI_U2, &RecLen, 1);
        }
    }
    else
    {
        return S9_IDN; 
    }

    return S9_OK;
}

eMsgErr EquipAPIMsg::processS13F5(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received msg:
    //L[2]
    //  <HANDLE>    3(), 5()
    //  <READLN>    3(), 5()

    //reply msg;
    //L[4]
    //  <HANDLE>    3(), 5()
    //  <ACKC13>    10
    //  <CKPNT>     54
    //  L[1]
    //      <FILDAT>

    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        //the next item is  HANDLE
        eSEMISecsType HandleType = msgRecv.getDataC()->GetNextDataType();
        if (!isSupportedIDType(HandleType))
        {
            return S9_IDN;
        }

        SECS_U4 uiHandle = 0;
        msgRecv.getDataC()->GetNextValue(HandleType, &uiHandle);

        //the next item is  READLN
        eSEMISecsType ReadlnType = msgRecv.getDataC()->GetNextDataType();
        if (!isSupportedIDType(ReadlnType))
        {
            return S9_IDN;
        }

        SECS_U4 uiReadln = 0;
        msgRecv.getDataC()->GetNextValue(ReadlnType, &uiReadln);

        SECS_U4 uiCkPnt = 0;
        SECS_B* pBuf = new SECS_B[uiReadln];
        try
        {
            SECS_U4 uiBufLen = 0;
            SECS_B ACKC13 = onDSRead(uiHandle, uiReadln, uiCkPnt,
                pBuf, uiBufLen);

            if(msgRecv.getHeader().W)
            {
                //the first value is list
                msgSend.getData()->SetFirstValue(SEMI_L, NULL, 4);
                msgSend.getData()->SetNextValue(HandleType, &uiHandle, 1);
                msgSend.getData()->SetNextValue(SEMI_B, &ACKC13, 1);                
                msgSend.getData()->SetNextValue(SEMI_U4, &uiCkPnt, 1);
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 1);
                msgSend.getData()->SetNextValue(SEMI_B, pBuf, uiBufLen); 
            }

            delete[] pBuf;
        }
        catch(...)
        {
            delete[] pBuf;
            throw;
        }
    }
    else
    {
        return S9_IDN;
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS13F7(const ASMsg& msgRecv, ASMsg& msgSend)
{
    //received msg:
    //L[1]
    //  <HANDLE>    3(), 5()

    //reply msg;
    //L[2]
    //  <HANDLE>    3(), 5()
    //  <ACKC13>    10

    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount == 1)
    {
        //the next item is  HANDLE
        eSEMISecsType HandleType = msgRecv.getDataC()->GetNextDataType();
        if (!isSupportedIDType(HandleType))
        {
            return S9_IDN;
        }

        SECS_U4 uiHandle = 0;
        msgRecv.getDataC()->GetNextValue(HandleType, &uiHandle);

        SECS_B ACKC13 = onDSClose(uiHandle);

        if(msgRecv.getHeader().W)
        {
            //the first value is list
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
            msgSend.getData()->SetNextValue(HandleType, &uiHandle, 1);
            msgSend.getData()->SetNextValue(SEMI_B, &ACKC13, 1);                
        }
    }
    else
    {
        return S9_IDN;
    }
    return S9_OK;
}

eMsgErr EquipAPIMsg::processS13F9(const ASMsg& msgRecv, ASMsg& msgSend)
{
    onDSReset();
    return S9_OK;
}

void EquipAPIMsg::validateTableData(const std::string& sObjSpec, 
                                    const std::string& sTblTyp, 
                                    const std::string& sTblID,
                                    const std::list<CDataItem>& lstAttr, 
                                    const std::list<std::string>& lstCols,
                                    const std::list<CDataItem>& lstRows)
{
    CfgItemTB::validateOBJTYPE(sTblTyp);
    CfgItemTB::validateOBJID(sTblID);

    std::list<CDataItem>::const_iterator itAttr;
    for(itAttr = lstAttr.begin(); itAttr != lstAttr.end(); ++itAttr)
    {
        const CDataItem& di = *itAttr;
        SECS_COUNT nCount = di.GetFirstValue(SEMI_L);
        if(nCount != 2)
        {
            throw CGEMErr("The attribute list should contain 2 elements,"
                " ATTRID and ATTRDATA");
        }
        std::string sAttrID;
        readSEMI_A(di, sAttrID);
        CfgItemTB::validateATTRID(sAttrID);
    }

    std::list<std::string>::const_iterator itCollHdr;
    for(itCollHdr = lstCols.begin(); itCollHdr != lstCols.end(); ++itCollHdr)
    {
        const std::string& sColHdr = *itCollHdr;
        CfgItemTB::validateCOLHDR(sColHdr);
    }
}

eMsgErr EquipAPIMsg::processS13F13(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 8)
    {
        return S9_IDN;
    }

    //reading DATAID
    const SECS_U4* pU4DataID = readDATAID(*msgRecv.getDataC());
    if(pU4DataID) // ST "standard" support for "DataID" SV variable
    {
        m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
    }

    TblSendData tdSend;

    //reading OBJSPEC
    readSEMI_A(*msgRecv.getDataC(), tdSend.m_sObjSpec);

    //reading TBLTYP
    readSEMI_A(*msgRecv.getDataC(), tdSend.m_sTblTyp);

    //reading TBLID
    std::string sTblID;
    readSEMI_A(*msgRecv.getDataC(), tdSend.m_sTblID);

    //reading TBLCMD
    msgRecv.getDataC()->GetNextValue(SEMI_U1, &tdSend.m_nTblCmd);
    
    int i;

    //reading number of attributes
    SECS_COUNT nAttrCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    for(i = 0; i < nAttrCount; ++i)
    {
        CDataItem di;
        //expect the list of two elements, ATTRID and ATTRDATA
        msgRecv.getDataC()->GetNextDataItem(di);
        tdSend.m_lstAttr.push_back(di);
    }

    //reading number of column definitions
    SECS_COUNT nColCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    for(i = 0; i < nColCount; ++i)
    {
        std::string sColHdr;
        readSEMI_A(*msgRecv.getDataC(), sColHdr);
        tdSend.m_lstCols.push_back(sColHdr);
    }

    //reading number of rows definitions
    SECS_COUNT nRowCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    for(i = 0; i < nRowCount; ++i)
    {
        CDataItem di;
        //expect list of table elements
        msgRecv.getDataC()->GetNextDataItem(di);
        tdSend.m_lstRows.push_back(di);
    }

    std::list<TblErr> lstErr;
    SECS_U1 TBLACK = onTableDataSend(tdSend, lstErr);

    if(msgRecv.getHeader().W)
    {
        //the first value is list
        msgSend.getData()->SetFirstValue(SEMI_L, NULL, 2);
        msgSend.getData()->SetNextValue(SEMI_U1, &TBLACK, 1);
        if(TBLACK == 0)
        {
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);    
        }
        else
        {
            int nSize = lstErr.size();
            msgSend.getData()->SetNextValue(SEMI_L, NULL, nSize);

            std::list<TblErr>::iterator iter;
            for (iter = lstErr.begin(); iter != lstErr.end(); ++iter)
            {
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
                msgSend.getData()->SetNextValue(SEMI_U4, 
                    &(*iter).m_uiErrCode, 1);
                msgSend.getData()->SetNextValue(SEMI_A, 
                    (*iter).m_sErrText.c_str(), 
                    (*iter).m_sErrText.length());
            }
            
        }
        
    }
    

    return S9_OK;
}

SECS_U1 EquipAPIMsg::onTableDataSend(TblSendData& tdSend,
                                     std::list<TblErr>& lstErr)
{
    SECS_U1 nRet = 0;

    try
    {
        validateTableData(tdSend.m_sObjSpec, tdSend.m_sTblTyp,
            tdSend.m_sTblID, tdSend.m_lstAttr, tdSend.m_lstCols,
            tdSend.m_lstRows);
        
        if(tdSend.m_lstRows.size() == 0)
        {
            //SEMI E5 defines that "If list of rows contains zero elements, 
            //any existing table definition of the given type and id is 
            //to be deleted".
            m_pTableMgr->remove(tdSend.m_sTblTyp.c_str(), 
                tdSend.m_sTblID.c_str());
        }
        else
        {
            if (tdSend.m_nTblCmd == TBCM_COMPLETE)
            {
                //when we create a new table, it is possible that the table
                //with given TblType and TblID already exists, so the create
                //function will return NULL pointer indicating that the table 
                //already exists
                m_pTableMgr->createTable(tdSend.m_sTblTyp.c_str(), 
                    tdSend.m_sTblID.c_str(), tdSend.m_lstAttr, tdSend.m_lstCols,
                    tdSend.m_lstRows, false);
            }
            else
            {
                Table* pTbl = m_pTableMgr->getTable(tdSend.m_sTblTyp.c_str(), 
                    tdSend.m_sTblID.c_str());

                if(tdSend.m_nTblCmd == TBCM_NEW_ROWS)
                {
                    pTbl->addNewRows(tdSend.m_lstRows);
                }
                else if(tdSend.m_nTblCmd == TBCM_NEW_COLS)
                {
                    pTbl->appendNewColumns(tdSend.m_lstCols, tdSend.m_lstRows);
                }
                else if(tdSend.m_nTblCmd == TBCM_REPL_ROWS ||
                    tdSend.m_nTblCmd == TBCM_REPL_COLS)
                {
                    pTbl->replaceRows(tdSend.m_lstRows);
                }
                
                //amargary 30 Jan, 2007: 
                //There is a conflict discovered in replace columns method:
                //The replace columns method replaces the specified columns
                //of all rows with the same value, there is no chance to replace
                //specified rows with specified values because both internal 
                //implementation and S13F13 message structure consider a table
                //as a list of rows, where the row is a list of elements. So we 
                //consider replace columns the same operation as replace rows
                //(it will be possible to consider these two different if the 
                //table have been defined as list of columns, where a column is 
                //a list of elements).
                /*
                else if(tdSend.m_nTblCmd == TBCM_REPL_COLS)
                {
                    pTbl->replaceColumns(tdSend.m_lstCols, tdSend.m_lstRows);
                }
                */
                else
                {
                    TblErr tblErr;
                    tblErr.m_uiErrCode = ERC_PARAMS_IMPROPERLY_SPECIFIED;
                    tblErr.m_sErrText = "Unknown table command";
                    lstErr.push_back(tblErr);

                    return 1;
                }

                m_pTableMgr->updateTable(pTbl);
            }
        }
    }
    catch(CGEMErrCode& GErr)
    {
        TblErr tblErr;
        tblErr.m_uiErrCode = GErr.err();
        tblErr.m_sErrText.assign(GErr.what(), 0, 80);
        lstErr.push_back(tblErr);

        nRet = 1;
    }
    
    return nRet;
}

eMsgErr EquipAPIMsg::processS13F15(const ASMsg& msgRecv, ASMsg& msgSend)
{
    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount != 7)
    {
        return S9_IDN;
    }

    //reading DATAID
    const SECS_U4* pU4DataID = readDATAID(*msgRecv.getDataC());
    if(pU4DataID) // ST "standard" support for "DataID" SV variable
    {
        m_pCfg->setVarValue(ST_DATAID_SV_VID, pU4DataID, 1);
    }

    TblReqData tdReq;

    //reading OBJSPEC
    readSEMI_A(*msgRecv.getDataC(), tdReq.m_sObjSpec);

    //reading TBLTYP
    readSEMI_A(*msgRecv.getDataC(), tdReq.m_sTblTyp);

    //reading TBLID
    std::string sTblID;
    readSEMI_A(*msgRecv.getDataC(), tdReq.m_sTblID);

    //reading TBLCMD
    msgRecv.getDataC()->GetNextValue(SEMI_U1, &tdReq.m_nTblCmd);
    
    int i;

    //reading number of column definitions
    SECS_COUNT nColCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    for(i = 0; i < nColCount; ++i)
    {
        std::string sColHdr;
        readSEMI_A(*msgRecv.getDataC(), sColHdr);
        tdReq.m_lstCols.push_back(sColHdr);
    }

    //reading number of rows definitions
    SECS_COUNT nRowCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);
    for(i = 0; i < nRowCount; ++i)
    {
        CDataItem di;
        //expect list of table elements
        msgRecv.getDataC()->GetNextDataItem(di);
        tdReq.m_lstRows.push_back(di);
    }

    if((nColCount == 0 && nRowCount !=0) ||
       (nColCount != 0 && nRowCount ==0) ||
       (nColCount == 0 && nRowCount ==0))
    {
        if(nColCount == 0 && nRowCount !=0)
        {
            tdReq.m_nReqType = TBRQ_ROWS;
        }
        else if(nColCount != 0 && nRowCount ==0)
        {
            tdReq.m_nReqType = TBRQ_COLS;
        }
        else
        {
            tdReq.m_nReqType = TBRQ_ALL;
        }

        TblSendData tdSend;
        std::list<TblErr> lstErr;
        SECS_U1 TBLACK = onTableDataRequest(tdReq, tdSend, lstErr);

        if(msgRecv.getHeader().W)
        {
            //the first value is list of 6 elements
            msgSend.getData()->SetFirstValue(SEMI_L, NULL, 6);
            msgSend.getData()->SetNextValue(SEMI_A, 
                tdSend.m_sTblTyp.c_str(), tdSend.m_sTblTyp.length());
            msgSend.getData()->SetNextValue(SEMI_A, 
                tdSend.m_sTblID.c_str(), tdSend.m_sTblID.length());

            //adding attributes
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 
                tdSend.m_lstAttr.size());
            
            std::list<CDataItem>::iterator iterAttr;
            for (iterAttr =  tdSend.m_lstAttr.begin();
                 iterAttr != tdSend.m_lstAttr.end();
                 ++iterAttr)
            {
                msgSend.getData()->SetNextDataItem(*iterAttr);
            }

            //adding column definitions
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 
                tdSend.m_lstCols.size());

            std::list<std::string>::iterator iterCol;
            for (iterCol =  tdSend.m_lstCols.begin();
                 iterCol != tdSend.m_lstCols.end();
                 ++iterCol)
            {
                msgSend.getData()->SetNextValue(SEMI_A,
                    (*iterCol).c_str(), (*iterCol).length());
            }
            
            //adding rows definitions
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 
                tdSend.m_lstRows.size());
            
            std::list<CDataItem>::iterator iterRow;
            for (iterRow =  tdSend.m_lstRows.begin();
                 iterRow != tdSend.m_lstRows.end();
                 ++iterRow)
            {
                msgSend.getData()->SetNextDataItem(*iterRow);
            }
                 
            //adding Ack and errors if any
            msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
            msgSend.getData()->SetNextValue(SEMI_U1, &TBLACK, 1);
            if(TBLACK == 0)
            {
                msgSend.getData()->SetNextValue(SEMI_L, NULL, 0);    
            }
            else
            {
                int nSize = lstErr.size();
                msgSend.getData()->SetNextValue(SEMI_L, NULL, nSize);

                std::list<TblErr>::iterator iter;
                for (iter = lstErr.begin(); iter != lstErr.end(); ++iter)
                {
                    msgSend.getData()->SetNextValue(SEMI_L, NULL, 2);
                    msgSend.getData()->SetNextValue(SEMI_U4, 
                        &(*iter).m_uiErrCode, 1);
                    msgSend.getData()->SetNextValue(SEMI_A, 
                        (*iter).m_sErrText.c_str(), 
                        (*iter).m_sErrText.length());
                }
            
            }
        
        }
    }
    else
    {
        return S9_IDN;
    }

    
    return S9_OK;
}

SECS_U1 EquipAPIMsg::onTableDataRequest(TblReqData& tdReq,
                                        TblSendData& tdSend, 
                                        std::list<TblErr>& lstErr)
{
    SECS_U1 nRet = 0;

    try
    {
        //fictive argument
        std::list<CDataItem> lstAttr;

        validateTableData(tdReq.m_sObjSpec, tdReq.m_sTblTyp, tdReq.m_sTblID, 
            lstAttr, tdReq.m_lstCols, tdReq.m_lstRows);

        if(tdReq.m_nTblCmd != TBCM_COMPLETE)
        {
            TblErr tblErr;
            tblErr.m_uiErrCode = ERC_PARAMS_IMPROPERLY_SPECIFIED;
            tblErr.m_sErrText = "Incorrect table command";
            lstErr.push_back(tblErr);

            return 1;
        }

   
        Table* pTbl = m_pTableMgr->getTable(tdReq.m_sTblTyp.c_str(), 
                    tdReq.m_sTblID.c_str());

        tdSend.m_sTblID = tdReq.m_sTblID;
        tdSend.m_sTblTyp = tdReq.m_sTblTyp;
    
        pTbl->getAttrList(tdSend.m_lstAttr);
        if(tdReq.m_nReqType == TBRQ_COLS)
        {
            tdSend.m_lstCols = tdReq.m_lstCols;
            pTbl->getReqColumns(tdReq.m_lstCols, tdSend.m_lstRows);
        }
        else
        {
            pTbl->getColHdr(tdSend.m_lstCols);
            if(tdReq.m_nReqType == TBRQ_ROWS)
            {
                pTbl->getReqRows(tdReq.m_lstRows, tdSend.m_lstRows);
            }
            else
            {
                tdSend.m_lstRows = pTbl->getRows();
            }
        }
    }
    catch (CGEMErrCode& GErrC) 
    {
        TblErr tblErr;
        tblErr.m_uiErrCode = ERC_UNKNOWN_OBJ_INSTANCE;
        tblErr.m_sErrText.assign(GErrC.what(), 0, 80);
        lstErr.push_back(tblErr);
        
        nRet = 1;
    }
    
    return nRet;
}

eMsgErr EquipAPIMsg::processS1F2(const ASMsg& msgRecv) const
{
    // ST "standard" addition (aararaty)
    //---------------------------------------
    SECS_U1 ecConfigConnect = 0;
    m_pCfg->getVarValue("GemConfigConnect", &ecConfigConnect);
    if(ecConfigConnect == 0)
    {
        // If EC "GemConfigConnect" is 0, then F1/F2 can be used for establish communication
        // To resolve the ambiguity (because it may be sent for other purposes too)
        // we check if communication is not established currently
        if (m_pSMEstabComm->getInitCommState() == cgCommDisabled)
        {
            SECS_B COMMACK = 0;

            //signal, that HOST is connected
            m_pSMEstabComm->signalEstablishComm(COMMACK);
        }
    }
    //---------------------------------------- (aararaty)

    eMsgErr ret = S9_OK;
    return ret;
}

eMsgErr EquipAPIMsg::processS1F14(const ASMsg& msgRecv) const
{
    eMsgErr ret = S9_IDN;

    SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        SECS_BYTE COMMACK = 0;
        nCount = msgRecv.getDataC()->GetNextValue(SEMI_B, &COMMACK);
        if (nCount == 1)
        {
            nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);    
            if (nCount == 0)
            {
                m_pSMEstabComm->signalEstablishComm(COMMACK);
                ret = S9_OK;
            }
        }
    }

    return ret;
}

// ST "standard" addition
// If ECV "ConfigConnect" value is 1 S1F65/F66 is going to be used for establishing communication
// (instead of SEMI standard S1F13/F14) (aararaty)

eMsgErr EquipAPIMsg::processS1F66(const ASMsg& msgRecv) const
{
    eMsgErr ret = S9_IDN;

    // The format is the same as for S1F14
    if(msgRecv.getDataC()->GetDataType() == SEMI_L)
    {
        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_L, NULL);
        if (nCount == 2)
        {
            SECS_BYTE COMMACK = 0;
            nCount = msgRecv.getDataC()->GetNextValue(SEMI_B, &COMMACK);
            if (nCount == 1)
            {
                nCount = msgRecv.getDataC()->GetNextValue(SEMI_L, NULL);    
                if (nCount == 0)
                {
                    m_pSMEstabComm->signalEstablishComm(COMMACK);
                    ret = S9_OK;
                }
            }
        }
    }
    // But the equipment must also accept S1F66 <B [1] 00> .
    else if(msgRecv.getDataC()->GetDataType() == SEMI_B)
    {
        SECS_BYTE COMMACK = 0;
        SECS_COUNT nCount = msgRecv.getDataC()->GetFirstValue(SEMI_B, &COMMACK);
        if (nCount == 1)
        {
            m_pSMEstabComm->signalEstablishComm(COMMACK);
            ret = S9_OK;
        }
    }

    return ret;
}

eMsgErr EquipAPIMsg::processS6F12(const ASMsg& msgRecv) const
{
    SECS_BYTE ACKC6 = 0;
    msgRecv.getDataC()->GetFirstValueEx(SEMI_B, &ACKC6, 1);

    return S9_OK;
}


// ST "standard" addition
// Acknowledge of terminal request (text sent to the host)
eMsgErr EquipAPIMsg::processS10F2(const ASMsg& msgRecv) const
{
    SECS_BYTE ACKC10 = 0;
    msgRecv.getDataC()->GetFirstValueEx(SEMI_B, &ACKC10, 1);

    // TODO: Find out if we need to do anything if terminal request is rejected

    return S9_OK;
}


