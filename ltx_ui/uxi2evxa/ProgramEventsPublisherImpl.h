#include "uxi/idl/ProgramEvents.h"
#include "ProgramEvents.h"
#include "uipc/UipcAutoRemoteServer.h"
#include "uipc/UipcAutoObject.h"
#include <mutex>
#include <vector>
#include <array>
#include <boost/container/flat_set.hpp>

class BridgeProgramEventsCallback;

class ProgramEventsRemoteServerConnection
{
public:
    static ProgramEventsRemoteServerConnection *instance();
    void connectToRemote(std::string const& testerName);
    BridgeProgramEventsCallback& getCallback();
    void subscribeToType(LTXC::Uxi::ProgramEventType type);
    void unsubscribeFromType(LTXC::Uxi::ProgramEventType type);
    bool haveConnection();

private:
    ProgramEventsRemoteServerConnection();
    virtual ~ProgramEventsRemoteServerConnection() {}
    std::shared_ptr<LTXC::Uipc::AutoRemoteServer> remoteServer;
    std::shared_ptr<LTXC::Uipc::AutoObject<LTXC::Uii::ProgramEventsPublisher>> remotePublisher;
    std::shared_ptr<BridgeProgramEventsCallback> bridgeProgramEventsCallback;
    std::shared_ptr<LTXC::Uipc::LocalServer> localServer;
};

class ProgramEventsPublisherImpl : public LTXC::Uxi::ProgramEventsPublisherServant
{
public:
    ProgramEventsPublisherImpl();
    virtual ~ProgramEventsPublisherImpl() {}

    virtual void subscribe(LTXC::Uxi::ProgramEventType type,
                    const LTXC::Uxi::ProgramEventsCallback &subscriber) override;
    virtual void unsubscribe(LTXC::Uxi::ProgramEventType type,
                        const LTXC::Uxi::ProgramEventsCallback &subscriber) override;

    bool isSubscribed(LTXC::Uxi::ProgramEventType type);

    template<typename Func, typename Data>
        void publishEvent(Func func, LTXC::Uxi::ProgramEventType type, const Data & data);

private:
    std::mutex mtx;
    typedef boost::container::flat_set<LTXC::Uxi::ProgramEventsCallback> callbacks_list_type;
    std::array<callbacks_list_type,LTXC::Uipc::traits<LTXC::Uxi::ProgramEventType>::numElements> subscribers;
};

//-----------------------------------------------------------------------------
//
// Implements a generic 'publish event' function
//
// Pass in a pointer to the member function to call, the event type, and the
// data object
//
//-----------------------------------------------------------------------------

template<typename Func, typename Data>
inline void ProgramEventsPublisherImpl::publishEvent(Func func, LTXC::Uxi::ProgramEventType type, const Data & data)
{
    // Make a copy of the current callbacks to prevent locking for too long
    callbacks_list_type callbacksCopy;
    {
        std::lock_guard<std::mutex> lock(mtx);
        callbacksCopy = subscribers[static_cast<int>(type)];
    }

    // Used to track any callbacks that disconnected or had other errors
    callbacks_list_type invalidCallbacks;

    // Send the data to every callback subscriber
    for(LTXC::Uxi::ProgramEventsCallback & callback : callbacksCopy)
    {
        try
        {
            (callback.*func)(data);
        }
        catch(LTXC::Uipc::NotImplementedException &)
        {
            // Ignore not implemented errors
        }
        catch (std::exception &exp)
        {
            // If we go an exception, then track the subscriber for removal
            invalidCallbacks.insert(callback);
        }
    }

    // If we didn't have any subscribers to remove, return
    if (invalidCallbacks.empty())
        return;

    // Otherwise, lock and remove the subscribers from the list
    try
    {
        std::lock_guard<std::mutex> lock(mtx);
        callbacks_list_type & callbacks = subscribers[static_cast<int>(type)];
        for (auto invalidCallback : invalidCallbacks)
        {
            auto invalidCallbackIter = callbacks.find(invalidCallback);
            if (invalidCallbackIter != callbacks.end())
                callbacks.erase(invalidCallbackIter);
        }
    }
    catch (std::exception&)
    {
    }
}




class BridgeProgramEventsCallback : public LTXC::Uii::ProgramEventsCallbackServant
{
public:
    BridgeProgramEventsCallback();
    virtual ~BridgeProgramEventsCallback() {}

    virtual void testerOs(LTXC::Uii::TesterOsData &&/* data*/ );
    virtual void lotStart(LTXC::Uii::LotStartData &&/* data*/ );
    virtual void runStart(LTXC::Uii::RunStartData &&/* data*/ );
    virtual void runSummary(LTXC::Uii::RunSummaryData &&/* data*/ );
    virtual void startOfTest(LTXC::Uii::StartOfTestData &&/* data*/ );
    virtual void endOfTest(LTXC::Uii::EndOfTestData &&/* data*/ );
    virtual void testData(LTXC::Uii::TestDataData &&/* data*/ );
    virtual void testProgramLoad(LTXC::Uii::TestProgramLoadData &&/* data*/ );
    virtual void fileChange(LTXC::Uii::FileChangeData &&/* data*/ );
    virtual void configuration(LTXC::Uii::ConfigurationData &&/* data*/ );

    void setPublisher(ProgramEventsPublisherImpl*);

protected:
    ProgramEventsPublisherImpl* remotePublisher;
};
