#include <unit_test/LtxSutMacros.h>
#include <boost/filesystem.hpp>
#include <iostream>
#include "utils.h"
#include "TestProg.hxx"
#include "UTL_UTest.h"
#include "UTL_LimitTable.h"
#include "PrivacyEnum.h"
#include "DerivedPrivacy.h"

using namespace std;

extern const char* EV_Name_ev_action(int action);

namespace {
    const char* loadfile = "/vobs/release/share/unit_test/Programs/Good/TestProgramA/Program/TestProg.una";

    void checkLimitStructs(BaseSymbol* obj, stgcore::Privacy privacy, int line, int exclude = 0)
    {
        IMPORT_UT_CONTEXT();

        UTL_LimitTable* limitTbl = static_cast<UTL_LimitTable*>(obj);
        int             numGrps  = limitTbl->GetNumGroups();
        for (int gIdx = 0; gIdx < numGrps; ++gIdx)
        {
            LimitTableGroup* grp = limitTbl->GetGroup(gIdx);
            if (!grp)
                continue;

            int num = grp->GetNumLimits();
            for (int idx = 0; idx < num; ++idx)
            {
                UTL_LimitStruct* limit = grp->GetLimit(idx);
                if (!limit || (exclude > 0 && limit->GetTestNumber() == exclude))
                    continue;

                auto lprivacy = limit->GetDerivedPrivacy();
                bool check    = (lprivacy == privacy);
                CHECK(check);
                if (!check)
                    cout << "Failed line " << line << " " << obj->GetFullName() << " LimitStruct: " << limit->GetTestNumber() << " privacy=" << stgcore::to_string(lprivacy) << endl;
            }
        }
    }

    bool checkTrail(std::vector<const char*> trail, vector<string>& expected)
    {
        IMPORT_UT_CONTEXT();

        bool good     = true;
        int  numTrail = trail.size();
        CHECK_EQUAL(expected.size(), numTrail);
        if (expected.size() != numTrail)
        {
            good = false;
            if (numTrail > expected.size())
                numTrail = expected.size();
        }

        int idx = 0;
        for (auto objName : trail)
        {
            if (idx == 0 && expected[0].empty())
                CHECK_EQUAL("Default Policy", objName);
            else
                CHECK_EQUAL(expected[idx], objName);
            if (++idx == numTrail)
                break;
        }
        return good;
    }

    void checkTrail(BaseSymbol* obj, vector<string>& expected)
    {
        IMPORT_UT_CONTEXT();

        bool good = (obj->GetDerivedPrivacy() == stgcore::Privacy::Private);
        CHECK(good);
        if (!checkTrail(obj->GetDerivedPrivacyTrail(), expected) || !good)
            cout << "Failed: " << obj->GetFullName() << endl;
    }

    void checkTrailPublic(BaseSymbol* obj, vector<string>& expected)
    {
        IMPORT_UT_CONTEXT();

        bool good = (obj->GetDerivedPrivacy() == stgcore::Privacy::Public);
        CHECK(good);
        if (!checkTrail(obj->GetDerivedPrivacyTrail(), expected) || !good)
        {
            cout << "Failed: " << obj->GetFullName() << endl;
            auto v = obj->GetDerivedPrivacyTrail();
            for (auto item : v)
            {
                std::cout << "    " << item << std::endl;
            }
        }
    }

    map<string, BaseSymbol*> privates;

    void checkTrail(const string& name, vector<string>& expected)
    {
        IMPORT_UT_CONTEXT();

        auto        itr = privates.find(name);
        BaseSymbol* obj = (itr != privates.end() ? itr->second : 0);
        CHECK(obj);
        if (!obj)
        {
            cout << "Failed to find private " << name << endl;
            return;
        }
        checkTrail(obj, expected);
    }
}

