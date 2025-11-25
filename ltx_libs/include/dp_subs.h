/*******************************************************************************
 * dp_subs.h - Macro definitions for DP subroutine processing.
 *
 *  Copyright 1989, LTX Corporation, Westwood, MA  
 *******************************************************************************
 */

/*******************************************************************************
 *  DP_SUBS.H   - Macro definitions for DP subroutine processing.
 *
 *  REVISION HISTORY:
 *
 *  93-Jun-21   RTP     merge 4.4.1 into 4.5
 *  92-Jul-23   RTP     Combined vms8 and vms20 set definitions
 *  91-Nov-05   judd	ANSI Task Force
 *  91-Apr-09   RTP     Combined luma/chroma/alignment freq with other source instructions
 *  91-Mar-08   RTP     Added constants for set dp vms8 <ch_expr> to luma/chroma/max/offset/alignment freq
 *  02-Feb-91   EYM     Modified for anci c and c++
 *  12-Jan-90   ALEX    Removed constants refering to "set chan mode" stmt
 *  29-Jun-89   ALEX    Added "DSP_SRC_BSEFGI" and "DSP_SRC_MCMMB".
 *  11-Apr-89   DAW     Added definitions for set vms20 stuff.
 *  26-Aug-88   DAW     Created file.
 *******************************************************************************
 */

#ifndef DP_SUBS_H 
#define DP_SUBS_H 

#include <util/ltx_trans_path.h>
#include "include/ltx_std.h"
#include "include/symbol.h"
#include "include/ltx2.h"

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif

 
#define PACKED_OPT  BIT0
#define OF_SIZE_OPT BIT1
                                   
/*
 *  set dp vms8 <ch_expr> source to luma/chroma/alignment freq ... ;
 */

#define VMS8_SRC_MASK       (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6 | BIT7 | BIT8 | BIT9)
#define VMS8_SRC_NUM        10

                                   
/*
 *  set dp vms8/vms20 <ch_expr> source to max/offset/balanced/.../mix ... ;
 */

#define VMS20_SRC_NUM       7 
#define VMS20_SRC_MASK      (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6)
#define VMS_SRC_END         BIT0
#define VMS_SRC_FILTER      BIT1
#define VMS_SRC_GAUSSIAN    BIT2
#define VMS_SRC_IMPEDANCE   BIT3

#define VMS_SRC_COMMON_MODE BIT4
#define VMS_SRC_MAX         BIT5
#define VMS_SRC_MIX_BUS     BIT6

#define VMS_SET_LUMA        BIT7
#define VMS_SET_CHROMA      BIT8
#define VMS_SET_ALIGNMENT   BIT9

                                   
/*
 *  set dp vms20/vms8 <ch_expr> measure to balanced/.../offset ... ;
 */

#define VMS_MEA_NUM             6
#define VMS_MEA_MASK            (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5)
#define VMS_MEA_END             BIT0
#define VMS_MEA_FILTER          BIT1
#define VMS_MEA_IMPEDANCE       BIT2
#define VMS_MEA_TERMINATION     BIT3
#define VMS_MEA_MAX             BIT4
#define VMS_MEA_OFFSET          BIT5

/*
 *  set dp vms20 <ch_expr> {| jitter adr/address counter | to <wexpr>} [,{}] ;
 *                          | source timing register     |
 *                          | source adr/address counter |
 */

#define DSP_SET_REGS_MASK   (BIT0 | BIT1 | BIT2)
#define DSP_SRC_REGS_MASK   (BIT1 | BIT2)
#define DSP_JIT_ADR_CTR     BIT0
#define DSP_TIMING_REG      BIT1
#define DSP_SRC_ADR_CTR     BIT2
                      

/*
 *  function prototypes for file ../ltx2/dp_subs.c
 */
 
/*
 *  prototype only in ANSI C and C++
 */
 
#ifdef  _LTX_PROTOTYPES
 
extern    BOOL     dp_found_device (WORD *device_id_ptr);
extern    BOOL     dp_found_memory_options (WORD *memtype_ptr);
extern    BOOL     dp_found_static_format (WORD *format_ptr);
extern    FP_LIST *dp_parse_chan (WORD device_id);
extern    FP_LIST *dp_parse_chan_no_id (VOID);
extern    FP_LIST *dp_parse_ipg_flags (WORD opcode);
extern    E_LIST  *dp_parse_word_set (WORD max_set_size);
extern    E_LIST  *dp_parse_word_set_special (WORD max_set_size);
extern    E_LIST  *dp_parse_set (WORD max_set_size);
extern    E_TERM  *convert_int_to_set (E_TERM *expr);
 
#else
 
extern    BOOL     dp_found_device ();
extern    BOOL     dp_found_memory_options ();
extern    BOOL     dp_found_static_format ();
extern    FP_LIST *dp_parse_chan ();
extern    FP_LIST *dp_parse_chan_no_id ();
extern    FP_LIST *dp_parse_ipg_flags ();
extern    E_LIST  *dp_parse_word_set ();
extern    E_LIST  *dp_parse_word_set_special ();
extern    E_LIST  *dp_parse_set ();
extern    E_TERM  *convert_int_to_set ();
 
#endif /* _LTX_PROTOTYPES */

#ifdef  _LTX_CXX
    }
#endif
     
#endif /* DP_SUBS_H */
