/*******************************************************************************
 * vp_sts.h - contains status codes and messages from Vector Processor routines
 *
 *             Copyright 1986, LTX Corporation, Westwood, MA
 *
 *******************************************************************************
 */
/*******************************************************************************
 *  REVISION HISTORY: (Most Recent First)
 *
 *  94-10-03    rjn     Fixed SPR 4808 by adding check for len==0 and generating
 *                          new VP_LEN_ZERO fault
 *  94-08-05    rjn     Added code for cspi vp
 *  94-03-23    rjn     Added code for tc out of memory in convolution.
 *  93-04-03    pk      add SK3 hardware/simulator to this ridiculously
 *                          convoluted error message scheme; move WAR?*_?*
 *                          definitions to vp_data.h
 *  92-01-13    sherryl added ignore/end_ignore around the #defines that are not statuses
 *  92-01-09    jfs     ANSI Conversion.
 *  04-Dec-89   ALEX    Fixed an error in defining VP_SKYII_8KSPDP_TOUT
 *  23-Aug-89   JFS     added structured codes for various WARRIOR types
 *  17-Apr-86   DB      create file
 *  23-May-86   DB      change text of VP_ACC1_AS_ARG_2_M
 *  28-Jan-86   JFS     added message and error code for POWER FFT
 *******************************************************************************
 */
/*******************************************************************************
 * Assumes:
 *
 *  "include/status.h"
 *
 * CAUTION: VP_ILL_ERR_MSG_NUMBER must be the last one -- vpi_err, the
 *          vector processor internal error routine, validates all codes
 *          against it.
 *******************************************************************************
 */
#ifndef VP_STS_H

/* ignore */

#define VP_STS_H

/* end_ignore */

#include "include/vp_data.h"

