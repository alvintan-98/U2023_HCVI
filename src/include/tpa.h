#ifndef TPA_H
#define TPA_H

/**************************************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: tpa.h - Common include file for TPA routines.

	Created: Don Organ June 27, 1989

	History:
		1-24-90 .MED. Added two defines for Catch memory mapping.
		4-16-90 .MED. Added run-time config variables to tpa cxt.
		6-24-93  vas  Modified ifdefs in external definitions section for MM/D50/D100
	       10/31/93 -mpb- Added extern defs of ev_open_tpa and ev_close_tpa outside of #if TS.
	        5-16-94  vas  Revised tpa_result_struct result array sizes to accomodate a maximum
		                size pin group
                5-24-94  vas  Revised TPA Dual Port Ram structure macros for multiple TPAs
		6-02-94  vas  Corrected error in macro EV_SET_RESULT_ATTR
		6-30-95  vas  Deleted 'tester_struct_area' from tpa_dpr_struct
		7-31-97  MWS  Remove `#ifdef S_TPA #else' code.
                              Remove unneeded S_TPA #defines.
               03-01-00  jhj  LTXun07690: Removed hard coded keys.
	       04-25-01  jcp  LTXun14737: Added hw decompression flags
	       07-15-03  BB   Split stage 3 stuff out into tpa_stage3.h

 **************************************************************************************************/


/**************************************************************************************************
		Requesite #include files.
 **************************************************************************************************/

#include <cstdint>
#include <reg_arrays.h>

#include <fifo.h>
#include <statement_id.h>
#include <shmem_struct.h>
#include <cal_tables.h>
#include <rtls_bit_codes.h>
#include <primitives.h>
#include <tpa_struct.h>
#include <tpa_memory.h>
#include <boot_io.h>
#include "include/tpa_memory.h"
#include <sun_dvma.h>
#include <TPA_ChangeFlag.hxx>

#if defined(__cplusplus)
#include <Multisite.hxx>
#endif /* __cplusplus */

#include <evx_include/tc_globals.h>
#include <EV_Attr.hxx>

/**************************************************************************************************
	Memory locations used to organize the memory 
 **************************************************************************************************/

#define MIN_PROGRAM_ADDRESS	(EV_START_SERVER_TEXT)	/* Where to start loading the tpa_server program. */
							/* currently this iextern uintptr_t ev_LBUS_Pointer;
s at 0x80000  (gives 1536Kbyte of space) */
#define MAX_PROGRAM_ADDRESS	(EV_START_IO_AREA)	/* Make sure the TPA software (text, data and bss */
							/* currently this is at 0x200000 */
extern unsigned32 START_FIFO_AREA;

#define MAX_TPA	1

#define MICRO_FIFO_SIZE		0x00040000	/* 256 K bytes */
#define GLOBAL_FIFO_SIZE	0x00180000	/* 1.5 Mbyte */
#define TPA_TO_TC_FIFO_SIZE	0x00010000	/* 64 Kbyte */
#define TPA_ERROR_FIFO_SIZE	0x00010000	/* 64 K bytes */
#define TPA_INTER_FIFO_SIZE	0x00010000	/* 64 K bytes */
#define BREAK_PT_FIFO_SIZE	0x00180000	/* 1.5 Mbytes */
#define ALT_GLOBAL_FIFO_SIZE	0x00180000	/* 1.5 Mbytes */

#define MICRO_FIFO		(START_FIFO_AREA)	/* micro fifo area */
#define GLOBAL_FIFO_TO_TPA	(MICRO_FIFO + MICRO_FIFO_SIZE)	/* HELP */
#define TPA_TO_TC_FIFO	(GLOBAL_FIFO_TO_TPA + GLOBAL_FIFO_SIZE)
#define TPA_ERROR_FIFO	(TPA_TO_TC_FIFO + TPA_TO_TC_FIFO_SIZE )
#define BREAK_PT_FIFO		(TPA_ERROR_FIFO + TPA_ERROR_FIFO_SIZE ) 
#define TPA_INTER_FIFO	(BREAK_PT_FIFO + BREAK_PT_FIFO_SIZE )
#define ALT_GLOBAL_FIFO_TO_TPA (TPA_INTER_FIFO + TPA_INTER_FIFO_SIZE )
#define TPA_DPR_STRUCT_START	(ALT_GLOBAL_FIFO_TO_TPA + ALT_GLOBAL_FIFO_SIZE) /* dual-port RAM */
#define TPA_DPR_STRUCT_END	(START_MALLOC_PTR) /* maximum address */

