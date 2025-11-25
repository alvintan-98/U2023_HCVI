//-----------------------------------------------------------------------------
//
//  Workfile:       ctumwle.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDSUMWLE - Transfer Data Sets, Use Messages With Logical Errors.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/2/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------


#include "utils.h"
#include "cgem.h"
#include "tdsumwle.h"
#include "tdsutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TDSUMWLE";
const char SCRIPT_DESC_FULL[] = "Transfer Data Sets, Use Messages With Logical Errors";

using namespace cgem;


bool tdsumwle(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			  const char* pszDSName)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   

	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);

	
	if(!openDSTwice(pDrv, pTestCfg, pLog, pszDSName))
	{
		bRet = false;
	}
	
	char szWrongDSName[MAX_DSNAME_STR + 1];
	strcpy(szWrongDSName, "WrongDSName.txt");
	if(!openDSWithNotExistingName(pDrv, pTestCfg, pLog, szWrongDSName))
	{
		bRet = false;
	}

	if(!openDSWithChkPntTooBig(pDrv, pTestCfg, pLog, pszDSName))
	{
		bRet = false;
	}

	if(!readDSWithInvalidHandle(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(!closeDSTwice(pDrv, pTestCfg, pLog, pszDSName))
	{
		bRet = false;
	}

	if(!closeNotExistingDS(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

	return bRet;
}



bool openDSTwice(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
				 const char* pszDSName)
{
	bool bRet = true;
	
	//open data set with the same data set name
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Send open data set request");   

	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U4 uiHandle1 = 1;
	SECS_U4 uiChkPnt = 0;
	SECS_B binExpectedACKC13 = 0;
	
	CDataItem diSend13F3;	
	createS13F3(uiHandle1, pszDSName, uiChkPnt,  diSend13F3);
	if(sendS13F3(pDrv, pLog, diSend13F3, binExpectedACKC13,
		SCRIPT_DESC_BRIEF))
	{
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Send open data set request with"
			" the same DSName");  
		SECS_U4 uiHandle2 = 2;
		createS13F3(uiHandle2, pszDSName, uiChkPnt,  diSend13F3);
		if(!sendS13F3(pDrv,  pLog, diSend13F3, binExpectedACKC13,
			SCRIPT_DESC_BRIEF))
		{
			bRet = false;
		}
		else
		{
			//close data set with handle1
			CDataItem diSendS13F7;
			createS13F7(uiHandle1, diSendS13F7);
			if(!sendS13F7(pDrv, pTestCfg, pLog, diSendS13F7, SCRIPT_DESC_BRIEF))
			{
				bRet = false;
			}

			//close data set with handle2
			createS13F7(uiHandle2, diSendS13F7);
			if(!sendS13F7(pDrv, pTestCfg, pLog, diSendS13F7, SCRIPT_DESC_BRIEF))
			{
				bRet = false;
			}
		}
	}
	

	
	//open data set with the same handle
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Open data set with the same name"
		" handle started");   
   
	createS13F3(uiHandle1, pszDSName, uiChkPnt,  diSend13F3);
	if(sendS13F3(pDrv, pLog, diSend13F3, binExpectedACKC13,
		SCRIPT_DESC_BRIEF))
	{
		binExpectedACKC13 = 9 ; //handle in use
		if(!sendS13F3(pDrv,  pLog, diSend13F3, binExpectedACKC13,
			SCRIPT_DESC_BRIEF))
		{
			bRet = false;
		}
	}

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Open data set with the same name"
		" handle passed");   

	return  bRet;	
}

