#include "Unison.h"
#include <unit_test/LtxUtso.h>
#include <iostream>

namespace ILQATestData
{
    extern size_t currentRun;
    extern size_t maxRuns;
    extern size_t ilqaCount;
    extern size_t prodCount;
    extern bool   sampleAllSites;
    extern bool   resetInIlqa;
}
namespace
{
    const size_t passingSites = 3;
    int remainingParts = -1;
    int remainingRuns = -1;
    int interval = -1;
    int retestCount = -1;

    size_t ilqaCountForReset = 0;
}

TMResultM ILQAFunc1()
{
    IMPORT_UT_CONTEXT();
    CHECK_EQUAL(ActiveSites.GetNumSites(), 4);

    //std::cout << "Production: " << ILQATestData::currentRun << std::endl;

    CHECK(ILQATestData::currentRun < ILQATestData::maxRuns);

    FloatM mval(4.2), min(4), max(5);
    UTL_DLOG::Value(UTL_VOID, mval, min, max);

    if (ILQATestData::currentRun == 0)
    {
        LimitTable table("ILQALimitTable1");
        FlowControlInfo info = table.GetFlowControlInfo();
        remainingParts = info.QAStartAfter + 1;
        remainingRuns = info.QAStopAfter;
        interval = info.QAInterval;
        retestCount = info.QARetestCount;
    }

    ILQATestData::prodCount += 1;
    remainingParts -= passingSites;
    ilqaCountForReset = 0;

    TMResultM result;
    result[SITE_1] = TM_PASS;
    result[SITE_2] = TM_PASS;
    result[SITE_3] = TM_PASS;
    result[SITE_4] = TM_FAIL;
    return result;
}

TMResultM ILQAFunc2()
{
    IMPORT_UT_CONTEXT();
    if (ILQATestData::sampleAllSites)
    {
        size_t siteCnt;
        // one site passed in the 1st retest, 1 in last retest (Note1 below)
        // so this means 1st retest(s) have 2 active (failing) sites and last 
        // retest still has one
        if (ilqaCountForReset > retestCount)
            siteCnt = 1;
        else if (ilqaCountForReset > 1)
            siteCnt = 2;
        else
            siteCnt = passingSites;
        CHECK_EQUAL(ActiveSites.GetNumSites(), siteCnt);
    }
    else
        CHECK_EQUAL(ActiveSites.GetNumSites(), 1);

    //std::cout << "ILQA: " << ILQATestData::currentRun << std::endl;

    if (!ILQATestData::sampleAllSites)
    {
        FloatM mval(2.4), min(4), max(5);
        UTL_DLOG::Value(UTL_VOID, mval, min, max);
    }

    CHECK(remainingParts <= 0);
    CHECK(remainingRuns > 0);
    
    if (ilqaCountForReset == retestCount)
    {
        remainingRuns -= 1;
        remainingParts += interval;
        ILQATestData::ilqaCount += (ILQATestData::sampleAllSites ? passingSites : 1);
    }
    CHECK(ilqaCountForReset <= retestCount);
    ilqaCountForReset += 1;

    TMResultM result;
    result[SITE_1] = TM_FAIL;
    result[SITE_2] = TM_FAIL;
    result[SITE_3] = TM_FAIL;
    result[SITE_4] = TM_FAIL;

    // Note1: make one site to pass in ilqa retests
    if (ILQATestData::sampleAllSites && ilqaCountForReset > 1)
        result[SITE_1] = TM_PASS;
    if (ILQATestData::sampleAllSites && ilqaCountForReset > retestCount)
        result[SITE_2] = TM_PASS; // let site 2 pass on last retest
    return result;
}

extern void emulateReportError();

