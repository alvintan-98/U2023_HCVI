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
//  Description:    CTUMWWC - Create Table, Use Messages With Wrong Content.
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
#include "tblsend.h"
#include "tblreq.h"
#include "ctanrw.h"
#include "tdeutils.h"

const char SCRIPT_VERSION[] = "1.0.0";
const char SCRIPT_DESC_BRIEF[] = "CTUMWWC";
const char SCRIPT_DESC_FULL[] = "Create Table, Use Messages With Wrong Content";

using namespace cgem;

bool createTableWithWrongType(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog, std::string sTblType)
{
	bool bRet = true;

	TableHeader tblCreateHeader(0, OBJSPEC, sTblType.c_str(), TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);


	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}

	return true;
}

bool createTableWithWrongTBLTYPE(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog)
{
	bool bRet = true;
	//create table with TBLTYPE " TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \" TBLTYPE\"");
	std::string sTblType = " TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}
	
		
	//create table with TBLTYPE "TBLTYPE "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \"TBLTYPE \"");
	sTblType = "TBLTYPE ";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}
	
	//create table with TBLTYPE " TBLTYPE "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \" TBLTYPE \"");
	sTblType = " TBLTYPE ";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}

   
	//create table with TBLTYPE ">TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \">TBLTYPE\"");
	sTblType = ">TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}

	//create table with TBLTYPE ":TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \":TBLTYPE\"");
	sTblType = ":TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}

	//create table with TBLTYPE "?TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \"?TBLTYPE\"");
	sTblType = "?TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}
    	
	//create table with TBLTYPE "*TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \"*TBLTYPE\"");
	sTblType= "*TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}

	
	//create table with TBLTYPE "~TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \"~TBLTYPE\"");
	sTblType = "~TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}


	//create table with TBLTYPE "> ?*~TBLTYPE"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE = \"> ?*~TBLTYPE\"");
	sTblType = "> ?*~TBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}

	//create table with TBLTYPE containing 70 chars 
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" TBLTYPE containing 70 chars");
	sTblType = "TBLTYPETBLTYPETBLTYPETBLTYPETBLTYPETBLTYPE"
								"TBLTYPETBLTYPETBLTYPETBLTYPE";
	if(!createTableWithWrongType(pDrv, pTestCfg, pLog, sTblType))
	{
		bRet = false;
	}
	return bRet;
}

bool createTableWithWrongID(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							  Logger* pLog, std::string sTblID)
{
	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, sTblID.c_str(), 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, 
		lstTblCreateAttr, lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}

	return true;
}
bool createTableWithWrongTBLID(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								 Logger* pLog)
{
	bool bRet = true;
	//create table with TBLID " TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \" TBLID\"");
	std::string sTblID = " TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	//create table with TBLID "TBLID "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \"TBLID \"");
	sTblID = "TBLID ";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}
	
	//create table with TBLID " TBLID "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \" TBLID \"");
	sTblID = " TBLID ";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	//create table with TBLID ">TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \">TBLID\"");
	sTblID = ">TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	//create table with TBLID ":TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \":TBLID\"");
	sTblID = ":TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	
	//create table with TBLID "?TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \"?TBLID\"");
	sTblID = "?TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}


	//create table with TBLID "*TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \"*TBLID\"");
	sTblID = "*TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	//create table with TBLID "~TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \"~TBLID\"");
	sTblID = "~TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}
    
	//create table with TBLID "> ?*~TBLID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID = \"> ?*~TBLID\"");
	sTblID = "> ?*~TBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	//create table with TBLID containing 90 chars 
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with TBLID"
		" containing 90 chars");
	sTblID = "TBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLID"
		"TBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLIDTBLID";
	if(!createTableWithWrongID(pDrv, pTestCfg, pLog, sTblID))
	{
		bRet = false;
	}

	return bRet;
}
void createWrongAttrList(SECS_U4 uiWrongAttrID, std::list<CDataItem>& lstAttr)
{
	std::string sAttrVal, sAttrID;
	SECS_U4 uiAttrID;
	SECS_U4 uiAttrVal;
	CDataItem diTblAttr;
	

	diTblAttr.SetFirstValue(SEMI_L, NULL, 2);
	uiAttrID = uiWrongAttrID;
	diTblAttr.SetNextValue(SEMI_U4, &uiAttrID, 1);
	sAttrVal = "ATTR1_VALUE";
	diTblAttr.SetNextValue(SEMI_A, sAttrVal.c_str(), sAttrVal.length());
	lstAttr.push_back(diTblAttr);	

	diTblAttr.SetFirstValue(SEMI_L, NULL, 2);
	sAttrID = "ATTRIB2_U4";
	diTblAttr.SetNextValue(SEMI_A, sAttrID.c_str(), sAttrID.length());
	uiAttrVal = 100;
	diTblAttr.SetNextValue(SEMI_U4, &uiAttrVal, 1);
	lstAttr.push_back(diTblAttr);
}

void createWrongAttrList(std::string sWrongAttrID, std::list<CDataItem>& lstAttr)
{
	std::string sAttrID, sAttrVal;
	SECS_U4 uiAttrVal;
	CDataItem diTblAttr;

	diTblAttr.SetFirstValue(SEMI_L, NULL, 2);
	sAttrID = sWrongAttrID;
	diTblAttr.SetNextValue(SEMI_A, sAttrID.c_str(), sAttrID.length());
	sAttrVal = "ATTR1_VALUE";
	diTblAttr.SetNextValue(SEMI_A, sAttrVal.c_str(), sAttrVal.length());
	lstAttr.push_back(diTblAttr);	

	diTblAttr.SetFirstValue(SEMI_L, NULL, 2);
	sAttrID = "ATTRIB2_U4";
	diTblAttr.SetNextValue(SEMI_A, sAttrID.c_str(), sAttrID.length());
	uiAttrVal = 100;
	diTblAttr.SetNextValue(SEMI_U4, &uiAttrVal, 1);
	lstAttr.push_back(diTblAttr);
}


