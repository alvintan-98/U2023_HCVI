#pragma once

#include <stdexcept>
#include <string>
#include "evxa/ProgramControl.hxx"
#include "StateNotification.h"
#include "StreamsClient.h"
#include "CommandNotification.h"
#include <memory>

class CreateSimulator
{
public:
    CreateSimulator(std::string testerName);
    ~CreateSimulator();
    bool        createdSim;
    std::string testerPath;
};

class StartUnisonFixture
{
public:
    StartUnisonFixture();
    ~StartUnisonFixture();

    void loadProgram(const std::string& program);
    void unloadProgram();
    void setUtlrtPid();

    static bool checkStatus(EVXAStatus status = Program->getStatus());
    static bool getVersionString();
    static bool isCurrentRelease(); // the unit test is being run against the build
    static bool isU2023Release();
    static bool isU1909Release();
    static bool isU1709Release();
    static bool isU5Release();
    static bool isU4Release();
    static void setUnitTestReleaseName(const std::string& newReleaseName);
    static void setUnitTestBuildNumber(const std::string& newBuildNumber);

    static bool isU1909ContainerRelease();

    static std::string unitTestTesterName;
    static std::string unitTestBuildNumber;
    static std::string unitTestReleaseName;
    static std::string unitTestVersionString;
    static std::string unitTestReleaseList;
    static std::string unitTestProgramPath;
    static std::string currentReleaseName;
    static std::string currentBuildNumber;

    pid_t      utlrtPid = 0;
    static int counter;
    bool       tryUnload = true;

    static std::shared_ptr<TesterConnection>         Tester;
    static std::shared_ptr<TestheadConnection>       cxnPtr;
    static std::shared_ptr<ProgramControl>           Program;
    static std::shared_ptr<BasicStateNotification>   stateNotification;
    static std::shared_ptr<BasicEvxioStreamClient>   streamsClient;
    static std::shared_ptr<BasicCommandNotification> commandNotification;
private:
    static std::mutex dataMutex;
};

class LoadProgramFixture : public StartUnisonFixture
{
public:
    LoadProgramFixture(const std::string& programPathArg);
    ~LoadProgramFixture();

private:
    std::string programPath;
};