#define TC_DPR_STRUCT_START	(0xCF000000 + TC_GLOBAL_STRUCT_START)

/**************************************************************************************************
	TPA Dual Port Ram structure (area shared between the TC and TPA)
 **************************************************************************************************/

#define EVt_DPR_NAME tr_tpa[0].tpa_dpr

#define EV_RESULT_PINS(index) EVt_DPR_NAME->returns.pins[(index)]
#define EV_RESULT_ATTR(index) EVt_DPR_NAME->returns.attr[(index)]
#define EV_SET_RESULT_ATTR(index, value) (EVt_DPR_NAME->returns.attr[(index)] = value)
#define EV_RESULT_FLOAT(index) EVt_DPR_NAME->returns.value[(index)].floating
#define EV_RESULT_INT(index) EVt_DPR_NAME->returns.value[(index)].integer
#define EV_RESULT_SIZE EVt_DPR_NAME->returns.result_size
#define EV_PATTERN_COUNT(index) EVt_DPR_NAME->returns.pattern_count[(index)]
#define EV_PATTERN_PID(index) EVt_DPR_NAME->returns.pattern_pid[(index)]
#define EV_PATTERN_OFFS(index) EVt_DPR_NAME->returns.pattern_offs[(index)]
#define EV_FAIL_WORD EVt_DPR_NAME->returns.fail_word

#define EV_RESULT_SUM MAX_TESTER_PINS_ARRAYSIZE

#define EV_SIM_TPA_READY 0xC371D259  


/* Since I cannot take this out if we have a FORCE board, I am leaving this in.  FORCE have no */
/* interrupts to speak of. */
#define TPA0_INTR_VECTOR	0xc9   /* VME interrupt vector generated by the TPA. HELP - needs */
#define TPA1_INTR_VECTOR	0xca   /* to correspond to the value in the kernel, etc. */
#define TPA2_INTR_VECTOR	0xcb
#define TPA3_INTR_VECTOR	0xcc

/**************************************************************************************************
		Definitions of the TPA's address space.
 **************************************************************************************************/

#define TPA0_VME_BASE_ADDRESS	0x80000000	/* Physical address (in VME space) where the TPA's
						   dual port RAM begins */
						/* TPA DPR size = 16Mb */
#define TPA1_VME_BASE_ADDRESS	0x81000000	/* HELP - Needs to correspond to the value in the
						   kernel? and in */
#define TPA2_VME_BASE_ADDRESS	0x82000000	/* The tpa initialization SW as well as the TPA
						   itself. */
#define TPA3_VME_BASE_ADDRESS	0x83000000


#define PHYSICAL_MAX_TPA	4 	/* number of address spaces allocated for TPA. see above */

#define TPA_MEM_SIZE	(EV_TPA_MEM_SIZE)	/* size of the RAM on 88k board */



/***************************************************************************************
                Tpa to Verilog Communication
 **************************************************************************************/

#define VERILOGPORT   1100	       /* this number has to be agreed with verilog software
				          communication interface routine */
#define SOCKBUFLEN    512
#define SOCKINTLEN    128	       /* SOCKBUFLEN div 4 */
union MSG {
    char sock_buf[SOCKBUFLEN];
    int sock_int[SOCKINTLEN];
};

/**************************************************************************************************
		Macro and inline definitions
 **************************************************************************************************/
#if defined(PHASE_EXEC_LIB)
#if defined(__cplusplus)
/* calculate TPID from TestProgram number */
inline int32 ConvertToTPID(int32 TestProgramNumber) { 
	return ((TestProgramNumber + ((int32) tr_sp->tcid << 16)));
}
#endif /* __cplusplus */
#endif /* PHASE_EXEC_LIB */

/**************************************************************************************************
		Extern functions
 **************************************************************************************************/

#if defined(ENVISION_TC)

extern int BusWrite(int TpaNumber, int32 Address, int32 Data);
extern void evFifoSync();

#if defined(__cplusplus)
extern boolean tr_tpa_cxt_init(int32 hw_tpa_number, int32 logical_tpa_number, int32 tcid, int32 test_head, int32 s_tpa, ev_PackedSiteInfo &LoadedSite);
extern boolean tr_tpa_cxt_set(int32 tcid);
#endif /* __cplusplus */

