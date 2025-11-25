#include "pub-sub.h"
#include <iostream>
#include <stdlib.h>

using namespace std;
using namespace LTXC;
using namespace Demo;

extern void runClient(const string& executable, uint16_t port);


class PublisherImpl : public Demo::PublisherServant
{
public:
    PublisherImpl();
    virtual void             subscribe(string&& topic, const Demo::Subscriber& subscriber);
    virtual void             subscribeArray(string&& topic, vector<Demo::Subscriber>&& subscribers);
    virtual Demo::Subscriber getSubscriber();
    virtual Demo::Subscriber swapSubscriber(const Demo::Subscriber& subscriber);
    virtual void             unsubscribe(const Demo::Subscriber& subscriber);

private:
    Subscriber* real;
};


PublisherImpl::PublisherImpl()
    : Demo::PublisherServant()
{
    real = 0;
}


void PublisherImpl::subscribe(string&&, const Demo::Subscriber& subscriber)
{
    delete real;
    real = new Subscriber(subscriber);

    real->callback("white");
}


void PublisherImpl::subscribeArray(string&&, vector<Demo::Subscriber>&& subscribers)
{
    // Use just the first one for testing.

    delete real;
    real = new Subscriber(subscribers[0]);

    real->callback("white");
}


Demo::Subscriber PublisherImpl::getSubscriber()
{
    return *real;
}


Demo::Subscriber PublisherImpl::swapSubscriber(const Demo::Subscriber& subscriber)
{
    Demo::Subscriber old = *real;
    delete real;

    real = new Subscriber(subscriber);
    real->callback("pink");

    return old;
}


void PublisherImpl::unsubscribe(const Demo::Subscriber&)
{
    delete real;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new PublisherImpl(), "top");
    server.publishService("uipc_unittest_pubsub");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
