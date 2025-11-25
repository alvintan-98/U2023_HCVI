/*************************************************************************\
* (c) Copyright 2014-2014, LTX-Credence Corporation                       *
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
//  using_sim = LTXC::Core::TesterBusIf().isSimMode();
  return true;
}

bool PostSetup()
{
	if (SetActiveAdapterboard("my_lb"))
		return true;
	return false;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("viPD2xLIB.utso", "viPD2xEUT.uno", PreSetup, PostSetup);
