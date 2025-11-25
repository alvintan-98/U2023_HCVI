#include "encrypt/ImportCallback.h"
#include "KeyUipcServer.h"

namespace stgcore { namespace Encryption {
    ImportCallbacks::ImportCallbacks() { }

    ImportCallbacks& ImportCallbacks::getInstance()
    {
        static ImportCallbacks* instance = new ImportCallbacks();
        return *instance;
    }

    void SetImportKeyNotificationCallback(std::function<void()> const& callback)
    {
        ImportCallbacks::getInstance().ImportCalledCallback = callback;
    }
}}