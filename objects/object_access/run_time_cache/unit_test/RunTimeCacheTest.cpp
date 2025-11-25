////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2008
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Shirley Techasaratoole (rajanee)
// Module:  RunTimeCacheTest.cpp
// Created: Tuesday January 29, 2008
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2008/01/29       Initial implementation, rajanee_UTL_118594
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************
#include <iostream>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <RunTimeData.hxx>

// IMPORT -- UNISON LIBRARIES **************************************************
// enVision header files must be included before Unison.h
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <UTL_MidData.h>
#include <UTL_UTest.h>
#include <dlfcn.h>
#include <unistd.h>
#include "expr/unit_test/getUNSOFile.h"
#include "UtlDatalogMethod.h"
#include "stgcore/licensing/client/Licensing.h"

using namespace std;


void PRINT_ (const char * message)
{
//    #define RTC_OA_DEBUG 1    // Uncomment this line to enable RunTimeCache ObjectAccess debug info

    #ifdef RTC_OA_DEBUG
        cout << message << endl;
    #endif
}

// TESTINT IMPLEMENTATION ******************************************************
TEST(RunTimeCache)
{
    EVO_FlowNode* node = EV_CURTP->GetActiveEVOFlowNode();
    if ( node == NULL )
        cout << "No active EVO FlowNode" << endl;

    PRINT_ ("Testing RunTimeCache::GetActiveFlowNode() ...");
    FlowNode activeFlowNode = RunTime.GetActiveFlowNode();
    CHECK( activeFlowNode.Valid() );
    CHECK_EQUAL( "UTestWithFuncCall", activeFlowNode.GetName() );

    PRINT_ ("Testing RunTimeCache::GetActiveTest() ...");
    UTL::TestGroup activeTest = RunTime.GetActiveTest();
    CHECK( activeTest.Valid() );
    CHECK_EQUAL( "UTestWithFuncCall", activeTest.GetName().GetText() );
   
    PRINT_ ("Testing RunTimeCache::GetActiveTestBlockName() ...");
    StringS activeTestName = RunTime.GetActiveTestBlockName();
    CHECK_EQUAL( "testBlock1", activeTestName.GetText() );

    ev_RunTime.SetTestMethodColumn(5);
    PRINT_ ("Testing RunTimeCache::GetActiveTestBlockIndex() ...");
    IntS activeTestIndex = RunTime.GetActiveTestBlockIndex();
    CHECK_EQUAL( 5, activeTestIndex );

    PRINT_ ("Testing RunTimeCache::GetActiveFunctionCall() ...");
    FunctionCall functionCall = RunTime.GetActiveFunctionCall();
    CHECK( functionCall.Valid() );
    CHECK_EQUAL( "MyArithFuncCall", functionCall.GetName().GetText() );
    
    PRINT_ ("Testing RunTimeCache::GetActivePatternSetup() ...");
    PatternSetup patSetup = RunTime.GetActivePatternSetup();
    CHECK( patSetup.Valid() );

    PRINT_ ("Testing RunTimeCache::GetMajorIdString() ...");
    StringS majorId = RunTime.GetMajorIdString();
    CHECK_EQUAL( "1e+06", majorId.GetText() );

    PRINT_ ("Testing RunTimeCache::ConnectedToTester() ...");
    bool isConnected = RunTime.ConnectedToTester();
    CHECK_EQUAL( false, isConnected );

    PRINT_ ("Testing RunTimeCache::ResetPressed() ...");
    bool isResetPressed = RunTime.ResetPressed();
    CHECK_EQUAL( false, isResetPressed );

    PRINT_ ("Testing RunTimeCache::RegisterCharacterizationResult() ...");
    RunTime.RegisterCharacterizationResult("Char1 today", true);
    bool cresult = RunTime.GetCharacterizationResultEnable("Char1 today");
    CHECK_EQUAL(false, cresult);
    UTLDatalogMethod::SetCharacterizationMode(UTLDatalogMethod::CHARACTERIZATION_LEARN);
    cresult = RunTime.GetCharacterizationResultEnable("Char1 today");
    CHECK_EQUAL(true, cresult);

    PRINT_ ("Testing RunTimeCache::GetCharacterizationResultEnable() ...");
    cresult = RunTime.GetCharacterizationResultEnable("Char2");
    CHECK_EQUAL(false, cresult);
    RunTime.RegisterCharacterizationResult("Char2", true);
    cresult = RunTime.GetCharacterizationResultEnable("Char2");
    CHECK_EQUAL(true, cresult);

    PRINT_ ("TODO Testing RunTimeCache::GetFailingPatterns() ...");

    UTL_UTest *utest = TR_FindTestGroupUTest("UTestWithFuncCall"); CHECK(utest);
    CHECK_EQUAL(true, RunTime.LimitStructActive(LimitStruct(10)));
    CHECK_EQUAL(1,    utest->GetTestNumbers().size());

    CHECK_EQUAL(NORMAL_EXECUTION, RunTime.GetCurrentExecutionMode());
    Is100PCQARunning = true;
    CHECK_EQUAL(QA_EXECUTION, RunTime.GetCurrentExecutionMode());
}

