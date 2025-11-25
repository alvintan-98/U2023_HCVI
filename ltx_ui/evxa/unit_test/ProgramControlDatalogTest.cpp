#include <boost/test/unit_test.hpp>
#include "Fixtures.h"
#include <iostream>

using namespace std;

namespace {
    ProgramControl*         Program           = nullptr;
    BasicStateNotification* stateNotification = nullptr;

    void initVars()
    {
        Program           = StartUnisonFixture::Program.get();
        stateNotification = StartUnisonFixture::stateNotification.get();
    }

    void runProgram(int count)
    {
        for (int idx = 0; idx < count; ++idx)
        {
            stateNotification->clear();
            BOOST_TEST(Program->start() == EVXA::OK);
            BOOST_TEST(stateNotification->waitFor(EVX_PROGRAM_READY));
            stateNotification->waitFor(StateCallbackFlag::programRunDone);
        }
    }
}

void doSubLotSummaryTest()
{
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getLotTypeSummary() == EVX_LOT_SUMMARY);

    runProgram(2);
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");

    stateNotification->clear();
    BOOST_TEST(Program->setLotTypeSummary(EVX_SUBLOT_SUMMARY) == EVXA::OK);
    BOOST_TEST(Program->getLotTypeSummary() == EVX_SUBLOT_SUMMARY);
    BOOST_TEST(Program->outputPartialSummary() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(EVX_SUMMARY_COMPLETE));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::programChange) == "Summary Event Complete");

    // partial summary cleared the sublot to 0 and added the 2 to the final count
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    runProgram(2);
    // after 2 runs the sublot is at 2 and the final count is at 2
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    stateNotification->clear();
    BOOST_TEST(Program->outputFinalSummary() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(EVX_SUMMARY_COMPLETE));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::programChange) == "Summary Event Complete");

    // final summary clears the sublot and the lot counts
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");
}

void doLotSummaryTest()
{
    runProgram(2);
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");

    stateNotification->clear();
    BOOST_TEST(Program->getLotTypeSummary() == EVX_SUBLOT_SUMMARY);
    BOOST_TEST(Program->setLotTypeSummary(EVX_LOT_SUMMARY) == EVXA::OK);
    BOOST_TEST(Program->getLotTypeSummary() == EVX_LOT_SUMMARY);
    BOOST_TEST(Program->outputPartialSummary() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(EVX_SUMMARY_COMPLETE));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::programChange) == "Summary Event Complete");

    // partial summary cleared the sublot to 0 and added the 2 to the final count
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    runProgram(2);
    // after 2 runs the sublot is at 2 and the final count is at 2
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    stateNotification->clear();
    BOOST_TEST(Program->outputFinalSummary() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(EVX_SUMMARY_COMPLETE));
    BOOST_TEST(stateNotification->getLastMessage(StateCallbackFlag::programChange) == "Summary Event Complete");

    // final summary clears the sublot and the lot counts
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");
}

void doClearSummaryTest()
{
    runProgram(2);
    stateNotification->clear();
    BOOST_TEST(Program->outputPartialSummary() == EVXA::OK);
    BOOST_TEST(stateNotification->waitFor(EVX_SUMMARY_COMPLETE));
    runProgram(2);

    // after 2 runs the sublot is at 2 and the final count is at 2
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    BOOST_TEST(Program->clearPartialSummary() == EVXA::OK);
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "2");

    BOOST_TEST(Program->clearFinalSummary() == EVXA::OK);
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "0");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");
}

void doDisableSummaryTest()
{
    // Update Final means move results to final
    // Clear Partial means reset partial results
    // Clear Final means reset final results
    // Note: SummaryType::UpdateBreakout doesn't seem to be used anywhere
    BOOST_TEST(Program->setSummary(EVX_UpdateFinal, EVXA::OFF) == EVXA::OK);
    BOOST_TEST(Program->setSummary(EVX_ClearPartial, EVXA::OFF) == EVXA::OK);
    BOOST_TEST(Program->setSummary(EVX_ClearFinal, EVXA::OFF) == EVXA::OK);
    BOOST_TEST(Program->getSummary(EVX_UpdateFinal) == EVXA::OFF);
    BOOST_TEST(Program->getSummary(EVX_ClearPartial) == EVXA::OFF);
    BOOST_TEST(Program->getSummary(EVX_ClearFinal) == EVXA::OFF);

    runProgram(2);
    // sublot count is now 2, final is 0
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");

    // Since update final, clear final and clear partial are all off our results don't change after doing a summary
    BOOST_TEST(Program->getExpression("TestProgData.TotalPass", EVX_SHOW_VALUE) == "2");
    BOOST_TEST(Program->getExpression("TestProgData.TotalPassFinal", EVX_SHOW_VALUE) == "0");

    // restore values
    BOOST_TEST(Program->setSummary(EVX_UpdateFinal, EVXA::ON) == EVXA::OK);
    BOOST_TEST(Program->setSummary(EVX_ClearPartial, EVXA::ON) == EVXA::OK);
    BOOST_TEST(Program->setSummary(EVX_ClearFinal, EVXA::ON) == EVXA::OK);
    BOOST_TEST(Program->getSummary(EVX_UpdateFinal) == EVXA::ON);
    BOOST_TEST(Program->getSummary(EVX_ClearPartial) == EVXA::ON);
    BOOST_TEST(Program->getSummary(EVX_ClearFinal) == EVXA::ON);

    BOOST_TEST(Program->setSummaryType(EVX_COMPLETE_SUMMARY) == EVXA::OK);
}

