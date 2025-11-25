//////////////////////////////////////////////////////////////////////
//             Copyright 1998, LTX Corporation, Westwood, MA
//
// tcStatus.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef TCSTATUS_HXX
#define TCSTATUS_HXX

typedef struct struct_TC_STATUS {
    EVXA_LONG     power;
    EVXA_LONG     os;
    EVXA_LONG     running;
    EVXA_LONG     debugging;
    EVXA_LONG     locked;
    EVXA_LONG     enable_timeouts;
    short   tc_timeout;
    short   dbus_timeout;    
    } TC_STATUS;

#endif

