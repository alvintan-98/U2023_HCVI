#ifndef tblsend_h_included
#define tblsend_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       tblsend.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TBLSEND - Table Send.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/1/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include <list>
#include <string>
#include "tdeutils.h"

struct Attr
{
	SECS_U4 uiAttrID;
	CDataItem diAttrData;
};
typedef std::list<CDataItem> LISTDI;

void createS13F13(const TableHeader& tblHeader,
				  const std::list<CDataItem>& lstAttr, 
				  const std::list<CDataItem>& lstCols, 
				  const std::list<CDataItem>& lstRows,
				  CDataItem& diSend);
bool sendS13F13(cgem::HDrv* pDrv, Logger* pLog, 
				const CDataItem& diSend, 
				bool bIgnoreTBLACK);
void processS13F14(CDataItem* pMsgRecv, SECS_U1& TBLACK, 
				   std::list<std::pair<SECS_U4, std::string > >& lstErr);
bool tblsend(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			 Logger* pLog, const TableHeader& tblHeader, 
			 const std::list<CDataItem>& lstAttr, 
			 const std::list<CDataItem>& lstCols, 
			 const std::list<CDataItem>& lstRows,
			 bool bIgnoreTBLACK = false);
#endif // #ifndef tblsend_h_included
