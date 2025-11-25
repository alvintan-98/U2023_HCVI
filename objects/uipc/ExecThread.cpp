#include <mutex>
#include "include/ipc_msg.hxx"
#include "ExecThread.h"

extern bool SendMsgToGhostForUipc();

namespace
{
    std::function<void()> &function_ptr()
    {
        static std::function<void()> *instance = new std::function<void()>;
        return *instance;
    }

    std::mutex function_mutex;
}

namespace LTXC
{
    namespace ObjectAccess
    {
        std::function<void()> GetFunction()
        {
            std::unique_lock<std::mutex> lock(function_mutex);
            return function_ptr();
        }

        void SetFunction(std::function<void()> const &func)
        {
            std::unique_lock<std::mutex> lock(function_mutex);
            function_ptr() = func;
        }

        void ExecuteFunction()
        {
            // send message to be handled by UipcExecDispatch
            if (!SendMsgToGhostForUipc()) {
               SetFunction(0);
               throw std::runtime_error("Failed to execute: internal error");
            }
        }
    }
}

// message handler used in ghost server for uipc
int UipcExecDispatch(IPC_MSG&)
{
    LTXC::ObjectAccess::GetFunction()(); // execute function
    LTXC::ObjectAccess::SetFunction(0);  // clear function

    return 0;
}
