//-----------------------------------------------------------------------------
//
//  Workfile:       SECSPrmHandlers.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           6/6/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Primary SECS message handler functions definition
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           7 Dec, 2006
//  Author:         Armen Margaryan
//  Comment:        isSupportedIDType() function is added, all places that
//                  expect ID are now validated with this function
//
//  Date:           09/2/2006
//  Author:         Armen Margaryan
//  Comment:        corrected S1F11, S2F15, S2F29 handlers to 
//                  to return not an L[0], but the structure defined by SEMI E5
//                  if VID is not found.
//
//  Date:           25/1/2006
//  Author:         Armen Margaryan
//  Comment:        corrected S1F3, S1F11, S2F15, S2F29 handlers to 
//                  forbid private variable operations.
//
//  Date:           18 Feb, 2005
//  Author:         Armen Margaryan
//  Comment:        Spooling deactivation CE report if purge is requested 
//                  should be deferred.
//
//  Date:           6/6/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#include "SECSPrmHandlers.h"
#include "EquipCfg.h"
#include "RC2Equip.h"

inline bool isSupportedIDType(eSEMISecsType  type)
{
    if (type != SEMI_U8 && type != SEMI_I8 && 
        (CDataItem::IsDataTypeInGroup(type, SEMI_GI) ||
        CDataItem::IsDataTypeInGroup(type, SEMI_GU)))
    {
        //we support only I and U ID's for variables
        //(excluding I8 and U8)
        return true;
    }
    return false;
}

void checkMsgIsHeaderOnly(ASMsg& recvMsg)
throw (CGEMMsgErr, SECSError::SECS_error)
{
	/*
	//check that there is no data item(s) exist
	if(recvMsg.data.GetDataType() != SEMI_UNKNOWN)
	{
		S9ErrTypes err = cgS9_IDN;
		throw CGEMMsgErr(err);
	}
	*/
}

void ProcessS1F1(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg)
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //; header only
	checkMsgIsHeaderOnly(recvMsg);

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //GET the MDLN and SOFTREV variables value
        const char* pszMDLN = mgr.getMDLN();
        const char* pszSOFTREV = mgr.getSOFTREV();
        
        //Create message
        sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
        sendMsg.data.SetNextValue(SEMI_A, pszMDLN, strlen(pszMDLN));
        sendMsg.data.SetNextValue(SEMI_A, pszSOFTREV, strlen(pszSOFTREV));
    }
}

void ProcessS1F3(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    ListVID listVID;
    SECS_U4 nVID;
    
    //bool bVarTypeCheck = false;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //bVarTypeCheck = true;
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;

            eSEMISecsType  type = recvMsg.data.GetNextDataType();

			if (!isSupportedIDType(type))
			{
                S9ErrTypes err = cgS9_IDN;
		        throw CGEMMsgErr(err);
			}
			
            recvMsg.data.GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all SVID's
        mgr.getConfig().getAllVIDList(listVID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        SECS_COUNT nVarCount = listVID.size();
       
        sendMsg.data.SetFirstValue(SEMI_L, NULL, nVarCount);

        ListVID::iterator iter;
        
        for (iter = listVID.begin(); 
             iter != listVID.end(); 
             ++iter)
        {
            try
            {
                const VarCfgItem* pVar = mgr.getConfig().getVarCfgItem(*iter);
                /*
                if (bVarTypeCheck)
                {
                    if (pVar->getVarType() != cgSV)
                    {
                        sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */

                if(pVar->getAccessType() == cgPUBLIC)
                {
                    sendMsg.data.CatDataItem(&pVar->getValue());
                }
                else
                {
                    throw CGEMErr();
                }
            }
            catch(CGEMErr)
            {
                sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
            }
        
        }
    }
}

void ProcessS1F11(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    ListVID listVID;
    SECS_U4 nVID;
    
    //bool bVarTypeCheck = false;
    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //bVarTypeCheck = true;
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;
            eSEMISecsType  type = recvMsg.data.GetNextDataType();

            if (!isSupportedIDType(type))
			{
                S9ErrTypes err = cgS9_IDN;
		        throw CGEMMsgErr(err);
			}
		
            recvMsg.data.GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all VID's
        mgr.getConfig().getAllVIDList(listVID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        SECS_COUNT nVarCount = listVID.size();
       
        sendMsg.data.SetFirstValue(SEMI_L, NULL, nVarCount);

        ListVID::iterator iter;

        for (iter = listVID.begin(); 
             iter != listVID.end(); 
             ++iter)
        {
            try
            {
                const VarCfgItem* pVar = mgr.getConfig().getVarCfgItem(*iter);
                /*
                if (bVarTypeCheck)
                {
                    if (pVar->getVarType() != cgSV)
                    {
                        sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */

                if(pVar->getAccessType() == cgPUBLIC)
                {
                    VID uiID = pVar->getID();
                    const char* pszRefName = pVar->getRefName();
                    const char* pszUnits =   pVar->getUnits();

                    sendMsg.data.SetNextValue(SEMI_L, NULL, 3);
                    sendMsg.data.SetNextValue(SEMI_U4, &uiID, 1);
                    sendMsg.data.SetNextValue(SEMI_A, (void*)pszRefName, 
                        strlen(pszRefName));
                    sendMsg.data.SetNextValue(SEMI_A, (void*)pszUnits, 
                        strlen(pszUnits));
                }
                else
                {
                    throw CGEMErr();
                }

            }
            catch(CGEMErr)
            {
                VID uiID = 0;
                sendMsg.data.SetNextValue(SEMI_L, NULL, 3);
                sendMsg.data.SetNextValue(SEMI_U4, &uiID, 1);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0); 
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0); 
            }
        }
    }
}

void ProcessS1F13(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg)
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //A zero length list should be received from host
	
	if (recvMsg.data.GetDataType() == SEMI_L &&
		recvMsg.data.GetCount() == 0)
    {
		//GET the MDLN and SOFTREV variables value
		const char* pszMDLN = mgr.getMDLN();
		const char* pszSOFTREV = mgr.getSOFTREV();
		SECS_BYTE COMMACK = 0;

		RC2Equip* pRC2Equip =  mgr.getRC2();
    
		if (pRC2Equip)
		{
			//ASK the equipment if communications can be established
			COMMACK = pRC2Equip->getCommAck();
		}
		
		//signal, that HOST is connected
		mgr.getLinkSM().signalEstablishComm(COMMACK);

		//message to be sent
		if(recvMsg.hdr.W)
		{
			//Create message
			sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
			sendMsg.data.SetNextValue(SEMI_B, &COMMACK, 1);
			sendMsg.data.SetNextValue(SEMI_L, NULL, 2);
			sendMsg.data.SetNextValue(SEMI_A, pszMDLN, strlen(pszMDLN));
			sendMsg.data.SetNextValue(SEMI_A, pszSOFTREV, strlen(pszSOFTREV));
		}
       
	}
	else
	{
		S9ErrTypes err = cgS9_IDN;
		throw CGEMMsgErr(err);
	}
}

void ProcessS1F15(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg)
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //header only
	checkMsgIsHeaderOnly(recvMsg);

	SECS_BYTE OFLACK = 0;

    RC2Equip* pRC2Equip =  mgr.getRC2();
    
    if (pRC2Equip)
    {
        //ASK the equipment if can go offline
        OFLACK = pRC2Equip->getOfflineAck();
    }

    if (OFLACK == 0)
    {
        /*
        try
        {
            mgr.setEvent("GemEquipOffline");
        }
        catch (CGEMErr& E)
        {
            mgr.getLog()->add(PrgError, NULL, E.what());
        }

        eCGStateErr err = mgr.getControlSM().signalS1F15Receive();
        if (err != cgSE_OK)
        {
            OFLACK = 1;
        }
        */
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &OFLACK, 1);
    }
}

