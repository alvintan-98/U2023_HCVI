#ifndef tblreq_h_included
#define tblreq_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       tblreq.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/1/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    TBLREQ-Table Request.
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


#include "tdeutils.h"
#include <list>

void createS13F15(TableHeader tblReqHeader, 
				  const std::list<CDataItem>& lstReqCols, 
				  const std::list<CDataItem>& lstReqRows,
				  CDataItem& diSend);
bool sendS13F15(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
				TableHeader& tblRcvHeader,  std::list<CDataItem>& lstRcvAttr,
				std::list<CDataItem>& lstRcvCols,
				std::list<CDataItem>& lstRcvRows);

void processS13F16(CDataItem* pMsgRecv, SECS_U1& TBLACK, 
				   TableHeader& tblRcvHeader,  
				   std::list<CDataItem>& lstRcvAttr,
				   std::list<CDataItem>& lstRcvCols, 
				   std::list<CDataItem>& lstRcvRows);

bool tblreq(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
			TableHeader tblReqHeader, 
			const std::list<CDataItem>& lstReqCols, 
			const std::list<CDataItem>& lstReqRows,
			TableParam& tblRcvParam);


#endif // #ifndef tblreq_h_included
