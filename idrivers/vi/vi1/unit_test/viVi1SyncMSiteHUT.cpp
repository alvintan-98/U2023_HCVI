/*************************************************************************\
* (c) Copyright 2017-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////
//
// Author:      David Lam
// Module:      viVi1SyncMSiteHUT.cpp
//
// Description:
//      Hardware unit test for testing VI1x SyncRef operations.
//      Ported from viVis16SyncMSiteHUT.cpp.
//
////////////////////////////////////////////////////////////////////////////////

#include "unit_test/LtxHutMacros.h"

bool PreSetupPattern()
{
  return CompilePatterns("viVi1SyncMSiteHUT.una","D96");
}


LOAD_RUN_APPLICATION_WITH_PRE_SETUP( "viVi1SyncMSiteHUT.una", PreSetupPattern);
