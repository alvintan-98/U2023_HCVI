////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
#include "unit_test/LtxSutMacros.h"
#include "Device.hxx"
#include "TestProg.hxx"

//
// This test will attempt to execute a loadboard against an empty unison config.
// The execution will fail, trigging the automatic generation of a unison config file for that loadboard
// Then the test will execute a separate unit test against the generated unison config file
// The other test will attempt to load and execute the same loadboard, which should pass.
// Then this test will clean up and advance to the next loadboard.
TEST(UnisonConfigGen)
{
    Loadboard::unitTestEnableUnisonConfigGen = true;
    std::vector<BaseSymbol*> testLoadboards = EV_GetObjectPtrVector (EV_LOADBOARD);
    // clean up lingering unison_config files
    system ("rm -f unison_config_for_adapterboard_*");
    for (auto testLoadboardsIter = testLoadboards.begin(); testLoadboardsIter != testLoadboards.end(); testLoadboardsIter++)
    {
        Loadboard *lbd = static_cast<Loadboard *>(*testLoadboardsIter);
        CHECK_ABORT_FAIL(lbd);
        // don't test against the empty loadboard
        if (!strcmp(lbd->GetName(), "NullLoadboard"))
            continue;

        cout << "Testing against loadboard: " << lbd->GetName() << endl;
        EV_CURTP->SetChangeFlags(EVG_LB_NEEDS_RESOLVE);
        CHECK(!lbd->Execute());               // to ResolveAndLoad
        //
        // Save the original unison config file.
        system("mv unison_config unison_config.orig");
        // Copy the generated file to unison_config
        string newUnisonConfigFile = "unison_config_for_adapterboard_";
        newUnisonConfigFile += lbd->GetName();
        string cmd = "cp " + newUnisonConfigFile + " unison_config";
        system(cmd.c_str());
        // Invoke the other unit test, which will identify the loadboard to execute and then execute it
        system("UnisonConfigGenSUTImpl.ut");
        // restore the original unison config for the next test
        system("mv -f unison_config.orig unison_config");
        // remove the generated unison_config file
        cmd = "mv " + newUnisonConfigFile + " tested." + newUnisonConfigFile;
        //        cmd = "rm " + newUnisonConfigFile;
        system(cmd.c_str());
    }
}

bool PreSetup()
{
    return true;
}

//-----------------------------------------------------------------------------
bool PostSetup()
{
  SetUnitTestCheckAdvisory(true); // enable warning messages

  return (true);
}

//-----------------------------------------------------------------------------
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("UnisonConfigGenSUT.uno", PreSetup, PostSetup)
