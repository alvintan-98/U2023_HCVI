//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// evxio.hxx  --  header file for the evx_io nic process
//
// HISTORY:
//   yymmdd    name   description
//   --------------------------------------------------------------
//   99-12-15  alam   Modified DFLT_DV_STRM_LIST to contain STDIN
//   98-11-03  rst    Adding pid so that optool can get the process id.
//
//////////////////////////////////////////////////////////////////////
#ifndef EVXIO_HXX
#define EVXIO_HXX

#ifndef EVX_STREAMS_HXX
#include "evxa/EVX_Streams.hxx"
// stream bit defs, MAX_CLIENT_NAME, and CONN_MSG moved here for public viewing
#endif
#ifndef SOCK_IPC_HXX
#include "include/sock_ipc.hxx"
#endif
#ifndef LIST_HXX
#endif

// some typical stream lists
const long unsigned int ALLSTRMS = ( STDOUT | BOOTUP_MSG | STDERR | SUM |
                                     WMAP | CHRTZ | EXTVALIDATION | HWT |
                                     STDIN | EV_DLOG );

const long unsigned int UDLOGS = ( DLUSER9 | DLUSER8 | DLUSER7 | DLUSER6 |
                                   DLUSER5 | DLUSER4 | DLUSER3 | DLUSER2 |
                                   DLUSER1 | DLUSER0 );

// default stream lists for standard clients
const long unsigned int DFLT_PENDANT_STRM_LIST = (BOOTUP_MSG | STDIN);
const long unsigned int DFLT_DV_STRM_LIST      = (ALLSTRMS);
const long unsigned int DFLT_PRINTER_STRM_LIST = (SUM | EV_DLOG);
const long unsigned int DFLT_FILE_STRM_LIST    = (STDERR);
const long unsigned int DFLT_SOCKET_STRM_LIST  = (ALLSTRMS | UDLOGS); // All streams


// the structure used by EVXA to pass routing table information
struct EVXIO_CLIENT_MSG
{
    unsigned int strm_list;    // bit encoded streams the client is interested in
    EV_IO_TYPE io_type;             // type of client
    EV_IO_FLUSH flush_type;         // flush_type of client
    char name[MAX_CLIENT_NAME + 1]; // name of client
    char path[MAX_PNAME]; // path to socket-based client executible
    char display[MAX_PNAME]; // where to display the dataviewer/tools
    signed int pid;   // if there is a process id put it here -- for getting only
    boolean c_lock;	// true if streamlist cannot be changed.

    // Constructor to initialize all members
    EVXIO_CLIENT_MSG()
        : strm_list(0x0000)
        , io_type(EV_IO_TYPE_DATAVIEWER)
        , name({})
        , path({})
        , display({})
        , flush_type(EV_IO_FLUSH_TEST) // Same as DFLT_FLUSH
        , pid(0)
        , c_lock(false)
    { }
};

// enum for evxio client/server rpc
enum READ_MODE
{
    NT = 0,  // Name and Type
    NTS,     // Name, Type, and Stream
    ALL,      // All
    NTL      // Name, Type and Lock 
};

////////// Class
class SOCK_IPC_PTR_ELEM : public LIST_ELEM
{
public:
    VOID destruct (VOID *elem)                 // deletes any memory used by elem 
        {
        fakey = (SOCK_IPC **)elem;
        destruction(*fakey);
        }
    WORD rtn_flags()            // returns flags indicating what routines are present
        { return (LIST_ELEM_DESTRUCT); }

private:
    VOID destruction(SOCK_IPC *elem)
        {
        elem->close();
        delete elem;
        }

    SOCK_IPC **fakey;
};

extern SOCK_IPC_PTR_ELEM sock_ipc_ptr_elem;// declared in evxio.cxx

DEFINE_LIST(SOCK_IPC *, EVXIO_SOCK_LIST, &sock_ipc_ptr_elem);


//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

