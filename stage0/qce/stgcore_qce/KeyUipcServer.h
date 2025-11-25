#pragma once
#include "encrypt/EncryptionKeyContext.h"
#include <string>
#include <vector>
#include <functional>
#include <boost/utility/string_view.hpp>


namespace stgcore { namespace Encryption {
    // Starts the UIPC server for key notifications
    // Sends any currently initialized keys to new subscribers and publishes any changes from NotifyKeyChange below
    void StartKeyNotifyServer();
    // Starts the UIPC client for key notifications
    // Calls Import for any changes from the server
    void ListenForKeyChange();

    // Notify of any key changes
    void NotifyKeyChange(const std::string& programKey);

    void        AllowPid(int32_t pid);
    void        DisallowPid(int32_t pid);
    void        AllowPgid(int32_t pgid);
    void        DisallowPgid(int32_t pgid);
    void        SetMountPoint(std::string&& mountPoint);
    void        SetProtectedProgram(bool protectedProgram);
    void        SetRemoteDebug(bool remoteDebug);
    bool        IsAllowedPid(int pid);
    bool        IsAllowedPgid(int pgid);
    std::string GetMountPoint();
    bool        IsProtectedProgram();
    // void LoginRemoteDebugSession(const std::string &username, const std::string &password, const std::function<std::string(const std::string&)> &mfaCallback);
    // void Logout();
    bool IsRemoteDebug();
}}
