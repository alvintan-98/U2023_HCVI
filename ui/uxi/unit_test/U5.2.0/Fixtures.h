#pragma once

#include "uxi/UxiManager.h"
#include <stdexcept>
#include "ErrorCallback.h"
#include "StateCallback.h"
#include <memory>

class StartUnisonFixture
{
public:
    StartUnisonFixture(const std::string& program = std::string(), const std::string& adapterBoard = std::string());

    ~StartUnisonFixture();
    LTXC::Uxi::UxiManager& manager();

    void loadProgram(const std::string& program);
    void unloadProgram();
    bool isU2023Release() const;
    bool isU1909Release() const;
    bool isU1709Release() const;
    bool isU5Release() const;
    bool isU4Release() const;
    bool isUxiNative() const;
    bool isValgrind() const;
    std::shared_ptr<StateCallback> stateCallback;

    static void StartBridge();
    static std::string unitTestTesterName;
    static std::string unitTestSimdirPath;
    static std::string unitTestReleaseName;

    LTXC::Uipc::LocalServer     callbackServer;
    std::unique_ptr<LTXC::Uxi::UxiManager> uxiManager;
    static int counter;
    bool       tryUnload = true;

    std::shared_ptr<ErrorCallback> errorCallback;
};

class LoadProgramFixture : public StartUnisonFixture
{
public:
    LoadProgramFixture(const std::string& programPathArg);
    ~LoadProgramFixture();

private:
    std::string programPath;
};

    