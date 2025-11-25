//////////////////////////////////////////////////////////////////////
//             Copyright 1997, LTX Corporation, Westwood, MA
//
// Author: Mike Carney
// evx_utils.hxx  --  
//
// Revision:
//
// 08/17/00  Yufeng Xiong   Removed the following functions:
//                          . evx_led_pop_proc
//                          . evx_load_cadence_program
//                          . evx_save_cadence_program
//                          . evx_kill_cadence_debugger
//                          . evx_is_cadence_program_changed
//                          Those functions are now implemented in the
//                          LED_CLIENT class, please see
//                          mtplib/led_client.[ch]xx for detail. the necessary
//                          library to link is libltx_led_client_rpc.so
//////////////////////////////////////////////////////////////////////
#ifndef EVX_UTILS_HXX
#define EVX_UTILS_HXX

#include <mtplib/mtp_proc_info.hxx>


class SOCK_IPC;

LWORD evx_tmethod_construct(int module_id, STS &sts);
void  evx_tmethod_destruct(int module_id, LWORD this_ptr, STS &sts);
void  evx_tmethod_destruct_all(int module_id, STS &sts);

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

