#if 0
$Header$

/******************************************************************
 *  Module:     rt_cal.c
 *  Author:     Yingdong Li
 *  	        Copyright 1996, Credence System, Inc.
 *  Purpose:    This file contains the runtime library for kalos
 *              calset and calset "C" hooks
 *	OC			 - K96 support
 ******************************************************************/
/* Edit History
	EG 03/25/03 Add transferring of the control struture for
				the CAL_RAM engine in rt_(un)pack_slice_data()
*/
$Log$
#endif


#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#include "rt_cal.h"
#include "rt_i960.h"

/* default cal data structures */
CalExtRefStruct calExtRefDefault = {
/*---------------------------------------------------------*/
/* vRef  iRef[0]  iRef[1]  iRef[2]  iRef[3]  iRef[4]  */
/*---------------------------------------------------------*/
  0x800, {2.5e-6,  2.5e-5,  2.5e-4,  2.5e-3,  2.5e-2},  FALSE};

CalPmuStruct calPmuDefault = {0x800, 0x800, 0x800, 0x800, 0x80, 0x80, FALSE};
CalLvlStruct calLvlDefault = {0x2000, 0x1000, FALSE};
CalCapStruct calCapDefault = {40.0, FALSE};    /*40pF*/
CalImonStruct calImonDefault = {1.0, 0.0, FALSE};

CalCvrnStruct calCvrnDefault = {	/* _tt 10ps, 127ps */
	{	00000, 0X002, 0X004, 0X006, 0X008, 0X00A, 0X00C, 0X021,
		0X023, 0X025, 0X027, 0X029, 0X02B, 0X040, 0X042, 0X044,
		0X046, 0X048, 0X04A, 0X04C, 0X061, 0X063, 0X065, 0X067,
		0X069, 0X06B, 0X080, 0X082, 0X084, 0X086, 0X088, 0X08A,
		0X08C, 0X0A1, 0X0A3, 0X0A5, 0X0A7, 0X0A9, 0X0AB, 0X0C0,
		0X0C2, 0X0C4, 0X0C6, 0X0C8, 0X0CA, 0X0CC, 0X0E1, 0X0E3,
		0X0E5, 0X0E7, 0X0E9, 0X0EB, 0X100, 0X102, 0X104, 0X106,
		0X108, 0X10A, 0X10C, 0X121, 0X123, 0X125, 0X127, 0X129,
		0X12B, 0X140, 0X142, 0X144, 0X146, 0X148, 0X14A, 0X14C,
		0X161, 0X163, 0X165, 0X167, 0X169, 0X16B, 0X180, 0X182,
		0X184, 0X186, 0X188, 0X18A, 0X18C, 0X1A1, 0X1A3, 0X1A5,
		0X1A7, 0X1A9, 0X1AB, 0X1C0, 0X1C2, 0X1C4, 0X1C6, 0X1C8,
		0X1CA, 0X1CC, 0X1E1, 0X1E3, 0X1E5, 0X1E7, 0X1E9, 0X1EB,
		0X200, 0X202, 0X204, 0X206, 0X208, 0X20A, 0X1F8, 0X221,
		0X223, 0X225, 0X227, 0X229, 0X22B, 0X240, 0X242, 0X244,
		0X246, 0X248, 0X24A, 0X238, 0X261, 0X263, 0X265, 0X267 },
  FALSE
};

CalTlsbTime calCalRegDefault = { DEF_VAL_CAL_REG, FALSE };

/* CALIBRATION SETS, ORIGINAL KALOS CAL CACHE */

/*Ext Calset, PMU cal numbers derived and programmed on a test bench*/
CalExtRefStruct calExtRef;

/* * PMU Calset */
CalPmuStruct calPmuAdc[N_OMNI];		/* adc */
CalPmuStruct calPmuMv[N_OMNI];		/* measure voltage */
CalPmuStruct calPmuFv[N_OMNI];		/* force voltage */
CalPmuStruct calPmuMi[N_OMNI][5];	/* measure current */
CalPmuStruct calPmuFi[N_OMNI][5];	/* force current */
CalPmuStruct calPmuFFv[N_OMNI];		/* fast force voltage */

/* * Level Calset */
CalLvlStruct calVIH[N_OMNI_CHNL];
CalLvlStruct calVIL[N_OMNI_CHNL];
CalLvlStruct calVOH[N_OMNI_CHNL];
CalLvlStruct calVOL[N_OMNI_CHNL];
CalLvlStruct calIOH[5][N_OMNI_CHNL];
CalLvlStruct calIOHPoint[3][N_OMNI_CHNL];
CalLvlStruct calIOL[5][N_OMNI_CHNL];
CalLvlStruct calIOLPoint[3][N_OMNI_CHNL];
CalLvlStruct calVT[N_OMNI_CHNL];
CalLvlStruct calVIHH[N_OMNI_CHNL];

