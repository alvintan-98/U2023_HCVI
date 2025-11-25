#ifndef eidsur_h_included
#define eidsur_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       eidsur.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    EIDSUR - Equipment Initiated Data Set Upload Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"

bool waitForS13F1(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg,
				  Logger* pLog, char* pszDSName, 			 				  
				  MultiCustomProc& custProc, MultiLockParam& lockParam);
void onS13F1(const cgem::TestCfgItem* pTestCfg, 
			 const CDataItem* pMsgRecv, 
			 CDataItem& diSendData,
			 char* pszDSName);

bool eidsur(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
			Logger* pLog, unsigned long ulWaitS13F3,
			char* tchUploadFilePath,
			MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef eidsur_h_included
