//////////////////////////////////////////////////////////////////////
//             Copyright 1997-2007, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_server.cxx  --  
// 
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   2007-05-18  M.Holman    - Fix select/signal race in server loop
//   02-10-29  yux     Make it usable in MT applications
//   00-03-09  jhj     LTXun09436: Added ability to delete a callback.
//   00-01-27  jhj     LTXun07690: Added ability to disconnect a socket.
//   99-12-15  jhj     LTXun07690: Changed MTP_Server_ServerLoop() to handle
//                     waiting for multiple services.
//   99-12-01  jhj     LTXun07690: Upgrade to handle Unix or internet sockets.
//
//////////////////////////////////////////////////////////////////////

#include <signal.h>
#include <unistd.h>
#include <errno.h>
#include <assert.h>

#include "mtplib/mtp_client.hxx"
#include "mtplib/mtp_dsp_server_dispatch.hxx"
#include "mtplib/mtp_sock_ipc_server.hxx"

#include "thread_exception.hxx"
#include <sstream>
#include <execinfo.h>
#include "LockFd.h"
#include "BacktraceSupport.h"

#define GCC_VERSION (__GNUC__ * 10000 \
                    + __GNUC_MINOR__ * 100 \
                    + __GNUC_PATCHLEVEL__)
// GCC4.4 has cstdatomic, I know at least 4.7 should have <atomic>
#if GCC_VERSION > 40600
#include <atomic>
#else
#include <cstdatomic>
#endif
extern void recordSelectFd(int size, const fd_set *fdset);

void (*onExceptionCallback)(std::exception *exception) = 0;

//this is the default loop condition, when NULL is passed in, this one is used
//make it static because only mtp_server is supposed to deal with it
static int
MTP_Server_DefaultLoopCondition (int return_status)
{
    return return_status;
}

//note: ext_socket tells if the socket is created from outside of mtp_server loop
//if so when this function is called to delete the handler, the socket is self will
//not be deleted. Note the 'ext_socket' for CommandDispatch default is 'FALSE'
void
MTP_Server_RegisterSocket(LTXService service,
                          SOCK_IPC* the_socket,
                          mtp_callback callback,
                          boolean is_server,
			  boolean ext_socket)
{
    if ((the_socket != NULL)
        && (service < NUM_LTX_SERVICES)
        && (service >= FIRST_LTX_SERVICE))
    {
        if (is_server)
        {
            DspMsgServer *newSockServer = new DspMsgServer(service,the_socket,callback);
            if (!newSockServer->OK())
                delete newSockServer;
            else if (ext_socket)
                newSockServer->set_ext_socket(ext_socket);
        }
        else
        {
            DspMsgDispatch *newSockDisp = new DspMsgDispatch(service,the_socket,callback);
            if (!newSockDisp->OK())
                delete newSockDisp;
            else if (ext_socket)
                newSockDisp->set_ext_socket(ext_socket);
        }
    }
}

void
MTP_Server_DeleteSocket (SOCK_IPC* the_socket)
{
    if (the_socket != NULL)
    {
        int sid = the_socket->sid();
        CommandDispatch* handler = CommandDispatch::GetHandler(sid);
        //check dispatcher and try lock service in order to delete it
        if (handler)
        {
            //sanity check
            if (handler->IsStreamDispatch())
            {
                fprintf(stderr, "Process (%d): Programming error: the handler for sid %d is not registered with "
                          "a socket, it is a stream!\n", getpid(), sid);
                return;
            }
            //only the owner can delete the socket
            //LTXService service = handler->GetService();
            else
            {
                //non-stream handler, delete the handler, if delete the socket or not is handled internally in the
                //destructors, if the socket is an 'ext_socket', we don't delete the socket itself
                delete handler;
            }
        }
        else
        {
            //programming error
            //fatal error (programming error? listen on a socket which has no handler
            //fprintf(stderr, "Process(%d), %s(%d): Try to delete socket %d and I have no handler for it\n",
            //        getpid(), __FILE__, __LINE__, sid);
            //fprintf(stderr, "If you see this message, it's a programming error ... very bad!\n");
        }
            
    } // end if
}

