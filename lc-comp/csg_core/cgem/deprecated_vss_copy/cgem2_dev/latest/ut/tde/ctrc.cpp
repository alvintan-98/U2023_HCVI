//-----------------------------------------------------------------------------
//
//  Workfile:       ctrc.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRC - Create Table, Retrieve the Content.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#include "utils.h"
#include "cgem.h"
#include "tblsend.h"
#include "tblreq.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTRC";
const char SCRIPT_DESC_FULL[] = "Create Table, Retrieve the Content";


using namespace cgem;


bool ctrc(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   
	
	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);

	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}

	
	//request table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request table");
	TableParam tblRcvParam;
	if(!requestTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF,
		tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request table failed");
	}


	//check if the received table is the same as created
	TableParam tblCreateParam;
	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;
	createAttrList(tblCreateParam.lstTblAttr);
	createColsList(tblCreateParam.lstTblCols);
	createRowsList(tblCreateParam.lstTblRows);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare created and requested tables");
	if(!compareTables(tblCreateParam, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Compare table failed."
			"The requested table does not contain all table content");
	}

	//delete table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	if(bRet)
	{
		pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", SCRIPT_DESC_BRIEF);
	}



	return bRet;
}


