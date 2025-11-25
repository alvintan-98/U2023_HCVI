#include "uxi/idl/ProgramEvents.h"
#include <mutex>
#include <vector>
#include <array>
#include <boost/container/flat_set.hpp>

namespace LTXC
{
namespace Uxi
{
    class ProgramEventsPublisherImpl : public LTXC::Uxi::ProgramEventsPublisherServant
    {
    public:
        static ProgramEventsPublisherImpl *instance();

        virtual void subscribe(LTXC::Uxi::ProgramEventType type,
                       const ProgramEventsCallback &subscriber) override;
        virtual void unsubscribe(LTXC::Uxi::ProgramEventType type,
                         const ProgramEventsCallback &subscriber) override;

        bool isSubscribed(LTXC::Uxi::ProgramEventType type);

        template<typename Func, typename Data>
        void publishEvent(Func func, Uxi::ProgramEventType type, const Data & data);

    private:
        std::mutex mtx;
        typedef boost::container::flat_set<LTXC::Uxi::ProgramEventsCallback> callbacks_list_type;
        std::array<callbacks_list_type,LTXC::Uipc::traits<LTXC::Uxi::ProgramEventType>::numElements> subscribers;
    };

    TimeVal getCurrentTime();

    //-----------------------------------------------------------------------------
    //
    // Implements a generic 'publish event' function
    //
    // Pass in a pointer to the member function to call, the event type, and the
    // data object
    //
    //-----------------------------------------------------------------------------

    template<typename Func, typename Data>
    inline void ProgramEventsPublisherImpl::publishEvent(Func func, Uxi::ProgramEventType type, const Data & data)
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
        for(ProgramEventsCallback & callback : callbacksCopy)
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

}
}
