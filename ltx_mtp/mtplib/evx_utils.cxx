//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// evx_utils.cxx  --
//
// Revision history:
//
// 08-17-00    yux     Removed evx_led_pop_proc, evx_load_cadence_program,
//                     evx_save_cadence_program, evx_kill_cadence_debugger and
//                     evx_is_cadence_program_changed. Those functions are now
//                     implemented in the LED_CLIENT class(RPC code)  
// 07-11-00    alam    Added evx_get_action_bus_start_chan()
// 10-18-99    yux     Added evx_is_cadence_program_changed()
// 07-08-99    yux     Changed the return type of
//                     evx_load_cadence_program,
//                     evx_unload_cadence_from_tcif,
//                     evx_save_cadence_program
//                     to be STS instead of boolean
// 06-30-99    yux     Added function evx_load_cadence_into_tcif
// 
//////////////////////////////////////////////////////////////////////

#include <limits.h>
#include <mtplib/mtp_client.hxx>
#ifdef UNUSED_CADENCE
#include <mtplib/led_client.hxx>
#endif // UNUSED_CADENCE

#if defined(ENVISION)
#include <shmem_struct.h>
#endif

// Returns current head number in Westwood style (i.e. 1 - 2).
inline WORD
get_test_head()
{
    WORD head; 
#if defined(ENVISION)
    head = (WORD)(tr_sp->test_head + 1);
#else
    head = 1;
#endif
    return head;
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//
