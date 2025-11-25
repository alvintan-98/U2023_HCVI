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
//  Description:    CTUMWLE - Create Table, Use Messages With Logical Errors.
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
#include "tblsend.h"
#include "tblreq.h"
#include "ctanrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTUMWLE";
const char SCRIPT_DESC_FULL[] = "Create Table, Use Messages With Logical Errors";

using namespace cgem;

bool createTableWhichAlreadyExists(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								   Logger* pLog)
{
	bool bRet = true;
	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}

	//create table which already exists
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create already existing table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, true))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}

	//delete the same table again
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, true))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	return bRet;
}

bool deleteTableWhichDoesNotExist(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog)
{
	bool bRet = true;

	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}
	
	//delete table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}
	
	//delete the same table again
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete not existing table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF, true))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	return bRet;
}
bool  addRow(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
			 bool bIgnoreTBLACK = false)
{
	bool bRet = true;
	
	TableHeader tblAddNewsRowHeader(0, OBJSPEC, TBLTYPE, TBLID, 1);
	std::list<CDataItem> lstTblAddNewRowsAttr;
	createAttrList(lstTblAddNewRowsAttr);
	std::list<CDataItem> lstTblAddNewRowsCols;
	createColsList(lstTblAddNewRowsCols);
	std::list<CDataItem> lstTblAddNewRows;

	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 1;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "12";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "13";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "14";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstTblAddNewRows.push_back(diRow);

	if (!tblsend(pDrv, pTestCfg, pLog, tblAddNewsRowHeader, 
		lstTblAddNewRowsAttr, lstTblAddNewRowsCols, lstTblAddNewRows, 
		bIgnoreTBLACK))
	{
		return false;
	}

	return true;
}


bool creatTableWithRowsWhichHaveSameIDs(HDrv* pDrv, const TestCfgItem* pTestCfg,
									   Logger* pLog)
{
	bool bRet = true;
	
	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}
	
	//add new row
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add new row");
	if(!addRow(pDrv, pTestCfg, pLog))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add row failed");
	}
	//add new row with the same ID, equipment must support tables with same IDs
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add row with the same ID");
	if(!addRow(pDrv, pTestCfg, pLog))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Add row failed");
	}	


	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Equipment shall not reject this"
		" table. Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	return bRet;
}


bool createTableWithFloatRowID(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							   Logger* pLog)
{
	bool bRet = true;

	//create table with floating type RowID
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with floating type"
		" RowID ");

	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;

	CDataItem diRow;
	SECS_F8 dElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	dElem = 1.0;
	diRow.SetNextValue(SEMI_F8, &dElem, 1);
	sElem = "12";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "13";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "14";
	lstTblCreateRows.push_back(diRow);	

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows))
	{
		bRet = false;
	}

	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	return bRet;
}

bool replaceRowWhichDoesNotExist(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog)
{
	bool bRet = true;
	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}

	//replace not existing row
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replace row which does not exist");

	TableHeader tblReplaceRowsHeader(0, OBJSPEC, TBLTYPE, TBLID, 3);
	std::list<CDataItem> lstTblReplaceAttr;
	createAttrList(lstTblReplaceAttr);
	std::list<CDataItem> lstTblReplaceCols;
	createColsList(lstTblReplaceCols);
	std::list<CDataItem> lstTblReplaceRows;
	 
	// create rows list to replace
	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 5;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "112";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "113";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "114";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstTblReplaceRows.push_back(diRow);

	if (!tblsend(pDrv, pTestCfg, pLog, tblReplaceRowsHeader, lstTblReplaceAttr, 
		lstTblReplaceCols, lstTblReplaceRows, true))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replacing rows failed");
	}
	
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}
	
	return bRet;
}

bool replaceColWhichDoesNotExist(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog)
{
	bool bRet = true;
	//create table
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table");
	if(!createTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table failed");
	}

	//replace not existing row
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replace column which does not exist");

	TableHeader tblReplaceRowsHeader(0, OBJSPEC, TBLTYPE, TBLID, 4);
	std::list<CDataItem> lstTblReplaceAttr;
	createAttrList(lstTblReplaceAttr);
	
	std::list<CDataItem> lstTblReplaceCols;
	
	CDataItem diCol;
	std::string sCol;
	sCol = "COLUMN 1";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReplaceCols.push_back(diCol);
	sCol = "COLUMN 2";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReplaceCols.push_back(diCol);
	sCol = "COLUMN 3";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReplaceCols.push_back(diCol);
	sCol = "COLUMN 4";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReplaceCols.push_back(diCol);
	sCol = "COLUMN 5";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstTblReplaceCols.push_back(diCol);
	
	std::list<CDataItem> lstTblReplaceRows;

	// create rows list to replace
	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 5);
	uiElem = 1;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "112";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "113";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "114";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "115";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstTblReplaceRows.push_back(diRow);

	if (!tblsend(pDrv, pTestCfg, pLog, tblReplaceRowsHeader, 
		lstTblReplaceAttr, lstTblReplaceCols, lstTblReplaceRows))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Replacing columns failed");
	}

		
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table");
	if(!deleteTable(pDrv, pTestCfg, pLog, SCRIPT_DESC_BRIEF))
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Delete table failed");
	}

	return bRet;
}
bool ctumwle(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   

	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);

	if(!createTableWhichAlreadyExists(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	if(!deleteTableWhichDoesNotExist(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(! creatTableWithRowsWhichHaveSameIDs(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(!createTableWithFloatRowID(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}
	
	if(!replaceRowWhichDoesNotExist(pDrv, pTestCfg, pLog))
	{
		bRet = false;
	}

	if(!replaceColWhichDoesNotExist(pDrv, pTestCfg, pLog))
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



