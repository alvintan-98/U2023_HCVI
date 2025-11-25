//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//

// Module: hsi_upc_digital.cpp
// Created: Dec 17, 2012
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include <iostream> 
#include "hsi_upc_digital.h"
#include "HSI_Pattern.h"

using namespace std;

hsi_upc_digital::hsi_upc_digital(): SACDigital(/*gwids*/true, /*pselids*/true, /*dirs*/false)
{
}
 
hsi_upc_digital::~hsi_upc_digital()
{
    HSI_PatternManager::Clear();

    HSI_PatternLVManager* lvManager = HSI_PatternLVManager::Instance();
    delete lvManager;
}


int hsi_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;
    HSI_Pattern* pat = HSI_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL)
        status = pat->SetupPatternTranslation();  // virtual func in TSPattern

    return status;
}

int hsi_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    HSI_Pattern* pat = HSI_PatternManager::Instance()->GetPattern(pid);
    if ( pat != NULL )
    {
        status = pat->Translate();
    }
    return status;
}

void hsi_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    HSI_PatternManager::Instance()->DeletePattern(pid);
}


extern "C" 
{
    SACDigital *maker()
    {
        return new hsi_upc_digital;
    }

    class hsi_proxy
    {
        public:
            hsi_proxy()
            {
                // register the maker with the factory
                SACDigRegistration["HSI"] = maker;
            }
    };

    // our one instance of the proxy
    hsi_proxy hsi_p;
}







