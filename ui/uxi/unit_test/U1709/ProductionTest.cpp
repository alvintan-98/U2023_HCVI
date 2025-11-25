#include <boost/test/unit_test.hpp>
#include "uxi/UxiManager.h"
#include "Fixtures.h"
#include "StateCallback.h"
#include "comm_utils/ProcessInfo.h"
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <stdio.h>
#include <limits.h>
using namespace std;
using namespace LTXC;


namespace
{
    bool is_curi_installed()
    {
        return (system("/usr/bin/yum list installed unison_curi* 2> /dev/null") == 0);
    }
    void testBinInfo(const vector<Uxi::BinInfo>& binInfo, const vector<Uxi::BinInfo>& expectedBinMapInfo)
    {
        // iterate over expected and actual values to compare
        // There are shorter ways to do this, but this should provide userful output in case of a failure
        auto expectedIter = expectedBinMapInfo.begin();
        auto actualIter   = binInfo.begin();
        for (; expectedIter != expectedBinMapInfo.end() && actualIter != binInfo.end();
            ++expectedIter, ++actualIter)
        {
            BOOST_TEST_CONTEXT(expectedIter->name)
            {
                BOOST_TEST(expectedIter->name == actualIter->name, expectedIter->name << " should be equal to " << actualIter->name);
                BOOST_TEST(expectedIter->count == actualIter->count);
                BOOST_TEST(expectedIter->hardBin == actualIter->hardBin, expectedIter->name << " hardbin " << expectedIter->hardBin << " != " << actualIter->hardBin);
                BOOST_TEST(expectedIter->softBin == actualIter->softBin);
                BOOST_TEST(expectedIter->type == actualIter->type);
                BOOST_TEST(expectedIter->isPass == actualIter->isPass);
                BOOST_TEST(expectedIter->color == actualIter->color);
            }
        }
        BOOST_CHECK(expectedIter == expectedBinMapInfo.end() && actualIter == binInfo.end());
    }

    void testWaferCoords(const vector<Uxi::WaferCoordinate>& waferCoords, const vector<Uxi::WaferCoordinate>& expectedWaferCoords)
    {
        // iterate over expected and actual values to compare
        // There are shorter ways to do this, but this should provide userful output in case of a failure
        auto expectedIter = expectedWaferCoords.begin();
        auto actualIter   = waferCoords.begin();
        for (; expectedIter != expectedWaferCoords.end() && actualIter != waferCoords.end();
            ++expectedIter, ++actualIter)
        {
            BOOST_TEST(expectedIter->enabled == actualIter->enabled);
            // Only care about the site coordinates if it is enabled
            if (actualIter->enabled == true)
            {
                BOOST_TEST(expectedIter->x == actualIter->x);
                BOOST_TEST(expectedIter->y == actualIter->y);
            }
        }
        BOOST_CHECK(expectedIter == expectedWaferCoords.end() && actualIter == waferCoords.end());
    }
}

// Production interface test plan

class ProdStreamCallback : public LTXC::Uxi::StreamCallbackServant
{
public:
    ProdStreamCallback() {}


    virtual void Message(LTXC::Uxi::TimestampData&&,
                         std::string&&         MessageStr,
                         int32_t               /* MessageSerialNumber */,
                         bool                  /* ResponseNeeded */,
                         int32_t               /* Module */,
                         LTXC::Uxi::StreamType /* Source */)
    {
        lock_guard<std::mutex> lg(mutex);
        messagesString += MessageStr;
    }
    void clear()
    {
        lock_guard<std::mutex> lg(mutex);
        messagesString.clear();
    }

    std::string messages()
    {
        lock_guard<std::mutex> lg(mutex);
        return messagesString;
    }

private:
    std::mutex  mutex;
    std::string messagesString;
};