void
MTP_Server_RegisterSocket(LTXService service,
                          SOCK_IPC* the_socket,
                          mtp_sock_ipc_callback callback,
                          boolean is_server)
{
    if ((the_socket != NULL)
        && (service < NUM_LTX_SERVICES)
        && (service >= FIRST_LTX_SERVICE))
    {
        if (is_server)
        {
            SockIpcServer *newSockIpcServer = new SockIpcServer(service,the_socket,callback);
            if (!newSockIpcServer->OK())
                delete newSockIpcServer;
        }
        else
        {
            SockIpcDispatch *newSockIpcDisp = new SockIpcDispatch(service,the_socket,callback);
            if (!newSockIpcDisp->OK())
                delete newSockIpcDisp;
        }
    }
}

void
MTP_Server_RegisterCallback (LTXService service, mtp_callback cb)
{

    STS sts;
    SOCK_IPC* the_socket = new SOCK_IPC;
    MTP_Server_RegisterSocket(service,
                              the_socket,
                              cb,
                              TRUE);
}


//overloaded function
SOCK_IPC *
MTP_Server_RegisterCallback (LTXService service, mtp_sock_ipc_callback cb)
{

    STS sts;
    SOCK_IPC* the_socket = new SOCK_IPC;
    MTP_Server_RegisterSocket(service,
                              the_socket,
                              cb,
                              TRUE);
    return the_socket;
}



//global MTP_Server array
//a static array record all the MTP_Server_ServerLoop in all threads in a process
//there should be only one server per thread (or per process if it's not multi-thread)
//initialize the array

static pthread_mutex_t MTP_Servers_mutex = PTHREAD_MUTEX_INITIALIZER;
static int num_MTP_Servers = 0;
static MTP_Server_ServerLoop *MTP_Servers[MAX_NUM_SERVERS];
static pthread_t MTP_Server_tids[MAX_NUM_SERVERS];


//MTP_Server_ServerLoop constructors
MTP_Server_ServerLoop::
MTP_Server_ServerLoop (mtp_loop_condition i_loop_condition,
                       struct timeval *i_timeout)
  : tid(0),
    m_nfds(0),
    loop_condition(i_loop_condition),
    timeout(NULL),
    master_sock(NULL),
    m_onExceptionCallback(NULL)
{
    FD_ZERO(&m_fdset);    
    m_nfds = CommandDispatch::InitFDSet(LTXServiceMask(NO_LTX_SERVICE), m_fdset);

    if (i_timeout)
    {
        timeout  = new struct timeval;
        *timeout = *i_timeout;
    }
    
    //first check if the server for this thread is already created, if yes, don't create it
    if (Get_MTP_Server())
    {
        fprintf(stderr, "Fatal programming error: the MTP_Server_ServerLoop object for \n"
                "this thread (%ld) is already created!", pthread_self());
        delete this;
        return;
    }
    
    tid = pthread_self();
    Add_MTP_Server(this);
}


//find the MTP_Server_ServerLoop object for the calling thread
MTP_Server_ServerLoop* MTP_Server_ServerLoop::
Get_MTP_Server()
{
    MTP_Server_ServerLoop *server = 0;
    pthread_mutex_lock(&MTP_Servers_mutex);

    for (int i = 0; i < num_MTP_Servers; ++i)
    {
	if (MTP_Servers[i] && (MTP_Server_tids[i] == pthread_self()))
	{
	    server = MTP_Servers[i];
	    break;
	}
    }

    pthread_mutex_unlock(&MTP_Servers_mutex);
    return server;
}