TEST(DupTest)
{
    bool oldExtendedValidationMode = EV_CURTP->GetExtendedValidationMode();
    EV_CURTP->SetExtendedValidationMode(true);
    CHECK_EQUAL(true, EV_CURTP->GetExtendedValidationMode());
    int oldMinorId = EV_CURTP->GetMinorIdInt();
    RunTime.GetTestID(oldMinorId + 1);
    RunTime.GetTestID(oldMinorId + 1);
    
    EV_CURTP->SetExtendedValidationMode(false);
    CHECK_EQUAL(false, EV_CURTP->GetExtendedValidationMode());
    RunTime.GetTestID(oldMinorId + 1);
    RunTime.GetTestID(oldMinorId + 1);


    EV_CURTP->SetMinorId(oldMinorId);
    EV_CURTP->SetExtendedValidationMode(oldExtendedValidationMode);
}

TEST(TagNames)
{
    UTL_UTest *utest = TR_FindTestGroupUTest("UTestWithFuncCall");
    if (utest != NULL) {
        UUT_Block *blk = utest->GetBlock("ArrayOfBlock");
        if (blk != NULL) {
            ev_RunTime.RegisterTestBlock(blk);

            {
                const char * verifyNames[] = {"bob","fred","frank"};
                StringS1D tagNames = RunTime.GetActiveTestBlockTagNames("myArrayOf");
            
                CHECK_ARRAY_EQUAL(tagNames,verifyNames,3);
            }

            cout << "-- 1 expected error --" << endl;
            {
                StringS1D tagNames = RunTime.GetActiveTestBlockTagNames("badArrayOf");
            
                CHECK_EQUAL(UTL_VOID,tagNames);
            }
            cout << "----------------------" << endl;
        }
        else {
            CHECK(false);
        }
        UUT_Block *blk2 = utest->GetBlock("ArrayOfBlock2");
        if (blk2 != NULL) {
            ev_RunTime.RegisterTestBlock(blk2);
            {
                const char * verifyNames[] = {"","",""};
                StringS1D tagNames = RunTime.GetActiveTestBlockTagNames("myArrayOf");
            
                CHECK_ARRAY_EQUAL(tagNames,verifyNames,3);
            }
        }
        else {
            CHECK(false);
        }

    }


}

static const char *Keys[] = {
   "Key1",
   "Key2",
   "Key3",
   "Key4",
   "Key5",
};

