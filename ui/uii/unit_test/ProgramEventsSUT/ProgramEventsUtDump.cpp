#include <iostream>
#include "ProgramEventsUtDump.h"
#include <condition_variable>
#include <mutex>
#include <boost/filesystem.hpp>
#include <iomanip>
using namespace std;
using namespace LTXC;
extern std::mutex mtx;
extern std::condition_variable messageReceived;
extern bool go;

/**
 * Sync function to notify other threads that event was received.
 */
void setGoAndNotify() {
    std::unique_lock<std::mutex> lock(mtx);
    go = true;
    lock.unlock();
    messageReceived.notify_all();
}

/**
 * Using a singleton pattern. Get the instance of the singleton.
 */
ProgramEventsUtDump *ProgramEventsUtDump::instance()
{
    static ProgramEventsUtDump *ptr = new ProgramEventsUtDump;
    return ptr;
}

ProgramEventsUtDump::ProgramEventsUtDump()
{
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::startOfTest(LTXC::Uxi::StartOfTestData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::endOfTest(LTXC::Uxi::EndOfTestData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::runStart(LTXC::Uxi::RunStartData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::lotStart(LTXC::Uxi::LotStartData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::runSummary(LTXC::Uxi::RunSummaryData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::testerOs(LTXC::Uxi::TesterOsData &&data)
{
    push(std::move(data));
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::testProgramLoad(LTXC::Uxi::TestProgramLoadData &&data)
{
    setGoAndNotify();
    push(std::move(data));
}

void ProgramEventsUtDump::testData(LTXC::Uxi::TestDataData &&data)
{
    // Note that TestData events are not tested in this SUT. They are already covered in /vobs/objects/datalog/unit_test/emulate
    // Duplicating the code here would be wasteful as it's already covered there.
    // Just commenting this out so that we don't junk up the queue and eat up more memory than needed.
    //

    //events.push_back(data);
}

namespace
{
    /**
     * $ARCH strings inside file paths can be problematic in the future (3.10.0 vs 3.10.0_64, etc)
     * So, to avoid that when comparing against gold strings, we replace the /x86.../ with /ARCH/
     *
     * @param path The path where we want to replace the architecture subdir with 'ARCH'.
     */
    void replaceArch(string & path)
    {
        size_t pos;
        while ((pos = path.find("x86")) != std::string::npos)
        {
            size_t end = path.find("/", pos);
            if (end == std::string::npos)
                end = path.length() - 1;
            path.replace(pos, end-pos, "ARCH");
        }
    }
}

/**
 * Move event data to the queue for processing later, but take care to replace $ARCH to avoid possible issues.
 */
void ProgramEventsUtDump::fileChange(LTXC::Uxi::FileChangeData &&data)
{
    replaceArch(data.filepath);
    replaceArch(data.newFilepath);
    push(std::move(data));
}

/**
 * Pop some event data from the queue, but make sure there is data there first. If no data, wait for it.
 */
ProgramEventsUtDump::variant_type ProgramEventsUtDump::waitAndPop()
{
    std::unique_lock<std::mutex> lock { mtx };
    cv.wait(lock, [&]{return !events.empty();});
    variant_type ret = std::move(events.front());
    events.pop_front();
    return ret;
}

/**
 * Get size of the event data queue.
 */
size_t ProgramEventsUtDump::size()
{
    std::lock_guard<std::mutex> lock { mtx };
    return events.size();
}

/**
 * Push event data onto the queue.
 */
template<class T>
void ProgramEventsUtDump::push(T&& data)
{
    std::unique_lock<std::mutex> lock { mtx };
    events.push_back(std::move(data));
    lock.unlock();
    cv.notify_one();
}

/**
 * Function to move the event data onto the queue for processing later.
 */
void ProgramEventsUtDump::configuration(LTXC::Uxi::ConfigurationData &&data)
{
    push(std::move(data));
}