std::ostream& operator<<(std::ostream& out, const Uxi::BinInfo& binInfo)
{
    out << "(" << binInfo.name << ", count=" << binInfo.count << ", hardbin=" << binInfo.hardBin << ", softbin=" << binInfo.softBin << ", type=" << binInfo.type << ")";
    return out;
}
////////////////////////////////////////////////////////////////////////////////
//
template <typename T>
std::ostream& operator<<(std::ostream& out, const vector<T>& value)
{
    out << " [";
    for (const auto& item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}

std::string getLineWithString(std::string matchString, std::string searchString)
{
    size_t startPos = searchString.find(matchString);
    size_t endPos   = searchString.find('\n', startPos);
    return searchString.substr(startPos, (endPos - startPos));
}

// Specialize the LoadProgramFixture with the specific test program that we want to be loaded
struct ProductionProgramFixture : public LoadProgramFixture
{
    ProductionProgramFixture()
        : LoadProgramFixture("production/ProductionTest.una")
        , stateCallback(shared_ptr<StateCallback>(new StateCallback()))
        , streamCallback(shared_ptr<ProdStreamCallback>(new ProdStreamCallback()))
        , programEventsCallback(shared_ptr<ProgramEventsCallback>(new ProgramEventsCallback()))
    {
        manager().setStateCallback(stateCallback);
        manager().setStreamCallback(streamCallback);
        manager().setProgramEventsCallback(programEventsCallback);
    }

    void runProgram(int count)
    {
        for (int i = 0; i < count; ++i)
        {
            stateCallback->clear();
            manager().programSession().Start();
            stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
        }
    }

    shared_ptr<StateCallback>      stateCallback;
    shared_ptr<ProdStreamCallback> streamCallback;
    shared_ptr<ProgramEventsCallback> programEventsCallback;

    bool isU5U4 = (isU5Release() || isU4Release());
};

BOOST_FIXTURE_TEST_SUITE(ProductionTestSuite, ProductionProgramFixture)

BOOST_AUTO_TEST_CASE(ProductionTest)
{
    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // std::vector<LTXC::Uxi::BinInfo> GetBinInfo();
    //     Bin Info can be compared against known expected values from the una file

    // These are the bins defined in our una file
    // vector<Uxi::BinInfo> expectedAllBinInfo = {
    //     {"NullBin", 0, -1, -1, "FAIL", false, 0},
    //     {"evResetBin", 0, -1, -1, "FAIL", false, 2},
    //     {"evDefaultBin", 0, -1, -1, "FAIL", false, 2},
    //     {"myTestBin", 0, 0, 57, "PASS", true, 7}};

    vector<Uxi::BinInfo> expectedBinMapInfo = {
        {"evResetBin", 0, 0, -1, "FAIL", false, 2},
        {"evDefaultBin", 0, 0, -1, "FAIL", false, 2},
        {"myTestBin", 0, 0, 57, "PASS", true, 7}};

    // Make the call to get the bin info
    while (manager().production() == false)
        usleep(10000);
    BOOST_TEST_CONTEXT("Initial Bin Map")
    {
        testBinInfo(manager().production().GetBinInfo(), expectedBinMapInfo);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // std::string GetLotInformation(LTXC::Uxi::LotInfoType Type);
    // void SetLotInformation(LTXC::Uxi::LotInfoType Type, const std::string &Information);
    //     implementations are in /vobs/src/utlrt/EAL/enVaccessLib_Edit.cxx

    struct LotTypeStruct
    {
        string            name;           // string representation of the field
        Uxi::LotInfoType  type;           // enum value of the field
        string            expressionName; // the named expression in TestProgData associated with this field
        LTXC::Uxi::StateNotification flag;           // stateCallback flag for the associated notification if there is one
    };


    vector<LotTypeStruct> lotInfos = {
        {"Device", Uxi::LotInfoType::Device, "TestProgData.Device", LTXC::Uxi::StateNotification::NoFlag},
        {"NextSerial", Uxi::LotInfoType::NextSerial, "TestProgData.NextSerial", LTXC::Uxi::StateNotification::NoFlag},
        {"LotId", Uxi::LotInfoType::LotId, "TestProgData.LotId", LTXC::Uxi::StateNotification::LotIdChanged},
        {"SublotId", Uxi::LotInfoType::SublotId, "TestProgData.SublotId", LTXC::Uxi::StateNotification::SublotIdChanged},
        {"LotState", Uxi::LotInfoType::LotState, "TestProgData.LotStatusTest", LTXC::Uxi::StateNotification::NoFlag},
        {"LotStatus", Uxi::LotInfoType::LotStatus, "TestProgData.LotStatus", LTXC::Uxi::StateNotification::NoFlag},
        {"LotDescription", Uxi::LotInfoType::LotDescription, "TestProgData.LotDesc", LTXC::Uxi::StateNotification::NoFlag},
        {"ProductId", Uxi::LotInfoType::ProductId, "TestProgData.ProdId", LTXC::Uxi::StateNotification::NoFlag},
        {"FabricationId", Uxi::LotInfoType::FabricationId, "TestProgData.FabId", LTXC::Uxi::StateNotification::NoFlag},
        {"WaferId", Uxi::LotInfoType::WaferId, "TestProgData.WaferId", LTXC::Uxi::StateNotification::NoFlag},
        {"ProberHandlerId", Uxi::LotInfoType::ProberHandlerId, "TestProgData.PHID", LTXC::Uxi::StateNotification::NoFlag},
        {"User", Uxi::LotInfoType::User, "TestProgData.User", LTXC::Uxi::StateNotification::NoFlag},
        {"StartTime", Uxi::LotInfoType::StartTime, "TestProgData.LotStartTime", LTXC::Uxi::StateNotification::NoFlag},
        {"Operator", Uxi::LotInfoType::Operator, "TestProgData.Operator", LTXC::Uxi::StateNotification::OperatorChanged},
        {"Shift", Uxi::LotInfoType::Shift, "TestProgData.Shift", LTXC::Uxi::StateNotification::NoFlag},
        {"Head", Uxi::LotInfoType::Head, "TestProgData.Head", LTXC::Uxi::StateNotification::NoFlag},
        {"TestMode", Uxi::LotInfoType::TestMode, "TestProgData.TestMode", LTXC::Uxi::StateNotification::NoFlag},
        {"ProtectionCode", Uxi::LotInfoType::ProtectionCode, "TestProgData.ProtectionCode", LTXC::Uxi::StateNotification::NoFlag},
        {"CommandMode", Uxi::LotInfoType::CommandMode, "TestProgData.CommandMode", LTXC::Uxi::StateNotification::NoFlag},
        {"TcName", Uxi::LotInfoType::TcName, "TestProgData.TcName", LTXC::Uxi::StateNotification::NoFlag},
        {"TesterType", Uxi::LotInfoType::TesterType, "TestProgData.TesterType", LTXC::Uxi::StateNotification::NoFlag},
        {"Filename", Uxi::LotInfoType::Filename, "TestProgData.FileName", LTXC::Uxi::StateNotification::NoFlag},
        {"FilenameRev", Uxi::LotInfoType::FilenameRev, "TestProgData.FileNameRev", LTXC::Uxi::StateNotification::NoFlag},
        {"SystemName", Uxi::LotInfoType::SystemName, "TestProgData.SystemName", LTXC::Uxi::StateNotification::NoFlag},
        {"TargetName", Uxi::LotInfoType::TargetName, "TestProgData.TargetName", LTXC::Uxi::StateNotification::NoFlag},
        {"TestPhase", Uxi::LotInfoType::TestPhase, "TestProgData.TestPhase", LTXC::Uxi::StateNotification::NoFlag},
        {"TestTemp", Uxi::LotInfoType::TestTemp, "TestProgData.TestTemp", LTXC::Uxi::StateNotification::NoFlag},
        {"UserText", Uxi::LotInfoType::UserText, "TestProgData.UserText", LTXC::Uxi::StateNotification::NoFlag},
        {"AuxDataFile", Uxi::LotInfoType::AuxDataFile, "TestProgData.AuxDataFile", LTXC::Uxi::StateNotification::NoFlag},
        {"Package", Uxi::LotInfoType::Package, "TestProgData.Package", LTXC::Uxi::StateNotification::NoFlag},
        {"DateCode", Uxi::LotInfoType::DateCode, "TestProgData.DateCode", LTXC::Uxi::StateNotification::NoFlag},
        {"TestFacility", Uxi::LotInfoType::TestFacility, "TestProgData.TestFacility", LTXC::Uxi::StateNotification::NoFlag},
        {"TestFloor", Uxi::LotInfoType::TestFloor, "TestProgData.TestFloor", LTXC::Uxi::StateNotification::NoFlag},
        {"OperFreq", Uxi::LotInfoType::OperFreq, "TestProgData.OperFreq", LTXC::Uxi::StateNotification::NoFlag},
        {"TestSpecName", Uxi::LotInfoType::TestSpecName, "TestProgData.TestSpecName", LTXC::Uxi::StateNotification::NoFlag},
        {"TestSpecRev", Uxi::LotInfoType::TestSpecRev, "TestProgData.TestSpecRev", LTXC::Uxi::StateNotification::NoFlag},
        {"ActiveFlowName", Uxi::LotInfoType::ActiveFlowName, "TestProgData.ActiveFlowName", LTXC::Uxi::StateNotification::NoFlag},
        {"TestSetup", Uxi::LotInfoType::TestSetup, "TestProgData.TestSetup", LTXC::Uxi::StateNotification::NoFlag},
        {"DesignRev", Uxi::LotInfoType::DesignRev, "TestProgData.DesignRev", LTXC::Uxi::StateNotification::NoFlag},
        {"EngrLotId", Uxi::LotInfoType::EngrLotId, "TestProgData.EngrLotId", LTXC::Uxi::StateNotification::NoFlag},
        {"RomCode", Uxi::LotInfoType::RomCode, "TestProgData.RomCode", LTXC::Uxi::StateNotification::NoFlag},
        {"TesterSerialNum", Uxi::LotInfoType::TesterSerialNum, "TestProgData.TesterSerNum", LTXC::Uxi::StateNotification::NoFlag},
        {"Supervisor", Uxi::LotInfoType::Supervisor, "TestProgData.Supervisor", LTXC::Uxi::StateNotification::NoFlag},
        {"DispCode", Uxi::LotInfoType::DispCode, "TestProgData.DispCode", LTXC::Uxi::StateNotification::NoFlag},
        {"ExecDesc", Uxi::LotInfoType::ExecDesc, "TestProgData.ExecDesc", LTXC::Uxi::StateNotification::NoFlag},
        {"HandlerType", Uxi::LotInfoType::HandlerType, "TestProgData.HandlerType", LTXC::Uxi::StateNotification::NoFlag},
        {"CardType", Uxi::LotInfoType::CardType, "TestProgData.CardType", LTXC::Uxi::StateNotification::NoFlag},
        {"CardId", Uxi::LotInfoType::CardId, "TestProgData.CardId", LTXC::Uxi::StateNotification::NoFlag},
        {"LoadboardType", Uxi::LotInfoType::LoadboardType, "TestProgData.LoadBrdType", LTXC::Uxi::StateNotification::NoFlag},
        {"LoadboardId", Uxi::LotInfoType::LoadboardId, "TestProgData.LoadBrdId", LTXC::Uxi::StateNotification::NoFlag},
        {"DibType", Uxi::LotInfoType::DibType, "TestProgData.DIBType", LTXC::Uxi::StateNotification::NoFlag},
        {"ActiveLoadboardName", Uxi::LotInfoType::ActiveLoadboardName, "TestProgData.ActiveLoadBrdName", LTXC::Uxi::StateNotification::NoFlag},
        {"IfCableType", Uxi::LotInfoType::IfCableType, "TestProgData.IfCableType", LTXC::Uxi::StateNotification::NoFlag},
        {"IfCableId", Uxi::LotInfoType::IfCableId, "TestProgData.IfCableId", LTXC::Uxi::StateNotification::NoFlag},
        {"ContactorType", Uxi::LotInfoType::ContactorType, "TestProgData.ContactorType", LTXC::Uxi::StateNotification::NoFlag},
        {"ContactorId", Uxi::LotInfoType::ContactorId, "TestProgData.ContactorId", LTXC::Uxi::StateNotification::NoFlag},
        {"LaserType", Uxi::LotInfoType::LaserType, "TestProgData.LaserType", LTXC::Uxi::StateNotification::NoFlag},
        {"LaserId", Uxi::LotInfoType::LaserId, "TestProgData.LaserId", LTXC::Uxi::StateNotification::NoFlag},
        {"ExtEquipmentType", Uxi::LotInfoType::ExtEquipmentType, "TestProgData.ExtEquipType", LTXC::Uxi::StateNotification::NoFlag},
        {"ExtEquipmentId", Uxi::LotInfoType::ExtEquipmentId, "TestProgData.ExtEquipId", LTXC::Uxi::StateNotification::NoFlag},
        {"FabWaferId", Uxi::LotInfoType::FabWaferId, "TestProgData.FabWaferId", LTXC::Uxi::StateNotification::NoFlag},
        {"FabWaferFrame", Uxi::LotInfoType::FabWaferFrame, "TestProgData.FabWaferFrame", LTXC::Uxi::StateNotification::NoFlag},
        {"WaferMask", Uxi::LotInfoType::WaferMask, "TestProgData.WaferMask", LTXC::Uxi::StateNotification::NoFlag},
        {"WaferUserDesc", Uxi::LotInfoType::WaferUserDesc, "TestProgData.WaferUserDesc", LTXC::Uxi::StateNotification::NoFlag},
        {"ActiveWafermapName", Uxi::LotInfoType::ActiveWafermapName, "TestProgData.ActiveWaferMapName", LTXC::Uxi::StateNotification::NoFlag}};

    for (auto lotInfo : lotInfos)
    {
        switch (lotInfo.type)
        {

        case Uxi::LotInfoType::NextSerial:
        {
            string testValue = "12345";
            manager().production().SetLotInformation(lotInfo.type, testValue);
            BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == testValue);
            break;
        }
        case Uxi::LotInfoType::LotStatus:
        {
            string testValue = "PostBurn";
            manager().production().SetLotInformation(lotInfo.type, testValue);
            BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == testValue);
            break;
        }
        case Uxi::LotInfoType::User:
            BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == stgcore::CommUtils::ProcessInfo::getUserName());
            break;

        case Uxi::LotInfoType::StartTime:
            BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == manager().programSession().GetExpression(lotInfo.expressionName, Uxi::ExpressionDisplayMode::Value));
            break;

        case Uxi::LotInfoType::Head:
            BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == "0");
            break;

        default:
        {
            stateCallback->clear();

            // First just do a set/get test
            string testValue = lotInfo.name + "LotInfoTestValue";
            manager().production().SetLotInformation(lotInfo.type, testValue);

            // U5 and U4(?) returns different message then U1709/U1909

            if (isU5U4 && lotInfo.type == Uxi::LotInfoType::LotState)
                BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == "UnKnownTest");
            else
                BOOST_TEST(manager().production().GetLotInformation(lotInfo.type) == testValue);

            // Test that the named expression associated with this field is set as well
            if (!lotInfo.expressionName.empty())
            {
                if (isU5U4 && lotInfo.type == Uxi::LotInfoType::LotState)
                    BOOST_TEST(manager().programSession().GetExpression(lotInfo.expressionName, Uxi::ExpressionDisplayMode::Value) == "EV_LOT_TEST:EV_UNKNOWN_TEST");
                else
                    BOOST_TEST(manager().programSession().GetExpression(lotInfo.expressionName, Uxi::ExpressionDisplayMode::Value) == testValue);
            }

            // If there was a state notification, make sure that it happended
            if (lotInfo.flag != LTXC::Uxi::StateNotification::NoFlag)
            {
                stateCallback->waitFor(lotInfo.flag);
                // This should never fail because we just waited for it to be true
                BOOST_TEST(stateCallback->haveFlag(lotInfo.flag));
                // Make sure the message that came with the notification is accurate. Not every notification has a message, but all of these do

                if (isU5U4)
                {
                    switch (lotInfo.type)
                    {
                    case Uxi::LotInfoType::LotId: testValue = "Lot ID change"; break;
                    case Uxi::LotInfoType::SublotId: testValue = "SubLotID change"; break;
                    case Uxi::LotInfoType::Operator: testValue = "Operator change"; break;
                    default: break;
                    }
                }

                BOOST_TEST(stateCallback->getLastMessage(lotInfo.flag) == testValue);
            }
            // Check that we got a state notification for the expression change
            stateCallback->waitFor(LTXC::Uxi::StateNotification::ExpressionChanged);
            BOOST_CHECK(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find(lotInfo.name) != string::npos);
            BOOST_CHECK(stateCallback->getLastMessage(LTXC::Uxi::StateNotification::ExpressionChanged).find(testValue) != string::npos);
        }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // void SetLotSummaryType(LTXC::Uxi::LotSummaryType Type);
    // LTXC::Uxi::LotSummaryType GetLotSummaryType();
    // void EnableSummary(LTXC::Uxi::SummaryType Type, bool Enabled);
    // bool IsSummaryEnabled(LTXC::Uxi::SummaryType Type);
    // void OutputPartialSummary(bool Wait);
    // void OutputFinalSummary(bool Wait);
    // void ClearPartialSummary(bool Wait);
    // void ClearFinalSummary(bool Wait);
    //     These APIs can be tested as a group. We will modify the LotSummaryType, then output a summary and verify that
    //     the summary changed as expected. We can call the Output/Clear functions and verify that the summaries are generated
    //     as expected. We might have to accumulate some test results to distinguish between a partial and final summary.

    // NOTE: there doesn't seem to be a behavioral difference between LotSummaryType::SublotSummary and LTXC::Uxi::LotSummaryType::LotSummary

    // sublot and final counts start at 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    programEventsCallback->clear();
    runProgram(1);
    expectedBinMapInfo = {
        {"evResetBin", 0, 0, -1, "FAIL", false, 2},
        {"evDefaultBin", 0, 0, -1, "FAIL", false, 2},
        {"myTestBin", 8, 0, 57, "PASS", true, 7}};

    BOOST_TEST_CONTEXT("BinMap after 1 run")
    {
        testBinInfo(manager().production().GetBinInfo(), expectedBinMapInfo);
    }

    runProgram(1);

    // Check LotStart data program events callback
    programEventsCallback->waitFor(ProgramEventsCallbackFlag::LotStart);
    BOOST_TEST(programEventsCallback->haveFlag(ProgramEventsCallbackFlag::LotStart));
    std::string lotStartData = programEventsCallback->getLastMessage(ProgramEventsCallbackFlag::LotStart);
	BOOST_TEST(lotStartData.find("runType: Wafer") != string::npos);
	BOOST_TEST(lotStartData.find("lotId: LotIdLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("lotStatusTest: 76") != string::npos);
	BOOST_TEST(lotStartData.find("testPassName: TestPhaseLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("productId: DeviceLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("operatorId: OperatorLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testFacilityId: TestFacilityLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testFloorId: TestFloorLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testFacilityId: TestFacilityLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("operationFrequency: OperFreqLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("engineeringLotId: EngrLotIdLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("supervisorId: SupervisorLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testModeCode: 84") != string::npos);
	BOOST_TEST(lotStartData.find("burninTime: 0") != string::npos);
	BOOST_TEST(lotStartData.find("packageType: PackageLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("commandModeCode: CommandModeLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testTemperature: TestTempLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("userText: UserTextLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("auxDataFile: AuxDataFileLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("productFamilyId: ProductIdLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("dateCode: DateCodeLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("fabProcessId: FabricationIdLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testSpecName: TestSpecNameLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testSpecVersion: TestSpecRevLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("flowId: ActiveFlowNameLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("designVersion: DesignRevLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("testFacilityId: TestFacilityLotInfoTestValue") != string::npos);
	BOOST_TEST(lotStartData.find("romCode: RomCodeLotInfoTestValue") != string::npos);

    programEventsCallback->waitFor(ProgramEventsCallbackFlag::RunStart);
    BOOST_TEST(programEventsCallback->haveFlag(ProgramEventsCallbackFlag::RunStart));
    std::string runStartData = programEventsCallback->getLastMessage(ProgramEventsCallbackFlag::RunStart);
    BOOST_TEST(runStartData.find("waferDiam: 9.000000") != string::npos);
    BOOST_TEST(runStartData.find("dieSizeX: 0.000000") != string::npos);
    BOOST_TEST(runStartData.find("dieSizeY: 0.000000") != string::npos);
    BOOST_TEST(runStartData.find("substrateUnits: Inch") != string::npos);
    BOOST_TEST(runStartData.find("originLocation: LowerLeft") != string::npos);
    BOOST_TEST(runStartData.find("xAxisOrientation: Left") != string::npos);
    BOOST_TEST(runStartData.find("yAxisOrientation: Bottom") != string::npos);
    BOOST_TEST(runStartData.find("referenceDieX: 126") != string::npos);
    BOOST_TEST(runStartData.find("referenceDieY: 121") != string::npos);
    BOOST_TEST(runStartData.find("substrateId: WaferIdLotInfoTestValue") != string::npos);
    BOOST_TEST(runStartData.find("substrateType: Wafer") != string::npos);
    BOOST_TEST(runStartData.find("frameId: FabricationIdLotInfoTestValue") != string::npos);
    BOOST_TEST(runStartData.find("maskId: WaferMaskLotInfoTestValue") != string::npos);
    BOOST_TEST(runStartData.find("numXPoints: -1") != string::npos);
    BOOST_TEST(runStartData.find("numYPoints: -1") != string::npos);
    BOOST_TEST(runStartData.find("substrateOrientation: -1") != string::npos);

    programEventsCallback->waitFor(ProgramEventsCallbackFlag::StartOfTest);
    BOOST_TEST(programEventsCallback->haveFlag(ProgramEventsCallbackFlag::StartOfTest));
    std::string startOfTestData = programEventsCallback->getLastMessage(ProgramEventsCallbackFlag::StartOfTest);
    // TODO: U1909 latest has a different site active, why?
    // It's probably a test case issue, why is there only one site active anyway?
    BOOST_TEST(startOfTestData.find("sitesLoaded: F, T, T, T, T, T, T, T, T,") != string::npos);
#if 0
        BOOST_TEST(startOfTestData.find("sitesActive: F, T, T, T, T, T, T, T, T,") != string::npos);
        BOOST_TEST(startOfTestData.find("sitesSelected: F, T, T, T, T, T, T, T, T,") != string::npos);
    BOOST_TEST(startOfTestData.find("xCoords: -32768, -32768, -32768, -32768, -32768, -32768, -32768, -32768, 202,") != string::npos);
    BOOST_TEST(startOfTestData.find("yCoords: -32768, -32768, -32768, -32768, -32768, -32768, -32768, -32768, 218,") != string::npos);
#endif

    programEventsCallback->waitFor(ProgramEventsCallbackFlag::EndOfTest);
    BOOST_TEST(programEventsCallback->haveFlag(ProgramEventsCallbackFlag::EndOfTest));
    std::string endOfTestData = programEventsCallback->getLastMessage(ProgramEventsCallbackFlag::EndOfTest);
    BOOST_TEST(endOfTestData.find("site: 0, serial: 0, softBin: 0, hardBin: 0, pass: 0") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12353, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12354, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12355, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12356, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12357, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12358, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12359, softBin: 57, hardBin: 0, pass: 1") != string::npos);
    BOOST_TEST(endOfTestData.find("site: 1, serial: 12360, softBin: 57, hardBin: 0, pass: 1") != string::npos);

    LTXC::Uxi::WaferDescriptor waferDescriptor = manager().production().GetWaferDescriptor();

    BOOST_TEST(9 == waferDescriptor.substrateInfo.waferSize, boost::test_tools::tolerance(0.1));
    BOOST_TEST("Inch" == waferDescriptor.substrateInfo.units);
    BOOST_CHECK(Uxi::SubstrateDirection::Left == waferDescriptor.substrateInfo.orientationX);
    BOOST_CHECK(Uxi::SubstrateDirection::Bottom == waferDescriptor.substrateInfo.orientationY);
    BOOST_TEST(126 == waferDescriptor.substrateInfo.referenceDeviceX);
    BOOST_TEST(121 == waferDescriptor.substrateInfo.referenceDeviceY);

    // This info is only available in U1909 releases and later
    if (!isU1709Release() && !isU5Release() && !isU4Release())
    {
        BOOST_TEST("Wafer" == waferDescriptor.substrateInfo.substrateType);
        BOOST_TEST("LowerLeft" == waferDescriptor.substrateInfo.originLocation);
        // Note: coordinates might change if the number of runs before this changes
        std::vector<LTXC::Uxi::SubstratePointResult> expected({
            LTXC::Uxi::SubstratePointResult(1, 201, 211, true, 11, 1000, 1),
            LTXC::Uxi::SubstratePointResult(2, 201, 212, false, 22, 2000, 2),
            LTXC::Uxi::SubstratePointResult(3, 201, 213, true, 11, 1000, 3),
            LTXC::Uxi::SubstratePointResult(4, 201, 214, true, 11, 1000, 4),
            LTXC::Uxi::SubstratePointResult(5, 201, 215, false, 22, 2000, 5),
            LTXC::Uxi::SubstratePointResult(6, 201, 216, true, 11, 1000, 6),
            LTXC::Uxi::SubstratePointResult(7, 201, 217, true, 11, 1000, 7),
            LTXC::Uxi::SubstratePointResult(8, 201, 218, false, 22, 2000, 8),
        });
        BOOST_TEST(waferDescriptor.pointResults.size() > expected.size());
        for (size_t index = 0; index < expected.size(); ++index)
        {
            auto a = waferDescriptor.pointResults[index];
            BOOST_TEST(expected[index].site == a.site);
            BOOST_TEST(expected[index].xCoordinate == a.xCoordinate);
            BOOST_TEST(expected[index].yCoordinate == a.yCoordinate);
        }
    }

    // small test to verify end of test history results
    auto siteResultsHistory = manager().statePublisher().GetTestResultHistory();

    BOOST_TEST(siteResultsHistory.size() == 2);

    for (size_t i = 0; i < siteResultsHistory.size(); ++i)
    {
        auto siteResults = siteResultsHistory[i].siteResults;
        int  serialId    = (12344 + (i * 8));
        for (size_t j = 1; j < siteResults.size(); ++j)
        {
            BOOST_TEST(siteResults[j].site == 1); // bug??  Sites 1-8 are set to 1
            BOOST_TEST(siteResults[j].serial == (serialId + j));
            BOOST_TEST(siteResults[j].softBin == 57);
            BOOST_TEST(siteResults[j].hardBin == 0);
            BOOST_CHECK(siteResults[j].pass == LTXC::Uxi::SitePass::Pass);
        }
    }

    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    stateCallback->clear();
    streamCallback->clear();
    manager().production().SetLotSummaryType(LTXC::Uxi::LotSummaryType::SublotSummary);
    BOOST_TEST((manager().production().GetLotSummaryType() == LTXC::Uxi::LotSummaryType::SublotSummary));
    manager().production().OutputPartialSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);

    // partial summary cleared the sublot to 0 and added the 2 to the final count
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(streamCallback->messages().find("SUBLOT SUMMARY") != string::npos, string("expected SUBLOT SUMMARY, actual ") + streamCallback->messages());

    runProgram(2);

    siteResultsHistory = manager().statePublisher().GetTestResultHistory();

    BOOST_TEST(siteResultsHistory.size() == 4);

    for (size_t i = 0; i < siteResultsHistory.size(); ++i)
    {
        auto siteResults = siteResultsHistory[i].siteResults;
        int  serialId    = (12344 + (i * 8));
        for (size_t j = 1; j < siteResults.size(); ++j)
        {
            BOOST_TEST(siteResults[j].site == 1); // bug??  Sites 1-8 are set to 1
            BOOST_TEST(siteResults[j].serial == (serialId + j));
            BOOST_TEST(siteResults[j].softBin == 57);
            BOOST_TEST(siteResults[j].hardBin == 0);
            BOOST_CHECK(siteResults[j].pass == LTXC::Uxi::SitePass::Pass);
        }
    }

    // after 2 runs the sublot is at 2 and the final count is at 2
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");

    stateCallback->clear();
    streamCallback->clear();
    manager().production().SetLotSummaryType(LTXC::Uxi::LotSummaryType::SublotSummary);
    BOOST_TEST((manager().production().GetLotSummaryType() == LTXC::Uxi::LotSummaryType::SublotSummary));
    manager().production().OutputFinalSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);

    // final summary clears the sublot and the lot counts
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    BOOST_TEST(streamCallback->messages().find("FINAL SUMMARY") != string::npos, string("expected FINAL SUMMARY, actual ") + streamCallback->messages());

    runProgram(2);

    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    stateCallback->clear();
    streamCallback->clear();
    manager().production().SetLotSummaryType(LTXC::Uxi::LotSummaryType::LotSummary);
    BOOST_TEST((manager().production().GetLotSummaryType() == LTXC::Uxi::LotSummaryType::LotSummary));
    manager().production().OutputPartialSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);

    // TODO: Why are we not getting the RunSummary event here?
    // programEventsCallback->waitFor(ProgramEventsCallbackFlag::RunSummary);
    // BOOST_TEST(programEventsCallback->haveFlag(ProgramEventsCallbackFlag::RunSummary));
    // std::string runSummaryData = programEventsCallback->getLastMessage(ProgramEventsCallbackFlag::RunSummary);
    // BOOST_TEST(runSummaryData.find("softBins: evDefaultBin, evResetBin, myTestBin, ") != string::npos);
    // BOOST_TEST(runSummaryData.find("hardBins: , ") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:0, partCount:0, totalPass:0") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:1, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:2, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:3, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:4, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:5, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:6, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:7, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("siteId:8, partCount:2, totalPass:2") != string::npos);
    // BOOST_TEST(runSummaryData.find("totalPartsTested: 16") != string::npos);
    // BOOST_TEST(runSummaryData.find("totalPartsPassed: 16") != string::npos);
    // BOOST_TEST(runSummaryData.find("waferUserDesc: WaferUserDescLotInfoTestValue") != string::npos);
    // BOOST_TEST(runSummaryData.find("execDesc: ExecDescLotInfoTestValue") != string::npos);
    // BOOST_TEST(runSummaryData.find("isPartialRunSummary: 0") != string::npos);

    // partial summary cleared the sublot to 0 and added the 2 to the final count
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");

    BOOST_TEST(streamCallback->messages().find("SUBLOT SUMMARY") != string::npos, string("expected SUBLOT SUMMARY, actual ") + streamCallback->messages());
    streamCallback->clear();

    runProgram(2);

    // after 2 runs the sublot is at 2 and the final count is at 2
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");

    stateCallback->clear();
    streamCallback->clear();
    manager().production().SetLotSummaryType(LTXC::Uxi::LotSummaryType::LotSummary);
    BOOST_TEST((manager().production().GetLotSummaryType() == LTXC::Uxi::LotSummaryType::LotSummary));
    manager().production().OutputFinalSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);

    // final summary clears the sublot and the lot counts
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    BOOST_TEST(streamCallback->messages().find("FINAL SUMMARY") != string::npos, string("expected FINAL SUMMARY, actual ") + streamCallback->messages());

    runProgram(2);
    stateCallback->clear();
    streamCallback->clear();
    manager().production().OutputPartialSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);
    runProgram(2);

    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");

    stateCallback->clear();
    manager().production().ClearPartialSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);

    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "2");

    stateCallback->clear();
    manager().production().ClearFinalSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);

    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "0");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // void EnableSummary(LTXC::Uxi::SummaryType Type, bool Enabled);
    // bool IsSummaryEnabled(LTXC::Uxi::SummaryType Type);

    // Note: SummaryType::UpdateBreakout doesn't seem to be used anywhere
    // Update final means move results to final
    // Clear Partial means reset partial results
    // Clear Final means reset final results

    manager().production().EnableSummary(LTXC::Uxi::SummaryType::UpdateFinal, false);
    manager().production().EnableSummary(LTXC::Uxi::SummaryType::ClearPartial, false);
    manager().production().EnableSummary(LTXC::Uxi::SummaryType::ClearFinal, false);
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::UpdateFinal) == false);
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::ClearPartial) == false);
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::ClearFinal) == false);

    runProgram(2);
    // sublot count is now 2, final is 0
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");
    stateCallback->clear();
    streamCallback->clear();
    manager().production().OutputPartialSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);
    stateCallback->clear();
    streamCallback->clear();
    manager().production().OutputFinalSummary(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::SummaryCompleted);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);

    // Since update final, clear final and clear partial are all off our results don't change after doing a summary
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPass", Uxi::ExpressionDisplayMode::Value) == "2");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.TotalPassFinal", Uxi::ExpressionDisplayMode::Value) == "0");

    manager().production().EnableSummary(LTXC::Uxi::SummaryType::UpdateFinal, true);
    manager().production().EnableSummary(LTXC::Uxi::SummaryType::ClearPartial, true);
    manager().production().EnableSummary(LTXC::Uxi::SummaryType::ClearFinal, true);
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::UpdateFinal));
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::ClearPartial));
    BOOST_TEST(manager().production().IsSummaryEnabled(LTXC::Uxi::SummaryType::ClearFinal));


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // void StartOfLot(const std::string &LotId);
    //     EXEC_START_OF_LOT - implemented in Ghost.cxx
    //     This changes the named expression: LotId, make sure it changes
    //     Make sure the corresponding notification is generated

    siteResultsHistory = manager().statePublisher().GetTestResultHistory();
    BOOST_TEST(siteResultsHistory.size() == 14); // 14 runs above but no LotStart, which is what clears siteResults

    stateCallback->clear();
    manager().production().StartOfLot("StartOfLotId");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::LotStart);
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.LotId", Uxi::ExpressionDisplayMode::Value) == "StartOfLotId");
    // Check that StartOfLot clears siteResultsHistory
    siteResultsHistory = manager().statePublisher().GetTestResultHistory();
    BOOST_TEST(siteResultsHistory.size() == 0); // check LotStart clears the siteResults


    // void EndOfLot(bool DoFinalSummary, bool Wait);
    //     EXEC_END_OF_LOT - implemented in Ghost.cxx
    //     verify that the corresponding state notifications is generated.
    //     verify that final lot summary is generated
    streamCallback->clear();
    stateCallback->clear();
    manager().production().EndOfLot(true, true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::LotEnd);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);
    BOOST_TEST(streamCallback->messages().find("FINAL SUMMARY") != string::npos, string("expected FINAL SUMMARY, actual ") + streamCallback->messages());
    streamCallback->clear();

    // void StartOfWafer(const std::string &WaferId);
    //     EXEC_START_OF_WAFER - implemented in Ghost.cxx
    //     verify that the named expression: WaferId is updated
    stateCallback->clear();
    manager().production().StartOfWafer("StartOfWaferId");
    stateCallback->waitFor(LTXC::Uxi::StateNotification::WaferStart);
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.WaferId", Uxi::ExpressionDisplayMode::Value) == "StartOfWaferId");

    // void EndOfWafer(bool Wait);
    //     EXEC_END_OF_WAFER - implemented in Ghost.cxx
    //     Verify the partial summary is generated
    //     verify that the corresponding event is generated
    streamCallback->clear();
    stateCallback->clear();
    manager().production().EndOfWafer(true);
    stateCallback->waitFor(LTXC::Uxi::StateNotification::WaferEnd);
    while (streamCallback->messages().find("Total Tested") == string::npos)
        usleep(100000);
    BOOST_TEST(streamCallback->messages().find("SUBLOT SUMMARY") != string::npos, string("expected SUBLOT SUMMARY, actual ") + streamCallback->messages());
    streamCallback->clear();


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // void SetWaferCoordinates(const std::vector<LTXC::Uxi::WaferCoordinate> &Coordinates);
    //     EAL_SetWaferCoords - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     Check selected sites are affected
    //     Check expression XOverallWaferCoords, YOverallWaferCoords

    std::vector<LTXC::Uxi::WaferCoordinate> Coordinates = {{false, -1, -1}, {false, -1, -1}, {true, 2, 0}, {true, 1, 0}, {true, 0, 0}, {true, 2, 1}, {true, 1, 1}, {true, 0, 1}, {false, -1, -1}};
    manager().production().SetWaferCoordinates(Coordinates);
    BOOST_TEST(manager().programSession().GetSelectedSites() == vector<bool>({false, false, true, true, true, true, true, true, false}));
    std::vector<LTXC::Uxi::WaferCoordinate> expectedCoordinates;
    // TODO: minor behavioral difference between uxi2evxa and native. Native is missing that unselected site
    if (isUxiNative()) 
        expectedCoordinates = {{false, 0, 0}, {false, 0, 0}, {true, 2, 0}, {true, 1, 0}, {true, 0, 0}, {true, 2, 1}, {true, 1, 1}, {true, 0, 1}};
    else
        expectedCoordinates = {{false, 0, 0}, {false, 0, 0}, {true, 2, 0}, {true, 1, 0}, {true, 0, 0}, {true, 2, 1}, {true, 1, 1}, {true, 0, 1}, {false, 0, 0}};
    testWaferCoords(manager().production().GetWaferCoordinates(), expectedCoordinates);
    // These can vary somewhat with the number of executions that have taken place
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.XOverallWaferCoords", Uxi::ExpressionDisplayMode::MultiValue) == "-32768,2,1,0,2,1,0,-32768");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.XWaferCoords", Uxi::ExpressionDisplayMode::MultiValue) == "214,2,1,0,2,1,0,214");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.YOverallWaferCoords", Uxi::ExpressionDisplayMode::MultiValue) == "-32768,0,0,0,1,1,1,-32768");
    BOOST_TEST(manager().programSession().GetExpression("TestProgData.YWaferCoords", Uxi::ExpressionDisplayMode::MultiValue) == "211,0,0,0,1,1,1,218");

    // void SetWaferInformation(LTXC::Uxi::LengthUnit Unit, double WaferSize, double DieHeight, double DieWidth, double Orientation, uint32_t NumberOfDies);
    //     EAL_setWaferInformation - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     Check named expression in active wafer map wafermapName.Diameter, wafernameName.X, wafermapName.Y,
    //     Modify and save, check save file?
    LTXC::Uxi::LengthUnit Unit         = Uxi::LengthUnit::Inches;
    double                WaferSize    = 8;
    double                DieHeight    = 4;
    double                DieWidth     = 5;
    double                Orientation  = 230; // EAL_setWaferInformation calls this parameter flat. It's 0-360 degrees
    uint32_t              NumberOfDies = 20;
    manager().production().SetWaferInformation(Unit, WaferSize, DieHeight, DieWidth, Orientation, NumberOfDies);

    // void SetWaferCenterDie(int32_t X, int32_t Y);
    //     EAL_setWaferCenterDie - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     Modify and save, check save file?
    int32_t X2 = 3;
    int32_t Y2 = 4;
    manager().production().SetWaferCenterDie(X2, Y2);

    // void SetWaferCoordDirection(bool Left, bool Up);
    //     EAL_setWaferCoordDirection - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     Modify and save, check save file?
    bool Left = true;
    bool Up   = false;
    manager().production().SetWaferCoordDirection(Left, Up);

    // void SetWaferFirstDie(int32_t X, int32_t Y);
    //     EAL_setWaferFirstDie - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     NOT IMPLEMENTED - doesn't actually do anything in unison
    manager().production().SetWaferFirstDie(0, 0);

    // void SetWaferReferenceDie(int32_t X, int32_t Y);
    //     EAL_setWaferReferenceDie - /vobs/src/utlrt/EAL/enVaccessLib_Setup.cxx
    //     Modify and save, check save file
    int32_t X = 2;
    int32_t Y = 1;
    manager().production().SetWaferReferenceDie(X, Y);


    // Check the settings we just did. Note: not all of them show up in the wafer descriptor object
    LTXC::Uxi::WaferDescriptor waferDescriptorAfter = manager().production().GetWaferDescriptor();

    BOOST_TEST(waferDescriptorAfter.substrateInfo.waferSize == WaferSize);
    BOOST_TEST(waferDescriptor.substrateInfo.units == "Inch");
    BOOST_TEST(waferDescriptorAfter.substrateInfo.originLocation == "LowerLeft");
    BOOST_TEST((int)waferDescriptorAfter.substrateInfo.orientationX == (int)Uxi::SubstrateDirection::Left);
    BOOST_TEST((int)waferDescriptorAfter.substrateInfo.orientationY == (int)Uxi::SubstrateDirection::Bottom);
    BOOST_TEST(waferDescriptorAfter.substrateInfo.referenceDeviceX == 3);
    BOOST_TEST(waferDescriptorAfter.substrateInfo.referenceDeviceY == 4);
 
    // testing SetSubstrateInformation
    LTXC::Uxi::LengthUnit Unit2        = Uxi::LengthUnit::MilInches;
    double                WaferSize2    = 7;
    double                DieHeight2    = 3;
    double                DieWidth2     = 4;
    int                   numberOfXDies = 5;
    int                   numberOfYDies = 5;
    double                Orientation2  = 80; // EAL_setWaferInformation calls this parameter flat. It's 0-360 degrees
    uint32_t              NumberOfDies2 = 19;
    LTXC::Uxi::SubstrateOrigin Origin (LTXC::Uxi::SubstrateOrigin::Center);
    manager().production().SetSubstrateInformation("Strip", Unit2, WaferSize2, DieHeight2, DieWidth2, numberOfXDies, numberOfYDies, Orientation2, NumberOfDies2, Origin);

    // Check the settings we just did. Note: not all of them show up in the wafer descriptor object
    LTXC::Uxi::WaferDescriptor waferDescriptorAfter2 = manager().production().GetWaferDescriptor();

    BOOST_TEST(waferDescriptorAfter2.substrateInfo.substrateType == "Strip");
    BOOST_TEST(waferDescriptorAfter2.substrateInfo.waferSize == WaferSize2);
    BOOST_TEST(waferDescriptorAfter2.substrateInfo.units == "mInch");
    BOOST_TEST(waferDescriptorAfter2.substrateInfo.numXDie == numberOfXDies);
    BOOST_TEST(waferDescriptorAfter2.substrateInfo.numYDie == numberOfYDies);
    BOOST_TEST(waferDescriptorAfter2.substrateInfo.originLocation == "Center");

    // set these values back again. They are used by a later test.
    manager().production().SetWaferInformation(Unit, WaferSize, DieHeight, DieWidth, Orientation, NumberOfDies);

    // // Limit table related APIs
    // void SetQAMode(LTXC::Uxi::QAMode Mode);
    // LTXC::Uxi::QAMode GetQAMode();
    // void SetQARetestCount(uint32_t RetestCount);
    // uint32_t GetQARetestCount();
    // void EnableSampling(bool Enable);
    // bool IsSamplingEnabled();
    // void EnableTestSampling(int32_t TestNumber, bool Enable);
    // bool IsTestSamplingEnabled(int32_t TestNumber);
    // int32_t GetSamplingStartAfter(int32_t TestNumber);
    // void SetSamplingStartAfter(int32_t TestNumber, int32_t StartAfter);
    // int32_t GetSamplingInterval(int32_t TestNumber);
    // void SetSamplingInterval(int32_t TestNumber, int32_t Interval);
    // void EnableSkipping(bool Enable);
    // bool IsSkippingEnabled();
    // void EnableTestSkipping(int32_t TestNumber, bool Enable);
    // bool IsTestSkippingEnabled(int32_t TestNumber);

    //     These require complex infrastructure to test and we have the LTE_FUT that does that testing.
    //     So for this test I'm just planning on doing setter/getter testing.

    const int LimitStructTestNumber = 10; // The una file has a limitStruct object for this test

    manager().production().SetQAMode(Uxi::QAMode::Percent100);
    BOOST_TEST((manager().production().GetQAMode() == Uxi::QAMode::Percent100));
    manager().production().SetQAMode(Uxi::QAMode::Inline);
    BOOST_TEST((manager().production().GetQAMode() == Uxi::QAMode::Inline));
    manager().production().SetQAMode(Uxi::QAMode::Off);
    BOOST_TEST((manager().production().GetQAMode() == Uxi::QAMode::Off));

    manager().production().SetQARetestCount(12345);
    BOOST_TEST(manager().production().GetQARetestCount() == 12345);

    manager().production().EnableSampling(true);
    BOOST_TEST(manager().production().IsSamplingEnabled());
    manager().production().EnableSampling(false);
    BOOST_TEST(manager().production().IsSamplingEnabled() == false);

    manager().production().EnableTestSampling(LimitStructTestNumber, true);
    BOOST_TEST(manager().production().IsTestSamplingEnabled(LimitStructTestNumber));
    manager().production().EnableTestSampling(LimitStructTestNumber, false);
    BOOST_TEST(manager().production().IsTestSamplingEnabled(LimitStructTestNumber) == false);

    manager().production().SetSamplingStartAfter(LimitStructTestNumber, 10);
    BOOST_TEST(manager().production().GetSamplingStartAfter(LimitStructTestNumber) == 10);

    manager().production().SetSamplingInterval(LimitStructTestNumber, 19);
    BOOST_TEST(manager().production().GetSamplingInterval(LimitStructTestNumber) == 19);

    manager().production().EnableSkipping(true);
    BOOST_TEST(manager().production().IsSkippingEnabled());
    manager().production().EnableSkipping(false);
    BOOST_TEST(manager().production().IsSkippingEnabled() == false);

    manager().production().EnableTestSkipping(LimitStructTestNumber, true);
    BOOST_TEST(manager().production().IsTestSkippingEnabled(LimitStructTestNumber));
    manager().production().EnableTestSkipping(LimitStructTestNumber, false);
    BOOST_TEST(manager().production().IsTestSkippingEnabled(LimitStructTestNumber) == false);


    // std::vector<int32_t> GetTestNumbers();
    //     This can be checked against expected values based on the test numbers in the loaded program
    std::vector<int> expectedTestNumbers({10, 11, 21, 31, 41}); // These come from the active limitTable object
    BOOST_TEST(manager().production().GetTestNumbers() == expectedTestNumbers);

    BOOST_TEST(manager().production().GetLotRetest() == false);
    BOOST_TEST(manager().production().GetLotRetestBinNumbers().empty());
    BOOST_TEST(manager().production().GetLotRetestBinNames().empty());

    manager().production().SetLotRetest(true);
    BOOST_TEST(manager().production().GetLotRetest() == true);

    manager().production().SetLotRetestBins(std::vector<int32_t>({1, 2}));
    BOOST_CHECK(manager().production().GetLotRetestBinNumbers() == std::vector<int32_t>({1, 2}));
    manager().production().SetLotRetestBinNames(std::vector<std::string>({ "SimpleBin", "evResetBin"}));
    BOOST_CHECK(manager().production().GetLotRetestBinNames() == std::vector<std::string>({ "SimpleBin", "evResetBin"}));
    manager().production().SetLotRetestBins(std::vector<int32_t>());
    BOOST_TEST(manager().production().GetLotRetestBinNumbers().empty());
    manager().production().SetLotRetestBinNames(std::vector<std::string>());
    BOOST_TEST(manager().production().GetLotRetestBinNames().empty());
    manager().production().SetLotRetest(false);
    BOOST_TEST(manager().production().GetLotRetest() == false);


    // void SetSummaryType(LTXC::Uxi::SummaryQAProd Type);
    //     We can test this by setting a datalog to have a type of QA. It's summary should only be produced
    //     if we also set the summary type to QA
    //
    // I did manually step through these to make sure they are calling the right thing, but I can't figure
    // out how to trigger the code that uses the setting. It's in DatalogManager.cpp, but datalog summary
    // doesn't go through there, even if there is a datalog set to InlineQA mode.
    manager().datalogManager().SetDatalogFilter(Uxi::DatalogFilter::On);
    manager().production().SetSummaryType(Uxi::SummaryQAProd::CompleteQA);
    manager().production().SetSummaryType(Uxi::SummaryQAProd::InlineQA);
    manager().production().SetSummaryType(Uxi::SummaryQAProd::ProductionQA);
    manager().datalogManager().SetDatalogFilter(Uxi::DatalogFilter::Off);

    //////////////////////////////////////////////////////////////////////////////////////
    // Save file check
    char cwd[PATH_MAX];
    if (getcwd(cwd, sizeof(cwd)) == nullptr)
        throw runtime_error("Could not get working directory");

    string savePath = string(cwd) + "/ProductionTestSaved.una";
    manager().programSession().Save(savePath, true);
    string str;
    {
        ifstream saveFile(savePath);
        BOOST_REQUIRE(saveFile.good());
        std::stringstream strStream;
        strStream << saveFile.rdbuf(); //read the file
        str = strStream.str();         //str holds the content of the file
    }
    unlink(savePath.c_str());
    // saved results from:
    //    manager().production().SetWaferInformation(Unit, WaferSize, DieHeight, DieWidth, Orientation, NumberOfDies);
    BOOST_TEST(getLineWithString("Diameter", str).find("8Inch") != string::npos);
    BOOST_TEST(getLineWithString("DieXLength", str).find("5Inch") != string::npos);
    BOOST_TEST(getLineWithString("DieYLength", str).find("4Inch") != string::npos);
    BOOST_TEST(getLineWithString("Orientation", str).find("Left") != string::npos);
    BOOST_TEST(getLineWithString("NumberOfDie", str).find("20") != string::npos);

    // saved results from:
    //    manager().production().SetWaferCenterDie(X2, Y2);
    BOOST_TEST(getLineWithString("XCoord1stDie", str).find("3") != string::npos);
    BOOST_TEST(getLineWithString("YCoord1stDie", str).find("4") != string::npos);

    // saved results from:
    //     manager().production().SetWaferReferenceDie(X, Y);
    BOOST_TEST(getLineWithString("XPosition1stDie", str).find("2") != string::npos);
    BOOST_TEST(getLineWithString("YPosition1stDie", str).find("1") != string::npos);

    // saved results from:
    //     manager() .production() .SetWaferCoordDirection(Left, Up);
    BOOST_TEST(getLineWithString("IncreasingXDirection", str).find("Left") != string::npos);
    BOOST_TEST(getLineWithString("IncreasingYDirection", str).find("Bottom") != string::npos);

    // saved results from:
    //     manager().production().SetQARetestCount(12345);
    BOOST_TEST(getLineWithString("__QARetestCount", str).find("12345") != string::npos);

    // saved results from:
    //     manager().production().SetSamplingStartAfter(LimitStructTestNumber, 10);
    BOOST_TEST(getLineWithString("__SamplingStartAfter", str).find("10") != string::npos);

    // saved results from:
    //     manager().production().SetSamplingInterval(LimitStructTestNumber, 19);
    BOOST_TEST(getLineWithString("__SamplingInterval ", str).find("19") != string::npos);
}


