/************************************************************************************************************************************/
/*  (c) Copyright 2014, LTX-Credence Corporation.                                                                                              */
/*  This computer program includes Confidential, Proprietary Information and is a trade secret of LTX-Credence.          */
/*  You are free to use this example code in your own programs however you wish.  This code must not be disclosed  */
/*  outside your company unless with other LTX-Credence customers for legitimate business or educational purposes. */  
/*  All Rights Reserved.                                                                                                                                    */
/************************************************************************************************************************************/

#include <unit_test/LtxHutMacros.h>
#include <stdlib.h>
#include <cstdio>

static char *prevAddonPath;

bool PreSetup()
{
  return true;
}

bool Cleanup()
{
  return true;
}




LOAD_RUN_APPLICATION_WITH_UTSO_WITH_PRE_AND_POST_SETUP("AppsLibExample.una", "AppsLibExampleLib.utso", PreSetup, Cleanup);
