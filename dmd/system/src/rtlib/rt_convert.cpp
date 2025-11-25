
#if 0
$Header$

/******************************************************************
 *  Module:     rt_convert.c
 *  Author:     Yingdong Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the runtime library for Kalos
 *              various utility and internal functions
 ******************************************************************/


$Log$
#endif

#include <math.h>
#include <string.h>
//#include "rt_internal.h"
//##ModelId=3FCF75A30270
#include "rt_system.h"

/************************************************************************
 *
 *                   KALOS CONVERSION TABLE
 *
 * set/get formal parameters are input in the following conventions:
 *    voltage:      uV
 *    current:      nA
 *    impedance:    Ohm
 *    time:         pS
 *    temperature:  C
 * 
 * one of the drawback of I960CA is the lack of the fp hardware, to work
 * around this, all in/out of runtime are using INT type, except the 
 * following:
 *    Timer (REAL in pS)
 *
 * In K2 the conversion for voltage, current and time in fundamental units of
 * V, A and S is also provided  
 ************************************************************************/

/* analog sub-system having different of hardware encoding */
#define BIT8        (1<<0)      /* 8 bit wide entity      */  
#define BIT16       (1<<1)      /* 16 bit wide entity     */
#define BIT32       (1<<2)      /* 32 bit wide entity     */
#define TWO_COMP    (1<<3)      /* two's compliment       */
#define OFF_BINY    (1<<4)      /* offset binary          */

/* composite type */
#define BIT16_TWO_COMP     (BIT16 | TWO_COMP)
#define BIT32_TWO_COMP     (BIT32 | TWO_COMP)
#define BIT16_OFF_BINY     (BIT16 | OFF_BINY)

#define N_A     0

/* In K2 integer Lsb is taken out of the structure, since all the
the lsbs are real numbers now */

typedef struct {
  INT type;
  REAL rLsb;
  REAL offset;
  REAL fLsb;
  REAL foffset;
} ConvTbl;