//add a server to the array, to be called from the constructor
void MTP_Server_ServerLoop::
Add_MTP_Server(MTP_Server_ServerLoop *server)
{
    pthread_mutex_lock(&MTP_Servers_mutex);

    int i;
    for (i = 0; i < num_MTP_Servers; ++i)
    {
	if (MTP_Servers[i] == 0)
	{
    	    MTP_Servers[i]     = server;
    	    MTP_Server_tids[i] = server->tid;
	    break;
	}
    }

    // If we hit the end of the array, then add a new element.

    if ((i == num_MTP_Servers) && (num_MTP_Servers < MAX_NUM_SERVERS))
    {
    	MTP_Servers[i]     = server;
    	MTP_Server_tids[i] = server->tid;
    	++num_MTP_Servers;
    }

    pthread_mutex_unlock(&MTP_Servers_mutex);
}

//delete a server from the array, to be called from the destructor
void MTP_Server_ServerLoop::
Delete_MTP_Server(MTP_Server_ServerLoop *server)
{
    pthread_mutex_lock(&MTP_Servers_mutex);

    for (int i = 0; i < num_MTP_Servers; ++i)
    {
	if (MTP_Servers[i] == server)
	{
	    MTP_Servers[i]     = 0;
	    MTP_Server_tids[i] = 0;
	}
    }

    pthread_mutex_unlock(&MTP_Servers_mutex);
}

/*
 * Attempts to repair a the fdset if a broken file descriptor appears in it
 */
void MTP_Server_ServerLoop::FixFdSet()
{

  struct timeval no_wait_timeout ;    
  int test_fd, n ;
  fd_set errorTestSet ;

  FD_ZERO(&errorTestSet) ; // start with an empty set
  no_wait_timeout.tv_sec = 0 ;
  no_wait_timeout.tv_usec = 0 ;

  // bad file descriptor in the set 
  for( test_fd = 0 ; test_fd <= m_nfds ; test_fd++ ) {
    if( !FD_ISSET(test_fd, &m_fdset) ) // test to see if it's one we 'own'
      continue ; // continue if not
    // set a 0 timeout to poll the fdset for broken descriptors
    FD_SET(test_fd, &errorTestSet) ; // try this one

    n = select(test_fd+1, &errorTestSet, NULL, NULL, &no_wait_timeout) ;
    if( n < 0 && errno == EBADF ) {
      fprintf(stderr, "00002 Error:   Descriptor %d is bad, handler = %p\n", 
              test_fd, CommandDispatch::GetHandler(test_fd)) ;
      Delete_Fd(test_fd) ;   // delete it from our set
    }
    FD_CLR(test_fd, &errorTestSet) ; 
  }
}

//-----------------------------------------------------------

pthread_t exec_tid = 0;

std::atomic<bool> execThreadStop(false);

void stopExecThread()
{
    execThreadStop = true;
}


