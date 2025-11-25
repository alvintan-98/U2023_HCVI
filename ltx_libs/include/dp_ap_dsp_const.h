/*
 *
 *             Copyright 1988, LTX Corporation, Westwood, MA
 *
 *  dp_ap_dsp_const.h  -- This header file contains the constants of the digital
 *                        pin drivers dsp sub-systems function packets.
 *
 *  Revision:  
 *  
 *      RTP  93-Sep-15  Add DP_VMS_DSP_REFS
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      Lynn 27-Mar-91   added vms8/20 sync line defines
 *      RTP  1990-Nov-26 add vms20/8 memory access defines
 *      RTP  1990-Jan-23 change #define DP_DSP_GATE_OFF from 16#f300 to 0xf300
 *  	SMH  08-Spt-89   Created.
 *
 */

#ifndef DP_AP_DSP_CONST_H 
#define DP_AP_DSP_CONST_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif
/*
 *      gate dp vms20 <chan_id> source on/off
 */

#define DP_DSP_GATE_ON        0
#define DP_DSP_GATE_OFF       0xf300

/*  
 *      read dp vms20 <word> error status into <chan_id> 
 */

#define DP_VMS_BOOL_STS       BIT1

/*
 *  connect dp vms20/8 <chan_id>  rms measure to source +/-
 */

#define DP_VMS_RMS_SRC_PL     0x7f80       /* Note defines depend of relay bits */
#define DP_VMS_RMS_SRC_MI     0xfe01

/*
 *  connect dp vms20/8 <chan_id> offset reference to head_ret/dz
 */

#define DP_VMS_REF_HEAD_RET   0x7f00       /* Note defines depend of relay bits */
#define DP_VMS_REF_DZ         0x7f80       /* Note defines depend of relay bits */

/*  
 *      read dp vms20/8 <word> processor results ....
 */

#define DP_VMS_FAIL_READ      BIT3

/*  
 *      vms20/8 memory accesses
 */

#define DP_VMS_DSP_MEM_RD       0
#define DP_VMS_DSP_MEM_WR       1
#define DP_VMS_DSP_P_MEM        0x8000
#define DP_VMS_DSP_REFS         0x1000
#define DP_VMS_DSP_REV_A        0x0800  
  
/*
 *      connect vms8 ... to sync7..9
 */ 

#define DP_VMS8_SYNC7_MC         BIT1
#define DP_VMS8_SYNC7_MD         BIT0
#define DP_VMS8_SYNC8            BIT3
#define DP_VMS8_SYNC9            BIT2

/*
 *      connect vms20 ... to sync7..9
 */ 

#define DP_VMS20_SYNC7_MC         BIT1
#define DP_VMS20_SYNC7_MD         BIT0
#define DP_VMS20_SYNC8            BIT3
#define DP_VMS20_SYNC9            BIT2


        
#ifdef _LTX_CXX
    }
#endif

#endif /* DP_AP_DSP_CONST_H  */

