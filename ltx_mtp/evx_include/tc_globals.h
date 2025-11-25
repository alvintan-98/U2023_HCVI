#ifndef EVX_INCLUDE_TC_GLOBALS_H
#define EVX_INCLUDE_TC_GLOBALS_H

/* *****************************************************************************
 * File: 	tc_globals.h
 * Generated: 	11-19-98 by Mark Deome
 *
 * This file defines a struct that we will use to access global memory on the TC
 * processor board that is used for communication between the TC and TCIF, Ev_exec,
 * and the TPA processor board. The memory space is actually memory that is used
 * for the ethernet services on the Apollo version of Cadence. We are going to
 * reuse it in r10 for our needs. The memory would normally be defined in 
 * am7990_globals.h.
 *
 *   Revision History:
 *   ~~~~~~~~~~~~~~~~
 *   00-02-18  jhj     LTXun07690: Added shared memory between TC and TPA.
 *
 * ***************************************************************************** */

typedef struct {
        struct msg_pool {
                char tc_cmd;
                char tc_msg_rdy;
                char tcif_cmd;
                char tcif_msg_rdy;
                char sts0;
                char sts1;
                char sts2;
                char sts3;
                signed int tc_msg_size;		/*size in bytes*/
                char tc_msg[1024];
                signed int tcif_msg_size;		/*size in bytes*/
                char tcif_msg[1024];
        } xxx;
	signed int tc_fault;
	signed int Handshake;				/* used for Ev_exec, TPA, and TC to communicate */
        volatile unsigned int tc_handshake_flag;        /* flag to indicate TC state - R/W by TC Readonly by TPA */
        volatile unsigned int tpa_handshake_flag;       /* flag to indicate TPA state - R/W by TPA Readonly by TC */
	unsigned char SCMData[256];		/* SCM Cache, test heads by location */
 	short SCMIndirect;			/* Contents of GLBIF indirect address used for reads */
} ev_TC_Globals;

typedef struct
  {
      unsigned int status;
      int line_num;
      char filename[256];
      char details[512];
  }extm_TC_Globals;
 

typedef struct
{
    char fault_buf[512];
}extm_CX_Globals;

#if ! defined( TCOS )
extern extm_TC_Globals *extm_globals_run;
extern extm_CX_Globals *extm_cx_globals;
#endif

#define NOT_PROCESSING_AP   0
#define TC_PROCESSING_AP    1
#define TPA_PROCESSING_AP   2
#define TC_TPA_WAIT_COUNT   3000000

#define TC_GLOBAL_STRUCT_START 0x6400

#if defined( TCOS )

#define tc_globals ((volatile ev_TC_Globals *)(TC_GLOBAL_STRUCT_START))

#else //if ! defined ( ENVISION )

extern ev_TC_Globals *tc_globals;

#endif

#endif 			/* #ifndef EVX_INCLUDE_TC_GLOBALS_H */
