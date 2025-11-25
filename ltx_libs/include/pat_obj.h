/* 
 *  pat_obj.h  --  routines and types associated with loading pattern objects from files 
 *                 and the debugger 
 *
 *  Revision History:
 *  ~~~~~~~~~~~~~~~~~
 *
 *  13-May-93   JHP     Added do_load_image()
 */ 
 
#ifndef PAT_OBJ_H 
#define PAT_OBJ_H 
 
#include <util/ltx_trans_path.h>
#include "include/dsp_msg.h"
#include "include/sock_ipc.hxx"

extern SOCK_IPC debug_sock;
extern BOOL     debug_pat;

#ifdef _LTX_CXX 
    extern "C" { 
#endif 

extern VOID do_load_image (DSP_MSG *cmd);
extern VOID do_load_pobj (DSP_MSG *cmd);
extern VOID debugger_socket (SOCK_IPC &conn_sock, SOCK_IPC &debug_sock, LCOUNT timeout,  
                      STS &sts);

#ifdef _LTX_CXX
    }
#endif

#endif /* PAT_OBJ_H */
