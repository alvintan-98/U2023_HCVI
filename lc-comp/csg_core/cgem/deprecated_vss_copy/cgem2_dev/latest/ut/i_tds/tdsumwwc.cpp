//-----------------------------------------------------------------------------
//
//  Workfile:       ctumwwc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDSUMWWC - Transfer Data Set, Use Messages With Wrong Content.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/2/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "cgem.h"
#include "tdsumwwc.h"
#include "tdsutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "TDSUMWWC";
const char SCRIPT_DESC_FULL[] = "Transfer Data Set, Use Messages With Wrong Content";

using namespace cgem;

bool createS13F3WithWrongDSName(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog, const CDataItem& diDSName, 
								 CDataItem& diSend)
{
	diSend.SetFirstValue(SEMI_L, NULL, 3);
	SECS_U4 uiHandle = 1;
	diSend.SetNextValue(SEMI_U4, &uiHandle, 1);
	diSend.SetNextDataItem(diDSName);
	SECS_U4 uiChckPnt = 0;
	diSend.SetNextValue(SEMI_U4, &uiChckPnt, 1);
	return true;
}
bool createS13F3WithWrongCkPnt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								Logger* pLog,const CDataItem& diCkPnt, 
								CDataItem& diSend)
{
	diSend.SetFirstValue(SEMI_L, NULL, 3);
	SECS_U4 uiHandle = 1;
	diSend.SetNextValue(SEMI_U4, &uiHandle, 1);
	std::string sDSName = pTestCfg->getValidDataSetForDownload();
	diSend.SetNextValue(SEMI_A, sDSName.c_str(), sDSName.length());
	diSend.SetNextDataItem(diCkPnt);
	return true;
}
bool createS13F3WithWrongHandle(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							   Logger* pLog,const CDataItem& diHandle, 
							   CDataItem& diSend)
{
	diSend.SetFirstValue(SEMI_L, NULL, 3);
	diSend.SetNextDataItem(diHandle);
	std::string sDSName =pTestCfg->getValidDataSetForDownload();
	diSend.SetNextValue(SEMI_A, sDSName.c_str(), sDSName.length());
	SECS_U4 uiChckPnt = 0;
	diSend.SetNextValue(SEMI_U4, &uiChckPnt, 1);
	return true;
}




bool openDataSetRequestWithWrongDSName(HDrv* pDrv, const TestCfgItem* pTestCfg, 
									   Logger* pLog)
{
	bool bRet = true;
	//open data set request with DSName " "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with DSNAME ="
		" \"\" value");
	
	CDataItem diSend;
	
	std::string sDSName = "";
	CDataItem diDSName;
	diDSName.SetFirstValue(SEMI_A, sDSName.c_str(), sDSName.length());
	createS13F3WithWrongDSName(pDrv, pTestCfg, pLog, diDSName, diSend);
	SECS_B expectedACKC13 = 2; //Unknown data set name
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	//open data set request with DSName which length = 240 > 200
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with DSNAME"
		"length = 240 > 200");
	
	sDSName = "DSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAME"
		"DSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAME"
		"DSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAME"
		"DSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAMEDSNAME";
	diDSName.SetFirstValue(SEMI_A, sDSName.c_str(), sDSName.length());
	
	createS13F3WithWrongDSName(pDrv, pTestCfg, pLog, diDSName, diSend);
	expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	//open data set request with DSName = 10 SECS_U4 value

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with DSNAME = 10"
		" unsigned int value");

	SECS_U4 uiDSName = 10;
	diDSName.SetFirstValue(SEMI_U4, &uiDSName, 1);

	createS13F3WithWrongDSName(pDrv, pTestCfg, pLog, diDSName, diSend);
	expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	return bRet;
}
bool openDataSetRequestWithWrongCkPnt(HDrv* pDrv, const TestCfgItem* pTestCfg, 
									   Logger* pLog)
{
	bool bRet = true;
	//open data set request with ChkPnt = true bool value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with CKPNT = true"
		" boolean value");

	CDataItem diSend;

	bool bChkPnt = true;
	CDataItem diCkPnt;
	diCkPnt.SetFirstValue(SEMI_BOOL, &bChkPnt, 1);
	createS13F3WithWrongCkPnt(pDrv, pTestCfg, pLog, diCkPnt, diSend);
	SECS_B expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}
	
	//open data set request with ChkPnt = "CHKPNT" string value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with CKPNT = "
		" \"CKPNT \"  string value");

	std::string sChkPnt = "CHKPNT";
	diCkPnt.SetFirstValue(SEMI_A, sChkPnt.c_str(), sChkPnt.length());
	createS13F3WithWrongCkPnt(pDrv, pTestCfg, pLog, diCkPnt, diSend);
	expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	//open data set request with ChkPnt = 1.0 floating point value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with CKPNT = 1.0"
		" floating point value");

	float fChkPnt = 1.0;
	diCkPnt.SetFirstValue(SEMI_F8, &fChkPnt, 1);
	createS13F3WithWrongCkPnt(pDrv, pTestCfg, pLog, diCkPnt, diSend);
	expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	//open data set request with ChkPnt = 1 8 byte unsigned int value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with CKPNT = 1"
		"  8 byte unsigned integer value");

	UINT64 uiChkPnt = 1;
	diCkPnt.SetFirstValue(SEMI_U8, &uiChkPnt, 1);
	createS13F3WithWrongCkPnt(pDrv, pTestCfg, pLog, diCkPnt, diSend);
	expectedACKC13 = 127; //should be aborted
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	return bRet;
}
bool openDataSetRequestWithWrongHandle(HDrv* pDrv, const TestCfgItem* pTestCfg, 
									  Logger* pLog)
{
	bool bRet = true;
	//open data set request with Handle = "HANDLE string value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with Handle = "
		" \"HANDLE\" string value");

	CDataItem diSend;
	

	std::string sHandle = "HANDLE";
	CDataItem diHandle;
	diHandle.SetFirstValue(SEMI_A, sHandle.c_str(), sHandle.length());
	createS13F3WithWrongHandle(pDrv, pTestCfg, pLog, diHandle, diSend);
	SECS_B expectedACKC13 = 127; 
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}


	//open data set request with Handle = "HANDLE string value
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Open data set request with Handle = 1"
		" 8 byte unsigned int  value");
	SECS_U8 uiHandle = 1;
	diHandle.SetFirstValue(SEMI_U8, &uiHandle, 1);
	
	createS13F3WithWrongHandle(pDrv, pTestCfg, pLog, diHandle, diSend);
	expectedACKC13 = 127; 
	if(!sendS13F3(pDrv, pLog, diSend, expectedACKC13, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
	}

	return bRet;
}

bool tdsumwwc(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	bool bRet = true;
	
	if(!openDataSetRequestWithWrongDSName(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!openDataSetRequestWithWrongCkPnt(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	if(!openDataSetRequestWithWrongHandle(pDrv, pTestCfg, pLog))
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



