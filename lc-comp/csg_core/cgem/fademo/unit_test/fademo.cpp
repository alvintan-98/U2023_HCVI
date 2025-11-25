#define BOOST_TEST_MODULE EvxaUnitTest
#include <boost/test/included/unit_test.hpp>
#include <filesystem>
#include <iostream>
#include <ctime>
#include "FAdemoFixture.h"
#include "cosmlib/process/ProcessInfo.h"


// TODO: get it working on U2023_MIU
extern const bool loadU1909 = false; // To run you will need to install uxi2evxa: /vobs/build/conan/packages/stgcore_uxi.cmake

namespace fs = std::filesystem;

namespace
{
    void checkSubstringsInOrder(const std::string& text, const std::vector<std::string>& substrings) 
    {
        size_t searchStart = 0;
        for (const auto& sub : substrings) 
        {
            size_t pos = text.find(sub, searchStart);
            BOOST_TEST(pos != std::string::npos,
            std::string("Expected to find '") + sub + "' after position " + std::to_string(searchStart) + "\n " + text);
            searchStart = pos + sub.length();
        }
    }

    void TestSMLCommand(std::vector<std::shared_ptr<HostCntl>> hostControls, std::string commandName, std::string commandStr, 
                        std::vector<std::string> values = {})
    {
        BOOST_TEST(hostControls.size() == 1);
        auto& hostControl = *hostControls[0];
        std::cout << "\t" << commandName << std::endl;
        std::string recvMsg;
        hostControl.sendSMLMsg(commandStr, recvMsg);
        checkSubstringsInOrder(recvMsg, values);
    }

    std::string getDateDigits(unsigned charOffset = 0)
    {
        std::time_t rawTime;
        std::tm* ptrTimeInfo = nullptr;
        char buffer[16];

        std::time(&rawTime);
        ptrTimeInfo = std::localtime(&rawTime);

        std::strftime(buffer, 16, "%Y%m%d", ptrTimeInfo);
        return std::string(buffer + charOffset);
    };
}

BOOST_FIXTURE_TEST_SUITE(FAdemoTest, FAdemoFixture)

