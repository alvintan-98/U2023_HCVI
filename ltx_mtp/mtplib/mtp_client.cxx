//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_client.cxx  --  
//
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   00-01-27  jhj     LTXun07690: Added ability to disconnect a socket.
// 
//////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include <mtplib/mtp_client.hxx>
#include <mutex>

std::mutex mtx;

SOCK_IPC* MTP_Client::service[NUM_LTX_SERVICES];
SOCK_IPC* MTP_Client::UTLservice[NUM_LTX_SERVICES];
SOCK_IPC* MTP_Client::EVservice[NUM_LTX_SERVICES];

mtp_callback MTP_Client::callback[NUM_LTX_SERVICES];
XtAppContext MTP_Client::Context = NULL;
EVX_SESSION_TYPE MTP_Client::envSessionType = EVX_NO_SESSION_TYPE; // 0 for evtc, 1 for utlrt -1 for none

void MTP_Client::SetSessionType( EVX_SESSION_TYPE type )
{
    if (type == EVX_NO_SESSION_TYPE)
        envSessionType = type;
    else
        envSessionType = ( type ? EVX_UNISON_SESSION_TYPE : 
                           EVX_NO_SESSION_TYPE

                           );
}

EVX_SESSION_TYPE  MTP_Client::GetSessionType()
{
    std::unique_lock<std::mutex> mtx;
    return envSessionType;
}

int MTP_ClientCallback(IPC_MSG&)
{
    return 0;
}

//in case a client needs to make sure it connects to the server, it can use the return
//result here and call this function in a while loop
BOOL MTP_Client::
RegisterCallback(LTXService which, mtp_callback the_callback, STS &sts)
{
    callback[which] = the_callback;
    SOCK_IPC* socket = GetSessionSocket( which );
    if( socket == NULL )
        return ((GetSocket(which,sts) != NULL) ? TRUE : FALSE);
    else
    {
        MTP_Server_RegisterSocket(which,
                                  socket,
                                  the_callback,
                                  FALSE);
        return TRUE;
    }
}

//note: this function is designed to be used by a process that will use mtp_server
//to handle socket event in a loop, this is the client side of a service and it should
//called before the caller goes into server loop. If you only need a socket connection
//to a service to be used locally, you can still use this function but with caution, especially
//in a multi-thread application, make sure a thread won't call this function with a service
//another thread is serving - yux 02/14/2003
SOCK_IPC* MTP_Client::
GetSocket(LTXService which, STS &sts)
{
    SOCK_IPC* socket = GetSessionSocket( which );
    if ( socket == NULL)
    {
        const char* tester_name = MTP_GetTesterName();
        if (tester_name == NULL)
            return NULL;

        socket = new MT_SOCK_IPC;
        SetSessionSocket( which, socket );
        socket->setup ((char*)tester_name, which, sts);
        
        if (sts.ok() == FALSE)
        {
            //fprintf(stderr, "%s %d: STS is not OK!!!!\n",__FILE__,__LINE__);
            delete socket;
            SetSessionSocket( which, NULL );
            socket = NULL;
        }
        else // register the client with the proper server so that the server's
            // select statement can deal with disconnecting the client socket at 
            // theproper time.
        {
            if (Context != NULL)
            {
#if !defined(LINUX_TARGET)
                (void)XtAppAddInput(Context, socket->sid(),
                                    (XtPointer)XtInputReadMask, 
                                    MTP_Client::XServerCallback,
                                    socket);
#endif
            }
            else
            {
                mtp_callback the_callback = callback[which];
                if (the_callback == NULL)
                    the_callback = MTP_ClientCallback;

                //we shouldn't register the socket into server loop if the callback
                //is the default one (i.e. MTP_ClientCallback, which does nothing but
                //just return, since it does not read anything, we don't expect the other
                //side to send anything, so no need to register it)

                //note: this will cause problem in a MT application, if the client service
                //is registered, it will be hard to know which thread should serve the
                //socket
                //if (the_callback != MTP_ClientCallback)
                MTP_Server_RegisterSocket(which,
                                          socket,
                                          the_callback,
                                          FALSE);
            }
        }
    }
    return socket;
}

MT_SOCK_IPC* MTP_Client::
GetSocket(MT_SOCK_IPC *sock_ptr, LTXService which, STS &sts)
{
    SOCK_IPC* socket = GetSessionSocket( which );
    if (socket == NULL)
    {
        const char* tester_name = MTP_GetTesterName();
        if (tester_name == NULL)
            return NULL;

        socket = sock_ptr;
        SetSessionSocket( which, sock_ptr );
        socket->setup( (char*)tester_name, which, sts );

        if (sts.ok() == FALSE)
        {
            delete socket;
            SetSessionSocket( which, NULL );
            socket = NULL;
        }
        else // register the client with the proper server so that the server's
            // select statement can deal with disconnecting the client socket at 
            // theproper time.
        {
            if (Context != NULL)
            {
#if !defined(LINUX_TARGET)
                (void)XtAppAddInput(Context, socket->sid(),
                                    (XtPointer)XtInputReadMask, 
                                    MTP_Client::XServerCallback,
                                    //                                    service[which]);
                                    socket);
#endif
            }
            else
            {
                mtp_callback the_callback = callback[which];
                if (the_callback == NULL)
                    the_callback = MTP_ClientCallback;

                //we shouldn't register the socket into server loop if the callback
                //is the default one (i.e. MTP_ClientCallback, which does nothing but
                //just return, since it does not read anything, we don't expect the other
                //side to send anything, so no need to register it)

                //note: this will cause problem in a MT application, if the client service
                //is registered, it will be hard to know which thread should serve the
                //socket
                //if (the_callback != MTP_ClientCallback)
                MTP_Server_RegisterSocket(which,
                                          //                                          service[which],
                                          socket,
                                          the_callback,
                                          FALSE);
            }
        }
    }
    return (MT_SOCK_IPC *)socket;
}