void MTP_Server_ServerLoop::
Start_ServerLoop(IPC_MSG& msg, STS& sts, WORD pop_cmd)
{
    int return_status = 0;
    struct timeval tout;
    DispatchStat stat = LOOP_CONT;

    //deal with fds, try if we can lock all
    //note: m_nfds is 1 more than the largest fd set
    for (int i = 0; i < m_nfds; i++)
    {
        if (FD_ISSET(i, &m_fdset))
        {
            CommandDispatch *handler = CommandDispatch::GetHandler(i);
            if (!handler)
            {
                FD_CLR(i, &m_fdset);
                continue;
            }
            if (!handler->TryLockSid())
            {
                FD_CLR(i, &m_fdset);
                continue;                //return;
            }

            //get the lock, check if I'm the owner
            if (handler->GetLockCount() && (handler->GetSidOwner() != pthread_self()))
            {
                handler->UnLockSid();
                FD_CLR(i, &m_fdset);
                continue;
            }
            
            //now I'm the owner, increase the lock count and then release the lock
            if (handler->IncreaseLockCount() == 1) //virgin
                handler->SetSidOwner(pthread_self());

            //set this handler to be in this server loop
            handler->UnLockSid();

        }
    }

	//if we reached here, we got all the file locks

	//set default loop condition
	if (!loop_condition)
		loop_condition = MTP_Server_DefaultLoopCondition;

	do
	{
		try
		{
			//for each loop, we may need to adjust m_nfds in case the biggest fd is cleared
			if (!FD_ISSET(m_nfds-1, &m_fdset))
			{
				int old_m_nfds = m_nfds;
				for (int fi = m_nfds-2; fi >= 0; fi--)
				{
					if (FD_ISSET(fi, &m_fdset))
					{
						m_nfds = fi + 1;
						break;
					}
				}

				//if no fd is set in the set, problem!
				if (old_m_nfds == m_nfds)
				{
					//this is not necessarily an error, this can happen if the process is terminating and all sockets
					//are disconnected so the server loop should just finish
					sts.error(STS_MSG, (TEXT*)"Note: %s %d: all sockets are disconnected in this server loop, return!\n",
							  __FILE__, __LINE__);
					return;
				}
			}

			fd_set tempSet ;
			int temp_nfds, errCnt, exceptFd  ; 
			fd_set errSet ;
			FD_ZERO(&errSet);
			//according to select(3C) man page, a successful return of 'select' call may modify 'timeout',
			//so we should reset it every time.
			// note the the loop_condition routime may change the timeout within this loop so the pointer
			// (and timespec)must be updated each time.
			struct timeval* ptv = NULL;
			const struct timespec* pts = NULL;
			if (timeout)
			{
				tout = *timeout;
				ptv = &tout;
			}
			int nready;

			do
			{
				temp_nfds = m_nfds;	//the member of this object 
				tempSet = m_fdset; //the member of this object

				recordSelectFd(temp_nfds, &tempSet);

				if ((pthread_self() == exec_tid) && (ptv == NULL) && (!timeout))
				{
					nready = 0;
//                    if (timeout == NULL) {
                    // Timeout every second to check the execThreadStop flag

					tout.tv_sec  = 1;
					tout.tv_usec = 0;
					ptv = &tout;

					nready = select(temp_nfds, &tempSet, 0, &errSet, ptv);
					if (execThreadStop)
						return;
//                    }
				}
				else
					nready = select(temp_nfds, &tempSet, 0, &errSet, ptv);

				if ( nready < 0 )
				{ // -1
					assert(errno != EINVAL) ; // core dump us here timeout is bogus or temp_nfds is negative which shoudn't happen
					assert(errno != ENOMEM) ; // shouldn't be running out of memory either

					if ( errno == EINTR )
					{
						break; // expect signal from SRQ
					}
					/*
					 * We attempted to pass a bad socket descriptor in the set 
					 */

					if ( errno == EBADF )
					{
						FixFdSet() ; // attempt to fix the FdSet
						continue ;
					}
				}
				errCnt = 0 ;
				for ( exceptFd = 0 ; exceptFd <= temp_nfds ; exceptFd++ )
				{
					// test to see if any of these have exceptions on them, if so
					// kick them to the curb, probably means connection has been
					// broken anyway and we shouldn't be listen for them any more.
					// however according to Unix Network Programming, the only
					// likely cause os 'out of band data' and that errors occur
					// on the write side.  IF we get to a major re-write of this,
					// we should endevor to tighten it up considerably.  
					if ( FD_ISSET(exceptFd, &errSet) )
					{
						errCnt += 1 ;
						Delete_Fd(exceptFd) ;
					}
				}
				if ( errCnt > 0 )
					continue; // try again after having cleaned up our bad sockets
			} while ( nready < 0 );

			if (nready > 0)
			{
				// loop through all sids (up to the maxfd) and check to see which
				// ones have work waiting form them. Note that the only ones that
				// can possibly have work are ones that have callbacks registered
				// for them.
				//
				// Possible performance improvement would be to keep an indirect
				// list for only those services that get callbacks registered for
				// them and loop through that list instead of all of them.

				for (int sid = 0; sid < temp_nfds; ++sid)
				{
					if (FD_ISSET (sid, &tempSet) != 0)
					{
						// Although the previous select said there was something
						// to read on the sid fd, perhaps another thread already
						// read it. So lock the fd and check again to confirm.

						LockFd lock(sid);
						fd_set confirmSet;
						struct timeval poll = {0, 0};

						FD_ZERO(&confirmSet);
						FD_SET(sid, &confirmSet);
						if (select(temp_nfds, &confirmSet, 0, 0, &poll) != 1)
							continue;

						if (FD_ISSET(sid, &confirmSet) == 0)
							continue;

						//move this inside so it's only called when the fd is set
						CommandDispatch* handler = CommandDispatch::GetHandler(sid);
						if (handler != NULL)
						{
							if (handler->GetSid() != sid) //sanity check make sure sid match
							{
								fprintf(stderr, "Fatal error: Process %d: %s(%d): the CommandDispatch\n"
										"handler for socket %d is corrupted!!!\n",
										getpid(), __FILE__, __LINE__, sid);
							}
							//also check if this handler belongs to another thread, this special case
							//can happen in evtc where evtc main thread is a client of evtc execution thread
							else if (!handler->GetLockCount() || (handler->GetSidOwner() != pthread_self()))
							{
								//clear the sid from the select loop
								FD_CLR(sid, &m_fdset);                            
							}
							else if ((stat = handler->Dispatch(msg,
															   pop_cmd,
															   return_status,
															   m_fdset,	//pass reference of member of this object
															   m_nfds, //pass reference of member of this object
															   sts)) != LOOP_CONT)
							{
								if (stat == REPLY_RCVD && master_sock && master_sock->sid() == sid)
									return;	//expected reply received on the master socket
								else if (stat == DELETE_DISP)
								{
									//if delete the master socket, return to break loop
									boolean ret = FALSE; //local boolean
									if (master_sock && master_sock->sid() == sid)
										ret = TRUE;	//indicate return
									//can not delete this earlier because handler may use 'master_sock'
									if (handler->IsDspMsgDispatch())
									{
										//note: the same service can have several client here, do we can not just call
										//MTP_Client::Disconnect, this is called only if this process use the service as a client
										//we need a little bit more intelligent here, we need to call MTP_Client::Disconnect in case
										//we are a client to a service, that means the other side server is gone, so we need to call
										//MTP_Client::Disconnect to delete the socket, otherwise the next time MTP_Client::GetSocket
										//on the service will return a deleted SOCK_IPC
										if (MTP_Client::Connection(handler->GetService()) &&
											(handler->GetSid() == MTP_Client::Connection(handler->GetService())->sid())) //note: this is necessary
											MTP_Client::Disconnect (handler->GetService());
										else
											delete handler;
									}
									else if (handler->IsSockIpcDispatch())
									{
										delete handler;
									}
									else
										delete handler;	//delete the handler for this dispatch

									if (ret)
										return;	//if master socket handler is deleted, stop the loop
								}
								//all other cases as well as the cases above that didn't return continue like normal
								break;
							}
							else
							{
								//every time we processed an active socket, has to go back to do a new select,
								//otherwise it will leads to a very intermittent problem in socket read - yux 11/25/2003
								break; //re-do select on every success read
							}
						}
						else
						{
							//no handler for a socket - programming error ?
							fprintf(stderr, "Process %d: %s(%d): No handler for socket %d\n"
									"If you see this message, it's a programming error ... very bad!\n",
									getpid(), __FILE__, __LINE__, sid);
						}
					} // FD_ISSET
				}
			} // nready > 0
		}
        catch (LTXC::Exception::ResetExecution& )
        {
            // silently handle a reset
            return_status = 0;
		}
		catch (std::exception &exception) {
            if (m_onExceptionCallback)             // local exception handler
                m_onExceptionCallback(&exception);
			else if (onExceptionCallback)          // global exception handler
				onExceptionCallback(&exception);
			return_status = 0;
		}
		catch (...) {
			if (m_onExceptionCallback)             // local exception handler
                m_onExceptionCallback(0);
			else if (onExceptionCallback)          // global exception handler
				onExceptionCallback(0);
			return_status = 0;
		}
		LTXC::Cosmos::BaseException::clearException();
	} while (loop_condition (return_status) == 0);
}

