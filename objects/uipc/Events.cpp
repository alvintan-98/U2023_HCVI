#include "Events.h"
#include "Server.h"
#include "ObjectManagerSupport.h"
#include "EnumSupport.h"

#include "Shmptr.hxx"
#include "symtab.hxx"

#include <boost/container/flat_set.hpp>
#include <array>
#include <deque>
#include <mutex>
#include <thread>
#include <atomic>

namespace
{
    namespace oa = LTXC::ObjectAccess;
    namespace events = oa::Events;
    // Use a flat set from boost
    // This has the property of being contiguous, and thus faster for smaller sizes
    // Potentially faster for larger sizes as well. Definitely faster for iteration.
    typedef boost::container::flat_set<events::Callbacks> callbacks_set_type;
    // Use an array (statically sized) for speed.
    // The atomic bool is used as a thread safe mechanism to know if there are clients.
    typedef std::array<std::pair<std::atomic<bool>, callbacks_set_type>,oa::MAX_OBJECT> callbacks_vector_type;

    // This singleton holds the list of callback servants from UIPc clients.
    callbacks_vector_type & callbacks()
    {
        static callbacks_vector_type * instance = new callbacks_vector_type();
        return *instance;
    }

    std::recursive_mutex & callback_mutex()
    {
        static std::recursive_mutex * instance = new std::recursive_mutex;
        return *instance;
    }
    typedef std::lock_guard<std::recursive_mutex> lock_type;

    std::atomic<uint64_t> & events_transaction_id()
    {
        static std::atomic<uint64_t> * instance = new std::atomic<uint64_t>(0);
        return *instance;
    }

    uint64_t GetEventsTransactionId()
    {
        oa::ShmSemaphore sem;
        return events_transaction_id().load();
    }

    void IncrementEventsTransactionId()
    {
        ++events_transaction_id();
    }

    // Adds subscriber to the list if it needs to.
    // When a subscriber is actually added, it will update the 
    void AddSubscriber(events::Callbacks const & cb, oa::ObjectType type)
    {
        lock_type lock(callback_mutex());
        auto & pair = callbacks()[static_cast<size_t>(type)];
        auto & set = pair.second;
        // The reserve will presize the set. If this was already done, 
        // this ends up being a single inline comparison.
        set.reserve(10);
        auto it = set.find(cb);
        if (it == set.end())
        {
            set.insert(it, cb);
            pair.first.store(true);
        }
    }

    // The following functions remove the callback from the above set.
    // If the set ends up being empty after this, the bool for that type
    // will be set to false.
    void RemoveSubscriber(events::Callbacks const & cb, oa::ObjectType type)
    {
        lock_type lock(callback_mutex());
        auto & pair = callbacks()[static_cast<size_t>(type)];
        auto & set = pair.second;
        set.erase(cb);
        if (set.empty())
            pair.first.store(false);
    }

    // Like the above, but iterates all types to remove the callback client.
    void RemoveSubscriber(events::Callbacks const & cb)
    {
        lock_type lock(callback_mutex());
        auto & cbs = callbacks();
        for(auto & pair : cbs)
        {
            auto & set = pair.second;
            set.erase(cb);
            if (set.empty())
                pair.first.store(false);
        }
    }

    // This function accepts a function pointer, the type for the object,
    // and the arguments for the function. This uses variadic templates (typename...)
    // and the move mechanics from c++0x (&&) to both reduce code duplication
    // and improve speed for temporary values passed to the function.
    template<typename F, typename... Args>
    void SendEvent(F func, oa::ObjectType type, Args&&... args)
    {
        if (tr_sp->run_mode_flag == EVx_EXEC_RUN)
            return;
        callbacks_set_type set_copy;
        {
            // Minimize lock time by copying the set
            lock_type lock(callback_mutex());
            set_copy = callbacks()[static_cast<size_t>(type)].second;
        }
        // Keep track of the list of bad clients if any cause exceptions
        // when sending the callback. This should only be from socket
        // issues as the callbacks are nowait.
        // Further, this should only happen if the socket dies, not if
        // things take too long.
        std::deque<events::Callbacks> invalid;
        for(auto & cb : set_copy)
        {
            try
            {
                // Call the function pointer with the callback
                // and pass in the arguments
                (cb.*func)(args...);
            }
            catch(LTXC::Uipc::NotImplementedException &)
            {
                // Ignore not implemented errors
            }
            catch(std::exception & ex)
            {
                // Other errors will remove the client
                invalid.push_back(cb);
            }
        }
        // If there were any errors, remove those subscribers
        if (!invalid.empty())
        {
            lock_type lock(callback_mutex());
            for(auto & cb : invalid)
            {
                RemoveSubscriber(cb);
            }
        }
    }