BOOST_AUTO_TEST_CASE(NoProgramLoadTests)
{
    std::cout << "NoProgramLoadTests" << std::endl;

    BOOST_TEST(fs::exists(simulatorPath + "/pwrup/gem_config")); // This file contains the port cgem should use
    BOOST_TEST(fs::exists(simulatorPath + "/pwrup/cgemEvxa-1.0.0.0.xml"));
    std::vector<unsigned int> processPids = LTXC::Cosmos::ProcessInfo::getProcessIds("cgem", false, simulatorName);
    BOOST_TEST(processPids.size() == 1);

    BOOST_TEST(hostControls.size() == 1);
    auto& hostControl = *hostControls[0];
    BOOST_TEST(std::string(hostControl.getDescription()) == "127.0.0.1:5000");
    BOOST_TEST(hostControl.isConnectionEstablished());

    BOOST_TEST(GetState()->TesterReady());
    GetState()->ClearTesterReady();
    BOOST_TEST(!GetState()->TesterReady());

    BOOST_TEST(commandMap.size() > 0);
    BOOST_TEST(commandMap.contains("S1,F1: Are you there?"));
    BOOST_TEST(commandMap["S1,F1: Are you there?"].starts_with("S1F1"));

    std::cout << "S1F1 TEST" << std::endl;
    std::string command = "S1,F1: Are you there?";
    TestSMLCommand(hostControls, command, commandMap[command], {"S1F2","CGEM", "1.0"} );

    int dataId = 8 + 9; // 9 preloaded PPIDs


    // Example Terminal
    BOOST_TEST(gemCallback->GetNumberMessages() == 0);
    command = "S10,F3: Terminal Display,Single";
    TestSMLCommand(hostControls, command, commandMap[command], {"S10F4"} );
    while (gemCallback->GetNumberMessages() < 1)
        sleep(1);
    BOOST_TEST(gemCallback->GetNumberMessages() == 1);

    /* CGEM Optool (FADemo is not running yet) */
    /* CGEM and FADemo (Part 1) */
    /* CGEM and FADemo (Part 2) */
    /* SML message TEST */
    /* S1F3 TEST (no program loaded) */
    std::cout << "S1F3 TEST" << std::endl;
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From "SML message"listbox select "S1F3 Selected Status Request : All status variables.”
        // Note: the 8 below the date and 5 could be a 9 or larger number if other transactions have been run since fademo has been started. Start fademo before Optool and don't run anything else before the S1F3 command to get 8
        //       <A [16] "2023090815061248">
        //       <U1 [1] 5>
        //       <U4 [1] 8>
        const std::string value16CharDate8Digits = "<A [16] \"" + getDateDigits();
        const std::string value12CharDate6Digits = "<A [12] \"" + getDateDigits(2);
        const std::string valueU4DataID = "<U4 [1] " + std::to_string(dataId);
        std::string command = "S1,F3: Selected Status Request - All status variables";
        std::vector<std::string> values = { "S1F4", "<L 67", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 1>", "<U2 [1] 30>", "<U1 [1] 1>", "<U1 [1] 2>",
                                            "<U2 [1] 20>", "<BOOLEAN [1] FALSE>", "<U1 [1] 1>", "<U1 [1] 1>", "<U1 [1] 1>", "<U1 [1] 0>", "<U4 [1] 0>",
                                            "<L 14", "<U4 [1] 1>", "<U4 [1] 2>", "<U4 [1] 3>", "<U4 [1] 4>", "<U4 [1] 5>", "<U4 [1] 6>", "<U4 [1] 7>",
                                            "<U4 [1] 8>", "<U4 [1] 9>", "<U4 [1] 10>", "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>", "<U4 [1] 14>", ">",
                                            "<L 0", ">", "<U1 [1] 0>", "<U4 [1] 0>", value16CharDate8Digits, "<U1 [1] 5>", valueU4DataID, "<L 187",
                                            "<U4 [1] 1>", "<U4 [1] 2>", "<U4 [1] 8>", "<U4 [1] 9>", "<U4 [1] 10>", "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>",
                                            "<U4 [1] 20>", "<U4 [1] 21>", "<U4 [1] 22>", "<U4 [1] 23>", "<U4 [1] 24>", "<U4 [1] 25>", "<U4 [1] 26>", "<U4 [1] 27>",
                                            "<U4 [1] 28>", "<U4 [1] 29>", "<U4 [1] 30>", "<U4 [1] 31>", "<U4 [1] 32>", "<U4 [1] 60>", "<U4 [1] 61>", "<U4 [1] 62>",
                                            "<U4 [1] 63>", "<U4 [1] 64>", "<U4 [1] 65>", "<U4 [1] 100>", "<U4 [1] 101>", "<U4 [1] 102>", "<U4 [1] 103>", "<U4 [1] 104>",
                                            "<U4 [1] 105>", "<U4 [1] 106>", "<U4 [1] 107>", "<U4 [1] 108>", "<U4 [1] 109>", "<U4 [1] 110>", "<U4 [1] 111>", "<U4 [1] 112>",
                                            "<U4 [1] 113>", "<U4 [1] 114>", "<U4 [1] 115>", "<U4 [1] 116>", "<U4 [1] 117>", "<U4 [1] 118>", "<U4 [1] 119>", "<U4 [1] 120>",
                                            "<U4 [1] 121>", "<U4 [1] 122>", "<U4 [1] 123>", "<U4 [1] 124>", "<U4 [1] 125>", "<U4 [1] 126>", "<U4 [1] 127>", "<U4 [1] 128>",
                                            "<U4 [1] 129>", "<U4 [1] 130>", "<U4 [1] 131>", "<U4 [1] 132>", "<U4 [1] 133>", "<U4 [1] 134>", "<U4 [1] 135>", "<U4 [1] 136>",
                                            "<U4 [1] 137>", "<U4 [1] 138>", "<U4 [1] 139>", "<U4 [1] 140>", "<U4 [1] 141>", "<U4 [1] 142>", "<U4 [1] 143>", "<U4 [1] 144>",
                                            "<U4 [1] 145>", "<U4 [1] 146>", "<U4 [1] 147>", "<U4 [1] 148>", "<U4 [1] 149>", "<U4 [1] 150>", "<U4 [1] 151>", "<U4 [1] 152>",
                                            "<U4 [1] 153>", "<U4 [1] 154>", "<U4 [1] 155>", "<U4 [1] 156>", "<U4 [1] 157>", "<U4 [1] 158>", "<U4 [1] 159>", "<U4 [1] 160>",
                                            "<U4 [1] 161>", "<U4 [1] 162>", "<U4 [1] 163>", "<U4 [1] 164>", "<U4 [1] 165>", "<U4 [1] 166>", "<U4 [1] 167>", "<U4 [1] 168>",
                                            "<U4 [1] 169>", "<U4 [1] 170>", "<U4 [1] 501>", "<U4 [1] 515>", "<U4 [1] 516>", "<U4 [1] 517>", "<U4 [1] 518>", "<U4 [1] 519>",
                                            "<U4 [1] 520>", "<U4 [1] 521>", "<U4 [1] 523>", "<U4 [1] 524>", "<U4 [1] 525>", "<U4 [1] 526>", "<U4 [1] 527>", "<U4 [1] 529>",
                                            "<U4 [1] 530>", "<U4 [1] 543>", "<U4 [1] 544>", "<U4 [1] 545>", "<U4 [1] 559>", "<U4 [1] 560>", "<U4 [1] 561>", "<U4 [1] 562>",
                                            "<U4 [1] 563>", "<U4 [1] 564>", "<U4 [1] 565>", "<U4 [1] 566>", "<U4 [1] 567>", "<U4 [1] 568>", "<U4 [1] 569>", "<U4 [1] 570>",
                                            "<U4 [1] 571>", "<U4 [1] 575>", "<U4 [1] 576>", "<U4 [1] 577>", "<U4 [1] 578>", "<U4 [1] 579>", "<U4 [1] 580>", "<U4 [1] 581>",
                                            "<U4 [1] 582>", "<U4 [1] 583>", "<U4 [1] 584>", "<U4 [1] 585>", "<U4 [1] 586>", "<U4 [1] 587>", "<U4 [1] 588>", "<U4 [1] 1214>",
                                            "<U4 [1] 1300>", "<U4 [1] 1301>", "<U4 [1] 1302>", "<U4 [1] 1303>", "<U4 [1] 1304>", "<U4 [1] 1305>", "<U4 [1] 1306>", "<U4 [1] 1307>",
                                            "<U4 [1] 1308>", "<U4 [1] 1309>", "<U4 [1] 1310>", "<U4 [1] 1311>", "<U4 [1] 1312>", "<U4 [1] 1313>", "<U4 [1] 1314>", "<U4 [1] 1315>",
                                            "<U4 [1] 1400>", "<U4 [1] 1401>", "<U4 [1] 1402>", "<U4 [1] 1403>", "<U4 [1] 1404>", "<U4 [1] 1700>", "<U4 [1] 1701>", "<U4 [1] 1702>",
                                            "<U4 [1] 1703>", "<U4 [1] 1704>", "<U4 [1] 1705>", "<U4 [1] 1706>", "<U4 [1] 1707>", "<U4 [1] 1708>", "<U4 [1] 1709>", "<U4 [1] 1710>",
                                            "<U4 [1] 1711>", "<U4 [1] 1712>", "<U4 [1] 1713>", "<U4 [1] 1714>", "<U4 [1] 1715>", "<U4 [1] 1716>", "<U4 [1] 1717>", "<U4 [1] 1718>",
                                            "<U4 [1] 1719>", "<U4 [1] 1720>", "<U4 [1] 1721>", ">", "<A [6] \"CGEM  \">", "<A [0]>",
                                            "<U4 [1] 1>",  // TODO: "<U4 [1] 22>", need to know what return values mean
                                            "<A [0]>", "<U1 [1] 0>", "<U1 [1] 1>", "<U1 [1] 3>", "<A [3] \"1.0\">", value12CharDate6Digits, "<A [14] \"BinChecker.una\">", "<U1 [1] 1>", "<U1 [1] 3>", "<U1 [1] 1>",
                                            "<U1 [1] 5>", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 0>", "<A [12] \"000000000000\">", "<U1 [1] 2>", "<A [12] \"000000000000\">",
                                            "<U1 [1] 1>", "<U1 [1] 5>", "<U4 [1] 0>", "<B [1] 0x00>", "<B [1] 0x01>", "<U2 [1] 4>", "<BOOLEAN [1] TRUE>", "<U1 [1] 1>",
                                            "<U1 [1] 0>", "<A [0]>", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 2>", "<BOOLEAN [1] FALSE>",
                                            "<A [16] \"0000000000000000\">", "<A [16] \"0000000000000000\">", "<A [0]>", "<A [0]>", "<A [0]>", "<A [0]>", "<A [0]>", "<A [0]>",
                                            "<A [0]>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - (DV,EC, SV) ALARMID, CONFIGALARM, SOFTREV"
        std::string command = "S1,F3: Selected Status Request (DV, EC, SV) - ALARMID, CONFIGALARMS, SOFTREV";
        std::vector<std::string> values = { "S1F4", "<L 3", "<U4 [1] 0>", "<U1 [1] 0>", "<A [3] \"1.0\">", ">" };

        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request(DV,EC, SV)-CONFIGALARMID, CONFIGCONNECT,CONFIGEVENTS,RPTYPE,CONFIGSPOOL"
        std::string command = "S1,F3: Selected Status Request - CONFIGALARMS, CONFIGCONNECT, CONFIGEVENTS, RPTYPE, CONFIGSPOOL";
        std::vector<std::string> values = { "S1F4", "<L 5", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 1>", "<BOOLEAN [1] FALSE>", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request-WBITS10,WBITS5,WBITS6"
        std::string command = "S1,F3: Selected Status Request - WBITS10, WBITS5, WBITS6";
        std::vector<std::string> values = { "S1F4", "<L 3", "<U1 [1] 1>", "<U1 [1] 1>", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - DEVICENAME, ESTABLISHCOMMUNICATIONSTIMEOUT, INITCOMMSTATE,INITCONTROLSTATE"
        const std::string valueSimulatorName = "<A [" + std::to_string(simulatorName.size()) + "] \"" + simulatorName + "\">";
        std::string command = "S1,F3: Selected Status Request - DEVICENAME, ESTABLISHCOMMUNICATIONSTIMOUT, INITCOMMSTATE, INITCONTROLSTATE";
        std::vector<std::string> values = { "S1F4", "<L 4", valueSimulatorName, "<U2 [1] 30>", "<U1 [1] 1>", "<U1 [1] 2>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - HEARTBEAT, ABORTLEVEL
        std::string command = "S1,F3: Selected Status Request - HEARTBEAT, ABORTLEVEL";
        std::vector<std::string> values = { "S1F4", "<L 2", "<U2 [1] 20>", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - ALARMID, ALARMSENABLED, ALARMSSET, ALARMSTATE, ALARMSERIAL
        std::string command = "S1,F3: Selected Status Request - ALARMID, ALARMSENABLED, ALARMSSET, ALARMSTATE, ALARMSERIAL";
        std::vector<std::string> values = { "S1F4", "<L 5", "<U4 [1] 0>", "<L 14", "<U4 [1] 1>", "<U4 [1] 2>", "<U4 [1] 3>",
                                            "<U4 [1] 4>", "<U4 [1] 5>", "<U4 [1] 6>", "<U4 [1] 7>", "<U4 [1] 8>", "<U4 [1] 9>",
                                            "<U4 [1] 10>", "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>", "<U4 [1] 14>", ">",
                                            "<L 0", ">", "<U1 [1] 0>", "<U4 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - CLOCK, CONTROLSTATE, DATAID, EVENTSENABLED
        const std::string value16CharDate8Digits = "<A [16] \"" + getDateDigits();
        const std::string valueU4DataID = "<U4 [1] " + std::to_string(dataId);
        std::string command = "S1,F3: Selected Status Request - CLOCK, CONTROLSTATE, DATAID, EVENTSENABLED";
        std::vector<std::string> values = { "S1F4", "<L 4", value16CharDate8Digits, "<U1 [1] 5>", valueU4DataID, "<L 187", "<U4 [1] 1>",
                                            "<U4 [1] 2>", "<U4 [1] 8>", "<U4 [1] 9>", "<U4 [1] 10>", "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>",
                                            "<U4 [1] 20>", "<U4 [1] 21>", "<U4 [1] 22>", "<U4 [1] 23>", "<U4 [1] 24>", "<U4 [1] 25>", "<U4 [1] 26>",
                                            "<U4 [1] 27>", "<U4 [1] 28>", "<U4 [1] 29>", "<U4 [1] 30>", "<U4 [1] 31>", "<U4 [1] 32>", "<U4 [1] 60>",
                                            "<U4 [1] 61>", "<U4 [1] 62>", "<U4 [1] 63>", "<U4 [1] 64>", "<U4 [1] 65>", "<U4 [1] 100>", "<U4 [1] 101>",
                                            "<U4 [1] 102>", "<U4 [1] 103>", "<U4 [1] 104>", "<U4 [1] 105>", "<U4 [1] 106>", "<U4 [1] 107>", "<U4 [1] 108>",
                                            "<U4 [1] 109>", "<U4 [1] 110>", "<U4 [1] 111>", "<U4 [1] 112>", "<U4 [1] 113>", "<U4 [1] 114>", "<U4 [1] 115>",
                                            "<U4 [1] 116>", "<U4 [1] 117>", "<U4 [1] 118>", "<U4 [1] 119>", "<U4 [1] 120>", "<U4 [1] 121>", "<U4 [1] 122>",
                                            "<U4 [1] 123>", "<U4 [1] 124>", "<U4 [1] 125>", "<U4 [1] 126>", "<U4 [1] 127>", "<U4 [1] 128>", "<U4 [1] 129>",
                                            "<U4 [1] 130>", "<U4 [1] 131>", "<U4 [1] 132>", "<U4 [1] 133>", "<U4 [1] 134>", "<U4 [1] 135>", "<U4 [1] 136>",
                                            "<U4 [1] 137>", "<U4 [1] 138>", "<U4 [1] 139>", "<U4 [1] 140>", "<U4 [1] 141>", "<U4 [1] 142>", "<U4 [1] 143>",
                                            "<U4 [1] 144>", "<U4 [1] 145>", "<U4 [1] 146>", "<U4 [1] 147>", "<U4 [1] 148>", "<U4 [1] 149>", "<U4 [1] 150>",
                                            "<U4 [1] 151>", "<U4 [1] 152>", "<U4 [1] 153>", "<U4 [1] 154>", "<U4 [1] 155>", "<U4 [1] 156>", "<U4 [1] 157>",
                                            "<U4 [1] 158>", "<U4 [1] 159>", "<U4 [1] 160>", "<U4 [1] 161>", "<U4 [1] 162>", "<U4 [1] 163>", "<U4 [1] 164>",
                                            "<U4 [1] 165>", "<U4 [1] 166>", "<U4 [1] 167>", "<U4 [1] 168>", "<U4 [1] 169>", "<U4 [1] 170>", "<U4 [1] 501>",
                                            "<U4 [1] 515>", "<U4 [1] 516>", "<U4 [1] 517>", "<U4 [1] 518>", "<U4 [1] 519>", "<U4 [1] 520>", "<U4 [1] 521>",
                                            "<U4 [1] 523>", "<U4 [1] 524>", "<U4 [1] 525>", "<U4 [1] 526>", "<U4 [1] 527>", "<U4 [1] 529>", "<U4 [1] 530>",
                                            "<U4 [1] 543>", "<U4 [1] 544>", "<U4 [1] 545>", "<U4 [1] 559>", "<U4 [1] 560>", "<U4 [1] 561>", "<U4 [1] 562>",
                                            "<U4 [1] 563>", "<U4 [1] 564>", "<U4 [1] 565>", "<U4 [1] 566>", "<U4 [1] 567>", "<U4 [1] 568>", "<U4 [1] 569>",
                                            "<U4 [1] 570>", "<U4 [1] 571>", "<U4 [1] 575>", "<U4 [1] 576>", "<U4 [1] 577>", "<U4 [1] 578>", "<U4 [1] 579>",
                                            "<U4 [1] 580>", "<U4 [1] 581>", "<U4 [1] 582>", "<U4 [1] 583>", "<U4 [1] 584>", "<U4 [1] 585>", "<U4 [1] 586>",
                                            "<U4 [1] 587>", "<U4 [1] 588>", "<U4 [1] 1214>", "<U4 [1] 1300>", "<U4 [1] 1301>", "<U4 [1] 1302>", "<U4 [1] 1303>",
                                            "<U4 [1] 1304>", "<U4 [1] 1305>", "<U4 [1] 1306>", "<U4 [1] 1307>", "<U4 [1] 1308>", "<U4 [1] 1309>", "<U4 [1] 1310>",
                                            "<U4 [1] 1311>", "<U4 [1] 1312>", "<U4 [1] 1313>", "<U4 [1] 1314>", "<U4 [1] 1315>", "<U4 [1] 1400>", "<U4 [1] 1401>",
                                            "<U4 [1] 1402>", "<U4 [1] 1403>", "<U4 [1] 1404>", "<U4 [1] 1700>", "<U4 [1] 1701>", "<U4 [1] 1702>", "<U4 [1] 1703>",
                                            "<U4 [1] 1704>", "<U4 [1] 1705>", "<U4 [1] 1706>", "<U4 [1] 1707>", "<U4 [1] 1708>", "<U4 [1] 1709>", "<U4 [1] 1710>",
                                            "<U4 [1] 1711>", "<U4 [1] 1712>", "<U4 [1] 1713>", "<U4 [1] 1714>", "<U4 [1] 1715>", "<U4 [1] 1716>", "<U4 [1] 1717>",
                                            "<U4 [1] 1718>", "<U4 [1] 1719>", "<U4 [1] 1720>", "<U4 [1] 1721>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S1F11 TEST */
    std::cout << "S1F11 TEST" << std::endl;
    {
        std::string command = "S1,F11: Status Variable Namelist Request - All status variables";
        std::vector<std::string> values = { "S1F12" ,"<L 32\n", "AbortLevel", "AlarmsEnabled" ,"AlarmsSet", "AlarmState", "AlarmSerial", "CLOCK", 
                                           "ControlState", "DataId", "EventsEnabled", "MDLN", "PPExecName", "PreviousCEID", 
                                           "PreviousCommand", "PreviousControlState", "PreviousProcessState", "ProcessState", 
                                           "SOFTREV", "Time", "SpoolCountActual", "SpoolCountTotal", "SpoolFullTime", "SpoolLoadSubstate", 
                                           "SpoolStartTime", "SpoolState", "SpoolUnloadSubstate", "CurrentLotId", "CurrentLoadedJobName", 
                                           "CurrentLoadedJobVersion", "CardType", "CardID", "CurrentWorkingSTDF", "CurrentSTDF"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S1,F11: Status Variable Namelist Request - CONTROLSTATE, MDLN, SOFTREV";
        std::vector<std::string> values = {"S1F12", "<L 3\n","ControlState", "MDLN", "SOFTREV"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S1,F11: Status Variable Namelist Request (DV, EC, SV) - ALARMID, CONFIGALARMS, SOFTREV";
        std::vector<std::string> values = {"S1F12", "<L 3\n","AlarmID", "ConfigAlarms", "SOFTREV"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S1F13, S1F15, S1F17, S1F65 TEST */
    std::cout << "S1F13, S1F15, S1F17, S1F65 TEST" << std::endl;
    {
        std::string command = "S1,F13: Connect Request";
        std::vector<std::string> values = {"S1F14", "<L 2\n", "<B [1] 0x00>", "L 2\n", "<A [6] \"CGEM  \">", "<A [3] \"1.0\">", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        BOOST_TEST(static_cast<int>(GetUxiManager()->gem().GetControlState()) == static_cast<int>(LTXC::Uxi::GemControlState::OnlineRemote));
        std::string command = "S1,F15: Request Off-Line";
        TestSMLCommand(hostControls, command, commandMap[command], {"S1F16"} );
        BOOST_TEST(static_cast<int>(GetUxiManager()->gem().GetControlState()) == static_cast<int>(LTXC::Uxi::GemControlState::HostOffLine));
        dataId++;
    }
    {
        std::string command = "S1,F17: Request On-Line";
        TestSMLCommand(hostControls, command, commandMap[command], {"S1F18"} );
        BOOST_TEST(static_cast<int>(GetUxiManager()->gem().GetControlState()) == static_cast<int>(LTXC::Uxi::GemControlState::OnlineRemote));
        dataId++;
    }
    {
        std::string command = "S1,F65: Connect Request - Format 1";
        std::vector<std::string> values = {"S1F66", "<L 2\n", "<B [1] 0x00>", "L 2\n", "<A [6] \"CGEM  \">", "<A [3] \"1.0\">", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S1,F65: Connect Request - Format 2";
        std::vector<std::string> values = {"S1F66", "<L 2\n", "<B [1] 0x00>", "L 2\n", "<A [6] \"CGEM  \">", "<A [3] \"1.0\">", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F13 TEST */
    std::cout << "S2F13 TEST" << std::endl;
    {
        std::string command = "S2,F13: Equipment Constant Request - All equipment constants";
        std::vector<std::string> values = {"S2F14", "<L 19\n", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 1>", "<U2 [1] 30>", "<U1 [1] 1>", 
                                           "<U1 [1] 2>", "<U2 [1] 20>", "<BOOLEAN [1] FALSE>", "<U1 [1] 1>", "<U1 [1] 1>", "<U1 [1] 1>", 
                                           "<U1 [1] 3>", "<U1 [1] 5>", "<U4 [1] 0>", "<U2 [1] 4>", "<BOOLEAN [1] TRUE>", 
                                           "<U1 [1] 1>", "<U1 [1] 0>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - CONFIGALARMS, CONFIGCONNECT, CONFIGEVENTS";
        std::vector<std::string> values = {"S2F14", "<L 3\n", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 1>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        // Non-standard version
        command = "S2,F13: Equipment Constant Request (Non-standard version) - CONFIGALARMS, CONFIGCONNECT, CONFIGEVENTS";
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request (DV, EC, SV) - ALARMID, CONFIGALARMS, SOFTREV";
        std::vector<std::string> values = {"S2F14", "<L 3\n", "<U4 [1] 0>", "<U1 [1] 0>", "<A [3] \"1.0\">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F31 TEST*/
    std::cout << "S2F31 TEST" << std::endl;
    {
        std::string command = "S2,F31: Date and Time Send - Format 1. TIMEFORMAT = 0";
        std::vector<std::string> values = {"S2F32", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F31: Date and Time Send - Format 2. TIMEFORMAT = 1";
        std::vector<std::string> values = {"S2F32", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F31: Date and Time Send - Format 1. TIMEFORMAT = 0";
        std::string recvMsg;
        // replace the 121119140010 by 121119140
        std::string commandStr = commandMap[command];
        std::string target = "121119140010";
        std::string result = "121119140";
        commandStr.replace(commandStr.find(target), target.length(), result);
        std::cout << "\t" << command << " with wrong data" << std::endl;
        BOOST_TEST(SendTimeout == hostControl.sendSMLMsg(commandStr, recvMsg));
        BOOST_TEST(recvMsg.empty());
    }
    {
        std::string command = "S2,F31: Date and Time Send - Format 2. TIMEFORMAT = 1";
        std::string recvMsg;
        // replace the 2012111914001010 by 20121119140010
        std::string commandStr = commandMap[command];
        std::string target = "2012111914001010";
        std::string result = "20121119140010";
        commandStr.replace(commandStr.find(target), target.length(), result);
        std::cout << "\t" << command << " with wrong data" << std::endl;
        BOOST_TEST(SendTimeout == hostControl.sendSMLMsg(commandStr, recvMsg));
        BOOST_TEST(recvMsg.empty());
    }
    /* S2F15, S2F17 TEST */
    std::cout << "S2F15, S2F17 TEST" << std::endl;
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 0";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - TIMEFORMAT = 1";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
        command = "S2,F17: Date and Time Request";
        values = {"S2F18", "<A [16] \"201211191401"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 1";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 2";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }        
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGCONNECT = 1";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGEVENTS = 0";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGEVENTS = 1";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - RPTYPE = FALSE";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - RPTYPE = TRUE";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - TIMEFORMAT = 0";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - TIMEFORMAT = 1";
        std::vector<std::string> values = {"S2F16", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        dataId++;
    }
    /* S7F1,S1F3,S7F17,S7F19, S7F5 TEST */
    std::cout << "S7F1,S1F3,S7F17,S7F19, S7F5 TEST" << std::endl;
    {
        std::string command = "S7,F1: Process Program Load Inquire";
        std::vector<std::string> values = {"S7F2", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F3: Process Program Send";
        std::vector<std::string> values = {"S7F4", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = {"S7F20", "<L 10", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">", 
                                           "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [17] \"BinCheckerInBuild\">", 
                                           "<A [24] \"BinCheckerNeverLoad_xtrf\">", "<A [21] \"BinCheckerNoLoad_xtrf\">", 
                                           "<A [26] \"BinCheckerRunTimeError.una\">", "<A [27] \"BinCheckerRunTimeError_xtrf\">", 
                                           "<A [15] \"BinChecker_xtrf\">", "<A [22] \"STDFContextUpdate_xtrf\">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().DeleteRecipe("BinCheckerInBuild");
        dataId++;
        std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = {"S7F20", "<L 9", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">", 
                                           "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [24] \"BinCheckerNeverLoad_xtrf\">", 
                                           "<A [21] \"BinCheckerNoLoad_xtrf\">", "<A [26] \"BinCheckerRunTimeError.una\">", 
                                           "<A [27] \"BinCheckerRunTimeError_xtrf\">", "<A [15] \"BinChecker_xtrf\">", 
                                           "<A [22] \"STDFContextUpdate_xtrf\">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F3: Process Program Send";
        std::vector<std::string> values = {"S7F4", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = {"S7F20", "<L 10", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">", 
                                           "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [17] \"BinCheckerInBuild\">", 
                                           "<A [24] \"BinCheckerNeverLoad_xtrf\">", "<A [21] \"BinCheckerNoLoad_xtrf\">", 
                                           "<A [26] \"BinCheckerRunTimeError.una\">", "<A [27] \"BinCheckerRunTimeError_xtrf\">", 
                                           "<A [15] \"BinChecker_xtrf\">", "<A [22] \"STDFContextUpdate_xtrf\">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F17: Process Program Delete";
        std::vector<std::string> values = {"S7F18", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = {"S7F20", "<L 9", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">", 
                                           "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [24] \"BinCheckerNeverLoad_xtrf\">", 
                                           "<A [21] \"BinCheckerNoLoad_xtrf\">", "<A [26] \"BinCheckerRunTimeError.una\">", 
                                           "<A [27] \"BinCheckerRunTimeError_xtrf\">", "<A [15] \"BinChecker_xtrf\">", 
                                           "<A [22] \"STDFContextUpdate_xtrf\">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F15, S2F17 TEST */
    /* S7F1,S1F3,S7F17,S7F19, S7F5 TEST */
    /* S2F23, S2F25, S2F29 TEST */
    std::cout << "S2F23, S2F25, S2F29 TEST" << std::endl;
    {
        std::string command = "S2,F23: Trace initialize send";
        std::vector<std::string> values = {"S2F24", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F23: Trace initialize send (Non-standart version)";
        std::vector<std::string> values = {"S2F24", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F23: Trace initialize send - Replace existing trace with new one";
        std::vector<std::string> values = {"S2F24", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F23: Trace initialize send - Cancel trace with specified TRID";
        std::vector<std::string> values = {"S2F24", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F23: Trace initialize send - Add new trace";
        std::vector<std::string> values = {"S2F24", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F25: Diagnostic Loopback Request";
        std::vector<std::string> values = {"S2F26", "<B [1] 0x01>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F29: Equipment Constant Namelist Request - CONFIGALARMS, CONFIGCONNECT, CONFIGEVENTS";
        std::vector<std::string> values = {"S2F30", "<L 3\n", "<L 6\n", 
                                           "<U4 [1] 1>", "<A [12] \"ConfigAlarms\">", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 0>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 2>", "<A [13] \"ConfigConnect\">", "<U1 [1] 1>", "<U1 [1] 2>", "<U1 [1] 2>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 3>", "<A [12] \"ConfigEvents\">", "<U1 [1] 0>", "<U1 [1] 1>", "<U1 [1] 1>", "<A [0]>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {   
        std::string command = "S2,F29: Equipment Constant Namelist Request - All equipment constants";
        std::vector<std::string> values = {"S2F30", "<L 19\n", "<L 6\n", 
                                           "<U4 [1] 1>", "<A [12] \"ConfigAlarms\">", "<U1 [1] 0>", "<U1 [1] 2>", "<U1 [1] 0>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 2>", "<A [13] \"ConfigConnect\">", "<U1 [1] 1>", "<U1 [1] 2>", "<U1 [1] 2>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 3>", "<A [12] \"ConfigEvents\">", "<U1 [1] 0>", "<U1 [1] 1>", "<U1 [1] 1>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 6>", "<A [30] \"EstablishCommunicationsTimeout\">", "<U2 [1] 0>", "<U2 [1] 1800>", "<U2 [1] 30>", "<A [1] \"s\">", ">", "<L 6\n", 
                                           "<U4 [1] 8>", "<A [13] \"InitCommState\">", "<U1 [1] 0>", "<U1 [1] 1>", "<U1 [1] 1>", "<A [0]>", ">", "<L 6\n", 
                                           "<U4 [1] 9>", "<A [16] \"InitControlState\">", "<U1 [1] 1>", "<U1 [1] 2>", "<U1 [1] 2>", "<A [0]>","<L 6\n", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F29: Equipment Constant Namelist Request - HEARTBEAT, CONFIGCONNECT, CONFIGEVENTS";
        std::vector<std::string> values = {"S2F30", "<L 3\n", 
                                           "<L 6\n", "<U4 [1] 10>", "<A [9] \"Heartbeat\">", "<U2 [1] 0>", "<U2 [1] 1800>", "<U2 [1] 20>", "<A [1] \"s\">", ">", 
                                           "<L 6\n", "<U4 [1] 2>", "<A [13] \"ConfigConnect\">", "<U1 [1] 1>", "<U1 [1] 2>", "<U1 [1] 2>", "<A [0]>", ">",
                                           "<L 6\n", "<U4 [1] 3>", "<A [12] \"ConfigEvents\">", "<U1 [1] 0>", "<U1 [1] 1>", "<U1 [1] 1>", "<A [0]>", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F33, S2F35, S2F37, S2F39 TEST */
    std::cout << "S2F33, S2F35, S2F37, S2F39 TEST" << std::endl;
    {
        std::string command = "S2,F33: Define Report - Delete all reports";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define 2 new reports RPTID = 1, RPTID = 2";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define new report RPTID = 3";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define 2 new reports RPTID = 11, RPTID = 12";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define new report RPTID = 13";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define report with existing ID RPTID = 1";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x03>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report 1010 - UUT Stop, Site, Serial, Hard, HardName, Soft, SoftName, TestStatus, TsemPass, LastFail, LastFailName, Retest, TestTime/s, TestTime/ms, Num Tests";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F35: Link Event Report - Link RPTID = 1,RPTID = 2 to CEID = 30 and RPTID = 3 to CEID = 27, RPTID=1010 to CEID = 31";
        std::vector<std::string> values = {"S2F36", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F35: Link Event Report - RPTID=1010, Dut Results to CEID = 32";
        std::vector<std::string> values = {"S2F36", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F37: Enable/Disable Event Report - Enable reportings for CEID = 31";
        std::vector<std::string> values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F37: Enable/Disable Event Report - Disable reportings for CEID = 31";
        std::vector<std::string> values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F37: Enable/Disable Event Report - Enable all CEIDs";
        std::vector<std::string> values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F37: Enable/Disable Event Report - Disable all CEIDs";
        std::vector<std::string> values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Delete Report 1010 - UUT Stop, Site, Serial, Hard, HardName, Soft, SoftName, TestStatus, TsemPass, LastFail, LastFailName, Retest, TestTime/ms, Num Tests";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F39: Multi-Block Inquire (Should be ignored by eq)";
        std::vector<std::string> values = {"S2F40", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report 1010 - UUT Stop, Site, Serial, Hard, HardName, Soft, SoftName, TestStatus, TsemPass, LastFail, LastFailName, Retest, TestTime/s, TestTime/ms, Num Tests";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Delete all reports";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F43, S2F45, S2F47 TEST */
    std::cout << "S2F43, S2F45, S2F47 TEST" << std::endl;
    {
        std::string command = "S2,F43: Reset Spooling Streams and Functions - STRID = 2 and FCNID = 15";
        std::vector<std::string> values = {"S2F44", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F43: Reset Spooling Streams and Functions - Enable spooling for all messages  within STRID = 2 stream";
        std::vector<std::string> values = {"S2F44", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F43: Reset Spooling Streams and Functions - Disable spooling of all messages";
        std::vector<std::string> values = {"S2F44", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F45: Define Variable Limits Attributes - VID = 21";
        std::vector<std::string> values = {"S2F46", "<B [1] 0x01>", "<L 1", "<L 3", "<U4 [1] 21>", "<B [1] 0x02>", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F47: Variable Limit Attribute Request - VID = 21";
        std::vector<std::string> values = {"S2F48", "<L 1", "<L 2", "<U4 [1] 21>", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F47: Variable Limit Attribute Request - VID = 777";
        std::vector<std::string> values = {"S2F48", "<L 1", "<L 2", "<U4 [1] 777>", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S5F3, S5F5, S5F7 TEST*/
    std::cout << "S5F3, S5F5, S5F7 TEST" << std::endl;
    {
        std::string command = "S5,F3: Enable/Disable Alarm Send - Disable all";
        std::vector<std::string> values = {"S5F4", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S5,F7: List Enabled Alarms Request";
        std::vector<std::string> values = {"S5F8", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S5,F3: Enable/Disable Alarm Send - Enable all";
        std::vector<std::string> values = {"S5F4", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S5,F7: List Enabled Alarms Request";
        std::vector<std::string> values = {"S5F8", "<L 14", 
                                           "<L 3", "<B [1] 0x06>", "<U4 [1] 1>", "<A [12] \"PWR_UP_ERROR\">", ">", 
                                           "<L 3", "<B [1] 0x05>", "<U4 [1] 2>", "<A [13] \"RUNTIME_ERROR\">", ">", 
                                           "<L 3", "<B [1] 0x06>", "<U4 [1] 3>", "<A [16] \"HARDWARE_FAILURE\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 4>", "<A [37] \"Tester executive initialization error\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 5>", "<A [39] \"Tester executive deinitialization error\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 6>", "<A [30] \"Process Program does not exist\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 7>", "<A [32] \"Process Program selection failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 8>", "<A [12] \"Start failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 9>", "<A [11] \"Stop failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 10>", "<A [12] \"Abort failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 11>", "<A [12] \"Pause failed\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S5,F5: List Alarms Request - ALID = 1";
        std::vector<std::string> values = {"S5F6", "<L 1", "<L 3", "<B [1] 0x06>", "<U4 [1] 1>", "<A [12] \"PWR_UP_ERROR\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S5,F5: List Alarms Request - All ALIDs";
        std::vector<std::string> values = {"S5F6", "<L 14", 
                                           "<L 3", "<B [1] 0x06>", "<U4 [1] 1>", "<A [12] \"PWR_UP_ERROR\">", ">", 
                                           "<L 3", "<B [1] 0x05>", "<U4 [1] 2>", "<A [13] \"RUNTIME_ERROR\">", ">", 
                                           "<L 3", "<B [1] 0x06>", "<U4 [1] 3>", "<A [16] \"HARDWARE_FAILURE\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 4>", "<A [37] \"Tester executive initialization error\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 5>", "<A [39] \"Tester executive deinitialization error\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 6>", "<A [30] \"Process Program does not exist\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 7>", "<A [32] \"Process Program selection failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 8>", "<A [12] \"Start failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 9>", "<A [11] \"Stop failed\">", ">", 
                                           "<L 3", "<B [1] 0x07>", "<U4 [1] 10>", "<A [12] \"Abort failed\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S6F15,S6F17, S6F19,S6F21, S6F23 TEST */
    std::cout << "S6F15,S6F17, S6F19,S6F21, S6F23 TEST" << std::endl;
    {
        std::string command = "S6,F15: Event Report Request - CEID = 31";
        dataId++; // TODO: additional increment
        std::vector<std::string> values = {"S6F16", "<L 3", "<U4 [1] " + std::to_string(dataId++) + ">", "<U4 [1] 31>", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F17: Annotated Event Report Request - CEID = 31";
        std::vector<std::string> values = {"S6F18", "<L 3", "<U4 [1] " + std::to_string(dataId++) + ">", "<U4 [1] 1>", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F19: Request Report Request - RPTID = 1";
        std::vector<std::string> values = {"S6F20", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report - Define 2 new reports RPTID = 11, RPTID = 12";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F19: Request Report Request - RPTID = 11";
        std::vector<std::string> values = {"S6F20", "<L 4", 
                                           "<A [" + std::to_string(simulatorName.length()) + "] \"" + simulatorName + "\">", 
                                           "<U1 [1] 5>", 
                                           "<U1 [1] 1>",
                                           "<U1 [1] 3>",
                                           ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F19: Request Report Request - RPTID = 12";
        std::vector<std::string> values = {"S6F20", "<L 2", "<A [" + std::to_string(simulatorName.length()) + "] \"" + simulatorName + "\">", "<U2 [1] 20>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F21: Request Annotated Report Request - RPTID = 1";
        std::vector<std::string> values = {"S6F22", "<L 0", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F21: Request Annotated Report Request - RPTID = 11";
        std::vector<std::string> values = {"S6F22", "<L 4", 
                                           "<L 2", "<U4 [1] 5>", "<A [" + std::to_string(simulatorName.length()) + "] \"" + simulatorName + "\">", ">", 
                                           "<L 2", "<U4 [1] 28>", "<U1 [1] 5>", ">", 
                                           "<L 2", "<U4 [1] 37>", "<U1 [1] 1>", ">",
                                           "<L 2", "<U4 [1] 38>", "<U1 [1] 3>", ">",
                                           ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F21: Request Annotated Report Request - RPTID = 12";
        std::vector<std::string> values = {"S6F22", "<L 2", 
                                           "<L 2", "<U4 [1] 5>", "<A [" + std::to_string(simulatorName.length()) + "] \"" + simulatorName + "\">", ">", 
                                           "<L 2", "<U4 [1] 10>", "<U2 [1] 20>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F23: Request Spooled Data - Transmit spooled messages RSDC = 0";
        std::vector<std::string> values = {"S6F24", "<B [1] 0x02>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S6,F23: Request Spooled Data - Purge spooled messages RSDC = 1";
        std::vector<std::string> values = {"S6F24", "<B [1] 0x02>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* S2F33, S2F35, S2F37, S2F39 TEST */
    /* S2F43, S2F45, S2F47 TEST */
    /* S5F3, S5F5, S5F7 TEST */
    /* S6F15,S6F17, S6F19,S6F21, S6F23 TEST */
    /* S10F3, S10F5, S10F9 TEST */
    std::cout << "S10F3, S10F5, S10F9 TEST" << std::endl;
    {
        // The Terminal Services window appears with the following:
        //   "SINGLE: TEST TEXT"
        std::string command = "S10,F3: Terminal Display,Single";
        std::vector<std::string> values = { "S10F4", "<B [1] 0x01>" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        // TODO: check terminal serviece received message
        gemCallback->waitFor("SINGLE: TEST TEXT");
        gemCallback->clear();
    }
    {
        // The Terminal Services window appears with the following:
        //   "MULTI-BLOCK: TEST TEXT1"
        //   "MULTI-BLOCK: TEST TEXT2"
        std::string command = "S10,F5: Terminal Display,Multi-block";
        TestSMLCommand(hostControls, command, commandMap[command], {});
        // TODO: check terminal serviece received message
        gemCallback->waitFor("MULTI-BLOCK: TEST TEXT1\nMULTI-BLOCK: TEST TEXT2");
        gemCallback->clear();
    }
    {
        // The Terminal Services window appears with the following:
        //   "BROADCAST: TEST TEXT"
        std::string command = "S10,F9: Broadcast";
        TestSMLCommand(hostControls, command, commandMap[command], {});
        // TODO: check terminal serviece received message
        gemCallback->waitFor("BROADCAST: TEST TEXT");
        gemCallback->clear();
    }
    /* FADEMO - buttons for Loading unloading ,starting etc. from Fademo, fademo.log file TEST */
    /* Sending Events TEST */
    /* Status Variables TEST */
    std::cout << "Status Variables TEST" << std::endl;
    {
        std::string command = "S2,F13: Status Variable Request - ABORTLEVEL SVID=21";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Status Variable Request - ALARMSENALBED SVID=23";
        std::vector<std::string> values = { "S2F14", "<L 1", "<L 14", "<U4 [1] 1>", "<U4 [1] 2>", "<U4 [1] 3>", "<U4 [1] 4>",
                                            "<U4 [1] 5>", "<U4 [1] 6>", "<U4 [1] 7>", "<U4 [1] 8>", "<U4 [1] 9>", "<U4 [1] 10>",
                                            "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>", "<U4 [1] 14>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Status Variable Request - ALARMSSET SVID=24";
        std::vector<std::string> values = { "S2F14", "<L 1", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Status Variable Request - ALARMSTATE SVID=25";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* Technical Intervention TEST */
}

BOOST_AUTO_TEST_CASE(programLoadTests)
{
    std::cout << "Program Load Tests" << std::endl;
    {
        const std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = { "S7F20", "<L 9", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">",
                                            "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [24] \"BinCheckerNeverLoad_xtrf\">",
                                            "<A [21] \"BinCheckerNoLoad_xtrf\">", "<A [26] \"BinCheckerRunTimeError.una\">", "<A [27] \"BinCheckerRunTimeError_xtrf\">",
                                            "<A [15] \"BinChecker_xtrf\">", "<A [22] \"STDFContextUpdate_xtrf\">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }

    // wait for function pointer returns true or until timeout
    auto waitUntil = [&](std::function<bool(int)> func, int timeout) {
        while (timeout > 0) {
            if (func(timeout)) {
                return true;
            }
            --timeout;
            sleep(1);
        }
        return false;
    };
    auto unloadProgram = [&]() {
        if (GetUxiManager()->testerSession().IsLoaded()) {
            // unload program
            std::string command = "S2,F41: Commands - UNLOAD";
            std::vector<std::string> values = {"<L 2", "<B [1] 0x04>", "<L 0", ">", ">"};
            int timeout = 10;

            TestSMLCommand(hostControls, command, commandMap[command], values );
            while (timeout > 0) {
                --timeout;
                if (!GetUxiManager()->testerSession().IsLoaded()) {
                    break;
                }
                sleep(1);
            }
            BOOST_TEST(timeout >= 0);

            // TODO: how to confirm the tester is ready for loading program?
            timeout = 10;
            while (timeout > 0) {
                --timeout;
                if (!GetUxiManager()->testerSession().IsReady()) {
                    break;
                }
                sleep(1);
            }
            BOOST_TEST(timeout >= 0);
            command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
            values = { "S1F4", "<L 4", "<A [6] \"UNLOAD\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 3>", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values );
        }
    };
    auto waitForProcessStateChanged = [&](int timeout = 3) {
        std::vector<std::string> expectedValues = { "S6F11 W", "<L 3", "<U4", ">", "<U4 [1] 22>", "L 0", ">", ">." };
        waitForSendRecv(expectedValues, timeout);
    };
    auto waitForTesterSessionLoaded = [&](int timeout = 30) {
        waitForProcessStateChanged();
        std::string command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        std::vector<std::string> values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged(timeout);
        values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 6>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    };
    auto checkTesterSessionUnloaded = [&](int remaining) -> bool {
        return !GetUxiManager()->testerSession().IsLoaded();
    };
    auto checkTesterServerDown = [&](int remaining) -> bool {
        return !GetUxiManager()->testerServerUp();
    };
    auto checkTesterServerUp = [&](int remaining) -> bool {
        return GetUxiManager()->testerServerUp();
    };
    auto checkGemConnectionEstablished = [&](int remaining) {
        return hostControls[0]->isConnectionEstablished();
    };
    auto checkTesterReady = [&](int remaining) {
        return GetState()->TesterReady();
    };

    /* S1F3 TEST */
    {
        const std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForTesterSessionLoaded();
    }
    std::cout << "S1F3 TEST" << std::endl;
    {
        // 0. In FADemo in the Selected Equipment Process Programs, select BinChecker.una. Then click PP-Select. Optool should load BinChecker.una.
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request – LINKSTATE, MDLN, PPEXECNAME,PREVIOUSCEID
        std::string command = "S1,F3: Selected Status Request - LINKSTATE, MDLN, PPEXECNAME, PREVIOUSCEID";
        std::string valueU4Random = "<U4 [1] ";
        std::vector<std::string> values = { "S1F4", "<L 4", "<L 0", ">", "<A [6] \"CGEM  \">", "<A [14] \"BinChecker.una\">", "<U4 [1] 104>", ">" };
        // TODO: return empty una file
        // TODO: last integer is random
        // std::vector<std::string> values = { "S1F4", "<L 4", "<L 0", ">", "<A [6] \"CGEM  \">", "<A [0]>", valueU4Random, ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From MSL Message list box select "S1F3 Selected Status Request - PREVIOUSECOMMAND, PREVIOUSECONTROLSTATE, PREVIOUSEPROCESSSTATE,PROCESSSTATE
        std::string command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        std::vector<std::string> values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] 0>", "<U1 [1] 5>", "<U1 [1] 6>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - SOFTREV, TIME, PPCHANGENAME,PPCHANGESTATUS
        const std::string value12CharDate6Digits = "<A [12] \"" + getDateDigits(2);
        std::string command = "S1,F3: Selected Status Request - SOFTREV, TIME, PPCHANGENAME, PPCHANGESTATUS";
        std::vector<std::string> values = { "S1F4", "<L 4", "<A [3] \"1.0\">", value12CharDate6Digits, "<A [14] \"BinChecker.una\">", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - OFFLINESUBSTATE, ONLINEFAILED, ONLINESUBSTATE
        std::string command = "S1,F3: Selected Status Request - OFFLINESUBSTATE, ONLINEFAILED, ONLINESUBSTATE";
        std::vector<std::string> values = { "S1F4", "<L 3", "<U1 [1] 3>", "<U1 [1] 1>", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - MAXSPOOLTRANSMIT, SPOOLCOUNTACTUAL,SPOOLCOUNTTOTAL,SPOOLFULTIME
        std::string command = "S1,F3: Selected Status Request - MAXSPOOLTRANSMIT, SPOOLCOUNTACTUAL, SPOOLCOUNTTOTAL, SPOOLFULLTIME";
        std::vector<std::string> values = { "S1F4", "<L 4", "<U4 [1] 0>", "<U4 [1] 0>", "<U4 [1] 0>", "<A [12] \"000000000000\">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request – SPOOLLOADSUBSTATE,SPOOLSTARTTIME,SPOOLSTATE,SPOOLUNLOADSUMSTATE
        std::string command = "S1,F3: Selected Status Request - SPOOLLOADSUBSTATE, SPOOLSTARTTIME, SPOOLSTATE, SPOOLUNLOADSUBSTATE";
        std::vector<std::string> values = { "S1F4", "<L 4", "<U1 [1] 2>", "<A [12] \"000000000000\">", "<U1 [1] 1>", "<U1 [1] 5>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request - GEMLIMITESVID,GEMEVENTLIMIT,GEMTRANSIONTYPE,GEMLIMITSDELAY
        std::string command = "S1,F3: Selected Status Request - GEMLIMITSVID, GEMEVENTLIMIT, GEMTRANSIONTYPE, GEMLIMITSDELAY";
        std::vector<std::string> values = { "S1F4", "<L 4", "<U4 [1] 0>", "<B [1] 0x00>", "<B [1] 0x01>", "<U2 [1] 4>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    // TODO: need to add lot name: MYLOT
    // {
    //     // 1. Send SML from Fademo for Selected status request.
    //     // 2. From SML Message list box select "S2F41 Commands-START_LOT" and Send.
    //     // 3. From SML Message list box select "S1F3 Selected Status Request – OVERWRITESPOOL,TIMEFORMAT,CURRENTLOTID,ECIDCHANGE
    //     {
    //         std::string command = "S2,F41: Commands - START_LOT";
    //         std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x40>", "<L 0", ">" };
    //         TestSMLCommand(hostControls, command, commandMap[command], values );
    //     }
    //     {
    //         std::string command = "S1,F3: Selected Status Request - OVERWRITESPOOL, TIMEFORMAT, CURRENTLOTID, ECIDCHANGE";
    //         std::vector<std::string> values = { "S1F4", "<L 4", "<BOOLEAN [1] TRUE>", "<U1 [1] 0>", "<A [5] \"MYLOT\">", "<U4 [1] 0>", ">" };
    //         // TODO: empty lot name
    //         // std::vector<std::string> values = { "S1F4", "<L 4", "<BOOLEAN [1] TRUE>", "<U1 [1] 0>", "<A [0]>", "<U4 [1] 0>", ">" };
    //         TestSMLCommand(hostControls, command, commandMap[command], values );
    //     }
    // }
    {
        // 1. Send SML from Fademo for Selected status request.
        // 2. From SML Message list box select "S1F3 Selected Status Request (non standart version) -CONTROLSTATE, MDLN, SOFTREV
        std::string command = "S1,F3: Selected Status Request (Non-standart version) - CONTROLSTATE, MDLN, SOFTREV";
        std::vector<std::string> values = { "S1F4", "<L 3", "<U1 [1] 5>", "<A [6] \"CGEM  \">", "<A [3] \"1.0\">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
    /* SML message TEST */
    std::cout << "SML message TEST" << std::endl;
    {
        std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForTesterSessionLoaded();
        command = "S2,F41: Commands - PAUSE";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        BOOST_TEST(!GetUxiManager()->programSession().IsRunning());
        command = "S2,F41: Commands - SINGLE";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        BOOST_TEST(GetUxiManager()->programSession().IsRunning());
        waitForProcessStateChanged();
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [6] \"SINGLE\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 11>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
    {
        std::string command = "S2,F41: Commands - SHUT-DOWN";
        TestSMLCommand(hostControls, command, commandMap[command], {} );
        std::vector<std::string> expectedValues = { "S1F4", "<L 2", "<U1[1] 1>", "<U1[1] 5>", ">." };
        waitForSendRecv(expectedValues, 3);
        int timeout = 3;
        while (timeout > 0 && LTXC::Cosmos::ProcessInfo::getProcessIds("utlmon", false, simulatorName).size() != 0) {
            --timeout;
            sleep(1);
        }
        BOOST_TEST(timeout > 0);
        timeout = 3;
        while (timeout > 0 && LTXC::Cosmos::ProcessInfo::getProcessIds("cgem", false, simulatorName).size() != 0) {
            --timeout;
            sleep(1);
        }
        BOOST_TEST(timeout > 0);

        BOOST_TEST(restartUtlmon()); // restart utlmon and cgem process
        timeout = 9;
        while (timeout > 0 && !GetState()->TesterReady()) {
            --timeout;
            sleep(1);
        }
        BOOST_TEST(timeout > 0);
        timeout = 9;
        while (timeout > 0 && !hostControls[0]->isConnectionEstablished()) {
            --timeout;
            sleep(1);
        }
        BOOST_TEST(timeout > 0);
        addPpids();
        command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = { "S7F20", "<L 9", "<A [14] \"BinChecker.una\">", "<A [21] \"BinCheckerBadLoad.una\">",
                                    "<A [22] \"BinCheckerBadLoad_xtrf\">", "<A [24] \"BinCheckerNeverLoad_xtrf\">",
                                    "<A [21] \"BinCheckerNoLoad_xtrf\">", "<A [26] \"BinCheckerRunTimeError.una\">", "<A [27] \"BinCheckerRunTimeError_xtrf\">",
                                    "<A [15] \"BinChecker_xtrf\">", "<A [22] \"STDFContextUpdate_xtrf\">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - LOCAL";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x00>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        BOOST_TEST(static_cast<int>(LTXC::Uxi::GemControlState::OnlineLocal) == static_cast<int>(GetUxiManager()->gem().GetControlState()));
    }
    {
        GetUxiManager()->gem().SetControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        std::string command = "S1,F3: Selected Status Request (Non-standart version) - CONTROLSTATE, MDLN, SOFTREV";
        std::vector<std::string> values = { "S1F4", "<L 3", "<U1 [1] 5>", "<A [6] \"CGEM  \">", "<A [3] \"1.0\">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // TODO restart tester is not supported
        // 1. From Fademo SML messages Select "S2F41 Commands-RESTART-TESTER"	Should restart tester. Fademo  Process State should go to INIT and then IDLE.
    }
    {
        std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        sleep(3);
        
        command = "S2,F41: Commands - ABORT_LOAD";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        BOOST_TEST(!GetUxiManager()->testerSession().IsLoaded());
        BOOST_TEST(GetUxiManager()->testerSession().IsReady());
        waitForProcessStateChanged(); // to stopping
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [9] \"ABORT_LOA\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 9>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged(); // to idle
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [9] \"ABORT_LOA\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 3>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForTesterSessionLoaded();
        command = "S2,F41: Commands - PAUSE";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        BOOST_TEST(GetUxiManager()->programSession().IsPaused());
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [5] \"PAUSE\">", "<U1 [1]", ">", "<U1 [1] ", ">", "<U1 [1] 11>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - START_LOT";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [9] \"START_LOT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 18>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged();
        values = { "S1F4", "<L 4", "<A [9] \"START_LOT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 11>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - RESUME";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged();
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [6] \"RESUME\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 8>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - END_LOT";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged();
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [7] \"END_LOT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 6>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - START_LOT NO Param";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged();
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [9] \"START_LOT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 8>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - PAUSE";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [5] \"PAUSE\">", "<U1 [1]",  ">", "<U1 [1] ", ">", "<U1 [1] 11>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F41: Commands - RESUME";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [6] \"RESUME\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 8>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F41: Commands - END_LOT";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        values = { "S1F4", "<L 4", "<A [7] \"END_LOT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 6>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
    /* Equipment Constants TEST */
    std::cout << "Equipment Constants TEST" << std::endl;
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 0";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGALARM ECID=1";
        values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGALARM ECID=1";
        values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 2";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGALARM ECID=1";
        values = { "S2F14", "<L 1", "<U1 [1] 2>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    // Skipp the load BinCheckerBadLoad test since the test is tested in negative test.
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGALARMS = 0";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGALARM ECID=1";
        values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGCONNECT = 2";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGCONNECT ECID=2";
        values = { "S2F14", "<L 1", "<U1 [1] 2>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGCONNECT = 1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGCONNECT ECID=2";
        values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGEVENTS = 0";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGEVENTS ECID=3";
        values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGEVENTS = 1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGEVENTS ECID=3";
        values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - DEVICENAME ECID=5";
        std::vector<std::string> values = { "S2F14", "<L 1", "<A [", std::to_string(simulatorName.length()), "] \"", simulatorName, "\"", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - ESTCOMMTIME ECID=6";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U2 [1] 30>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().EnableDefaultLinkState(false);
        std::string command = "S2,F13: Equipment Constant Request - INITCOMMSTATE ECID=8";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().EnableDefaultLinkState(true);
        std::string command = "S2,F13: Equipment Constant Request - INITCOMMSTATE ECID=8";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::EquipmentOffline);
        std::string command = "S2,F13: Equipment Constant Request - INITCONTROLSTATE ECID=9";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::AttemptOnline);
        std::string command = "S2,F13: Equipment Constant Request - INITCONTROLSTATE ECID=9";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::HostOffLine);
        std::string command = "S2,F13: Equipment Constant Request - INITCONTROLSTATE ECID=9";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineLocal);
        std::string command = "S2,F13: Equipment Constant Request - INITCONTROLSTATE ECID=9";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 2>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        std::string command = "S2,F13: Equipment Constant Request - INITCONTROLSTATE ECID=9";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 2>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - HEARTBEAT ECID=10";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U2 [1] 20>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - RPTYPE = TRUE";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - RTYPE ECID=17";
        values = { "S2F14", "<L 1", "<BOOLEAN [1] TRUE>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - RPTYPE = FALSE";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - RTYPE ECID=17";
        values = { "S2F14", "<L 1", "<BOOLEAN [1] FALSE>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - WBITS10=0 WBITS5=0 WBITS6=0";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - WBITS10, WBITS5, WBITS6";
        values = { "S1F4", "<L 3", "<U1 [1] 0>", "<U1 [1] 0>", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - WBITS10=1 WBITS5=1 WBITS6=1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S1,F3: Selected Status Request - WBITS10, WBITS5, WBITS6";
        values = { "S1F4", "<L 3", "<U1 [1] 1>", "<U1 [1] 1>", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    LTXC::Uxi::GemControlState offlineState = LTXC::Uxi::GemControlState::EquipmentOffline;
    {
        std::cout << "\t" << "SetDefaultControlState to EquipmentOffline" << std::endl;
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::EquipmentOffline);
        std::string command = "S2,F13: Equipment Constant Request - OFFLINESUBSTATE ECID=43";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] ", std::to_string(static_cast<int>(offlineState)), ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::cout << "\t" << "SetDefaultControlState to AttemptOnline" << std::endl;
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::AttemptOnline);
        offlineState = LTXC::Uxi::GemControlState::AttemptOnline;
        std::string command = "S2,F13: Equipment Constant Request - OFFLINESUBSTATE ECID=43";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] ", std::to_string(static_cast<int>(offlineState)), ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::cout << "\t" << "SetDefaultControlState to HostOffLine" << std::endl;
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::HostOffLine);
        offlineState = LTXC::Uxi::GemControlState::HostOffLine;
        std::string command = "S2,F13: Equipment Constant Request - OFFLINESUBSTATE ECID=43";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] ", std::to_string(static_cast<int>(offlineState)), ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 1. From optool Change Default Control state to "Online: Remote"  2. Use Fademo "Send SML" to send "S2,F13: Equipment Constant Request - OFFLINESUBSTATE ECID=43"	Should see the following in the Send and Receive section of SML messages (only care about S2F14 part).: S2F14     <L 1       <U1 [1] 1>    >. 
        std::cout << "\t" << "SetDefaultControlState to OnlineRemote" << std::endl;
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        std::string command = "S2,F13: Equipment Constant Request - OFFLINESUBSTATE ECID=43";        
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] ", std::to_string(static_cast<int>(offlineState)), ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - ONLINEFAILED=3";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - ONLINEFAILED ECID=44";
        values = { "S2F14", "<L 1", "<U1 [1] 3>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - ONLINEFAILED=1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - ONLINEFAILED ECID=44";
        values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineLocal);
        std::string command = "S2,F13: Equipment Constant Request - ONLINESUBSTATE ECID=45";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 4>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        std::string command = "S2,F13: Equipment Constant Request - ONLINESUBSTATE ECID=45";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - MAXSPOOLTRANSMIT ECID=47";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U4 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Equipment Constant Request - GETLIMITSDELAY ECID=61";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U2 [1] 4>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - OVERWRITESPOOL=FALSE";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - OVERWRITESPOOL ECID=63";
        values = { "S2F14", "<L 1", "<BOOLEAN [1] FALSE>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - OVERWRITESPOOL=TRUE";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - OVERWRITESPOOL ECID=63";
        values = { "S2F14", "<L 1", "<BOOLEAN [1] TRUE>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGSPOOL=0";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGSPOOL ECID=64";
        values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F15: New Equipment Constant Send - CONFIGSPOOL=1";
        std::vector<std::string> values = { "S2F16", "<B [1] 0x00>." };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F13: Equipment Constant Request - CONFIGSPOOL ECID=64";
        values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    /* Data variables TEST */
    std::cout << "Data variables TEST" << std::endl;    
    {
        std::string command = "S2,F13: Data Variable Request - ALARMID DVID=22";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U4 [1] 0>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().AddRecipe("BinChecker3", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/launch/BinChecker/Program/BinChecker.una");
        std::string command = "S2,F13: Data Variable Request - PPCHANGENAME DVID=41";
        std::vector<std::string> values = {"S2F14", "<L 1", "<A [11] \"BinChecker3\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Data Variable Request - PPCHANGESTATUS DVID=42";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U1 [1] 1>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().AddRecipe("BinChecker3", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/launch/BinChecker/Program/BinCheckerBadLoad.una");
        std::string command = "S2,F13: Data Variable Request - PPCHANGESTATUS DVID=42";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U1 [1] 2>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Data Variable Request - PPCHANGENAME DVID=41";
        std::vector<std::string> values = {"S2F14", "<L 1", "<A [11] \"BinChecker3\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().DeleteRecipe("BinChecker3");
        std::string command = "S2,F13: Data Variable Request - PPCHANGESTATUS DVID=42";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U1 [1] 3>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Data Variable Request - PPCHANGENAME DVID=41";
        std::vector<std::string> values = {"S2F14", "<L 1", "<A [11] \"BinChecker3\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineLocal);
        std::string command = "S2,F13: Data Variable Request - EDCIDCHANGE DVID=102";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U4 [1] 9>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        GetUxiManager()->gem().SetDefaultControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        std::string command = "S2,F13: Data Variable Request - EDCIDCHANGE DVID=102";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U4 [1] 9>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F33: Define Report 1010 - UUT Stop, Site, Serial, Hard, HardName, Soft, SoftName, TestStatus, TsemPass, LastFail, LastFailName, Retest, TestTime/s, TestTime/ms, Num Tests";
        std::vector<std::string> values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F35: Link Event Report - RPTID=1010, Dut Results to CEID = 32";
        values = {"S2F36", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F37: Enable/Disable Event Report - Enable reportings for CEID = 32";
        values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F33: Define Report 1020 - UUT Start Time";
        values = {"S2F34", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F35: Link Event Report - RPTID=1020, Start Units to CEID = 30";
        values = {"S2F36", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F37: Enable/Disable Event Report - Enable reportings for CEID = 30";
        values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F37: Enable/Disable Event Report - Enable all CEIDs";
        values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        values = {"S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        // wait for load program complete
        waitForTesterSessionLoaded();
        command = "S2,F41: Commands - PAUSE";
        values = {"S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );

        command = "S2,F41: Commands - SINGLE";
        values = {"S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
        std::vector<std::string> expectedValues = { "S6F11 W", "<L 3", "<U4 [1]", ">", "<U4 [1] 30>", "<L 1", "<L 2", "<U4 [1] 1020>", "<L 2", ("<A [12] \"" + getDateDigits(2)), ("<A [12] \"" + getDateDigits(2)), ">" };
        BOOST_TEST(waitForSendRecv(expectedValues, 6));
        int timeout = 3;
        while (timeout > 0) {
            --timeout;
            if (!GetUxiManager()->programSession().IsRunning()) {
                break;
            }
            sleep(1);
        }
    }
    {
        auto getRunsOfSites = [](LTXC::Uxi::ProgramSession& programSession) -> std::vector<int> 
        {
            std::vector<int> result;
            std::string executionInfo = programSession.GetSystemInformation(LTXC::Uxi::InformationType::InformationExecution);
            const std::string delim("\n");
            long unsigned int posStart(0), posEnd(0), lenOfDelim(delim.length());
            while ((posEnd = executionInfo.find(delim, posStart)) != std::string::npos)
            {
                std::string line = executionInfo.substr(posStart, posEnd - posStart);
                posStart = posEnd + lenOfDelim;
                line = line.substr(1); // Subtracts the first character('+') for the following string parsing

                int colIndex = 0;
                size_t startPos = line.find_first_not_of(' ');
                while (startPos != std::string::npos) // separeate the string by space. e.g. "1 0 0s 0s 0s" -> "1", "0", "0s", "0s", "0s"
                {
                    size_t endPos = line.find_first_of(' ', startPos);
                    if (colIndex == 1) // runs
                    {
                        result.push_back(std::stoi(line.substr(startPos, endPos - startPos)));
                        break;
                    }
                    startPos = line.find_first_not_of(' ', endPos);
                    colIndex++;
                }
            }
            return result;
        };
        LTXC::Uxi::ProgramSession programSession = GetUxiManager()->programSession();
        std::vector<int> runsOfSitesBefore(getRunsOfSites(programSession));
        for (int i = 0; i < runsOfSitesBefore.size(); ++i) {
            BOOST_TEST(runsOfSitesBefore[i] == 1);
        }
        std::vector<bool> selectedSites = programSession.GetSelectedSites();
        selectedSites[1] = false;
        selectedSites[3] = false;
        selectedSites[5] = false;
        programSession.SetSelectedSites(selectedSites);
        std::string command = "S2,F41: Commands - SINGLE";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        std::vector<std::string> expectedValues = { "S6F11 W", "<L 3", "<U4 [1]", ">", "<U4 [1] 32>", "<L 1", "<L 2", "<U4 [1] 1010>", "<L 15", (("<A [12] \"" + getDateDigits(2))), 
            "<U4 [16] 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16>", "<U4 [16] 0 17 0 18 0 19 20 21 22 23 24 25 26 27 28 29>", 
            "<U4 [16]", ">", "<L 16", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", ">",
            "<U4 [16]", ">", "<L 16", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", ">",
            "<U4 [16] ", ">", "<BOOLEAN [16] ", ">", "<U4 [16] ", ">",
            "<L 16", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", "<A ", ">", ">", 
            "<U4 [16] 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0>", "<F4 [1] ", ">", "<U4 [1] ", ">", "<U4 [16] ", ">", ">", ">", ">", ">." };
        BOOST_TEST(waitForSendRecv(expectedValues, 6));
        int timeout = 3;
        while (timeout > 0) {
            --timeout;
            if (!programSession.IsRunning()) {
                break;
            }
            sleep(1);
        }
        std::vector<int> runsOfSitesAfter(getRunsOfSites(programSession));
        for (int i = 0; i < runsOfSitesBefore.size(); ++i) {
            if (selectedSites[i + 1]) { // should skip site 0
                BOOST_TEST(runsOfSitesAfter[i] == runsOfSitesBefore[i] + 1);
            } else {
                BOOST_TEST(runsOfSitesAfter[i] == runsOfSitesBefore[i]);
            }
        }
    }
    unloadProgram();
    /* Status Variables TEST */
    std::cout << "Status Variables TEST" << std::endl;
    {
        GetError()->clearLog();

        // 1. From fademo select BinCheckerBadLoad.una and press "PP_SELECT"
        const std::string command = "S2,F41: Commands - PP_SELECT BinCheckerBadLoad.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );

        // first warning
        GetError()->waitMessage(20);
    }
    {
        // 2. Wait for errorTool to popup with error. Don't acknowledge the error yet.
        std::string command = "S2,F13: Status Variable Request - ALARMSTATE SVID=25";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 1>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    GetError()->respond();
    GetError()->waitForPublisherResponse();
    GetError()->readyForNextMessage();
    waitForTesterSessionLoaded();
    {
        // 1. Press Acknowledge on errorTool and wait for program to finish loading.
        // 2. Use Fademo "Send SML" to send "S2,F13: Status Variable Request - ALARMSTATE SVID=25"
        // 3. After verifying result, on fademo press STOP.
        std::string command = "S2,F13: Status Variable Request - ALARMSTATE SVID=25";
        std::vector<std::string> values = { "S2F14", "<L 1", "<U1 [1] 0>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        const std::string positiveInteger = "";
        const std::string valueU4positiveInteger = "<U4 [1] " + positiveInteger; // "<U4 [1] x>", where x is greater than 0
        std::string command = "S2,F13: Status Variable Request - ALARMSERIAL SVID=26";
        std::vector<std::string> values = { "S2F14", "<L 1", valueU4positiveInteger, ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        const std::string value16CharDate8Digits = "<A [16] \"" + getDateDigits();
        std::string command = "S2,F13: Status Variable Request - CLOCK SVID=27";
        std::vector<std::string> values = { "S2F14", "<L 1", value16CharDate8Digits, ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        // 2. Open and revert fademo.log and search for "Event report ". The last one should say "Event report yy with data id xx.
        // 3. The xx from step 1 should match xx from step 2.
        const std::string positiveInteger = "";
        const std::string valueU4positiveInteger = "<U4 [1] " + positiveInteger; // "<U4 [1] x>", where x is greater than 0
        std::string command = "S2,F13: Status Variable Request - DATAID SVID=29";
        std::vector<std::string> values = { "S2F14", "<L 1", valueU4positiveInteger, ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Status Variable Request - EVENTSENABLED SVID=30";
        std::vector<std::string> values = { "S2F14", "<L 1", "<L 187", "<U4 [1] 1>", "<U4 [1] 2>", "<U4 [1] 8>", "<U4 [1] 9>",
                                            "<U4 [1] 10>", "<U4 [1] 11>", "<U4 [1] 12>", "<U4 [1] 13>", "<U4 [1] 20>",
                                            "<U4 [1] 21>", "<U4 [1] 22>", "<U4 [1] 23>", "<U4 [1] 24>", "<U4 [1] 25>",
                                            "<U4 [1] 26>", "<U4 [1] 27>", "<U4 [1] 28>", "<U4 [1] 29>", "<U4 [1] 30>",
                                            "<U4 [1] 31>", "<U4 [1] 32>", "<U4 [1] 60>", "<U4 [1] 61>", "<U4 [1] 62>", 
                                            "<U4 [1] 63>", "<U4 [1] 64>", "<U4 [1] 65>", "<U4 [1] 100>", "<U4 [1] 101>", 
                                            "<U4 [1] 102>", "<U4 [1] 103>", "<U4 [1] 104>", "<U4 [1] 105>", "<U4 [1] 106>", 
                                            "<U4 [1] 107>", "<U4 [1] 108>", "<U4 [1] 109>", "<U4 [1] 110>", "<U4 [1] 111>", 
                                            "<U4 [1] 112>", "<U4 [1] 113>", "<U4 [1] 114>", "<U4 [1] 115>", "<U4 [1] 116>", 
                                            "<U4 [1] 117>", "<U4 [1] 118>", "<U4 [1] 119>", "<U4 [1] 120>", "<U4 [1] 121>", 
                                            "<U4 [1] 122>", "<U4 [1] 123>", "<U4 [1] 124>", "<U4 [1] 125>", "<U4 [1] 126>", 
                                            "<U4 [1] 127>", "<U4 [1] 128>", "<U4 [1] 129>", "<U4 [1] 130>", "<U4 [1] 131>", 
                                            "<U4 [1] 132>", "<U4 [1] 133>", "<U4 [1] 134>", "<U4 [1] 135>", "<U4 [1] 136>", 
                                            "<U4 [1] 137>", "<U4 [1] 138>", "<U4 [1] 139>", "<U4 [1] 140>", "<U4 [1] 141>", 
                                            "<U4 [1] 142>", "<U4 [1] 143>", "<U4 [1] 144>", "<U4 [1] 145>", "<U4 [1] 146>", 
                                            "<U4 [1] 147>", "<U4 [1] 148>", "<U4 [1] 149>", "<U4 [1] 150>", "<U4 [1] 151>", 
                                            "<U4 [1] 152>", "<U4 [1] 153>", "<U4 [1] 154>", "<U4 [1] 155>", "<U4 [1] 156>", 
                                            "<U4 [1] 157>", "<U4 [1] 158>", "<U4 [1] 159>", "<U4 [1] 160>", "<U4 [1] 161>", 
                                            "<U4 [1] 162>", "<U4 [1] 163>", "<U4 [1] 164>", "<U4 [1] 165>", "<U4 [1] 166>", 
                                            "<U4 [1] 167>", "<U4 [1] 168>", "<U4 [1] 169>", "<U4 [1] 170>", "<U4 [1] 501>", 
                                            "<U4 [1] 515>", "<U4 [1] 516>", "<U4 [1] 517>", "<U4 [1] 518>", "<U4 [1] 519>", 
                                            "<U4 [1] 520>", "<U4 [1] 521>", "<U4 [1] 523>", "<U4 [1] 524>", "<U4 [1] 525>", 
                                            "<U4 [1] 526>", "<U4 [1] 527>", "<U4 [1] 529>", "<U4 [1] 530>", "<U4 [1] 543>", 
                                            "<U4 [1] 544>", "<U4 [1] 545>", "<U4 [1] 559>", "<U4 [1] 560>", "<U4 [1] 561>", 
                                            "<U4 [1] 562>", "<U4 [1] 563>", "<U4 [1] 564>", "<U4 [1] 565>", "<U4 [1] 566>", 
                                            "<U4 [1] 567>", "<U4 [1] 568>", "<U4 [1] 569>", "<U4 [1] 570>", "<U4 [1] 571>", 
                                            "<U4 [1] 575>", "<U4 [1] 576>", "<U4 [1] 577>", "<U4 [1] 578>", "<U4 [1] 579>", 
                                            "<U4 [1] 580>", "<U4 [1] 581>", "<U4 [1] 582>", "<U4 [1] 583>", "<U4 [1] 584>", 
                                            "<U4 [1] 585>", "<U4 [1] 586>", "<U4 [1] 587>", "<U4 [1] 588>", "<U4 [1] 1214>", 
                                            "<U4 [1] 1300>", "<U4 [1] 1301>", "<U4 [1] 1302>", "<U4 [1] 1303>", "<U4 [1] 1304>", 
                                            "<U4 [1] 1305>", "<U4 [1] 1306>", "<U4 [1] 1307>", "<U4 [1] 1308>", "<U4 [1] 1309>", 
                                            "<U4 [1] 1310>", "<U4 [1] 1311>", "<U4 [1] 1312>", "<U4 [1] 1313>", "<U4 [1] 1314>", 
                                            "<U4 [1] 1315>", "<U4 [1] 1400>", "<U4 [1] 1401>", "<U4 [1] 1402>", "<U4 [1] 1403>", 
                                            "<U4 [1] 1404>", "<U4 [1] 1700>", "<U4 [1] 1701>", "<U4 [1] 1702>", "<U4 [1] 1703>", 
                                            "<U4 [1] 1704>", "<U4 [1] 1705>", "<U4 [1] 1706>", "<U4 [1] 1707>", "<U4 [1] 1708>", 
                                            "<U4 [1] 1709>", "<U4 [1] 1710>", "<U4 [1] 1711>", "<U4 [1] 1712>", "<U4 [1] 1713>", 
                                            "<U4 [1] 1714>", "<U4 [1] 1715>", "<U4 [1] 1716>", "<U4 [1] 1717>", "<U4 [1] 1718>", 
                                            "<U4 [1] 1719>", "<U4 [1] 1720>", "<U4 [1] 1721>", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
    {
        const std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForTesterSessionLoaded();
    }
    {
        // 1. From fademo sleect BinChecker.una and press "PP_SELECT"
        // 2. Wait for program to load.
        std::string command = "S2,F13: Selected Status Request - PPEXECNAME, PREVIOUSCEID, PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE, SOFTREV";
        std::vector<std::string> values = {"S2F14", "<L 7", "<A [14] \"BinChecker.una\">", "<U4 [1] 104>",
                                            "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] 5>", "<U1 [1] 6>", "<A [3] \"1.0\">", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        const std::string value12CharDate6Digits = "<A [12] \"" + getDateDigits(2);
        std::string command = "S2,F13: Status Variable Request - TIME SVID=40";
        std::vector<std::string> values = { "S2F14", "<L 1", value12CharDate6Digits, ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S2,F13: Selected Status Request - SPOOLCOUNTACTUAL SPOOLCOUNTTOTAL SPOOLLOADSUBSTATE SPOOLSTATE SPOOLLOADSUBSTATE";
        std::vector<std::string> values = { "S2F14", "<L 5", "<U4 [1] 0>", "<U4 [1] 0>", "<U1 [1] 2>", "<U1 [1] 1>", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
    /* Sending Events TEST */
    std::cout << "Sending Events TEST" << std::endl;
    {
        std::string command = "S2,F37: Enable/Disable Event Report - Enable all CEIDs";
        std::vector<std::string> values = {"S2F38", "<B [1] 0x00>"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    BOOST_TEST(hostControls.size() == 1);
    { // Test GemPPChangeEvent CE 1
        // TOOD: use download/delete program to test GemPPChangeEvent CE 1
        GetUxiManager()->gem().AddRecipe("README", "/vobs/lc-comp/csg_platform/unison/CGEM_SQA/launch/BinChecker/Program/BinChecker.una");
        auto& eventReport = *eventReports[0];
        GetUxiManager()->gem().DeleteRecipe("README");
        BOOST_TEST(eventReport.waitFor(1));
    }
    { // Test GemEquipmentOFFLINE CE 8
        auto& eventReport = *eventReports[0];
        GetUxiManager()->gem().SetControlState(LTXC::Uxi::GemControlState::EquipmentOffline);
        BOOST_TEST(eventReport.waitFor(8));
    }
    { // Test GemControlStateLOCAL CE 9
        auto& eventReport = *eventReports[0];
        GetUxiManager()->gem().SetControlState(LTXC::Uxi::GemControlState::OnlineLocal);
        BOOST_TEST(eventReport.waitFor(9));
    }
    { // Test GemControlStateREMOTE CE 10
        auto& eventReport = *eventReports[0];
        GetUxiManager()->gem().SetControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        BOOST_TEST(eventReport.waitFor(10));
    }
    // {
    //     // Test SpoolingDeactivated CE 12
    //     // 1. Exit Fademo. May need to ctrl-c in terminal fademo is started from. Do not exit optool.
    //     // 2. Start fademo.
    //     // TODO: exit fademo then open again
    //     // HostCntl *allocated = hostControls[0].get();
    //     hostControls[0].reset();
    //     sleep(3); // wait for fademo to exit
    //     std::shared_ptr<HostCntl> hostControl = std::make_shared<HostCntl>();
    //     hostControl->init(config.GetSysCfg(), config.GetCfgAt(0), &logger);
    //     hostControl->setHandle(0);
    //     hostControl->setNoteSendRecv(&fademoSendRecv);
    //     hostControl->setNoteAlarmReport(alarmReports[0].get());
    //     hostControl->setNoteEventReport(eventReports[0].get());
    //     hostControls[0] = hostControl;
    //     hostControl->run();
    //     {
    //         const std::string command = "S1,F1: Are you there?";
    //         const std::vector<std::string> values = { "S1F2", "<L 0", ">" };
    //         TestSMLCommand(hostControls, command, commandMap[command], values);
    //     }
    //     auto& eventReport = *eventReports[0];
    //     BOOST_TEST(eventReport.waitFor(12));
    // }
    {
        // 1. Test S10Ack CE 21
        // 2. Use Fademo "Send SML" to send "S10,F3: Terminal Display,Single.
        // 3. from Terminal Services window press "Ack" button
        // 4. Should see <timestamp>127.0.0.1:5000 DI05 Event report 21 with data id xx.
        const std::string command = "S10,F3: Terminal Display,Single";
        TestSMLCommand(hostControls, command, commandMap[command], {});
        GetUxiManager()->gem().AckMessageReceived(21); // CtlAckMsgReceived
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(21));
    }
    {
        // 1. Test the following:
        //     PPSelect-Begin CE 103
        //     GemPPSelect CE 24
        //     SetupComplete CE 26
        //     PPSelect-Complete CE 104
        //     ProcessStateChange CE 22
        // 2. From fademo select BinChecker.una
        // 3. From fademo press PP_SELECT.
        const std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        const int timeout = 30; // longer timeout for load program
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(103, timeout));
        BOOST_TEST(eventReport.waitFor(22, timeout));
        BOOST_TEST(eventReport.waitFor(24, timeout));
        BOOST_TEST(eventReport.waitFor(26, timeout));
        BOOST_TEST(eventReport.waitFor(22, timeout));
        BOOST_TEST(eventReport.waitFor(104, timeout));
        BOOST_REQUIRE(GetUxiManager()->testerSession().IsLoaded());
    }
    { // Test EquipmentConstantChange CE 23
        const std::string command = "S2,F15: New Equipment Constant Send - CONFIGCONNECT = 2";
        const std::vector<std::string> values = { "S2F16", "<B [1] 0x00>" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(23));
    }
    {
        // Test the following:
        //     StartLot-Begin CE 112
        //     LotStart CE 27
        //     StartLot-Complete CE 113
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - START_LOT";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(112));
        BOOST_TEST(eventReport.waitFor(27));
        BOOST_TEST(eventReport.waitFor(113));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // Test the following:
        //     CloseSTDF-Begin CE 162
        //     LotComplete CE 25
        //     CloseSTDF-Complete CE 163
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - CLOSE_STDF";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(162));
        BOOST_TEST(eventReport.waitFor(25));
        BOOST_TEST(eventReport.waitFor(163));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // Test the following:
        //     Pause-Begin CE 124
        //     Pause-Complete CE 125
        //     ProcessStateChange CE 22
        // 1. Use Fademo press "PAUSE"
        const std::string command = "S2,F41: Commands - PAUSE";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(124));
        BOOST_TEST(eventReport.waitFor(125));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // 2. Test the following:
        //     OpenSTDF-Begin CE 159
        //     OpenSTDF-Complete CE 160
        const std::string command = "S2,F41: Commands - OPEN_STDF";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x00>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(159));
        BOOST_TEST(eventReport.waitFor(160));
    }
    {
        // Test the following:
        //     Start-Begin CE 109
        //     StartOfDie CE 30
        //     TestRunComplete CE 142
        //     StartComplete CE 110
        //     EndOFDie CE 31
        //     DUTResults CE 32
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - SINGLE";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(109));
        BOOST_TEST(eventReport.waitFor(30));
        BOOST_TEST(eventReport.waitFor(142));
        BOOST_TEST(eventReport.waitFor(110));
        BOOST_TEST(eventReport.waitFor(22));
        BOOST_TEST(eventReport.waitFor(31));
        BOOST_TEST(eventReport.waitFor(32));
    }
    {
        // Test the following:
        //     Resume-Begin CE 127
        //     Resume-Complete CE 128
        //     ProcessStateChange CE 22
        // 1. Use Fademo press "RESUME"
        const std::string command = "S2,F41: Commands - RESUME";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(127));
        BOOST_TEST(eventReport.waitFor(128));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // Test the following:
        //     Reset-Begin CE 130
        //     Reset-Complete CE 131
        //     ProcessStateChange CE 22
        // 1. Use Fademo "Send SML" to send "S2,F41: Commands - START_LOT" It is not necessary to verify that the START_LOT events appeared again, but this step is necessary for RESET to be a valid command.
        // 2. Use Fademo "Send SML" to send "S2,F41: Commands - RESET"
        const int timeout = 30; // longer timeout for reset
        {
            const std::string command = "S2,F41: Commands - START_LOT";
            const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values);
        }
        sleep(3); // wait for server status changes
        {
            const std::string command = "S2,F41: Commands - RESET";
            const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values);
        }
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(130, timeout));
        BOOST_TEST(eventReport.waitFor(22, timeout));
        BOOST_TEST(eventReport.waitFor(22, timeout));
        BOOST_TEST(eventReport.waitFor(131, timeout));
    }
    {
        // Test the following:
        //     EndLot-Begin CE 115
        //     LotComplete CE 25
        //     EndLot-Complete CE 116
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - END_LOT";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(115));
        BOOST_TEST(eventReport.waitFor(25));
        BOOST_TEST(eventReport.waitFor(116));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // Press Reset Button from OpTool
        GetUxiManager()->programSession().Reset();
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(22));
        BOOST_TEST(eventReport.waitFor(131));
    }
    {
        // Test the following:
        //     Resume-Begin CE 127
        //     Resume-Complete CE 128
        //     ProcessStateChange CE 22
        // 1. Use Fademo press "RESUME"
        const std::string command = "S2,F41: Commands - RESUME";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x00>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(127));
        BOOST_TEST(eventReport.waitFor(22));
        BOOST_TEST(eventReport.waitFor(128));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // Test StartOfWafer CE 28.
        // From optool select Tools->xterm
        // In xterm type /ltx/com/cex -t <tester_name> -c set_start_of_wafer
        setenv("LTX_CXTESTER", "FX1", 1);
        setenv("TESTER", "FX1", 1);
        std::string command = "/ltx/com/cex -t " + simulatorName + " -c set_start_of_wafer";
        system(command.c_str());
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(28));
    }
    {
        // Test StartOfWafer CE 29.
        // From optool select Tools->xterm
        // In xterm type /ltx/com/cex -t <tester_name> -c set_end_of_wafer
        setenv("LTX_CXTESTER", "FX1", 1);
        setenv("TESTER", "FX1", 1);
        std::string command = "/ltx/com/cex -t " + simulatorName + " -c set_end_of_wafer";
        system(command.c_str());
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(29));
    }
    {
        // Test the following:
        //     Unload-Begin CE 121
        //     Unload-Complete CE 122
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - UNLOAD";
        const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values);
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(121));
        BOOST_TEST(eventReport.waitFor(122));
        BOOST_TEST(eventReport.waitFor(22));
        waitUntil(checkTesterSessionUnloaded, 20);
        waitUntil(checkTesterReady, 10);
    }
    {
        // 1. From fademo select BinCheckerBadLoad.una
        // 2. From fademo press "PP_SELECT".
        {
            const std::string command = "S2,F41: Commands - PP_SELECT BinCheckerBadLoad.una";
            const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values);
        }
        // 1. During load an errorTool message should appear.
        // 2. Revert fademo.log and go towards the bottom of the file and should see the following:
        // <timestamp> 127.0.0.1:5000 DI02 <-- S5F1 W (718)
        // S5F1 W
        // <L 3
        // <B [1] 0x85>
        // <U4 [1] 2>
        // <A [13] "RUNTIME_ERROR">
        // >.
        // And then below that should be:
        // <timestamp> 127.0.0.1:5000 DI05 Received alarm report. Alarm RUNTIME_ERROR set
        // <timestamp> 127.0.0.1:5000 DI05 Event report 62 with data id xx
        // <timestamp> 127.0.0.1:5000 DI05 Event report 22 with data id xx
        {
            std::vector<std::string> values = { "S5F1 W", "<L 3", "<B [1] 0x85>", "<U4 [1] 2>", "<A [13] \"RUNTIME_ERROR\">", ">" };
            BOOST_TEST(fademoSendRecv.waitFor(values, 20));
        }
        const int timeout = 20; // longer timeout for load program
        auto& alarmReport = *alarmReports[0];
        BOOST_TEST(alarmReport.waitFor("RUNTIME_ERROR", timeout));
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(62));
        BOOST_TEST(eventReport.waitFor(22));
    }
    {
        // 1. Press "Acknowledge" on errorTool.
        // 2. After verifying results, from fademo press STOP.
        GetError()->waitMessage(20);
        GetError()->respond();
        GetError()->waitForPublisherResponse();
        {
            std::vector<std::string> values = { "S5F1 W", "<L 3", "<B [1] 0x05>", "<U4 [1] 2>", "<A [13] \"RUNTIME_ERROR\">", ">" };
            BOOST_TEST(fademoSendRecv.waitFor(values, 10));
        }
        GetError()->readyForNextMessage();
        // wait for load program complete
        waitForTesterSessionLoaded();
        BOOST_REQUIRE(GetUxiManager()->testerSession().IsLoaded());
    }
    {
        unloadProgram();
        // Test the following:
        //     PPSelect-Begin CE 103
        //     AbortLoadBegin CE 118
        //     AbortLoad-Complete CE 119
        //     PPSelect-Failed CE 105
        //     ProcessStateChange CE 22
        // 1. From fademo select "BinChecker.una", then press PP_SELECT.
        // 2. During program load Send SML "S2,F41: Commands - ABORT_LOAD".
        {
            const std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
            const std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values );
        }
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(103));
        BOOST_TEST(eventReport.waitFor(22));
        BOOST_TEST(!GetUxiManager()->testerSession().IsLoaded());
        {
            const std::vector<std::string> values = { "S6F11 W", "<L 3", "<U4", ">", "<U4 [1] 22>", "L 0", ">", ">." };
            waitForSendRecv(values, 5);
        }
        {
            const std::string command = "S2,F41: Commands - ABORT_LOAD";
            std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values );
        }
        BOOST_TEST(eventReport.waitFor(118));
        BOOST_TEST(eventReport.waitFor(22));
        BOOST_TEST(eventReport.waitFor(119));
        BOOST_TEST(eventReport.waitFor(105));
        BOOST_TEST(eventReport.waitFor(22));
        waitUntil(checkTesterSessionUnloaded, 20);
        waitUntil(checkTesterReady, 10);
    }
    {
        // Test the following with no program loaded:
        //     RestartTester-Begin CE 133
        //     RestartTester-Complete CE 134
        //     ProcessStateChange CE 22
        const std::string command = "S2,F41: Commands - RESTART_TESTER";
        TestSMLCommand(hostControls, command, commandMap[command], {});
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(133));
        BOOST_TEST(eventReport.waitFor(134));
        BOOST_TEST(eventReport.waitFor(22));
        waitUntil(checkTesterServerUp, 20);
        waitUntil(checkGemConnectionEstablished, 20);
        waitUntil(checkTesterReady, 10);
    }
    {
        // Test the following with "BinChecker.una" loaded:
        //     Shutdown-Begin CE 136
        //     Shutdown-Complete CE 137
        // 1. From fademo select BinChecker.una, then press PP_SELECT.
        // 2. After the program is loaded. Send SML "S2,F41: Commands - SHUT-DOWN"
        {
            const std::string command = "S2,F41: Commands - PP_SELECT BinChecker.una";
            std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values );
        }
        waitForTesterSessionLoaded();
        {
            const std::string command = "S2,F41: Commands - SHUT-DOWN";
            TestSMLCommand(hostControls, command, commandMap[command], {});
        }
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(136));
        BOOST_TEST(eventReport.waitFor(137));
        waitUntil(checkTesterServerDown, 10);
    }
    {
        // 1. on optool select Tester->Control->Restart to restart the tester.
        // 2. fademo may reconnect after a short while. If it doesn't kill fademo and restart it.
        int32_t pid = GetUxiManager()->testerHost().Restart(tpraFile, "", "", true, "", "");
        BOOST_TEST(pid > 0);
        waitUntil(checkTesterServerUp, 20);
        waitUntil(checkGemConnectionEstablished, 20);
        waitUntil(checkTesterReady, 10);
    }
    {
        // Test the following with no program loaded:
        //     Shutdown-Begin CE 136
        //     Shutdown-Complete CE 137
        // 1. on optool select Tester->Control->Restart to restart the tester.
        // 2. fademo may reconnect after a short while. If it doesn't kill fademo and restart it.
        // 3. From fademo Send SML "S2,F41: Commands - SHUT-DOWN"
        {
            const std::string command = "S2,F41: Commands - SHUT-DOWN";
            TestSMLCommand(hostControls, command, commandMap[command], {});
        }
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(136));
        BOOST_TEST(eventReport.waitFor(137));
        waitUntil(checkTesterServerDown, 10);
    }
    {
        // 1. on optool select Tester->Control->Restart to restart the tester.
        // 2. fademo may reconnect after a short while. If it doesn't kill fademo and restart it.
        int32_t pid = GetUxiManager()->testerHost().Restart(tpraFile, "", "", true, "", "");
        BOOST_TEST(pid > 0);
        waitUntil(checkTesterServerUp, 20);
        waitUntil(checkGemConnectionEstablished, 20);
        waitUntil(checkTesterReady, 10);
    }
    {
        // Test the following with no program loaded:
        //     Local-Begin CE 139
        //     GemControlStateLOCAL CE 9
        //     Local-Complete CE 140
        const std::string command = "S2,F41: Commands - LOCAL";
        std::vector<std::string> values = { "S2F42", "<L 2", "<B [1] 0x00>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        auto& eventReport = *eventReports[0];
        BOOST_TEST(eventReport.waitFor(139));
        BOOST_TEST(eventReport.waitFor(9));
        BOOST_TEST(eventReport.waitFor(140));
    }
    {
        // Test OnlineRemote CE 10
        // 1. From optool press Control State and select "Online: Remote"
        auto& eventReport = *eventReports[0];
        GetUxiManager()->gem().SetControlState(LTXC::Uxi::GemControlState::OnlineRemote);
        BOOST_TEST(eventReport.waitFor(10));
    }
}

BOOST_AUTO_TEST_CASE(NegativeTest)
{
    std::cout << "Negative Test" << std::endl;
    LTXC::Uxi::TesterSession testerSession = GetUxiManager()->testerSession();
    auto unloadProgram = [&]() {
        if (testerSession.IsLoaded()) {
            // unload program
            std::string command = "S2,F41: Commands - UNLOAD";
            std::vector<std::string> values = {"<L 2", "<B [1] 0x04>", "<L 0", ">", ">"};
            int timeout = 10;

            TestSMLCommand(hostControls, command, commandMap[command], values );
            while (timeout > 0) {
                --timeout;
                if (!testerSession.IsLoaded()) {
                    break;
                }
                sleep(1);
            }
            BOOST_TEST(timeout >= 0);

            // TODO: how to confirm the tester is ready for loading program?
            timeout = 10;
            while (timeout > 0) {
                --timeout;
                if (!testerSession.IsReady()) {
                    break;
                }
                sleep(1);
            }
            BOOST_TEST(timeout >= 0);
            command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
            values = { "S1F4", "<L 4", "<A [6] \"UNLOAD\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 3>", ">" };
            TestSMLCommand(hostControls, command, commandMap[command], values );
        }
    };
    auto waitForProcessStateChanged = [&](int timeout = 3) {
        std::vector<std::string> expectedValues = { "S6F11 W", "<L 3", "<U4", ">", "<U4 [1] 22>", "L 0", ">", ">." };
        waitForSendRecv(expectedValues, timeout);
    };
    auto waitForTesterSessionLoaded = [&](int timeout = 30) {
        waitForProcessStateChanged();
        std::string command = "S1,F3: Selected Status Request - PREVIOUSCOMMAND, PREVIOUSCONTROLSTATE, PREVIOUSPROCESSSTATE, PROCESSSTATE";
        std::vector<std::string> values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 5>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        waitForProcessStateChanged(timeout);
        values = { "S1F4", "<L 4", "<A [9] \"PP_SELECT\">", "<U1 [1] ", ">", "<U1 [1] ", ">", "<U1 [1] 6>", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
    };
    /* Data variables TEST */
    std::cout << "Data Variables TEST" << std::endl;
    {
        std::string command = "S2,F13: Data Variable Request - ALARMID DVID=22";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U4 [1] 0>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    {
        std::string command = "S7,F19: Process Program Directory Request";
        std::vector<std::string> values = { "S7F20", "<A [21] \"BinCheckerBadLoad.una\">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        
        command = "S2,F41: Commands - PP_SELECT BinCheckerBadLoad.una";
        values = { "S2F42", "<L 2", "<B [1] 0x04>", "<L 0", ">", ">" };
        TestSMLCommand(hostControls, command, commandMap[command], values );
        GetError()->waitMessage(20);
        GetError()->respond();
        GetError()->waitForPublisherResponse();
        GetError()->readyForNextMessage();
        // wait for load program complete
        LTXC::Uxi::TesterSession testerSession = GetUxiManager()->testerSession();
        waitForTesterSessionLoaded();
    }
    {
        std::string command = "S2,F13: Data Variable Request - ALARMID DVID=22";
        std::vector<std::string> values = {"S2F14", "<L 1", "<U4 [1] 2>", ">"};
        TestSMLCommand(hostControls, command, commandMap[command], values );
    }
    unloadProgram();
}

BOOST_AUTO_TEST_SUITE_END()