//-----------------------------------------------------------------------------
//
// Test faprocInvoke without specified site parameter (2 prototypes)
// Test Program must be loaded.
//
// Assumed that CURI is already installed and 
// simulator with name "Simulator" exists in equipment list
// 
//-----------------------------------------------------------------------------
BOOST_AUTO_TEST_CASE(faprocInvokeWithoutSite)
{
    if (!is_curi_installed())
        return;
    cout << "  Start checking faprocInvoke() without specified site parameter" << endl;

	cout << "Setting new external interface object mapped with Simulator" << endl;
	cout << "Assumed that simulator with name \"Simulator\" exists" << endl;
	string newObjName = "ExtInterfaceObj_ForFaprocInvokeWithoutSite_EVXA";

    manager().equipmentManager().SetRobot(newObjName, "Simulator");
	manager().equipmentManager().SetActiveEquipment(newObjName);

	cout << "Set completed" << endl;

	manager().production().EndOfLot(true, true);
	cout << "Set completed" << endl;

    stateCallback->clear();
            // manager().programSession().Start();
            // stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);



    stateCallback->clear();

	manager().production().StartOfLot("EVXATest_faprocInvoke_1_LotID");
    // Without waiting, program is run for one SITE (?), which is wrong.
    // Comparing will fail with Golden datalog file below, because it has a log for two sites.

    stateCallback->waitFor(LTXC::Uxi::StateNotification::LotIdChanged);

	cout << "Set completed" << endl;

    stateCallback->clear();

    LTXC::Uxi::Famodule famod = manager().famodule();

	// Start, Suspend, Resume
	BOOST_TEST(famod.Invoke("start"));

	cout << "Waiting for start to complete" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);

	BOOST_TEST(famod.Invoke("suspend"));

    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
	// WAIT_FOR(isTesterPaused);

	cout << "Waiting for program to ready" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
	// WAIT_FOR(isProgramReady);
    stateCallback->clear();
	
	BOOST_TEST(famod.Invoke("resume"));

	cout << "Waiting for tester to resume" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
	// WAIT_FOR(isTesterResumed);

	cout << "Waiting for start to complete" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramStarting);
	// WAIT_FOR(isRestarted);

	cout << "Resume completed" << endl;

	BOOST_TEST(famod.Invoke("suspend"));

	cout << "Waiting for tester to pause" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::TesterStateChanged);
    // WAIT_FOR(isTesterPaused);

	cout << "Waiting for program to ready" << endl;
    stateCallback->waitFor(LTXC::Uxi::StateNotification::ProgramReady);
    // WAIT_FOR(isProgramReady);               

	cout << "Suspend completed" << endl;

	sleep(4);

	// End lot
	cout << "Invoking end of lot" << endl;
	BOOST_TEST(famod.InvokeParam("End Lot", "wait_end_DUT_test"));

	cout << "Waiting for lot end" << endl;

    stateCallback->waitFor(LTXC::Uxi::StateNotification::LotEnd);
    // WAIT_FOR(isLotEnded);

	cout << "End lot completed" << endl;

	cout << "Finish checking faprocInvoke() without specified site parameter" << endl;
}

