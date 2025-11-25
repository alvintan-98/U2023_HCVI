#include "UxiNotify.h"
#include "evxa/EVX_Types.hxx"
#include <array>
#include <mutex>
#include <vector>

namespace stgcore::uxi_impl {
    namespace {
        struct Impl {
            using promise_ptr = std::shared_ptr<std::promise<void>>;
            using promise_vec = std::vector<promise_ptr>;

            void notify(ProductionNotifyEvent evt);
            std::future<void> wait(ProductionNotifyEvent evt);

            void notify(EVX_PROGRAM_STATE evt);
            std::future<void> wait(EVX_PROGRAM_STATE evt);

        private:
            std::mutex mtx;
            std::array<promise_vec, static_cast<size_t>(ProductionNotifyEvent::LastFlag)> productionPromises {};
            std::array<promise_vec, static_cast<size_t>(EVX_PROGRAM_STATE::MAX_EVX_PROGRAM_STATE)> statePromises {};

            template<size_t N>
            void notify(std::array<promise_vec, N> const& arr, size_t idx);
            
            template<size_t N>
            std::future<void> wait(std::array<promise_vec, N> & arr, size_t idx);
        };

        Impl & instance() {
            static Impl * impl = new Impl();
            return *impl;
        }

        template<size_t N>
        void Impl::notify(std::array<promise_vec, N> const& arr, size_t idx)
        {
            if (idx >= N)
                return;

            promise_vec v;
            {
                std::lock_guard lck { mtx };
                v = std::move(arr[idx]);
            }
            for(auto & promise : v)
            {
                try
                {
                    promise->set_value();
                }
                catch(...)
                {}
            }
        }

        template<size_t N>
        std::future<void> Impl::wait(std::array<promise_vec, N> & arr, size_t idx)
        {
            if (idx >= N)
                throw std::runtime_error("invalid uxi notify event");

            std::lock_guard lck { mtx };
            auto promise = std::make_shared<std::promise<void>>();
            arr[idx].push_back(promise);
            return promise->get_future();
        }

        void Impl::notify(ProductionNotifyEvent evt)
        {
            notify(productionPromises, static_cast<size_t>(evt));
        }

        std::future<void> Impl::wait(ProductionNotifyEvent evt)
        {
            return wait(productionPromises, static_cast<size_t>(evt));
        }

        void Impl::notify(EVX_PROGRAM_STATE evt)
        {
            notify(statePromises, static_cast<size_t>(evt));
        }

        std::future<void> Impl::wait(EVX_PROGRAM_STATE evt)
        {
            return wait(statePromises, static_cast<size_t>(evt));
        }
    }

    void SendProductionNotifyEvent(ProductionNotifyEvent evt)
    {
        instance().notify(evt);
    }
    
    std::future<void> WaitForProductionNotifyEvent(ProductionNotifyEvent evt)
    {
        return instance().wait(evt);
    }

    void SendStateNotifyEvent(EVX_PROGRAM_STATE evt)
    {
        instance().notify(evt);
    }
    
    std::future<void> WaitForStateNotifyEvent(EVX_PROGRAM_STATE evt)
    {
        return instance().wait(evt);
    }
}