void ProcessS1F17(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //header only
	checkMsgIsHeaderOnly(recvMsg);

	SECS_B ONLACK = 0;  // 0 - Online Accepted
                        // 1 - Online not allowed
                        // 2 - Already online

    RC2Equip* pRC2Equip =  mgr.getRC2();
    
    if (pRC2Equip)
    {
        //ASK the equipment if can go offline
        ONLACK = pRC2Equip->getOnlineAck();
    }
    else
    {
        eCGControlState curCntlState = mgr.getControlSM().getState();
        if (curCntlState == cgOnlineLocal ||
            curCntlState == cgOnlineRemote)
        {
            ONLACK = 2;
        }
        else if(curCntlState == cgEquipOffline)
        {
            ONLACK = 1;
        }
        else
        {
            ONLACK = 0;
        }
    }

    if (ONLACK == 0)
    {
        eCGStateErr err = mgr.getControlSM().signalS1F17Receive();
        if (err != cgSE_OK)
        {
            ONLACK = 3;
        }
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ONLACK, 1);
    }
}

void ProcessS2F13(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    ListVID listVID;
    SECS_U4 nVID;
    
    //bool bVarTypeCheck = false;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //bVarTypeCheck = true;
        //request specified ECID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;
			eSEMISecsType  type = recvMsg.data.GetNextDataType();
            if (!isSupportedIDType(type))
			{
                S9ErrTypes err = cgS9_IDN;
		        throw CGEMMsgErr(err);
			}

            recvMsg.data.GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all ECID's
        mgr.getConfig().getVIDList(listVID, cgEC);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        SECS_COUNT nVarCount = listVID.size();
       
        sendMsg.data.SetFirstValue(SEMI_L, NULL, nVarCount);

        ListVID::iterator iter;
        
        for (iter = listVID.begin(); 
             iter != listVID.end(); 
             ++iter)
        {
            try
            {
                const VarCfgItem* pVar = mgr.getConfig().getVarCfgItem(*iter);

                /*
                if (bVarTypeCheck)
                {
                    if (pVar->getVarType() != cgEC)
                    {
                        sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
                        continue;
                    }
                }
                */
                sendMsg.data.CatDataItem(&pVar->getValue());
            }
            catch(CGEMErr)
            {
                sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
            }
        }
    }   
}


void ProcessS2F15(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    ListVID listVID;
    SECS_U4 nVID;
    
    SECS_B  EAC = 0;// return code 
                    // 0 - accepted
                    // 1 - denied, at least one constant does not exist
                    // 2 - denied, busy
                    // 3 - denied, at least one constant out of range
                    // 4-63 - reserved, other equipment specific error


    // first step: checking, if all requested constants exist and 
    // it is possible to set the new value for requested vars

    //received message
    SECS_COUNT nVarCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nVarCount)
    {
        //request specified ECID's
        for (SECS_COUNT i = 0; i < nVarCount; i++)
        {
            SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
            if (nCount == 2)
            {
                //get the ECID
                nVID = 0;
                eSEMISecsType  type = recvMsg.data.GetNextDataType();
                SECS_COUNT     n =    recvMsg.data.GetNextValue(type, &nVID);

                //get the value
                type = recvMsg.data.GetNextDataType();
                n = recvMsg.data.GetNextDataCount();
           
                char* pBuf = new char[CDataItem::GetSECSTypeSize(type)*n];

                CDataItem diRecvVal;

                try 
                {
                    n = recvMsg.data.GetNextValue(type, pBuf);
                    diRecvVal.SetValue(type, pBuf, n);
                }
                catch (SECSError::SECS_error)
                {
                    delete[] pBuf;
                    throw;
                }
                
                delete[] pBuf;
                
                EAC = checkECVar(mgr, diRecvVal, nVID);
                
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }

            if (EAC)
            {
                //EAC is not 0, so we need to break message 
                //processing and return the EAC
                //in S2F16
                break;
            }
            
        }
        
        // second step: if request is accepted set the variable value
        if (!EAC)
        {
            SECS_COUNT nVarCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
            for (SECS_COUNT i = 0; i < nVarCount; i++)
            {
                recvMsg.data.GetNextValue(SEMI_L, NULL);
                //get the ECID
                nVID = 0;
                eSEMISecsType  type = recvMsg.data.GetNextDataType();
                SECS_COUNT     n =    recvMsg.data.GetNextValue(type, &nVID);

                //get the value
                type = recvMsg.data.GetNextDataType();
                n = recvMsg.data.GetNextDataCount();
       
                char* pBuf = new char[CDataItem::GetSECSTypeSize(type)*n];
                CDataItem diRecvVal;

                try
                {
                    n = recvMsg.data.GetNextValue(type, pBuf);
                    diRecvVal.SetValue(type, pBuf, n);
                }
                catch(SECSError::SECS_error)
                {
                    delete[] pBuf;
                    throw;
                }

                delete[] pBuf;
            
                EAC = mgr.getConfig().setVarValueHost(nVID, diRecvVal);
            }
        }

    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    //Create message
    sendMsg.data.SetFirstValue(SEMI_B, &EAC, 1);
}

SECS_B checkECVar(EquipDrvMgr& mgr, CDataItem& diRecvVal, VID uiVID) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B  EAC = 0;// return code 
                    // 0 - accepted
                    // 1 - denied, at least one constant does not exist
                    // 2 - denied, busy
                    // 3 - denied, at least one constant out of range
                    // 4-63 - reserved, other equipment specific error
    try
    {
        const VarCfgItem* pVar = mgr.getConfig().getVarCfgItem(uiVID);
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
                    //length of di and length of stored 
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
                            ECCfgItem* pECVar = (ECCfgItem*)pVar;

                            //then we must check if the varibale in database
                            //has assigned values by default(value, min value, max value)
                            //the count should not be 0

                            const CDataItem& diMin = pECVar->getMinValue();
                            const CDataItem& diMax = pECVar->getMaxValue();

                            if (!diMin.IsEmpty() && !diMax.IsEmpty() &&
                                 diMin.GetCount() != 0 && diMax.GetCount() != 0)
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
            //variable with given ID exist in db, but not an EC
            EAC = 1;
        }
        
    }
    catch(CGEMErr)
    {
        //variable with given ID does not exist in db
        EAC = 1;
    }

    return EAC;
}

void ProcessS2F17(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //; header only
	checkMsgIsHeaderOnly(recvMsg);

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //GET the GemDateTime variable value
        char szDateTime[17];
        try 
        {
            SECS_COUNT nLen = mgr.getVarValue("GemDateTime", 
                szDateTime);
            
            szDateTime[nLen] = '\0';
        }
        catch (CGEMErr) 
        {
            //empty
            szDateTime[0] = '\0';
        }

        //Create message
        sendMsg.data.SetFirstValue(SEMI_A, szDateTime, 
            strlen(szDateTime));
    }   
}

