/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once
#include "UTLProperty.h"
#include <string>

// @cond INTERNAL
const static  char *SYSTEM_DMD_NAME   = "dmd_system";
const static  char *SYSTEM_X_NAME     = "system_x";
const static  char *SYSTEM_PHX_NAME   = "system_phx";

struct UTLResMapStruct: public UTL_GENERIC_STRUCT {
	UTLResMapStruct(const utl_IPinML& pins, const std::string &adptName)
                       : Pins(pins), AdapterName(adptName) {}
	const utl_IPinML& Pins;
  	const std::string & AdapterName;	
};
// @endcond