MTP_Server_ServerLoop::
MTP_Server_ServerLoop(LTXServiceMask services,
                      mtp_loop_condition i_loop_condition,
                      struct timeval *i_timeout)
  : tid(0),
    m_nfds(0),
    loop_condition(i_loop_condition),
    timeout(NULL),
    master_sock(NULL)
{
    if (i_timeout)
    {
        timeout  = new struct timeval;
        *timeout = *i_timeout;
    }
       
    m_nfds = CommandDispatch::InitFDSet(services, m_fdset);
    //first check if the server for this thread is already created, if yes, don't create it
    if (Get_MTP_Server())
    {
        fprintf(stderr, "Fatal programming error: the MTP_Server_ServerLoop object for \n"
                "this thread (%ld) is already created!", pthread_self());
        delete this;

        return;
    }
        tid = pthread_self();
        Add_MTP_Server(this);
}


MTP_Server_ServerLoop::
MTP_Server_ServerLoop(int fd,
                      mtp_loop_condition i_loop_condition,
                      struct timeval *i_timeout)
  : tid(0),
    m_nfds(fd+1),
    loop_condition(i_loop_condition),
    timeout(NULL),
    master_sock(NULL)
{
    FD_ZERO(&m_fdset);
    FD_SET (fd, &m_fdset);

    if (i_timeout)
    {
        timeout  = new struct timeval;
        *timeout = *i_timeout;
    }
       
    //first check if the server for this thread is already created, if yes, don't create it
    if (Get_MTP_Server())
    {
        fprintf(stderr, "Fatal programming error: the MTP_Server_ServerLoop object for \n"
                "this thread (%ld) is already created!", pthread_self());
        delete this;
        return;
    }
        tid = pthread_self();
        Add_MTP_Server(this);
}


