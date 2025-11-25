/* math_sts.h - contains status codes and messages from math routines
 */
/*
 *             Copyright 1986, LTX Corporation, Westwood, MA
 */
/* Assumes:
 *
 *  "include/status.h"
 */
/*
 *  REVISION HISTORY:   (Most Recent First)
 *  
 *  02/12/00    cheil   Changed text message associated with MATH_UNDEFINED_ERROR.
 *                      Instead of "undefined math error", we now say "operand error"
 *  10/22/92    pk      add MATH_UNDEFINED_ERROR
 *  04-06-92    FLB     Moved MATH_NEG_WAIT and MATH_BAD_IL from here to tc_sts.h
 *                          because they are system level errors which have nothing
 *                          to do with MATH.  Also changed them to TC_.
 *  02-20-89    ALEX    Added MATH_BAD_VEC_LEN
 *
 */

#define MATH_OVERFLOW           (MATH_STS + 0x0001)
#define MATH_OVERFLOW_M         "overflow (ltx/math)"
#define MATH_UNDERFLOW          (MATH_STS + 0x0002)
#define MATH_UNDERFLOW_M        "underflow (ltx/math)"  
#define MATH_DIV_ZERO           (MATH_STS + 0x0003)
#define MATH_DIV_ZERO_M         "divide by zero (ltx/math)"  

#define MATH_BAD_INDEX          (MATH_STS + 0x0004)
#define MATH_BAD_INDEX_M        "bad index (ltx/math)"  
#define MATH_BAD_SQRT_RNG       (MATH_STS + 0x0005)
#define MATH_BAD_SQRT_RNG_M     "bad square root range (ltx/math)"  
#define MATH_BAD_TRIG_RNG       (MATH_STS + 0x0006)
#define MATH_BAD_TRIG_RNG_M     "bad trig range (ltx/math)"  
#define MATH_BAD_LOG_RNG        (MATH_STS + 0x0007)
#define MATH_BAD_LOG_RNG_M      "bad log range (ltx/math)"  
#define MATH_BAD_POW_RNG        (MATH_STS + 0x0008)
#define MATH_BAD_POW_RNG_M      "bad power range (ltx/math)"  
#define MATH_BAD_SET_RNG        (MATH_STS + 0x0009)
#define MATH_BAD_SET_RNG_M      "bad set range (ltx/math)"  

#define MATH_BAD_FFT_LEN        (MATH_STS + 0x000A)
#define MATH_BAD_FFT_LEN_M      "bad FFT length (ltx/math)"
#define MATH_COMPAND_ERR        (MATH_STS + 0x000B)
#define MATH_COMPAND_ERR_M      "companding error (ltx/math)"
                                                  
#define MATH_BAD_CHAR           (MATH_STS + 0x000C)
#define MATH_BAD_CHAR_M         "illegal character in conversion (ltx/math)"

#define MATH_BAD_FP_OPER        (MATH_STS + 0x000F)
#define MATH_BAD_FP_OPER_M      "floating-point operand error (ltx/math)"

#define MATH_BAD_VEC_LEN        (MATH_STS + 0x0010)
#define MATH_BAD_VEC_LEN_M      "bad vector length (ltx/math)"  

#define MATH_UNDEFINED_ERROR    (MATH_STS + 0x0011)
#define MATH_UNDEFINED_ERROR_M  "operand error (ltx/math)"

#define MATH_FRAC_BAD_NR_BITS   (MATH_STS + 0x0012)
#define MATH_FRAC_BAD_NR_BITS_M "illegal number of bits (ltx/math)"

#define MATH_FRAC_INVALID_DATA  (MATH_STS + 0x0013)
#define MATH_FRAC_INVALID_DATA_M "data out of legal range (-scale_factor, +scale_factor) (ltx/math)"

#define MATH_FRAC_INTERNAL_ERR  (MATH_STS + 0x0014)
#define MATH_FRAC_INTERNAL_ERR_M "fractional/floating point conversion internal error (ltx/math)"

#define MATH_LIST_BAD_INDEX     (MATH_STS + 0x0015)
#define MATH_LIST_BAD_INDEX_M   "index cannot exceed current list length by more than one (ltx/math)"  

#define MATH_FLIP_BIT_ILL_MSB   (MATH_STS + 0x0016)
#define MATH_FLIP_BIT_ILL_MSB_M "illegal value of msb parameter (ltx/math)"

#define MATH_FLIP_BIT_ILL_LSB   (MATH_STS + 0x0017)
#define MATH_FLIP_BIT_ILL_LSB_M "illegal value of lsb parameter (ltx/math)"

