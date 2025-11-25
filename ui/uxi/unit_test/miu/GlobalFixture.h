#pragma once
#include <string>
#include "StateCallback.h"
#include "StreamCallback.h"
#include "ProgramEventsCallback.h"
#include <boost/process.hpp>

class GlobalFixture
{
public:
    GlobalFixture();
    ~GlobalFixture();

    static const std::string&       getUnisonRelease();
    static const std::string&       getSimulatorName();
    static const std::string&       getSimulatorPath();
    static const std::string&       getTpraFile();
    static const std::string&       getBuildNumber();
    static unsigned                 getNumModules();
    static void                     setNumModules(unsigned numModules);
    static std::vector<std::string> getInstanceNames();

private:
    void            scanArgs();
    void            createIMASimulator();
    static unsigned numModules;
};

class MiuUTSession
{
public:
    MiuUTSession();
    MiuUTSession(const std::string& program, const std::string& adapterBoard, bool doLoad);
    ~MiuUTSession();

    static LTXC::Uxi::UxiManager*                 manager;
    static std::shared_ptr<StateCallbackImpl>     stateCallback;
    static std::shared_ptr<StreamCallback>        streamCallback;
    static std::shared_ptr<ProgramEventsCallback> peCallback;
    GlobalFixture                                 globalFixture; // needed to create IMA sims

private:
    void                  initialize();
    boost::process::child cmiServ;
    std::string           programName;
    std::string           adapterBoardName;
    bool                  doLoad;
};

class ErrorCallbackSkipAdv : public LTXC::Uxi::ErrorCallbackServant
{
public:
    ErrorCallbackSkipAdv(LTXC::Uxi::UxiManager& manager);

    void Message(LTXC::Uxi::TimestampData&&,
                 LTXC::Uxi::ErrorSeverity /*Severity*/,
                 std::string&& /*Text*/,
                 std::vector<LTXC::Uxi::ErrorButton>&& /*Buttons*/,
                 int32_t /*SequenceNumber*/,
                 int32_t /*Module*/);

    void waitMessage();
    void respond();

    void Response(LTXC::Uxi::TimestampData&&,
                  LTXC::Uxi::ErrorButton /*Button*/,
                  int32_t /*SequenceNumber*/,
                  int32_t /*Module*/);

    void waitForPublisherResponse();
    void readyForNextMessage();

    std::vector<std::string> getLog();
    void                     clearLog();

    int32_t getSequenceNumber() const
    {
        return sequenceNumber;
    }
    int32_t getModule() const
    {
        return module;
    }
    int32_t getCompSequenceNumber() const
    {
        return compSequenceNumber;
    }
    int32_t getCompModule() const
    {
        return compModule;
    }

protected:
    LTXC::Uxi::UxiManager& manager;

    std::atomic<bool>       ready;
    std::mutex              readyMtx;
    std::condition_variable readyCondVar;

    std::atomic<bool>       messageReceived;
    std::mutex              messageReceivedMtx;
    std::condition_variable messageReceivedCondVar;

    std::atomic<bool>       responseReceived;
    std::mutex              responseReceivedMtx;
    std::condition_variable responseReceivedCondVar;

    //compare variables
    LTXC::Uxi::ErrorButton compButton;
    int32_t                compSequenceNumber;
    int32_t                compModule;

    std::mutex               logMtx;
    std::vector<std::string> log;

    LTXC::Uxi::ErrorSeverity            severity;
    std::vector<LTXC::Uxi::ErrorButton> buttons;
    int32_t                             sequenceNumber;
    int32_t                             module;
};
