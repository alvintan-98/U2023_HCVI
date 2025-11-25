/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "TestStatusList.h" // First include to assure compilation
#include "testerbus/hwaccess/HWContext.h"

using namespace UTL;
using namespace LTXC;

//-----------------------------------------------------------------------------
TestStatusList::TestStatusList()
{
}

TestStatusList::~TestStatusList()
{
}

TestStatusList::TestStatusList(const TestStatusList &rhs)
{
}

TestStatusList &TestStatusList::operator=(const TestStatusList &rhs)
{
    if (this != &rhs) {
    }
    return *this;
}

bool TestStatusList::hasError() 
{
    return false;
}