//this function looks like the above one, but it's sole purpose is to create a client
//socket connection to a server that is serving the service, it is designed to be used
//locally (not as part of mtp_server loop)
//to minimize the number of socket connection to a server, this function use already connected
//client socket from MTP_Client, otherwise it maintains it's own local sock_ipc array
static SOCK_IPC *ipcs[NUM_LTX_SERVICES]; //all ipcs for all services
static SOCK_IPC* UTLipcs[NUM_LTX_SERVICES];
static SOCK_IPC* EVipcs[NUM_LTX_SERVICES];

SOCK_IPC* GetSessionSocket( LTXService which )
{
    if(( which <= 0 ) || ( NUM_LTX_SERVICES <= which ))
        return NULL;

    switch( which )
    {
      case eEvxio:
      case eEvxioNicif:
      case eDlogNicif:
      case eNicif:
      case eTc:
      case eTcif:
      case eTm:
      case eEv_execOT_1:
      case eEvexecout:
      case eNicmond:
      case uipcExecThread:
        if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE)
            return( ipcs[which] );
        else if( MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE)
            return( UTLipcs[which] );
        else
            return( EVipcs[which] );
      default:
        return ipcs[which];
    }
    return NULL;
}

void SetSessionSocket( LTXService which, SOCK_IPC* socket )
{
    if(( which <= 0 ) || ( NUM_LTX_SERVICES <= which ))
        return;

    switch( which )
    {
      case eEvxio:
      case eEvxioNicif:
      case eDlogNicif:
      case eNicif:
      case eTc:
      case eTcif:
      case eTm:
      case eEv_execOT_1:
      case eEvexecout:
      case eNicmond:
      case uipcExecThread:
        if (MTP_Client::GetSessionType() == EVX_NO_SESSION_TYPE)
            ipcs[which] = socket;
        else if( MTP_Client::GetSessionType() == EVX_UNISON_SESSION_TYPE )
            UTLipcs[which] = socket;
        else
            EVipcs[which] = socket;
        return;
      default:
        ipcs[which] = socket;
        return;
    }
}

SOCK_IPC* mtp_get_socket(LTXService which, STS &sts)
{
    SOCK_IPC* socket = GetSessionSocket( which );

    //first check if MTP_Client::GetSocket is already called on the service
    if (MTP_Client::Connection(which))
        return MTP_Client::Connection(which);
    else if( socket )
        return socket;
    
    const char* tester_name = MTP_GetTesterName();
    if (tester_name == NULL)
    {
        sts.error("Can't get tester name!");
        return NULL;
    }

    socket = new SOCK_IPC;
    SetSessionSocket( which, socket );
    socket->setup( (char*)tester_name, which, sts );
        
    if (sts.ok() == FALSE)
    {
        delete socket;
        socket = NULL;
        SetSessionSocket( which, NULL );
    }
    return socket;
}


void MTP_Client::
Disconnect(LTXService which)
{
    SOCK_IPC* socket = GetSessionSocket( which );
    if (socket) {
        if (Context == NULL)
            MTP_Server_DeleteSocket (socket);
        else
            delete socket;
        SetSessionSocket( which, NULL );
    } // end if
}

void MTP_Client::
SetContext(XtAppContext context)
{
    Context = context;
}


SOCK_IPC* MTP_Client::GetSessionSocket( LTXService which )
{
    if(( which <= 0 ) || ( NUM_LTX_SERVICES <= which ))
        return NULL;

    switch( which )
    {
      case eEvxio:
      case eEvxioNicif:
      case eDlogNicif:
      case eNicif:
      case eTc:
      case eTcif:
      case eTm:
      case eEv_execOT_1:
      case eEvexecout:
      case eNicmond:
      case uipcExecThread:
        if (envSessionType == EVX_NO_SESSION_TYPE)
            return( service[which] );
        else if( envSessionType == EVX_UNISON_SESSION_TYPE)
            return( UTLservice[which] );
        else
            return( EVservice[which] );
      default:
        return service[which];
    }
    return NULL;
}

void MTP_Client::SetSessionSocket( LTXService which, SOCK_IPC* socket )
{
    if(( which <= 0 ) || ( NUM_LTX_SERVICES <= which ))
        return;

    switch( which )
    {
      case eEvxio:
      case eEvxioNicif:
      case eDlogNicif:
      case eNicif:
      case eTc:
      case eTcif:
      case eTm:
      case eEv_execOT_1:
      case eEvexecout:
      case eNicmond:
      case uipcExecThread:
        if (envSessionType == EVX_NO_SESSION_TYPE)
            service[which] = socket;
        else if( envSessionType == EVX_UNISON_SESSION_TYPE)
            UTLservice[which] = socket;
        else
            EVservice[which] = socket;
        return;
      default:
        service[which] = socket;
        return;
    }
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