TEST(SubFlow)
{
    cout << "calculating derived privacy" << endl;

    BaseSymbol* sub     = TR_FindSymbol("SubFlow_FC_CHAIN_TEST", EV_SHARED_SUBFLOW);
    BaseSymbol* node    = TR_FindSymbol("Sub1_FlowNode2", EV_SHARED_FLOWNODE);
    BaseSymbol* testGrp = TR_FindSymbol("Sub1_TestGroup2", EV_TESTGROUP);
    BaseSymbol* psetup  = TR_FindSymbol("PSetupEverythingIsSameInOther_AB", EV_PAT_SETUP);
    CHECK(sub);
    CHECK(node);
    CHECK(testGrp);
    CHECK(psetup);

    // change privacy of some objects and calculte the derived
    sub->SetUserPrivacy(stgcore::Privacy::Public);
    node->SetUserPrivacy(stgcore::Privacy::Public);
    testGrp->SetUserPrivacy(stgcore::Privacy::Public);
    psetup->SetUserPrivacy(stgcore::Privacy::Public);
    UTL::CalculateDerivedPrivacy();

    CHECK_EQUAL(EV_CURTP->GetHasPrivatePrivacy(), 1);

    set<string> expected1 {"PSetupNonExistingInOther_B",
                           psetup->GetName(), // by namespace even if user privacy is public
                           "dummy_wftable_00",
                           "WaveformTableEverythingIsSameInOther_AB",
                           "InheritedStuff", // by inherit
                           "TGLevelSpec",
                           "TGTimingSpec",
                           "TGLevelMask",
                           "TGTimingMask",
                           "Pat_04",
                           "Pat_03",
                           "Pat_10",
                           "Pat_01",
                           "SubFlow_Derived1__0",
                           "SubFlow_Derived1",
                           "Sub1_TestGroup1__0",
                           "Sub1_TestGroup1",
                           "Sub1_FlowNode1__0",
                           "Sub1_FlowNode1",
                           "Sub1_SubFlowNode2__0",
                           "Sub1_SubFlowNode2",
                           "Sub1_TestGroup1_Block1_Setup", // autogenerated name for entry setup
                           "SpecEverythingIsSameInOther_AB", // all specs by private testgroup
                           "SpecNonExistingInOther_B",
                           "LevelSpec",
                           "TimingSpec",
                           "emptySpec",
                           "specEmptySubObjects",
                           "ACTimingSpec",
                           "specGlobal",
                           "MaskEverythingIsSameInOther_AB", // by specs due to private testgroup
                           "UsingDefaultMask_AB",
                           "LevelMask",
                           "TimingMask",
                           "pwr_up_levels",
                           "wake_up_routine"};
    set<string> expected2 {"SubFlow_Drived2__0",
                           "SubFlow_Drived2",
                           "Sub2_TestGroup1__0",
                           "Sub2_TestGroup1",
                           "Sub2_FlowNode1__0",
                           "Sub2_FlowNode1",
                           "Sub2_FlowNode2__0",
                           "Sub2_FlowNode2",
                           "Sub1_SubFlowNode1__0",
                           "Sub1_SubFlowNode1"};
    set<string> expected = expected1;
    expected.insert(expected2.begin(), expected2.end());

    BaseSymbol* sub2TestGrp1 = nullptr;
    {
        vector<BaseSymbol*> objects = EV_GetObjectPtrVector(EV_NOTHING);
        int                 cnt     = 0;
        for (auto obj : objects)
        {
            if (obj->GetDerivedPrivacy() != stgcore::Privacy::Private || obj->GetType() == EV_PARAM)
            {
                // if (obj->GetType() != EV_PARAM)
                //     std::cout << "Object Name: " << obj->GetFullName() << std::endl;
                continue;
            }

            ++cnt;
            const char* name = obj->GetFullName();
            CHECK(expected.count(name) > 0);
            if (expected.count(name) == 0)
                cout << "Failed to find in expected: " << name << endl;

            if (strcmp(name, "Sub2_TestGroup1") != 0)
                continue;

            // check blocks are private
            sub2TestGrp1     = obj;
            UTL_UTest* utest = static_cast<EVO_SharedFlowNode*>(obj)->GetTestGroupExecObj();
            CHECK(utest);
            int        num    = utest->GetNumBlocks();
            UUT_Block* block1 = nullptr;
            for (int idx = 0; idx < num; ++idx)
            {
                UUT_Block* block = utest->GetBlock(idx);
                if (block)
                {
                    CHECK(block->GetDerivedPrivacy() == stgcore::Privacy::Private);
                    block1 = block;
                }
            }

            // check private trail of test group
            vector<string> expectedTrail = {"SubFlow_Derived1", "SubFlow_Drived2"};
            checkTrail(obj, expectedTrail);

            // check private trail of test block
            expectedTrail.push_back(obj->GetName());
            if (!checkTrail(block1->GetDerivedPrivacyTrail(), expectedTrail))
                cout << "Failed block1 trail" << endl;
        }
        CHECK_EQUAL(expected.size(), cnt);
    }

    {
        // change flow node which exec is SubFlow_Derived2 and calculate again
        node = TR_FindSymbol("Sub1_SubFlowNode1", EV_SHARED_FLOWNODE);
        CHECK(node);
        node->SetUserPrivacy(stgcore::Privacy::Public);
        UTL::CalculateDerivedPrivacy();

        vector<BaseSymbol*> objects = EV_GetObjectPtrVector(EV_NOTHING);
        int                 cnt     = 0;
        for (auto obj : objects)
        {
            if (obj->GetDerivedPrivacy() != stgcore::Privacy::Private || obj->GetType() == EV_PARAM)
                continue;

            ++cnt;
            const char* name = obj->GetFullName();
            CHECK(expected1.count(obj->GetFullName()) > 0);
            if (expected1.count(name) == 0)
                cout << "Failed to find in expected1: " << name << endl;
        }
        CHECK_EQUAL(expected1.size(), cnt);

        // check public trail and blocks are public
        CHECK(sub2TestGrp1);
        CHECK(sub2TestGrp1->GetDerivedPrivacy() == stgcore::Privacy::Public);
        vector<string> expectedTrail = {"SubFlow_Drived2"};
        checkTrailPublic(sub2TestGrp1, expectedTrail);

        UTL_UTest* utest = static_cast<EVO_SharedFlowNode*>(sub2TestGrp1)->GetTestGroupExecObj();
        CHECK(utest);
        int num = utest->GetNumBlocks();
        for (int idx = 0; idx < num; ++idx)
        {
            UUT_Block* block = utest->GetBlock(idx);
            if (block)
                CHECK(block->GetDerivedPrivacy() == stgcore::Privacy::Public);
        }
    }

    {
        auto* device_setup = TR_FindSymbol("pwr_up_levels", EV_DEVICE_SETUP);
        CHECK(device_setup);
        vector<string> expectedTrail = {"SubFlow_Derived1", "Sub1_TestGroup1", "Block1", "Sub1_TestGroup1.Block1.Setup"};
        checkTrail(device_setup, expectedTrail);
    }

    // change for next tests
    BaseSymbol* shared = TR_FindSymbol("SubFlow_Derived1", EV_SHARED_SUBFLOW);
    CHECK(shared);
    shared->SetUserPrivacy(stgcore::Privacy::Public);
    psetup->SetUserPrivacy(stgcore::Privacy::Inherit);
}

