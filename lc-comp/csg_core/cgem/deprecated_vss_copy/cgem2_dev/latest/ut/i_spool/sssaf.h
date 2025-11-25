#ifndef sssaf_h_included
#define sssaf_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       sssaf.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/2/2006 (dd/mm/yyyy)
//
//  Author:         Astghik Barseghyan
//
//  Description:    SSSAF-Set Spooling Streams and Functions .
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/2/2006
//  Author:         Astghik Barseghyan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "utils.h"
#include<list>
#include<vector>


typedef std::vector<SECS_U1> vU1;
typedef struct
{
	SECS_U1 m_S;
	vU1  m_vF;
} SF;
typedef std::list<SF> lSF;

bool sssaf(cgem::HDrv* pDrv, const cgem::TestCfgItem* pTestCfg, Logger* pLog, 
		   lSF lstSF);

#endif // #ifndef sssaf_h_included
