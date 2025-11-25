//-----------------------------------------------------------------------------
//
//  Workfile:       ctrrw.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:     CTRRW - Create Table, Replace Rows.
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
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTRRW";
const char SCRIPT_DESC_FULL[] = "Create Table, Replace Rows";


using namespace cgem;

void createRowsListToReplace(std::list<CDataItem>& lstRowsToReplace)
{
	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 1;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "112";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "113";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "114";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRowsToReplace.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 2;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "222";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "223";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "224";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRowsToReplace.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 3;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "332";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "333";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "334";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRowsToReplace.push_back(diRow);

}

bool replaceRows(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,				 
				 const std::list<CDataItem>& lstTblReplaceRows)
{

	TableHeader tblReplaceRowsHeader(0, OBJSPEC, TBLTYPE, TBLID, 3);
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
bool ctrrw(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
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

	//replace existing rows
	std::list<CDataItem> lstTblReplaceRows;
	createRowsListToReplace(lstTblReplaceRows);
	if(!replaceRows(pDrv, pTestCfg, pLog, lstTblReplaceRows))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replace rows failed");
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


