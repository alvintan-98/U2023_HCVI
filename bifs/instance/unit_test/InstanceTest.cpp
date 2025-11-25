// ****************************** Unison ***************************************
// InstanceTest.cpp
// Unit test code for Instance APIs
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h> // global definitions
#include <sstream>
#include <thread>
#include <unit_test/LtxSutMacros.h>
#include "UTL_ModelInterface.h"

using namespace LTXC;
using namespace std;
bool UnitTestCheckSemaphore(OwnershipResource resource);

// Test Plan
// Test that we can grab two resources at once
// Test grabbing two resources and then grabbing a third resource separately (same thread)
// Test grabbing a resource and then trying to grab the same resource from a different thread, make sure it waits
// Test grabbing resources from two different threads (manual test from different processes)
// Test grabbing a resource and then fault with an exception and make sure the mutex is released
// Test grabbing a resource and then SIGINT the thread and make sure the mutex is release
// Test grabbing a resource and SIGKILL the thread (manual test from different processes)
// Test that the UTL_ModelInterface flags are getting set correctly

// *****************************************************************************

// Test that we can grab one resource and that while we have it the mutex is held
TEST(SimpleGetResource) {
    {
        UTL::OwnershipContext gpibContext(OwnershipResourceGPIB);

        // make sure we cannot get the semaphore
        CHECK(UnitTestCheckSemaphore(OwnershipResource::GPIB) == false);

        // test that the model interface flags are set correctly
        CHECK(UTL_HaveOwnership(OwnershipResource::GPIB));
        CHECK(UTL_HaveOwnership(OwnershipResource::SDUPower) == false);
        CHECK(UTL_HaveOwnership(OwnershipResource::DUTBus) == false);
    }
    // test that we can now get the semaphore
    CHECK(UnitTestCheckSemaphore(OwnershipResource::GPIB));
    // test that the model interface flag got reset
    CHECK(UTL_HaveOwnership(OwnershipResource::GPIB) == false);
}



//==============================================================================
//   Support
//==============================================================================
bool Setup() 
{
    setenv("LTX_TESTER", "my_tester", 1);
    if (!tr_sp)
        return false;

    tr_sp->instanceCount = 2;
    tr_sp->instanceIndex = 1;

    return true; 
}

SIMPLE_RUN_ALL_WITH_SETUP(Setup);
