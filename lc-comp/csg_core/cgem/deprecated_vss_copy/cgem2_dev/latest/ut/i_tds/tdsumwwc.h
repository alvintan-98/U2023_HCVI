#ifndef ctumwwc_h_included
#define ctumwwc_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ctumwwc.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/2/2007 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:   TDSUMWWC - Transfer Data Set, Use Messages With Wrong Content.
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

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "tdsutils.h"

bool sendOpenDataSetMessagesWithWrongContent(cgem::HDrv* pDrv, 
											 const cgem::TestCfgItem* pTestCfg, 
											 Logger* pLog);

bool openDataSetRequestWithWrongDSName(cgem::HDrv* pDrv, 
									   const cgem::TestCfgItem* pTestCfg, 
									   Logger* pLog);
bool openDataSetRequestWithWrongCkPnt(cgem::HDrv* pDrv, 
									   const cgem::TestCfgItem* pTestCfg, 
									   Logger* pLog);
bool openDataSetRequestWithWrongHandle(cgem::HDrv* pDrv, 
									   const cgem::TestCfgItem* pTestCfg, 
									   Logger* pLog);


bool createS13F3WithWrongDSName(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog, const std::string sDSName, 
								CDataItem& diSend);
bool createS13F3WithWrongCkPnt(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
							   Logger* pLog,const CDataItem& diCkPnt, 
							   CDataItem& diSend);
bool createS13F3WithWrongHandle(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
								Logger* pLog,const CDataItem& diHandle, 
								CDataItem& diSend);



bool  tdsumwwc(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog);

#endif // #ifndef ctumwwc_h_included
