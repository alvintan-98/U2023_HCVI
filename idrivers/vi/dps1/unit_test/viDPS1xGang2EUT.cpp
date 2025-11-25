/*************************************************************************\
* (c) Copyright 2016, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "unit_test/LtxEutMacros.h"

//-----------------------------------------------------------------------------
// PreSetup
//-----------------------------------------------------------------------------
bool PreSetup()
{
  return true;
}

bool PostSetup()
{
  return SetActiveAdapterboard("my_lb");
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viDPS1xLIB.utso", "viDPS1xGang2EUT.uno", PreSetup, PostSetup);
