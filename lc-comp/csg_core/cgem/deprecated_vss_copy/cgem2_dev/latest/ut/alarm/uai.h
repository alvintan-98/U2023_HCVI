#ifndef uai_h_included
#define uai_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       uai.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        25/4/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    UAI-Upload Alarm Information.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           25/4/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000


#include "utils.h"

void createS5F5(const std::vector<SECS_U4>& vALID, CDataItem& diSend);
bool sendS5F5(cgem::HDrv* pDrv, Logger* pLog, const CDataItem& diSend, 
			  const std::vector<SECS_U4>& vALID);
bool validateMessage(const std::vector<SECS_U4>& vALID, 
					 const std::vector<SECS_U4>& vRcvALID,
					 std::vector<SECS_U4>& vMissingALID);
bool uai(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, 
           Logger* pLog, std::vector<SECS_U4> vALID) ;

#endif // #ifndef uai_h_included
