//-----------------------------------------------------------------------------
//
//  Workfile:       ctrscl.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    CTRSCL - Create Table, Retrieve Specific Columns.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------



#include "utils.h"
#include "cgem.h"
#include "tblsend.h"
#include "tblreq.h"
#include "ctrscl.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTRSCL";
const char SCRIPT_DESC_FULL[] = "Create Table, Retrieve Specific Columns";


using namespace cgem;


void getCols(std::list<CDataItem>& lstTableRows, 
			 std::list<CDataItem>& lstTableCols,
			 std::list<CDataItem>& lstTblFilter, 
			 std::list<CDataItem>& lstTblRows)
{
	std::list<CDataItem>::iterator iterTbl, iterFilter;

	char szFilterColID[MAX_COLHDR_STR + 1];
	char szTableColID[MAX_COLHDR_STR + 1];
	
	int iColIndex;
	std::list<int> lstColIndex;
	for(iterFilter = lstTblFilter.begin(); iterFilter != lstTblFilter.end(); 
		iterFilter++)
	{
		iColIndex = 0;
		SECS_COUNT nCount = (*iterFilter).GetFirstValue(SEMI_A, szFilterColID);
		szFilterColID[nCount] = '\0';
		for(iterTbl = lstTableCols.begin(); iterTbl != lstTableCols.end();
			iterTbl++)
		{
			iColIndex++;
			nCount = (*iterTbl).GetFirstValue(SEMI_A, szTableColID);
			szTableColID[nCount] = '\0';
			if(strcmp(szFilterColID, szTableColID) == 0)
			{
				lstColIndex.push_back(iColIndex);
				break;
			}
			
		}
	}

	//find the filtered columns in the row.
	std::list<int>::iterator iterColIndex;
	std::list<CDataItem>::iterator iter;
	std::list<CDataItem> lstRow;
	CDataItem diRowElem;	
	
	for(iterTbl = lstTableRows.begin(); iterTbl != lstTableRows.end();
			iterTbl++)
	{
			
		for(iterColIndex = lstColIndex.begin(); 
			iterColIndex != lstColIndex.end(); iterColIndex++)
		{
		
			iColIndex = (*iterColIndex);	
				
			(*iterTbl).GetFirstValue(SEMI_L, NULL);
			(*iterTbl).skipDataItem(iColIndex - 1);
			(*iterTbl).GetNextDataItem(diRowElem);
			lstRow.push_back(diRowElem);					
		}
		//create  the filtered row data item
		if(lstRow.size())
		{
			diRowElem.SetFirstValue(SEMI_L, NULL, lstRow.size());
			for(iter = lstRow.begin(); iter != lstRow.end(); iter++)
			{
				diRowElem.SetNextDataItem((*iter));

			}
			lstTblRows.push_back(diRowElem);
			lstRow.clear();
		}	
	}
	
	return  ;
}
bool requestTableWithSpecificColumns(HDrv* pDrv, const TestCfgItem* pTestCfg, 
									 Logger* pLog,
								     const char* SCRIPT_DESC_BRIEF, 
								     const std::list<CDataItem>& lstTblReqCols,
								     TableParam& tblRcvParam)
{
	TableHeader tblRcvHeader;
	TableHeader tblReqHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);

	std::list<CDataItem> lstTblReqRows;

	//reuqest table
	if(!tblreq(pDrv, pTestCfg, pLog, tblReqHeader, lstTblReqCols, 
		lstTblReqRows, tblRcvParam))
	{
		return false;
	}

	return true;
}

bool ctrscl(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   

	
	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);
	
	bool bRet = true;

	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}


	//request table with specific columns
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Request table with specific columns");
	std::list<CDataItem> lstTblReqCols;
	CDataItem diCol;
	std::string sCol;
	sCol = "COLUMN 1";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReqCols.push_back(diCol);
	sCol = "COLUMN 2";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReqCols.push_back(diCol);
	sCol = "COLUMN 4";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReqCols.push_back(diCol);

	TableParam tblRcvParam;
	if(!requestTableWithSpecificColumns(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, 
		lstTblReqCols, tblRcvParam))
	{
		bRet = false;
		pLog->add(DiagL08,SCRIPT_DESC_BRIEF, "Table request failed");
	}


	//check if the received table contains only the requested columns
	TableParam tblCreateParam;
	tblCreateParam.tblHeader.m_sTblID = TBLID;
	tblCreateParam.tblHeader.m_sTblTyp = TBLTYPE;
	createAttrList(tblCreateParam.lstTblAttr);
	
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);

	getCols(lstTblCreateRows, lstTblCreateCols, lstTblReqCols, 
		tblCreateParam.lstTblRows);
	tblCreateParam.lstTblCols = lstTblReqCols;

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


