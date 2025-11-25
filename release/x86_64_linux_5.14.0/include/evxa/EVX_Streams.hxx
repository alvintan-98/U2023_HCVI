//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// Author: Jeff McAlpine
// EVX_Streams.hxx  --
//
//////////////////////////////////////////////////////////////////////
#ifndef EVX_STREAMS_HXX
#define EVX_STREAMS_HXX

#include "evxa/EVX_Types.hxx"

// bit definitions for streams
const EVXA_ULONG  STDOUT     = 0x1;         // Test Method stdout
const EVXA_ULONG  BOOTUP_MSG = 0x2;         // tester boot-up messages
const EVXA_ULONG  DLIST      = 0x4;         // Cadence dlist
const EVXA_ULONG  STDERR     = 0x8;         // Test Method stderr
const EVXA_ULONG  SUM        = 0x10;        // Summary
const EVXA_ULONG  WMAP       = 0x20;        // WaferMap
const EVXA_ULONG  CHRTZ      = 0x40;        // Characterization
const EVXA_ULONG  EXTVALIDATION      = 0x80;        // Extended Validation
const EVXA_ULONG  HWT        = 0x100;       // Hardware Tool
const EVXA_ULONG  STDHDR     = 0x200;       // stdhdr
const EVXA_ULONG  OCSOUT     = 0x400;       // ocs display
const EVXA_ULONG  STDIN      = 0x800;       // stdin
const EVXA_ULONG  EV_DLOG    = 0x1000;      // Default datalog
/////////// reserved for future expansion ///////////
//             0x2000,  0x4000,  0x8000
/////////////////////////////////////////////////////
const EVXA_ULONG  DFLT_STRM  = 0x10000;     // Use client's default
/////////// reserved for future expansion ///////////
//           0x20000, 0x40000,  0x80000
// 0x100000, 0x200000
/////////////////////////////////////////////////////
const EVXA_ULONG  DLUSER9    = 0x400000;    // user dlog 9
const EVXA_ULONG  DLUSER8    = 0x800000;    // user dlog
const EVXA_ULONG  DLUSER7    = 0x1000000;   // user dlog
const EVXA_ULONG  DLUSER6    = 0x2000000;   // user dlog
const EVXA_ULONG  DLUSER5    = 0x4000000;   // user dlog
const EVXA_ULONG  DLUSER4    = 0x8000000;   // user dlog
const EVXA_ULONG  DLUSER3    = 0x10000000;  // user dlog
const EVXA_ULONG  DLUSER2    = 0x20000000;  // user dlog
const EVXA_ULONG  DLUSER1    = 0x40000000;  // user dlog
const EVXA_ULONG  DLUSER0    = 0x80000000;  // user dlog 0

// enumerated i/o client types
// This enum is also used by TestProg object, Operator Tool and ghost_io 
//
enum EV_IO_TYPE {
    EV_IO_TYPE_BEGIN,
    EV_IO_TYPE_XTERM,
    EV_IO_TYPE_EMACS,
    EV_IO_TYPE_PRINTER,
    EV_IO_TYPE_FILE,
    EV_IO_TYPE_DATAVIEWER, /* talk to dataView */
    EV_IO_TYPE_TLI,        /* OSI transport level interface - virtual circuit */
    EV_IO_TYPE_UTLI,       /* OSI TLI - datagram */
    EV_IO_TYPE_SOCKET,     /* tcp stream socket */
    EV_IO_TYPE_USOCKET,    /* UNIX datagram socket */
    EV_IO_TYPE_STREAM,     /* stream with device driver */
    EV_IO_TYPE_END
};	/* taken from tr_typedefs.h - jrm*/

// enumerated flush type for client
// This enum is also used by TestProg object, Operator Tool, Ghost and ghost_io 
//
enum EV_IO_FLUSH {
    EV_IO_FLUSH_BEGIN,
    EV_IO_FLUSH_TEST,     /* end of test */
    EV_IO_FLUSH_LOT,      /* end of lot */
    EV_IO_FLUSH_DUT,      /* end of device */
    EV_IO_FLUSH_WAFER,    /* end of wafer */
    EV_IO_FLUSH_SUMMARY,  /* summary? */
    EV_IO_FLUSH_END
};			/* taken from tr_typedefs.h - jrm*/


// all clients that connect to the eEvxio service will be required to send a
// connection message using this structure

#define MAX_CLIENT_NAME 511

struct CONN_MSG 
{
    int   id;                         // process id number
    short head;                       // associated head of interest
    char  name[MAX_CLIENT_NAME + 1];  // the client's unique name
    EV_IO_TYPE type;
}; 


extern const EV_IO_FLUSH  DFLT_FLUSH;

//
// Local Variables:
// c-file-style: "ltx"
// End:
//
#endif

