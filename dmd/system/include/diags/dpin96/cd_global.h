/**********************************************************************
 *  File:       cd_global.h
 *  Purpose:    interface for Kalos2 caldiag960
 *
 **********************************************************************/
#ifndef cd_global_DEFINED
#define cd_global_DEFINED

#include "ktypes.h"
#include <assert.h>



#ifdef __cplusplus
extern "C" {
#endif

/* 
 * caldiag error reporting macro 
 */
#define CD_ERROR(x) rt_print_error("CD_ERROR> "#x"\n")

/* 
 * caldiag test id (test number) has 9 digits (KII).
 * these digits will be refered to as 1 through 9.
 *
 *
 * convention for channel specific test:
 * -------------------------------------------------
 * digit 9-8| 00
 * -------------------------------------------------
 * digit 7-5| used to code the channel information 
 * -------------------------------------------------
 * digit 4-1| used to code test number of each channel
 * -------------------------------------------------
 *
 * convention for non-channel type test:
 * -------------------------------------------------
 * digit 9-8| 99
 * -------------------------------------------------
 * digit 7-5| xxx           
 * -------------------------------------------------
 * digit 4-1| used for test number 
 * -------------------------------------------------
 *
 * convention for multi-channel type test:
 * -------------------------------------------------
 * digit 9-8| 88
 * -------------------------------------------------
 * digit 7-5| xxx
 * -------------------------------------------------
 * digit 4-1| used for test number 
 * -------------------------------------------------
 */
#define CHAN_TEST	10000		/* channel specific log id base       */
								/* log id = CHAN_TEST * (chan number) */
#define TSTNUM_TYPE	10000000
#define NCHN		99
#define MCHN		88
#define NON_CHAN	NCHN*TSTNUM_TYPE	/* non-channel log id                 */
#define MLT_CHAN	MCHN*TSTNUM_TYPE	/* multi-channel log id               */
#define CAL_VERIFY	5000				/* calibration verify mode            */

/*
 * caldaig test number should incremented by the following macros.
 * typically level-1 increment should be used.  if encountering test
 * number shortage, level-2 increment can be used.
 * sub1 is for higher level wrapper functions of several tests in same
 * resource (only when in NON_CHAN or in MULT_CHAN 'modes').
 */
#define INC_LEL1     10
#define INC_LEL2      5
#define INC_SUB1  10000 

/* this global record the channel number if it is related to a call to function
dlg_frc_fail(), because the channel number can not be deduced from test number 999999.
It is the caller's responsibility to set this global to the channel number when the 
dlg_frc_fail() is called because a fail in that channel. The AnalyzeTestNumber() will
use this channel info for summary view */ 

extern INT frc_fail_ch;	
void AnalyzeTestNumber(const char* tbname, UINT tbnum, UINT *vplist);

/***************************************
 ***       Kalos Specification       ***
 ***************************************/
/*
 * Kalos Diag. spec index key
 */
//##ModelId=403F8A6800C8
typedef enum {
  CHK_SPEC_NULL = 0 ,     
  CHK_SPEC_PE_DRV,   
  CHK_SPEC_PE_CMP,   
  CHK_SPEC_PE_ILD, 
  CHK_SPEC_PE_ILD_10MA_UP, 
  CHK_SPEC_PE_ILD_POINT,
  CHK_SPEC_PE_VTH,   
  CHK_SPEC_PE_VHH,   
  CHK_SPEC_PE_VHH_12V,   
  CHK_SPEC_PE_R,   
  CHK_SPEC_VIHH_R,   
  CHK_SPEC_PMU_ADC,
  CHK_SPEC_PMU_FV,   
  CHK_SPEC_PMU_MV,   
  CHK_SPEC_PMU_FFV,   
  CHK_SPEC_PMU_FI2D5UA,   
  CHK_SPEC_PMU_FI25UA,   
  CHK_SPEC_PMU_FI250UA,   
  CHK_SPEC_PMU_FI2D5MA,   
  CHK_SPEC_PMU_FI25MA,   
  CHK_SPEC_PMU_MI2D5UA,   
  CHK_SPEC_PMU_MI25UA,   
  CHK_SPEC_PMU_MI250UA,   
  CHK_SPEC_PMU_MI2D5MA,   
  CHK_SPEC_PMU_MI25MA,   
  CHK_SPEC_VCC_VOLT,
  CHK_SPEC_VPP_VOLT,
  CHK_SPEC_VCC_MON,
  CHK_SPEC_VPP_MON,
  CHK_SPEC_VPP_EXT_MON,		   /* DPS-02 Extended Range */
  CHK_SPEC_VCC_CMP,
  CHK_SPEC_VPP_CMP,
  CHK_SPEC_CLAMP_VOLT,
  CHK_SPEC_CLAMP_MON,
  CHK_SPEC_PE_DCCS,
  CHK_SPEC_TG_ADC,             /* TG Control of ADC */
  CHK_SPEC_TG_VIHH,
  CHK_SPEC_TG_RLOAD,
  CHK_SPEC_SW_LEAKAGE,
  CHK_SPEC_CVRN,
  CHK_SPEC_PE_SHORTS_DRV,       /* Shorts test */
  CHK_SPEC_CLOAD_FINAL,         /* PMU capacitors tests */
  CHK_SPEC_SW_TIGHT_LEAK,
  CHK_SPEC_SW_TIGHT_HV_LEAK,
  CHK_SPEC_SW_TIGHT_13V_LEAK,
  CHK_SPEC_IFH_HSC_DRV,         /* IFH HSC drive level */
  CHK_SPEC_PMU_VOLT_CLAMP,
  CHK_SPEC_PMU_CURRENT_CLAMP,
  CHK_SPEC_DPS_ILIM_DCCS,
  CHK_SPEC_VPP_ILIM_PMU,
  CHK_SPEC_VCC_ILIM_PMU, 
  CHK_SPEC_VCC_ILIM,
  CHK_SPEC_VPP_ILIM,
  CHK_SPEC_EXPECT_DESKEW,
  CHK_SPEC_INTERNAL_DESKEW,
  CHK_SPEC_DPS_LEAKAGE,
  CHK_SPEC_DZ_DIF_RISE_FALL,

  NUM_CHK_SPEC,
} ChkSpecKey;

extern void cd_get_chk_spec(ChkSpecKey frc, ChkSpecKey mea, REAL frcVal, REAL expVal, REAL *lolim, REAL *hilim);
/*-------------------------------------------------------------------------**
** cd dlg spec init sets up the datalogging limits in the simple case from **
** a spec key.  replacing two function calls and the declaration of two    **
** variables with a function call taking three paramaters.                 **
**-------------------------------------------------------------------------*/
extern int cd_dlg_spec_init (REAL expVal, ChkSpecKey meaKey, int fmt);
/*-------------------------------------------------------------------------**
** sometimes, we would rather just call out hi and low limits instead of a **
** tolerance around a value.                                               **
**-------------------------------------------------------------------------*/
//##ModelId=403F8A680168
typedef enum 
  {
  HILO_SPEC_PE_DRV_CUR = 0,  
  HILO_SPEC_PE_ILD_RES,  
  HILO_SPEC_CMP_FMT,     
  HILO_SPEC_DRV_FMT,     
  HILO_SPEC_DRV_ERLP_FMT,
  HILO_SPEC_IMON_GAIN,  
  HILO_SPEC_IMON_OFFSET,
  HILO_SPEC_PE_CAPACITANCE,
  HILO_SPEC_TG_RLOAD,
  HILO_SPEC_SHORTS_LEAKAGE,
  HILO_SPEC_ADJ_IMON_GAIN,
  HILO_SPEC_CLOAD_SLOPE,
  HILO_SPEC_CLOAD_YICEPT,
  HILO_SPEC_CLOAD_VAL,
  HILO_SPEC_SW_LEAK_NOISE,
  HILO_SPEC_IFH_CAPACITANCE,
  HILO_SPEC_IFH_RESISTANCE,
  HILO_SPEC_HSC_GAIN,
  HILO_SPEC_DESKEW_SANE,

  NUM_HILO_SPEC
  } HiLoSpecKey;

extern int cd_dlg_hilo_init (HiLoSpecKey meaKey, int fmt);

/*
 * Kalos CAL spec. index key
 */

//##ModelId=403F8A680032
enum CalLvlSpecKey {
  CAL_SPEC_PE_DRV  = 0,
  CAL_SPEC_PE_CMP  = 1,
  CAL_SPEC_PE_ILD  = 2,
  CAL_SPEC_PE_VTH  = 3,
  CAL_SPEC_PE_VHH  = 4,
};

//##ModelId=403F8A680078
enum CalPmuSpecKey {
  CAL_SPEC_PMU_ADC = 0,
  CAL_SPEC_PMU_MV  = 1,
  CAL_SPEC_PMU_FV  = 2,
  CAL_SPEC_PMU_MI  = 3,
  CAL_SPEC_PMU_FI  = 4,
  CAL_SPEC_PMU_FFV = 5,
};

//##ModelId=403F8A6703D4
enum CalDpsSpecKey {
  CAL_SPEC_DPS_VOLT    = 0,
  CAL_SPEC_DPS_ILIM    = 1,
  CAL_SPEC_DPS_ICMP    = 2,
  CAL_SPEC_CLAMP_VOLT  = 3,
  CAL_SPEC_CLAMP_ALARM = 4,
  CAL_SPEC_LVL_RLD     = 5,
};


 /***************************************
 ***        Utility Functions        ***
 ***************************************/
/* 
 * used to do a liner interpolation to get the third x point, used in DC
 * calibration
 */
extern void cd_aux_get_x0_from_line(INT *x, REAL *y);

/*
 * Constants used for calibration values written to the levls system.
 */
//##ModelId=403F8A6801CC
#define CAL_MAX_LVL_OFFSET M_ANC_LSET_OFFSET_RAM
#define CAL_MID_LVL_OFFSET ((1 + CAL_MAX_LVL_OFFSET) / 2)
#define CAL_HIGH_LVL_OFFSET (125 + 256) * CAL_MID_LVL_OFFSET / 256

#define CAL_MAX_LVL_GAIN M_ANC_LSET_GAIN_RAM
#define CAL_MID_LVL_GAIN ((1 + CAL_MAX_LVL_GAIN) / 2)
#define CAL_HIGH_LVL_GAIN (256+125) * CAL_MID_LVL_GAIN / 256
#define CAL_LOW_LVL_GAIN (256-125) * CAL_MID_LVL_GAIN / 256

/**************************************
 ***        Analog Sub System       ***
 **************************************/

 /* 
  * analog generic test struct 
  */
typedef struct {
  void (*setup) ();
  REAL (*meas) ();
  int  samples;
  REAL lolim;
  REAL hilim;
  REAL lsb;
  int  fmt;
} TstUnit;


#define CAL_ADC_SAMPLES     256
#define CHK_ADC_SAMPLES     (g_tester_mapped ? 256 : 4)

extern REAL run_test_unit(TstUnit *);
extern REAL cd_adc_meas(int);
extern REAL cd_pmu_meas(int);
extern REAL cd_dps_meas(int);
extern REAL cd_get_pmu_i_scale(int rng);
extern int cd_get_pmu_i_fmt(int rng);
extern STATUS cd_dps_icomp_pattern (UINT *vplist, UINT count);

extern void cd_asm_abi (UINT eset, BOOL wr, UINT addr, UINT data, char *prefix);
extern void cd_asm_eset (UINT eset, char *prefix);
extern void cd_asm_lrp (UINT eset, UINT lrp, char *prefix);

#define SW_VIHH      0
#define SW_RLOAD     1
#define SW_RESET     2

extern void cd_sw_init_pat(int mode, UINT *vplist);
extern void cd_comp_init_pat(UINT *vplist, int meas_count);

#ifdef __cplusplus
}
#endif

#endif /* cd_global_DEFINED */
