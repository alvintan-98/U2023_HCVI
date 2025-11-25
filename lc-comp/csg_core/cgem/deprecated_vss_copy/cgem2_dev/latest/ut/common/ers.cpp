//-----------------------------------------------------------------------------
//
//  Workfile:       ers.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    ERS -Event Reporting Setup.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------




#include "ers.h"
#include "strMisc.h"


const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "ERS";
const char SCRIPT_DESC_FULL[] = "Event Reporting Setup";

using namespace cgem;


bool ers(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, const char* pszEnableDisable,SECS_U4 uiDataID,
		 mapU4ToIDLst mapReport, mapU4ToIDLst mapCEReport)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
        eSMsgErr ret;
		if (!s2F33(pDrv,pTestCfg,pLog,pszEnableDisable,uiDataID,mapReport,ret))
        {
            pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
                SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
        }
		else if (!s2F35(pDrv,pTestCfg,pLog,pszEnableDisable,uiDataID,mapCEReport,
			ret))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}
		else if (!s2F37(pDrv,pTestCfg,pLog,pszEnableDisable,uiDataID,mapCEReport,
			ret))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
				SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		}	
		else
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed",
				SCRIPT_DESC_BRIEF);
			bRet = true;
		}		
    }
    catch (CGEMErr& FErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, FErr.what());
    }
    catch (SECSError::SECS_error& SErr) 
    {
        pLog->add(PrgError, SCRIPT_DESC_BRIEF, "Scenario script %s error: %s", 
            SCRIPT_DESC_BRIEF, SErr.ExDescription());
    }
    catch (...) 
    {
        pLog->add(OtherError, SCRIPT_DESC_BRIEF, "Scenario script %s unknown error",
            SCRIPT_DESC_BRIEF);
    }
    return bRet;   
}


int createS2F33(const char* pszEnableDisable, SECS_U4 uiDataID,
				 mapU4ToIDLst mapReport, CDataItem& diSend)
{
	
	const std::string sStringIn(pszEnableDisable) ;
	std::string sStringOut;
	toLowerStr(sStringIn, sStringOut);

	int CEEDCode;
	if(sStringOut == "disable")
	{
		CEEDCode = 0;
	}
	else
	{
		CEEDCode = 255;
	}

	diSend.SetFirstValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_U4,&uiDataID,1);
	if(!mapReport.size() && !CEEDCode)
	{
		diSend.SetNextValue(SEMI_L,NULL,0);

	}
	else if(mapReport.size())
	{
		int iSize = mapReport.size();
		diSend.SetNextValue(SEMI_L,NULL,iSize);
		mapU4ToIDLst::iterator iter;
		RPTID reportID;
		ListID lstVID;
		ListID::iterator iterList;
		int iListSize;
		VID varID;
		for(iter = mapReport.begin(); iter != mapReport.end(); iter++)
		{
			diSend.SetNextValue(SEMI_L,NULL,2);
			reportID = (*iter).first;
			diSend.SetNextValue(SEMI_U4,&reportID,1);
			lstVID = (*iter).second;
			iListSize = lstVID.size();
			diSend.SetNextValue(SEMI_L,NULL,iListSize);
			for(iterList = lstVID.begin(); iterList!= lstVID.end(); iterList++)
			{
				varID = (*iterList)	;
				diSend.SetNextValue(SEMI_U4,&varID,1);
			}
		}
	}
	else 
	{
		return 1;
	}

	return 0;
}

bool s2F33(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		   Logger* pLog,
		   const char* pszEnableDisable,SECS_U4 uiDataID,
		   mapU4ToIDLst mapReport,eSMsgErr& ret)
{
		
	//Create SECS Message
	CDataItem diSend;
	if(createS2F33(pszEnableDisable, uiDataID, mapReport, diSend) == 1)
	{
		return true;
	}

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F33");
	SMsg msgSend(2,33, 1, 0, diSend.GetBuffer(), 
				diSend.GetActualLength());
	
	unsigned int uiTicket = 0;
	SMsg msgRecv;
	ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		return false;
	}
		
	//Wait for reply
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		return false;
	}				
	
	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	SECS_B DRACK = -1;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F34");
	processS2F34(&diRecv, DRACK);
			
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		return false;
	}

	switch(DRACK)
	{
		case 0:
			return true;
		case 1:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F33: %s",
				"Denied: Insufficient space");
			break;
		case 2:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F33: %s",
				"Denied: Invalid format");
					break;
		case 3:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F33: %s",
				"Denied: At least one RPTID link already defined");
					break;
		case 4:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F33: %s",
				"Denied: At least one VID does not exist");
					break;
		default:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F33: %s",
				"Other error");
					break;
	}
		
	
	return false;
}

