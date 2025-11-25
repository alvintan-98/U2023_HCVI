/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "unit_test/LtxEutMacros.h"
//#include "core/testerbus/manager/TesterBusIf.h"

bool PreSetup()
{
  return true;
}

bool PostSetup()
{
//   char const *const loadboard((!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX")) ? "lb_dual_dmdx" : "lb_dual_xs");
//   SharedMemory::lock shmLock; // get semaphore to access shared memory
//   return SetActiveAdapterboard(loadboard);
//  return SetActiveAdapterboard("lb_dual");
  return true;
}

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("rfDiagReddragonLibEUT.utso", "rfDiagReddragonEUT_dual.uno", PreSetup, PostSetup);