void ProcessS2F23(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B  TIAACK = 0;// return code 

                    //0 = Everything correct
                    //1 = Too many SVIDs
                    //2 = No more traces allowed
                    //3 = Invalid period
                    //>3 = Equipment-specified error
                    //4-63 Reserved


    ListVID listVID;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    eSEMISecsType type;
    if (nCount == 5)
    {
        type = recvMsg.data.GetNextDataType();
        if (!isSupportedIDType(type))
		{
            S9ErrTypes err = cgS9_IDN;
		    throw CGEMMsgErr(err);
		}
        
        uint32 uiTRID = 0;
        recvMsg.data.GetNextValue(type, &uiTRID);        

		char DSPER[9]; //time format hhmmsscc or hhmmss

		if (recvMsg.data.GetNextCount() > 8)
		{
			S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
		}
             
        nCount = recvMsg.data.GetNextValue(SEMI_A, DSPER);
        DSPER[nCount] = '\0';
        
        //getting the trace period in milliseconds
        uint32 uiH = 0;
        uint32 uiM = 0;
        uint32 uiS = 0;

        sscanf(DSPER, "%2u%2u%2u", &uiH, &uiM, &uiS);

        //in milliseconds
        uint32 uiDSPER = 1000 * uiS + 60000 * uiM + 36000000 * uiH;
        
        type = recvMsg.data.GetNextDataType();
        if (!isSupportedIDType(type)) 
        {
            //we don't support SEMI_A for IDs
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
         
        uint32 uiTOTSMP = 0;
        recvMsg.data.GetNextValue(type, &uiTOTSMP); 
                            
        type = recvMsg.data.GetNextDataType();
        if (!isSupportedIDType(type)) 
        {
            //we don't support SEMI_A for IDs
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
     
        uint32 uiREPGSZ = 0;
        recvMsg.data.GetNextValue(type, &uiREPGSZ);

        nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
        bool bAllVIDValid = true;
        for (SECS_COUNT i = 0 ; i < nCount; ++i)
        {
            VID uiID = 0;
            type = recvMsg.data.GetNextDataType();
            recvMsg.data.GetNextValue(type, &uiID);             
            if (!mgr.getConfig().isVarExist(uiID))
            {
                bAllVIDValid = false;
                TIAACK = 5;
                break;
            }
            listVID.push_back(uiID);

        }

        if (bAllVIDValid)
        {
            TIAACK = mgr.getConfig().traceInitialize(uiTRID,
                uiDSPER, uiTOTSMP, uiREPGSZ, listVID);
        }   
        
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &TIAACK, 1);   
    }
}

void ProcessS2F25(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message

	if(recvMsg.data.GetDataType() != SEMI_B)
	{
		S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
	}
    
	//message to be sent
    if(recvMsg.hdr.W)
    {
        //received message
        SECS_COUNT nCount = recvMsg.data.GetCount();
        if (nCount)
        {
            SECS_BYTE* pBuf = new SECS_BYTE[nCount];
        
            nCount = recvMsg.data.GetFirstValue(SEMI_B, pBuf);
            sendMsg.data.SetFirstValue(SEMI_B, pBuf, nCount);

            delete[] pBuf;   
        }
        else
        {
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
    }
}

void ProcessS2F29(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    ListVID listVID;
    SECS_U4 nVID;
    
    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount)
    {
        //request specified VID's
        for (SECS_COUNT i = 0; i < nCount; i++)
        {
            nVID = 0;
            eSEMISecsType  type = recvMsg.data.GetNextDataType();

            if (!isSupportedIDType(type))
			{
                S9ErrTypes err = cgS9_IDN;
		        throw CGEMMsgErr(err);
			}
			
			recvMsg.data.GetNextValue(type, &nVID);
            listVID.push_back(nVID);
        }
    }
    else
    {
        //request all ECID's
        mgr.getConfig().getVIDList(listVID, cgEC);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        SECS_COUNT nVarCount = listVID.size();
       
        sendMsg.data.SetFirstValue(SEMI_L, NULL, nVarCount);

        ListVID::iterator iter;
        
        for (iter = listVID.begin(); 
             iter != listVID.end(); 
             ++iter)
        {
            try
            {
                const VarCfgItem* pVar = mgr.getConfig().getVarCfgItem(*iter);
                if (pVar->getVarType() == cgEC &&
                    pVar->getAccessType() == cgPUBLIC)
                {
                    ECCfgItem* pECVar = (ECCfgItem*)pVar;

                    VID uiID = pECVar->getID();
                    const char* pszRefName = pECVar->getRefName();
                    const CDataItem& diMinVal = pECVar->getMinValue();
                    const CDataItem& diMaxVal = pECVar->getMaxValue();
                    const CDataItem& diDefVal = pECVar->getDefaultValue();
                    const char* pszUnits =   pECVar->getUnits();

                    sendMsg.data.SetNextValue(SEMI_L, NULL, 6);
                    sendMsg.data.SetNextValue(SEMI_U4, &uiID, 1);
                    sendMsg.data.SetNextValue(SEMI_A, (void*)pszRefName, 
                        strlen(pszRefName));
                
                    sendMsg.data.CatDataItem(&diMinVal);
                    sendMsg.data.CatDataItem(&diMaxVal);
                    sendMsg.data.CatDataItem(&diDefVal);

                    sendMsg.data.SetNextValue(SEMI_A, (void*)pszUnits, 
                        strlen(pszUnits));
                }
                else
                {
                    throw CGEMErr();
                }
            }
            catch(CGEMErr)
            {
                VID uiID = 0;
                sendMsg.data.SetNextValue(SEMI_L, NULL, 6);
                sendMsg.data.SetNextValue(SEMI_U4, &uiID, 1);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
            }
        }
    }
}

void ProcessS2F31(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    char buf[17] = {0};
    //received message

	if (recvMsg.data.GetDataType() == SEMI_A &&
		recvMsg.data.GetCount() <= 16)
	{
		SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_A, buf);

		SECS_BYTE TIACK = 1; //0 = OK
			                 //1 = Error, not done
				             //2-63 Reserved

		RC2Equip* pRC2Equip =  mgr.getRC2();
		if (pRC2Equip)
		{
			//ASK the equipment to set date & time
			TIACK = pRC2Equip->getTIAC(buf, nCount);
		}

		//message to be sent
		if(recvMsg.hdr.W)
		{
			//Create message
			sendMsg.data.SetFirstValue(SEMI_B, &TIACK, 1);   
		}
	}
	else
	{
		S9ErrTypes err = cgS9_IDN;
		throw CGEMMsgErr(err);
	}
}