TEST(StorageData)
{
    ArrayOfBasicVar &Globals = RunTime.GetStorageData();
    Globals.Resize(4);
    Globals[0] = IntS(20);
    Globals[1] = StringS("Global Variables");
    Globals[2] = FloatM(10.2);
    Globals[3] = Globals[0];

    CHECK(RunTime.GetStorageData()[0].GetIntS() == 20);
    CHECK(RunTime.GetStorageData()[1].GetStringS() == "Global Variables");
    CHECK(RunTime.GetStorageData()[2].GetFloatM() == 10.2);
    CHECK(RunTime.GetStorageData()[3].GetIntS() == 20);

    int ii = 0;
    for (ii = 0; ii < sizeof(Keys)/sizeof(Keys[0]); ii++) {
	CHECK(RunTime.GetDataIndexFromKey(Keys[ii]) < 0);
	ArrayOfBasicVar &Cxt = RunTime.GetStorageData(Keys[ii]);
	CHECK(Cxt.GetSize() == 0);
	Cxt.Resize(ii + 2);
	for (int zz = 0; zz < ii + 2; zz++)
	  Cxt[zz] = IntS(ii + zz);
    }
    for (ii = 0; ii < sizeof(Keys)/sizeof(Keys[0]); ii++) {
	CHECK(RunTime.GetDataIndexFromKey(Keys[ii]) == (ii + 1));
	ArrayOfBasicVar &Cxt = RunTime.GetStorageData(Keys[ii]);
	CHECK(Cxt.GetSize() == (ii + 2));
	for (int zz = 0; zz < ii + 2; zz++)
	  CHECK(Cxt[zz].GetIntS() == (ii + zz));
    }
}

