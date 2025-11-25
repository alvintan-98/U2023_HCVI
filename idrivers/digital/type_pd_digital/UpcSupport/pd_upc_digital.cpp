//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//

// Module: pd_upc_digital.cpp
// Created: Dec 17, 2012
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include <iostream> 
#include "pd_upc_digital.h"
#include "PD_Pattern.h"

using namespace std;

pd_upc_digital::pd_upc_digital(): SACDigital(/*gwids*/true, /*pselids*/false, /*dirs*/false)
{
}
 
pd_upc_digital::~pd_upc_digital()
{
    PD_PatternManager::Clear();

    PD_PatternLVManager* lvManager = PD_PatternLVManager::Instance();
    delete lvManager;
}


int pd_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;
    PD_Pattern* pat = PD_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL)
        status = pat->SetupPatternTranslation();  // virtual func in TSPattern

    return status;
}

int pd_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    PD_Pattern* pat = PD_PatternManager::Instance()->GetPattern(pid);
    if ( pat != NULL )
    {
        status = pat->Translate();
    }
    return status;
}

void pd_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    PD_PatternManager::Instance()->DeletePattern(pid);
}


extern "C" 
{
    SACDigital *maker()
    {
        return new pd_upc_digital;
    }

    class pd_proxy
    {
        public:
            pd_proxy()
            {
                // register the maker with the factory
                SACDigRegistration["PD"] = maker;
            }
    };

    // our one instance of the proxy
    pd_proxy pd_p;
}







