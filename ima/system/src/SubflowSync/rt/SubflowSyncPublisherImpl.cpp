#include "SubflowSyncPublisherImpl.h"
#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>
#include "UTLErrorHandlerSA.hxx"

#include "shmem_struct.h"
#include "thread_exception.hxx"

// becomes an include nightmare to just include UTL_ModelInterface.h
extern bool UTL_GetWithinInstanceBlock();

namespace {
    bool instancedExecution()
    {
        return (tr_sp && tr_sp->isInstanced() & tr_sp->isInstancedExecution());
    }
}

namespace stgcore {
    namespace SubflowSync {
        //-----------------------------------------------------------------------------
        //
        // Creates the singleton publisher instance
        //
        //-----------------------------------------------------------------------------

        SubflowSyncPublisherImpl *SubflowSyncPublisherImpl::instance()
        {
            static SubflowSyncPublisherImpl *publisher = new SubflowSyncPublisherImpl();
            return publisher;
        }

        void SubflowSyncPublisherImpl::Subscribe(const SubflowSyncCallback &subscriber)
        {
            lock_guard<mutex> lock(mtx);
            subscribers.insert(subscriber);
            connected = true;
        }

        void SubflowSyncPublisherImpl::Unsubscribe(const SubflowSyncCallback &subscriber)
        {
            lock_guard<mutex> lock(mtx);
            subscribers.erase(subscriber);
        }

        template<typename Func>
        void SubflowSyncPublisherImpl::publish(Func func)
        {
            // wait until we are connected to MIUServer
            while (!connected)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            lock_guard<mutex> lock(mtx);
            for (callbacks_list_type::iterator citr = subscribers.begin(); citr != subscribers.end(); )
            {
                try
                {
                    (const_cast<stgcore::SubflowSync::SubflowSyncCallback&>(*citr).*func)();
                    ++citr;
                }
                catch (std::exception &)
                {
                    // Erase the invalid one, but keep going
                    // There is a case where utlrt stays up, but OICU died. OICU can 
                    // be restarted and UTLRT re-attached. Thus, now 2 subscribers - 
                    // one is invalid dead OICU, other is new valid OICU
                    citr = subscribers.erase(citr);
                }
            }
        }
        template<typename Func, typename... Args>
        void SubflowSyncPublisherImpl::publish(Func func, Args... args)
        {
            // wait until we are connected to MIUServer
            while (!connected)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            lock_guard<mutex> lock(mtx);
            for (callbacks_list_type::iterator citr = subscribers.begin(); citr != subscribers.end(); )
            {
                try
                {
                    (const_cast<stgcore::SubflowSync::SubflowSyncCallback&>(*citr).*func)(args...);
                    ++citr;
                }
                catch (std::exception &)
                {
                    // Erase the invalid one, but keep going
                    // There is a case where utlrt stays up, but OICU died. OICU can 
                    // be restarted and UTLRT re-attached. Thus, now 2 subscribers - 
                    // one is invalid dead OICU, other is new valid OICU
                    citr = subscribers.erase(citr);
                }
            }
        }
        // Have the mutex locked before calling this! 
        // (or lock inside and change the mutex to be a recursive_mutex, 
        //  but this was the only recursive case, so just have the lock before calling)
        bool SubflowSyncPublisherImpl::pingSubscribers()
        {
            for (callbacks_list_type::iterator citr = subscribers.begin(); citr != subscribers.end(); )
            {
                try
                {
                    const_cast<stgcore::SubflowSync::SubflowSyncCallback&>(*citr).uipcPing();
                    ++citr;
                }
                catch (std::exception &)
                {
                    // Erase the invalid one, but keep going
                    // There is a case where utlrt stays up, but OICU died. OICU can 
                    // be restarted and UTLRT re-attached. Thus, now 2 subscribers - 
                    // one is invalid dead OICU, other is new valid OICU
                    citr = subscribers.erase(citr);
                }
            }
            return subscribers.size() > 0;
        }
        int SubflowSyncPublisherImpl::GetTimeout()
        {
            // wait until we are connected to MIUServer
            while (!connected)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
            }
            lock_guard<mutex> lock(mtx);
            for (callbacks_list_type::iterator citr = subscribers.begin(); citr != subscribers.end(); )
            {
                try
                {
                    return const_cast<stgcore::SubflowSync::SubflowSyncCallback&>(*citr).GetInstanceTimeout();
                }
                catch (std::exception &)
                {
                    // Erase the invalid one, but keep going
                    // There is a case where utlrt stays up, but OICU died. OICU can 
                    // be restarted and UTLRT re-attached. Thus, now 2 subscribers - 
                    // one is invalid dead OICU, other is new valid OICU
                    citr = subscribers.erase(citr);
                }
            }
            return -1;
        }
        void SubflowSyncPublisherImpl::ContinueFromSyncPoint(string &&name, bool act)
        {
            unique_lock<mutex> ulk(mtx);
            if (!name.empty() && name == atSyncName)
            {
                actOnContinue = act;
                atSyncName.clear();
                ulk.unlock();
                syncWait.notify_all();  // should only be one, though (exec thread)
            }
        }

