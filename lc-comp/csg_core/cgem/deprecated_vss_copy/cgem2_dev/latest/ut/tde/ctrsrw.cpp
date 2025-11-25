//-----------------------------------------------------------------------------
//
//  Workfile:       ctrsrw.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRSRW - Create Table, Retrieve Specific Rows.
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
#include "ctrsrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTRSRW";
const char SCRIPT_DESC_FULL[] = "Create Table, Retrieve Specific Rows";


using namespace cgem;

void getRows(std::list<CDataItem>& lstTable, std::list<CDataItem>& lstTblFilter,
							 std::list<CDataItem>& lstTblRows)
{
	
	
	std::list<CDataItem>::iterator iterTbl, iterFilter;
	SECS_U1 uiFilterRowID, uiTblRowID;

	for(iterFilter = lstTblFilter.begin(); iterFilter != lstTblFilter.end(); 
		iterFilter++)
	{
		(*iterFilter).GetFirstValue(SEMI_U1, &uiFilterRowID);

		for(iterTbl = lstTable.begin(); iterTbl != lstTable.end();
			iterTbl++)
		{
			(*iterTbl).GetFirstValue(SEMI_L, NULL);
			(*iterTbl).GetNextValue(SEMI_U1, &uiTblRowID);
			if(uiFilterRowID == uiTblRowID)
			{
				lstTblRows.push_back((*iterTbl));
			}
		}
	}

	return  ;
}

bool requestTableWithSpecificRows(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog,
								 const char* SCRIPT_DESC_BRIEF, 
								 const std::list<CDataItem>& lstTblReqRows,
								 TableParam& tblRcvParam)
{
	TableHeader tblRcvHeader;
	TableHeader tblReqHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);

	std::list<CDataItem> lstTblReqCols;

	//reuqest table
	if(!tblreq(pDrv, pTestCfg, pLog, tblReqHeader, lstTblReqCols, 
		lstTblReqRows, tblRcvParam))
	{
		return false;
	}

	return true;
}
bool ctrsrw(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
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

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request table with specific rows");
	TableParam tblRcvParam;
	
	std::list<CDataItem> lstTblReqRows;
	CDataItem diRow;
	SECS_U1 ulRow = 1;
	diRow.SetFirstValue(SEMI_U1, &ulRow, 1);
	lstTblReqRows.push_back(diRow);
	ulRow = 3;
	diRow.SetFirstValue(SEMI_U1, &ulRow, 1);
	lstTblReqRows.push_back(diRow);

	if(!requestTableWithSpecificRows(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, 
		lstTblReqRows, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Table request failed");
	}

	
	
	//check if the received table contains only the requested rows	
	//check if the received table is the same as created
	TableParam tblCreateParam;

	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;

	createAttrList(tblCreateParam.lstTblAttr);
	createColsList(tblCreateParam.lstTblCols);
	
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);
	
	getRows(lstTblCreateRows, lstTblReqRows, tblCreateParam.lstTblRows);

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Compare created and requested "
		"tables");

	if(!compareTables(tblCreateParam, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, " Compare table failed."
			"The requested table contains not only the requested rows");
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


