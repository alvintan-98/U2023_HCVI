////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "Device.hxx"
#include "shmem_struct.h"
#include "TestProg.hxx"
#include "unit_test/UTL_UnitTestUtilities.h"


namespace {
    bool SetBoard(int instance, const char* brd_name)
    {
        // make code think it's instance during execution
        tr_sp->instanceIndex = instance;
        auto* lbd = TR_FindSymbol(brd_name, EV_LOADBOARD);

        if (!lbd)
            return false;

        EV_CURTP->SetActiveLoadboard(lbd);
        return true;
    }
}
//-----------------------------------------------------------------------------
TEST(CheckSetAdapterAndResolve)
{
    SetUnitTestCheckAdvisory(true);

    tr_sp->instanceCount = 0;

    CHECK(SetBoard(-1, "NoInstanceNull"));

    // and now set an adapter WITH an InstanceMap to make sure 
    // we only get missing hw errors and no strangeness about instances
    CHECK(SetBoard(-1, "TwoInstanceFourSite"));

    // set instancing
    tr_sp->instanceCount = 4;

    CHECK(SetBoard(0, "FourInstanceNull"));

    // now switch through all the good boards on all instances
    CHECK(SetBoard(0, "FourInstanceAllGood_0"));
    CHECK(SetBoard(1, "FourInstanceAllGood_1"));
    CHECK(SetBoard(2, "FourInstanceAllGood_2"));
    CHECK(SetBoard(3, "FourInstanceAllGood_3"));

    // now go through missing hw (Only Inst 0 should complain)
    CHECK(SetBoard(0, "FourInstanceSite2MissingHW_0"));
    CHECK(SetBoard(1, "FourInstanceSite2MissingHW_1"));
    CHECK(SetBoard(2, "FourInstanceSite2MissingHW_2"));
    CHECK(SetBoard(3, "FourInstanceSite2MissingHW_3"));

    // one pin on another instance (Inst0 complain about extra; Inst1 missing HW)
    CHECK(SetBoard(0, "FourInstanceSite6PinOnInst0_0"));
    CHECK(SetBoard(1, "FourInstanceSite6PinOnInst0_1"));
    CHECK(SetBoard(2, "FourInstanceSite6PinOnInst0_2"));
    CHECK(SetBoard(3, "FourInstanceSite6PinOnInst0_3"));

    // whole site on another instance (Inst 0 missing HW; Inst3 has site HW, but not in InstMap)
    CHECK(SetBoard(0, "FourInstanceSite2OnInst3_0"));
    CHECK(SetBoard(1, "FourInstanceSite2OnInst3_1"));
    CHECK(SetBoard(2, "FourInstanceSite2OnInst3_2"));
    CHECK(SetBoard(3, "FourInstanceSite2OnInst3_3"));

    // try to reduce # instances (error)
    CHECK(SetBoard(0, "TwoInstanceNull"));
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL("Instance.uno")