        void SubflowSyncPublisherImpl::OwnershipContextAcquired(std::vector<int32_t> &&resources )
        {
            unique_lock<mutex> ulk(mtx);
            ownershipContextResources = resources;
            ulk.unlock();
            ownershipContextWait.notify_all();  // should only be one, though (exec thread)
        }

        void SubflowSyncPublisherImpl::SetAtSyncName(const string &name)
        {
            if (name.empty())
                return;
            if (pMode == ProgramMode::Reset)
            {
                throw LTXC::Exception::ResetExecution();
            }
            lock_guard<mutex> lock(mtx);
            atSyncName = name;
            actOnContinue = false;
        }
        void SubflowSyncPublisherImpl::SetProgMode(const ProgramMode mode)
        {
            lock_guard<mutex> lock(mtx);
            pMode = mode;
        }

        void SubflowSyncPublisherImpl::SetConnected(bool connected)
        {
            this->connected = connected;
        }

        void SubflowSyncPublisherImpl::FinishTest()
        {
            SetProgMode(ProgramMode::NotRunning);
            endofTestWait.notify_all(); // should only be one, though (exec thread)
        }
        void SubflowSyncPublisherImpl::Error(std::string && errorMessage, bool requestResetAll)
        {
            unique_lock<mutex> ulk(mtx);
            // server error tell us if we should reset all instances
            resetAll = requestResetAll;
            pMode = ProgramMode::Error;
            errorMsg = errorMessage;
            ulk.unlock();
            syncWait.notify_all(); // should only be one, though (exec thread)
            ownershipContextWait.notify_all();
        }
        bool SubflowSyncPublisherImpl::AlreadyReset()
        {
            return (pMode==ProgramMode::Reset);
        }
        // May be called by server if this instance isn't the one triggering the Reset
        void SubflowSyncPublisherImpl::Reset() 
        {
            if (!AlreadyReset()) // don't bother if we've already been reset
            {
                unique_lock<mutex> ulk(mtx);
                pMode = ProgramMode::Reset;
                atSyncName.clear();
                actOnContinue = false;
                resetAll = false;
                ulk.unlock();
                syncWait.notify_all();
                endofTestWait.notify_all();
                ownershipContextWait.notify_all();
            }
        }
        bool SubflowSyncPublisherImpl::WaitAtSyncPoint()
        {
            unique_lock<mutex> ulk(mtx);
            while (true) {
                if (pMode == ProgramMode::Error && !errorMsg.empty())
                {
                    std::string errorMsgCopy(errorMsg);
                    errorMsg.clear();

                    UTL_ReportError(UTL_ERR_INTERNAL, errorMsgCopy.c_str());
                    continue;
                }
                syncWait.wait_for(ulk, std::chrono::seconds(1));
                // Did ContinueFromSyncPoint release us?
                if (atSyncName.empty())
                {
                    if (pMode == ProgramMode::Reset)
                    {
                        throw LTXC::Exception::ResetExecution();
                    }
                    else if (pMode == ProgramMode::Error)
                    {
                        return false; // we shouldn't be here
                    }
                    else
                    { 
                        return actOnContinue;
                    }
                }
                // Or did we time out? If so, check if anyone is still out there...
                if (!pingSubscribers())
                {
                    // No one to talk to to tell us to proceed. 
                    // Just let it go.
                    atSyncName.clear();
                    actOnContinue = false;
                    return actOnContinue;
                }
            }
        }
        void SubflowSyncPublisherImpl::WaitAtEndOfTest()
        {
            unique_lock<mutex> ulk(mtx);
            // first check if this a subflow we should wait at (not waiting at the end of embedded subflows)
            while (pMode == ProgramMode::Running) {
                endofTestWait.wait_for(ulk, std::chrono::seconds(1), [&] { return pMode != ProgramMode::Running; });
                // Did ContinueFromSyncPoint release us?
                // If at end of test, don't bother with Reset issues. (For now?)
                if (pMode != ProgramMode::Running)
                {
                    return;
                }
                // Or did we time out? If so, check if anyone is still out there...
                if (!pingSubscribers())
                {
                    // No one to talk to to tell us to proceed. 
                    // Just let it go.
                    pMode = ProgramMode::NotRunning;
                    return;
                }
            }
        }
        void SubflowSyncPublisherImpl::GetOwnershipContext(std::vector<int32_t> const& resources, std::string const& context)
        {
            {
                unique_lock<mutex> ulk(mtx);
                ownershipContextResources.clear();
            }
            publish(&stgcore::SubflowSync::SubflowSyncCallback::GetOwnershipContext, resources, context);
        }
        void SubflowSyncPublisherImpl::WaitForOwnershipContext()
        {
            unique_lock<mutex> ulk(mtx);
            while (true) {
                // previous error put us in an error state
                if (pMode == ProgramMode::Error && !errorMsg.empty())
                {
                    std::string errorMsgCopy(errorMsg);
                    errorMsg.clear();
                    UTL_ReportError(UTL_ERR_INTERNAL, errorMsgCopy.c_str()); // will throw exception
                    return;
                }
                ownershipContextWait.wait_for(ulk, std::chrono::seconds(1));

                if (!ownershipContextResources.empty())
                {
                    return; // we got some resources
                }
                // this request errored on a timeout
                else if (pMode == ProgramMode::Error && !errorMsg.empty())
                {
                    std::string errorMsgCopy(errorMsg);
                    errorMsg.clear();
                    UTL_ReportError(UTL_ERR_INTERNAL, errorMsgCopy.c_str());
                    return;
                }
                // some other instance errored and put us in a reset state
                else if (pMode == ProgramMode::Reset)
                {
                    throw LTXC::Exception::ResetExecution();
                }
            }
        }

