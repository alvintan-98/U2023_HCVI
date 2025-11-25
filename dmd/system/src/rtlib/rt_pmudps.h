#ifndef rt_pmudps_DEFINED
#define rt_pmudps_DEFINED


#include "system/include/rtlib/rt_common.h"
#include "/vobs/dmd/system/include/rtlib/ktypes_64.h"
#include "/vobs/dmd/system/include/rtlib/osid.h"



#ifdef __cplusplus
extern "C" {
#endif


/* Temporarily added for some code still using A_ANC_ADC_SPEED.
in Kalos2 two registers are used instead:
A_ANC_ADC_SPEED_MSB and A_ANC_ADC_SPEED_LSB
Also the clock is 10ns now */

//##ModelId=3FCF75A802BD
#define A_ANC_ADC_SPEED A_ANC_ADC_SPEED_LSB
#define M_ANC_ADC_SPEED M_ANC_ADC_SPEED_LSB


/***********************
      ADC CONTROL
 ***********************/
typedef enum {
  RT_ADC_SEL_PMUV    = 0x0, 
  RT_ADC_SEL_PMUI    = 0x1, 
  RT_ADC_SEL_DPS     = 0x2,
  RT_ADC_SEL_ANAMUX  = 0x3,
  RT_ADC_SEL_SW      = 0x4,
  RT_ADC_SEL_LVL     = 0x5,
  RT_ADC_SEL_5VREF   = 0x6,
  RT_ADC_SEL_PMUSNSE = 0x7,
} RtAdcSel;

//##ModelId=3FCF75A80295
typedef enum {
  RT_ADC_GAIN_X1  = 0x0,
  RT_ADC_GAIN_X10 = 0x1,
} RtAdcGain;

//##ModelId=3FCF75A8038F
typedef enum {
  RT_ADC_TRIG_TG  = 0x0,
  RT_ADC_TRIG_DB = 0x1,
} RtAdcTrig;

//##ModelId=3FCF75A80321
typedef struct {
  RtAdcSel sel;
  RtAdcGain gain;
  RtAdcTrig trig;
  UINT sampleCnt;
  UINT averageRate;
  INT  lolim;
  INT  hilim;
} RtAdcSetup;

/* extern STATUS rt_adc_set_input(RtAdcSel sel, RtAdcGain gain);   */
/* extern STATUS rt_adc_get_input(RtAdcSel *sel, RtAdcGain *gain); */
extern STATUS rt_adc_set_input(UINT slice, RtAdcSel sel, RtAdcGain gain);
extern STATUS rt_adc_get_input(UINT slice, RtAdcSel *sel, RtAdcGain *gain);
extern STATUS rt_k1_adc_set_input(RtAdcSel sel, RtAdcGain gain);
extern STATUS rt_k1_adc_get_input(RtAdcSel *sel, RtAdcGain *gain);

/* extern STATUS rt_adc_set_trig(RtAdcTrig trig);  */
/* extern STATUS rt_adc_get_trig(RtAdcTrig *trig); */
extern STATUS  rt_adc_set_trig(UINT slice, RtAdcTrig trig);
extern STATUS  rt_adc_get_trig(UINT slice, RtAdcTrig *trig);
extern STATUS  rt_k1_adc_set_trig(RtAdcTrig trig);
extern STATUS  rt_k1_adc_get_trig(RtAdcTrig *trig);

/* extern STATUS rt_adc_set_sampling(UINT sampleCnt, UINT averageRate);   */
/* extern STATUS rt_adc_get_sampling(UINT *sampleCnt, UINT *averageRate); */
extern STATUS  rt_adc_set_sampling(UINT slice, UINT sampleCnt, UINT averageRate);
extern STATUS  rt_adc_get_sampling(UINT slice, UINT *sampleCnt, UINT *averageRate);
extern STATUS  rt_k1_adc_set_sampling(UINT sampleCnt, UINT averageRate);
extern STATUS  rt_k1_adc_get_sampling(UINT *sampleCnt, UINT *averageRate);

/* extern STATUS rt_adc_set_limit(INT lolim, INT hilim);   */
/* extern STATUS rt_adc_get_limit(INT *lolim, INT *hilim); */
extern STATUS  rt_adc_set_limit(UINT slice, INT lolim, INT hilim);
extern STATUS  rt_adc_get_limit(UINT slice, INT *lolim, INT *hilim);
extern STATUS  rt_adc_set_limit_real(UINT slice, REAL lolim, REAL hilim);
extern STATUS  rt_adc_get_limit_real(UINT slice, REAL *lolim, REAL *hilim);
extern STATUS  rt_k1_adc_set_limit(INT lolim, INT hilim);
extern STATUS  rt_k1_adc_get_limit(INT *lolim, INT *hilim);

/* extern STATUS rt_adc_set_all(RtAdcSetup adcSetup);  */
/* extern STATUS rt_adc_get_all(RtAdcSetup *adcSetup); */
extern STATUS  rt_adc_set_all(UINT slice, RtAdcSetup adcSetup);
extern STATUS  rt_adc_get_all(UINT slice, RtAdcSetup *adcSetup);
extern STATUS  rt_k1_adc_set_all(RtAdcSetup adcSetup);
extern STATUS  rt_k1_adc_get_all(RtAdcSetup *adcSetup);

/* extern STATUS rt_adc_measure(void); */
extern STATUS  rt_adc_measure(UINT slice);
extern STATUS  rt_k1_adc_measure();

extern STATUS rt_adc_get_sample_period (UINT slice, REAL *period);
extern STATUS rt_adc_set_sample_period (UINT slice, REAL period);

/* extern STATUS rt_adc_get_mval(UINT addr, INT *val); */
extern STATUS  rt_adc_get_mval(UINT slice, UINT addr, INT *val);
extern STATUS  rt_adc_get_mval_real(UINT slice, UINT addr, REAL *val);
extern STATUS  rt_k1_adc_get_mval(UINT addr, INT *val);
extern STATUS  rt_adc_get_last_val_hires(UINT slice, REAL *val);

/* extern STATUS rt_adc_get_dual_comparator(UINT *lo_cmp, UINT *hi_cmp); */
extern STATUS  rt_adc_get_dual_comparator(UINT slice, UINT *lo_cmp, UINT *hi_comp);
extern STATUS  rt_k1_adc_get_dual_comparator(UINT *lo_cmp, UINT *hi_comp);

/* extern STATUS rt_adc_get_fail(BOOL *fail); */
extern STATUS  rt_adc_get_fail(UINT slice, BOOL *fail);
extern STATUS  rt_k1_adc_get_fail(BOOL *fail);

/* extern STATUS rt_adc_get_busy(BOOL *busy); */
extern STATUS  rt_adc_get_busy(UINT slice, BOOL *busy);
extern STATUS  rt_k1_adc_get_busy(BOOL *busy);



/***************
  PMU CONTROL
 ***************/
//##ModelId=3FCF75B10157
typedef enum {
  RT_PMU_OFF,
  RT_PMU_FVMI,
  RT_PMU_FIMV,
  RT_PMU_FFV,
  /* caldiag only */
  RT_PMU_FVMV,
  RT_PMU_FIMI,
  RT_PMU_FFVMV,
} RtPmuMode;

//##ModelId=3FCF75B101D0
typedef enum {
  RT_PMU_RNGE_OFF,
  RT_PMU_RNGE_25MA,
  RT_PMU_RNGE_2D5MA,
  RT_PMU_RNGE_250UA,
  RT_PMU_RNGE_25UA,
  RT_PMU_RNGE_2D5UA,
} RtPmuRnge;

//##ModelId=3FCF75B10003
typedef enum { 				
  RT_PMU_CLMP_LO = 0x0,
  RT_PMU_CLMP_HI = 0x1,
  /* alias */
  RT_PMU_CLMP_N1_7D5 = RT_PMU_CLMP_LO,
  RT_PMU_CLMP_N5_15 = RT_PMU_CLMP_HI,
} RtPmuClmp;

//##ModelId=3FCF75B1007B
typedef enum {
  RT_PMU_COMP_OFF = 0x0,
  RT_PMU_COMP_LO,
  RT_PMU_COMP_MED,
  RT_PMU_COMP_HI = 0x4
} RtPmuComp;

//##ModelId=3FCF75B100E9
typedef enum {
  RT_PMU_KELV_LOCL = 0x0,
  RT_PMU_KELV_REM
} RtPmuKelv;

//##ModelId=3FCF75B10248
typedef struct {
  RtPmuMode mode;
  RtPmuRnge rnge;
  RtPmuClmp clmp;
  RtAdcTrig trig;
  UINT sampleCnt;
  UINT averageRate;
  INT lolim;
  INT hilim;
  INT fval;
} RtPmuSetup;

/* extern STATUS rt_pmu_set_mode_rnge(RtPmuMode pmuMode, RtPmuRnge pmuRnge); */
extern STATUS rt_pmu_set_mode_rnge (UINT slice, RtPmuMode pmuMode, RtPmuRnge pmuRnge);
extern STATUS rt_k1_pmu_set_mode_rnge (RtPmuMode pmuMode, RtPmuRnge pmuRnge);

/* extern STATUS rt_pmu_get_mode(RtPmuMode *pmuMode); */
extern STATUS rt_pmu_get_mode (UINT slice, RtPmuMode *pmuMode);
extern STATUS rt_k1_pmu_get_mode (RtPmuMode *pmuMode);

/* extern STATUS rt_pmu_get_rnge(RtPmuRnge *pmuRnge); */
extern STATUS rt_pmu_get_rnge (UINT slice, RtPmuRnge *pmuRnge);
extern STATUS rt_k1_pmu_get_rnge (RtPmuRnge *pmuRnge);

/* extern STATUS rt_pmu_set_trig(RtAdcTrig trig);  */
/* extern STATUS rt_pmu_get_trig(RtAdcTrig *trig); */
extern STATUS rt_pmu_set_trig (UINT slice, RtAdcTrig trig);
extern STATUS rt_pmu_get_trig (UINT slice, RtAdcTrig *trig);
extern STATUS rt_k1_pmu_set_trig (RtAdcTrig trig);
extern STATUS rt_k1_pmu_get_trig (RtAdcTrig *trig);

/* extern STATUS rt_pmu_set_sampling(UINT sampleCnt, UINT averageRate);   */
/* extern STATUS rt_pmu_get_sampling(UINT *sampleCnt, UINT *averageRate); */
extern STATUS rt_pmu_set_sampling (UINT slice, UINT sampleCnt, UINT averageRate);
extern STATUS rt_pmu_get_sampling (UINT slice, UINT *sampleCnt, UINT *averageRate);
extern STATUS rt_k1_pmu_set_sampling (UINT sampleCnt, UINT averageRate);
extern STATUS rt_k1_pmu_get_sampling (UINT *sampleCnt, UINT *averageRate);

/* extern STATUS rt_pmu_set_clmp(RtPmuClmp clmp);  */
/* extern STATUS rt_pmu_get_clmp(RtPmuClmp *clmp); */
extern STATUS rt_pmu_set_clmp (UINT slice, RtPmuClmp clmp);
extern STATUS rt_pmu_get_clmp (UINT slice, RtPmuClmp *clmp);
extern STATUS rt_k1_pmu_set_clmp (RtPmuClmp clmp);
extern STATUS rt_k1_pmu_get_clmp (RtPmuClmp *clmp);

extern STATUS rt_pmu_set_kelvin (UINT slice, RtPmuKelv kelvin);
extern STATUS rt_pmu_get_kelvin (UINT slice, RtPmuKelv *kelvin);

extern STATUS rt_pmu_set_compensation (UINT slice, RtPmuComp comp);
extern STATUS rt_pmu_get_compensation (UINT slice, RtPmuComp *comp);

extern STATUS rt_pmu_set_smart_timer_settling (UINT slice, REAL logstep);

/* extern STATUS rt_pmu_set_limit(INT lolim, INT hilim);   */
/* extern STATUS rt_pmu_get_limit(INT *lolim, INT *hilim); */
extern STATUS rt_pmu_set_limit (UINT slice, INT lolim, INT hilim);
extern STATUS rt_pmu_get_limit (UINT slice, INT *lolim, INT *hilim);
extern STATUS rt_pmu_set_limit_real (UINT slice, REAL lolim, REAL hilim);
extern STATUS rt_pmu_get_limit_real (UINT slice, REAL *lolim, REAL *hilim);
extern STATUS rt_k1_pmu_set_limit (INT lolim, INT hilim);
extern STATUS rt_k1_pmu_get_limit (INT *lolim, INT *hilim);

/* extern STATUS rt_pmu_set_fval(INT val);  */
/* extern STATUS rt_pmu_get_fval(INT *val); */
extern STATUS rt_pmu_set_fval (UINT slice, INT val);
extern STATUS rt_pmu_get_fval(UINT slice, INT *val);
extern STATUS rt_pmu_set_fval_real (UINT slice, REAL val);
extern STATUS rt_pmu_get_fval_real(UINT slice, REAL *val);
extern STATUS rt_k1_pmu_set_fval (INT val);
extern STATUS rt_k1_pmu_get_fval (INT *val);

/* extern STATUS rt_pmu_set_all(RtPmuSetup pmuSetup);  */
/* extern STATUS rt_pmu_get_all(RtPmuSetup *pmuSetup); */
extern STATUS rt_pmu_set_all (UINT slice, RtPmuSetup pmuSetup);
extern STATUS rt_pmu_get_all(UINT slice, RtPmuSetup *pmuSetup);
extern STATUS rt_k1_pmu_set_all (RtPmuSetup pmuSetup);
extern STATUS rt_k1_pmu_get_all (RtPmuSetup *pmuSetup);

/* extern STATUS rt_pmu_measure(void); */
extern STATUS rt_pmu_measure (UINT slice);
extern STATUS rt_k1_pmu_measure ();

/* extern STATUS rt_pmu_get_mval(UINT addr, INT *val);       */
/* extern STATUS rt_pmu_get_mval_real(UINT addr, REAL *val); */
extern STATUS rt_pmu_get_mval (UINT slice, UINT addr, INT *val);
extern STATUS rt_pmu_get_mval_real (UINT slice, UINT addr, REAL *val);
extern STATUS rt_k1_pmu_get_mval (UINT addr, INT *val);

/* extern STATUS rt_pmu_get_dual_comparator(UINT *lo_cmp, UINT *hi_cmp); */
extern STATUS rt_pmu_get_dual_comparator(UINT slice, UINT *lo_cmp, UINT *hi_cmp);
extern STATUS rt_k1_pmu_get_dual_comparator(UINT *lo_cmp, UINT *hi_cmp);

/* extern STATUS rt_pmu_set_bump(INT val);  */
/* extern STATUS rt_pmu_get_bump(INT *val); */
extern STATUS rt_pmu_set_bump (UINT slice, INT val);
extern STATUS rt_pmu_get_bump (UINT slice, INT *val);
extern STATUS rt_pmu_set_bump_real (UINT slice, REAL val);
extern STATUS rt_pmu_get_bump_real (UINT slice, REAL *val);
extern STATUS rt_k1_pmu_set_bump (INT val);
extern STATUS rt_k1_pmu_get_bump (INT *val);

/* Showbiz addition */
extern STATUS rt_pmu_get_caldac(UINT slice, UINT num, UINT* val);
extern STATUS rt_pmu_get_cmr(UINT slice, UINT num, UINT* val);
extern STATUS rt_pmu_get_calmode(UINT slice, UINT* mode);



/************************
          DPS
 ************************/
/*
 * Bit manipulations let us extract the section number and values which are
 * compatible with those old case statements from the K1 routines in
 * rt_dps.c
 * Individual VCC channels are numbered sequentially.  VPP channels are
 * also numbered sequentially but  there is a gap between the sequences.
 */
//##ModelId=3FCF75AB0018
typedef UINT RtDps;
#define RT_DPS_SECTION_MASK 0x1fe
#define RT_DPS_GAP 2 + RT_DPS_SECTION_MASK
enum 
{
    RT_DPS_VCC_ALL_EVEN  = RT_DPS_GAP + (IC      << 1),
    RT_DPS_VCC_ALL_ODD, 
    RT_DPS_VCC_SOME_EVEN = RT_DPS_GAP + (IC_MCAST << 1),
    RT_DPS_VCC_SOME_ODD,
    RT_DPS_VCC           = RT_DPS_GAP + (IC0      << 1),

    RT_DPS_VPP_ALL_EVEN   = RT_DPS_GAP  + RT_DPS_VCC_ALL_EVEN, 
    RT_DPS_VPP_ALL_ODD,  
    RT_DPS_VPP_SOME_EVEN  = RT_DPS_GAP  + RT_DPS_VCC_SOME_EVEN,
    RT_DPS_VPP_SOME_ODD, 
    RT_DPS_VPP            = RT_DPS_GAP  + RT_DPS_VCC,          

    RT_DPS_VAUX_ALL_EVEN  = RT_DPS_GAP  + RT_DPS_VPP_ALL_EVEN, 
    RT_DPS_VAUX_ALL_ODD, 
    RT_DPS_VAUX_SOME_EVEN = RT_DPS_GAP  + RT_DPS_VPP_SOME_EVEN,
    RT_DPS_VAUX_SOME_ODD,
    RT_DPS_VAUX           = RT_DPS_GAP  + RT_DPS_VPP,          

    RT_DPS_VCC0           = RT_DPS_VCC,
    RT_DPS_VCC1,         
    RT_DPS_VPP0 = RT_DPS_VPP,
    RT_DPS_VPP1,
    
};



//##ModelId=3FCF75AB0308
typedef enum {
  RT_DPS_SEL_MAIN,
  RT_DPS_SEL_ALT,
  RT_DPS_SEL_DZ,
} RtDpsSel;

//##ModelId=3FCF75AB00EB
typedef enum { 				
  RT_DPS_BP_DB_CON,
  RT_DPS_BP_DB_DIS,
  RT_DPS_BP_TG_CLK,
} RtDpsBp;

//##ModelId=3FCF75AB014F
typedef enum { 				
  RT_DPS_BW_FAST,
  RT_DPS_BW_SLOW,
} RtDpsBw;

//##ModelId=3FCF75AB036C
typedef struct {
  INT v_main;    /* alt voltage     */
  INT v_alt;     /* main voltage    */
  INT i_limit;   /* current limit   */
  INT i_locmp;   /* low comparator  */
  INT i_hicmp;   /* high comparator */
  RtDpsSel sel;  /* input select    */
  RtDpsBp bp;    /* bypass cap      */
  RtDpsBw bw;    /* bandwidth       */
} RtDpsSetup;

//##ModelId=3FCF75AB03DA
typedef struct {
  REAL v_main;    /* alt voltage     */
  REAL v_alt;     /* main voltage    */
  REAL i_limit;   /* current limit   */
  REAL i_locmp;   /* low comparator  */
  REAL i_hicmp;   /* high comparator */
  RtDpsSel sel;  /* input select    */
  RtDpsBp bp;    /* bypass cap      */
  RtDpsBw bw;    /* bandwidth       */
} RtDpsSetup_real;

extern STATUS rt_dps_set_main_voltage(UINT lset, RtDps dps, INT main);
extern STATUS rt_dps_get_main_voltage(UINT lset, RtDps dps, INT *main);
extern STATUS rt_dps_set_alt_voltage(UINT lset, RtDps dps, INT alt);
extern STATUS rt_dps_get_alt_voltage(UINT lset, RtDps dps, INT *alt);
extern STATUS rt_dps_set_current_limit(UINT lset, RtDps dps, INT limit);
extern STATUS rt_dps_get_current_limit(UINT lset, RtDps dps, INT *limit);
extern STATUS rt_dps_set_current_compare(UINT lset, RtDps dps, INT locmp, INT hicmp);
extern STATUS rt_dps_get_current_compare(UINT lset, RtDps dps, INT *locmp, INT *hicmp);
extern STATUS rt_dps_set_main_alt(RtDps dps, RtDpsSel sel);
extern STATUS rt_dps_get_main_alt(RtDps dps, RtDpsSel *sel);
extern STATUS rt_dps_set_bp_ctrl(RtDps dps, RtDpsBp ctrl);
extern STATUS rt_dps_get_bp_ctrl(RtDps dps, RtDpsBp *ctrl);
extern STATUS rt_dps_set_bw_ctrl(RtDps dps, RtDpsBw ctrl);
extern STATUS rt_dps_get_bw_ctrl(RtDps dps, RtDpsBw *ctrl);
extern STATUS rt_dps_set_all(UINT lset, RtDps dps, RtDpsSetup setup);
extern STATUS rt_dps_get_all(UINT lset, RtDps dps, RtDpsSetup *setup);
/* extern UINT   rt_dps_section(UINT dps); */

extern STATUS rt_dps_set_main_voltage_real (RtDps dps, REAL main);
extern STATUS rt_dps_get_main_voltage_real (RtDps dps, REAL *main);
extern STATUS rt_dps_set_alt_voltage_real (RtDps dps, REAL alt);
extern STATUS rt_dps_get_alt_voltage_real (RtDps dps, REAL *alt);
extern STATUS rt_dps_set_current_limit_real (RtDps dps, REAL limit);
extern STATUS rt_dps_get_current_limit_real (RtDps dps, REAL *limit);
extern STATUS rt_dps_set_current_compare_real (RtDps dps, REAL locmp, REAL hicmp);
extern STATUS rt_dps_get_current_compare_real (RtDps dps, REAL *locmp, REAL *hicmp);
extern STATUS rt_dps_set_low_current_compare_real (RtDps dps, REAL cmp);
extern STATUS rt_dps_get_low_current_compare_real (RtDps dps, REAL *cmp);
extern STATUS rt_dps_set_high_current_compare_real (RtDps dps, REAL cmp);
extern STATUS rt_dps_get_high_current_compare_real (RtDps dps, REAL *cmp);
extern STATUS rt_dps_set_all_real (RtDps dps, RtDpsSetup_real setup);
extern STATUS rt_dps_get_all_real (RtDps dps, RtDpsSetup_real *setup);

/* current monitor used for both DPS and channel clamps */
/* typedef enum { 				             */
/*   RT_DPS_MON_VCH,    chan high clamp */ 
/*   RT_DPS_MON_VCL,   chan low clamp  */  
/* } RtDpsMon;                               */
//##ModelId=3FCF75AB0299
typedef enum { 				
    RT_DPS_MON_VCC_EVEN,
    RT_DPS_MON_VCC_ODD,
    RT_DPS_MON_VPP_EVEN,
    RT_DPS_MON_VPP_ODD,
    RT_DPS_MON_VAUX_EVEN,  
    RT_DPS_MON_VAUX_ODD, 
    RT_DPS_MON_HIZ,  /* mux tri-stated  */
    RT_DPS_MON_VCC0 = RT_DPS_MON_VCC_EVEN,
    RT_DPS_MON_VCC1,
    RT_DPS_MON_VPP0,
    RT_DPS_MON_VPP1,
} RtDpsMon;
/* extern STATUS rt_dps_set_mon(RtDpsMon mon);  */
/* extern STATUS rt_dps_get_mon(RtDpsMon *mon); */
extern STATUS  rt_dps_set_mon (UINT slice, RtDpsMon mon);
extern STATUS  rt_dps_get_mon (UINT slice, RtDpsMon *mon);
extern STATUS  rt_k1_dps_set_mon (RtDpsMon mon);
extern STATUS  rt_k1_dps_get_mon (RtDpsMon *mon);
/* extern STATUS rt_dps_get_mval(UINT addr, INT *val); */
extern STATUS  rt_dps_get_mval (UINT slice, UINT addr, INT *val);
extern STATUS  rt_dps_get_mval_real (UINT slice, UINT addr, REAL *val);
extern STATUS  rt_k1_dps_get_mval (UINT addr, INT *val);



/************************
     CHANNEL CLAMP
 ************************/

  //##ModelId=3FCF75A9023C
typedef enum {       
    RT_CLAMP_SEL_MAIN, 
    RT_CLAMP_SEL_ALT,  
    RT_CLAMP_SEL_HARD, 
  } RtClampSel;        
                      
//##ModelId=3FCF75A902AB
  typedef struct {     
    INT vcl_main;      
    INT vch_main;      
    INT vcl_alt;       
    INT vch_alt;       
    INT vcl_alrm;      
    INT vch_alrm;      
    RtClampSel sel;    
  } RtClampSetup;      
                      
 
/* extern STATUS rt_clamp_set_vch_volt(UINT lset, INT main, INT alt);   */
/* extern STATUS rt_clamp_get_vch_volt(UINT lset, INT *main, INT *alt); */
/* extern STATUS rt_clamp_set_vcl_volt(UINT lset, INT main, INT alt);   */
/* extern STATUS rt_clamp_get_vcl_volt(UINT lset, INT *main, INT *alt); */
/* extern STATUS rt_clamp_set_main_alt(RtClampSel sel);                 */
/* extern STATUS rt_clamp_get_main_alt(RtClampSel *sel);                */
/* extern STATUS rt_clamp_set_vch_alrm(UINT lset, INT alrm_val);        */
/* extern STATUS rt_clamp_get_vch_alrm(UINT lset, INT *alrm_val);       */
/* extern STATUS rt_clamp_set_vcl_alrm(UINT lset, INT alrm_val);        */
/* extern STATUS rt_clamp_get_vcl_alrm(UINT lset, INT *alrm_val);       */
/* extern STATUS rt_clamp_set_all(UINT lset, RtClampSetup setup);       */
/* extern STATUS rt_clamp_get_all(UINT lset, RtClampSetup *setup);      */


//##ModelId=3FCF75B10324
typedef enum { 	
  RT_RTE_PMU_SW,      
  RT_RTE_PMU_VCC_EVEN,
  RT_RTE_PMU_VCC_ODD,
  RT_RTE_PMU_VPP_EVEN,
  RT_RTE_PMU_VPP_ODD,
  RT_RTE_PMU_VAUX_EVEN,
  RT_RTE_PMU_VAUX_ODD,
  RT_RTE_PMU_GROUND,
  RT_RTE_PMU_LOAD_BOARD,
  RT_RTE_PMU_VCC0 = RT_RTE_PMU_VCC_EVEN,
  RT_RTE_PMU_VCC1,
  RT_RTE_PMU_VPP0,
  RT_RTE_PMU_VPP1,
} RtRtePmu;
enum
{
    RT_OMNI_CHK_SINGLE_SLICE = 1 << 0,
    RT_EMU_CHK_SINGLE_SLICE  = 1 << 1,
    RT_ANC_CHK_SINGLE_SLICE  = 1 << 2,
    RT_OMNI_CHK_BROADCAST    = 1 << 3,
    RT_EMU_CHK_BROADCAST     = 1 << 4,
    RT_ANC_CHK_BROADCAST     = 1 << 5,
    RT_OMNI_CHK_MULTICAST    = 1 << 6,
    RT_EMU_CHK_MULTICAST     = 1 << 7,
    RT_ANC_CHK_MULTICAST     = 1 << 8,
    RT_EXPAND_CHK_SLICE      = 1 << 9,
    RT_OMNI_CHK_ANY_SLICE = RT_OMNI_CHK_SINGLE_SLICE|RT_OMNI_CHK_BROADCAST|RT_OMNI_CHK_MULTICAST,
    RT_EMU_CHK_ANY_SLICE  = RT_EMU_CHK_SINGLE_SLICE |RT_EMU_CHK_BROADCAST |RT_EMU_CHK_MULTICAST ,
    RT_ANC_CHK_ANY_SLICE  = RT_ANC_CHK_SINGLE_SLICE |RT_ANC_CHK_BROADCAST |RT_ANC_CHK_MULTICAST ,
};
enum
{
     RT_DPS_CHK_VCC            = RT_EXPAND_CHK_SLICE << 0,
     RT_DPS_CHK_VPP            = RT_EXPAND_CHK_SLICE << 1,
     RT_DPS_CHK_VAUX           = RT_EXPAND_CHK_SLICE << 2,
     RT_DPS_CHK_NO_VAUX        = RT_DPS_CHK_VCC | RT_DPS_CHK_VPP,
     RT_DPS_CHK_ANY_V          = RT_DPS_CHK_NO_VAUX | RT_DPS_CHK_VAUX,
     RT_DPS_CHK_SINGLE_SLICE   = RT_ANC_CHK_SINGLE_SLICE,
     RT_DPS_CHK_BROADCAST      = RT_ANC_CHK_BROADCAST,   
     RT_DPS_CHK_MULTICAST      = RT_ANC_CHK_MULTICAST,   
     RT_DPS_CHK_ANY_SLICE      = RT_ANC_CHK_ANY_SLICE,   
};
/*
 * DPS Current Alarm Functions
 */
//##ModelId=3FCF75AB01BD
typedef enum 
{ 				
	RT_DPS_COMPARE_ENABLE,
	RT_DPS_COMPARE_DISABLE,
} RtDpsCmpEnbl;

//##ModelId=3FCF75AB0087
typedef enum 
{
	RT_DPS_ALARM,
	RT_DPS_NORMAL
} RtDpsAlrm;

extern STATUS  rt_dps_set_compare_enable (RtDps dps, RtDpsCmpEnbl high, RtDpsCmpEnbl low);
extern STATUS  rt_dps_get_compare_enable (RtDps dps, RtDpsCmpEnbl *high, RtDpsCmpEnbl *low);
extern STATUS  rt_dps_get_alarm (RtDps dps, int *alarm);
extern STATUS  rt_dps_get_unlatched_alarm (RtDps dps, int *alarm);
extern STATUS  rt_dps_clear_alarm (RtDps dps);


/*
 * CONVERSION FUNCTIONS 
 */
extern RtDpsMon rt_dps_to_mon (RtDps dps);
extern RtRtePmu rt_dps_to_rte (RtDps dps);
extern UINT rt_dps_to_slice (RtDps dps) ;
extern UINT rt_dps_to_slice_chk (RtDps dps, UINT mask, char *caller) ;
extern UINT rt_chan_to_slice (UINT chan);
extern STATUS rt_valid_slice_chk (UINT slice, UINT mask, char *caller) ;
/* Error return value */

#define RT_BAD_SLICE K_NUMSECTIONS

extern STATUS rt_rte_pmu_dut_con(UINT *vplist);
extern STATUS rt_rte_pmu_dut_dis(UINT *vplist);
/* extern STATUS rt_rte_pmu(RtRtePmu route); */
extern STATUS  rt_rte_pmu (UINT slice, RtRtePmu route);
extern STATUS  rt_k1_rte_pmu (RtRtePmu route);
extern STATUS rt_rte_dps(RtDps dps, int dpscon, int dutcon);
extern STATUS rt_rte_pmu_for_dps (RtDps dps);

//##ModelId=3FCF75AE0121
typedef enum {
  /* channel levels */
/*
 * gls 3/30/04
 *
  RT_VIH = A_ANC_BC_VAL_VIH,
  RT_VIL = A_ANC_BC_VAL_VIL,
  RT_VOH = A_ANC_BC_VAL_VOH,
  RT_VOL = A_ANC_BC_VAL_VOL,
  RT_IOH = A_ANC_BC_VAL_IOH,
  RT_IOL = A_ANC_BC_VAL_IOL,
  RT_VT  = A_ANC_BC_VAL_VTH,
  RT_VIHH= A_ANC_BC_VAL_VIHH,
  */
  RT_VIH,
  RT_VIL,
  RT_VOH,
  RT_VOL,
  RT_IOH,
  RT_IOL,
  RT_VT,
  RT_VIHH,
  /* DPS */
/*
 *   RT_DPS_MAIN   = RT_VIH,
 *   RT_DPS_ALT    = RT_VIL,
 *   RT_DPS_IHICMP = RT_VOH,
 *   RT_DPS_ILOCMP = RT_VOL,
 *   RT_DPS_ILIMIT = RT_IOH,
 */
  /* CLAMPS */
  RT_VCH_MAIN  = RT_VIH,
  RT_VCL_MAIN  = RT_VIL,
  RT_VCH_ALT   = RT_VOH,
  RT_VCL_ALT   = RT_VOL,
  RT_VCH_ALRM  = RT_IOH,
  RT_VCL_ALRM  = RT_IOL,
  /* VRload */
  RT_VRLD_LVL=RT_VIL,
} RtLvlReg;

  		  	/* dps levels */
//##ModelId=3FCF75AB022B
typedef enum {
  RT_DPS_MAIN,
  RT_DPS_ALT,
  RT_DPS_IHICMP,
  RT_DPS_ILOCMP,
  RT_DPS_ILIMIT,
} RtDpsLvlReg;
/* extern STATUS rt_rte_lvl_meas_con(UINT chan, RtLvlReg level); */
/* extern STATUS rt_rte_lvl_meas_dis();                          */
extern STATUS  rt_rte_lvl_meas_con (UINT chan, RtLvlReg level);
extern STATUS  rt_dps_rte_lvl_meas_con (RtDps dps, RtDpsLvlReg level);
extern STATUS  rt_rte_lvl_meas_dis (UINT slice);
extern STATUS  rt_k1_rte_lvl_meas_dis ( );

//##ModelId=3FCF75B90131
struct rt_analog_get_holder
{
    //##ModelId=3FCF75CB035D
    STATUS st;
    //##ModelId=3FCF75CB037C
    REAL val;
};

#ifdef __cplusplus
}
#endif

#endif /* rt_pmudps_DEFINED */
