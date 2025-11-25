/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "BusConfigList.h"
using namespace LTXC;
using namespace LTXC::ExtItf;

bool LTXC::ExtItf::configItemCmp(const configItem first, const configItem second) {
    return first.setting.compare(second.setting) <= 0;
}
