#include "unit_test/LtxSutMacros.h"
#include "dev/UTLDriverManager.h"
#include "UtlDatalogMethod.h"
#include "TestProg.hxx"

#include <boost/filesystem.hpp>

TEST(DatalogMethod)
{
    tr_sp -> instanceIndex = -1; // non-instanced mode
    tr_sp -> instanceCount = 0;
    tr_sp -> instanceExecution = false;

    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", false),               "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", true),                "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}.std", false),        "/tmp/file1.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}.std", true),         "/tmp/file1.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD1}.std", false),       "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD1}.std", true),        "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${ILQASuffix}.std", false),  "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${ILQASuffix}.std", true),   "/tmp/file_ILQA.std");

    
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${SystemName}.std", false),              "/tmp/fileUnison.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${SystemName}.std", true),               "/tmp/fileUnison.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TestProgData.SystemName}.std", false), "/tmp/fileUnison.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TestProgData.SystemName}.std", true),  "/tmp/fileUnison.std");

    setenv("TEST_ENV","123",1);
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", false),    "/tmp/file123.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", true),     "/tmp/file123.std");
    unsetenv("TEST_ENV");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", false),    "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", true),     "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("./file${TEST_ENV}.std", false),       boost::filesystem::weakly_canonical("./file.std"));
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("./file${TEST_ENV}.std", true),        boost::filesystem::weakly_canonical("./file.std"));

    // Expected error to terminal, no ending }
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}${TEST_ENV.std", false), "/tmp/file1}${TEST_ENV.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}${TEST_ENV.std", true),  "/tmp/file1}${TEST_ENV.std");
    // No error, not checking for extra }
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}.std", false),       "/tmp/file1}.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}.std", true),        "/tmp/file1}.std");
    // No error, ${...} matched to the final } and tried to search for '${HEAD'
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${${HEAD}.std", false),      "/tmp/file.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${${HEAD}.std", true),       "/tmp/file.std");

    EV_CURTP->SetProgName("ProgName");
    EV_CURTP->SetLotId("LotId");
    EV_CURTP->SetSublotId("SublotId");
    EV_CURTP->SetWaferId("WaferId");
    EV_CURTP->SetDlogSetupTime("DlogSetupTime");

    setenv("LTXHOME","/tmp",1);
    setenv("LTX_TESTER","default_sim",1);
    auto defaultStr = "${LTXHOME}/testers/${LTX_TESTER}/dlog/${ObjName}_${LotId}_${SublotId}_${WaferId}_${DlogSetupTime}${ILQASuffix}.std";

    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename(defaultStr, false),    "/tmp/testers/default_sim/dlog/ProgName_LotId_SublotId_WaferId_DlogSetupTime.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename(defaultStr, true),     "/tmp/testers/default_sim/dlog/ProgName_LotId_SublotId_WaferId_DlogSetupTime_ILQA.std");

    // Instanced mode test
    tr_sp -> instanceIndex = 0; // instance mode
    tr_sp -> instanceCount = 3;
    tr_sp -> instanceExecution = true;

    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", false),               "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", true),                "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}.std", false),        "/tmp/file1_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}.std", true),         "/tmp/file1_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD1}.std", false),       "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD1}.std", true),        "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${ILQASuffix}.std", false),  "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${ILQASuffix}.std", true),   "/tmp/file_ILQA_instance0.std");

    
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${SystemName}.std", false),              "/tmp/fileUnison_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${SystemName}.std", true),               "/tmp/fileUnison_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TestProgData.SystemName}.std", false), "/tmp/fileUnison_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TestProgData.SystemName}.std", true),  "/tmp/fileUnison_instance0.std");

    setenv("TEST_ENV","123",1);
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", false),    "/tmp/file123_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", true),     "/tmp/file123_instance0.std");
    unsetenv("TEST_ENV");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", false),    "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${TEST_ENV}.std", true),     "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("./file${TEST_ENV}.std", false),       boost::filesystem::weakly_canonical("./file_instance0.std"));
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("./file${TEST_ENV}.std", true),        boost::filesystem::weakly_canonical("./file_instance0.std"));

    // Expected error to terminal, no ending }
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}${TEST_ENV.std", false), "/tmp/file1}${TEST_ENV_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}${TEST_ENV.std", true),  "/tmp/file1}${TEST_ENV_instance0.std");
    // No error, not checking for extra }
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}.std", false),       "/tmp/file1}_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${HEAD}}.std", true),        "/tmp/file1}_instance0.std");
    // No error, ${...} matched to the final } and tried to search for '${HEAD'
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${${HEAD}.std", false),      "/tmp/file_instance0.std");
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${${HEAD}.std", true),       "/tmp/file_instance0.std");

    tr_sp -> instanceIndex = 1;
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", false),               "/tmp/file_instance1.std");
    tr_sp -> instanceIndex = 2;
    CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file.std", false),               "/tmp/file_instance2.std");

    // Can't actually test ${IMAModule} as the Expr is setup on load and has no set API:
    // CHECK_EQUAL(UTLDatalogMethod::TranslateDatalogFilename("/tmp/file${IMAModule}_test.std", false), "/tmp/file_instance0_test.std");
}

bool PreSetup(void)
{
    // unison managers
    UTL_DRIVER_MANAGER          *pDM = UTL_DRIVER_MANAGER::GetDriverManager();

    pDM->LoadDrivers( UTL_DRIVER_TYPE_GENERIC_APPS );
    //      these are the only physical drivers we need
    pDM->LoadDriver( "global_xs_digital" );
    if ( pDM->GetDriver( "global_xs_digital" ) == NULL ) {
        printf( "\n    Driver global_xs_digital failed to load\n" );
    }
    pDM->Initialize();

    return true;
}

SIMPLE_RUN_ALL()