TEST(FlexNetLicenseAPIs)
{
    std::vector<StringS> license_keys = {
        StringS("SCAN"),
        StringS("MTO"),
        StringS("DSP"),
        StringS("HBF400"),
        StringS("HBC4"),
        StringS("HBC8"),
        StringS("SWEPTS"),
        StringS("UDS"),
        StringS("D96-M16M"),
        StringS("GX-M16M"),
        StringS("GX-F100M"),
        StringS("MP-M512M"),
        StringS("RDSRC8P5G"),
        StringS("RDMEAS8P5G"),
        StringS("WDSPFAST"),
        StringS("WDSP1P25G"),
        StringS("WDSP2P5G"),
        StringS("RDSRCSPLIT"),
    };

    stgcore::Licensing::LoadLicenseRestrictions("/vobs/objects/object_access/run_time_cache/unit_test");
    RunTimeCache::LicenseInfoStruct licenseInfoStruct;

    //-------------------------------------------------
    // Iterate through the System wide License Keys and Per Board License keys
    //-------------------------------------------------
    for(auto itr(license_keys.begin()), etr(license_keys.end()); itr != etr; ++itr) {
        StringS key(*itr);

        //-------------------------------------------------
        // Verify initial no-license state
        //-------------------------------------------------

        // Legacy APIs
        CHECK(RunTime.TestForLicenseFeature(key) == false);
        CHECK(RunTime.TestForLicenseFeature(key, 1) == false);
        CHECK(RunTime.TestForLicenseFeature(key, 2) == false);
        CHECK(RunTime.TestForLicenseFeature(key, 3) == false);
        CHECK(RunTime.GetNumberOfLicensedBoards(key) == 0); // Should always return 0

        // New APIs
        CHECK(RunTime.GetCheckedOutLicenses(key) == 0);

        //-------------------------------------------------
        // Verify TestAndCheckoutLicense using default NumLicenses=1
        //-------------------------------------------------
        CHECK(RunTime.TestAndCheckoutLicense(key) == 1);

        // Legacy APIs
        CHECK(RunTime.TestForLicenseFeature(key) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 1) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 2) == false);
        CHECK(RunTime.TestForLicenseFeature(key, 3) == false);
        CHECK(RunTime.GetNumberOfLicensedBoards(key) == 0); // Should always return 0

        // New APIs
        CHECK(RunTime.GetCheckedOutLicenses(key) == 1);

        //-------------------------------------------------
        // Verify TestAndCheckoutLicense using explicit NumLicenses=1
        //-------------------------------------------------
        CHECK(RunTime.TestAndCheckoutLicense(key, 1) == 1);

        // Legacy APIs
        CHECK(RunTime.TestForLicenseFeature(key) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 1) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 2) == false);
        CHECK(RunTime.TestForLicenseFeature(key, 3) == false);
        CHECK(RunTime.GetNumberOfLicensedBoards(key) == 0); // Should always return 0

        // New APIs
        CHECK(RunTime.GetCheckedOutLicenses(key) == 1);

        //-------------------------------------------------
        // Verify TestAndCheckoutLicense using explicit NumLicenses=2
        //-------------------------------------------------
        CHECK(RunTime.TestAndCheckoutLicense(key, 2) == 2);

        // Legacy APIs
        CHECK(RunTime.TestForLicenseFeature(key) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 1) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 2) == true);
        CHECK(RunTime.TestForLicenseFeature(key, 3) == false);
        CHECK(RunTime.GetNumberOfLicensedBoards(key) == 0); // Should always return 0

        // New APIs
        CHECK(RunTime.GetCheckedOutLicenses(key) == 2);

        //-------------------------------------------------
        // Verify CheckoutLicense with default NumLicenses = 1
        //-------------------------------------------------
        auto checkoutId1 = RunTime.CheckoutLicense(key);

        CHECK(checkoutId1 != UTL_VOID);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 3);

        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId1);
        CHECK(licenseInfoStruct.Feature == key);
        CHECK(licenseInfoStruct.LicenseNum == 1);

        //-------------------------------------------------
        // Verify CheckoutLicense with explicit NumLicenses = 2
        // The number of licenses should change
        //-------------------------------------------------
        auto checkoutId2 = RunTime.CheckoutLicense(key, 2);

        CHECK(checkoutId2 != UTL_VOID);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 5);

        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId2);
        CHECK(licenseInfoStruct.Feature == key);
        CHECK(licenseInfoStruct.LicenseNum == 2);

        //-------------------------------------------------
        // Verify ModifyCheckout to add licenses
        //-------------------------------------------------
        CHECK(RunTime.ModifyCheckout(checkoutId1, 6) == true);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 10);

        //-------------------------------------------------
        // Verify ModifyCheckout to remove a license
        //-------------------------------------------------
        CHECK(RunTime.ModifyCheckout(checkoutId2, 1) == true);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 9);

        //-------------------------------------------------
        // Verify ReleaseLicense
        //-------------------------------------------------
        CHECK(RunTime.ReleaseLicense(checkoutId1) == true);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 3);

        //------------------------------------------------------
        // Verify License Restriction
        //
        // license_restrictions.xml contains entries <feature name="<feature_name>" count="100"/>
        //
        //------------------------------------------------------
        const int capability_count(100-3); // Note that 3 licenses remain checked out from the previous tests
        int requested_count;

        // Checkout count less than capability count should pass
        requested_count = capability_count-1;
        auto checkoutId_LT = RunTime.CheckoutLicense(key, requested_count);
        CHECK(checkoutId_LT != UTL_VOID);
        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId_LT);
        CHECK(licenseInfoStruct.Feature == key);
        CHECK(licenseInfoStruct.LicenseNum == requested_count);
        CHECK(RunTime.GetCheckedOutLicenses(key) == requested_count+3);
        CHECK(RunTime.ReleaseLicense(checkoutId_LT) == true);
        CHECK(RunTime.ReleaseLicense(checkoutId_LT) == false); // cannot release already released licenses

        // Checkout count equal to capability count should pass
        requested_count = capability_count;
        auto checkoutId_EQ1 = RunTime.CheckoutLicense(key, requested_count);
        CHECK(checkoutId_EQ1 != UTL_VOID);
        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId_EQ1);
        CHECK(licenseInfoStruct.Feature == key);
        CHECK(licenseInfoStruct.LicenseNum == requested_count);
        CHECK(RunTime.GetCheckedOutLicenses(key) == requested_count+3);
        CHECK(RunTime.ReleaseLicense(checkoutId_EQ1) == true);
        CHECK(RunTime.ReleaseLicense(checkoutId_EQ1) == false); // cannot release already released licenses

        // Checkout count greater than capability count should fail
        requested_count = capability_count+1;
        auto checkoutId_GT = RunTime.CheckoutLicense(key, requested_count);
        CHECK(checkoutId_GT == UTL_VOID);
        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId_GT);
        CHECK(licenseInfoStruct.Feature == UTL_VOID);
        CHECK(licenseInfoStruct.LicenseNum == UTL_VOID);
        CHECK(RunTime.GetCheckedOutLicenses(key) == 3); // The 3 left over from the previous tests
        CHECK(RunTime.ReleaseLicense(checkoutId_GT) == false); // cannot release licenses that were not granted

        // Verify that a failed request does not prevent a subsequent valid one
        requested_count = capability_count;
        auto checkoutId_EQ2 = RunTime.CheckoutLicense(key, requested_count);
        CHECK(checkoutId_EQ2 != UTL_VOID);
        licenseInfoStruct = RunTime.GetLicenseInfo(checkoutId_EQ2);
        CHECK(licenseInfoStruct.Feature == key);
        CHECK(licenseInfoStruct.LicenseNum == requested_count);
        CHECK(RunTime.GetCheckedOutLicenses(key) == requested_count+3);
        CHECK(RunTime.ReleaseLicense(checkoutId_EQ2) == true);
        CHECK(RunTime.ReleaseLicense(checkoutId_EQ2) == false); // cannot release already released licenses

        // When all done requesting and releasing we should have just the 3 from the previous tests
        CHECK(RunTime.GetCheckedOutLicenses(key) == 3);
    }
}

