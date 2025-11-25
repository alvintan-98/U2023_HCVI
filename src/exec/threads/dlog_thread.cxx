//////////////////////////////////////////////////////////////////////
//             Copyright 2005, LTX Corporation, Westwood, MA
//
// 
// dlog_thread.cxx:  
//
//         This is the entry point of EvTC datalog thread
//////////////////////////////////////////////////////////////////////

#include <X11/Xlib.h>
#include <pthread.h>

#ifndef LINUX                                  
#include "purify.h" //for Purify runtime APIs
#endif

#include <RunTimeData.hxx>



#include <mtplib/mtp_server.hxx>

#include <mutex>

extern std::recursive_mutex cal_notification_key;
typedef std::unique_lock<std::recursive_mutex> lock_type;

extern void evSetThreadIndex(int index);
extern boolean evtc_is_resetting; // Ghost.cxx

//--------------------------------------------------------------------------//
// Table of Contents

//--------------------------------------------------------------------------//


