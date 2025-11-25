/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "unit_test/LtxEutMacros.h"

bool PreSetup()
{
  return true;
}

bool PostSetup()
{
  UnitTestSetupObjects setupObjects("my_lb"); // load adapter board
  SetUnitTestCheckAdvisory(true);
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("tailorCliponLIB.utso", "tailorCliponEUT.uno", PreSetup, PostSetup);
