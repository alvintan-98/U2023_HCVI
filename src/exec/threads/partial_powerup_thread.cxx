//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// 
// parital_powerup_thread.cxx  --  
//
// Son Tran: copied it from init_thread.cxx
// This is the entry point of EvTC initialization thread
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <alloca.h>
#include <TestProg.hxx>
#include <mtplib/mtp_client.hxx>
#include "thread_common.hxx"

extern void evSetThreadIndex(int index);

// Entry point for partial powerup thread
void *ppu_thread (void *)
{
#ifdef M64BIT_UNUSED_CODE
    evSetThreadIndex(PPU_TINDEX); 	/* tell the library who the thread is */
    // Open thread log and log create message
    thread_log_start();
    thread_log_print_event("EVTC created partial powerup thread - Thread ID = %lx\n", ppu_tid);

    thread_log_close();

    // Done
#endif // M64BIT_UNUSED_CODE
    return ((void *)0);
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
