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
//`
//  Description:    UT utilities functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/5/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.

//	Date:           31/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Added processing functions.
//
//-----------------------------------------------------------------------------
#include "utils.h"
#include <sys/timeb.h>
#include <time.h>
#include "amcl_threads.h"
#include "cgem.h"

using namespace cgem;


bool enableAllEvents(HDrv* pDrv)
{
	bool bRet = false;
	
	//Create SECS message	
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L, NULL, 2);	
	SECS_BOOL bCEED = true;
	diSend.SetNextValue(SEMI_BOOL, &bCEED, 1);
	diSend.SetNextValue(SEMI_L, NULL, 0);
	SMsg msgSend(2, 37, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());

	//Send SECS message to enable all collection events
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret == SMSG_OK)
	{	
		SMsg msgRecv;
		ret = pDrv->pollSecondary(uiTicket,msgRecv);
		if (ret != SMSG_OK) 
		{
			throw CGEMErr("All Collection Events can not be enabled");			
		}
		ret = pDrv->dropPrimarySent(uiTicket);
		if (ret != SMSG_OK) 
		{
			throw CGEMErr("All Collection Events can not be enabled");
		}
		else 
		{
			// send SECS message to enable all alarms.
			CDataItem diSend;
			diSend.SetFirstValue(SEMI_L, NULL, 2);
			SECS_B ALED = 0x80;
			diSend.SetNextValue(SEMI_B, &ALED, 1);
			SECS_U4 ALID = 0;
			diSend.SetNextValue(SEMI_U4, &ALID, 1);

			SMsg msgSend(5, 3, 1, 0, diSend.GetBuffer(), 
				diSend.GetActualLength());
			eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
			if (ret != SMSG_OK)
			{
				throw CGEMErr("All alarm reports can not be enabled");	
				return bRet;
			}
			
			SMsg msgRecv;
			ret = pDrv->pollSecondary(uiTicket,msgRecv);
			if (ret != SMSG_OK) 
			{
				throw CGEMErr("All alarm reports can not be enabled");
			}

			ret = pDrv->dropPrimarySent(uiTicket);
			if (ret == SMSG_OK) 
			{
				bRet = true;
			}
			else
			{
				throw CGEMErr("All alarm reports can not be enabled");	
			}
		}
	}
	else
	{
		throw CGEMErr("All Collection Events can not be enabled");
	}
	return bRet;
}

void stringToTime(const char* pszRcvTime,
				  SECS_U1 uiTimeFormat,
				  struct tm& tmTime)
{


	std::string szTime = pszRcvTime;
	if (uiTimeFormat)
	{	
		// 16 byte
		tmTime.tm_sec = atoi(szTime.substr(10,2).c_str());
		tmTime.tm_min= atoi(szTime.substr(8,2).c_str()) ;
		tmTime.tm_hour = atoi(szTime.substr(6,2).c_str());
		tmTime.tm_mday = atoi(szTime.substr(4,2).c_str());
		tmTime.tm_mon= atoi(szTime.substr(2,2).c_str());
		tmTime.tm_year = (atoi(szTime.substr(0,2).c_str()));		
	}
	else
	{ 
		// 12 byte 
		tmTime.tm_sec = atoi(szTime.substr(10,2).c_str());
		tmTime.tm_min= atoi(szTime.substr(8, 2).c_str()) ;
		tmTime.tm_hour = atoi(szTime.substr(6, 2).c_str());
		tmTime.tm_mday = atoi(szTime.substr(4, 2).c_str());
		tmTime.tm_mon= atoi(szTime.substr(2, 2).c_str());
		tmTime.tm_year = (atoi(szTime.substr(0,2).c_str()) + 100);
	}
}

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
                throw CGEMErr("Wrong SOFTREV received");
            }
        }
        else
        {
            throw CGEMErr("Wrong MDLN received");
        }       
    }
    else
    {
        throw CGEMErr("Wrong S1F12 message received");
    }
}

void processS1F14(CDataItem* pMsgRecv,
				  SECS_B& COMMACK)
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
                    throw CGEMErr("Wrong SOFTREV received");
                }
            }
            else
            {
                throw CGEMErr("Wrong MDLN received");
            }       
        }
        else
        {
            throw CGEMErr("Wrong S1F14 message received");
        }
    }
    else
    {
        throw CGEMErr("Wrong S1F14 message received");
    }
}