TEST(PublicTrail)
{
    BaseSymbol* testGrp = TR_FindSymbol("TG_FC_VIHL_VDDH", EV_TESTGROUP);
    CHECK(testGrp);
    vector<string> expected = {"", "MainFlow_Hi6421V520_OnStart", "SubFlow_DC_TEST"};
    checkTrailPublic(testGrp, expected);

    BaseSymbol* levels = TR_FindSymbol("Level_VIHL", EV_LEVELS);
    CHECK(levels);
    vector<string> expected2 = {"",
                                "MainFlow_Hi6421V520_OnStart",
                                "SubFlow_COULO_TEST",
                                "SubFlow_COULO_NOISE_CONV_CURR_TEST",
                                "CTG_COULO_NOISE_CONV_CURR_TEST",
                                "TG_FC_FreeRunning"};
    checkTrailPublic(levels, expected2);
}

TEST(TestGroupInherit)
{
    BaseSymbol* sub     = TR_FindSymbol("SubFlow_BUCK_LDO_LEAK_RESISTOR_TEST", EV_SHARED_SUBFLOW);
    BaseSymbol* testGrp = TR_FindSymbol("TG_BUCK_LDO_LEAK_RESISTOR_TEST", EV_TESTGROUP);
    CHECK(sub);
    CHECK(testGrp);

    sub->SetUserPrivacy(stgcore::Privacy::Public);
    testGrp->SetUserPrivacy(stgcore::Privacy::Private);
    UTL::CalculateDerivedPrivacy();

    // testGrp2 inherits from testGrp
    BaseSymbol* testGrp2 = TR_FindSymbol("TG_BUCK_LDO_LEAK_RESISTOR_TEST_2", EV_TESTGROUP);
    CHECK(testGrp2);
    CHECK(testGrp2->GetDerivedPrivacy() == stgcore::Privacy::Private);
    vector<string> expectedTrail = {testGrp->GetName()};
    checkTrail(testGrp2, expectedTrail);
}

