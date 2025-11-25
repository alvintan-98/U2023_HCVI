////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) COHU Inc  2020
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//

#include <RunTimeData.hxx>
#include "plugins/include/dev/PluginManager.h"
#include <unit_test/LtxEutMacros.h>
#include "map"
#include "vector"
#include <stdexcept>

using namespace std;

extern bool allowEnvFileLoadFailures;
// ***************************************************************************** 

bool SetupForTests()
{
    UTL_RESOURCE_MANAGER *RM = UTL_RESOURCE_MANAGER::instance();
    {
        SharedMemory::lock shmLock;
        EV_CURTP -> SetIFModes(EVP_3RD_PARTY_MODE, EVP_3RD_PARTY_MODE);
        Loadboard* lb = (Loadboard *)TR_FindSymbol("ProgramAdpaterBoard_4Site", EV_LOADBOARD);
        if (lb != NULL)
            EV_CURTP->SetActiveLoadboard(( BaseSymbol* )lb );

        EVO_PatSetup::CheckAndBindPatterns(TRUE);
//        SetUnitTestCheckAdvisory(true);
        allowEnvFileLoadFailures = true;
    }

    return true;
}

bool ReadyPlugins()
{
    LTXC::RunTime::PluginManager::GetInstance()->LoadPlugins();
    return true;
}

// *****************************************************************************

LOAD_OBJECT_RUN_UTSO_WITH_PRE_AND_POST_SETUP("ModDemodTestLib.utso", "ModDemodSUT.una", SetupForTests, ReadyPlugins);
