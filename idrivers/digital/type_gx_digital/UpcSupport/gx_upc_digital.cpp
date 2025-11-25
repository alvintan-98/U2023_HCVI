//
// Copyright (C) Trillium A Division of LTX 2012
//               ALL RIGHTS RESERVED
//

// Module: gx_upc_digital.cpp
// Created: Dec 17, 2012
// Description:
//
//   This file contains methods used by PatternCompile when UTLModelInterace
//   calls are made.  The Compiler will call these methods for each digital type.
//   during the pattern compile.


#include <iostream> 
#include "gx_upc_digital.h"
#include "GX_Pattern.h"

using namespace std;

gx_upc_digital::gx_upc_digital(): SACDigital(/*gwids*/true, /*pselids*/true, /*dirs*/false)
{
}
 
gx_upc_digital::~gx_upc_digital()
{
    GX_PatternManager::Clear();

    GX_PatternLVManager* lvManager = GX_PatternLVManager::Instance();
    delete lvManager;
}


int gx_upc_digital::
SAC_SetupTranslation(unsigned int pid)
{
    int status = -1;
    GX_Pattern* pat = GX_PatternManager::Instance()->GetPattern(pid);
    if (pat != NULL)
        status = pat->SetupPatternTranslation();  // virtual func in TSPattern

    return status;
}

int gx_upc_digital::
SAC_Translate(unsigned int pid)
{
    int status = -1;
    GX_Pattern* pat = GX_PatternManager::Instance()->GetPattern(pid);
    if ( pat != NULL )
    {
        status = pat->Translate();
    }
    return status;
}

void gx_upc_digital::
SAC_DestructPattern(unsigned int pid)
{
    GX_PatternManager::Instance()->DeletePattern(pid);
}


extern "C" 
{
    SACDigital *maker()
    {
        return new gx_upc_digital;
    }

    class gx_proxy
    {
        public:
            gx_proxy()
            {
                // register the maker with the factory
                SACDigRegistration["GX"] = maker;
            }
    };

    // our one instance of the proxy
    gx_proxy gx_p;
}







