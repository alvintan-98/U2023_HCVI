//-----------------------------------------------------------------------------
//
//  Workfile:       sec.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SEC-Set Equipment Constants.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "sec.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "SEC";
const char SCRIPT_DESC_FULL[] = "Set Equipment Constants";

using namespace cgem;

void createS2F15(const std::list<std::pair<SECS_U4, CDataItem> >& lstVals,
				 CDataItem& diMsgContent)
				 throw(SECSError::SECS_error)
{
	diMsgContent.SetFirstValue(SEMI_L, NULL, lstVals.size());

	std::list<std::pair<SECS_U4, CDataItem> >::const_iterator iter;
	for(iter = lstVals.begin(); iter != lstVals.end(); ++iter)
	{
		diMsgContent.SetNextValue(SEMI_L, NULL, 2);
		const std::pair<SECS_U4, CDataItem>& val = *iter;

		diMsgContent.SetNextValue(SEMI_U4, &val.first, 1);
		diMsgContent.CatDataItem(&val.second);
	}
}

bool sec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
		 Logger* pLog, 
		 const std::list<std::pair<SECS_U4, CDataItem> >& lstVals, 
		 unsigned int uiDelay)
{
	bool bRet = false;
	try
	{
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		
		//Create SECS message
		ASMsg msgRecv;
		mapU4toU4::iterator iterMap;		

		CDataItem diSend;
		createS2F15(lstVals, diSend);
		if(sendS2F15(pDrv, pLog, diSend))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting to verify equipment "
				"constant set correctly");
			amcl::mt::Thread::sleep(uiDelay);
			
			//Request the values of constants set above.
			if(requestConstats(pDrv, pLog, lstVals))
			{
				bRet = true;
			}
		}
		
		if(bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
				SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
				SCRIPT_DESC_BRIEF);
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

bool requestConstats(HDrv* pDrv, Logger* pLog,
					 const std::list<std::pair<SECS_U4, CDataItem> >& lstVals)
{
	//Create SECS message	
	CDataItem diSend;
	diSend.SetFirstValue(SEMI_L, NULL, lstVals.size());
	
	SECS_U4 uiECID = 0;

	std::list<std::pair<SECS_U4, CDataItem> >::const_iterator iter;
	for (iter = lstVals.begin(); iter!= lstVals.end() ; iter++)
	{
		uiECID = (*iter).first;
		diSend.SetNextValue(SEMI_U4, &uiECID, 1);

	}	
	
	//Send SECS message
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F13");	
	SMsg msgSend(2,13, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());	
	
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	//Wait for reply
	SECS_B EAC = -1;
	SMsg msgRecv;

	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	std::list<CDataItem> lECVRecv;
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F14");
	processS2F14(&diRecv,lECVRecv);
	
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false; 
	}

	//compare the list of values set before with the list of values just received
	if(lstVals.size() != lECVRecv.size())
	{
		return false;
	}

	std::list<std::pair<SECS_U4, CDataItem> >::const_iterator iter1;		
	std::pair<SECS_U4, CDataItem> val ; 
	std::list<CDataItem>::iterator iter2;
	iter1 = lstVals.begin();
	iter2 = lECVRecv.begin();

	while(iter1!= lstVals.end() && iter2!= lECVRecv.end())
	{
		val = (*iter1);
		if((val.second) != (*iter2))		
		{
			return false;				
		}
		iter1++;
		iter2++;
	}
		
	return true;
}
bool sendS2F15(HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   bool bExpectPass)
{

	bool bRet = false;
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F15");
	SMsg msgSend(2,15, 1, 0, diSend.GetBuffer(), diSend.GetActualLength());	
	
	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	//Decode received message
	SMsg msgRecv;
	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
		
	SECS_B EAC  = -1;
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F16");
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);
	processS2F16(&diRecv, EAC);
		
	//Drop ticket
	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
		return false;
	}

	if(EAC)
	{
		if(bExpectPass)
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s: %d", 
						SCRIPT_DESC_BRIEF, "non-zero EAC received", EAC);
			return bRet;
		}
		else
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F16 with EAC %d", 
				EAC);
			switch(EAC)
			{
				case 1:
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Denied at least one ", 
								"constant does not exist");
					break;
				case 2:
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Denied busy");							
					break;
				case 3:
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Denied at least "
						"one constant out of range");							
					break;
				default:
					pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Other equipment-specific"
						"error");
					break;
			}			
		}
	}
	
	return true;
}