TEST(ConcurrentTest)
{
    BaseSymbol* ctestGrp = TR_FindSymbol("CTG_COULO_CAL_CODE_CALC_TEST", EV_CTESTGROUP);
    CHECK(ctestGrp);
    BaseSymbol* unrelatedTest = TR_FindSymbol("TG_COULO_NOISE_CONV_CURR_TEST");
    CHECK(unrelatedTest->GetDerivedPrivacy() == stgcore::Privacy::Public);
    if (unrelatedTest->GetDerivedPrivacy() != stgcore::Privacy::Public)
        std::cout << "TG_COULO_NOISE_CONV_CURR_TEST was not initialized to Public as expected\n";    
    
    vector<string> cTestInherit = {
        "CTG_COULO_CAL_CODE_CALC_TEST",
        "PSetupEverythingIsSameInOther_AB",
        "PSetupNonExistingInOther_B",
        "TGLevelMask",
        "TGTimingMask",
        "Level_VIHL",
        "enable_XIN32K",
        "ppmu_off_XIN_32K",
        "TG_FC_FreeRunning"
    };
    for (auto item : cTestInherit)
    {
        BaseSymbol* bs = TR_FindSymbol(item.c_str());
        if (!bs)
            std::cout << "couldn't find " << item << "\n";
        CHECK(bs);
        CHECK(bs->GetDerivedPrivacy() == stgcore::Privacy::Public);
        if (bs->GetDerivedPrivacy() != stgcore::Privacy::Public)
            std::cout << bs->GetDisplayName() << " was not initialized to Public as expected\n";
    }

    ctestGrp->SetUserPrivacy(stgcore::Privacy::Private);
    UTL::CalculateDerivedPrivacy();

    for (auto item : cTestInherit)
    {
        BaseSymbol* bs = TR_FindSymbol(item.c_str());
        CHECK(bs);
        CHECK(bs->GetDerivedPrivacy() == stgcore::Privacy::Private);
        if (bs->GetDerivedPrivacy() != stgcore::Privacy::Private)
            std::cout << bs->GetDisplayName() << " did not inherit Private setting from ConcurrentTest as expected\n";
    }

    CHECK(unrelatedTest->GetDerivedPrivacy() == stgcore::Privacy::Public);
    if (unrelatedTest->GetDerivedPrivacy() != stgcore::Privacy::Public)
        std::cout << "TG_COULO_NOISE_CONV_CURR_TEST changed from CTest inheritance unexpectedly\n";   

    // put it back before continuing
    ctestGrp->SetUserPrivacy(stgcore::Privacy::Inherit);
    UTL::CalculateDerivedPrivacy();
    for (auto item : cTestInherit)
    {
        BaseSymbol* bs = TR_FindSymbol(item.c_str());
        CHECK(bs);
        CHECK(bs->GetDerivedPrivacy() == stgcore::Privacy::Public);
        if (bs->GetDerivedPrivacy() != stgcore::Privacy::Public)
            std::cout << bs->GetDisplayName() << " did not inherit back to Public as expected\n";
    }
}

TEST(LimitTable)
{
    const char* name = "LimitTable1";
    BaseSymbol* obj  = TR_FindSymbol(name, EV_LIMIT_TABLE);
    CHECK(obj);
    CHECK(obj->GetDerivedPrivacy() == stgcore::Privacy::Public);
    checkLimitStructs(obj, stgcore::Privacy::Public, __LINE__);

    // change limit table to private
    obj->SetUserPrivacy(stgcore::Privacy::Private);
    UTL::CalculateDerivedPrivacy();
    CHECK(obj->GetDerivedPrivacy() == stgcore::Privacy::Private);

    // check public limit struct not changed
    int              testNum = 10;
    UTL_LimitStruct* limit   = static_cast<UTL_LimitTable*>(obj)->GetLimit(testNum);
    CHECK(limit);
    CHECK(limit->GetDerivedPrivacy() == stgcore::Privacy::Public);

    UTL_LimitStruct* limit2 = static_cast<UTL_LimitTable*>(obj)->GetLimit(2);
    CHECK(limit2);
    vector<string> expected = {name};
    bool           good     = checkTrail(limit2->GetDerivedPrivacyTrail(), expected);
    CHECK(good);
    if (!good)
        cout << "Failed LimitStruct2 trail" << endl;

    // check rest limit structs
    checkLimitStructs(obj, stgcore::Privacy::Private, __LINE__, 10);

    // change for the next test
    obj->SetUserPrivacy(stgcore::Privacy::Public);
}