void doSummaryTest()
{
    // clear any previous summary
    BOOST_TEST(Program->clearFinalSummary() == EVXA::OK);

    doSubLotSummaryTest();
    doLotSummaryTest();
    doClearSummaryTest();
    doDisableSummaryTest();
}

void ProgramControlDatalogTest()
{
    initVars();

    BOOST_TEST(Program->getDatalog() == EVX_FilterOff);
    BOOST_TEST(Program->setDatalog(EVX_FilterOn) == EVXA::OK);
    BOOST_TEST(Program->getDatalog() == EVX_FilterOn);

    BOOST_TEST(Program->getDefaultDatalog() == 0);       // buffered
    BOOST_TEST(Program->getDefaultDatalogBefore() == 0); // off
    BOOST_TEST(Program->setDefaultDatalog(1, 1) == EVXA::OK);
    BOOST_TEST(Program->getDefaultDatalog() == 1);       // immediate
    BOOST_TEST(Program->getDefaultDatalogBefore() == 1); // on

    BOOST_TEST(Program->getNumDatalogs() == 10);
    BOOST_TEST(Program->findDlogMethod("LTXC_Datalog:ASCII") == 0);
    BOOST_TEST(Program->findDlogMethod("LTXC_Datalog:STDFV4") == -1);
    BOOST_TEST(Program->addDlogClient((char*)"LTXC_Datalog:STDFV4", nullptr, EV_IO_TYPE_FILE, DFLT_FLUSH, 0, ":0.0", 1) == EVXA::OK);
    BOOST_TEST(Program->findDlogMethod("LTXC_Datalog:STDFV4") == 1);
    BOOST_TEST(Program->findDlogIndex() == 2); // find empty index

    BOOST_TEST(Program->getSampleFreq() == "1");
    BOOST_TEST(Program->setSampleFreq("5") == EVXA::OK);
    BOOST_TEST(Program->getSampleFreq() == "5");
    BOOST_TEST(Program->getSampleFreqForStream(0) == "5");
    BOOST_TEST(Program->setSampleFreqForStream(0, "1") == EVXA::OK);
    BOOST_TEST(Program->getSampleFreqForStream(0) == "1");

    BOOST_TEST(Program->getTestIdForStream(1, 0) == "#");
    BOOST_TEST(Program->setTestIdForStream(1, "10") == EVXA::OK);
    BOOST_TEST(Program->getTestIdForStream(1, 0) == "10");

    BOOST_TEST(Program->getDatalogFileFreq(1, 0) == "DlogFreq:Lot");
    BOOST_TEST(Program->setDatalogFileFreq(1, "DlogFreq:SubLot") == EVXA::OK);
    BOOST_TEST(Program->getDatalogFileFreq(1, 0) == "DlogFreq:SubLot");

    BOOST_TEST(Program->getDatalogFileDestination(1, 0) == "#");
    BOOST_TEST(Program->setDatalogFileDestination(1, "/tmp/tmp.std") == EVXA::OK);
    BOOST_TEST(Program->getDatalogFileDestination(1, 1) == "/tmp/tmp.std");
    BOOST_TEST(Program->setDatalogFileDestination(1, "") == EVXA::OK); // clear

    BOOST_TEST(Program->getDatalogType(1) == "");
    BOOST_TEST(Program->setDatalogType(1, "ILQA") == EVXA::OK);
    BOOST_TEST(Program->getDatalogType(1) == "Inline QA");

    vector<string> formats;
    if (StartUnisonFixture::isU1709Release() || StartUnisonFixture::isU4Release())
    {
        formats.push_back("LTXC_Datalog:ASCII");
        formats.push_back("LTXC_Datalog:STDFV4");
        formats.push_back("LTXC_Summary:ASCII");
    }
    else
    {
        formats.push_back("UnisonDatalog:ASCII");
        formats.push_back("UnisonDatalog:STDFV4");
        formats.push_back("UnisonRITdb:File");
        formats.push_back("UnisonRITdb:Stream");
    }
    BOOST_TEST(Program->getNumDatalogFormats() == formats.size());
    for (int idx = 0; idx < formats.size(); ++idx)
        BOOST_TEST(Program->getDatalogFormat(idx) == formats[idx]);

    BOOST_TEST(Program->getDatalogString(0, 1, 0) == formats[0]);      // 1: immediate
    BOOST_TEST(Program->getDatalogString(1, 2, 0) == formats[1]);      // 2: beffered
    BOOST_TEST(Program->getDatalogString(0, 0, 0) == "Dlog:FilterOn"); // 0: enable
    BOOST_TEST(Program->setDatalogString(0, 0, "Dlog:FilterOff") == EVXA::OK);
    BOOST_TEST(Program->getDatalogString(0, 0, 0) == "Dlog:FilterOff");
    BOOST_TEST(Program->setDatalogString(0, 0, "Dlog:FilterOn") == EVXA::OK);

    set<string> attributes = {
        "ASCIIDatalogInColumns:Disabled",
        "ASCIIOptimizeForUnscaledValues:Disabled",
        "ASCIIShortSummary:Disabled",
        "ASCIISummaryOnly:Disabled",
        "ASCIIWaferSublotSummary:Enabled",
        "AppendPinName:Enabled",
        "EnableDebugText:Disabled",
        "EnableScan2007:Disabled",
        "EnableVerbose:Enabled",
        "EnhancedFunctionalChars:Disabled",
        "PerSiteSummary:Enabled",
        "UnitAutoscaling:Disabled",
    };
    int numAttributes = Program->getNumDatalogAttributes(0);
    BOOST_TEST(numAttributes > 0);
    int numFound   = 0;
    int verboseIdx = -1;
    for (int idx = 0; idx < numAttributes; ++idx)
    {
        string attribute = Program->getDlogAttributeString(0, idx);
        if (attributes.count(attribute) == 1)
            ++numFound;
        if (attribute.find("EnableVerbose:") == 0)
            verboseIdx = idx;
    }
    BOOST_TEST(numFound == numAttributes);

    BOOST_REQUIRE(verboseIdx > 0);
    Program->setDlogAttribute(0, verboseIdx, false);
    BOOST_TEST(Program->getDlogAttributeString(0, verboseIdx) == "EnableVerbose:Disabled");

    doSummaryTest();
}

