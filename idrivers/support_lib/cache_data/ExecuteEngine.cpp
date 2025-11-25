/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
#include "ExecuteEngine.h" // First include to assure compilation
#include "TestStatusList.h"

using namespace UTL;
using namespace LTXC;

//-----------------------------------------------------------------------------------
ExecuteEngine::ExecuteEngine(TestContext &t):
    _testContext(t), _hasReleased(false)
{
    std::cout<<"ExecuteEngine:instantiate:-----------------------------------------"<<std::endl;
}

ExecuteEngine::~ExecuteEngine()
{
    release();
}

//-----------------------------------------------------------------------------------
void ExecuteEngine::setup()
{
    _hasReleased = false; // Once setup is performed, release is needed.

    std::cout<<"ExecuteEngine:setup:-----------------------------------------------"<<std::endl;
    // ExecuteEngine setup is called in the after all block / instrument setups are performed.
    // This is where the system performs the final preparation for test-execution.
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // First: 
    //  Walk the testContext->hwStateTable items and do setup.
    //  These are system/instrument created and independent of the cacheData->HwState items. 
    for(auto &hwElem : _testContext._hwStateTable)
        for(auto hwState : hwElem.second) 
            hwState->setup(hwc); // setup hwState to the HW.
            
    // Second:
    // FIXME: Per hwStateIter need to build prioritized list of hwStateItems.
    //  Walk cacheData and testContext hwStates, accumulating into priorited list.

    for(auto const &cacheElem : _testContext._cacheDataTable)
        for(auto cache : cacheElem.second) 
            if (cache)
                for(auto hwState : cache->getHwStateTable()) 
                    hwState->finalSetup(hwc); // Re-arm for execution.

    // Third:
    //  Walk the testContext->hwStateTable items and do finalSetup.
    //  Walk hwStateboth the cacheData items to do finalSetup which re-arms for execution.
    for(auto const &hwElem : _testContext._hwStateTable)
        for(auto hwState : hwElem.second) 
            hwState->finalSetup(hwc); // Re-arm for execution.

    std::cout<<"ExecuteEngine:endOfSetup:-----------------------------------------"<<std::endl;
}

void ExecuteEngine::release()
{
    if (_hasReleased) return;
    _hasReleased = true;
    std::cout<<"ExecuteEngine:release:---------------------------------------------"<<std::endl;

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // Walk both the cacheTable and hwStateTable in reverse to do release in opposite order of setup.
    // Do HwStateTable first 
    for(auto vitr(_testContext._hwStateTable.rbegin()), vetr(_testContext._hwStateTable.rend()); vitr != vetr; ++vitr)
        for(int i(vitr->second.size()); --i >= 0; ) {
            IDriver::HwState *hwState(vitr->second[i]);
            if (hwState) 
                hwState->release(hwc); // Release any remaining setup;
        }

    // Then do CacheTable (again in reverse of setup).
    for(auto vitr(_testContext._cacheDataTable.rbegin()), vetr(_testContext._cacheDataTable.rend()); vitr != vetr; ++vitr)
        for(int ci(vitr->second.size()); --ci >= 0; ) { // Walk in reverse from back to front.
            IDriver::CacheData *cacheData(vitr->second[ci]);
            if (cacheData)
                for(int i(cacheData->getHwStateTable().size()); --i >= 0; ) { // Walk in reverse from back to front.
                    IDriver::HwState *hwState(cacheData->getHwStateTable()[i]);
                    if (hwState)
                        hwState->release(hwc); // Release any remaining setup;
                }
        }

    std::cout<<"ExecuteEngine:endOfRelease:-----------------------------------------"<<std::endl;
}

bool ExecuteEngine::getStatus(TestStatusList &tList) 
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // Walk both the cacheTable and hwStateTable for any testStatus updates.
    for(auto const &cacheElem : _testContext._cacheDataTable)
        for(auto cache : cacheElem.second) 
            if (cache)
                for(auto hwState : cache->getHwStateTable()) 
                    hwState->getTestStatus(hwc, tList);

    for(auto const &hwElem : _testContext._hwStateTable)
        for(auto hwState : hwElem.second) 
            hwState->getTestStatus(hwc, tList);

    return tList.hasError();
}

//---------------------------------------------------------------------------------------
// Tool control default to no re-execution.
bool ExecuteEngine::reExecute()
{
    return false;
}

bool ExecuteEngine::userExecution()
{
    return true;
}

//---------------------------------------------------------------------------------------