static  ConvTbl convTbl[] = 
{
/***********************************************************
 *    type            rLsb     offset    fLsb       foffset*
 **********************************************************/
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 0:  RT_CONV_TG_TSET        = 19.53125pS */
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 1:  RT_CONV_TG_PER         = 19.53125pS */
  {BIT32 | TWO_COMP, 19.53125, 0.0,    19.53125e-12, 0.0}, /* 2:  RT_CONV_TG_CAL         = 19.53125pS */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 3:  RT_CONV_PE_VIH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 4:  RT_CONV_PE_VIL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 5:  RT_CONV_PE_VOH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 6:  RT_CONV_PE_VOL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 7:  RT_CONV_PE_IOH         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 8:  RT_CONV_PE_IOL         = 183.1055uV */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 9:  RT_CONV_PE_VTH         = 183.1055uV */
  {BIT16 | OFF_BINY, 366.2109, 4.0e+6, 366.2109e-6,  4.0}, /* 10: RT_CONV_PE_VHH         = 366.2109uV */
  {BIT16 | OFF_BINY, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 11: RT_CONV_PMU_FV         = 305uV      */
  {BIT16 | TWO_COMP, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 12: RT_CONV_PMU_MV         = 305uV      */
  {BIT16 | OFF_BINY, 152.588,  0.0,    152.588e-6,   0.0}, /* 13: RT_CONV_PMU_FFV        = 153uV      */
  {BIT16 | OFF_BINY, 0.076295, 0.0,    76.295e-12,   0.0}, /* 14: RT_CONV_PMU_FI_2D5UA   = 0.076295nA */
  {BIT16 | OFF_BINY, 0.76295,  0.0,    762.95e-12,   0.0}, /* 15: RT_CONV_PMU_FI_25UA    = 0.76295nA  */
  {BIT16 | OFF_BINY, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 16: RT_CONV_PMU_FI_250UA   = 7.6295nA   */
  {BIT16 | OFF_BINY, 76.295,   0.0,    76.295e-9,    0.0}, /* 17: RT_CONV_PMU_FI_2D5MA   = 76.295nA   */
  {BIT16 | OFF_BINY, 762.95,   0.0,    762.95e-9,    0.0}, /* 18: RT_CONV_PMU_FI_25MA    = 762.95nA   */
  {BIT16 | TWO_COMP, 0.076295, 0.0,    76.295e-12,   0.0}, /* 19: RT_CONV_PMU_MI_2D5UA   = 0.076295nA */
  {BIT16 | TWO_COMP, 0.76295,  0.0,    762.95e-12,   0.0}, /* 20: RT_CONV_PMU_MI_25UA    = 0.76295nA  */
  {BIT16 | TWO_COMP, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 21: RT_CONV_PMU_MI_250UA   = 7.6295nA   */
  {BIT16 | TWO_COMP, 76.295,   0.0,    76.295e-9,    0.0}, /* 22: RT_CONV_PMU_MI_2D5MA   = 76.295nA   */
  {BIT16 | TWO_COMP, 762.95,   0.0,    762.95e-9,    0.0}, /* 23: RT_CONV_PMU_MI_25MA    = 762.95nA   */
  {BIT16 | TWO_COMP, 152.588,  0.0,    152.588e-6,   0.0}, /* 24: RT_CONV_ADC_X1         = 153uV      */
  {BIT16 | TWO_COMP, 15.2588,  0.0,    15.2588e-6,   0.0}, /* 25: RT_CONV_ADC_X10        = 15.3uV     */
  {BIT16 | TWO_COMP, 305.176,  5.0e+6, 305.176e-6,   5.0}, /* 26: RT_CONV_PMU_VLIM       = 305uV      */
  {BIT16 | TWO_COMP, 0.076295, 0.0,    76.295e-12,   0.0}, /* 27: RT_CONV_PMU_ILIM_2D5UA = 0.076295nA */
  {BIT16 | TWO_COMP, 0.76295,  0.0,    762.95e-12,   0.0}, /* 28: RT_CONV_PMU_ILIM_25UA  = 0.76295nA  */
  {BIT16 | TWO_COMP, 7.6295,   0.0,    7.6295e-9,    0.0}, /* 29: RT_CONV_PMU_ILIM_250UA = 7.6295nA   */
  {BIT16 | TWO_COMP, 76.295,   0.0,    76.295e-9,    0.0}, /* 30: RT_CONV_PMU_ILIM_2D5MA = 76.295nA   */
  {BIT16 | TWO_COMP, 762.95,   0.0,    762.95e-9,    0.0}, /* 31: RT_CONV_PMU_ILIM_25MA  = 762.95nA   */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 32: RT_CONV_VCC_VOLT       = 183.1055uV */
  {BIT16 | OFF_BINY, 366.2109, 4.0e+6, 366.2109e-6,  4.0}, /* 33: RT_CONV_VPP_VOLT       = 366.2109uV */
  {BIT16 | OFF_BINY, 18310.55, 2.0e+8, 18310.55e-9,  0.2}, /* 34: RT_CONV_VCC_ILIMIT     = 18310.55nA */
  {BIT16 | OFF_BINY, 1831.055, 2.0e+7, 1831.055e-9, 0.02}, /* 35: RT_CONV_VPP_ILIMIT     = 1831.055nA */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | OFF_BINY, 36621.09, 4.0e+8, 36621.09e-9,  0.4}, /* 36:  RT_CONV_VCC_ICOMP   = 36621.09nA   */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | OFF_BINY, 3662.109, 4.0e+7, 3662.109e-9, 0.04}, /* 37:  RT_CONV_VPP_ICOMP   = 3662.109nA   */
  {BIT16 | OFF_BINY, 183.1055, 2.0e+6, 183.1055e-6,  2.0}, /* 38:  RT_CONV_CLAMP_VOLT  = 183.1055uV   */
  {BIT16 | OFF_BINY, 36621.09, 4.0e+8, 36621.09e-9,  0.4}, /* 39:  RT_CONV_CLAMP_ALRM  = 36621.09nA   */
  {BIT16 | TWO_COMP, 15258.8,  0.0,    15.2588e-6,   0.0}, /* 40:  RT_CONV_VCC_MON = 15258.8nA        */
  /*the following factor is adjusted for the 100 mA DPS*/
  {BIT16 | TWO_COMP, 1525.88,  0.0,    1.52588e-6,   0.0}, /* 41:  RT_CONV_VPP_MON = 1525.88nA        */
  {BIT16 | TWO_COMP, 15258.8,  0.0,    15.2588e-6,   0.0}, /* 42:  RT_CONV_CLAMP_MON = 15258.8nA      */
  {BIT32 | TWO_COMP, 10000.0,  0.0,    10.0e-9,      0.0}, /* 43:  RT_CONV_TIMER = 10ns (10000ps)     */
  {BIT32 | TWO_COMP, 0.002328, 0.0,    2.32831e-9,   0.0}, /* 43:  RT_CONV_ADC_HIRES     = 2.328 nV   */
};


/*
For KII, the timing lsb is 19.53125ps. The 'int' lsb would be
either 20ps or 19ps creating an error of 2.4% or 2.72% respectively,
This creates lsb worth of error at 800ps, 2 lsb error at 1.6ns, 4lsb
error at 3.2ns and by the time we set timing (per or edge) to above
10ns, the error grows to 16 lsb, hence the special processing
for timing values
OC 8/2/01 
*/
/* Since there is no int lsb any more in K2, the following function just
convert int value to real and do the calculation, however keep the interface
same as K1*/

STATUS
rt_conv_int_to_kalos(RtConvKey key, INT val, UINT *data) 
{
  double fval ;
  int counts;

  ASSERT(data);

  switch ( key ) {
	default:
		counts = (int) floor /* Offset binary */
  		 (0x8000 + 0.5 + ((REAL)val - convTbl[key].offset) / convTbl[key].rLsb);

		if (counts & 0xffff0000)	/* eliminate rollover */
		  counts = counts > 0 ? 0xffff : 0;
		
		 /*   All the levels and PMU force DAC take offset binary value.  
			Everything else wants twos complement. */
		if (!(convTbl[key].type & OFF_BINY))
		  counts ^= 0x8000;
		*data = (UINT) counts;
		break;

	case RT_CONV_TG_TSET : /* actual lsb is 19.53125ps */
	case RT_CONV_TG_PER :
	case RT_CONV_TG_CAL :
		fval = (double) val ;
		fval /= (RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12) ;
		*data = (int)(fval + .5) ; 
		break;
  }

  return OK;
}


STATUS 
rt_conv_kalos_to_int(RtConvKey key, UINT data, INT *val) 
{
  double fval ;
  REAL lsb, realval;
  lsb = convTbl[key].rLsb;
  
  ASSERT(val);


  switch ( key ) {
	default:
	  if (convTbl[key].type == BIT16_OFF_BINY) {
		data = (unsigned short) data ^ 0x8000;
		realval = (short) data * lsb;
		}
	  else if (convTbl[key].type == BIT16_TWO_COMP)
		realval = (short) data * lsb;
	  else 
		realval = data * lsb;

	  if (convTbl[key].offset != 0.0)
		realval += convTbl[key].offset;

	  /* redirect the -61uV value to 0V (hardware value 0x5555) to let the
	    ShowBiz level view to display 0V. This problem is caused by 0V DOES
		NOT corresponding to any hardware values in K2 level systems (-61uV 
		is the cloest one). Right now this change will be only in this 
	    conversion function: rt_conv_kalos_to_int()  */
	  
	  *val=(fabs(realval)<(lsb*0.5))? 0 : (INT) realval;
	  break;
	case RT_CONV_TG_TSET :
	case RT_CONV_TG_PER :
	case RT_CONV_TG_CAL :
		fval = data * RtActivePeriod::Instance()->getActivePeriodLSB() * 1e12 + .5 ;
		*val = (int)(fval) ;
		break;
  }
  return OK;
}


STATUS
rt_conv_real_to_kalos(RtConvKey key, REAL val, UINT *data) 
{
  REAL lsb = convTbl[key].rLsb;

  ASSERT(data);

  if (convTbl[key].offset != 0.0)
    val -= convTbl[key].offset;
  
  *data = (val>0) ? (UINT)(val/lsb + 0.5) : (UINT)(val/lsb - 0.5);

  /* 
   * PMU force DAC is in offset binary, need to invert the msb
   * to covert to two's complement. 
   */
  if (convTbl[key].type & OFF_BINY)
    *data = (UINT) ((unsigned short)(short) *data ^ 0x8000);

  return OK;
}


STATUS 
rt_conv_kalos_to_real(RtConvKey key, UINT data, REAL *val) 
{
  REAL lsb =  convTbl[key].rLsb;

  ASSERT(val);

  /* 
   * PMU force DAC is in offset binary, need to invert the msb
   * to covert to two's complement. 
   */
  if (convTbl[key].type == BIT16_OFF_BINY) {
    data = (unsigned short) data ^ 0x8000;
    *val = (short) data * lsb;
  }
  else if (convTbl[key].type == BIT16_TWO_COMP)
    *val = (short) data * lsb;
  else 
    *val = data * lsb;

  if (convTbl[key].offset != 0.0)
    *val += convTbl[key].offset;

  return OK;
}






