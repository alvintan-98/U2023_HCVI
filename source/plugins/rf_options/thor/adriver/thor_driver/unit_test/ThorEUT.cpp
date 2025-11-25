/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "dev/PluginManager.h"
#include "unit_test/LtxEutMacros.h"

bool PreLoad()
{
  // Dynamically load all plugins including Psm adriver
  LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_LOAD("ThorLib.utso","Thor.uno", PreLoad);
