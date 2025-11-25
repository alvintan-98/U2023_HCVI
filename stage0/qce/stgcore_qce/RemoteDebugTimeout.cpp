#include "RemoteDebugCallbacks.h"
#include "RemoteDebugTimeout.h"
#include "KeyUipcServer.h"

#include <thread>
#include <future>
#include <chrono>

namespace stgcore { namespace Encryption {

    void DisableRemoteDebug()
    {
        stgcore::Encryption::SetRemoteDebug(false);
    }

    void SetRemoteDebugNotificationCallback(std::function<void(bool)> const& callback)
    {
        RemoteDebugCallbacks::getInstance().remoteDebugChangedCallback = callback;
    }

    void SetRemoteDebugTimingOutCallback(std::function<bool(std::string)> const& openTimingOut, std::function<void()> const& closeTimingOut)
    {
        RemoteDebugCallbacks::getInstance().remoteDebugRefreshCallback      = openTimingOut;
        RemoteDebugCallbacks::getInstance().closeRemoteDebugRefreshCallback = closeTimingOut;
    }

    void RemoteDebugTimer()
    {
        auto&                        remoteDebugCallbacks = RemoteDebugCallbacks::getInstance();
        std::unique_lock<std::mutex> cvlock(remoteDebugCallbacks.conditionVariableMutex);


        std::string unitTest = getenv("REMOTE_DEBUG_UNIT_TEST") ?: "";

        int secondsLeftAfterRefreshCallback = 0;

        // start loop that will ask user to refresh every 50 minutes
        // will exit if we disable earlier
        while (stgcore::Encryption::IsRemoteDebug())
        {
            remoteDebugCallbacks
                .conditionVariable
                .wait_for(cvlock, unitTest.empty() ? std::chrono::minutes(50) : std::chrono::seconds(1));

            if (stgcore::Encryption::IsRemoteDebug() && remoteDebugCallbacks.remoteDebugRefreshCallback)
            {
                // only want to call closeRemoteDebugRefreshCallback if remoteDebugRefreshCallback has been called
                remoteDebugCallbacks.refreshCallbackCalled = true;

                time_t now         = time(NULL);
                size_t Minutes     = 10;
                time_t timeExpired = now + (60 * Minutes);
                char   buffer[256];
                strftime(buffer, 100, "%a %b %d %H:%M:%S %Y", localtime(&timeExpired));

                time_t      afterCallbackTime;
                std::string clientsTime(buffer);

                auto popUpResponse = std::async(std::launch::async,
                                                [clientsTime, &afterCallbackTime]() -> bool {
                                                    bool callbackResponse = RemoteDebugCallbacks::getInstance().remoteDebugRefreshCallback(clientsTime);
                                                    afterCallbackTime     = time(NULL);
                                                    return callbackResponse;
                                                });

                auto status = popUpResponse.wait_for(std::chrono::minutes(10));

                // check if a response has been made due
                // else, we have timed out and want to exit remote debug
                if (status == std::future_status::ready)
                {
                    // if response is true(Yes), refresh remote debug session
                    // else response is false(No), calculate remainder amount of time and disable remote debug
                    if (popUpResponse.get())
                        continue;
                    else
                    {
                        // we want to wait the number of seconds left for remote debug
                        secondsLeftAfterRefreshCallback = difftime(timeExpired, afterCallbackTime);
                        if (stgcore::Encryption::IsRemoteDebug())
                        {
                            if (secondsLeftAfterRefreshCallback > 0)
                                remoteDebugCallbacks.conditionVariable.wait_for(cvlock, std::chrono::seconds(secondsLeftAfterRefreshCallback));

                            stgcore::Encryption::DisableRemoteDebug();
                        }
                    }
                }
                else
                {
                    if (stgcore::Encryption::IsRemoteDebug())
                        stgcore::Encryption::DisableRemoteDebug();

                    // call std::future::get so we can finish thread.
                    // At this point, we don't care what the response is
                    popUpResponse.get();
                }
            }
        }
    }

    void EnableRemoteDebug()
    {
        stgcore::Encryption::SetRemoteDebug(true);
    }
}}