void createS2F15(mapU4toU4& mapECIDtoECV,
				 std::list<SECS_U4>& lECID,
				 std::list<SECS_U4>& lECV,
				 CDataItem& diSend)
				 throw(SECSError::SECS_error)
{
	//Create SECS message      
	ASMsg msgRecv;    
	mapU4toU4::iterator iterMap;		
	SECS_U4 uiECID,uiECV;

	diSend.SetFirstValue(SEMI_L, NULL, mapECIDtoECV.size());
	for (iterMap = mapECIDtoECV.begin(); iterMap!= mapECIDtoECV.end() ; 
		iterMap++)
	{
		diSend.SetNextValue(SEMI_L, NULL, 2);

		uiECID = (*iterMap).first;
		diSend.SetNextValue(SEMI_U4, &uiECID, 1);
		lECID.push_back(uiECID);
		uiECV= (*iterMap).second;
		diSend.SetNextValue(SEMI_U4, &uiECV, 1);
		lECV.push_back(uiECV);			
	}
}
bool sec(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog,mapU4toU4 mapECIDtoECV, unsigned int uiDelay)
{
    bool bRet = false;
    try
    {
        pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s started", SCRIPT_DESC_BRIEF);
		
		std::list<SECS_U4> lECID;
		std::list<SECS_U4> lECV;
		CDataItem diSend;
		
		createS2F15(mapECIDtoECV, lECID, lECV, diSend);
		if(sendS2F15(pDrv, pLog, diSend))
		{
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Waiting to verify equipment constant set correctly");
			amcl::mt::Thread::sleep(uiDelay);

			//Request the values of constants set above.
			if(requestConstats(pDrv,pLog,lECID,lECV))
			{
				bRet = true;
			}
		}

		if(bRet)
		{
			pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", SCRIPT_DESC_BRIEF);
		}
		else
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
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
void createS2F13(HDrv* pDrv,Logger* pLog, const std::list<SECS_U4>& lECID,
				 const std::list<SECS_U4>& lECV, CDataItem& diSend)
{

	//Create SECS message	
	diSend.SetFirstValue(SEMI_L, NULL, lECID.size());
	
	SECS_U4 uiECID = 0;
	for (std::list<SECS_U4>::const_iterator  iter = lECID.begin(); 
		iter!= lECID.end() ; iter++)
	{
		uiECID = (*iter);
		diSend.SetNextValue(SEMI_U4, &uiECID, 1);		
	}
}

bool sendS2F13(HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
			   std::list<SECS_U4>& lstECVRecv)
{
	SMsg msgSend(2,13, 1, 0, diSend.GetBuffer(), 
		diSend.GetActualLength());	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Sending S2F13");
	
	//Send SECS message
	unsigned int uiTicket = 0;
	eSMsgErr ret = pDrv->sendSECSMsg(msgSend, uiTicket);
	if(ret != SMSG_OK)
    {
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	//Wair for reply
	SECS_B EAC = -1;
	SMsg msgRecv;

	ret = pDrv->pollSecondary(uiTicket, msgRecv);
	if (ret != SMSG_OK)
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed: %s",
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));					
		return false;
	}

	//Decode received message
	CDataItem diRecv(msgRecv.m_pBuf, msgRecv.m_BufSize);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Received S2F14");
	processS2F14(&diRecv, lstECVRecv); 

	ret = pDrv->dropPrimarySent(uiTicket);
	if(ret != SMSG_OK) 
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed, %s", 
			SCRIPT_DESC_BRIEF, cgem::getSMsgDesc(ret));
		return false;
	}
	
	return true;
}
bool requestConstats(HDrv* pDrv, Logger* pLog, const std::list<SECS_U4>& lECID,
					 const std::list<SECS_U4>& lECV)
{
	
	CDataItem diSend;
	std::list<SECS_U4> lstECVRecv;
	
	createS2F13(pDrv, pLog, lECID, lECV, diSend);
	if(!sendS2F13(pDrv, pLog, diSend, lstECVRecv))
	{
		return false;
	}

	//compare the list of values set before with the list of values just received
	if(lECV.size() != lstECVRecv.size())
	{
		return false;
	}
	
	std::list<SECS_U4>::const_iterator iter1 = lECV.begin();
	std::list<SECS_U4>::iterator iter2 = lstECVRecv.begin();

	while(iter1!= lECV.end() && iter2!= lstECVRecv.end())
	{
		if(( *iter1) != (*iter1))
		{
			return false;
		}
		iter1++;
		iter2++;
	}        

	return true;
}
