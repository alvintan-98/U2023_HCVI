#pragma once
#include "idl/ProgramEvents.h"
#include <condition_variable>
#include <set>
#include <map>
#include <mutex>
#include <iostream>

enum class ProgramEventsCallbackFlag
{
    NoFlag = -1,
    TesterOs,
    LotStart,
    RunStart,
    RunSummary,
    StartOfTest,
    EndOfTest,
    TestData,
    TestProgramLoad,
    FileChange,
    Configuration
};

class ProgramEventsCallback : public LTXC::Uxi::ProgramEventsCallbackServant
{
public:
    void clear()
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.clear();
        messages.clear();
    }
    void clear(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        flagsReceived.erase(flag);
        messages.erase(flag);
    }
    bool haveFlag(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return (flagsReceived.count(flag) != 0);
    }
    void waitFor(ProgramEventsCallbackFlag flag)
    {
        std::unique_lock<std::mutex> lock(mtx);

        while ((flagsReceived.count(flag) == 0)) {
            condVar.wait(lock);
        }
    }
    std::string getLastMessage(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].back();
    }
    std::string getFirstMessage(ProgramEventsCallbackFlag flag)
    {
        std::lock_guard<std::mutex> lock(mtx);
        return messages[flag].front();
    }

    ProgramEventsCallback() {}
    virtual ~ProgramEventsCallback() {}

    void testerOs(LTXC::Uxi::TesterOsData &&/* data*/ ) override;
    void lotStart(LTXC::Uxi::LotStartData &&/* data*/ ) override;
    void runStart(LTXC::Uxi::RunStartData &&/* data*/ ) override;
    void runSummary(LTXC::Uxi::RunSummaryData &&/* data*/ ) override;
    void startOfTest(LTXC::Uxi::StartOfTestData &&/* data*/ ) override;
    void endOfTest(LTXC::Uxi::EndOfTestData &&/* data*/ ) override;
    void testData(LTXC::Uxi::TestDataData &&/* data*/ ) override;
    void testProgramLoad(LTXC::Uxi::TestProgramLoadData &&/* data*/ ) override;
    void fileChange(LTXC::Uxi::FileChangeData &&/* data*/ ) override;
    void configuration(LTXC::Uxi::ConfigurationData &&/* data*/ ) override;

private:
    std::mutex                                           mtx;
    std::condition_variable                              condVar;
    std::set<ProgramEventsCallbackFlag>                          flagsReceived;
    std::map<ProgramEventsCallbackFlag, std::queue<std::string>> messages;

    void messageReceived(ProgramEventsCallbackFlag flag, std::string&& Message = "")
    {
        // std::cout << __FUNCTION__ << " " << int(flag) << std::endl;
        std::lock_guard<std::mutex> lck(mtx);
        flagsReceived.insert(flag);
        messages[flag].push(Message);
        condVar.notify_one();
    }
};