void ProcessS2F33(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_BYTE DRACK = 0;    //0 = Accept
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one RPTID already defined
                            //4 = Denied. At least VID does not exist
                            //>4 = Other errors
                            //5-63 Reserved
    ListVID lstRPTID;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        //STEP 1: reading DATAID(format 20, 3(), 5())
        eSEMISecsType type = recvMsg.data.GetNextDataType();
        if (type == SEMI_A) 
        {
            //SEMI_A
            nCount = recvMsg.data.GetNextDataCount();
            char* pszDATAID = new char[nCount+1];
            
            nCount = recvMsg.data.GetNextValue(type, pszDATAID);
            pszDATAID[nCount] = '\0';

            delete[] pszDATAID;
        }
        else
        {
            if(CDataItem::IsDataTypeInGroup(type, SEMI_GI))
            {
                SECS_I8 iDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &iDATAID);
            }
            else if(CDataItem::IsDataTypeInGroup(type, SEMI_GU))
            {
                SECS_U8 uiDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &uiDATAID);
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }
        }

        //STEP 2: reports lists
        SECS_COUNT nRepCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

        if (nRepCount == 0)
        {
            //need to delete all report definitions and associated links
            try
            {
                mgr.getConfig().deleteAllReports();
            }
            catch (CGEMErr) 
            {
                DRACK = 2;                
            }
        }
        else
        {
            for (SECS_COUNT i = 0; i < nRepCount; ++i)    
            {
                nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
                if (nCount == 2)
                {
                    //STEP 3: reading RPTID(format 20, 3(), 5())
                    type = recvMsg.data.GetNextDataType();
                    if (!isSupportedIDType(type)) 
                    {
                        S9ErrTypes err = cgS9_IDN;
                        throw CGEMMsgErr(err);
                    }
                    else
                    {
                        RPTID uiRPTID = 0;
                        nCount = recvMsg.data.GetNextValue(type, &uiRPTID);
                        
                        //STEP 4: reading VID list
                        SECS_COUNT nVIDCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

                        if (nVIDCount == 0)
                        {
                            //need to delete report definition and associated links
                            MapRep::iterator iterDel;
                            try
                            {
                                mgr.getConfig().deleteReport(uiRPTID, iterDel);
                            }
                            catch(CGEMErr)
                            {
                                DRACK = 2;
                            }
                            
                        }
                        else
                        {
                            ListVID lstVID;
                            for (SECS_COUNT j = 0; j < nVIDCount; ++j)
                            {
                                type = recvMsg.data.GetNextDataType();
                                if (!isSupportedIDType(type)) 
                                {
                                    S9ErrTypes err = cgS9_IDN;
                                    throw CGEMMsgErr(err);
                                }
                                else
                                {
                                    VID uiVID = 0; 
                                    nCount = recvMsg.data.GetNextValue(type, &uiVID);
                                    
                                    if (!mgr.getConfig().isVarExist(uiVID))
                                    {
                                        DRACK = 4;
                                        break;
                                    }
                                    else
                                    {
                                        lstVID.push_back(uiVID);
                                    }
                                }
                            }
                            if (DRACK == 0)
                            {
                                DRACK = mgr.getConfig().defineReport(uiRPTID, lstVID);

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
                else
                {
                    S9ErrTypes err = cgS9_IDN;
                    throw CGEMMsgErr(err);
                }
            }
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    if (DRACK != 0)
    {
        ListVID::iterator iter;
        for (iter = lstRPTID.begin(); iter != lstRPTID.end(); ++iter)
        {
            MapRep::iterator iterDel;
            mgr.getConfig().deleteReport(*iter, iterDel);
        }
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &DRACK, 1);   
    }
}

void ProcessS2F35(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{

    SECS_BYTE LRACK = 0;    //0 = Accepted
                            //1 = Denied. Insufficient space
                            //2 = Denied. Invalid format
                            //3 = Denied. At least one CEID link already defined
                            //4 = Denied. At least one CEID does not exist
                            //5 = Denied. At least one RPTID does not exist
                            //>5 = Other errors
                            //6-63 Reserved
    ListVID lstCEID;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        //STEP 1: reading DATAID(format 20, 3(), 5())
        eSEMISecsType type = recvMsg.data.GetNextDataType();
        if (type == SEMI_A) 
        {
            //SEMI_A
            nCount = recvMsg.data.GetNextDataCount();
            char* pszDATAID = new char[nCount+1];
            
            nCount = recvMsg.data.GetNextValue(type, pszDATAID);
            pszDATAID[nCount] = '\0';

            delete[] pszDATAID;
        }
        else
        {
            if(CDataItem::IsDataTypeInGroup(type, SEMI_GI))
            {
                SECS_I8 iDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &iDATAID);
            }
            else if(CDataItem::IsDataTypeInGroup(type, SEMI_GU))
            {
                SECS_U8 uiDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &uiDATAID);
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }
        }

        //STEP 2: CEID lists
        SECS_COUNT nCEIDCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

        if (nCEIDCount == 0)
        {
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
        else
        {
            for (SECS_COUNT i = 0; i < nCEIDCount; ++i)    
            {
                nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
                if (nCount == 2)
                {
                    //STEP 3: reading CEID(format 20, 3(), 5())
                    type = recvMsg.data.GetNextDataType();
                    if (!isSupportedIDType(type)) 
                    {
                        S9ErrTypes err = cgS9_IDN;
                        throw CGEMMsgErr(err);
                    }
                    else
                    {
                        VID uiCEID = 0;
                        nCount = recvMsg.data.GetNextValue(type, &uiCEID);

                        if (!mgr.getConfig().isCEExist(uiCEID))
                        {
                            LRACK = 4;
                            break;    
                        }
                        
                        //STEP 4: reading RPTID list
                        SECS_COUNT nRPTCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

                        if (nRPTCount == 0)
                        {
                            try
                            {
                                //need to delete report definition and associated links
                                mgr.getConfig().deleteCELinkedReport(uiCEID);
                            }
                            catch (CGEMErr) 
                            {
                                LRACK = 4;
                            }
                            
                        }
                        else
                        {
                            ListVID lstRPTID;
                            for (SECS_COUNT j = 0; j < nRPTCount; ++j)
                            {
                                type = recvMsg.data.GetNextDataType();
                                if (!isSupportedIDType(type)) 
                                {
                                    S9ErrTypes err = cgS9_IDN;
                                    throw CGEMMsgErr(err);
                                }
                                else
                                {
                                    VID uiRPTID = 0;
                                    nCount = recvMsg.data.GetNextValue(type, &uiRPTID);
                                    
                                    if (!mgr.getConfig().isRptExist(uiRPTID))
                                    {
                                        LRACK = 5;
                                        break;
                                    }
                                    
                                    lstRPTID.push_back(uiRPTID);
                                }
                            }
                            if (LRACK == 0)
                            {
                                try
                                {
                                    LRACK = mgr.getConfig().linkReport(uiCEID, lstRPTID);
                                }
                                catch(CGEMErr)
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
                }
                else
                {
                    S9ErrTypes err = cgS9_IDN;
                    throw CGEMMsgErr(err);
                }
            }
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    if (LRACK != 0)
    {
        ListVID::iterator iter;
        for (iter = lstCEID.begin(); iter != lstCEID.end(); ++iter)
        {
            mgr.getConfig().deleteCELinkedReport(*iter);
        }
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &LRACK, 1);   
    }
}

void ProcessS2F37(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_BYTE ERACK = 0; //0 = Accepted
                         //1 = Denied. At least one CEID does not exist
                         //>1 = Other Errors
                         //2-63 Reserved


    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        bool bIsEnable = false;

        recvMsg.data.GetNextValue(SEMI_BOOL, &bIsEnable);

        SECS_COUNT nCEIDCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

        ListVID lstCEID;
        if (nCEIDCount == 0)
        {
            //all events should be enabled/disabled
            mgr.getConfig().getCEIDList(lstCEID);
        }
        else
        {
            for(SECS_COUNT i = 0; i < nCEIDCount; ++i)
            {
                eSEMISecsType type = recvMsg.data.GetNextDataType();
                if (!isSupportedIDType(type)) 
                {
                    S9ErrTypes err = cgS9_IDN;
                    throw CGEMMsgErr(err);
                }
                else
                {
                    VID uiCEID = 0;
                    nCount = recvMsg.data.GetNextValue(type, &uiCEID);

                    if (!mgr.getConfig().isCEExist(uiCEID))
                    {
                        ERACK = 1;
                        break;    
                    }
                    lstCEID.push_back(uiCEID);
                }
            }
        }
        if (ERACK == 0)
        {
            //we continue only if all given CEID exist.
            
            ListVID::iterator iter;
            for (iter = lstCEID.begin(); iter != lstCEID.end(); ++iter)
            {
                mgr.getConfig().setEventStatus((*iter), bIsEnable);
            }
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    
    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ERACK, 1);   
    }
}

void ProcessS2F41(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    eHCACK HCACK = HCACK_OTHER;

    CDataItem diRespond;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        RC2Equip* pRC2Equip =  mgr.getRC2();
        if (pRC2Equip)
        {
            //ASK the equipment to perform the remote command
            HCACK = pRC2Equip->hostRemoteCommand(recvMsg.data, diRespond);
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
        sendMsg.data.SetNextValue(SEMI_B, &HCACK, 1);   

        if (HCACK != HCACK_WRONG_PARAM)
        {
            sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
        }
        else
        {
            sendMsg.data.CatDataItem(&diRespond);
        }
    }
}

void ProcessS2F43(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B RSPACK = 0;  //Reset Spooling Acknowledge
                        //0 = Acknowledge, spooling setup accepted
                        //1 = Spooling setup rejected
                        //2-63 Reserved

    std::list<CDataItem> lstErrStreams;

    //received message
    SECS_COUNT nStreamsCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    
    //turn of spooling for all functions of all streams
    try
    {
        mgr.getSpoolSM().setSpoolForAll(false);
    }
    catch (CGEMErr& E)
    {
        RSPACK = 1;
        mgr.getLog()->add(PrgError, NULL, E.what());
    }
    
    if(nStreamsCount)
    {
        for(SECS_COUNT i = 0; i < nStreamsCount; ++i)
        {
            SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

            if (nCount == 2)
            {
                SECS_U1 S = 0;
                recvMsg.data.GetNextValue(SEMI_U1, &S);

                SECS_COUNT nFunctionsCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

                if (nFunctionsCount == 0)
                {
                    //turn on spooling for all functions of stream S
                    try
                    {
                        eCGSpoolErr ret = mgr.getSpoolSM().setSpoolForStream(S, true);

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
                    catch (CGEMErr& E)
                    {
                        RSPACK = 1;
                        mgr.getLog()->add(PrgError, NULL, E.what());
                    }
                }
                else
                {
                    //A defined list of functions for a stream will
                    //replace any previously selected functions.
                    try
                    {
                        eCGSpoolErr ret = mgr.getSpoolSM().setSpoolForStream(S, false);

                        if (ret != cgSP_OK)
                        {
                            CDataItem diErr;
                            diErr.SetFirstValue(SEMI_L, NULL, 3);
                            diErr.SetNextValue(SEMI_U1, &S, 1);
                            diErr.SetNextValue(SEMI_B, &ret, 1);
                            diErr.SetNextValue(SEMI_L, NULL, nFunctionsCount);

                            for(SECS_COUNT j = 0; j < nFunctionsCount; ++j)
                            {
                               SECS_U1 F = 0;
                               recvMsg.data.GetNextValue(SEMI_U1, &F);
                               diErr.SetNextValue(SEMI_U1, &F, 1);
                            }

                            lstErrStreams.push_back(diErr);   
                            
                            continue;
                        }
                    }
                    catch (CGEMErr& E)
                    {
                        RSPACK = 1;
                        mgr.getLog()->add(PrgError, NULL, E.what());
                    }

                    try
                    {
                        CDataItem diErr;
                        diErr.SetFirstValue(SEMI_L, NULL, 3);
                        diErr.SetNextValue(SEMI_U1, &S, 1);

                        //we will count the number of functions on which
                        //the setSpoolFor function will fail and we will keep the 
                        //functions number in the list, so at the end, if the list is
                        //not empty(at least one error is detected) we will add the number of
                        //list elements to the diErr and sequently the functions number on which 
                        //setSpoolFor fails. And finally, we will add this diErr to the 
                        //errorneus streams lstErrStreams list.

                        std::list<SECS_U1> lstErrFunctions;

                        eCGSpoolErr ret;
                        for(SECS_COUNT j = 0; j < nFunctionsCount; ++j)
                        {
                           SECS_U1 F = 0;
                           recvMsg.data.GetNextValue(SEMI_U1, &F);
                           ret = mgr.getSpoolSM().setSpoolFor(S, F, true);   

                           if (ret != cgSP_OK)
                           {
                               lstErrFunctions.push_back(F);
                           }
                        }
                        
                        if (!lstErrFunctions.empty())
                        {
                            diErr.SetNextValue(SEMI_B, &ret, 1);
                            diErr.SetNextValue(SEMI_L, NULL, lstErrFunctions.size());
                            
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
                    catch (CGEMErr& E)
                    {
                        RSPACK = 1;
                        mgr.getLog()->add(PrgError, NULL, E.what());
                    }
                }
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);   
            }
        }
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {

		sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
		sendMsg.data.SetNextValue(SEMI_B, &RSPACK, 1);

		if (lstErrStreams.empty())
		{
			sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
		}
		else
		{
			sendMsg.data.SetNextValue(SEMI_L, NULL, lstErrStreams.size());
        
			std::list<CDataItem>::iterator iter;

			for(iter = lstErrStreams.begin(); iter != lstErrStreams.end(); ++iter)
			{
				sendMsg.data.CatDataItem(&(*iter));  
			}
		}
	}
}


void ComposeS2F45Error(CDataItem& diError, SECS_U4 uiVID, SECS_B VLAACK, 
                       SECS_B LVACK, SECS_B LIMITID, SECS_B LIMITACK)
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

void ProcessS2F45(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //because partial changes are not allowed, we need to keep
    //all limit definitions in temporary data structures.
    MapLimit mapLimitTemp;

    CDataItem diError;

    SECS_B VLAACK = 0;  //Variable Limit Attribute Acknowledge Code, 1 byte
                        //  0 = Acknowledge, command will be performed
                        //  1 = Limit attribute definition error
                        //  2 = Cannot perform now
                        //  >2 = Other equipment-specific error
                        //  3-63 Reserved

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);

    if (nCount == 2)
    {
        //STEP 1: reading DATAID(format 20, 3(), 5())
        eSEMISecsType type = recvMsg.data.GetNextDataType();
        if (type == SEMI_A) 
        {
            //SEMI_A
            nCount = recvMsg.data.GetNextDataCount();
            char* pszDATAID = new char[nCount+1];
            
            nCount = recvMsg.data.GetNextValue(type, pszDATAID);
            pszDATAID[nCount] = '\0';

            delete[] pszDATAID;
        }
        else
        {
            if(CDataItem::IsDataTypeInGroup(type, SEMI_GI))
            {
                SECS_I8 iDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &iDATAID);
            }
            else if(CDataItem::IsDataTypeInGroup(type, SEMI_GU))
            {
                SECS_U8 uiDATAID = 0;
                nCount = recvMsg.data.GetNextValue(type, &uiDATAID);
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }
        }
        
        //STEP 2: reading the number of variables in the limits definition
        SECS_COUNT nVarCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
        
        for (SECS_COUNT i = 0; i < nVarCount; ++i)
        {

            //STEP3: reading limits for given VID
            nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

            if (nCount == 2)
            {
                eSEMISecsType type = recvMsg.data.GetNextDataType();
                if (type != SEMI_A) 
                {
                    VID uiVID = 0;
                    recvMsg.data.GetNextValue(type, &uiVID);
                    
                    if (!mgr.getConfig().isVarExist(uiVID))
                    {
                        //variable does not exist
                        VLAACK = 1;
                        ComposeS2F45Error(diError, uiVID, VLAACK, 1);
                        break;
                    }
                    else
                    {
                        if (!mgr.getConfig().isVarHasLimitCapability(uiVID))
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

                    SECS_COUNT nLimCount = recvMsg.data.GetNextValue(SEMI_L, NULL);
                    for (SECS_COUNT j = 0; j < nLimCount; ++j)
                    {

                        nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

                        if (nCount == 2)
                        {
                            SECS_B LIMITID = 0;
                            recvMsg.data.GetNextValue(SEMI_B, &LIMITID);

                            nCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

                            //limit definition structure

                            //if the limit should be defined, lprm will
                            //contain the actual limit values (UPPERDB, LOWERDB),
                            //otherwise it will be empty(which means that previously
                            //defined limits should be deleted)

                            LimitPrm* pLimitPrm = new LimitPrm;
                            pLimitPrm->LIMITID = LIMITID;
                            //pLimitPrm->uiVID = uiVID;

                            if (nCount == 2)
                            {
                                //we are going to define a new limit
                                
                                //Reading UPPERDB and LOWERDB
                                eSEMISecsType type = recvMsg.data.GetNextDataType();

                                if (type == SEMI_BOOL)
                                {
                                    SECS_BOOL bVal = false;

                                    recvMsg.data.GetNextValue(type, &bVal);
                                    pLimitPrm->diUpperDB.SetFirstValue(type, &bVal, 1);

                                    bVal = false;
                                    recvMsg.data.GetNextValue(type, &bVal);
                                    pLimitPrm->diLowerDB.SetFirstValue(type, &bVal, 1);
                                }
                                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GI))
                                {
                                    SECS_I8 iVal = 0;
                                
                                    recvMsg.data.GetNextValue(type, &iVal);
                                    pLimitPrm->diUpperDB.SetFirstValue(type, &iVal, 1);
                            
                                    iVal = 0;
                                    recvMsg.data.GetNextValue(type, &iVal);
                                    pLimitPrm->diLowerDB.SetFirstValue(type, &iVal, 1);

                                }
                                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GF))
                                {
                                    if(type == SEMI_F4)
                                    {
                                        SECS_F4 fVal = 0;

                                        recvMsg.data.GetNextValue(type, &fVal);
                                        pLimitPrm->diUpperDB.SetFirstValue(type, &fVal, 1);

                                        fVal = 0;
                                        recvMsg.data.GetNextValue(type, &fVal);
                                        pLimitPrm->diLowerDB.SetFirstValue(type, &fVal, 1);
                                    }
                                    else
                                    {
                                        SECS_F8 fVal = 0;

                                        recvMsg.data.GetNextValue(type, &fVal);
                                        pLimitPrm->diUpperDB.SetFirstValue(type, &fVal, 1);

                                        fVal = 0;
                                        recvMsg.data.GetNextValue(type, &fVal);
                                        pLimitPrm->diLowerDB.SetFirstValue(type, &fVal, 1);
                                    }
                                    
                                }
                                else if (CDataItem::IsDataTypeInGroup(type, SEMI_GU))
                                {
                                    SECS_U8 uVal = 0;

                                    recvMsg.data.GetNextValue(type, &uVal);
                                    pLimitPrm->diUpperDB.SetFirstValue(type, &uVal, 1);

                                    uVal = 0;
                                    recvMsg.data.GetNextValue(type, &uVal);
                                    pLimitPrm->diLowerDB.SetFirstValue(type, &uVal, 1);
                                }
                                else
                                {
                                    delete pLimitPrm;

                                    S9ErrTypes err = cgS9_IDN;
                                    throw CGEMMsgErr(err);
                                }

                                //LIMITACK Format: 10
                                //  Acknowledgment code for variable limit attribute set, 1 byte
                                //  1 = LIMITID does not exist
                                //  2 = UPPERDB > LIMITMAX
                                //  3 = LOWERDB < LIMITMIN
                                //  4 = UPPERDB < LOWERDB
                                //  5 = Illegal format specified for UPPERDB or LOWERDB
                                //  6 = ASCII value cannot be translated to numeric
                                //  7 = Duplicate limit definition for this variable
                                //  >7 = Other equipment-specific error
                                //  8-63 Reserved

                                // Here we need to check LIMIT values if they are acceptable,
                                // The limits are acceptable in the following cases:

                                // 1. LIMITMAX >= UPPERDB >= LOWERDB >= LIMITMIN;
                                //    
                                // 2. If either UPPERDB or LOWERDB is defined, both
                                //    must be defined; if either UPPERDB or
                                //    LOWERDB is undefined, both must be undefined.

                                if (mgr.getConfig().isLimitIDExist(uiVID, LIMITID))
                                {
                                    mgr.getConfig().deleteLimit(uiVID, LIMITID);
                                }
                                SVCfgItem* pVar = (SVCfgItem*)mgr.getConfig().getVarCfgItem(uiVID);

                                if (pVar->getDataType() == pLimitPrm->diUpperDB.GetDataType() &&
                                    pVar->getDataType() == pLimitPrm->diLowerDB.GetDataType())
                                {
                                    if (pLimitPrm->diUpperDB <= pVar->getLimitsMax())
                                    {
                                        if (pLimitPrm->diUpperDB >= pLimitPrm->diLowerDB)
                                        {
                                            if (pLimitPrm->diLowerDB >= pVar->getLimitsMin())
                                            {
                                                //everything is ok
                                            }
                                            else
                                            {
                                                VLAACK = 1;
                                                ComposeS2F45Error(diError, uiVID, VLAACK, 4, LIMITID, 3);

                                                delete pLimitPrm;

                                                break;
                                            }
                                        }
                                        else
                                        {
                                            VLAACK = 1;
                                            ComposeS2F45Error(diError, uiVID, VLAACK, 4, LIMITID, 4);

                                            delete pLimitPrm;

                                            break;
                                        }

                                    }
                                    else
                                    {
                                        VLAACK = 1;
                                        ComposeS2F45Error(diError, uiVID, VLAACK, 4, LIMITID, 2);

                                        delete pLimitPrm;

                                        break;
                                    }
                                }
                                else
                                {   
                                    VLAACK = 1;
                                    ComposeS2F45Error(diError, uiVID, VLAACK, 4, LIMITID, 5);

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

                                pLimitPrm->diUpperDB.SetFirstValue(SEMI_L, NULL, 0);
                                pLimitPrm->diLowerDB.SetFirstValue(SEMI_L, NULL, 0);

                                if (!mgr.getConfig().isLimitIDExist(uiVID, LIMITID))
                                {
                                    //there is no previously defined limitid
                                    VLAACK = 1;
                                    ComposeS2F45Error(diError, uiVID, VLAACK, 4, LIMITID, 1);

                                    delete pLimitPrm;

                                    break;
                                }
                            }
                            else
                            {
                                delete pLimitPrm;

                                S9ErrTypes err = cgS9_IDN;
                                throw CGEMMsgErr(err);
                            }
                            
                            listLimitTemp.push_back(pLimitPrm);
                        }
                        else
                        {
                            S9ErrTypes err = cgS9_IDN;
                            throw CGEMMsgErr(err);
                        }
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
                else
                {
                    S9ErrTypes err = cgS9_IDN;
                    throw CGEMMsgErr(err);                    
                }
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    if (VLAACK == 0)
    {
        //perform updates of limits definition
        if (mapLimitTemp.empty())
        {
            mgr.getConfig().deleteAllLimits();
        }
        else
        {
            MapLimit::iterator iter;
            for (iter = mapLimitTemp.begin(); 
                 iter != mapLimitTemp.end(); 
                 ++iter)
            {
                VID uiVID = (*iter).first;
                ListLimit lstLim = (*iter).second;

                if(lstLim.empty())
                {
                    mgr.getConfig().deleteLimit(uiVID);
                }
                else
                {
                    ListLimit::iterator iterList;
            
                    for(iterList = lstLim.begin(); 
                        iterList != lstLim.end();
                        ++iterList)
                    {
                        LimitPrm* pLimitPrm = *iterList;

                        if(pLimitPrm->diUpperDB.GetCount() == 0 &&
                           pLimitPrm->diLowerDB.GetCount() == 0)
                        {
                            mgr.getConfig().deleteLimit(uiVID, 
                                pLimitPrm->LIMITID);
                        }
                        else
                        {
                            mgr.getConfig().defineLimit(uiVID, pLimitPrm);
                        }
                    }
                }
            }
        }
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        if (VLAACK != 0)
        {
            sendMsg.data = diError;
        }
        else
        {
            sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
            sendMsg.data.SetNextValue(SEMI_B, &VLAACK, 1);
            sendMsg.data.SetNextValue(SEMI_L, NULL, 0);
        }
    }
}

void ProcessS2F47(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
 
    ListVID lstVID;
    //received message
    SECS_COUNT nVarCount= recvMsg.data.GetFirstValue(SEMI_L, NULL);
    
    //request specified VID's
    for (SECS_COUNT i = 0; i < nVarCount; ++i)
    {
        VID uiVID = 0;
        eSEMISecsType  type = recvMsg.data.GetNextDataType();
        recvMsg.data.GetNextValue(type, &uiVID);
        lstVID.push_back(uiVID);
    }

    if (recvMsg.hdr.W)
    {
        mgr.getConfig().prepareLimitReport(lstVID, sendMsg.data);
    }
}

void ProcessS5F3(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_BYTE ACKC5 = 0; //0 = Accepted
                         //>0 = Error, not accepted
                         //1-63 Reserved


    ListVID lstALID;
    bool bEnableAlarm = false;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);

    if (nCount == 2)
    {

        SECS_B ALED = 0;
        recvMsg.data.GetNextValue(SEMI_B, &ALED);

        if (ALED > 0x79)
        {
            bEnableAlarm = true;
        }

        eSEMISecsType type = recvMsg.data.GetNextDataType();
        if (!isSupportedIDType(type)) 
        {
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
        else
        {
            VID uiALID = 0;
            nCount = recvMsg.data.GetNextValue(type, &uiALID);

            if (nCount == 0 || uiALID == 0)
            {
                //set on/off for all alarms
                mgr.getConfig().getALIDList(lstALID);
            }
            else
            {
                //set on/off for specified alarm
                if (!mgr.getConfig().isALExist(uiALID))
                {
                    ACKC5 = 1;
                }
                else
                {
                    lstALID.push_back(uiALID);
                }
            }
        }

        if (ACKC5 == 0)
        {
            ListVID::iterator iter;

            for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
            {
                mgr.getConfig().setAlarmStatus(*iter, bEnableAlarm);
            }
        }
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    
    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC5, 1);   
    }
}

void ProcessS5F5(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
     //received message
    eSEMISecsType type = recvMsg.data.GetDataType();
    if (!isSupportedIDType(type)) 
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    
	ListVID lstALID;

    SECS_COUNT nAlCount = recvMsg.data.GetCount();
	if(nAlCount == 0)
	{
		//request all alarms info
		mgr.getConfig().getALIDList(lstALID);
	}
	else
	{
		VID* puiALID = new VID[nAlCount];
		memset(puiALID, 0, nAlCount * sizeof(VID));

		try 
		{
			recvMsg.data.GetNextValue(type, puiALID);
		}
		catch(SECSError::SECS_error)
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
    if(recvMsg.hdr.W)
    {
		//Create message
		sendMsg.data.SetFirstValue(SEMI_L, NULL, lstALID.size());

		std::list<VID>::const_iterator iter;
		for (iter = lstALID.begin(); iter != lstALID.end(); ++iter)
		{
			sendMsg.data.SetNextValue(SEMI_L, NULL, 3);

			const SECS_U4& alid = (*iter);
			SECS_B alcd = 0;
			const char* altx = NULL;

			if (mgr.getConfig().isALExist(alid))
            {
                const ALCfgItem* pAlarm = mgr.getConfig().getALCfgItem(alid);
                alcd = pAlarm->getALCD();
                altx = pAlarm->getALTX();
            
                sendMsg.data.SetNextValue(SEMI_B, &alcd, 1);
                sendMsg.data.SetNextValue(SEMI_U4, &alid, 1);
                sendMsg.data.SetNextValue(SEMI_A, altx, 
                    (SECS_COUNT)strlen(altx));
            }
            else
            {
                sendMsg.data.SetNextValue(SEMI_B, NULL, 0);
                sendMsg.data.SetNextValue(SEMI_U4, &alid, 1);
                sendMsg.data.SetNextValue(SEMI_A, NULL, 0);
            }
		}
    }
    
}

void ProcessS5F7(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //header only
	checkMsgIsHeaderOnly(recvMsg);

     //message to be sent
    if(recvMsg.hdr.W)
    {
        ListVID lstALIDEnabled;
        mgr.getConfig().getALIDEnabledList(lstALIDEnabled);
        
        //Create message
        sendMsg.data.SetFirstValue(SEMI_L, NULL, lstALIDEnabled.size());   
    
        ListVID::iterator iter;
        for (iter = lstALIDEnabled.begin(); 
             iter != lstALIDEnabled.end(); ++iter)
        {
            sendMsg.data.SetNextValue(SEMI_L, NULL, 3);
            
            const ALCfgItem* pAlarm = mgr.getConfig().getALCfgItem(*iter);

            SECS_U4 ALID = (*iter);
            SECS_B ALCD = pAlarm->getALCD();;
            const char* ALTX = pAlarm->getALTX();
            
            sendMsg.data.SetNextValue(SEMI_B, &ALCD, 1);
            sendMsg.data.SetNextValue(SEMI_U4, &ALID, 1);
            sendMsg.data.SetNextValue(SEMI_A, ALTX, strlen(ALTX));
        }
    }
}

void ProcessS6F15(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    VID uiCEID = 0;
    eSEMISecsType type = recvMsg.data.GetDataType();
    if (!isSupportedIDType(type)) 
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    else
    {
        recvMsg.data.GetFirstValue(type, &uiCEID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        mgr.getConfig().prepareEventReport(uiCEID, sendMsg.data, false);
    }
}

void ProcessS6F17(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    VID uiCEID = 0;
    eSEMISecsType type = recvMsg.data.GetDataType();
    if (!isSupportedIDType(type)) 
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    else
    {
        recvMsg.data.GetFirstValue(type, &uiCEID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        mgr.getConfig().prepareEventReport(uiCEID, sendMsg.data, true);
    }
}

void ProcessS6F19(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    VID uiRPTID = 0;
    eSEMISecsType type = recvMsg.data.GetDataType();
    if (!isSupportedIDType(type)) 
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    else
    {
        recvMsg.data.GetFirstValue(type, &uiRPTID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        mgr.getConfig().prepareIndividualReport(uiRPTID, sendMsg.data, false);
    }
}

void ProcessS6F21(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    VID uiRPTID = 0;
    eSEMISecsType type = recvMsg.data.GetDataType();
    if (!isSupportedIDType(type)) 
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    else
    {
        recvMsg.data.GetFirstValue(type, &uiRPTID);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        mgr.getConfig().prepareIndividualReport(uiRPTID, sendMsg.data, true);
    }
}

void ProcessS6F23(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_BYTE RSDA = 0; 
                        //0 = OK
                        //1 = Denied, busy try later
                        //2 = Denied, spooled data does not exist
                        //3-63 Reserved

    SECS_U1 RSDC = 0;   //0 = Transmit Spooled Messages
                        //1 = Purge Spooled Messages
                        //2-63 Reserved

    //received message
  

    eCGStateErr ret = cgSE_Unknown;

    recvMsg.data.GetFirstValue(SEMI_U1, &RSDC);
    
    if (mgr.getSpoolSM().getSpoolConfig() == cgSpoolEnabled)
    {

        if (RSDC == 1)
        {
            if (mgr.getSpoolSM().getSpoolState() != cgSpoolInactive)
            {
                //ret = mgr.getSpoolSM().deactivate(true);
                ret = cgSE_OK;
            }
            else
            {
                ret = cgSE_OK;
                RSDA = 2;
            }
        }
        else if(RSDC == 0)
        {
            //we will post process transmit spool messages  (RSDC = 0)
            //because this can take long time but first we need to answer with S6F24
            ret = cgSE_OK;

            if (mgr.getSpoolSM().getSpoolState() == cgSpoolInactive)
            {
                RSDA = 2;
            }

        }
        else
        {
            S9ErrTypes err = cgS9_IDN;
            throw CGEMMsgErr(err);
        }
    }
    else
    {
        ret = cgSE_OK;
        RSDA = 2;
    }

    if (ret != cgSE_OK)
    {
        RSDA = 3;
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &RSDA, 1);   
    }

}

void ProcessS7F1 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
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
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);

    bool bIsFormatCorrect = false;

    if (nCount == 2)
    {
        eSEMISecsType typePPID = recvMsg.data.GetNextDataType();
        if (typePPID == SEMI_A || typePPID == SEMI_B)
        {
            if (recvMsg.data.GetNextDataCount() <= MAX_PPID)
            {
                char PPID[MAX_PPID  + 1];
                nCount = recvMsg.data.GetNextValue(typePPID, PPID);
                PPID[nCount] = '\0';

                eSEMISecsType typeLEN = recvMsg.data.GetNextDataType();

                //checking the format 3() or 5()
                if (CDataItem::IsDataTypeInGroup(typeLEN, SEMI_GU) ||
                    CDataItem::IsDataTypeInGroup(typeLEN, SEMI_GI))
                {
                    SECS_U8 nLen = 0;
                    recvMsg.data.GetNextValue(typeLEN, &nLen);

                    bIsFormatCorrect = true;

                    RC2Equip* pRC2Equip =  mgr.getRC2();
        
                    if (pRC2Equip)
                    {
                        //ASK the equipment for process program grant status
                        PPGNT = pRC2Equip->getPPGNT(PPID, nLen);
                    }
                    else
                    {
                        PPGNT = 5;
                    }
                }
            }
        }
    }
    
    if (!bIsFormatCorrect)
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &PPGNT, 1);   
    }
}

void ProcessS7F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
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
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);

    bool bIsFormatCorrect = false;

    if (nCount == 2)
    {
        eSEMISecsType typePPID = recvMsg.data.GetNextDataType();
        if (typePPID == SEMI_A || typePPID == SEMI_B)
        {
            if (recvMsg.data.GetNextDataCount() <= MAX_PPID)
            {
                char PPID[MAX_PPID  + 1];
                nCount = recvMsg.data.GetNextValue(typePPID, PPID);
                PPID[nCount] = '\0';

                eSEMISecsType typeBODY = recvMsg.data.GetNextDataType();

                //warning : only SEMI_B and SEMI_A are allowed
                //          this is not fully comply with SEMI E5

                if (typeBODY == SEMI_B ||
                    typeBODY == SEMI_A)
                {
                    RC2Equip* pRC2Equip =  mgr.getRC2();
        
                    if (pRC2Equip)
                    {
                        nCount = recvMsg.data.GetNextCount();

                        unsigned char* pBody = new unsigned char[nCount + 1];
                        //memset(pBody, 0, nCount + 1);

                        SECS_COUNT nRecipeC = recvMsg.data.GetNextValue(typeBODY, pBody);
						pBody[nRecipeC] = '\0';
                        
                        ACKC7 = pRC2Equip->hostPPSend(PPID, (unsigned char*)pBody, nRecipeC);

                        delete[] pBody;

                        bIsFormatCorrect = true;
                    }
                    else
                    {
                        ACKC7 = 5; //error, can not send the process program
                    }
                }
            }
        }
    }
    
    if (!bIsFormatCorrect)
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC7, 1);   
    }
}

void ProcessS7F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message

    bool bIsFormatCorrect = false;
    char PPID[MAX_PPID  + 1];

    eSEMISecsType typePPID = recvMsg.data.GetDataType();
    if (typePPID == SEMI_A || typePPID == SEMI_B)
    {
        if (recvMsg.data.GetCount() <= MAX_PPID)
        {
            SECS_COUNT nCount = recvMsg.data.GetFirstValue(typePPID, PPID);
            PPID[nCount] = '\0';
            
            bIsFormatCorrect = true;
        }
    }
 
    if (!bIsFormatCorrect)
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }
    
    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message

        RC2Equip* pRC2Equip =  mgr.getRC2();
        
        if (pRC2Equip)
        {
            unsigned char* PPBODY = NULL;
            int iPPSize = pRC2Equip->getPPSize(PPID);
            if (iPPSize >= 0)
            {
                PPBODY = new unsigned char[iPPSize];
                
                if (pRC2Equip->getPPData(PPID, PPBODY, iPPSize))
                {
                    sendMsg.data.SetFirstValue(SEMI_L, NULL, 2);
                    sendMsg.data.SetNextValue(SEMI_A, PPID, strlen(PPID));
                    sendMsg.data.SetNextValue(SEMI_B, PPBODY, iPPSize);
                } 
                else
                {
                    sendMsg.data.SetFirstValue(SEMI_L, NULL, 0);
                }
            
                delete[] PPBODY;
            }
            else
            {
                sendMsg.data.SetFirstValue(SEMI_L, NULL, 0);
            }
        }
        else
        {
            sendMsg.data.SetFirstValue(SEMI_L, NULL, 0);
        }
    }
}

