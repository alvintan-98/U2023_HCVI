//-----------------------------------------------------------------------------
//
//  Workfile:       ctrcl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRCL - Create Table, Replace Columns.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "utils.h"
#include "cgem.h"
#include "tblsend.h"
#include "tblreq.h"
#include "ctrrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTRCL";
const char SCRIPT_DESC_FULL[] = "Create Table, Replace Columns";


using namespace cgem;

bool replaceCols(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,				 
				 const std::list<CDataItem>& lstTblReplaceRows)
{
	TableHeader tblReplaceRowsHeader(0, OBJSPEC, TBLTYPE, TBLID, 4);
	std::list<CDataItem> lstTblReplaceAttr;
	createAttrList(lstTblReplaceAttr);
	std::list<CDataItem> lstTblReplaceCols;
	createColsList(lstTblReplaceCols);
	
	if (!tblsend(pDrv, pTestCfg, pLog, tblReplaceRowsHeader, 
		lstTblReplaceAttr, lstTblReplaceCols, lstTblReplaceRows))
	{
		return false;
	}
	return true;
}

bool ctrcl(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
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


	//replace existing columns
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replace existing columns");
	std::list<CDataItem> lstTblReplaceRows;
	createRowsListToReplace(lstTblReplaceRows);
	if(!replaceCols(pDrv, pTestCfg, pLog, lstTblReplaceRows))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replace columns failed");
	}

	//request table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request table");
	TableParam tblRcvParam;
	if(!requestTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Table request failed");
	}

	//check if the received table is the same as created
	TableParam tblCreateParam;
	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;

	createAttrList(tblCreateParam.lstTblAttr);

	createColsList(tblCreateParam.lstTblCols);
	tblCreateParam.lstTblRows = lstTblReplaceRows;

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare replaced and requested "
		 "tables");
	if(!compareTables(tblCreateParam, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare tables failed."
			"The requested table does not contain the replaced rows");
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
		pLog->add(DiagL06, SCRIPT_DESC_BRIEF, "Scenario script %s passed", 
			SCRIPT_DESC_BRIEF);
	}
	else
	{
		pLog->add(DiagL07, SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}

	return bRet;
}


