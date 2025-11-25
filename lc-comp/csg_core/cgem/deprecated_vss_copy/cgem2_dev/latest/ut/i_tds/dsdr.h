#ifndef dsdr_h_included
#define dsdr_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       dsdr.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/4/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    DSDR - Data Set Download Request.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/4/2007
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "tdsutils.h"

typedef std::map<SECS_U4, cgem::DataSet> U4ToDS;



//wait functions
bool waitForS13F3(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
				  Logger* pLog, 
				 MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForS13F5(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg,
				  Logger* pLog,		 
				  MultiCustomProc& custProc, MultiLockParam& lockParam);
bool waitForS13F7(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg,
				  Logger* pLog,
				  MultiCustomProc& custProc, MultiLockParam& lockParam);



//message handlers
SECS_B onS13F3(const cgem::TestCfgItem* pTestCfg,
				const CDataItem* pMsgRecv, CDataItem& diSendData);

SECS_B onS13F5(const cgem::TestCfgItem* pTestCfg, 
				  const CDataItem* pMsgRecv, CDataItem& diSendData);

//data set functions
void  openDS(const cgem::TestCfgItem* pTestCfg,
			 cgem::DataSet& dsParam,
			 SECS_B& ACKC13); 
void readDS(cgem::DataSet& dsParam, SECS_U4 uiReadLn, SECS_B* pFileBuf, 
			SECS_U4& uiBufSize,
			SECS_B& ACKC13) ;
void closeDS(SECS_U4 uiHandle, 
			 SECS_B& ACKC13); 



bool dsdr(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog,
		   MultiCustomProc& custProc, MultiLockParam& lockParam);


#endif // #ifndef dsdr_h_included