//delete a particular fd from the service loop, no actual example yet
void MTP_Server_ServerLoop::
Delete_Fd (int fd)
{
    if (FD_ISSET(fd, &m_fdset))
        FD_CLR(fd, &m_fdset);

    if (fd >= (m_nfds - 1))
    {
        for (int i = fd - 1; i >= 0; i--)
        {
            if (FD_ISSET(i, &m_fdset))
            {
                m_nfds = i + 1;
                break; //found the largest one
            }
        }
    }
}


//destructor - release services
MTP_Server_ServerLoop::
~MTP_Server_ServerLoop()
{
    //delete this object from the array
    Delete_MTP_Server(this);
    
    //decrease the lock count for all the fds
    for (int i = 0; i < m_nfds; i++)
    {
        if (FD_ISSET(i, &m_fdset))
        {
            CommandDispatch *handler = CommandDispatch::GetHandler(i);
            if (handler)
            {
                if (!handler->TryLockSid())
                {
                    fprintf(stderr, "Process %d: %s, %d: Fatal programming error: trying to close listen on a socket %d that\n"
                            "is about to be closed by thread %ld\n", getpid(),
                            __FILE__, __LINE__,
                            i, handler->GetSidOwner());
                    continue;
                }

                //if this handler has no owner, i.e. the server loop is never started, don't do anything
                if (!handler->GetSidOwner())
                {
                    handler->UnLockSid();
                    continue;
                }
                
                //got the lock, check if I'm the owner
                if (handler->GetSidOwner() != pthread_self())
                {
                    fprintf(stderr, "Process %d: %s, %d: Fatal programming error: trying to close listen on a socket %d that\n"
                            "is listened on thread %ld\n", getpid(),
                            __FILE__, __LINE__,
                            i, handler->GetSidOwner());
                    handler->UnLockSid();
                    continue;
                }

                //we are the owner, decrease the count
                if (handler->DecreaseLockCount() == 0) //if becomes 0, completely release the lock
                    handler->SetSidOwner(0); //release ownership
                handler->UnLockSid();
            }

        }
    }

    if (timeout)
        delete timeout;
}