bool createTableWithWrongAttrList(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog, std::string sWrongAttrID)
{
	bool bRet = true;

	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createWrongAttrList(sWrongAttrID, lstTblCreateAttr);	
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}
	return true;
}
bool createTableWithWrongAttrList(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog, SECS_U4 uiWrongAttrID)
{
	bool bRet = true;

	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createWrongAttrList(uiWrongAttrID, lstTblCreateAttr);	
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}
	return true;
}
bool createTableWithWrongATTRID(HDrv* pDrv, const TestCfgItem* pTestCfg, 
							   Logger* pLog)
{
	bool bRet = true;
	
	//create table with AttrID1 SECS_U4
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with SEMI_U4 ATTRID1");
	SECS_U4 uiWrongAttrID = 1;
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, uiWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID " ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \" ATTRID1\"");
	std::string sWrongAttrID = " ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}


	//create table with ATTRID "ATTRID "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \"ATTRID1 \"");
	sWrongAttrID = "ATTRID1 ";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	
	//create table with ATTRID " ATTRID "
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \" ATTRID1 \"");
	sWrongAttrID = " ATTRID1 ";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID ">ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \">ATTRID1\"");
	sWrongAttrID = ">ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID ":ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \":ATTRID1\"");
	sWrongAttrID = ":ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID "?ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \"?ATTRID1\"");
	sWrongAttrID = "?ATTRID1";	
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID "*ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \"*ATTRID1\"");
	sWrongAttrID = "*ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}

	//create table with ATTRID "~ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \"~ATTRID1\"");
	sWrongAttrID = "~ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}


	//create table with ATTRID1 "> ?*~ATTRID"
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID = \"> ?*~ATTRID1\"");
	sWrongAttrID = "> ?*~ATTRID1";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}


	//create table with TBLID containing 80 chars 
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with"
		" ATTRID containing 80 chars");
	sWrongAttrID = "ATTRIDATTRIDATTRIDATTRIDATTRIDATTRIDATTRIDATTRIDATTRIDATTRID"
		"ATTRIDATTRIDATTRIDATTRIDATTRID";
	if(!createTableWithWrongAttrList(pDrv, pTestCfg, pLog, sWrongAttrID))
	{
		bRet = false;
	}
	return bRet;
}
void createWrongColsList(std::list<CDataItem>& lstCols)
{
	CDataItem diCol;
	std::string sCol;
	sCol = "COLUMN 1COLUMN 1COLUMN 1COLUMN 1COLUMN 1";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstCols.push_back(diCol);
	sCol = "COLUMN 2";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstCols.push_back(diCol);
	sCol = "COLUMN 3";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstCols.push_back(diCol);
	sCol = "COLUMN 4";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstCols.push_back(diCol);

}
bool createTableWithWrongColsList(HDrv* pDrv, const TestCfgItem* pTestCfg, 
								  Logger* pLog)
{
	//create table with COLHDR containing 40 chars
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with COLHDR"
		" containing 40 chars");
	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createWrongColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);


	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader,
		lstTblCreateAttr, lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}

	return true;
}
bool  createRowsListWithMoreElThanCols(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	
	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	
	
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
	lstTblCreateRows.push_back(diRow);	

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows, true))
	{
		return false;
	}
	return true;
}


bool createTableWithWrongRowsList(HDrv* pDrv, const TestCfgItem* pTestCfg,
								  Logger* pLog)
{
	//create table with rows list where C1 (element count in row) > C( column count ) 
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with rows list where C1 "
		"(element count in row is 5) > C( column count is 4) ");
	if(!createRowsListWithMoreElThanCols(pDrv, pTestCfg, pLog))
	{
		return false;
	}
	
	return true;
}


bool ctumwwc(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog)
{
	pLog->add(DiagL06,SCRIPT_DESC_BRIEF, "Scenario script %s started", 
		SCRIPT_DESC_BRIEF);   

	bool bRet = true;

	assert(pDrv != NULL);
	assert(pTestCfg != NULL);
	assert(pLog != NULL);
	
	//Create table with wrong TBLTYPE
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong TBLTYPE");
	bool bWrongTBLTYPE = createTableWithWrongTBLTYPE(pDrv, pTestCfg, pLog);
	if(!bWrongTBLTYPE)
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong TBLTYPE"
			      "failed");
	}
	//Create table with wrong TBLID
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong TBLID");
	bool bWrongTBLID = createTableWithWrongTBLID(pDrv, pTestCfg, pLog);
	if(!bWrongTBLID)
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong TBLID"
			      "failed");
	}
	//Create table with wrong TBLID
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong ATTRID");
	bool bWrongAttrID = createTableWithWrongATTRID(pDrv, pTestCfg, pLog);
	if(!bWrongAttrID)
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong ATTRID"
			      "failed");
	}

	//Create Table with wrong Columns list
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong columns list");
	bool bWrongColsList = createTableWithWrongColsList(pDrv, pTestCfg, pLog);
	if(!bWrongColsList)
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong columns"
			     "list failed");
	}
	/*
	//Create Table with wrong Columns list
	pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong rows list");
	bool bWrongRowsList = createTableWithWrongRowsList(pDrv, pTestCfg, pLog);
	if(!bWrongRowsList)
	{
		bRet = false;
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Create table with wrong rows list"
		          "failed");
	}
	*/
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