/** PE capacitance */
CalCapStruct calCap[N_OMNI_CHNL];

/* * DPS Calset */
CalLvlStruct calVCC0Main;
CalLvlStruct calVCC0Alt;
CalLvlStruct calVCC0Ilocmp;
CalLvlStruct calVCC0Ihicmp;
CalLvlStruct calVCC0Ilimit;
CalImonStruct calVCC0Imon[N_OMNI];

CalLvlStruct calVCC1Main;
CalLvlStruct calVCC1Alt;
CalLvlStruct calVCC1Ilocmp;
CalLvlStruct calVCC1Ihicmp;
CalLvlStruct calVCC1Ilimit;
CalImonStruct calVCC1Imon[N_OMNI];

CalLvlStruct calVPP0Main;
CalLvlStruct calVPP0Alt;
CalLvlStruct calVPP0Ilocmp;
CalLvlStruct calVPP0Ihicmp;
CalLvlStruct calVPP0Ilimit;
CalImonStruct calVPP0Imon[N_OMNI];

CalLvlStruct calVPP1Main;
CalLvlStruct calVPP1Alt;
CalLvlStruct calVPP1Ilocmp;
CalLvlStruct calVPP1Ihicmp;
CalLvlStruct calVPP1Ilimit;
CalImonStruct calVPP1Imon[N_OMNI];

/* * Channel Clamps Calset */
CalLvlStruct calVCHMain;
CalLvlStruct calVCHAlt;
CalLvlStruct calVCHAlrm;
CalImonStruct calVCHImon[N_OMNI];

CalLvlStruct calVCLMain;
CalLvlStruct calVCLAlt;
CalLvlStruct calVCLAlrm;
CalImonStruct calVCLImon[N_OMNI];

/* * CVRN RAM */
CalCvrnStruct F_CvrnChan [N_OMNI_CHNL]	  [2]	[N_TIMING_EDGES];
CalCvrnStruct F_CvrnUtil [N_OMNI_UTCHNL] [2]	[N_TIMING_EDGES];

static RtAddress CVRN_R[2][4] = {
	{R_TG_A_DRV_VRN_CAL_RAM, R_TG_B_DRV_VRN_CAL_RAM, R_TG_C_DRV_VRN_CAL_RAM, R_TG_D_DRV_VRN_CAL_RAM},
	{R_TG_A_EXP_VRN_CAL_RAM, R_TG_B_EXP_VRN_CAL_RAM, R_TG_C_EXP_VRN_CAL_RAM, R_TG_D_EXP_VRN_CAL_RAM}
};



/***** CAL RAM *****/
CalTlsbTime F_CAL_RAM_MUX_OFF	[N_SLICES_x18] [N_OMNI_CHNL] [4] [TG_FMT_IN_SIZE];
CalTlsbTime F_CAL_RAM_MUX_ON 	[N_SLICES_x18] [N_OMNI_CHNL] [4] [TG_FMT_IN_SIZE];


/***** CAL REG *****/
CalTlsbTime F_CalRegChan	   [N_OMNI_CHNL]	 [2]	[N_TIMING_EDGES];
CalTlsbTime F_CalRegUtil	   [N_OMNI_UTCHNL]	 [2]	[N_TIMING_EDGES];

static RtAddress TG_CAL_R[2][4] = {
	{R_TG_A_DRV_CAL, R_TG_B_DRV_CAL, R_TG_C_DRV_CAL, R_TG_D_DRV_CAL},
	{R_TG_A_EXP_CAL, R_TG_B_EXP_CAL, R_TG_C_EXP_CAL, R_TG_D_EXP_CAL}
};


/***** TDR *****/
CalTlsbTime F_RiseTimeRef					   [N_OMNI_CHNL];
CalTlsbTime F_Paths				[N_SLICES_x18] [N_OMNI_CHNL];


/***** S2S *****/
T_S2S_By F_S2S_By[N_SLICES_x18][BY_MAX-BY4] =
{
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} },
	{ {0,{0,0}},{0,{0,0}},{0,{0,0}} }
};

/***** CLK10_CLK2P5 *****/

T_CLK10_CLK2P5 F_CLK10_CLK2P5_Chan[N_OMNI_CHNL];
T_CLK10_CLK2P5 F_CLK10_CLK2P5_Util[N_OMNI_UTCHNL];

T_CLK10_CLK2P5 F_CLK10_CLK2P5_Default = {0x140, 0, 0, (UINT) FALSE};




/* this function assumes (K96) that the 'main' cal buffer has the right stuff
   as per master/slave mode we happen to be in
*/
/*
 * gls 3/30/04
 */