BOOST_AUTO_TEST_CASE(faprocSetGet)
{
    if (!is_curi_installed())
        return;
    cout << "  Start checking faproc set and get" << endl;

    LTXC::Uxi::Famodule famod = manager().famodule();

	BOOST_TEST(famod.SetInt("myInt", 10) == true);
	BOOST_TEST(famod.GetInt("myInt") == 10);

	BOOST_TEST(famod.SetSiteInt("myInt", 11, 1) ==  true);
	BOOST_TEST(famod.SetSiteInt("myInt", 22, 2) ==  true);
	BOOST_TEST(famod.SetSiteInt("myInt", 33, 3) ==  true);
	BOOST_TEST(famod.GetSiteInt("myInt", 1) == 11);
	BOOST_TEST(famod.GetSiteInt("myInt", 2) == 22);
	BOOST_TEST(famod.GetSiteInt("myInt", 3) == 33);

	BOOST_TEST(famod.SetString("myString", "Val") ==  true);
	BOOST_TEST(famod.GetString("myString") == "Val");

	BOOST_TEST(famod.SetSiteString("myString", "Val1", 1) ==  true);
	BOOST_TEST(famod.SetSiteString("myString", "Val2", 2) ==  true);
	BOOST_TEST(famod.SetSiteString("myString", "Val3", 3) ==  true);
	BOOST_TEST(famod.GetSiteString("myString", 1) == "Val1");
	BOOST_TEST(famod.GetSiteString("myString", 2) == "Val2");
	BOOST_TEST(famod.GetSiteString("myString", 3) == "Val3");

	cout << "Finish checking faproc set and get" << endl;
}

BOOST_AUTO_TEST_SUITE_END()
