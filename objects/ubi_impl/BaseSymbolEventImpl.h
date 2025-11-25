#pragma once
#include "ubi/BaseSymbolEventInterface.h"
#include <mutex>
#include <set>

namespace LTXC
{
namespace UBI
{
//
// Publisher class. This class sends out notifications about changes to BaseSymbol objects
class UBIBaseSymbolEventPublisherImpl : virtual public UBIBaseSymbolEventPublisherServant
{
public:
    // Add an object to the subscriber list
    virtual void Subscribe(const LTXC::Uipc::Object &Object, const UBIBaseSymbolEventSubscriber &Subscriber) override;
    // Remove an object from the subscriber list
    virtual void Unsubscribe(const LTXC::Uipc::Object &Object, const UBIBaseSymbolEventSubscriber &subscriber) override;
    // Post a notification to subscribers. 
    void Publish (const std::string &Name, uint32_t EvType, uint64_t TransactionCount, LTXC::UBI::EventType Event);
    void Publish(const LTXC::Uipc::Object &Object, uint64_t TransactionCount, LTXC::UBI::EventType Event);
    static UBIBaseSymbolEventPublisherImpl& instance(); // Singleton instance function

private:
    UBIBaseSymbolEventPublisherImpl(); // Singleton - constructor is private
    // map from the object to the list of subscribers
    std::map< uint32_t, std::set<LTXC::Uipc::Object> > subscriberList;
    std::mutex subscriberListMutex; // mutex to protect subscriber list
};

//
// Publisher class. This class sends out notifications about changes to the list of available
// BaseSymbol objects
class UBIBaseSymbolListEventPublisherImpl : virtual public UBIBaseSymbolListEventPublisherServant
{
public:
    // Add an object to the subscriber list. 
    virtual void Subscribe(uint32_t UipcClassId, const UBIBaseSymbolListEventSubscriber &Subscriber) override;
    // Remove an object from the subscriber list.
    virtual void Unsubscribe(uint32_t UipcClassId, const UBIBaseSymbolListEventSubscriber &Subscriber) override;
    // Post a notification to subscribers. Currently this takes ev_type, but eventually it will take the classId 
    // for the Uipc client object
    virtual void Publish(uint32_t evType);
    static UBIBaseSymbolListEventPublisherImpl& instance(); // Singleton instance function

private:
    UBIBaseSymbolListEventPublisherImpl(); // Singleton - constructor is private
    // map from the type to the list of subscribers
    std::map< uint32_t, std::set<LTXC::Uipc::Object> > subscriberList;
    std::mutex subscriberListMutex; // mutex to protect subscriber list
};
}
}
