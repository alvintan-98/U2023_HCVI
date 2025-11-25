//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// mtp_client.hxx  --  
// 
//   Revision History:
//   ~~~~~~~~~~~~~~~~~
//   99-12-15  jhj     LTXun07690: Added Connection() method to check for an
//                     existing connection.
//
//   03-01-07  yux     Changed RegisterCallback to return BOOL (if it's successful)
//////////////////////////////////////////////////////////////////////
#ifndef MTP_CLIENT_HXX
#define MTP_CLIENT_HXX

#include <include/sock_ipc.hxx>
#include <X11/Intrinsic.h>
#include <mtplib/mtp_server.hxx>

#include <evxa/EVX_Types.hxx>

class MTP_Client
{
  public:
    static SOCK_IPC* GetSocket(LTXService which, STS &sts);
    static MT_SOCK_IPC* GetSocket(MT_SOCK_IPC *sock_ptr, LTXService which, STS &sts);
    static SOCK_IPC* Connection(LTXService which) { return GetSessionSocket( which ); }
    static void Disconnect(LTXService which);
    static void SetContext(XtAppContext context);
    static BOOL RegisterCallback(LTXService, mtp_callback, STS &sts);

    // 0 for evtc and 1 for utlrt -1 for no session yet.
    static void SetSessionType( EVX_SESSION_TYPE type );
    static EVX_SESSION_TYPE  GetSessionType();

    MTP_Client() {}
    ~MTP_Client() {}
  private:
    static SOCK_IPC* service[NUM_LTX_SERVICES];
    static SOCK_IPC* UTLservice[NUM_LTX_SERVICES];
    static SOCK_IPC* EVservice[NUM_LTX_SERVICES];
    static mtp_callback callback[NUM_LTX_SERVICES];
    static XtAppContext Context;
    static EVX_SESSION_TYPE envSessionType; // 0 evtc (CAD), 1 utlrt (UTL) -1 for no_session
    // this function will return a socket container for the correct current session
    static SOCK_IPC* GetSessionSocket( LTXService which );
    static void      SetSessionSocket( LTXService which, SOCK_IPC* socket );

    MTP_Client(const MTP_Client&);
    const MTP_Client& operator=(const MTP_Client&);
    
};

//this function just returns a client socket connection to a server that is serving the service
SOCK_IPC* mtp_get_socket(LTXService which, STS &sts);

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