extern int ev_attach_hw_tpa( int device_number, struct tpa_struct *ptr, int tcid);
extern int ev_attach_sim_tpa( int device_number, struct tpa_struct *ptr, int tcid);
extern void HandleOneTpaError();
extern int SetUpOneTpaError(void *ptr);
extern void evProcessErrorPacket();
#else	/* not ENVISION_TC */
extern int BusWrite(int32 Address , int32 Data);
extern int tpa_echo(int value, int sync, int display);
extern int32 ev_PT_load_vectors(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo);
extern int32 hndlr_fire_sync_restart_vec(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo);

#if defined(__cplusplus)
extern int hndlr_cxt_delete(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo);
extern int tpa_cxt_delete(int32 tcid);
extern int hndlr_cxt_init(void *parameter_ptr, void *tpa_to_tc_fifo);
extern int tpa_cxt_init(int32 hw_tpa_number,int32 logical_tpa_number,int32 tcid,int32 test_head, int32 s_tpa, ev_PackedSiteInfo &LoadedSite);
extern int hndlr_cxt_set(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo);
extern int tpa_cxt_set(int32 tcid);

extern boolean tr_tpa_cxt_set(int32 tcid);
#endif /* __cplusplus */

extern int hndlr_tpa_quit(void *parameter_ptr, fifo_ptr tpa_to_tc_fifo);


/*** misc functions ****/
extern int cache_setup();
extern int cache_reset();
extern void clr_vsb_vector();
extern void init_vsb_vector();
extern void clr_server_vector();
extern void evSendErrorPacket(int size, char *ptr);
extern void evWaitOnErrorPacket();

#endif	/* not ENVISION_TC */

extern void evFGetPrint( void *Stream );
extern void evFPrint( void *Stream, const char *format, DOTDOTDOT );
extern void evFClose( void *Stream );
extern void *evFOpen( void *fifo );
extern int evFRead( unsigned char *ptr, int size, int items , void *Stream );
extern int evFWrite( unsigned char *ptr, int size, int items , void *Stream );

#if !defined(PHASE_TPA)
extern int send_signal( int pid );
extern int tr_signal_and_sleep( int pid, int seconds);
extern void light_sleep( int seconds);
#endif

#if defined (PHASE_TPA)
extern boolean setAndWaitTpaPauseComplete ();
#endif


/**************************************************************************************************
		Extern Definitions
 **************************************************************************************************/

extern fifo_ptr global_tc_to_tpa_fifo;	
extern fifo_ptr micro_fifo;
extern fifo_ptr orig_global_tc_to_tpa_fifo;	
extern fifo_ptr orig_break_pt_fifo;	
extern fifo_ptr alternate_global_tc_to_tpa_fifo;
extern struct tpa_dpr_struct *tpa_dpr; /* Where data structure where all communication between the
				          TC and TPA occurs. */
extern ev_TC_Globals *ev_TC_dpr;       /* global memory in TC processor */


extern int32 sk_tpa_number;	       /* physical tpa number shifted 24 bits to the left */
extern int32 sim_id;		       /* VERILOGPORT + sim_id = real verilog port number */
extern const char *verilog_host;   /* verilog software location(host name) */
extern union MSG msg;
extern int physical_tpa_number;
extern int tester_tcid;
extern int * volatile ev_TPA_pause_flag;
#define ev_tpa_pause_flag  *ev_TPA_pause_flag		/* SEt if the TPA is in a paused mode */
extern ev_boot_io_struct *ev_boot_io_area;


#if defined(TPA)
extern uintptr_t ev_TPAT_Register_Pointer;
extern uintptr_t ev_TLBD_Pointer;
extern uintptr_t ev_TPAT_Memory_Pointer;
extern uintptr_t ev_LBUS_Pointer;
extern uintptr_t ev_TC_Pointer; 
extern uintptr_t ev_GPCI_digital_cntrl_Pointer; 
extern uintptr_t ev_GPCI_testhead_cntrl_Pointer; 
extern int ev_GPCI_System;
#endif

#define TOTAL_TPA 1
#define EV_HW_TPA_SHARED_MEM_SIZE 	0x00800000
#define EV_HW_TPA_FIFO_START 		0x00080000

#endif /* TPA_H */