void ProcessS7F17(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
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

    ListPPID lstPPID;

    RC2Equip* pRC2Equip =  mgr.getRC2();
    
    //received message
    SECS_COUNT nPPIDCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nPPIDCount)
    {
        //request specified VID's
        for (SECS_COUNT i = 0; i < nPPIDCount; ++i)
        {
            eSEMISecsType typePPID = recvMsg.data.GetNextDataType();
            if (typePPID == SEMI_A || typePPID == SEMI_B)
            {
                if (recvMsg.data.GetNextDataCount() <= MAX_PPID)
                {
                    char PPID[MAX_PPID+1] = {0};
                    SECS_COUNT nCount = recvMsg.data.GetNextValue(SEMI_A, PPID);
                    PPID[nCount] = '\0';

                    lstPPID.push_back(PPID);
                }
                else
                {
                    S9ErrTypes err = cgS9_IDN;
                    throw CGEMMsgErr(err);
                }
            }
            else
            {
                S9ErrTypes err = cgS9_IDN;
                throw CGEMMsgErr(err);
            }
        }
    }
    else
    {
        //request all PPID's
        if (pRC2Equip)
        {
            pRC2Equip->getPPList(lstPPID);
        }
        else
        {
            ACKC7 = 5; //error, Mode unsupported
        }
    }

    //perform the action of deleting

    if (ACKC7 == 0)
    {
        ListPPID::iterator iter;
        for (iter = lstPPID.begin(); iter != lstPPID.end(); ++iter)
        {
            if (!pRC2Equip->deletePP((*iter).c_str()))
            {
                ACKC7 = 4;
                break;
            }
        }
    }
    

    //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC7, 1);   
    }
}

