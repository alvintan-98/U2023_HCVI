#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
#include "StateCallback.h"
#include "Fixtures.h"

using namespace std;
using namespace LTXC;

class DatalogManagerFixture : public StartUnisonFixture
{
public:
    DatalogManagerFixture()
        : StartUnisonFixture()
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))

    {
        manager().setStateCallback(stateCallback);

        while (!manager().testerSession().IsReady())
            usleep(100000);
    }

    shared_ptr<StateCallback> stateCallback;

    bool isU1909 = (!isU1709Release() && !isU5Release() && !isU4Release());
    bool isU1709 = isU1709Release();
};


BOOST_FIXTURE_TEST_SUITE(DatalogManagerTest, DatalogManagerFixture)

BOOST_AUTO_TEST_CASE(DatalogTest)
{
    // load test program
    stateCallback->clear();
    loadProgram("SimpleTest.una");

    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramLoaded);
    BOOST_TEST(stateCallback->haveFlag(LTXC::Uxi::StateNotification::ProgramLoaded));

    bool done = false;
    while (!done)
    {
        if (!manager().programServerUp())
            usleep(100000);
        else
            done = true;
    }
    if (!done)
        throw std::runtime_error("timed out waiting for program load to start");

    auto datalogManager = manager().datalogManager();

    Uxi::DatalogSetup dSetup = datalogManager.GetSetup(0);

    vector<bool> expectedAttributesValue0;

    if (isU1909)
        expectedAttributesValue0 = {false, false, false, false, true, true, false, false, false, false, true, false};
    else if (isU1709)
        expectedAttributesValue0 = {false, false, true, false, false, false, false, true, false};
    else
        expectedAttributesValue0 = {false, true, false, false, false, false, true, false};

    vector<bool> actualAttributesValue0;
    for (auto att : dSetup.attributes)
        actualAttributesValue0.push_back(att.value);

    if (isU1909)
        BOOST_TEST(dSetup.method.expr == "UnisonDatalog:ASCII");
    else if (isU1709)
        BOOST_TEST(dSetup.method.expr == "LTXC_Datalog:ASCII");

    BOOST_CHECK(dSetup.mode == Uxi::DatalogMode::Immediate);
    BOOST_CHECK(dSetup.type == Uxi::DatalogType::Production);
    BOOST_TEST(dSetup.enableExpression.expr == "(Default)");
    BOOST_TEST(dSetup.sampleFrequency == 1);
    BOOST_TEST(dSetup.testIdFilter.expr == "#");
    BOOST_TEST(dSetup.fileFrequency.expr == "DlogFreq:Lot");
    BOOST_TEST(dSetup.fileDestination.expr == "#");
    BOOST_CHECK_EQUAL_COLLECTIONS(actualAttributesValue0.begin(), actualAttributesValue0.end(), expectedAttributesValue0.begin(), expectedAttributesValue0.end());

    dSetup = datalogManager.GetSetup(1);

    vector<bool> expectedAttributesValue1;
    if (isU1909)
        expectedAttributesValue1 = {true, true, true, false, true, true, false, false, false, true, true, true};
    else if (isU1709)
        expectedAttributesValue1 = {true, true, true, false, false, false, true, true, true};
    else
        expectedAttributesValue1 = {true, true, false, false, false, true, true, true};

    vector<bool> actualAttributesValue1;
    for (auto att : dSetup.attributes)
        actualAttributesValue1.push_back(att.value);

    if (isU1909)
        BOOST_TEST(dSetup.method.expr == "UnisonDatalog:STDFV4");
    else if (isU1709)
        BOOST_TEST(dSetup.method.expr == "LTXC_Datalog:STDFV4");

    BOOST_CHECK(dSetup.mode == Uxi::DatalogMode::Immediate);
    BOOST_CHECK(dSetup.type == Uxi::DatalogType::Production);
    BOOST_TEST(dSetup.enableExpression.expr == "Dlog:FilterOn");
    BOOST_TEST(dSetup.sampleFrequency == 1);
    BOOST_TEST(dSetup.testIdFilter.expr == "#");
    BOOST_TEST(dSetup.fileFrequency.expr == "DlogFreq:SubLot");
    BOOST_TEST(dSetup.fileDestination.expr == "#");
    BOOST_CHECK_EQUAL_COLLECTIONS(actualAttributesValue1.begin(), actualAttributesValue1.end(), expectedAttributesValue1.begin(), expectedAttributesValue1.end());

    // datalog index 3 exists in uxi but should contain default values.
    // verify that method expr is "empty"
    dSetup = datalogManager.GetSetup(3);

    BOOST_TEST(dSetup.method.expr == "");

    // end of verifying already defined data

    ///////////////////////////////////////////////////

    auto methods = datalogManager.GetDatalogMethods();
    if (isU1909)
        BOOST_TEST(methods.size() == 4); // 4 possible choices: {UnisonDatalog:ASCII, UnisonDatalog:STDFV4, UnisonRITdb:File, UnisonRITdb:Stream}
    else if (isU1709)
        BOOST_TEST(methods.size() == 3); // 4 possible choices: {LTXC_Datalog:ASCII, LTXC_Datalog:STDFV4, somethingelse}

    // Datalog Filter Get/Set Test
    BOOST_CHECK(datalogManager.GetDatalogFilter() == LTXC::Uxi::DatalogFilter::Off);
    datalogManager.SetDatalogFilter(LTXC::Uxi::DatalogFilter::On);
    BOOST_CHECK(datalogManager.GetDatalogFilter() == LTXC::Uxi::DatalogFilter::On);
    datalogManager.SetDatalogFilter(LTXC::Uxi::DatalogFilter::Fail);
    BOOST_CHECK(datalogManager.GetDatalogFilter() == LTXC::Uxi::DatalogFilter::Fail);

    // Scan Fail Count Get/Set Test
    BOOST_TEST(datalogManager.GetScanFailcount() == 12);
    datalogManager.SetScanFailcount(10);
    BOOST_TEST(datalogManager.GetScanFailcount() == 10);

    // Function Fail Count Get/Set Test
    BOOST_TEST(datalogManager.GetFunctionFailcount() == 16);
    datalogManager.SetFunctionFailcount(14);
    BOOST_TEST(datalogManager.GetFunctionFailcount() == 14);

    // Collection Get/Set Test
    BOOST_TEST(datalogManager.GetCollectTestSummaryInfo() == true);
    datalogManager.SetCollectTestSummaryInfo(false);
    BOOST_TEST(datalogManager.GetCollectTestSummaryInfo() == false);

    int index = 0;
    // test get/set test id filter
    BOOST_TEST(datalogManager.GetTestIdFilter(index, Uxi::DatalogDisplayMode::Expression) == "#");
    BOOST_TEST(datalogManager.GetTestIdFilter(index, Uxi::DatalogDisplayMode::Value) == "");
    datalogManager.SetTestIdFilter(index, "123456"); // updates expression and value ???
    BOOST_TEST(datalogManager.GetTestIdFilter(index, Uxi::DatalogDisplayMode::Expression) == "123456");
    BOOST_TEST(datalogManager.GetTestIdFilter(index, Uxi::DatalogDisplayMode::Value) == "123456");

    // test get/set file destination
    BOOST_TEST(datalogManager.GetFileDestination(index, Uxi::DatalogDisplayMode::Expression) == "#");
    BOOST_TEST(datalogManager.GetFileDestination(index, Uxi::DatalogDisplayMode::Value) == "");
    datalogManager.SetFileDestination(index, "/u/to/fake/destination"); // updates expression and value ???
    BOOST_TEST(datalogManager.GetFileDestination(index, Uxi::DatalogDisplayMode::Expression) == "#");
    BOOST_TEST(datalogManager.GetFileDestination(index, Uxi::DatalogDisplayMode::Value) == "/u/to/fake/destination");

    // test get/set file frequency
    BOOST_TEST(datalogManager.GetFileFrequency(index, Uxi::DatalogDisplayMode::Expression) == "DlogFreq:Lot");
    BOOST_TEST(datalogManager.GetFileFrequency(index, Uxi::DatalogDisplayMode::Value) == "DlogFreq:Lot");
    datalogManager.SetFileFrequency(index, "DlogFreq:Wafer"); // updates expression and value ???
    BOOST_TEST(datalogManager.GetFileFrequency(index, Uxi::DatalogDisplayMode::Expression) == "DlogFreq:Wafer");
    BOOST_TEST(datalogManager.GetFileFrequency(index, Uxi::DatalogDisplayMode::Value) == "DlogFreq:Wafer");

    // test get/set dataviewer destination
    BOOST_TEST(manager().iostreamManager().GetDatalogDataviewerDestination(index) == "DataViewerDefault");
    BOOST_TEST(manager().iostreamManager().GetDatalogDataviewerDestination(1) == "");
    BOOST_TEST(manager().iostreamManager().GetDatalogDataviewerDestination(2) == "DataViewerDefault");
    std::vector<LTXC::Uxi::StreamType> streams;
    streams = manager().iostreamManager().GetStreams("Dlog0DataViewer", LTXC::Uxi::IOType::DataViewer);
    BOOST_CHECK(std::find(streams.begin(), streams.end(), LTXC::Uxi::StreamType::UserDatalog0) == streams.end());
    manager().iostreamManager().SetDatalogDataviewerDestination(index, "Dlog0DataViewer");
    BOOST_TEST(manager().iostreamManager().GetDatalogDataviewerDestination(index) == "Dlog0DataViewer");
    streams = manager().iostreamManager().GetStreams("Dlog0DataViewer", LTXC::Uxi::IOType::DataViewer);
    BOOST_CHECK(std::find(streams.begin(), streams.end(), LTXC::Uxi::StreamType::UserDatalog0) != streams.end());

    // test get/set method
    if (isU1909)
    {
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Expression) == "UnisonDatalog:ASCII");
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Value) == "UnisonDatalog:ASCII");
        datalogManager.SetMethod(index, "UnisonDatalog:STDFV4"); // updates expression and value ???
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Expression) == "UnisonDatalog:STDFV4");
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Value) == "UnisonDatalog:STDFV4");
    }
    else if (isU1709)
    {
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Expression) == "LTXC_Datalog:ASCII");
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Value) == "LTXC_Datalog:ASCII");
        datalogManager.SetMethod(index, "LTXC_Datalog:STDFV4"); // updates expression and value ???
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Expression) == "LTXC_Datalog:STDFV4");
        BOOST_TEST(datalogManager.GetMethod(index, Uxi::DatalogDisplayMode::Value) == "LTXC_Datalog:STDFV4");
    }

    // test get/set method
    BOOST_CHECK(datalogManager.GetMode(index) == Uxi::DatalogMode::Immediate);
    datalogManager.SetMode(index, Uxi::DatalogMode::Buffered); // updates expression and value ???
    BOOST_CHECK(datalogManager.GetMode(index) == Uxi::DatalogMode::Buffered);

    // test get/set enable
    BOOST_TEST(datalogManager.GetEnable(index, Uxi::DatalogDisplayMode::Expression) == "(Default)"); // Dlog:FilterOn
    BOOST_TEST(datalogManager.GetEnable(index, Uxi::DatalogDisplayMode::Value) == "(Default)");
    datalogManager.SetEnable(index, "Dlog:FailOnly"); // updates expression and value ???
    BOOST_TEST(datalogManager.GetEnable(index, Uxi::DatalogDisplayMode::Expression) == "Dlog:FailOnly");
    BOOST_TEST(datalogManager.GetEnable(index, Uxi::DatalogDisplayMode::Value) == "Dlog:FailOnly");

    // test get/set method
    BOOST_TEST(datalogManager.GetSampleFrequency(index) == "1");
    datalogManager.SetSampleFrequency(index, "12"); // updates expression and value ???
    BOOST_TEST(datalogManager.GetSampleFrequency(index) == "12");

    // test get/set type
    BOOST_CHECK(datalogManager.GetType(index) == Uxi::DatalogType::Production);
    datalogManager.SetType(index, Uxi::DatalogType::InlineQA); // updates expression and value ???
    BOOST_CHECK(datalogManager.GetType(index) == Uxi::DatalogType::InlineQA);

    // test get/set attributes
    auto         datalogAttributes = datalogManager.GetAttributes(index);
    vector<bool> datalogAttValues;
    for (long unsigned int i = 0; i < datalogAttributes.size(); ++i)
    {
        datalogAttValues.push_back(datalogAttributes[i].value);
        // after setting actual value that is returned from una file, update all values to true for testing
        datalogAttributes[i].value = true;
        datalogManager.SetAttribute(index, datalogAttributes[i].name, datalogAttributes[i].value);
    }

    BOOST_CHECK_EQUAL_COLLECTIONS(datalogAttValues.begin(), datalogAttValues.end(), expectedAttributesValue0.begin(), expectedAttributesValue0.end());

    // update attributes
    // IMPORTANT!!!: If any of the values for datalog at index 0 are changed, the testing below will fail
    datalogAttributes = datalogManager.GetAttributes(index);
    for (auto att : datalogAttributes)
        BOOST_TEST(att.value == true); // if any of these fail, then setAttributes function did not update data correctly

    // after updating data in datalog at index 0, verify that the data returned from DatalogManager::GetDatalog(index), returns the updated data
    auto updatedDatalog = datalogManager.GetSetup(0);


    if (isU1909)
        expectedAttributesValue0 = {true, true, true, true, true, true, true, true, true, true, true, true};
    else if (isU1709)
        expectedAttributesValue0 = {true, true, true, true, true, true, true, true, true};
    else
        expectedAttributesValue0 = {true, true, true, true, true, true, true, true};

    actualAttributesValue0 = {};
    for (auto att : updatedDatalog.attributes)
        actualAttributesValue0.push_back(att.value);

    if (isU1909)
        BOOST_TEST(updatedDatalog.method.expr == "UnisonDatalog:STDFV4");
    else if (isU1709)
        BOOST_TEST(updatedDatalog.method.expr == "LTXC_Datalog:STDFV4");
    BOOST_CHECK(updatedDatalog.mode == Uxi::DatalogMode::Buffered);
    BOOST_CHECK(updatedDatalog.type == Uxi::DatalogType::InlineQA);
    BOOST_TEST(updatedDatalog.enableExpression.expr == "Dlog:FailOnly");
    BOOST_TEST(updatedDatalog.sampleFrequency == 12);
    BOOST_TEST(updatedDatalog.testIdFilter.expr == "123456");
    BOOST_TEST(updatedDatalog.fileFrequency.expr == "DlogFreq:Wafer");
    BOOST_TEST(updatedDatalog.fileDestination.expr == "#");
    BOOST_CHECK_EQUAL_COLLECTIONS(actualAttributesValue0.begin(), actualAttributesValue0.end(), expectedAttributesValue0.begin(), expectedAttributesValue0.end());
}

BOOST_AUTO_TEST_SUITE_END()
