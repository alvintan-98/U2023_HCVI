#include "pub-sub.h"
#include <iostream>
#include <stdlib.h>
#include <thread>
#include <chrono>

#ifdef __linux__
#define GCC_VERSION (__GNUC__ * 10000 \
                    + __GNUC_MINOR__ * 100 \
                    + __GNUC_PATCHLEVEL__)

#if GCC_VERSION > 40600 || defined(__clang__)
#include <atomic>
#else
// GCC 4.4's atomic variables are buggy
#include <boost/atomic.hpp>
using boost::atomic;
#endif
#else
#include <atomic>
#endif

using namespace std;
using namespace LTXC;
using namespace Demo;

atomic<int> done(0);


class SubscriberImpl : public SubscriberServant
{
public:
    virtual void callback(string&& input);
};


void SubscriberImpl::callback(string&&)
{
    ++done;
}


int main(int, const char* argv[])
{
    const char*    address = argv[1];
    unsigned short port    = (unsigned short)atoi(argv[2]);

    Uipc::RemoteServer server(address, port);
    Publisher          pub(server, "top");

    Uipc::LocalServer localServer;

    // First subscriber.

    SubscriberImpl* s1 = new SubscriberImpl();
    localServer.serve(s1);
    //Uipc::ObjectReference obj1 = s1->uipcGetObjectReference();
    pub.subscribe("color", *s1);

    while (done.load() < 1)
        this_thread::sleep_for(chrono::milliseconds(10));

    if (*s1 != pub.getSubscriber())
        exit(1);

    // Replace with a second subscriber

    SubscriberImpl* s2 = new SubscriberImpl();
    localServer.serve(s2);
    vector<Demo::Subscriber> objs;
    objs.push_back(*s2);
    pub.subscribeArray("color", objs);

    while (done.load() < 2)
        this_thread::sleep_for(chrono::milliseconds(10));

    if (*s2 != pub.getSubscriber())
        exit(3);

    // Swap in a third subscriber.

    SubscriberImpl* s3 = new SubscriberImpl();
    localServer.serve(s3);
    Uipc::Object swap = *s3;
    swap              = pub.swapSubscriber(swap);

    if (swap != *s2)
        exit(4);

    if (*s3 != pub.getSubscriber())
        exit(5);

    while (done.load() < 3)
        this_thread::sleep_for(chrono::milliseconds(10));

    pub.unsubscribe(*s3);
}