void MTP_Server_ServerLoop::Set_Timeout(struct timeval *tout)
{
    if (tout)
    {
        if (!timeout)
            timeout = new struct timeval;
        *timeout    = *tout;
    }
    else
    {
        if (timeout)
            delete timeout;
        timeout = NULL;         
    }
}

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
using LTXC::Exception::CaughtSignal;

namespace {
	std::string buildSigMsg(int sig) {
		if (sig == SIGFPE)
			return "An erroneous arithmetic operation has occurred.";

		if (sig == SIGSEGV)
			return "An invalid memory reference (segmentation violation) has occurred.";

		std::stringstream detail;
		detail<<"An unknown signal has occurred SIG["<<sig<<"]";
		return detail.str();
	}
}

CaughtSignal::CaughtSignal(int sig):
	ResetExecution(true, buildSigMsg(sig), "", "CaughtSignal", "",0), traceLen(0),
    demangledUserStack("")
{
	traceLen = backtrace(traceBuffer, maxTrace);
}

/**
 * If we're in the exec thread, check if the exception was possibly caused by user code
 */
CaughtSignal::CaughtSignal(int sig, bool execThread):
	ResetExecution(true, buildSigMsg(sig), "", "CaughtSignal", "",0), traceLen(0),
    demangledUserStack("")
{
	traceLen = backtrace(traceBuffer, maxTrace);
    // if we are in the execThread, check for possible user code issue
    if (execThread)
        CheckForUserLibError();
}

/**
 * In U1709, CaughtSignal is thrown in mtp_lib (used all over) and we don't have
 * access to the exec thread id there. So, we defer checking for User Lib error.
 * In U1909 signal handlers, this can be handled with the constructor above most typically.
 */
void CaughtSignal::CheckForUserLibError()
{
    const size_t LINE_LEN = 256; // Max characters per line in the backtrace
    const size_t BUFFER_SIZE = maxTrace * (LINE_LEN+2); // For extra lines

    char buffer[BUFFER_SIZE];
    bool inUserCode = false;
    
    // get the backtrace and whether it is in user code
    LTXC::BacktraceSupport::process_backtrace(buffer, traceBuffer, traceLen, LINE_LEN, maxTrace, 2, false, inUserCode);

    // possibly a user error, turn off internal and set some details
    if (inUserCode)
    {
        setInternal(false);  // don't want the internal heading since it MIGHT not be
        std::stringstream details; 
        details << "\nPartial stack details:\n";
        details << buffer;
        details << "\n";
        appendDetail(details.str(), true);
        demangledUserStack = buffer;
    }
}

CaughtSignal::CaughtSignal(const CaughtSignal &rhs):
	ResetExecution(rhs), traceLen(rhs.traceLen)
{
	memcpy(traceBuffer, rhs.traceBuffer, (traceLen*sizeof(void*)));
}

void CaughtSignal::DumpStackTrace(int fd) const
{

    if (!demangledUserStack.empty())
    {
        write(fd, "Partial stack details:\n", 23);
        write(fd, demangledUserStack.c_str(), demangledUserStack.length());
        write(fd, "\n\nFull stack details:\n", 22);
    }
	backtrace_symbols_fd(traceBuffer, traceLen, fd);
}