TEST(PrivacyDefault)
{
    // change default
    EV_CURTP->SetPrivacyDefault(stgcore::Privacy::Private);
    UTL::CalculateDerivedPrivacy();

    const set<ev_type>& publicTypes       = UTL::GetPublicTypes();
    const set<ev_type>& topLevelTypes     = UTL::GetTopLevelTypes();
    const set<ev_type>& hierarchicalTypes = UTL::GetHierarchicalTypes();

    // include anonymous objects
    vector<BaseSymbol*> objects = EV_GetObjectPtrVector(EV_NOTHING, nullptr, true);
    for (auto obj : objects)
    {
        if (obj->GetDerivedPrivacy() != stgcore::Privacy::Private)
            continue;

        string  name     = obj->GetFullName();
        ev_type type     = obj->GetType();
        int     numTrail = obj->GetNumDerivedPrivacyTrail();
        if (publicTypes.count(type))
        {
            bool good = (obj->GetDerivedPrivacy() == stgcore::Privacy::Public);
            CHECK(good);
            CHECK_EQUAL(0, numTrail);
            if (!good || numTrail != 0)
                cout << "Failed public: " << name << endl;
        }
        else if (topLevelTypes.count(type))
        {
            if (name == "LimitTable1")
            {
                bool good = (obj->GetDerivedPrivacy() == stgcore::Privacy::Public);
                CHECK(good);
                CHECK_EQUAL(0, numTrail);
                if (!good || numTrail != 0)
                    cout << "Failed topLevel: " << name << endl;
                checkLimitStructs(obj, stgcore::Privacy::Public, __LINE__);
                continue;
            }

            bool good = (obj->GetDerivedPrivacy() == stgcore::Privacy::Private);
            CHECK(good);
            CHECK_EQUAL(1, numTrail);
            std::vector<const char*> trail = obj->GetDerivedPrivacyTrail();
            CHECK_EQUAL("Default Policy", trail[0]);
            if (!good || numTrail != 1)
                cout << "Failed topLevel: " << name << endl;
            if (obj->GetType() == EV_LIMIT_TABLE)
                checkLimitStructs(obj, stgcore::Privacy::Private, __LINE__);
        }
        else if (hierarchicalTypes.count(type))
            privates[name] = obj;
    }

    {
        vector<string> expectedTrail = {"", "Margin1"};
        checkTrail("Shmoo1", expectedTrail);
        checkTrail("Shmoo2", expectedTrail);
    }
    {
        vector<string> expectedTrail = {"", "Margin1", "Shmoo1"};
        checkTrail("vref_axis", expectedTrail);
        checkTrail("v_diff_axis", expectedTrail);
    }
    {
        vector<string> expectedTrail = {"",
                                        "MainFlow_Hi6421V520_OnStart",
                                        "SubFlow_CURR_TEST",
                                        "SubFlow_SATNDBY_CURR_RE_APPLY_PWR_TEST",
                                        "SubFlow_STANDBY_CURR_TEST"};
        checkTrail("TG_STANDBY_CURR_TEST", expectedTrail);
    }
    {
        vector<string> expectedTrail = {"",
                                        "MainFlow_Hi6421V520_OnStart",
                                        "SubFlow_COULO_TEST",
                                        "TG_FC_FreeRunning"};
        checkTrail("Level_VIHL", expectedTrail);
        checkTrail("enable_XIN32K", expectedTrail);
    }
}

bool preLoadFunc()
{
    // Bypass destruction of the symbol table since it currently crashes.
    // This can be removed once SPR179896 is completed
    setenv("UT_BYPASS_DESTROY", "1", 1);

    // This is a global that modifies some error checking during program load
    extern int ev_i_am_object_mgr;
    ev_i_am_object_mgr = 1;

    // Clear out the default search paths
    EV_CURTP->resetSearchPaths();

    // compile the patterns. force the patterns to be compiled
    CompilePatterns(loadfile, "GX", NULL, true);

    bool status = (EV_CURTP->GetHasPrivatePrivacy() == -1);

    if (status)
    {
        const char* sourceFile = "./libGoodProgramSource.un.so";

        if (access(sourceFile, F_OK) == 0) {
            void *dlOpenHandle = dlopen(sourceFile, RTLD_NOW);
            if (dlOpenHandle == NULL) {
                cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                    << dlerror() << endl;
                status = false;
            }
        }
        else
        {
            cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
            status = false;
        }
    }

    return status;
}

LOAD_OBJECTS_RUN_ALL_WITH_PRE_LOAD(loadfile, preLoadFunc);
