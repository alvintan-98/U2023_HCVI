#pragma once

#include "idl/UxiIf.h"
#include <set>
#include <memory>
#include <mutex>

namespace LTXC {
namespace Uxi {

class GemNotifyPublisherSingleton : public GemNotifyPublisherServant {

public:
    static std::shared_ptr<GemNotifyPublisherSingleton> instance();
    virtual ~GemNotifyPublisherSingleton() {}

    // Base class virtual implementations
    virtual void Subscribe(const GemNotifyCallback &/* Subscriber*/ );
    virtual void Unsubscribe(const GemNotifyCallback &/* Subscriber*/ );

    // Publish methods for callback object
    void GemLinkStateChanged(GemLinkState LinkState, std::string && Message);
    void GemControlStateChanged(GemControlState ControlState, std::string && Message);
    void GemDefaultLinkStateChanged(GemLinkState LinkState, std::string && Message);
    void GemDefaultControlStateChanged(GemControlState ControlState, std::string && Message);
    void GemSpoolStateChanged(GemSpoolState SpoolState, std::string && Message);
    void GemTerminalMessage(std::string &&Message, uint32_t MessageID);
    void RecipeStatus(LTXC::Uxi::RecipeParseStatus ParseStatus);

    template <typename M, typename... Args>
    void notifySubscribers(M method, Args&&... args);

private:
    GemNotifyPublisherSingleton();
    std::set<LTXC::Uxi::GemNotifyCallback> subscribers;
    std::mutex subscribersLock;
};

}
}