void processS1F13(const SMsg& msgRecv, CDataItem& diSendData,eIEstabScriptType scriptType)
{
   CDataItem diRecvData(msgRecv.m_pBuf, msgRecv.m_BufSize); 
   
   SECS_COUNT nCount = diRecvData.GetFirstValue(SEMI_L, NULL);
   if (diRecvData.GetNextCount() <= MAX_MDLN)
   {
	   char szMDLN [MAX_MDLN + 1];
	   nCount = diRecvData.GetNextValue(SEMI_A, szMDLN);
       szMDLN[nCount] = '\0';
	   
	   if (diRecvData.GetNextCount()<= MAX_SOFTREV)
       {
           char szSOFTREV [MAX_SOFTREV + 1]; 
		   nCount = diRecvData.GetNextValue(SEMI_A, szSOFTREV);
           szSOFTREV[nCount] = '\0';
		
			unsigned char uCommAck;
			switch(scriptType )
			{
				case SCRIPT_EATEC:
					uCommAck = 0;
					diSendData.SetFirstValue(SEMI_L, NULL, 2);
					diSendData.SetNextValue(SEMI_B, &uCommAck, 1);
					diSendData.SetNextValue(SEMI_L, NULL, 0);
				break;
				case SCRIPT_EATECD:
					uCommAck = 1;
					diSendData.SetFirstValue(SEMI_L, NULL, 2);
					diSendData.SetNextValue(SEMI_B, &uCommAck, 1);
					diSendData.SetNextValue(SEMI_L, NULL, 0);
				break;
				case SCRIPT_EATECF:
				
				break;
				case SCRIPT_SATEC:
					uCommAck = 0;
					diSendData.SetFirstValue(SEMI_L, NULL, 2);
					diSendData.SetNextValue(SEMI_B, &uCommAck, 1);
					diSendData.SetNextValue(SEMI_L, NULL, 0);
				break;
			}
	    }
        else
        {
            throw CGEMErr("Wrong SOFTREV received");
        }
    }
    else
    {
        throw CGEMErr("Wrong MDLN received");
    }
}

void processS1F4(CDataItem* pMsgRecv, SECS_U2& uiVal)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	
	if (nCount == 1)
	{
		SECS_COUNT count = pMsgRecv->GetNextValue(SEMI_U2,&uiVal); 
		if (!count)
			throw ("Wrong variable ID is specified");			
	}
	else if (!nCount)
	{	
		throw CGEMErr ("Wrong variable IDs are specified");	
	}
	else 
	{
		throw CGEMErr ("Wrong variables are received");
	}
    	
	return;
}

void processS1F4(CDataItem* pMsgRecv, SECS_U4& uiMaxSpoolTransmit)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);

	if (nCount == 1)
	{
		SECS_COUNT count = pMsgRecv->GetNextValue(SEMI_U4, &uiMaxSpoolTransmit); 
		if (!count)
			throw ("Wrong variable ID is specified");
	}
	else if (!nCount)
	{
		throw CGEMErr ("Wrong variable IDs are specified");
	}
	else 
	{
		throw CGEMErr ("Wrong variables are received");
	}

	return;
}

void processS2F16(CDataItem* pMsgRecv,SECS_B& EAC)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &EAC);    
	if (!nCount)
		throw CGEMErr("Wrong S2F16 message received");

}
void processS1F4(CDataItem* pMsgRecv,
				 std::list<VarParam>& lstParams,
				 std::list<VarParam>& lstMissedParams,
				 SECS_COUNT& nRcvCount)
{


	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	nRcvCount = nCount;
	if(lstParams.size())
	{
		if(nCount != lstParams.size())
		{
			throw CGEMErr ("Received message with incorrect number of"
						" arguments in the list");
		}
		std::list<VarParam>::iterator iter;	
		eSEMISecsType type;
		for(iter=lstParams.begin(); iter!= lstParams.end(); iter++)
		{
			type = pMsgRecv->GetNextDataType();
			if(type == SEMI_L)
			{
				lstMissedParams.push_back((*iter));	
			}
			pMsgRecv->skipDataItem();			
		}
	}
	return;
}




void processS1F16(CDataItem* pMsgRecv,
				  SECS_B& OFFLACK)
{
    
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &OFFLACK);    
    if (!nCount)
    throw CGEMErr("Wrong S1F16 message received");    
}

void processS1F18(CDataItem* pMsgRecv, 
				  SECS_B& ONLACK)
{
    SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ONLACK);    
    if (!nCount)
	{
		throw CGEMErr("Wrong S1F16 message received");    
	}
}