        void startOfTest()
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();

            publisher->SetProgMode(ProgramMode::Running);
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::StartOfTest);
        }
        void endOfTest()
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
                
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::EndOfTest);
        }
        // this function is to be called during processing of a Reset in UTLRT, 
        // so go ahead and clean up the data on this UTLRT and then notify 
        // server to Reset other UTLRT as well, if needed. 
        // This UTLRT should have already setResetType before calling this function.
        // Server should not publish back to SubflowSyncPublisherImpl::Reset on this
        // instance as it is the one notifying the server of the reset and already 
        // handling its business.
        void notifyReset()
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            
            // don't bother if we've already been reset from another instance call
            if (!publisher->AlreadyReset()) 
            {
                // Let server decide if it needs to notify others based on serial context and reset type
                publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::NotifyReset, 
                                    UTL_GetWithinInstanceBlock() || publisher->GetResetAll());
                // Reset this utlrt publisher data
                publisher->Reset(); 
            }
        }
        void reachedSyncPoint(const string &name, stgcore::SubflowSync::PointType pointType, std::string const& context)
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->SetAtSyncName(name);
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::ReachedSyncPoint, name, pointType, context);
        }
        void beginSerializationWithOrderMasks(const string &name, std::vector<uint32_t> &serialMapOrder, std::string const& context)
        {
            if (!instancedExecution())
                return;
            
            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->SetAtSyncName(name);
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::BeginSerializationWithOrderMasks, name, std::move(serialMapOrder), context);
        }
        void setSelectedSites(const int siteCount)
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::SetNumSelectedSites, siteCount);
        }
        void setTimeout(int timeoutMilliSeconds)
        {
            if (!instancedExecution())
                return;
            
            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::SetInstanceTimeout, timeoutMilliSeconds);
        }
        int getTimeout()
        {
            if (!instancedExecution())
                return -1;
            
            auto *publisher = SubflowSyncPublisherImpl::instance();
            return publisher->GetTimeout();
        }
        /**
        Attempt to claim exclusive ownership to the list of resources requested
        */
        void GetOwnershipContext(std::vector<int32_t> const&resources, std::string const& context )
        {
            if (!instancedExecution())
                return;
            
            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->GetOwnershipContext(resources, context);
        }

        /**
        Wait until we receive the message that we have the ownership context
        */
        void WaitForOwnershipContext()
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->WaitForOwnershipContext();
        }

        /**
        Release ownership of the list of resources
        */
        void ReleaseOwnershipContext(std::vector<int32_t> const&resources )
        {
            if (!instancedExecution())
                return;
            
            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->publish(&stgcore::SubflowSync::SubflowSyncCallback::ReleaseOwnershipContext, resources);
        }

        bool waitAtSyncPoint()
        {
            if (!instancedExecution())
                return false;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->WaitAtSyncPoint();
            return publisher->GetActOnContinue();
        }
        void waitAtEndOfTest()
        {
            if (!instancedExecution())
                return;

            auto *publisher = SubflowSyncPublisherImpl::instance();
            publisher->WaitAtEndOfTest();
        }
    }
}
