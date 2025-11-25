//-----------------------------------------------------------------------------
//
//  Workfile:       ctacl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTACL - Create Table, Append Columns.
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
#include "ctanrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTACL";
const char SCRIPT_DESC_FULL[] = "Create Table, Append Columns";

using namespace cgem;
void createAllRowsList(std::list<CDataItem>& lstRows)
{
	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 5);
	uiElem = 1;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "12";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "13";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "14";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "15";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 5);
	uiElem = 2;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "22";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "23";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "24";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "25";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 5);
	uiElem = 3;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "32";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "33";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "34";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "35";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);
}
bool appendColumn(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  std::list<CDataItem>& lstTblAppendCols)
{
	TableHeader tblAppendColsHeader(0, OBJSPEC, TBLTYPE, TBLID, 2);
	std::list<CDataItem> lstTblAppendColsAttr;
	createAttrList(lstTblAppendColsAttr);
	createAppendedColsList(lstTblAppendCols);
	std::list<CDataItem> lstTblAppendColsRows;
	createAppendedColsRowsList(lstTblAppendColsRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblAppendColsHeader, 
		lstTblAppendColsAttr, lstTblAppendCols, lstTblAppendColsRows))
	{
		return false;
	}
	
	return true;
}


bool ctacl(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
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

	//append column
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Append column");
	std::list<CDataItem> lstTblAppendCols;
	if(!appendColumn(pDrv, pTestCfg, pLog, lstTblAppendCols))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Append column failed");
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
	

	//check if the table contains the appended columns
	//check if the received table is the same as created

	TableParam tblCreateParam;
	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;

	createAttrList(tblCreateParam.lstTblAttr);
	
	createColsList(tblCreateParam.lstTblCols);
	tblCreateParam.lstTblCols.insert(tblCreateParam.lstTblCols.end(), 
		lstTblAppendCols.begin(), 
		lstTblAppendCols.end());

	createAllRowsList(tblCreateParam.lstTblRows);
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare created and requested tables");
	if(!compareTables(tblCreateParam, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare tables failed. "
			"The requested table does not contain all appended columns", 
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



