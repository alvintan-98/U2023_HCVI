//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//

// Module: mp_upc_digital.cpp
// Created: Apr 3, 2013
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include "mp_upc_digital.h"
#include "support_lib/mp_digital/pattern_support/MP_Pattern.h"

using namespace std;

mp_upc_digital::mp_upc_digital(): SACDigital(false, false, true)
{
}
 
mp_upc_digital::~mp_upc_digital()
{
    MP_PatternManager::Clear();

    MP_PatternLVManager* lvManager = MP_PatternLVManager::Instance();
    delete lvManager;
}


int mp_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;

    MP_Pattern* pat = MP_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL)
        status = pat->SetupPatternTranslation();  // virtual func in TSPattern
    return status;
}

int mp_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    MP_Pattern* pat = MP_PatternManager::Instance()->GetPattern(pid);
    if ( pat != NULL )
    {
        status = pat->Translate();
    }
    return status;
}

void mp_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    MP_PatternManager::Instance()->DeletePattern(pid);
}

extern "C" 
{
    SACDigital *maker()
    {
        return new mp_upc_digital;
    }

    class mp_proxy
    {
        public:
            mp_proxy()
            {
                // register the maker with the factory
                SACDigRegistration["MP"] = maker;
            }
    };

    // our one instance of the proxy
    mp_proxy mp_p;
}




