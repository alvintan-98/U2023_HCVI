//-----------------------------------------------------------------------------
//
//  Workfile:       tdeutils.cpp
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TDE utility functions.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/2/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------
#include "cgem.h"
#include "tblsend.h"
#include "tblreq.h"
#include "tdeutils.h"

using namespace cgem;

void createAttrList(std::list<CDataItem>& lstAttr)
{
	std::string sAttrID, sAttrVal;
	SECS_U4 uiAttrVal;

	CDataItem diTblAttr;
	diTblAttr.SetFirstValue(SEMI_L, NULL, 2);
	sAttrID = "ATTRIB1_ASCII";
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

void createColsList(std::list<CDataItem>& lstCols)
{
	CDataItem diCol;
	std::string sCol;
	sCol = "COLUMN 1";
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

void createRowsList(std::list<CDataItem>& lstRows)
{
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
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 2;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "22";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "23";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "24";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 3;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "32";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "33";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "34";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);
}

void createNewRowsList(std::list<CDataItem>& lstRows)
{
	CDataItem diRow;
	SECS_U1 uiElem;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 4;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "42";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "43";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "44";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 5;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "52";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "53";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "54";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 4);
	uiElem = 6;
	diRow.SetNextValue(SEMI_U1, &uiElem, 1);
	sElem = "62";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "63";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	sElem = "64";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);
}

void createAppendedColsRowsList(std::list<CDataItem>& lstRows)
{
	CDataItem diRow;
	std::string sElem;

	diRow.SetFirstValue(SEMI_L, NULL, 1);
	sElem = "15";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 1);
	sElem = "25";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);

	diRow.SetFirstValue(SEMI_L, NULL, 1);
	sElem = "35";
	diRow.SetNextValue(SEMI_A, sElem.c_str(), sElem.length());
	lstRows.push_back(diRow);	
}

void createAppendedColsList(std::list<CDataItem>& lstCols)
{
	CDataItem diCol;
	std::string sCol;
	sCol = "COLUMN 5";
	diCol.SetFirstValue(SEMI_A, sCol.c_str(), sCol.length());
	lstCols.push_back(diCol);
}

bool compareTables(TableHeader tblCreateHeader, std::list<CDataItem> lstTblCreateAttr,
				   std::list<CDataItem>& lstTblCreateCols,	
				   std::list<CDataItem>& lstTblCreateRows,
				   TableHeader tblRcvHeader,
				   std::list<CDataItem> lstTblRcvAttr,
				   std::list<CDataItem>& lstTblRcvCols,	
				   std::list<CDataItem>& lstTblRcvRows)
{
	if((tblCreateHeader.m_sTblID  == tblRcvHeader.m_sTblID) &&
		(tblCreateHeader.m_sTblTyp == tblRcvHeader.m_sTblTyp) &&
		(lstTblCreateAttr == lstTblRcvAttr) &&
		(lstTblCreateCols == lstTblRcvCols) &&
		(lstTblCreateRows == lstTblRcvRows)) 
	{
		return true;
	}
	else
	{
		return false; 
	}

}

bool compareTables(TableParam& tblCreateParam, TableParam& tblRcvParam)
{
	if((tblCreateParam.tblHeader.m_sTblID  == tblRcvParam.tblHeader.m_sTblID) &&
		(tblCreateParam.tblHeader.m_sTblTyp == tblRcvParam.tblHeader.m_sTblTyp) &&
		(tblCreateParam.lstTblAttr == tblRcvParam.lstTblAttr) &&
		(tblCreateParam.lstTblCols == tblRcvParam.lstTblCols) &&
		(tblCreateParam.lstTblRows == tblRcvParam.lstTblRows)) 
	{
		return true;
	}
	else
	{
		return false; 
	}

}

bool deleteTable(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog,
				 const char* SCRIPT_DESC_BRIEF, bool bIgnoreTBLACK)
{
	bool bRet = true;
	//delete table
	TableHeader tblDelHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblDelAttr, lstTblDelCols, lstTblDelRows;

	createAttrList(lstTblDelAttr);
	createColsList(lstTblDelCols);

	bool bTblSend = tblsend(pDrv, pTestCfg, pLog, tblDelHeader, lstTblDelAttr, 
		lstTblDelCols, lstTblDelRows, bIgnoreTBLACK);
	if(!bTblSend)
	{
		bRet = false;
	}
	return bRet;
}


bool createTable(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog, 
				 const char* SCRIPT_DESC_BRIEF, bool bIgnoreTBLACK)
{
	TableHeader tblCreateHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);
	std::list<CDataItem> lstTblCreateAttr;
	createAttrList(lstTblCreateAttr);
	std::list<CDataItem> lstTblCreateCols;
	createColsList(lstTblCreateCols);
	std::list<CDataItem> lstTblCreateRows;
	createRowsList(lstTblCreateRows);

	if (!tblsend(pDrv, pTestCfg, pLog, tblCreateHeader, lstTblCreateAttr, 
		lstTblCreateCols, lstTblCreateRows, bIgnoreTBLACK))
	{
		return false;		
	}

	return true;
}

bool requestTable(HDrv* pDrv, const TestCfgItem* pTestCfg, Logger* pLog,
				  const char* SCRIPT_DESC_BRIEF, TableParam& tblRcvParam)
{
	TableHeader tblRcvHeader;
	TableHeader tblReqHeader(0, OBJSPEC, TBLTYPE, TBLID, 0);

	std::list<CDataItem> lstTblReqCols, lstTblReqRows;
	
	//reuqest table
	if(!tblreq(pDrv, pTestCfg, pLog, tblReqHeader, lstTblReqCols, 
		lstTblReqRows, tblRcvParam))
	{
		pLog->add(DiagL08, SCRIPT_DESC_BRIEF, "Table request failed");
		return false;
	}

	return true;
}