#if 0
STATUS
rt_cal_ld_calPmu(UINT slice, CalsetEnum calset)
{
  UINT ix = slice - IC0;

  if (ix >= n_omni)
  {
    printf("rt_cal_ld_calPmu: Invalid slice\n");
    return ERROR;
  }
  /* A/D CMR calibration always loaded */
  Kwrite(slice, A_PMU_CMR_DAC0, calPmuAdc[ix].valid ? calPmuAdc[ix].mdac0 : calPmuDefault.mdac0);

  switch (calset) {
  case CAL_PMU_ADC:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuAdc[ix].valid ? calPmuAdc[ix].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuAdc[ix].valid ? calPmuAdc[ix].dac1 : calPmuDefault.dac1);
    break;
  case CAL_PMU_MV:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMv[ix].valid ? calPmuMv[ix].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMv[ix].valid ? calPmuMv[ix].dac1 : calPmuDefault.dac1);
    break;
  case CAL_PMU_FV:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFv[ix].valid ? calPmuFv[ix].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFv[ix].valid ? calPmuFv[ix].dac3 : calPmuDefault.dac3);
    break;
  case CAL_PMU_MI_RNG0:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMi[ix][0].valid ? calPmuMi[ix][0].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMi[ix][0].valid ? calPmuMi[ix][0].dac1 : calPmuDefault.dac1);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuMi[ix][0].valid ? calPmuMi[ix][0].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_MI_RNG1:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMi[ix][1].valid ? calPmuMi[ix][1].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMi[ix][1].valid ? calPmuMi[ix][1].dac1 : calPmuDefault.dac1);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuMi[ix][1].valid ? calPmuMi[ix][1].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_MI_RNG2:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMi[ix][2].valid ? calPmuMi[ix][2].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMi[ix][2].valid ? calPmuMi[ix][2].dac1 : calPmuDefault.dac1);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuMi[ix][2].valid ? calPmuMi[ix][2].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_MI_RNG3:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMi[ix][3].valid ? calPmuMi[ix][3].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMi[ix][3].valid ? calPmuMi[ix][3].dac1 : calPmuDefault.dac1);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuMi[ix][3].valid ? calPmuMi[ix][3].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_MI_RNG4:
    Kwrite(slice, A_PMU_CAL_DAC0, calPmuMi[ix][4].valid ? calPmuMi[ix][4].dac0 : calPmuDefault.dac0);
    Kwrite(slice, A_PMU_CAL_DAC1, calPmuMi[ix][4].valid ? calPmuMi[ix][4].dac1 : calPmuDefault.dac1);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuMi[ix][4].valid ? calPmuMi[ix][4].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FI_RNG0:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFi[ix][0].valid ? calPmuFi[ix][0].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFi[ix][0].valid ? calPmuFi[ix][0].dac3 : calPmuDefault.dac3);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuFi[ix][0].valid ? calPmuFi[ix][0].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FI_RNG1:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFi[ix][1].valid ? calPmuFi[ix][1].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFi[ix][1].valid ? calPmuFi[ix][1].dac3 : calPmuDefault.dac3);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuFi[ix][1].valid ? calPmuFi[ix][1].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FI_RNG2:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFi[ix][2].valid ? calPmuFi[ix][2].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFi[ix][2].valid ? calPmuFi[ix][2].dac3 : calPmuDefault.dac3);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuFi[ix][2].valid ? calPmuFi[ix][2].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FI_RNG3:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFi[ix][3].valid ? calPmuFi[ix][3].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFi[ix][3].valid ? calPmuFi[ix][3].dac3 : calPmuDefault.dac3);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuFi[ix][3].valid ? calPmuFi[ix][3].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FI_RNG4:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFi[ix][4].valid ? calPmuFi[ix][4].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFi[ix][4].valid ? calPmuFi[ix][4].dac3 : calPmuDefault.dac3);
    Kwrite(slice, A_PMU_CMR_DAC1, calPmuFi[ix][4].valid ? calPmuFi[ix][4].mdac1: calPmuDefault.mdac1);
    break;
  case CAL_PMU_FFV:
    Kwrite(slice, A_PMU_CAL_DAC2, calPmuFFv[ix].valid ? calPmuFFv[ix].dac2 : calPmuDefault.dac2);
    Kwrite(slice, A_PMU_CAL_DAC3, calPmuFFv[ix].valid ? calPmuFFv[ix].dac3 : calPmuDefault.dac3);
    break;
  default:
    printf("rt_cal_ld_calPmu: calset invalid\n");
    return ERROR;
    }

  return OK;
}