void processS6F11(CDataItem* pRecv,
				  CDataItem& diSendData,
				  SECS_U4& ulEventID)
{

    pRecv->GetFirstValue(SEMI_L, NULL);            
    SECS_U4 DataID;
    pRecv->GetNextValue(SEMI_U4, &DataID);
	pRecv->GetNextValue(SEMI_U4, &ulEventID);
	SECS_B ACKC6 = 0 ; 
	diSendData.SetFirstValue(SEMI_B,&ACKC6,1);
}

void processS2F44(CDataItem* pMsgRecv, SECS_B& RSPACK,
				  SECS_U1& STRID, SECS_B& STRACK)
{
	eSEMISecsType  type = pMsgRecv->GetDataType();    
    if(type != SEMI_L)
    {
		throw CGEMErr("Wrong S2F43 message received");	
	}   
    else
    {
        SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
		if (!nCount)
			  throw CGEMErr("Wrong S2F44 message received");
		
		pMsgRecv->GetNextValue(SEMI_B, &RSPACK);
		nCount = pMsgRecv->GetNextValue(SEMI_L,NULL);
		if (nCount > 0)
		{		
			pMsgRecv->GetNextValue(SEMI_L,NULL);
			pMsgRecv->GetNextValue(SEMI_U1, &STRID);
			pMsgRecv->GetNextValue(SEMI_B, &STRACK);						
		}
	}
}


void processS6F24(CDataItem* pMsgRecv,SECS_B& RSPACK)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &RSPACK);    
    if (!nCount)
        throw CGEMErr("Wrong S1F16 message received");
	
	return;
}

void processS2F14(CDataItem* pMsgRecv,std::list<CDataItem>& lECV)
{
	eSEMISecsType  type = pMsgRecv->GetDataType();
	if (type != SEMI_L)
	{
		throw CGEMErr ("Variable with incorrect type is received");
	}
	else
	{
		CDataItem di;
		SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
		for(int i = 0 ; i < nCount ; i++)
		{			
			pMsgRecv->GetNextDataItem(di);
			lECV.push_back(di);			
		}
	}
}


void processS2F14(CDataItem* pMsgRecv,std::list<SECS_U4>& lECV)
{
	eSEMISecsType  type = pMsgRecv->GetDataType();
	if (type != SEMI_L)
	{
		throw CGEMErr ("Variable with incorrect type is received");
	}
	else
	{
		SECS_U4 uiECV;
		SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
		for(int i = 0 ; i < nCount ; i++)
		{
			type = pMsgRecv->GetNextDataType();
			pMsgRecv->GetNextValue(SEMI_U4, &uiECV);
			lECV.push_back(uiECV);			
		}
	}
}

void processS2F34(CDataItem* pMsgRecv, SECS_B& DRACK)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &DRACK);    
    if (!nCount)
	{
       throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS2F36(CDataItem* pMsgRecv, SECS_B& LRACK)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &LRACK);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");	
	}
}

void processS2F38(CDataItem* pMsgRecv, SECS_B& ERACK)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ERACK);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS9F7(CDataItem* pMsgRecv, SECS_B& MHEAD)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &MHEAD);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS9F1(CDataItem* pMsgRecv, SECS_B& MHEAD)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &MHEAD);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS9F5(CDataItem* pMsgRecv, SECS_B& MHEAD)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &MHEAD);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS9F3(CDataItem* pMsgRecv, SECS_B& MHEAD)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &MHEAD);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");
	}
}

void processS10F4(CDataItem* pMsgRecv, SECS_B& ACKC10)
{
	
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ACKC10);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F34 message received");	
	}
}