    std::atomic<bool> initialized(false);
}


namespace LTXC
{
    namespace ObjectAccess
    {
        namespace Events
        {

            // If there are no clients for this type of object
            // we can return immediately.
            bool AnyClientsForSymbol(BaseSymbol * ptr)
            {
                ev_type type = ptr->GetType();
                if (!ValidType(type))
                    return false;
                return callbacks()[static_cast<size_t>(ConvertType(type))].first.load();
            }
#if 0
            // Events API also duplicated in lib ev_lib
            // These are what get called in the end by both legacy tools and
            // utlrt.
            // They will short circuit if there are no clients.
            void SendCreatedEvent(BaseSymbol * ptr)
            {
                if (!initialized)
                    return;
                if (!AnyClientsForSymbol(ptr))
                    return;
                if (!ptr->GetName())
                    return;
                auto optional = GetObjectData(Server::instance(), ptr);
                if (!optional)
                    return;
                auto & data = optional->first;
                IncrementEventsTransactionId();
                
                auto type = ConvertType(ptr->GetType());
                SendEvent(&Callbacks::created, type, data, events_transaction_id().load());
            }
            void SendDeletedEvent(BaseSymbol * ptr)
            {
                if (!initialized)
                    return;
                if (!ptr->GetInUipcObjectMap())
                    return;
                auto optional = GetObjectData(Server::instance(), ptr);
                RemoveFromObjectMap(ptr);
                if (!AnyClientsForSymbol(ptr))
                    return;
                if (!optional)
                    return;
                auto & data = optional->first;
                IncrementEventsTransactionId();
                
                auto type = ConvertType(ptr->GetType());
                SendEvent(&Callbacks::deleted, type, data, events_transaction_id().load());
            }
            // Rename is special in that it won't short-circuit immediately
            // if there are no clients. Instead, it will make sure that the
            // object map that contains the servants cache is kept up to date.
            void SendRenamedEvent(BaseSymbol * ptr)
            {
                if (!initialized)
                    return;
                // Updates the object name if the ptr is found in the map
                if (ptr->GetInUipcObjectMap())
                UpdateObjectMap(ptr);
                if (!AnyClientsForSymbol(ptr))
                    return;
                auto optional = GetObjectData(Server::instance(), ptr);
                if (!optional)
                    return;
                auto & data = optional->first;
                IncrementEventsTransactionId();
                // Increment the change transaction ID for anything that changes the object
                ptr->IncrementTransactionId();
                data.transactionId = ptr->GetTransactionId();
                
                auto type = ConvertType(ptr->GetType());
                SendEvent(&Callbacks::renamed, type, data, events_transaction_id().load());
            }
            // changed event for changes, like blocks changing in a test group
            void SendChangedEvent(BaseSymbol * ptr, ChangeType changeType)
            {
                if (!initialized)
                    return;
                if (!AnyClientsForSymbol(ptr))
                    return;
                if (!ptr->GetName())
                    return;
                auto optional = GetObjectData(Server::instance(), ptr);
                if (!optional)
                    return;
                auto & data = optional->first;
                
                // Increment the change transaction ID for anything that changes the object
                ptr->IncrementTransactionId();
                data.transactionId = ptr->GetTransactionId();

                auto type = ConvertType(ptr->GetType());
                SendEvent(&Callbacks::changed, type, data, changeType);
            }

