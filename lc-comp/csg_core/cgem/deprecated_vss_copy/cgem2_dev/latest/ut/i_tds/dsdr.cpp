//-----------------------------------------------------------------------------
//
//  Workfile:       dsdr .cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    DSDR - Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "dsdr.h"
#include "eoote.h"
#include "EquipDB.h"

#include <fstream>
#include <sstream>

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "DSDR";
const char SCRIPT_DESC_FULL[] = "Data Set Download Request";

using namespace cgem;
using namespace amcl::mt;


U4ToDS mapDS;

bool dsdr(HDrv* pDrv, const TestCfgItem* pTestCfg, 
           Logger* pLog, 
		   MultiCustomProc& custProc, MultiLockParam& lockParam)
{
    bool bRet = false;
    try
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
			SCRIPT_DESC_BRIEF);
	
		if(waitForS13F3(pDrv, pTestCfg, pLog, custProc, lockParam))
		{
			if(waitForS13F5(pDrv, pTestCfg, pLog, 
				custProc, lockParam))
			{
				if(waitForS13F7(pDrv, pTestCfg, pLog, custProc, lockParam))
				{
					pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
					SCRIPT_DESC_BRIEF);	
					return true;			
				}
			}			
		}

		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);	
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
		pLog->add(OtherError, SCRIPT_DESC_BRIEF, 
			"Scenario script %s unknown error",
			SCRIPT_DESC_BRIEF);
	}

    return bRet;   
}

bool waitForS13F3(HDrv* pDrv, const TestCfgItem* pTestCfg,
				  Logger* pLog, 			 				  
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{
	
	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S13F3");		

	SMsg msgRecv;
	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S13F3 received", SCRIPT_DESC_BRIEF);	
		cancelWait(custProc, lockParam);
		return false;
	}
	if((msgRecv.m_S == 13) && (msgRecv.m_F == 3))
	{
		SECS_B SHEAD = -1;
		unsigned int uiTicket = msgRecv.m_T;
		CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);
		
		CDataItem diSendData;
		SECS_B ACKC13 = 0;
		
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Received primary message S13F3");
		
		ACKC13 = onS13F3(pTestCfg, &diRecv, diSendData);
		
		switch(ACKC13)
		{
			case 2:
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Unknown data set name");
				break;
			case 9:
				pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
					"Handle in use");
				break;
		}
		
		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		if(sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, lockParam))
		{
			if(ACKC13 == 0)
			{
				cancelWait(custProc, lockParam);
				
				//prepare wait for custom processing S13F5
				unsigned long ulWaitS13F5 = 1000000;
				std::list<pairSF> lstSF;
				pairSF pSF;
				pSF.first = 13;
				pSF.second = 5;
				lstSF.push_back(pSF);
				SMsg msgRecv;
				prepareWait(lstSF, ulWaitS13F5, custProc, lockParam);					
		
				releaseProcessFinishedSemaphore(lockParam);		
				return true;
			}
			else
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);	
				return false;
			}		
		}		
	}		
	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	
	
	return false;
}

void  openDS(const TestCfgItem* pTestCfg,
			 DataSet& dsParam,
			 SECS_B& ACKC13) 
{

	std::string sPath;
	sPath = pTestCfg->getValidDataSetForDownload();
	std::string::size_type pos = sPath.find_last_of('\\');
	char sFileName[MAX_DSNAME_STR + 1];
	memset(sFileName, 0, MAX_DSNAME_STR + 1);
	sPath.copy(sFileName, sPath.length() - (pos + 1), pos + 1);

	if(strcmp(sFileName, dsParam.m_szDSName) != 0)
	{
		ACKC13 = 2; //the specified ds file name  is incorrect
		return ;
	}

	dsParam.m_pFile = new File(sPath.c_str(), "rb");

	if(!dsParam.m_pFile)
	{
		ACKC13 = 2; //unknown data set name.	

	}
	return;
}



SECS_B onS13F3(const TestCfgItem* pTestCfg, 
			   const CDataItem* pMsgRecv, 
			   CDataItem& diSendData)
{
	
	DataSet param;
	
	SECS_U4 uiHandle = 0;
	processS13F3(pMsgRecv, uiHandle, param);
	
	//open file
	SECS_B ACKC13 = 0;

	openDS(pTestCfg, param, ACKC13);
	
	if(!ACKC13)
	{
		std::pair<U4ToDS::iterator, bool> p = 
			mapDS.insert(U4ToDS::value_type(uiHandle, param));

		if(!p.second)
		{
			ACKC13 = 9; //Handle in use
		}
	}	

	createS13F4(param, uiHandle, ACKC13, diSendData);
	
	return ACKC13;
}