#ifdef _LTX_CXX
    extern "C" {
#endif

#define MAX_WAR_CONFIGS 0x08
#define VP_Q_OVERFLOW           (VP_STS + 0x0001)
#define VP_Q_OVERFLOW_M         "queue overflow interrupt (intern/vp)"
#define VP_ILL_OPCODE           (VP_STS + 0x0002)
#define VP_ILL_OPCODE_M         "illegal opcode (intern/vp)"
#define VP_DMA_TIMEOUT          (VP_STS + 0x0003)
#define VP_DMA_TIMEOUT_M        "dma timeout error (intern/vp)"
#define VP_UNEXP_P_INTERRUPT    (VP_STS + 0x0004)
#define VP_UNEXP_P_INTERRUPT_M  "unexpected programmed interrupt (intern/vp)"
#define VP_UNEXP_INTERRUPT      (VP_STS + 0x0005)
#define VP_UNEXP_INTERRUPT_M    "unexpected interrupt (intern/vp)"
#define VP_TRAP_01_FAIL         (VP_STS + 0x0006)
#define VP_TRAP_01_FAIL_M       "gtseg #01 system trap failed (intern/vp)"
#define VP_TRAP_61_FAIL         (VP_STS + 0x0007)
#define VP_TRAP_61_FAIL_M       "cisr  #61 system trap failed (intern/vp)"
#define VP_TRAP_09_FAIL         (VP_STS + 0x0008)
#define VP_TRAP_09_FAIL_M       "rcvsa #09 system trap failed (intern/vp)"
#define VP_ILL_ARGUMENT         (VP_STS + 0x0009)
#define VP_ILL_ARGUMENT_M       "illegal argument in vector call (ltx/vp)"
#define VP_NO_IAS_OR_UCD        (VP_STS + 0x000a)
#define VP_NO_IAS_OR_UCD_M      "ias not running at init time/no ucd load (intern/vp)"
#define VP_BAD_BYTE_INC         (VP_STS + 0x000b)
#define VP_BAD_BYTE_INC_M       "byte increment must be one (intern/vp)"
#define VP_BAD_ARG_COUNT        (VP_STS + 0x000c)
#define VP_BAD_ARG_COUNT_M      "invalid # of arguments in vector call (intern/vp)"
#define VP_FFT_TOO_SHORT        (VP_STS + 0x000d)
#define VP_FFT_TOO_SHORT_M      "fft size too small (ltx/vp)"
#define VP_FFT_TOO_LONG         (VP_STS + 0x000e)
#define VP_FFT_TOO_LONG_M       "fft/dft/fvm size too large (ltx/vp)"
#define VP_ACC1_AS_ARG_2        (VP_STS + 0x000f)
#define VP_ACC1_AS_ARG_2_M      "accumulator 1 is illegal as source 2 (ltx/vp)"
#define VP_ILL_VP_NUMBER        (VP_STS + 0x0010)
#define VP_ILL_VP_NUMBER_M      "illegal vector processor number (intern/vp)"
#define VP_FFT_COEFF_LOAD       (VP_STS + 0x0011)
#define VP_FFT_COEFF_LOAD_M     "fft coefficients not loaded (intern/vp)"
#define VP_SMODE                (VP_STS + 0x0012)
#define VP_SMODE_M              "smode in vopcnt call is too large (intern/vp)"
#define VP_DMODE                (VP_STS + 0x0013)
#define VP_DMODE_M              "dmode in vopcnt call is too large (intern/vp)"
#define VP_AMODE                (VP_STS + 0x0014)
#define VP_AMODE_M              "amode in vopcnt call is too large (intern/vp)"
#define VP_VOPCNT_BITS          (VP_STS + 0x0015)
#define VP_VOPCNT_BITS_M        "wardat.in vopcnt call exceeds 12 bits (intern/vp)"
#define VP_MULTI_INIT           (VP_STS + 0x0016)
#define VP_MULTI_INIT_M         "vinit already called (intern/vp)"
#define VP_NO_INIT              (VP_STS + 0x0017)
#define VP_NO_INIT_M            "vinit has not been called (intern/vp)"
#define VP_VWAIT_TIMEOUT        (VP_STS + 0x0018)
#define VP_VWAIT_TIMEOUT_M      "vwait timed out (intern/vp)"
#define VP_ILL_TYPE             (VP_STS + 0x0019)
#define VP_ILL_TYPE_M           "illegal type parameter specified (intern/vp)"
#define VP_TRAP_31_FAIL         (VP_STS + 0x001a)
#define VP_TRAP_31_FAIL_M       "getasq #31 system trap failed (intern/vp)"
#define VP_BAD_TEMPLATE         (VP_STS + 0x001b)
#define VP_BAD_TEMPLATE_M       "illegal template construct in driver (intern/vp)"
#define VP_ILL_NUM_VPS          (VP_STS + 0x001c)
#define VP_ILL_NUM_VPS_M        "illegal number of vector processors specified (intern/vp)"
#define VP_ILL_PRECISION        (VP_STS + 0x001d)
#define VP_ILL_PRECISION_M      "illegal precision parameter (intern/vp)"
#define VP_SCRATCH_OVERFLOW     (VP_STS + 0x001e)
#define VP_SCRATCH_OVERFLOW_M   "scratch buffer overflow -- loopvs (intern/vp)"
#define VP_ILL_ACCUM_USE        (VP_STS + 0x001f)
#define VP_ILL_ACCUM_USE_M      "illegal use of an accumulator (ltx/vp)"
#define VP_UNKNOWN_STATUS       (VP_STS + 0x0020)
#define VP_UNKNOWN_STATUS_M     "unknown error message in vpi_err (intern/vp)"
#define VP_CANT_CHAIN           (VP_STS + 0x0021)
#define VP_CANT_CHAIN_M         "this function can not be chained (intern/vp)"
#define VP_CHAIN_OVERFLOW       (VP_STS + 0x0022)
#define VP_CHAIN_OVERFLOW_M     "chain buffer overflow (intern/vp)"
#define VP_ILL_CHAIN_ENTRY      (VP_STS + 0x0023)
#define VP_ILL_CHAIN_ENTRY_M    "illegal chain entry (intern/vp)"
#define VP_ACCUM_OVERFLOW       (VP_STS + 0x0024)
#define VP_ACCUM_OVERFLOW_M     "accumulator usage overflow -- reduce n (ltx/vp)"
#define VP_ARGUMENT_LEN         (VP_STS + 0x0025)
#define VP_ARGUMENT_LEN_M       "length, inc would increment beyond array (ltx/vp)"
#define VP_XTRM_TOO_LONG        (VP_STS + 0x0026)
#define VP_XTRM_TOO_LONG_M      "vector size too large (ltx/vp)"
#define VP_BITMAP_LEN           (VP_STS + 0x0027)
#define VP_BITMAP_LEN_M         "bitmap would overflow scratch area (ltx/vp)"
#define VP_DEST_TOO_SMALL       (VP_STS + 0x0028)
#define VP_DEST_TOO_SMALL_M     "result vector too small (ltx/vp)"
#define VP_SRC_TOO_SMALL        (VP_STS + 0x0029)
#define VP_SRC_TOO_SMALL_M      "result vector too small (ltx/vp)"
#define VP_BAD_FFT_SIZE         (VP_STS + 0x002a)
#define VP_BAD_FFT_SIZE_M       "fft length not a power of two (ltx/vp)"
#define VP_BAD_FILTER_LENGTH    (VP_STS + 0x002b)
#define VP_BAD_FILTER_LENGTH_M  "bad filtered response vector size (ltx/vp)"
#define VP_LOAD_ERROR           (VP_STS + 0x002c)
#define VP_LOAD_ERROR_M         "error loading vector processor (ltx/vp)"
#define VP_TC_OUT_MEM           (VP_STS + 0x002d)
#define VP_TC_OUT_MEM_M         "Error getting memory to reverse VP_ACC #2 (ltx/vp)"
#define VP_STATUS_ERROR         (VP_STS + 0x002e)
#define VP_STATUS_ERROR_M       "VP status contained error condition (ltx/vp)"
#define VP_ILL_INCREMENT        (VP_STS + 0x002f)
#define VP_ILL_INCREMENT_M      "Inc 2 cannot be negative in vp_pick (ltx/vp)"
#define VP_V1_SAME_V3           (VP_STS + 0x0030)
#define VP_V1_SAME_V3_M         "Array 1 and array 3 cannot be the same (ltx/vp)"
#define VP_V1_SAME_V2           (VP_STS + 0x0031)
#define VP_V1_SAME_V2_M         "Array 1 and array 2 cannot be the same (ltx/vp)"
#define VP_ENVELOPE_LEN         (VP_STS + 0x0032)
#define VP_ENVELOPE_LEN_M       "Envelope len not correct power of two (ltx/vp)"
#define VP_LEN_ZERO             (VP_STS + 0x0033)
#define VP_LEN_ZERO_M           "Length parameter cannot be zero (ltx/vp)"


#define VP_V1_ARGUMENT_LEN      (VP_STS + 0x0034)
#define VP_V1_ARGUMENT_LEN_M    "Arguments v1: length, inc would increment beyond array (ltx/vp)"
#define VP_V2_ARGUMENT_LEN      (VP_STS + 0x0035)
#define VP_V2_ARGUMENT_LEN_M    "Arguments v2: length, inc would increment beyond array (ltx/vp)"
#define VP_V3_ARGUMENT_LEN      (VP_STS + 0x0036)
#define VP_V3_ARGUMENT_LEN_M    "Arguments v3: length, inc would increment beyond array (ltx/vp)"
#define VP_V4_ARGUMENT_LEN      (VP_STS + 0x0037)
#define VP_V4_ARGUMENT_LEN_M    "Arguments v4: length, inc would increment beyond array (ltx/vp)"
#define VP_V1_ARGUMENT_MUL      (VP_STS + 0x0038)
#define VP_V1_ARGUMENT_MUL_M    "Complex argument v1: length must be a multiple of two (ltx/vp)"
#define VP_V2_ARGUMENT_MUL      (VP_STS + 0x0039)
#define VP_V2_ARGUMENT_MUL_M    "Complex argument v2: length must be a multiple of two (ltx/vp)"
#define VP_V3_ARGUMENT_MUL      (VP_STS + 0x003a)
#define VP_V3_ARGUMENT_MUL_M    "Complex argument v3: length must be a multiple of two (ltx/vp)"
#define VP_V4_ARGUMENT_MUL      (VP_STS + 0x003b)
#define VP_V4_ARGUMENT_MUL_M    "Complex argument v4: length must be a multiple of two (ltx/vp)"
#define VP_V1_ILL_ACC_USE       (VP_STS + 0x003c)
#define VP_V1_ILL_ACC_USE_M     "Argument v1: hardware accumulators no longer supported (ltx/vp)"
#define VP_V2_ILL_ACC_USE       (VP_STS + 0x003d)
#define VP_V2_ILL_ACC_USE_M     "Argument v2: hardware accumulators no longer supported (ltx/vp)"
#define VP_V3_ILL_ACC_USE       (VP_STS + 0x003e)
#define VP_V3_ILL_ACC_USE_M     "Argument v3: hardware accumulators no longer supported (ltx/vp)"
#define VP_V4_ILL_ACC_USE       (VP_STS + 0x003f)
#define VP_V4_ILL_ACC_USE_M     "Argument v4: hardware accumulators no longer supported (ltx/vp)"
#define VP_ILL_ACC_USE          (VP_STS + 0x0040)
#define VP_ILL_ACC_USE_M        "Hardware accumulators no longer supported (ltx/vp)"
#define VP_PICK_START_PARM      (VP_STS + 0x0041)
#define VP_PICK_START_PARM_M    "For 'vp_pick', <start> parameter must be greater or equal to 1 (ltx/vp)"
#define VP_APICK_NO_SUPPORT     (VP_STS + 0x0042)
#define VP_APICK_NO_SUPPORT_M   "No longer supported, use 'vp_pick' instead (ltx/vp)"
#define VP_INVALID_SHIFT        (VP_STS + 0x0043)
#define VP_INVALID_SHIFT_M      "Invalid shift value, must be in the range of 0 to 32 (ltx/vp)"
#define VP_LINE_LENGTH_PARM     (VP_STS + 0x0044)
#define VP_LINE_LENGTH_PARM_M   "For 'vp_line', length must be greater than 6 (ltx/vp)"
#define VP_POLY_IORDER_PARM     (VP_STS + 0x0045)
#define VP_POLY_IORDER_PARM_M   "For 'vp_polynomial', <iorder> parameter must be greater than 1 (ltx/vp)"
#define VP_POLY_V3SIZE_PARM     (VP_STS + 0x0046)
#define VP_POLY_V3SIZE_PARM_M   "For 'vp_polynomial', v3 size must be greater or equal to (i2 * (iorder - 2))"
#define VP_POLY_V1SIZE_PARM     (VP_STS + 0x0047)
#define VP_POLY_V1SIZE_PARM_M   "For 'vp_polynomial', v1 size must be greater or equal to (i2 * (iorder - 2))"
#define VP_LENGTH_PARM          (VP_STS + 0x0048)
#define VP_LENGTH_PARM_M        "Length must be greater than 1 (ltx/vp)"
#define VP_MAX_MIN_PARM         (VP_STS + 0x0049)
#define VP_MAX_MIN_PARM_M       "Parameter <max> must be greater than <min> value (ltx/vp)"
#define VP_INDEX_BOUNDS         (VP_STS + 0x004a)
#define VP_INDEX_BOUNDS_M       "Indexed array out of bounds (ltx/vp)"
#define VP_V1_INC_PARM_1        (VP_STS + 0x004b)
#define VP_V1_INC_PARM_1_M      "Increment 1 must be 1 (ltx/vp)"
#define VP_V3_INC_PARM_1        (VP_STS + 0x004c)
#define VP_V3_INC_PARM_1_M      "Increment 3 must be 1 (ltx/vp)"
#define VP_LENGTH_POW2          (VP_STS + 0x004d)
#define VP_LENGTH_POW2_M        "Length must be to a power of two (ltx/vp)"
#define VP_FFT_SIZE             (VP_STS + 0x004e)
#define VP_FFT_SIZE_M           "FFT length must be in the range of 2 to 1048576 (ltx/vp)"
#define VP_MEM_ALLOC_BAD        (VP_STS + 0x004f)
#define VP_MEM_ALLOC_BAD_M      "Memory allocation error (ltx/vp)"
#define VP_SUNTC_DISABLE        (VP_STS + 0x0050)
#define VP_SUNTC_DISABLE_M      "Software VP_SUNTC cannot be disabled (ltx/vp)"
#define VP_BAD_BIF              (VP_STS + 0x0051)
#define VP_BAD_BIF_M            "VP bad BIF (ltx/vp)"
#define VP_NOT_PRESENT          (VP_STS + 0x0052)
#define VP_NOT_PRESENT_M        "Vector Processor Hardware not found (ltx/vp)"


#define SKY_TOUT                (VP_NOT_PRESENT)
#define SKY_FAIL                (VP_NOT_PRESENT + MAX_WAR_CONFIGS)

#define VP_SKYI_2K_TOUT         (SKY_TOUT + WARI_2K_SPDP)
#define VP_SKYI_2K_TOUT_M       "Timeout loading SKY Warrior I-2K (ltx/vp)"
#define VP_SKYI_8K_TOUT         (SKY_TOUT + WARI_8K_SPDP)
#define VP_SKYI_8K_TOUT_M       "Timeout loading SKY Warrior I-8K (ltx/vp)"
#define VP_SKYII_2KSP_TOUT      (SKY_TOUT + WARII_2K_SP)
#define VP_SKYII_2KSP_TOUT_M    "Timeout loading SKY Warrior II-2K SP (ltx/vp)"
#define VP_SKYII_8KSP_TOUT      (SKY_TOUT + WARII_8K_SP)
#define VP_SKYII_8KSP_TOUT_M    "Timeout loading SKY Warrior II-8K SP(ltx/vp)"
#define VP_SKYII_2KSPDP_TOUT    (SKY_TOUT + WARII_2K_SPDP)
#define VP_SKYII_2KSPDP_TOUT_M  "Timeout loading SKY Warrior II-2K SPDP(ltx/vp)"
#define VP_SKYII_8KSPDP_TOUT    (SKY_TOUT + WARII_8K_SPDP)
#define VP_SKYII_8KSPDP_TOUT_M  "Timeout loading SKY Warrior II-8K SPDP(ltx/vp)"
#define VP_SKY3_8KSPDP_TOUT     (SKY_TOUT + WAR3_8K_SPDP)
#define VP_SKY3_8KSPDP_TOUT_M   "Timeout loading SKY Warrior III-8K SPDP(ltx/vp)"
#define VP_SKY_SIM_TOUT         (SKY_TOUT + WAR_SIMULATOR)
#define VP_SKY_SIM_TOUT_M       "Timeout loading SKY Warrior Simulator (ltx/vp)"

#define VP_SKYI_2K_FAIL         (SKY_FAIL + WARI_2K_SPDP)
#define VP_SKYI_2K_FAIL_M       "SKY Warrior I-2K failed diagnostics (ltx/vp)"
#define VP_SKYI_8K_FAIL         (SKY_FAIL + WARI_8K_SPDP)
#define VP_SKYI_8K_FAIL_M       "SKY Warrior I-8K failed diagnostics  (ltx/vp)"
#define VP_SKYII_2KSP_FAIL      (SKY_FAIL + WARII_2K_SP)
#define VP_SKYII_2KSP_FAIL_M    "SKY Warrior II-2K SP failed diagnostics (ltx/vp)"
#define VP_SKYII_8KSP_FAIL      (SKY_FAIL + WARII_8K_SP)
#define VP_SKYII_8KSP_FAIL_M    "SKY Warrior II-8K SP failed diagnostics (ltx/vp)"
#define VP_SKYII_2KSPDP_FAIL    (SKY_FAIL + WARII_2K_SPDP)
#define VP_SKYII_2KSPDP_FAIL_M  "SKY Warrior II-2K SPDP failed diagnostics (ltx/vp)"
#define VP_SKYII_8KSPDP_FAIL    (SKY_FAIL + WARII_8K_SPDP)
#define VP_SKYII_8KSPDP_FAIL_M  "SKY Warrior II-8K SPDP failed diagnostics (ltx/vp)"
#define VP_SKY3_8KSPDP_FAIL     (SKY_FAIL + WAR3_8K_SPDP)
#define VP_SKY3_8KSPDP_FAIL_M   "SKY Warrior III-8K SPDP failed diagnostics (ltx/vp)"
#define VP_SKY_SIM_FAIL         (SKY_FAIL + WAR_SIMULATOR)
#define VP_SKY_SIM_FAIL_M       "SKY Warrior Simulator failed diagnostics (ltx/vp)"

#define VP_SKY3_NPLACE          (SKY_FAIL + WAR_SIMULATOR + 1)
#define VP_SKY3_NPLACE_M        "Illegal in-place operation requested (ltx/vp)"
#define VP_SKY3_ERR_A64         (SKY_FAIL + WAR_SIMULATOR + 2)
#define VP_SKY3_ERR_A64_M       "data not 64 bit aligned (ltx/vp)"
#define VP_SKY3_ERR_NOINIT      (SKY_FAIL + WAR_SIMULATOR + 3)
#define VP_SKY3_ERR_NOINIT_M    "Sky Warrior III-8K not intialized (ltx/vp)"
#define VP_SKY3_ERR_CHAINOFF    (SKY_FAIL + WAR_SIMULATOR + 4)
#define VP_SKY3_ERR_CHAINOFF_M  "Sky Warrior III-8K Chain off error (ltx/vp)"
#define VP_SKY3_ERR_CHAINON     (SKY_FAIL + WAR_SIMULATOR + 5)
#define VP_SKY3_ERR_CHAINON_M   "Sky Warrior III-8K Chain on error (ltx/vp)"
/*******************************************************************************/

#define VP_ILL_ERR_MSG_NUMBER   (VP_SKY3_ERR_CHAINON + 1)
#define VP_ILL_ERR_MSG_NUMBER_M "illegal error message number in vpi_err (intern/vp)"

#ifdef _LTX_CXX
    }
#endif

#endif /* VP_STS_H */

