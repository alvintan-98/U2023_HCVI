#define BOOST_TEST_DYN_LINK
#include <boost/test/unit_test.hpp>
namespace utf = boost::unit_test;


#include "KeyUipcServer.h"
#include "RemoteDebugTimeout.h"

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>

using namespace stgcore;
using namespace stgcore::Encryption;

BOOST_AUTO_TEST_SUITE(RemoteDebugTest)

BOOST_AUTO_TEST_CASE(DebugModeTest)
{
    // We are keeping this environment variable since we are not going to support
    // having the timing out of remote debug configurable   
    setenv("REMOTE_DEBUG_UNIT_TEST", "true", true);
    try
    {
        stgcore::Encryption::StartKeyNotifyServer();

        std::mutex mtx;
        std::condition_variable cv;
        std::mutex timeMtx;
        std::condition_variable timecv;
        std::mutex closeMtx;
        std::condition_variable closecv;
        int valueChanged = 0;
        int closedError = 0;
        std::string firstSavedTime = "";
        std::string secondSavedTime = "";

        // Set the two call back function
        stgcore::Encryption::SetRemoteDebugNotificationCallback(
            std::function<void(bool)>([&](bool /*remoteDebug*/)
            {
                std::lock_guard<std::mutex> L{mtx};
                ++valueChanged;
                // std::cout << remoteDebug << std::endl;
                cv.notify_all();
            })
        );

        stgcore::Encryption::SetRemoteDebugTimingOutCallback(
            std::function<bool(std::string)>([&](std::string time) -> bool {
                std::lock_guard<std::mutex> L{timeMtx};
                firstSavedTime = time;
                timecv.notify_all();
                return false;
            }),
            std::function<void()>([&]()
            {
                std::lock_guard<std::mutex> L{closeMtx};
                ++closedError;
                closecv.notify_all();
            })
        );

        stgcore::Encryption::EnableRemoteDebug();
        {
            std::unique_lock<std::mutex> L{mtx};
            cv.wait(L, [&]()
            {
                return valueChanged != 0;
            });
            BOOST_TEST(valueChanged == 1);
        }

        {
            std::unique_lock<std::mutex> L{timeMtx};
            timecv.wait(L, [&]()
            {
                return !firstSavedTime.empty();
            });
            BOOST_TEST(!firstSavedTime.empty());
            secondSavedTime = firstSavedTime;
        }

        stgcore::Encryption::SetRemoteDebugTimingOutCallback(
            std::function<bool(std::string)>([&](std::string time) -> bool {
                std::lock_guard<std::mutex> L{timeMtx};
                firstSavedTime = time;
                timecv.notify_all();
                return true;
            }),
            std::function<void()>([&]()
            {
                std::lock_guard<std::mutex> L{closeMtx};
                ++closedError;
                closecv.notify_all();
            })
        );

        // This should not have changed due to the fact that we already responed to the request with a false
        BOOST_TEST(firstSavedTime == secondSavedTime);
        stgcore::Encryption::DisableRemoteDebug();
        {
            std::unique_lock<std::mutex> L{mtx};
            cv.wait_for(L, std::chrono::seconds(2), [&]()
            {
                return valueChanged > 1;
            });
            BOOST_TEST(valueChanged = 2);
        }
        {
            std::unique_lock<std::mutex> L{closeMtx};
            closecv.wait_for(L, std::chrono::seconds(2), [&]()
            {
                return closedError != 1;
            });
            BOOST_TEST(closedError = 1);
        }

        valueChanged = 0;
        BOOST_TEST(valueChanged == 0);
        stgcore::Encryption::EnableRemoteDebug();
        {
            std::unique_lock<std::mutex> L{mtx};
            cv.wait_for(L, std::chrono::seconds(2), [&]()
            {
                return valueChanged >= 1;
            });
            BOOST_TEST(valueChanged >= 1);
        }
        firstSavedTime = secondSavedTime;

        {
            std::unique_lock<std::mutex> L{timeMtx};
            timecv.wait_for(L, std::chrono::seconds(2), [&]()
            {
                return firstSavedTime != secondSavedTime;
            });
            BOOST_TEST(firstSavedTime != secondSavedTime);
        }
        firstSavedTime == secondSavedTime;
        
        // Check that a new refresh callback happens after one has already been called
        {
            std::unique_lock<std::mutex> L{timeMtx};
            timecv.wait_for(L, std::chrono::seconds(2), [&]()
            {
                return firstSavedTime != secondSavedTime;
            });
            BOOST_TEST(firstSavedTime != secondSavedTime);
        }

        stgcore::Encryption::DisableRemoteDebug();

    }
    catch (std::exception& e)
    {
        std::cerr << "Error in unit test: " << e.what() << std::endl;
    }
}

BOOST_AUTO_TEST_SUITE_END()