            // Expr events are only sent to client tools for named Expr's on named objects
            void SendChangedEvent(Expr const * ptr)
            {
                if (!ptr)
                    return;
                if (!initialized)
                    return;
                if (!ptr->NumNames())
                    return;
                auto * sym = ptr->GetBaseSymbol();
                if (!sym)
                    return;
                SendChangedEvent(sym, ChangeType::Data);
            }
#endif
            // This is the servant for receiving messages from legacy tools.
            LegacyPublisherServantImpl::LegacyPublisherServantImpl()
            {

            }
            LegacyPublisherServantImpl::~LegacyPublisherServantImpl()
            {

            }
            namespace
            {
                BaseSymbol * GetBaseSymbol(uint32_t shmid)
                {
                    shmptr id(shmid);
                    id.check_mapped();
                    return static_cast<BaseSymbol*>(id.dref());
                }
                Expr * GetExpr(uint32_t shmid)
                {
                    shmptr id(shmid);
                    id.check_mapped();
                    return static_cast<Expr*>(id.dref());
                }
            }

            // Forward the events to the above Send* functions.
            // Note: This means that the tool sending this event is blocked until this call is over
            // That also means that the tool sending this event is also holding the shmem mutex
            // And because of this, we can say that during this function call, we have access to shared memory
            // We still need to be careful of what we do, though
            namespace
            {
                struct FakeShmem
                {
                    FakeShmem()
                    {
                        SharedMemory::Locked() = true;
                    }
                    ~FakeShmem()
                    {
                        SharedMemory::Locked() = false;
                    }
                };
            }
            void LegacyPublisherServantImpl::created(uint32_t shmid)
            {
                FakeShmem shmem;
//                SendCreatedEvent(GetBaseSymbol(shmid));
            }
            void LegacyPublisherServantImpl::deleted(uint32_t shmid)
            {
                FakeShmem shmem;
//                SendDeletedEvent(GetBaseSymbol(shmid));
            }
            void LegacyPublisherServantImpl::renamed(uint32_t shmid)
            {
                FakeShmem shmem;
//                SendRenamedEvent(GetBaseSymbol(shmid));
            }
            void LegacyPublisherServantImpl::changed(uint32_t shmid, ChangeType type)
            {
                FakeShmem shmem;
//                SendChangedEvent(GetBaseSymbol(shmid), type);
            }

            void LegacyPublisherServantImpl::changedExpr(uint32_t shmid)
            {
                FakeShmem shmem;
//                SendChangedEvent(GetExpr(shmid));
            }

            LegacyPublisherServantImpl * LegacyPublisherServantImpl::instance()
            {
                static LegacyPublisherServantImpl * instance = new LegacyPublisherServantImpl();
                return instance;
            }

            // This is the servant new tools use to subscribe to for events.
            PublisherServantImpl::PublisherServantImpl()
            {

            }
            PublisherServantImpl::~PublisherServantImpl()
            {

            }

            // Use the above anonymous functions to keep the callbacks list updated.
            void PublisherServantImpl::subscribe(const LTXC::Uipc::Object &cb, LTXC::ObjectAccess::ObjectType type)
            {
                AddSubscriber(cb, type);
            }
            void PublisherServantImpl::unsubscribe(const LTXC::Uipc::Object &cb, LTXC::ObjectAccess::ObjectType type)
            {
                RemoveSubscriber(cb, type);
            }
            void PublisherServantImpl::unsubscribe(const LTXC::Uipc::Object &cb)
            {
                RemoveSubscriber(cb);
            }

            uint64_t PublisherServantImpl::GetLatestTransaction()
            {
                ShmSemaphore sem;
                return GetEventsTransactionId();
            }

            PublisherServantImpl * PublisherServantImpl::instance()
            {
                static PublisherServantImpl * instance = new PublisherServantImpl();
                return instance;
            }

            void RegisterEventServants()
            {
                using namespace LTXC;
                using namespace ObjectAccess;
                using namespace Events;
                auto & server = Server::instance();
                
                auto * legacy = LegacyPublisherServantImpl::instance();
                auto * publisher = PublisherServantImpl::instance();
                
                server.serve(legacy, "top");
                server.serve(publisher, "top");

                initialized.store(true);
            }
        }
    }
}