/*  Selecting IOH/IOL gain/offset ranges, the logic conditions are:

	       value < 1uA     use set0 (default calsets, doesn't exist)
  1uA   <= value < 3uA     use set1: CAL_LVL_IOH_PNT0 (1uA cal)
  3uA   <= value < 5uA     use set2: CAL_LVL_IOH_PNT1 (3uA cal)
  5uA   <= value < 6uA     use set3: CAL_LVL_IOH_PNT2 (5uA cal)
  6uA   <= value < 100uA   use set4: CAL_LVL_IOH_RNG0 (10uA, 100uA cal)
  100uA <= value < 1mA     use set5: CAL_LVL_IOH_RNG1 (100uA, 1mA cal)
  1mA   <= value < 10mA    use set6: CAL_LVL_IOH_RNG2 (1mA, 10mA cal)
  10mA  <= value           use set7: CAL_LVL_IOH_RNG3 (10mA, 15mA cal)

  There range selections are all done by ANC hardware
*/

STATUS
rt_cal_ld_calLvl(UINT lset, UINT vp, CalsetEnum calset)
{
  UINT i, chan, gain, offset, pinlist[N_BDCHNL+1];
  RtLvlReg reg;


  rt_aux_vp_to_pinlist(vp, pinlist, RT_VP_MAP_ANC);

  /* lset is a dummy for all the levels except IOH/IOL */

  lset=0;
  for (i=0; i<pinlist[0]; i++) {
    chan = pinlist[i+1];

    switch (calset) {
    case CAL_LVL_VIH:
      reg = RT_VIH;
      gain   = calVIH[chan].valid ? calVIH[chan].gain : calLvlDefault.gain;
      offset = calVIH[chan].valid ? calVIH[chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_VIL:
      reg = RT_VIL;
      gain   = calVIL[chan].valid ? calVIL[chan].gain : calLvlDefault.gain;
      offset = calVIL[chan].valid ? calVIL[chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_VOH:
      reg = RT_VOH;
      gain   = calVOH[chan].valid ? calVOH[chan].gain : calLvlDefault.gain;
      offset = calVOH[chan].valid ? calVOH[chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_VOL:
      reg = RT_VOL;
      gain   = calVOL[chan].valid ? calVOL[chan].gain : calLvlDefault.gain;
      offset = calVOL[chan].valid ? calVOL[chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_RNG0:
      lset = 3;
	  reg = RT_IOH;
      gain   = calIOH[0][chan].valid ? calIOH[0][chan].gain : calLvlDefault.gain;
      offset = calIOH[0][chan].valid ? calIOH[0][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_RNG1:
	  lset = 4;
      reg = RT_IOH;
      gain   = calIOH[1][chan].valid ? calIOH[1][chan].gain : calLvlDefault.gain;
      offset = calIOH[1][chan].valid ? calIOH[1][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_RNG2:
	  lset = 5;
      reg = RT_IOH;
      gain   = calIOH[2][chan].valid ? calIOH[2][chan].gain : calLvlDefault.gain;
      offset = calIOH[2][chan].valid ? calIOH[2][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_RNG3:
	  lset = 6;
      reg = RT_IOH;
      gain   = calIOH[3][chan].valid ? calIOH[3][chan].gain : calLvlDefault.gain;
      offset = calIOH[3][chan].valid ? calIOH[3][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_RNG4:
	  lset = 7;
      reg = RT_IOH;
      gain   = calIOH[4][chan].valid ? calIOH[4][chan].gain : calLvlDefault.gain;
      offset = calIOH[4][chan].valid ? calIOH[4][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_PNT0:
	  lset = 0;
      reg = RT_IOH;
      gain   = calIOHPoint[0][chan].valid ? calIOHPoint[0][chan].gain : calLvlDefault.gain;
      offset = calIOHPoint[0][chan].valid ? calIOHPoint[0][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_PNT1:
	  lset = 1;
      reg = RT_IOH;
      gain   = calIOHPoint[1][chan].valid ? calIOHPoint[1][chan].gain : calLvlDefault.gain;
      offset = calIOHPoint[1][chan].valid ? calIOHPoint[1][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOH_PNT2:
      lset = 2;
	  reg = RT_IOH;
      gain   = calIOHPoint[2][chan].valid ? calIOHPoint[2][chan].gain : calLvlDefault.gain;
      offset = calIOHPoint[2][chan].valid ? calIOHPoint[2][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_RNG0:
      lset = 3;
	  reg = RT_IOL;
      gain   = calIOL[0][chan].valid ? calIOL[0][chan].gain : calLvlDefault.gain;
      offset = calIOL[0][chan].valid ? calIOL[0][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_RNG1:
      lset = 4;
      reg = RT_IOL;
      gain   = calIOL[1][chan].valid ? calIOL[1][chan].gain : calLvlDefault.gain;
      offset = calIOL[1][chan].valid ? calIOL[1][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_RNG2:
      lset = 5;
      reg = RT_IOL;
      gain   = calIOL[2][chan].valid ? calIOL[2][chan].gain : calLvlDefault.gain;
      offset = calIOL[2][chan].valid ? calIOL[2][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_RNG3:
      lset = 6;
      reg = RT_IOL;
      gain   = calIOL[3][chan].valid ? calIOL[3][chan].gain : calLvlDefault.gain;
      offset = calIOL[3][chan].valid ? calIOL[3][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_RNG4:
	  lset = 7;
      reg = RT_IOL;
      gain   = calIOL[4][chan].valid ? calIOL[4][chan].gain : calLvlDefault.gain;
      offset = calIOL[4][chan].valid ? calIOL[4][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_PNT0:
      lset = 0;
      reg = RT_IOL;
      gain   = calIOLPoint[0][chan].valid ? calIOLPoint[0][chan].gain : calLvlDefault.gain;
      offset = calIOLPoint[0][chan].valid ? calIOLPoint[0][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_PNT1:
      lset = 1;
      reg = RT_IOL;
      gain   = calIOLPoint[1][chan].valid ? calIOLPoint[1][chan].gain : calLvlDefault.gain;
      offset = calIOLPoint[1][chan].valid ? calIOLPoint[1][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_IOL_PNT2:
      lset = 2;
      reg = RT_IOL;
      gain   = calIOLPoint[2][chan].valid ? calIOLPoint[2][chan].gain : calLvlDefault.gain;
      offset = calIOLPoint[2][chan].valid ? calIOLPoint[2][chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_VT:
      reg = RT_VT;
      gain   = calVT[chan].valid ? calVT[chan].gain : calLvlDefault.gain;
      offset = calVT[chan].valid ? calVT[chan].offset : calLvlDefault.offset;
      break;
    case CAL_LVL_VIHH:
      reg = RT_VIHH;
      gain   = calVIHH[chan].valid ? calVIHH[chan].gain : calLvlDefault.gain;
      offset = calVIHH[chan].valid ? calVIHH[chan].offset : calLvlDefault.offset;
      break;
    default:
      printf("rt_cal_ld_calLvl: calset invalid\n");
      return ERROR;
    }

    rt_dpram_set_gain(lset, chan, reg, gain);
    rt_dpram_set_offset(lset, chan, reg, offset);
  }

  return OK;
}


STATUS
rt_cal_ld_calDps(UINT lset, CalsetEnum calset)
{
  UINT gain, offset;

  switch (calset) {
  case CAL_VCC0_MAIN:
    gain   = calVCC0Main.valid ? calVCC0Main.gain : calLvlDefault.gain;
    offset = calVCC0Main.valid ? calVCC0Main.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC0, RT_DPS_MAIN, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC0, RT_DPS_MAIN, offset);
    break;
  case CAL_VCC0_ALT:
    gain   = calVCC0Alt.valid ? calVCC0Alt.gain : calLvlDefault.gain;
    offset = calVCC0Alt.valid ? calVCC0Alt.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC0, RT_DPS_ALT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC0, RT_DPS_ALT, offset);
    break;
  case CAL_VCC0_ILOCMP:
    gain   = calVCC0Ilocmp.valid ? calVCC0Ilocmp.gain : calLvlDefault.gain;
    offset = calVCC0Ilocmp.valid ? calVCC0Ilocmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC0, RT_DPS_ILOCMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC0, RT_DPS_ILOCMP, offset);
    break;
  case CAL_VCC0_IHICMP:
    gain   = calVCC0Ihicmp.valid ? calVCC0Ihicmp.gain : calLvlDefault.gain;
    offset = calVCC0Ihicmp.valid ? calVCC0Ihicmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC0, RT_DPS_IHICMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC0, RT_DPS_IHICMP, offset);
    break;
  case CAL_VCC0_ILIMIT:
    gain   = calVCC0Ilimit.valid ? calVCC0Ilimit.gain : calLvlDefault.gain;
    offset = calVCC0Ilimit.valid ? calVCC0Ilimit.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC0, RT_DPS_ILIMIT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC0, RT_DPS_ILIMIT, offset);
    break;
  case CAL_VCC1_MAIN:
    gain   = calVCC1Main.valid ? calVCC1Main.gain : calLvlDefault.gain;
    offset = calVCC1Main.valid ? calVCC1Main.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC1, RT_DPS_MAIN, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC1, RT_DPS_MAIN, offset);
    break;
  case CAL_VCC1_ALT:
    gain   = calVCC1Alt.valid ? calVCC1Alt.gain : calLvlDefault.gain;
    offset = calVCC1Alt.valid ? calVCC1Alt.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC1, RT_DPS_ALT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC1, RT_DPS_ALT, offset);
    break;
  case CAL_VCC1_ILOCMP:
    gain   = calVCC1Ilocmp.valid ? calVCC1Ilocmp.gain : calLvlDefault.gain;
    offset = calVCC1Ilocmp.valid ? calVCC1Ilocmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC1, RT_DPS_ILOCMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC1, RT_DPS_ILOCMP, offset);
    break;
  case CAL_VCC1_IHICMP:
    gain   = calVCC1Ihicmp.valid ? calVCC1Ihicmp.gain : calLvlDefault.gain;
    offset = calVCC1Ihicmp.valid ? calVCC1Ihicmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC1, RT_DPS_IHICMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC1, RT_DPS_IHICMP, offset);
    break;
  case CAL_VCC1_ILIMIT:
    gain   = calVCC1Ilimit.valid ? calVCC1Ilimit.gain : calLvlDefault.gain;
    offset = calVCC1Ilimit.valid ? calVCC1Ilimit.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VCC1, RT_DPS_ILIMIT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VCC1, RT_DPS_ILIMIT, offset);
    break;
  case CAL_VPP0_MAIN:
    gain   = calVPP0Main.valid ? calVPP0Main.gain : calLvlDefault.gain;
    offset = calVPP0Main.valid ? calVPP0Main.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP0, RT_DPS_MAIN, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP0, RT_DPS_MAIN, offset);
    break;
  case CAL_VPP0_ALT:
    gain   = calVPP0Alt.valid ? calVPP0Alt.gain : calLvlDefault.gain;
    offset = calVPP0Alt.valid ? calVPP0Alt.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP0, RT_DPS_ALT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP0, RT_DPS_ALT, offset);
    break;
  case CAL_VPP0_ILOCMP:
    gain   = calVPP0Ilocmp.valid ? calVPP0Ilocmp.gain : calLvlDefault.gain;
    offset = calVPP0Ilocmp.valid ? calVPP0Ilocmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP0, RT_DPS_ILOCMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP0, RT_DPS_ILOCMP, offset);
    break;
  case CAL_VPP0_IHICMP:
    gain   = calVPP0Ihicmp.valid ? calVPP0Ihicmp.gain : calLvlDefault.gain;
    offset = calVPP0Ihicmp.valid ? calVPP0Ihicmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP0, RT_DPS_IHICMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP0, RT_DPS_IHICMP, offset);
    break;
  case CAL_VPP0_ILIMIT:
    gain   = calVPP0Ilimit.valid ? calVPP0Ilimit.gain : calLvlDefault.gain;
    offset = calVPP0Ilimit.valid ? calVPP0Ilimit.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP0, RT_DPS_ILIMIT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP0, RT_DPS_ILIMIT, offset);
    break;
  case CAL_VPP1_MAIN:
    gain   = calVPP1Main.valid ? calVPP1Main.gain : calLvlDefault.gain;
    offset = calVPP1Main.valid ? calVPP1Main.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP1, RT_DPS_MAIN, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP1, RT_DPS_MAIN, offset);
    break;
  case CAL_VPP1_ALT:
    gain   = calVPP1Alt.valid ? calVPP1Alt.gain : calLvlDefault.gain;
    offset = calVPP1Alt.valid ? calVPP1Alt.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP1, RT_DPS_ALT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP1, RT_DPS_ALT, offset);
    break;
  case CAL_VPP1_ILOCMP:
    gain   = calVPP1Ilocmp.valid ? calVPP1Ilocmp.gain : calLvlDefault.gain;
    offset = calVPP1Ilocmp.valid ? calVPP1Ilocmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP1, RT_DPS_ILOCMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP1, RT_DPS_ILOCMP, offset);
    break;
  case CAL_VPP1_IHICMP:
    gain   = calVPP1Ihicmp.valid ? calVPP1Ihicmp.gain : calLvlDefault.gain;
    offset = calVPP1Ihicmp.valid ? calVPP1Ihicmp.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP1, RT_DPS_IHICMP, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP1, RT_DPS_IHICMP, offset);
    break;
  case CAL_VPP1_ILIMIT:
    gain   = calVPP1Ilimit.valid ? calVPP1Ilimit.gain : calLvlDefault.gain;
    offset = calVPP1Ilimit.valid ? calVPP1Ilimit.offset : calLvlDefault.offset;
    rt_dpram_set_dps_gain(RT_DPS_VPP1, RT_DPS_ILIMIT, gain);
    rt_dpram_set_dps_offset(RT_DPS_VPP1, RT_DPS_ILIMIT, offset);
    break;
  default:
    printf("rt_cal_ld_calDps: calset invalid\n");
    return ERROR;
  }

  return OK;
}
#endif

#if 0
STATUS
rt_cal_ld_calDpsMon(CalsetEnum calset)
{
  UINT dac0, dac1;

  /* A/D CMR calibration always loaded */
  Kwrite(ANC, A_PMU_CMR_DAC0, calPmuAdc.valid ? calPmuAdc.mdac0 : calPmuDefault.mdac0);

  switch (calset) {
  case CAL_VCC0_IMON:
    dac0 = calVCC0Imon.valid ? calVCC0Imon.dac0 : calPmuDefault.dac0;
    dac1 = calVCC0Imon.valid ? calVCC0Imon.dac1 : calPmuDefault.dac1;
    break;
  case CAL_VCC1_IMON:
    dac0 = calVCC1Imon.valid ? calVCC1Imon.dac0 : calPmuDefault.dac0;
    dac1 = calVCC1Imon.valid ? calVCC1Imon.dac1 : calPmuDefault.dac1;
    break;
  case CAL_VPP0_IMON:
    dac0 = calVPP0Imon.valid ? calVPP0Imon.dac0 : calPmuDefault.dac0;
    dac1 = calVPP0Imon.valid ? calVPP0Imon.dac1 : calPmuDefault.dac1;
    break;
  case CAL_VPP1_IMON:
    dac0 = calVPP1Imon.valid ? calVPP1Imon.dac0 : calPmuDefault.dac0;
    dac1 = calVPP1Imon.valid ? calVPP1Imon.dac1 : calPmuDefault.dac1;
    break;
  case CAL_VCH_IMON:
    dac0 = calVCHImon.valid ? calVCHImon.dac0 : calPmuDefault.dac0;
    dac1 = calVCHImon.valid ? calVCHImon.dac1 : calPmuDefault.dac1;
    break;
  case CAL_VCL_IMON:
    dac0 = calVCLImon.valid ? calVCLImon.dac0 : calPmuDefault.dac0;
    dac1 = calVCLImon.valid ? calVCLImon.dac1 : calPmuDefault.dac1;
    break;
  default:
    RT_ERROR(rt_cal_ld_calDpsMon: calset invalid);
    return ERROR;
  }

  Kwrite(ANC, A_PMU_CAL_DAC0, dac0);
  Kwrite(ANC, A_PMU_CAL_DAC1, dac1);

  return OK;
}

#ifdef RT_PMUDPS_CAL_STUB

STATUS
rt_cal_ld_calClamp(UINT lset, CalsetEnum calset)
{
  UINT gain, offset;

  switch (calset) {
  case CAL_VCH_MAIN:
    gain   = calVCHMain.valid ? calVCHMain.gain : calLvlDefault.gain;
    offset = calVCHMain.valid ? calVCHMain.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCH_MAIN, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCH_MAIN, offset);
    break;
  case CAL_VCH_ALT:
    gain   = calVCHAlt.valid ? calVCHAlt.gain : calLvlDefault.gain;
    offset = calVCHAlt.valid ? calVCHAlt.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCH_ALT, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCH_ALT, offset);
    break;
  case CAL_VCH_ALRM:
    gain   = calVCHAlrm.valid ? calVCHAlrm.gain : calLvlDefault.gain;
    offset = calVCHAlrm.valid ? calVCHAlrm.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCH_ALRM, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCH_ALRM, offset);
    break;
  case CAL_VCL_MAIN:
    gain   = calVCLMain.valid ? calVCLMain.gain : calLvlDefault.gain;
    offset = calVCLMain.valid ? calVCLMain.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCL_MAIN, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCL_MAIN, offset);
    break;
  case CAL_VCL_ALT:
    gain   = calVCLAlt.valid ? calVCLAlt.gain : calLvlDefault.gain;
    offset = calVCLAlt.valid ? calVCLAlt.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCL_ALT, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCL_ALT, offset);
    break;
  case CAL_VCL_ALRM:
    gain   = calVCLAlrm.valid ? calVCLAlrm.gain : calLvlDefault.gain;
    offset = calVCLAlrm.valid ? calVCLAlrm.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_CLAMP, RT_VCL_ALRM, gain);
    rt_dpram_set_offset(lset, RT_VP_CLAMP, RT_VCL_ALRM, offset);
    break;
  case CAL_VRLD_LVL:					/* Vrload system level */
    gain   = calVRLDLevel.valid ? calVRLDLevel.gain : calLvlDefault.gain;
    offset = calVRLDLevel.valid ? calVRLDLevel.offset : calLvlDefault.offset;
    rt_dpram_set_gain(lset, RT_VP_VRLD, RT_VRLD_LVL, gain);
    rt_dpram_set_offset(lset, RT_VP_VRLD, RT_VRLD_LVL, offset);
    break;

  default:
    RT_ERROR(rt_cal_ld_calClamp: calset invalid);
    return ERROR;
  }

  return OK;
}
#endif