void ProcessS7F19(EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //received message
    //; header only
	checkMsgIsHeaderOnly(recvMsg);

    ListPPID lstPPID;

    RC2Equip* pRC2Equip = mgr.getRC2();

    //message to be sent
    if(recvMsg.hdr.W)
    {
        pRC2Equip->getPPList(lstPPID);

        //Create message
        sendMsg.data.SetFirstValue(SEMI_L, NULL, lstPPID.size());   

        ListPPID::iterator iter;
        for (iter = lstPPID.begin(); iter != lstPPID.end(); ++iter)
        {
            sendMsg.data.SetNextValue(SEMI_A, (*iter).c_str(), (*iter).size());
        }
    }
}

void ProcessS10F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte

                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        SECS_B TID = 0;

        recvMsg.data.GetNextValue(SEMI_B, &TID);
        
        nCount = recvMsg.data.GetNextCount();
        char* pBuf =  new char[nCount + 1];
        nCount = recvMsg.data.GetNextValue(SEMI_A, pBuf);
        pBuf[nCount] = '\0';
        
        RC2Equip* pRC2Equip =  mgr.getRC2();

        if(pRC2Equip)
        {
            ACKC10 = pRC2Equip->terminalDisplaySingle(TID, pBuf);
        }
        else
        {
            ACKC10 = 2;
        }
            
        delete[] pBuf;
    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

     //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC10, 1);      
    }
}

