#include "threading.h"
#include <chrono>
#include <iostream>
#include <stdlib.h>
#include <thread>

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


extern void runClient(const string& executable, uint16_t port);


class GetImpl : public Demo::GetServant
{
public:
    GetImpl();
    virtual int32_t getIncrementingNumber() CLASS_MEMBER_OVERRIDE;
    virtual void    startAndWaitForFinish() CLASS_MEMBER_OVERRIDE;
    virtual bool    isStarted() CLASS_MEMBER_OVERRIDE;
    virtual void    finish() CLASS_MEMBER_OVERRIDE;

private:
    atomic<int>  count;
    atomic<bool> started;
    atomic<bool> finished;
};


GetImpl::GetImpl()
    : Demo::GetServant()
{
    count    = 0;
    started  = false;
    finished = false;
}


int32_t GetImpl::getIncrementingNumber()
{
    return ++count;
}


void GetImpl::startAndWaitForFinish()
{
    cout << "startAndWaitForFinish thread_id " << this_thread::get_id() << endl;
    started = true;

    while (!finished)
        this_thread::sleep_for(chrono::milliseconds(1));

    started = false;
}


bool GetImpl::isStarted()
{
    return started;
}


void GetImpl::finish()
{
    cout << "finish thread_id " << this_thread::get_id() << endl;
    finished = true;
}


int main(int, const char*[])
{
    Uipc::LocalServer server;
    server.serve(new GetImpl(), "top");
    server.publishService("uipc_unittest_threading");

    runClient("client", server.getPort());

    server.requestShutdown();
    server.waitForShutdown();
}