#endif

/*
 * showbiz support for calset loading: during showbiz session, user can dynamically
 * configure the PMU force and measure modes, this requires the proper reload of
 * the shared cal registers inside the PMU module
 */

#ifdef RT_PMUDPS_CAL_STUB

STATUS
rt_cal_ld_calShowbizPmu()
{
  UINT frc_mode;
  UINT pmu_rnge;
  UINT mea_mode;


  /* read the following register contents to decide what to put into PMU cal registers */
  frc_mode = KmaskRead(ANC, A_PMU_FRC_MODE, M_PMU_FRC_MODE);
  pmu_rnge = KmaskRead(ANC, A_PMU_IRANGE, M_PMU_IRANGE);
  mea_mode = KmaskRead(ANC, A_PMU_MEAS_MODE, M_PMU_MEAS_MODE);

  /* load PMU force DAC calset */
  switch(frc_mode) {
  case B_PMU_FRC_FV:
    rt_cal_ld_calPmu(CAL_PMU_FV);
    break;
  case B_PMU_FRC_FI:
    switch (pmu_rnge) {
      case RT_PMU_RNGE_25MA:
        rt_cal_ld_calPmu(CAL_PMU_FI_RNG4);
        break;
      case RT_PMU_RNGE_2D5MA:
        rt_cal_ld_calPmu(CAL_PMU_FI_RNG3);
        break;
      case RT_PMU_RNGE_250UA:
        rt_cal_ld_calPmu(CAL_PMU_FI_RNG2);
        break;
      case RT_PMU_RNGE_25UA:
        rt_cal_ld_calPmu(CAL_PMU_FI_RNG1);
        break;
      case RT_PMU_RNGE_2D5UA:
        rt_cal_ld_calPmu(CAL_PMU_FI_RNG0);
        break;
      case RT_PMU_RNGE_OFF:
        break;
      default:
        RT_ERROR(rt_cal_ld_calShowbizPmu: pmu_rnge invalid);
        return ERROR;
    }
    break;
  case B_PMU_FRC_FFV:
    rt_cal_ld_calPmu(CAL_PMU_FFV);
    break;
  case B_PMU_FRC_OFF:
    break;
  default:
    RT_ERROR(rt_cal_ld_calShowbizPmu: frc_mode invalid);
    return ERROR;
  }

  /* load PMU measure A/D calset */
  switch (mea_mode) {
  case B_PMU_MEAS_PMUV:
    rt_cal_ld_calPmu(CAL_PMU_MV);
    break;
  case B_PMU_MEAS_PMUI:
    switch (pmu_rnge) {
      case RT_PMU_RNGE_25MA:
        rt_cal_ld_calPmu(CAL_PMU_MI_RNG4);
        break;
      case RT_PMU_RNGE_2D5MA:
        rt_cal_ld_calPmu(CAL_PMU_MI_RNG3);
        break;
      case RT_PMU_RNGE_250UA:
        rt_cal_ld_calPmu(CAL_PMU_MI_RNG2);
        break;
      case RT_PMU_RNGE_25UA:
        rt_cal_ld_calPmu(CAL_PMU_MI_RNG1);
        break;
      case RT_PMU_RNGE_2D5UA:
        rt_cal_ld_calPmu(CAL_PMU_MI_RNG0);
        break;
      case RT_PMU_RNGE_OFF:
        break;
      default:
        RT_ERROR(rt_cal_ld_calShowbizPmu: pmu_rnge invalid);
        return ERROR;
    }
    break;
  case B_PMU_MEAS_DPS:
  case B_PMU_MEAS_ANAMUX:
  case B_PMU_MEAS_SW:
  case B_PMU_MEAS_LVL:
  case B_PMU_MEAS_5V_REF:
  case B_PMU_MEAS_SENSE:
    rt_cal_ld_calPmu(CAL_PMU_ADC);
    break;
  default:
    RT_ERROR(rt_cal_ld_calShowbizPmu: mea_mode invalid);
    return ERROR;
  }

  return OK;
}

#endif



/*---------------------------------------------------------------------------*/
/*
 * set/get/restore K2_tester mode (EG)
 * Four modes are predefined:
 *	K2MODE_INIT	- immediately after map_init
 *  K2MODE_CAL	- calibration mode
 *  K2MODE_VER	- verification mode
 *  K2MODE_JOB	- device-job mode
 * These routines easy and improve the implementation of all verification routines
 * the flow file for calibration/verification can looks like this:
 * cal: CVRN_DRV_CAL_T1|setup=set_K2_cal_mode func=cal_drv_cvrn_t1 resore=restore_K2mode
 * ver: CVRN_DRV_VER_T1|setup=set_K2_ver_mode func=cal_drv_cvrn_t1 resore=restore_K2mode
 * or simple K2_mode can be set at the beginning of the flow and restored at the end
 */
/*---------------------------------------------------------------------------*/

static T_K2mode K2_mode = K2MODE_INIT, old_K2_mode = K2MODE_INIT;

