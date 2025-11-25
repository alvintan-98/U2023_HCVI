#include "BaseSymbolEventImpl.h"
#include "BaseSymbolLookupImpl.h"
#include <sstream>
#include <iostream>
using namespace LTXC::UBI;
using namespace std;

//
// Publisher class. This class sends out notifications about changes to BaseSymbol objects

//////////////////////////////////////////////////////////
// Remote APIs - implementation of the interface
//////////////////////////////////////////////////////////
// Add an object to the subscriber list
void UBIBaseSymbolEventPublisherImpl::
Subscribe(const LTXC::Uipc::Object &Object, const UBIBaseSymbolEventSubscriber &Subscriber)
{
    lock_guard<mutex> m(subscriberListMutex);

    subscriberList[Object.uipcGetObjectId()].insert (Subscriber);
}

// Remove an object from the subscriber list
void UBIBaseSymbolEventPublisherImpl::
Unsubscribe(const LTXC::Uipc::Object &Object, const UBIBaseSymbolEventSubscriber &Subscriber)
{
    lock_guard<mutex> m(subscriberListMutex);

    auto subscriberListIter = subscriberList.find(Object.uipcGetObjectId());
    if (subscriberListIter != subscriberList.end())
    {
        subscriberListIter->second.erase(Subscriber);
    }
}

//////////////////////////////////////////////////////////
// Local APIs
//////////////////////////////////////////////////////////
// Post a notification to subscribers
void UBIBaseSymbolEventPublisherImpl::
Publish(const LTXC::Uipc::Object &Object, uint64_t TransactionCount, LTXC::UBI::EventType Event)
{
    // for reference and debug messages
    static vector<string> EventTypeName = { "EventTypeChanged", "EventTypeDeleted", "EventTypeRenamed", "EventExprChanged" };

    std::map< uint32_t, std::set<LTXC::Uipc::Object> >::iterator subscriberListIter;
    {
        lock_guard<mutex> m(subscriberListMutex);
        subscriberListIter = subscriberList.find(Object.uipcGetObjectId());
    }
    if (subscriberListIter != subscriberList.end())
    {
        set<LTXC::Uipc::Object> badSubscribers;
        set<LTXC::Uipc::Object>& subscribers = subscriberListIter->second;
        for (auto subscribersIter = subscribers.begin(); subscribersIter != subscribers.end();)
        {
            // a tool that has exited will still be in the subscribers list, but will
            // throw an exception if we try to talk to it. Remove any subscriber the generates
            // an exception
            bool subscriberIsBad = false;
            try
            {
                UBIBaseSymbolEventSubscriber(*subscribersIter).Callback(Object, TransactionCount, Event);
            }
            catch (...)
            {
                subscriberIsBad = true;
            }
            if (subscriberIsBad)
                badSubscribers.insert(*subscribersIter);
            else
                subscribersIter++;
        }

        lock_guard<mutex> m(subscriberListMutex);
        for (auto itr = badSubscribers.begin(); itr != badSubscribers.end(); ++itr)
            subscribers.erase(*itr);
    }
}

//
// Note: don't do anything here that would require the semaphore, this is going to get called
// as the result of changes that could be coming from a tool that has the semaphore.
// Waiting on the semaphore could cause deadlock
void UBIBaseSymbolEventPublisherImpl::
Publish (const std::string &Name, uint32_t Type, uint64_t TransactionCount, LTXC::UBI::EventType Event)
{
    std::vector<LTXC::Uipc::Object> objects = UBIBaseSymbolLookupImpl::instance().lookupBaseSymbolByEVType(Name, Type);

    for (auto itr = objects.begin(); itr != objects.end(); ++itr)
        if (*itr)
            Publish(*itr, TransactionCount, Event); 
}

 // Singleton instance function
UBIBaseSymbolEventPublisherImpl& UBIBaseSymbolEventPublisherImpl::
instance()
{
    static UBIBaseSymbolEventPublisherImpl* m_instance = new UBIBaseSymbolEventPublisherImpl();
    return *m_instance;
}

UBIBaseSymbolEventPublisherImpl::
UBIBaseSymbolEventPublisherImpl()
{
}


//
// Publisher class. This class sends out notifications about changes to the list of available
// BaseSymbol objects

//////////////////////////////////////////////////////////
// Remote APIs - implementation of the interface
//////////////////////////////////////////////////////////
// Add an object to the subscriber list
void UBIBaseSymbolListEventPublisherImpl::
Subscribe(uint32_t Type, const UBIBaseSymbolListEventSubscriber &Subscriber)
{
    lock_guard<mutex> m(subscriberListMutex);

    subscriberList[Type].insert(Subscriber);
}

// Remove an object from the subscriber list
void UBIBaseSymbolListEventPublisherImpl::
Unsubscribe(uint32_t Type, const UBIBaseSymbolListEventSubscriber &Subscriber)
{
    lock_guard<mutex> m(subscriberListMutex);

    auto subscriberListIter = subscriberList.find(Type);
    if (subscriberListIter != subscriberList.end())
    {
        subscriberListIter->second.erase(Subscriber);
    }
}

//////////////////////////////////////////////////////////
// Local APIs
//////////////////////////////////////////////////////////
// Post a notification to subscribers
//
// Note: don't do anything here that would require the semaphore, this is going to get called
// as the result of changes that could be coming from a tool that has the semaphore.
// Waiting on the semaphore could cause deadlock
void UBIBaseSymbolListEventPublisherImpl::
Publish(uint32_t Type)
{
    uint32_t classId = UBIBaseSymbolLookupImpl::instance().getClassIdForEVType(Type);
    std::map< uint32_t, std::set<LTXC::Uipc::Object> >::iterator subscriberListIter;
    {
        lock_guard<mutex> m(subscriberListMutex);
        subscriberListIter = subscriberList.find(classId);
    }
    if (subscriberListIter != subscriberList.end())
    {
        set<LTXC::Uipc::Object> badSubscribers;
        set<LTXC::Uipc::Object>& subscribers = subscriberListIter->second;
        for (auto subscribersIter = subscribers.begin(); subscribersIter != subscribers.end();)
        {
            // a tool that has exited will still be in the subscribers list, but will
            // throw an exception if we try to talk to it. Remove any subscriber the generates
            // an exception
            bool subscriberIsBad = false;
            try
            {
                UBIBaseSymbolListEventSubscriber(*subscribersIter).Callback(classId);
            }
            catch (std::exception& e)
            {
                subscriberIsBad = true;
            }
            if (subscriberIsBad)
                badSubscribers.insert(*subscribersIter);
            else
                subscribersIter++;
        }

        lock_guard<mutex> m(subscriberListMutex);
        for (auto itr = badSubscribers.begin(); itr != badSubscribers.end(); ++itr)
            subscribers.erase(*itr);
    }
}

// Singleton instance function
UBIBaseSymbolListEventPublisherImpl& UBIBaseSymbolListEventPublisherImpl::
instance()
{
    static UBIBaseSymbolListEventPublisherImpl* m_instance = new UBIBaseSymbolListEventPublisherImpl();
    return *m_instance;
}

UBIBaseSymbolListEventPublisherImpl::
UBIBaseSymbolListEventPublisherImpl()
{
}

