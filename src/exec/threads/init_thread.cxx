//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// init_thread.cxx  --  
//
// This is the entry point of EvTC initialization thread
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <alloca.h>
#include <TestProg.hxx>
#include <include/sim_comm.h>
#include <include/tc_init.ph>
#include <mtplib/mtp_client.hxx>
#include "thread_common.hxx"
#include "comm_utils/TraceLog.h"

extern void evSetThreadIndex(int index);

bool init_thread()
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    EVX_SESSION_TYPE chkSessionType = EVX_NO_SESSION_TYPE;
    BOOL ok = YES;

    chkSessionType = MTP_Client::GetSessionType();

    // Open thread log and log create message
    thread_log_start();
    thread_log_print_event("EVTC created init thread - Thread ID = %lx\n", top_tid);
    
    //init communication with nicif
    init_comm();

    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "before tc_init" << std::endl;
    switch (chkSessionType)
    {
      case EVX_UNISON_SESSION_TYPE:
        ok = tc_init(0, 0);  // No Cadence engines for Unison
        break;
      case EVX_NO_SESSION_TYPE:
        ok = tc_init(0,0);  // No Cadence engines in powerup
        break;
    }
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "after tc_init" << std::endl;
    if (!ok)
        thread_log_print_event("Called to tc_init returned NO\n");

    thread_log_close();

    //done

    //don't do pthread_exit because it may not unwind stack, use return to natually unwind stack
    return (ok ? true : false);
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