TMResultM ILQAFunc3()
{
    IMPORT_UT_CONTEXT();
    CHECK_EQUAL(ActiveSites.GetNumSites(), 4);

    //std::cout << "ILQAFunc3: "
    //          << (RunTime.GetCurrentExecutionMode() == ILQA_EXECUTION ? "ILQA" : "PROD") << std::endl;

    auto execMode = RunTime.GetCurrentExecutionMode();
    if (execMode == ILQA_EXECUTION)
        ++ILQATestData::ilqaCount;
    else
        ++ILQATestData::prodCount;

    FloatM mval(4.2), min(4), max(5);
    UTL_DLOG::Value(UTL_VOID, mval, min, max);

    if (ILQATestData::resetInIlqa)
    {
        if (execMode == ILQA_EXECUTION)
            //ERR.ReportError(ERR_GENERIC_CRITICAL, "Error in ILQA run", IntS(0), SITE_1, UTL_VOID);
            emulateReportError();
    }
    else if (execMode != ILQA_EXECUTION && ILQATestData::prodCount == 2)
        //ERR.ReportError(ERR_GENERIC_CRITICAL, "Error in PROD run", IntS(2), SITE_1, UTL_VOID);
        emulateReportError();

    return TM_PASS;
}

TMResultM SPR182040_Exec()
{
    IMPORT_UT_CONTEXT();
    CHECK_EQUAL(ActiveSites.GetNumSites(), 4);

    auto execMode = RunTime.GetCurrentExecutionMode();
    if (execMode == ILQA_EXECUTION)
        ++ILQATestData::ilqaCount;
    else
        ++ILQATestData::prodCount;

    FloatM mval(4.2), min(4), max(5);
    UTL_DLOG::Value(UTL_VOID, mval, min, max);

    if (ILQATestData::resetInIlqa)
    {
        if (execMode == ILQA_EXECUTION)
            emulateReportError();
    }
    else if (execMode != ILQA_EXECUTION && ILQATestData::prodCount == 2)
        emulateReportError();
    return TM_PASS;
}

namespace SamplingTestData
{
    extern bool ran;
}

TMResultM SamplingFunc1(TestGroup myGroup, const LimitStruct & myStruct)
{
    IMPORT_UT_CONTEXT();
    myGroup.RegisterLimitStruct(0, myStruct);
    SamplingTestData::ran = true;
    CHECK(RunTime.LimitStructActive(myStruct));
    return TM_PASS;
}

namespace EndOfSiteRunInfo
{
    extern bool ran;
    extern int runNum;
    extern int getNumActiveSites(); 
}

TMResultM EndOfSiteTestFunc1()
{
    TMResultM result;
    result[SITE_1] = TM_FAIL;
    result[SITE_2] = TM_FAIL;
    result[SITE_3] = TM_FAIL;
    result[SITE_4] = TM_PASS;
    return EndOfSiteRunInfo::runNum % 2 ? result : TM_PASS;
}

TMResultM EndOfSiteTestFunc2()
{
    TMResultM result;
    result[SITE_1] = TM_PASS;
    result[SITE_2] = TM_PASS;
    result[SITE_3] = TM_PASS;
    result[SITE_3] = TM_FAIL;
    return EndOfSiteRunInfo::runNum % 3 ? TM_PASS : result;
}

TMResultM HandleEndOfSite1()
{
  TMResultM result = TM_PASS;
  EndOfSiteRunInfo::ran = true;
  EndOfSiteRunInfo::runNum += 1;
  return result;
}

namespace EndOfSiteData
{
    extern void checkActiveDigital(const std::string &msg);
}

TMResultM TestFunc_1()
{
    EndOfSiteData::checkActiveDigital("TestFunc_1");
    DIGITAL.ClearAllSends();
    return TM_PASS;
}

TMResultM TestFunc_2()
{
    EndOfSiteData::checkActiveDigital("TestFunc_2");
    TMResultM result;
    result[SITE_1] = TM_PASS;
    result[SITE_2] = TM_PASS;
    result[SITE_3] = TM_PASS;
    result[SITE_4] = TM_FAIL;
    return result;
}

TMResultM EndSiteFunc_1()
{
    EndOfSiteData::checkActiveDigital("EndSiteFunc_1");
    return TM_PASS;
}

// Without the fix from SPR 187722, this would call into the paho mqtt code and segfault
// This test verifies we aren't exporting this symbol into user applibs
extern "C" {
    void writeData()
    {

    }
}

TMResultM TestFunc()
{
    writeData();
    return TM_PASS;
}