void processS2F30(CDataItem* pMsgRecv,std::list<VarParam>& lstParams,
				  std::list<VarParam>& lstRcvParams,
				  SECS_COUNT& nRcvCount)
{

	eSEMISecsType  type = pMsgRecv->GetDataType();
	if ( type != SEMI_L)
	{
		throw CGEMErr ("Variable with incorrect type is received");
	}
	else
	{		
		VarParam ecParam;
		std::list<VarParam>::iterator iter;	

		SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
		nRcvCount = nCount;
		if(lstParams.size())
		{		
			type = pMsgRecv->GetNextDataType();
			nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
			if(nCount != 6)
			{
				throw CGEMErr ("Received message with incorrect number of\
							arguments in the list");
			}
		
			pMsgRecv->GetNextValue(SEMI_U4, &ecParam.m_varID);
		
			nCount = pMsgRecv->GetNextValue(SEMI_A, &ecParam.m_szName);
			ecParam.m_szName[nCount] = '\0';			
			
			if (pMsgRecv->GetNextDataType() == SEMI_L)
			{
				throw CGEMErr ("Variable with incorrect type is received");

			}
			pMsgRecv->skipDataItem(1);
			if (pMsgRecv->GetNextDataType() == SEMI_L)
			{
				throw CGEMErr ("Variable with incorrect type is received");

			}
			pMsgRecv->skipDataItem(1);
			if (pMsgRecv->GetNextDataType() == SEMI_L)
			{
				throw CGEMErr ("Variable with incorrect type is received");
			}		
			pMsgRecv->skipDataItem(1);
			
			if (pMsgRecv->GetNextDataType()!= SEMI_A)
			{
				throw CGEMErr ("Variable with incorrect type is received");

			}
			pMsgRecv->skipDataItem(1);
			lstRcvParams.push_back(ecParam);
		}
	}
}


void processS1F12(CDataItem* pMsgRecv,
				  std::list<VarParam>& lstRcvParams,
				  SECS_COUNT& nRcvCount)
{
	nRcvCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);

    SECS_COUNT nCount = 0;
    VarParam svParam;
	for(int i = 0 ; i < nRcvCount; i++)
	{	
		nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nCount != 3)
		{
			throw CGEMErr ("Received message with incorrect number of"
							" arguments in the list");
		}
	
		pMsgRecv->GetNextValue(SEMI_U4, &svParam.m_varID);

        nCount = pMsgRecv->GetNextCount();
        char* pszName = new char[nCount + 1];        
		nCount = pMsgRecv->GetNextValue(SEMI_A, pszName);
        pszName[nCount] = '\0';
        delete[] pszName;
       
		nCount = pMsgRecv->GetNextCount();
        char* pszUnits = new char[nCount + 1];
        nCount = pMsgRecv->GetNextValue(SEMI_A, pszUnits);
        pszUnits[nCount] = '\0';
        delete[] pszUnits;	

		lstRcvParams.push_back(svParam);
	}	
}

void processS6F16(CDataItem* pMsgRecv, mapU4ToIDLst& rcvCEIDRepID)
{


	pMsgRecv->GetFirstValue(SEMI_L, NULL);

	SECS_U4 DataID = 0;
	CEID ceID = 0;	
	pMsgRecv->GetNextValue(SEMI_U4, &DataID);
	pMsgRecv->GetNextValue(SEMI_U4, &ceID);
	
	ListID lstRepID;
	RPTID repID = 0;
	
	SECS_COUNT nRepCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
	SECS_COUNT nCount;
	for (int i = 0; i < nRepCount; i++)
	{ 
		nCount = pMsgRecv->GetNextValue(SEMI_L,NULL);
		if(nCount != 2)
		{
			throw CGEMErr ("Received message with incorrect number of\
						   arguments in the list");
		}
		pMsgRecv->GetNextValue(SEMI_U4, &repID);
		lstRepID.push_back(repID);
		pMsgRecv->GetNextValue(SEMI_L, NULL);
		pMsgRecv->skipDataItem();
	}
	
	rcvCEIDRepID.insert(mapU4ToIDLst::value_type(ceID,lstRepID));
}


void processS6F20(CDataItem* pMsgRecv, int& iVarCount)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	
	char szDateTime[MAX_TIMESTAMP_STR + 1];
	SECS_COUNT nSubElemCount = pMsgRecv->GetNextValue(SEMI_A, szDateTime);

	SECS_U1 uiPPChangeStatus = 0;
	pMsgRecv->GetNextValue(SEMI_U1, &uiPPChangeStatus);
	
	szDateTime[nSubElemCount] = '\0';
	char szPPChangeName[MAX_PPID + 1];
	nSubElemCount= pMsgRecv->GetNextValue(SEMI_A, szPPChangeName);
	szPPChangeName[nSubElemCount] = '\0';

	iVarCount = nCount;	
}

void processS2F24(CDataItem* pMsgRecv, SECS_B& TIAACK)
{

	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &TIAACK);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F24 message received");
	}

}

