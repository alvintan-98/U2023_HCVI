//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: dmd_upc_digital.cpp
// Created: Apr 26, 2012
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include <iostream> 
#include "dmd_upc_digital.h"
#include "DMD_Pattern.h"

using namespace std;

dmd_upc_digital::
dmd_upc_digital(): SACDigital(true, false, false)
{
}
 
dmd_upc_digital::
~dmd_upc_digital()
{
    DMD_PatternManager::Clear();

    DMD_PatternLVManager* lvManager = DMD_PatternLVManager::Instance();
    delete lvManager;
}


int dmd_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;
    DMD_Pattern* pat = DMD_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL)
	status = pat->SetupPatternTranslation();  // virtual func in TSPattern

    return status;
}

int dmd_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    DMD_Pattern* pat = DMD_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL) {
	status = pat->Translate();
    }
    return status;
}


void dmd_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    DMD_PatternManager::Instance()->DeletePattern(pid);
}


extern "C" {
SACDigital *maker(){
   return new dmd_upc_digital;
}


class dmd_proxy {
public:
   dmd_proxy(){
      // register the maker with the factory
      SACDigRegistration["D96"] = maker;
   }
};

// our one instance of the proxy
dmd_proxy dmd_p;
}







