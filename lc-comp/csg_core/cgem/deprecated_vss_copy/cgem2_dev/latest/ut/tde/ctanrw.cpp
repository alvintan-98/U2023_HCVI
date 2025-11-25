//-----------------------------------------------------------------------------
//
//  Workfile:       ctanrw.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTANRW - Create Table, Add New Rows.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "utils.h"
#include "cgem.h"
#include "tblsend.h"
#include "tblreq.h"
#include "ctanrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTANRW";
const char SCRIPT_DESC_FULL[] = "Create Table, Add New Rows";


using namespace cgem;

bool addNewRow(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
			   	std::list<CDataItem>& lstTblAddNewRows)
{
	TableHeader tblAddNewsRowHeader(0, OBJSPEC, TBLTYPE, TBLID, 1);
	std::list<CDataItem> lstTblAddNewRowsAttr;
	createAttrList(lstTblAddNewRowsAttr);
	std::list<CDataItem> lstTblAddNewRowsCols;
	createColsList(lstTblAddNewRowsCols);
	createNewRowsList(lstTblAddNewRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblAddNewsRowHeader, 
		lstTblAddNewRowsAttr, lstTblAddNewRowsCols, lstTblAddNewRows))
	{
		return false;
	}

	return true;
}

bool ctanrw(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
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

	//add new row
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add new row");
	std::list<CDataItem> lstTblNewAddedRows;
	if(!addNewRow(pDrv, pTestCfg, pLog, lstTblNewAddedRows))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add new row failed");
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


	//check if the table contains the new added rows too
	TableParam tblCreateParam;
	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;
	createAttrList(tblCreateParam.lstTblAttr);
	createColsList(tblCreateParam.lstTblCols);
	createRowsList(tblCreateParam.lstTblRows);
	
	tblCreateParam.lstTblRows.insert(tblCreateParam.lstTblRows.end(), 
		lstTblNewAddedRows.begin(), lstTblNewAddedRows.end());


	//check if the received table is the same as created
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare created and requested tables");
	if(!compareTables(tblCreateParam, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Compare tables failed"
			"The requested table does not contain all added rows", 
			SCRIPT_DESC_BRIEF);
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
		pLog->add(DiagL07,SCRIPT_DESC_BRIEF, "Scenario script %s failed", 
			SCRIPT_DESC_BRIEF);
	}


	return bRet;
}