#define MATH_FLIP_BIT_MSB_GT    (MATH_STS + 0x0018)
#define MATH_FLIP_BIT_MSB_GT_M  "msb parameter must be greater than lsb (ltx/math)"

#define MATH_OFDM_EVM_SIZE_NE   (MATH_STS + 0x0019)
#define MATH_OFDM_EVM_SIZE_NE_M "the length of the input array and the reference array must be the same (ltx/math)"

#define MATH_OFDM_EVM_PWR_2     (MATH_STS + 0x001a)
#define MATH_OFDM_EVM_PWR_2_M   "the length of the input array must be a power of 2 (ltx/math)"

#define MATH_OFDM_EVM_CONST_TOO_SMALL   (MATH_STS + 0x001b)
#define MATH_OFDM_EVM_CONST_TOO_SMALL_M "constellation array is too small (ltx/math)"

#define MATH_OFDM_EVM_TOO_MANY_SYM      (MATH_STS + 0x001c)
#define MATH_OFDM_EVM_TOO_MANY_SYM_M    "input array is not long enough for specified nr of symbols (ltx/math)"

#define MATH_FFT_INTERNAL_ERROR      (MATH_STS + 0x001d)
#define MATH_FFT_INTERNAL_ERROR_M    "FFT internal error (ltx/math)"

#define MATH_HISTOGRAM_ERROR      (MATH_STS + 0x001e)
#define MATH_HISTOGRAM_ERROR_M    "data point outside range of array (ltx/math)"

#define MATH_NEG_VALUE_ERROR      (MATH_STS + 0x001f)
#define MATH_NEG_VALUE_ERROR_M    "data point with negative value is not legal here (ltx/math)"

#define MATH_SETTLING_TIME_CALC  (MATH_STS + 0x0020)
#define MATH_SETTLING_TIME_CALC_M "the length of the level_vs_time array must be equal to the data_array (ltx/math)"

#define MATH_SETTLING_WHICH_CALC  (MATH_STS + 0x0021)
#define MATH_SETTLING_WHICH_CALC_M "the valid options for which_calc are 1 or 2: 1 = Level settling  2 = Freq settling (ltx/math)"

#define MATH_SETTLING_SMOOTH_SZ  (MATH_STS + 0x0022)
#define MATH_SETTLING_SMOOTH_SZ_M "smooth size must be greater than or equal to zero and less than n-1(ltx/math)"

#define MATH_SETTLING_SAMPLE_FREQ  (MATH_STS + 0x0023)
#define MATH_SETTLING_SAMPLE_FREQ_M "sample freq must be a positive number(ltx/math)"

#define MATH_SETTLING_SETTLED_PCT  (MATH_STS + 0x0024)
#define MATH_SETTLING_SETTLED_PCT_M "settled pct must be between zero and one hundred(ltx/math)"

#define MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR      (MATH_STS + 0x0025)
#define MATH_ARRAY_LENGTH_LESS_THAN_8_ERROR_M    "input array length less than 8.  Must be 8 or greater (ltx/math)"

#define MATH_ARRAY_LENGTH_ODD_ERROR      (MATH_STS + 0x0026)
#define MATH_ARRAY_LENGTH_ODD_ERROR_M    "input array length must be even (ltx/math)"

#define MATH_SETUP_SAMPLE_RATE  		(MATH_STS + 0x0027)
#define MATH_SETUP_SAMPLE_RATE_M 		"sample rate must be greater than 0.0"

#define MATH_SETUP_SAMPLE_FREQ  		(MATH_STS + 0x0028)
#define MATH_SETUP_SAMPLE_FREQ_M 		"freq must be greater than 0.0"

/* Back Compatibility */

#define TRAP_OVERFLOW           MATH_OVERFLOW     
#define TRAP_UNDERFLOW          MATH_UNDERFLOW    
#define TRAP_DIV_ZERO           MATH_DIV_ZERO     

#define TRAP_BAD_INDEX          MATH_BAD_INDEX    

#define TRAP_BAD_SQRT_RNG       MATH_BAD_SQRT_RNG 
#define TRAP_BAD_TRIG_RNG       MATH_BAD_TRIG_RNG 
#define TRAP_BAD_LOG_RNG        MATH_BAD_LOG_RNG  
#define TRAP_BAD_POW_RNG        MATH_BAD_POW_RNG  
#define TRAP_BAD_SET_RNG        MATH_BAD_SET_RNG  

#define TRAP_BAD_FFT_LEN        MATH_BAD_FFT_LEN
#define TRAP_COMPAND_ERR        MATH_COMPAND_ERR

