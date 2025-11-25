#pragma once
#include <fstream>
#include <deque>
#include <mutex>
#include <condition_variable>

#include <boost/variant.hpp>

#include "uxi/ProgramEvents.h"

/**
 * Concrete implementation of a ProgramEventsCallbackServant so that we 
 * can catch the events being generated in the run time code and check the
 * contents in the unit_test.
 */
class ProgramEventsUtDump : public LTXC::Uxi::ProgramEventsCallbackServant
{
public:
    typedef boost::variant<
        LTXC::Uxi::StartOfTestData,
        LTXC::Uxi::EndOfTestData,
        LTXC::Uxi::RunStartData,
        LTXC::Uxi::RunSummaryData,
        LTXC::Uxi::LotStartData,
        LTXC::Uxi::TesterOsData,
        LTXC::Uxi::TestDataData,
        LTXC::Uxi::TestProgramLoadData,
        LTXC::Uxi::FileChangeData,
        LTXC::Uxi::ConfigurationData> variant_type;

    static ProgramEventsUtDump *instance();
    // Uipc methods
    
    virtual void startOfTest(LTXC::Uxi::StartOfTestData &&data) override;
    virtual void endOfTest(LTXC::Uxi::EndOfTestData &&data) override;
    virtual void runStart(LTXC::Uxi::RunStartData &&data) override;
    virtual void runSummary(LTXC::Uxi::RunSummaryData &&data) override;
    virtual void lotStart(LTXC::Uxi::LotStartData &&data) override;
    virtual void testerOs(LTXC::Uxi::TesterOsData &&data) override;
    virtual void testData(LTXC::Uxi::TestDataData &&data) override;
    virtual void testProgramLoad(LTXC::Uxi::TestProgramLoadData &&data) override;
    virtual void fileChange(LTXC::Uxi::FileChangeData &&data) override;
    virtual void configuration(LTXC::Uxi::ConfigurationData &&data) override;

    variant_type waitAndPop();

    size_t size();
    
private:
    ProgramEventsUtDump();

    std::mutex mtx;
    std::condition_variable cv;
    std::deque<variant_type> events;

    template<class T>
    void push(T&& data);
};