//     EVX_Filter getDatalog();
//     EVXAStatus setDatalog(EVX_Filter filter);

//     // Methods for datalog.
//     int getDefaultDatalog();
//     EVXAStatus setDefaultDatalog(int onOff, int is_immediate);
//     int getDefaultDatalogBefore();
//     const char *getDatalogString(int dlogIndex, int select, int displayMode);
//     EVXAStatus setDatalogString(int dlogIndex, int select, const char *dlogString);
//     int getNumDatalogs();
//     int getNumDatalogFormats();
//     const char *getDatalogFormat(int number);
//     int getNumDatalogAttributes(int column);
//     const char *getDlogAttributeString(int column, int attribute);
//     void setDlogAttribute(int column, int attribute, bool value);
//     int findDlogIndex(const char* datalogger_name = "");
//     int findDlogMethod(const char* datalogger_name);
//     EVXAStatus addDlogClient(char* datalogger_name,
//                              char* client_name = NULL,
//                              EV_IO_TYPE io_type = EV_IO_TYPE_FILE,
//                              EV_IO_FLUSH flush_type = DFLT_FLUSH,
//                              char* socket_path = 0,
//                              const char display_name[] = ":0.0",
//                              int buffered = 0,
//                              const char* enable_exp = "Dlog:FilterOn");
//     const char *getSampleFreq();
//     EVXAStatus setSampleFreq(const char *freq);
//     const char *getSampleFreqForStream(int dlogIndex);
//     EVXAStatus setSampleFreqForStream(int dlogIndex, const char *freq);
//     const char *getTestIdForStream(int dlogIndex, int displayMode);
//     EVXAStatus setTestIdForStream(int dlogIndex ,const char *freq);
//     const char *getDatalogFileFreq(int dlogIndex, int displayMode);
//     EVXAStatus setDatalogFileFreq(int dlogIndex, const char *ffreq);
//     const char *getDatalogFileDestination(int dlogIndex, int displayMode);
//     EVXAStatus setDatalogFileDestination(int dlogIndex, const char *fdest);
//     const char *getDatalogType(int dlogIndex);
//     EVXAStatus setDatalogType(int dlogIndex, const char *type);

//     // Methods for summaries.
//     ON_OFF_TYPE getSummary(EVX_SUMMARY_TYPE summaryType);
//     EVXAStatus setSummary(EVX_SUMMARY_TYPE summaryType, ON_OFF_TYPE onOff);
//     EVXAStatus setSummaryType(EVX_SUMMARY_QA_PROD summaryType);
//     EVXAStatus outputPartialSummary(WAIT_MODE waitMode = EVXA::WAIT);
//     EVXAStatus outputFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
//     EVXAStatus clearPartialSummary(WAIT_MODE waitmode = EVXA::WAIT);
//     EVXAStatus clearFinalSummary(WAIT_MODE waitmode = EVXA::WAIT);
//     EVX_LOT_TYPE_SUMMARY getLotTypeSummary( void );
//     EVXAStatus           setLotTypeSummary( EVX_LOT_TYPE_SUMMARY the_type );