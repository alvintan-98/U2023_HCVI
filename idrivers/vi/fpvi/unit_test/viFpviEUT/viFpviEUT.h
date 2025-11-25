#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/

#include "../viFpviUT.h" // shared by EUT and HUT
#include "unit_test/UnitTestDebug.h"

namespace {
  /* verbose levels:
     0 - test names
     1 - subtest names + all of above
     4 - all calls + all of above
  */
using namespace LTXC::UT_DEBUG;
}

#undef PrintTestName // use local newer one taking in bool
#define PrintTestName(doNotSkipFlag) \
  LTXC::UT_DEBUG::PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
  if (!prologueEpilogue.mEnabled) return;
