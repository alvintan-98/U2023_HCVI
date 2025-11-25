/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include "dev/PluginManager.h"
#include "unit_test/LtxEutMacros.h"

bool PostSetup()
{
  // Dynamically load all plugins including ucst adriver
  LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();

  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_POST_SETUP("AppsLibExampleLib.utso", "AppsLibExample.una", PostSetup);