bool openDSWithNotExistingName(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
						  const char* pszDSName)
{
	//open data set with the same data set name
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Open data set with not existing"
		" DSName started");   

	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U4 uiHandle = 1;
	SECS_B binExpectedACKC13 = 2; //Unknown data set name
	SECS_U4 uiChkPnt = 0;
	
	CDataItem diSend13F3;	
	createS13F3(uiHandle, pszDSName, uiChkPnt,  diSend13F3);
	if(!sendS13F3(pDrv, pLog, diSend13F3, binExpectedACKC13,
		SCRIPT_DESC_BRIEF))
	{
		return false;
	}

	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Open data set with not existing"
		" DSName passed");

	return  true;	
}
bool openDSWithChkPntTooBig(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
							   const char* pszDSName)
{
	//open data set with the same data set name
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set with CHKPNT = 0xFFFFFFFE"
		" started");   

	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U4 uiHandle = 1;
	SECS_B binExpectedACKC13 = 3;//illegal checkpoint value
	SECS_U4 uiChkPnt = 0xFFFFFFFE;

	CDataItem diSend13F3;	
	createS13F3(uiHandle, pszDSName, uiChkPnt,  diSend13F3);
	if(!sendS13F3(pDrv, pLog, diSend13F3, binExpectedACKC13,
		SCRIPT_DESC_BRIEF))
	{
		return false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set with CHKPNT = 	0xFFFFFFFE"
		" passed");   

	return  true;	
}

bool readDSWithInvalidHandle(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Read data set request without opening"
		"  data set started");   
	
	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U2 uiDSBufSize = (SECS_U2)pTestCfg->getDSBufferSize();
	SECS_B* pFileBuf = new SECS_B[uiDSBufSize];

	SECS_B ACKC13 = -1;
	SECS_U4 uiHandle = 1;
	SECS_B binExpectedACKC13 = 6;
	CDataItem diS13F5;
	
	SECS_U2 uiBufSize = 0;

	createS13F5(uiHandle, uiBufSize, diS13F5);
	if(!sendS13F5(pDrv, pTestCfg, pLog, diS13F5, SCRIPT_DESC_BRIEF, 
		uiDSBufSize, pFileBuf, uiBufSize, ACKC13, binExpectedACKC13))
	{
		return false;
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Read data set request without opening"
		"  data set finished");   	
	return true;
}

bool closeDSTwice(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
				 const char* pszDSName)
{
	bool bRet = true;

	//open data set with the same data set name
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Close data set twice started");   

	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U4 uiHandle = 1;
	SECS_U4 uiChkPnt = 0;
	SECS_B binExpectedACKC13 = 6;

	CDataItem diSend13F3;	
	createS13F3(uiHandle, pszDSName, uiChkPnt,  diSend13F3);
	if(sendS13F3(pDrv, pTestCfg, pLog, diSend13F3, SCRIPT_DESC_BRIEF))
	{
			//close data set with handle = 1
			CDataItem diSendS13F7;
			createS13F7(uiHandle, diSendS13F7);
			if(!sendS13F7(pDrv, pTestCfg, pLog, diSendS13F7, SCRIPT_DESC_BRIEF))
			{
				return false;
			}
			//close the the data set with handle = 1 again
			if(!sendS13F7(pDrv, pTestCfg, pLog, diSendS13F7, SCRIPT_DESC_BRIEF,
				binExpectedACKC13))
			{
				return false;
			}
		
	}	
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Open data set with the same name"
		" twice finished"); 


	
	return  bRet;	
}
bool closeNotExistingDS(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	bool bRet = true;

	//open data set with the same data set name
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Close data set which is not opened"
		" started");   

	//reset data set send
	CDataItem diSendS13F9;
	sendS13F9(pDrv, pTestCfg, pLog, diSendS13F9, SCRIPT_DESC_BRIEF);

	SECS_U4 uiHandle = 1;
	SECS_B binExpectedACKC13 = 6;

	//close the the data set with handle = 1
	CDataItem diSendS13F7;
	createS13F7(uiHandle, diSendS13F7);
	if(!sendS13F7(pDrv, pTestCfg, pLog, diSendS13F7, SCRIPT_DESC_BRIEF,
		binExpectedACKC13))
	{
		return false;
	}
		
	pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Close data set which is not opened"
		" finished");   

	return  bRet;	
}