bool waitForS13F5(HDrv* pDrv, const TestCfgItem* pTestCfg,
				  Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S13F5");		

	SMsg msgRecv;
	for(; ;)
	{
	
		if(!waitCustom(custProc, lockParam, msgRecv))
		{
			pLog->add(DiagL07, SCRIPT_DESC_BRIEF, 
				"Not all expected S13F5-s are received", SCRIPT_DESC_BRIEF);		
			cancelWait(custProc, lockParam);
			return false;
		}
	
		if((msgRecv.m_S == 13) && (msgRecv.m_F == 5))
		{
			SECS_B SHEAD = -1;
			unsigned int uiTicket = msgRecv.m_T;
			CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);

			CDataItem diSendData;
			SECS_B ACKC13 = 0;

			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"Received primary message S13F5");

			ACKC13 = onS13F5(pTestCfg, &diRecv, diSendData);
		
			SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
				diSendData.GetBuffer(), diSendData.GetActualLength());

			sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, 
				lockParam);
			
			switch(ACKC13)
			{
				case 0:				
					break;
				case 6:
					{
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
							"No open data set");					
						break;
					}
				case 8:
					{					
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
							"End of Data");
						pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
							"The requested data set is successfully downloaded"
							" from host");
						cancelWait(custProc, lockParam);					
					
						//prepare wait for custom processing  S13F7
						unsigned long ulWaitS13F7 = pTestCfg->getWaitSF();
						std::list<pairSF> lstSF;
						pairSF pSF;
						lstSF.clear();
						pSF.first = 13;
						pSF.second = 7;
						lstSF.push_back(pSF);
						SMsg msgRecv;
						prepareWait(lstSF, ulWaitS13F7, custProc, lockParam);						
						
						releaseProcessFinishedSemaphore(lockParam);	
						return true;
					}
			}			
		}	
			
		releaseProcessFinishedSemaphore(lockParam);
	}
	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);

	return false;
}

SECS_B onS13F5(const TestCfgItem* pTestCfg, 
				  const CDataItem* pMsgRecv, 
				  CDataItem& diSendData)
{

	DataSet param;

	SECS_U4 uiHandle = 0;
	SECS_U4 uiReadLn = 0;
	processS13F5(pMsgRecv, uiHandle, uiReadLn);

	SECS_B* pFileBuf  = NULL;
	SECS_B ACKC13 = 0;
	pFileBuf = new SECS_B[uiReadLn];
	
	U4ToDS::iterator iter = mapDS.find(uiHandle);
	SECS_U4 uiBufSize = 0;
	if(iter != mapDS.end())
	{
		param = (*iter).second ;
		readDS(param, uiReadLn, pFileBuf, uiBufSize, ACKC13);		
	}
	else
	{
		ACKC13 = 6; //No open data set
	}

	createS13F6(param, uiHandle, uiReadLn, ACKC13, pFileBuf, uiBufSize,
		diSendData);
	
	return ACKC13;
}

	

void readDS(DataSet& dsParam, SECS_U4 uiReadLn, SECS_B* pFileBuf, 
			SECS_U4& uiBufSize,
			SECS_B& ACKC13) 
{
	if(dsParam.m_pFile)
	{
		if(!dsParam.m_pFile->isEOF())
		{			
			uiBufSize = dsParam.m_pFile->read(pFileBuf, sizeof(SECS_B), uiReadLn);	
			dsParam.m_uiCkPnt = dsParam.m_pFile->getCurPos();
		}
		else
		{
			ACKC13 = 8; //End of data	
			dsParam.m_uiCkPnt = -1;
		}
	}
	else
	{
		ACKC13 = 6; //No open data set
		dsParam.m_uiCkPnt = -1;
	}

}



void closeDS(SECS_U4 uiHandle, 
			 SECS_B& ACKC13) 
{

	U4ToDS::iterator iter = mapDS.find(uiHandle);
	if(iter != mapDS.end())
	{
		DataSet param = (*iter).second;
		if(param.m_pFile)
		{
			delete param.m_pFile;
		}
		else
		{
			ACKC13 = 6; //No open dataset
		}
		mapDS.erase(iter);
	}
	else
	{
		ACKC13 = 6; //No open dataset

	}
}
SECS_B onS13F7(const TestCfgItem* pTestCfg, 
				const CDataItem* pMsgRecv, 
				CDataItem& diSendData)
{
	SECS_U4 uiHandle = 0;
	processS13F7(pMsgRecv, uiHandle);

	//open file
	SECS_B ACKC13 = 0;

	closeDS(uiHandle, ACKC13);
	
	createS13F8(uiHandle, ACKC13, diSendData);

	return ACKC13;
}

bool waitForS13F7(HDrv* pDrv, const TestCfgItem* pTestCfg,
				  Logger* pLog,			 
				  MultiCustomProc& custProc, MultiLockParam& lockParam)
{

	// Waiting for any primary from equipment
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Waiting for primary message S13F7");		

	
	SMsg msgRecv;

	if(!waitCustom(custProc, lockParam, msgRecv))
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "No S13F7 received", SCRIPT_DESC_BRIEF);	
		cancelWait(custProc, lockParam);
		return false;
	}
	if((msgRecv.m_S == 13) && (msgRecv.m_F == 7))
	{
		SECS_B SHEAD = -1;
		unsigned int uiTicket = msgRecv.m_T;
		CDataItem diRecv(msgRecv.m_pBuf,msgRecv.m_BufSize);

		CDataItem diSendData;
		SECS_B ACKC13 = 0;

		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
			"Received primary message S13F7");

		ACKC13 = onS13F7(pTestCfg, &diRecv, diSendData);

		switch(ACKC13)
		{
			case 6:
			pLog->add(DiagL08, SCRIPT_DESC_BRIEF, 
				"No open data set");
			break;
		}

		SMsg msgSend(msgRecv.m_S, msgRecv.m_F + 1, 0, msgRecv.m_T,
			diSendData.GetBuffer(), diSendData.GetActualLength());

		if(sendReply(pDrv, pLog, SCRIPT_DESC_BRIEF, msgRecv, msgSend, lockParam))
		{
			if(ACKC13 == 0)
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);	
				return true;
			}
			else
			{
				cancelWait(custProc, lockParam);
				releaseProcessFinishedSemaphore(lockParam);	
				return false;
			}		
		}		
	}	

	
	cancelWait(custProc, lockParam)	;
	releaseProcessFinishedSemaphore(lockParam);	

	return false;
}
