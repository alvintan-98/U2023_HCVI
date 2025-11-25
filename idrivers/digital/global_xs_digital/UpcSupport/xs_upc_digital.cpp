//
// Copyright (C) Trillium A Division of LTX 2000
//               ALL RIGHTS RESERVED
//
// Author: Gary Tellgren
// Module: SACDigital.h
// Created: Apr 26, 2012
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include <iostream> 
#include "xs_upc_digital.h"
#include "XS_Pattern.h"

using namespace std;

xs_upc_digital::
xs_upc_digital():SACDigital(false, false, false)
{
}
 
xs_upc_digital::
~xs_upc_digital()
{
    XS_PatternManager::Clear();

    XS_PatternLVManager* lvManager = XS_PatternLVManager::Instance();
    delete lvManager;
}


int xs_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;
    XS_Pattern* pat = XS_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL) {
	status = pat->SetupPatternTranslation();  // virtual func in TSPattern
    }
    return status;
}
 

int xs_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    XS_Pattern* pat = XS_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL) {
	status = pat->Translate();
    }
    return status;
}

void xs_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    XS_PatternManager::Instance()->DeletePattern(pid);
}


extern "C" {
SACDigital *maker(){
   return new xs_upc_digital;
}


class xs_proxy {
public:
   xs_proxy(){
      // register the maker with the factory
      SACDigRegistration["FX"] = maker;
   }
};

// our one instance of the proxy
xs_proxy xs_p;
}