TEST(PrivateContext)
{
    CHECK(RunTime.IsPrivateContext() == false);
}

// *****************************************************************************
// This is needed for UTest
bool LoadUnso() // should be in PreSetup()
{
    bool status = true;
    const char* sourceFile = getUnso();

    if (access(sourceFile, F_OK) == 0) {
        void *dlOpenPtr1 = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenPtr1 == NULL) {
            cout << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
                 << dlerror() << endl;
            status = false;
        }
    }
    else {
        cout << "FAILED: access(" << sourceFile << ", F_OK)" << endl;
        status = false;
    }

    if (status)
        status = UTL_MidData::InstallTableIntoSharedMemory();

    return status;
}


// ***************************************************************************** 
bool RegisterFlowNode() // should be in PostSetup()
{
    bool status = true;
    SharedMemory::lock shmLock;
    EVO_FlowNode* node = (EVO_FlowNode*)TR_FindSymbol( "UTestWithFuncCall__0" );
    if( node != NULL ) {        
        ev_RunTime.RegisterFlowNode( node );
    }       
    else {
        cout << "FlowNode UTestWithFuncCall__0 not found" << endl;
        status = false;
    }

    return status;
}

bool RegisterPSeq() // should be in PostSetup()
{
    bool status = true;
    SharedMemory::lock shmLock;
    EVO_PatSetup *psetup = (EVO_PatSetup *)TR_FindSymbol("Seq1", EV_PAT_SETUP);
    if (psetup != NULL) {
        ev_RunTime.RegisterPatSetup(psetup);
    }
    else {
        cout << "Pattern Setup Seq1 not found" << endl;
        status = false;
    }

    return status;
}

bool RegisterFunctionCall() // should be in PostSetup()
{
    bool status = true;
    SharedMemory::lock shmLock;
    UTL_FunctionCall *funcCall = (UTL_FunctionCall *)TR_FindSymbol("MyArithFuncCall");
    if (funcCall != NULL) {
        ev_RunTime.RegisterFunctionCall(funcCall);
    }
    else {
        cout << "FunctionCall MyArithFuncCall not found" << endl;
        status = false;
    }

    return status;
}

bool RegisterTestBlock() // should be in PostSetup()
{
    bool status = true;
    SharedMemory::lock shmLock;
    UTL_UTest *utest = TR_FindTestGroupUTest("UTestWithFuncCall");
    if (utest != NULL) {
        UUT_Block *blk = utest->GetBlock("testBlock1");
        if (blk != NULL) {
            ev_RunTime.RegisterTestBlock(blk);
        }
        else {
            cout << "UTL TestBlock testBlock1 not found" << endl;
            status = false;
        }
    }
    else {
        cout << "UTL Test UTestWithFuncCall not found" << endl;
        status = false;
    }

    return status;
}

// ***************************************************************************** 
bool PreSetup()
{
    bool status = LoadUnso();
    if (status)
      status = CompilePatterns("PatternSetup.uno", "D96");
    return status;
}

bool PostSetup()
{
    bool status = RegisterFlowNode();
    if (status)
        status = RegisterPSeq();
    if (status)
        status = RegisterFunctionCall();
    if (status)
        status = RegisterTestBlock();
    return status;
}

// ***************************************************************************** 
LOAD_OBJECTS_RUN_ALL_WITH_PRE_AND_POST_SETUP("RunTimeCache.uno", PreSetup, PostSetup);