void ProcessS10F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    SECS_B ACKC10 = 0;  //Acknowledge Code, 1 byte

                        //0 = Accepted for display
                        //1 = Message will not be displayed
                        //2 = Terminal not available
                        //3-63 Reserved

    std::list<std::string> lstTextLines;

    //received message
    SECS_COUNT nCount = recvMsg.data.GetFirstValue(SEMI_L, NULL);
    if (nCount == 2)
    {
        SECS_B TID = 0;

        recvMsg.data.GetNextValue(SEMI_B, &TID);
        
        SECS_COUNT nLinesCount = recvMsg.data.GetNextValue(SEMI_L, NULL);

        for (SECS_COUNT i = 0; i < nLinesCount; ++i)
        {
   
            nCount = recvMsg.data.GetNextCount();
            char* pBuf =  new char[nCount + 1];
            nCount = recvMsg.data.GetNextValue(SEMI_A, pBuf);
            pBuf[nCount] = '\0';
        
            lstTextLines.push_back(pBuf);

            delete[] pBuf;
        }

        RC2Equip* pRC2Equip =  mgr.getRC2();

        if(pRC2Equip)
        {
            ACKC10 = pRC2Equip->terminalDisplayMulti(TID, lstTextLines);
        }
        else
        {
            ACKC10 = 2;
        }

    }
    else
    {
        S9ErrTypes err = cgS9_IDN;
        throw CGEMMsgErr(err);
    }

     //message to be sent
    if(recvMsg.hdr.W)
    {
        //Create message
        sendMsg.data.SetFirstValue(SEMI_B, &ACKC10, 1);      
    }
}

void ProcessS13F1 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{
    //this message is used by the following scenarios:
    // 1. Host-Initiated Download

    SECS_B ACKC13 = 0;  //The possible ACKC13 codes for this message are:
                        // 0 = O.K.
                        // 1 = ERROR:Try later.
                        // 2 = ERROR:Unknown Data Set Name.

}

void ProcessS13F3 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{

}

void ProcessS13F5 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{

}

void ProcessS13F7 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{

}

void ProcessS13F9 (EquipDrvMgr& mgr, ASMsg& recvMsg, ASMsg& sendMsg) 
throw (CGEMMsgErr, SECSError::SECS_error)
{

}