int createS2F35(const char* pszEnableDisable, SECS_U4 uiDataID,
				mapU4ToIDLst mapCEReport, CDataItem& diSend)
{
	const std::string sStringIn(pszEnableDisable) ;
	std::string sStringOut;
	toLowerStr(sStringIn,sStringOut);

	if(!mapCEReport.size())
	{
		return 1;
	}	
	diSend.SetFirstValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_U4,&uiDataID,1);

	int iSize = 0;
	mapU4ToIDLst::iterator iter;
	for(iter = mapCEReport.begin(); iter != mapCEReport.end(); iter++)
	{
		ListID& lstRepID = (*iter).second;
		if(lstRepID.size())
		{
			iSize++;
		}
	}
	if(!iSize)
	{
		return 1;
	}
	
	diSend.SetNextValue(SEMI_L,NULL,iSize);		

	CEID ceID;
	ListID::iterator iterList;
	for(iter = mapCEReport.begin(); iter != mapCEReport.end(); iter++)
	{
		ceID = (*iter).first;
		ListID& lstRepID = (*iter).second;
		if(lstRepID.size())
		{		
			diSend.SetNextValue(SEMI_L,NULL,2);
			diSend.SetNextValue(SEMI_U4,&ceID,1);		
			diSend.SetNextValue(SEMI_L,NULL,lstRepID.size());
			for(iterList = lstRepID.begin(); iterList!= lstRepID.end(); iterList++)
			{
				SECS_U4& repID = (*iterList);
				diSend.SetNextValue(SEMI_U4,&repID,1);
			}
		}
	}

	
	return 0;
}

bool s2F35(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		   Logger* pLog,
		   const char* pszEnableDisable,SECS_U4 uiDataID,
		   mapU4ToIDLst mapCEReport,eSMsgErr& ret)
{
	
	//Create SECS message
	CDataItem diSend;
	if(createS2F35(pszEnableDisable, uiDataID, mapCEReport, diSend) == 1)
	{
		return true;
	}

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F35");
	SMsg msgSend(2, 35, 1, 0, diSend.GetBuffer(), 
				diSend.GetActualLength());
	
	unsigned int uiTicket = 0;
	SMsg msgRecv;
	ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		return false;
	}
	
	//Wait for reply
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		return false;
	}
	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	SECS_B LRACK = -1;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F36");
	processS2F36(&diRecv, LRACK);
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		return false;
	}
			
	switch(LRACK)
	{
		case 0:
			return true;
		case 1:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
			"Denied: Insufficient space");
				break;
		case 2:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
			"Denied: Invalid format");
			break;
		case 3:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
			"Denied: At least one CEID link already defined");
			break;
		case 4:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
			"Denied: At least one CEID does not exist");
			break;
		case 5:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
			"Denied: At least one RPTID does not exist");
			break;
		default:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s", "Other error");
			break;
	}
		
	return false;
}
void createS2F37(const char* pszEnableDisable, SECS_U4 uiDataID,
				mapU4ToIDLst mapCEReport, CDataItem& diSend)
{
	
	SECS_BOOL CEEDCode;

	const std::string sStringIn(pszEnableDisable) ;
	std::string sStringOut;
	toLowerStr(sStringIn,sStringOut);
	if(sStringOut == "enable")
	{
		CEEDCode = true;
	}
	else
	{
		CEEDCode = false;
	}

	
	diSend.SetFirstValue(SEMI_L, NULL, 2);
	diSend.SetNextValue(SEMI_BOOL, &CEEDCode, 1);
	if(!mapCEReport.size())
	{
		diSend.SetNextValue(SEMI_L,NULL,0);

	}
	else if(mapCEReport.size())
	{
		int iSize = mapCEReport.size();
		diSend.SetNextValue(SEMI_L,NULL,iSize);
		
		mapU4ToIDLst::iterator iter;
		CEID ceID;
		ListID lstRepID;
		ListID::iterator iterList;
		for(iter = mapCEReport.begin(); iter != mapCEReport.end(); iter++)
		{
			ceID = (*iter).first;
			diSend.SetNextValue(SEMI_U4,&ceID,1);
		}
	}
}

bool s2F37(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		   Logger* pLog,
		   const char* pszEnableDisable,SECS_U4 uiDataID,
		   mapU4ToIDLst mapCEReport, eSMsgErr& ret)
{
	//Create SECS message
	CDataItem diSend;
	createS2F37(pszEnableDisable, uiDataID, mapCEReport, diSend);

	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F37");
	SMsg msgSend(2,37, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());

	unsigned int uiTicket = 0;
	SMsg msgRecv;
	ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		return false;
	}
	
	//Wait for reply
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		return false;
	}
	
	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	SECS_B ERACK = -1;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F38");
	processS2F38(&diRecv, ERACK);			
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		return false;
	}

	switch(ERACK)
	{
		case 0:
			return true;
		case 1:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
				"Denied: At least one CEID link already defined");
			break;
		default:
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "S2F35: %s",
				"Other error");
			break;
	}	
	
	return false;
}

bool disableAllCE(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;
	bool bErs = ers(pDrv, pTestCfg, pLog, "disable", 1, mapReport, mapCERep);
	if (!bErs)
	{
		return false;
	}

	return true;

}

bool enableAllCE(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	mapU4ToIDLst mapReport;
	mapU4ToIDLst mapCERep;

	bool bErs = ers(pDrv, pTestCfg, pLog, "enable", 1, mapReport, mapCERep);
	if (!bErs)
	{
		return false;
	}

	return true;
}

