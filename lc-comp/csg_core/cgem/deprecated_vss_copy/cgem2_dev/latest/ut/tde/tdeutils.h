#ifndef tdeutils_h_included
#define tdeutils_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       tdeutils.h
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

const char OBJSPEC[] = "OBJSPEC";
const char TBLTYPE[] = "TBLTYPE";
const char TBLID[] = "TBLID";
struct TableHeader
{
	TableHeader()
		: m_uiDataID(0)
		, m_uiTblCmd(0)
	{
	};
	TableHeader(SECS_U4 uiDataID, std::string sObjSpec, 
		std::string sTblTyp, std::string sTblID, 
		SECS_U1 uiTblCmd)
		: m_uiDataID(uiDataID)
		, m_sObjSpec(sObjSpec)
		, m_sTblTyp(sTblTyp)
		, m_sTblID(sTblID)
		, m_uiTblCmd(uiTblCmd)
	{
	};

	~TableHeader()
	{
	}

	SECS_U4 m_uiDataID;
	std::string m_sObjSpec;
	std::string m_sTblTyp;
	std::string m_sTblID;
	SECS_U1 m_uiTblCmd;	
};

struct TableParam
{
	TableHeader tblHeader;
	std::list<CDataItem> lstTblAttr;
	std::list<CDataItem> lstTblCols;
	std::list<CDataItem> lstTblRows;
};


//arams script functions
void createAttrList(std::list<CDataItem>& lstAttr);
void createColsList(std::list<CDataItem>& lstCols);
void createRowsList(std::list<CDataItem>& lstRows);
void createNewRowsList(std::list<CDataItem>& lstRows);
void createAppendedColsRowsList(std::list<CDataItem>& lstRows);
void createAppendedColsList(std::list<CDataItem>& lstCols);

bool compareTables(TableHeader tblCreateHeader, 
				   std::list<CDataItem> lstTblCreateAttr,
				   std::list<CDataItem>& lstTblCreateCols,	
				   std::list<CDataItem>& lstTblCreateRows,
				   TableHeader tblRcvHeader, std::list<CDataItem> lstTblRcvAttr,
				   std::list<CDataItem>& lstTblRcvCols,	
				   std::list<CDataItem>& lstTblRcvRows);
bool compareTables(TableParam& tblCreateParam, TableParam& tblRcvParam);
bool deleteTable(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog,
				 const char* SCRIPT_DESC_BRIEF, bool bIgnoreTBLACK = false);
bool createTable(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				 Logger* pLog,
				 const char* SCRIPT_DESC_BRIEF,	bool bIgnoreTBLACK= false);
bool requestTable(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				  Logger* pLog,
				  const char* SCRIPT_DESC_BRIEF, TableParam& tblRcvParam);

#endif // #ifndef tdeutils_h_included

