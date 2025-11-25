#ifndef sec_h_included
#define sec_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       sec.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        16/3/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SEC-Set Equipment Constants.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           16/3/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include<map>

typedef std::map<SECS_U4,SECS_U4> mapU4toU4;
typedef std::map<SECS_U4,CDataItem> mapU4toDataItem;

bool sec(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		   const std::list<std::pair<SECS_U4, CDataItem> >& lstVals, 
		   unsigned int uiDelay);
bool requestConstats(cgem::HDrv* pDrv,Logger* pLog,
					 const std::list<std::pair<SECS_U4, CDataItem> >& lstVals);
void createS2F15(const std::list<std::pair<SECS_U4, CDataItem> >& lstVals, 
				 CDataItem& diMsgContent)
				 throw(SECSError::SECS_error);
bool sendS2F15(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			   bool bExpectPass = true);
void createS2F13(cgem::HDrv* pDrv, Logger* pLog, const std::list<SECS_U4>& lECID,
				 const std::list<SECS_U4>& lECV, CDataItem& diSend);
bool sendS2F13(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend,
			   std::list<SECS_U4>& lstECVRecv);
bool sec(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		 mapU4toU4 mapECIDtoECV,unsigned int uiDelay);
bool requestConstats(cgem::HDrv* pDrv, Logger* pLog,
					 const std::list<SECS_U4>& lECID,
					 const std::list<SECS_U4>& lECV);
void createS2F15(mapU4toU4& mapECIDtoECV, std::list<SECS_U4>& lECID,
				 std::list<SECS_U4>& lECV, CDataItem& diSendData) 
				 throw(SECSError::SECS_error);

#endif // #ifndef sec_h_included