void processS6F1(CDataItem* pMsgRecv, SECS_U4& ulTRID, SECS_U4& ulSMPLN,
				 char* pszRecvTime, SECS_COUNT& S6F1Count)
{


	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	pMsgRecv->GetNextValue(SEMI_U4,&ulTRID);
	pMsgRecv->GetNextValue(SEMI_U4,&ulSMPLN);
	
	SECS_COUNT nCount  = pMsgRecv->GetNextValue(SEMI_A, pszRecvTime);
	pszRecvTime[nCount] = '\0';
	S6F1Count = pMsgRecv->GetNextValue(SEMI_L, NULL); 
}

void processS7F2(CDataItem* pMsgRecv, SECS_B& PPGNT)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &PPGNT);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F16 message received");
	}
}

void processS7F4(CDataItem* pMsgRecv, SECS_B& ACKC7)
{
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ACKC7);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F16 message received");	
	}
}

void processS7F20(CDataItem* pMsgRecv, std::vector<const char*>& vPPID)
{
	SECS_COUNT nPPCount = pMsgRecv->GetFirstValue(SEMI_L, NULL); 
	
	char szPPID[MAX_PPID + 1];
	SECS_COUNT nCount = 0;
	
	for(int i = 0; i < nPPCount; i++)
	{
		nCount  = pMsgRecv->GetNextValue(SEMI_A, szPPID);
		szPPID[nCount] = '\0';
		vPPID.push_back(szPPID);
	}
}

void processS7F6(CDataItem* pMsgRecv, char szFileName[PATH_MAX + 1],
				char szPPID[MAX_PPID + 1], SECS_B* pPPBody,
				unsigned int& uiPPBodySize)
{
	pMsgRecv->GetFirstValue(SEMI_L, NULL);
	
	SECS_COUNT nCount  = pMsgRecv->GetNextValue(SEMI_A, szPPID);
	szPPID[nCount] = '\0';
	
	uiPPBodySize  = pMsgRecv->GetNextCount();
	if(uiPPBodySize == 0)
	{
			throw CGEMErr("Upload request denied by equipment");
	}
	try
	{
		pPPBody = new SECS_B[uiPPBodySize];
		pMsgRecv->GetNextValue(SEMI_B, pPPBody);
		File file(szFileName, "wb");
		file.write(pPPBody, sizeof(SECS_B),uiPPBodySize);
		delete pPPBody;
		pPPBody = NULL;
	}
	catch(CGEMErr&)
	{
		delete pPPBody;
		pPPBody = NULL;
		throw;
	}
}

void processS7F18(CDataItem* pMsgRecv,SECS_B& ACKC7)
{
	
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_B, &ACKC7);    
	if (!nCount)
	{
		throw CGEMErr("Wrong S2F18 message received");
	}

}

