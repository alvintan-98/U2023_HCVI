#include "ProgramEventsPublisherImpl.h"
#include "RunTimeData.hxx"

using namespace std;
using namespace LTXC;
using namespace UTL;

namespace LTXC
{
namespace Uxi
{

//-----------------------------------------------------------------------------
//
// Returns the current time
//
//-----------------------------------------------------------------------------

Uxi::TimeVal getCurrentTime()
{
    Uxi::TimeVal tv;
    struct timeval value;

    gettimeofday(&value, NULL);
    tv.seconds  = value.tv_sec;
    tv.uSeconds = value.tv_usec;

    return tv;
}

//-----------------------------------------------------------------------------
//
// Return the singleton publisher instance
//
//-----------------------------------------------------------------------------

Uipc::Servant *getProgramEventsPublisher()
{
    return ProgramEventsPublisherImpl::instance();
}

}
}


//-----------------------------------------------------------------------------
//
// Creates the singleton publisher instance
//
//-----------------------------------------------------------------------------

Uxi::ProgramEventsPublisherImpl *Uxi::ProgramEventsPublisherImpl::instance()
{
    static Uxi::ProgramEventsPublisherImpl *publisher = new Uxi::ProgramEventsPublisherImpl();

    return publisher;
}


//-----------------------------------------------------------------------------
//
// Remember who has subscribed for each event type.
//
//-----------------------------------------------------------------------------

void Uxi::ProgramEventsPublisherImpl::subscribe(Uxi::ProgramEventType type,
                                                const ProgramEventsCallback &subscriber)
{
    lock_guard<mutex> lock(mtx);

    callbacks_list_type &callbacks = subscribers[(int)type];
    callbacks.insert(subscriber);
}


//-----------------------------------------------------------------------------
//
// After this function, the subscriber will no longer get called back for
// the specified event.
//
//-----------------------------------------------------------------------------

void Uxi::ProgramEventsPublisherImpl::unsubscribe(Uxi::ProgramEventType type,
                                                  const ProgramEventsCallback &subscriber)
{
    lock_guard<mutex> lock(mtx);

    callbacks_list_type &callbacks = subscribers[(int)type];
    callbacks.erase(subscriber);
}


//-----------------------------------------------------------------------------
//
// Do we have any subscribers for this event?
//
//-----------------------------------------------------------------------------

bool Uxi::ProgramEventsPublisherImpl::isSubscribed(Uxi::ProgramEventType type)
{
    lock_guard<mutex> lock(mtx);

    return !subscribers[(int)type].empty();
}

