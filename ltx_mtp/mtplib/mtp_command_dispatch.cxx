//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_command_dispatch.cxx  --  
//
// Added stuff to record which thread has which service served - ideally
// we should use Pthread lock primitives to protect each fd, but doing that
// will bring too much overhead. We'll use a lock per service and the rule
// is that no two threads should be serving the same service at the same time.
// this library is used by both EvTC (which is MT) and other non-MT apps,
// - yux 10/29/2002
//////////////////////////////////////////////////////////////////////
#include <unistd.h>
#include <mtplib/mtp_command_dispatch.hxx>
#include <mutex>

using namespace std;

CommandDispatch* CommandDispatch::Handler[FD_SETSIZE];
fd_set           CommandDispatch::fdSet[NUM_LTX_SERVICES];
int              CommandDispatch::maxfd[NUM_LTX_SERVICES];
pthread_mutex_t  CommandDispatch::ServiceLocks[NUM_LTX_SERVICES]; //global - will be properly initialized
pthread_t        CommandDispatch::Threads[NUM_LTX_SERVICES];
pthread_mutex_t  CommandDispatch::fdSetLocks[NUM_LTX_SERVICES];

mutex mtp_mutex;

const char*
MTP_GetTesterName()
{
    static const char* tester_name = NULL;

    if (tester_name == NULL)
        tester_name = getenv("LTX_TESTER");
    return tester_name;
}

CommandDispatch::
CommandDispatch()
  : Service(NO_LTX_SERVICE),
    Sid(0),
    Backlog(0),
    ext_socket(FALSE),
    Thread((pthread_t)0),
    LockCount(0),
    Error(FALSE)
{
    pthread_mutex_init(&SidLock, NULL);
}

CommandDispatch::
~CommandDispatch()
{
#if OLD_DEBUG
    fprintf(stderr,
            "%s %d: ENTER CommandDispatch::~CommandDispatch(service=%d, sid=%d)\n",
            __FILE__, __LINE__, Service, Sid);
#endif
    if (FD_ISSET(Sid, &fdSet[0])) //do it only if this dispatch is ever registered successfully
    {
        Handler[Sid] = NULL;
        FD_CLR(Sid,&fdSet[0]);
        FD_CLR(Sid,&fdSet[Service]);
        Sid = 0;
    }
    Thread = (pthread_t)0;
    LockCount = 0;
    pthread_mutex_destroy(&SidLock);
}

void CommandDispatch::
Register(LTXService service, int sid, int backlog)
{
	lock_guard<mutex> lock(mtp_mutex);

#if OLD_DEBUG
    fprintf(stderr,
            "%s %d: ENTER CommandDispatch::Register(%d, %d, %d)\n",
            __FILE__, __LINE__, service, sid, backlog);
#endif
    //make sure service is a valid service
    if (service <= NO_LTX_SERVICE || service >= NUM_LTX_SERVICES)
    {
        fprintf(stderr, "Error: service %d is not a valid service!\n", service);
        Error = TRUE; //set error flag
        return;
    }

    Service = service;
    Sid = sid;
    Backlog = backlog;
    //note: the same service/socket may be registered more than one time (e.g. call MTP_Client::GetSocket first
    //and then call MTP_Client::RegisterCallback on the same service), this is usually a bad programming practice
    //and should be avoid, give warning - yux 11/15/2002
    if (Handler[Sid])
    {
        fprintf(stderr, "Error:Process (%d), %s(%d): the same socket for the same service is registed twice!\n", getpid(), __FILE__, __LINE__);
        //there's a problem here: if I delete Handler[sid], it will delete the socket that has fd as sid, which
        //shares the same sid as this socket; but if I don't delete it, there's a memory leak
        delete Handler[Sid];
    }
    Handler[Sid] = this;
    //when register a service, also always register fdSet[0], which is LTX_NO_SERVICE
    FD_SET (Sid, &fdSet[0]);
    FD_SET (Sid, &fdSet[Service]);
    //need protection here in case two threads reach here at the same time
    //if this is server, it already has the lock, so no need to lock; if it's
    //a client dispatch, how do I do it?
    pthread_mutex_lock(&fdSetLocks[0]);
    maxfd[0] = LTX_MAX (maxfd[0], Sid + 1);
    pthread_mutex_unlock(&fdSetLocks[0]);
    pthread_mutex_lock(&fdSetLocks[Service]);
    maxfd[Service] = LTX_MAX (maxfd[Service], Sid + 1);
    pthread_mutex_unlock(&fdSetLocks[Service]);
    // Add in one to the sid so that we don't have to add one every time we
    // want to use maxfd.
    //if this object is a server, make it listen for client connections
    if (IsServer())
        listen (Sid, backlog);
        
}


int CommandDispatch::
InitFDSet(LTXServiceMask services, fd_set& tempSet)
    //
    //      merge the fdSet for each of the specified services
    //      (there are faster, but less portable, ways to do this)
    //      this is optimized for the common case (one service)
    //
{
	lock_guard<mutex> lock(mtp_mutex);

    FD_ZERO (&tempSet);
    int nfds = 0;
    //note: ideally, we need a lock for each fd in MT application to prevent programming error
    //where two (or more) threads may use the same socket at the same time. When properly designed
    //this won't be an issue. So keep that in mind - yux
    for (int i=NO_LTX_SERVICE; i < NUM_LTX_SERVICES; i++)
    {
        if (services[(LTXService)i])
        {
            if (nfds == 0)
            {
                memcpy (&tempSet, &CommandDispatch::GetFDSet((LTXService)i), sizeof(fd_set));
            }
            else
            {
                for (int j=0; j < CommandDispatch::GetMaxFD((LTXService)i); j++)
                {
                    if (FD_ISSET(j, &CommandDispatch::GetFDSet((LTXService)i)))
                        FD_SET (j, &tempSet);
                } // end for
            } // end if
            nfds = LTX_MAX (nfds, CommandDispatch::GetMaxFD((LTXService)i));

            //if NO_LTX_SERVICE is selected, no need to check other services, NO_LTX_SERVICE means all services
            //registered
            if (i == NO_LTX_SERVICE)
                break;
        } // end if
    } // end for
    return nfds;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

