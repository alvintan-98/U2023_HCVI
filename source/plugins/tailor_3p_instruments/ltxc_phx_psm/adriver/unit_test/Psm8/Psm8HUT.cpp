/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/PluginManager.h"
#include "unit_test/LtxHutMacros.h"

bool PreSetup()
{
  // Dynamically load all plugins including Psm adriver
  LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();
  return true;
}

LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_SETUP("Psm8.una", "Psm8Lib.utso", PreSetup);