void processS2F46(CDataItem* pMsgRecv, SECS_B& VLAACK)
{
	
	SECS_COUNT nCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	if(nCount != 2)
	{
		throw("Incorrect S2F46 message received");
	}
	
	pMsgRecv->GetNextValue(SEMI_B, &VLAACK);
	nCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
	
	SECS_COUNT nSublistCount = 0;
	SECS_U4 varID = 0;
	SECS_B LVACK = -1;
	SECS_B LIMITID = -1;
	SECS_B LIMITACK = -1;
	
	for(int i = 0 ; i < nCount; i++)
	{
		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nSublistCount != 3)
		{
			throw("Incorrect S2F46 message received");
		}

		
		pMsgRecv->GetNextValue(SEMI_U4, &varID);
		pMsgRecv->GetNextValue(SEMI_B , &LVACK);
		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if((nSublistCount != 0)&&(nSublistCount != 2))
		{
			throw("Incorrect S2F46 message received");
		}
		
		pMsgRecv->GetNextValue(SEMI_B,&LIMITID);
		pMsgRecv->GetNextValue(SEMI_B,&LIMITACK);
	}

}
void processS2F48(CDataItem* pMsgRecv, Limits varLimit)
{

	SECS_COUNT nReceivedCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	
	SECS_COUNT nSublistCount = 0;
	SECS_U4 ulRcvVID = 0;
	SECS_B UNITS = -1;
	SECS_U1 rcvLimitsMin = 0;
	SECS_U1 rcvLimitsMax = 0; 
	SECS_U1 rcvLimitsLowerDB1 = 0;
	SECS_U1 rcvLimitsUpperDB1 = 0;
	SECS_B rcvLimitsID = -1;
	
	char szErr[1024] = {0};
	
	for (int i = 0 ; i < nReceivedCount; i++)
	{
		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nSublistCount != 2)
		{
			throw("Incorrect S2F46 message received");
		}
		pMsgRecv->GetNextValue(SEMI_U4, &ulRcvVID);
		if(ulRcvVID != varLimit.m_VID)
		{
			sprintf(szErr, "%s%d", "Received unexpected VID", varLimit.m_VID);
			throw(szErr);
		}
		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nSublistCount == 0)
		{
			if((varLimit.m_LimitsMax != -1) && (varLimit.m_LimitsMin != -1) &&
				(varLimit.m_LimitsID1 != -1) && (varLimit.m_LowerDB1 != -1)&&
				(varLimit.m_UpperDB1 != -1))
			{
				sprintf(szErr, "%s%d", "Did not receive VID for ", varLimit.m_VID);
				throw(szErr);
			}
		}
		pMsgRecv->GetNextValue(SEMI_A, &UNITS);
		pMsgRecv->GetNextValue(SEMI_U1, &rcvLimitsMin);
		if(rcvLimitsMin != varLimit.m_LimitsMin)
		{
			sprintf(szErr, "%s%d", "LIMITMIN did not match for VID", varLimit.m_VID);
			throw(szErr);
		}
		pMsgRecv->GetNextValue(SEMI_U1, &rcvLimitsMax);
		if(rcvLimitsMax != varLimit.m_LimitsMax)
		{
			sprintf(szErr, "%s%d", "LIMITMAX did not match for VID ", varLimit.m_VID);
			throw(szErr);
		}

		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nSublistCount == 0)
		{
			
			if((varLimit.m_LimitsID1 != -1) && (varLimit.m_LowerDB1 != -1)&&
				(varLimit.m_UpperDB1 != -1))
			{
				sprintf(szErr,"%s%d", "Unexpected limits received for VID", varLimit.m_VID);
				throw(szErr);
			}
		}
		
		for(int j = 0 ; j < nSublistCount; j++)
		{
			pMsgRecv->GetNextValue(SEMI_L, NULL);
			pMsgRecv->GetNextValue(SEMI_B,&rcvLimitsID);
			if(rcvLimitsID != varLimit.m_LimitsID1)
			{
				sprintf(szErr, "%s%d", "LIMITID did not match for VID ", varLimit.m_VID);
				throw(szErr);
			}
			pMsgRecv->GetNextValue(SEMI_U1,&rcvLimitsUpperDB1);
			if(rcvLimitsUpperDB1 != varLimit.m_UpperDB1)
			{
				sprintf(szErr, "%s%d", "UPPERDB did not match for VID ", varLimit.m_VID);
				throw(szErr);
			}
			pMsgRecv->GetNextValue(SEMI_U1,&rcvLimitsLowerDB1);
			if(rcvLimitsLowerDB1 != varLimit.m_LowerDB1)
			{
				sprintf(szErr, "%s%d", "LOWERDB did not match for VID  ", varLimit.m_VID);
				throw(szErr);
			}
		}
	}

}


void processS5F6(CDataItem* pMsgRecv, std::vector<SECS_U4>& vRcvALID, 
				 SECS_COUNT& nRcvCount)
{
	SECS_B ALED = -1;
	SECS_U4 ALID = 0;
	SECS_COUNT nSublistCount = -1;
	SECS_COUNT nAlTextCount = -1;
	char szAlText[MAX_ALTX + 1] = {0};	
	
	nRcvCount = pMsgRecv->GetFirstValue(SEMI_L, NULL);
	
	for(int i = 0; i < nRcvCount; i++)
	{
		nSublistCount = pMsgRecv->GetNextValue(SEMI_L, NULL);
		if(nSublistCount != 3)
		{
			throw CGEMErr("Wrong S5F6 message received");
		}
		pMsgRecv->GetNextValue(SEMI_B ,&ALED);
		pMsgRecv->GetNextValue(SEMI_U4 ,&ALID);
		
		nAlTextCount = pMsgRecv->GetNextValue(SEMI_A, szAlText);
		szAlText[nAlTextCount] = '\0';
		
		vRcvALID.push_back(ALID);
	}
}

void processS2F18(CDataItem* pMsgRecv,
				  char szDateTime[MAX_TIMESTAMP_STR + 1])
{
	szDateTime[pMsgRecv->GetNextValue(SEMI_A, szDateTime)] = '\0';
	return;
}