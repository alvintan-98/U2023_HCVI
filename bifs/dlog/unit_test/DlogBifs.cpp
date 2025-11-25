// ****************************** Unison ***************************************
// DlogBifs.cpp
// Unit test code for dlog bifs
// Note that the content of the dlog bifs is heavily tested in:
// /vobs/objects/datalog/unit_test/DLOGTestEUTLib.cpp
// ****************************** Unison ***************************************

#include <BaseObjSupport.h>
#include <Unison.h>		// global definitions 
#include <unit_test/LtxSutMacros.h>



// ***************************************************************************** 
#include <sys/time.h>

double ev_GetTime ()
    {
    struct timeval value;
    double Ret = 0.0;
    if (gettimeofday(&value, NULL) == 0)  {
    Ret = ((double) value.tv_sec + ((double) value.tv_usec * 1e-6));
    }
    return Ret;
    }

// *****************************************************************************

TEST(DefaultArguments)
    {
    PinML Pins(UTL_VOID);
    IntM1D Value(10,1);
    IntM1D LowLimit(10,1);
    IntM1D HighLimit(10,1);
    StringS Units("MV");
    StringS Comment("Comment");
    StringS FailBin("Fail");
    BoolM1D ORFail (10, true);
    IntS MinorID(1);
    ExpectedResultS ExpectedResult = ER_PASS;
    BoolS DLOGEnable = true;
    TMResultM get_val;
    
    CHECK_EQUAL(UTL_DLOG::GetNumTestsExecuted(), 0);

    get_val = DLOG.Value(Pins, Value, LowLimit, HighLimit);
    get_val = DLOG.Value(Pins, Value, LowLimit, HighLimit, Units, Comment);

    CHECK_EQUAL(UTL_DLOG::GetNumTestsExecuted(), 2);

    void UTL_ResetDlogNumTestsExecuted();
    UTL_ResetDlogNumTestsExecuted();
    CHECK_EQUAL(UTL_DLOG::GetNumTestsExecuted(), 0);

    // These tests fail with Invalid bin due to Fail not being a valid BinObj:
    // get_val = DLOG.Value(Pins, Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail);
    // get_val = DLOG.Value(Pins, Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult);
    // get_val = DLOG.Value(Pins, Value, LowLimit, HighLimit, Units, Comment, FailBin, ORFail, MinorID, ExpectedResult, true);
    // 
    // Thorough testing is instead done in /vobs/objects/datalog/unit_test/
    }

    
// Summary BIFs are tested parially: only failed calls(returned value is false) 
TEST(DlogSummary)
{
    BoolS state;
    state = DLOG.OutputSummary(SUMMARY_LOT,SUMMARY_FINAL);
    CHECK_EQUAL(state, false);
    state = DLOG.SummaryEvent();
    CHECK_EQUAL(state, false);
    state = DLOG.EndOfLotEvent();
    CHECK_EQUAL(state, false);
    state = DLOG.EndOfWaferEvent();
    CHECK_EQUAL(state, false);
    
    // Partial testing using EUT was implented using attached files in the SPR 139132
    // In OptTool: loaded summary.una file and called functions from summarybifs.cpp
    //  1 in the SubFlow OnStart -  the functions failed, there are warning messages in ErrorTool 
    //  2 in the SubFlow OnAfterBin - the summary log of the functions is watched in the DataViewer 

}

TEST(AccumulateResults)
{
    TMResultM oldResults(TM_PASS);
    TMResultM newResults(TM_FAIL);
    
    DLOG.AccumulateResults(oldResults, newResults);
    
    CHECK_EQUAL(oldResults, TMResultM(TM_FAIL));
    
    oldResults[SITE_1] = TM_NOTEST;
    oldResults[SITE_2] = TM_PARAM_FAIL;
    oldResults[SITE_3] = TM_FAIL;
    oldResults[SITE_4] = TM_PASS;

    newResults[SITE_1] = TM_REPAIRABLE;
    newResults[SITE_2] = TM_PASS;
    newResults[SITE_3] = TM_NOTEST;
    newResults[SITE_4] = TM_TIMEOUT;

    DLOG.AccumulateResults(oldResults, newResults);

    CHECK_EQUAL(oldResults[SITE_1], TM_REPAIRABLE);
    CHECK_EQUAL(oldResults[SITE_2], TM_PARAM_FAIL);
    CHECK_EQUAL(oldResults[SITE_3], TM_FAIL);
    CHECK_EQUAL(oldResults[SITE_4], TM_TIMEOUT);

    oldResults = TM_TIMEOUT;
    newResults = TM_PASS;

    DLOG.AccumulateResults(oldResults, newResults);

    CHECK_EQUAL(oldResults, TMResultM(TM_TIMEOUT));
}

//==============================================================================
//   Support
//==============================================================================
bool SetupSites()
    {
    SITE arr1[MAX_SUPPORTED_SITES];
    arr1[0] = SITE_1;
    arr1[3] = SITE_4;
    arr1[2] = SITE_3;
    arr1[1] = SITE_2;
    utl_Sites::SetLoadedSites(arr1, 4);
    return true;
    }

SIMPLE_RUN_ALL_WITH_SETUP(SetupSites);

