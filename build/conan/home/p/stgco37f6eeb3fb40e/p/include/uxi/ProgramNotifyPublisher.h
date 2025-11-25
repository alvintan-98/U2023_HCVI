#pragma once

#include "idl/UxiIf.h"
#include <set>
#include <memory>
#include <mutex>

namespace LTXC {
namespace Uxi {

class ProgramNotifyPublisherSingleton : public ProgramNotifyPublisherServant {

public:
    static std::shared_ptr<ProgramNotifyPublisherSingleton> instance();
    virtual ~ProgramNotifyPublisherSingleton() {}

    // Base class virtual implementations
    virtual void Subscribe(const ProgramNotifyCallback &/* Subscriber*/ );
    virtual void Unsubscribe(const ProgramNotifyCallback &/* Subscriber*/ );

    // Publish methods for callback object
    void atBreakpoint(std::string &&/* Message*/ , int32_t /* Module*/ );
    void leaveBreakpoint(int32_t /* Module*/ );

    template <typename M, typename... Args>
    void notifySubscribers(M method, Args&&... args);

private:
    ProgramNotifyPublisherSingleton();
    std::set<LTXC::Uxi::ProgramNotifyCallback> subscribers;
    std::mutex subscribersLock;
};

}
}