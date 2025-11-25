/*************************************************************************\
* (c) Copyright 2015-2017, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "plugins/include/dev/PluginManager.h"
#include "unit_test/LtxEutMacros.h"

bool PreSetup()
{
  return CompilePatterns("UcstEUT.una", "GX");
}

bool PreLoad()
{
  // Dynamically load all plugins including ucst adriver
  LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_SETUP_AND_PRE_LOAD("UcstEUTLib.utso","UcstEUT.una", PreSetup, PreLoad);
