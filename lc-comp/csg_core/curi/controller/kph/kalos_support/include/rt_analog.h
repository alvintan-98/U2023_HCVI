#ifndef rt_analog_DEFINED
#define rt_analog_DEFINED


#include "rt_global.h"



#ifdef __cplusplus
extern "C" {
#endif



typedef struct {
  INT vil;
  INT vih;
  INT voh;
  INT vol;
  INT ioh;
  INT iol;
  INT vt;
  INT vihh;
} RtLvlSetup;

/* macros used for converting between IOH/IOL and VIOH/VIOL */
#define RtIloadI2V(i)  (VOLT((log10(i)-log10(MICROAMP(100)))))
#define RtIloadV2I(v)  ((INT)(MICROAMP(100)*pow(10,(double)v/VOLT(1))))


/* broadcast type */
extern STATUS rt_lvl_set_vih (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_vih (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_vil (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_vil (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_voh (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_voh (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_vol (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_vol (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_ioh (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_ioh (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_iol (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_iol (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_vt  (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_vt  (UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_vihh(UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_get_vihh(UINT lset, UINT *vplist, INT *vallist);
extern STATUS rt_lvl_set_all (UINT lset, UINT *vplist, RtLvlSetup *lvlSetup);
extern STATUS rt_lvl_get_all (UINT lset, UINT *vplist, RtLvlSetup *lvlSetup);

/* channel type */
extern STATUS rt_lvl_set_chan_vih(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_vih(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_vil(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_vil(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_voh(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_voh(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_vol(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_vol(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_ioh(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_ioh(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_iol(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_iol(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_vt(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_vt(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_vihh(UINT lset, UINT chan, INT val);
extern STATUS rt_lvl_get_chan_vihh(UINT lset, UINT chan, INT *val);
extern STATUS rt_lvl_set_chan_all(UINT lset, UINT chan, RtLvlSetup lvlSetup);
extern STATUS rt_lvl_get_chan_all(UINT lset, UINT chan, RtLvlSetup *lvlSetup);

/*
 * Normally the analog section to access is derived
 * from the channel number. Psuedo channel writes 
 * affect both master and slave registers. These
 * macros can be OR'd with the channel number to 
 * override this and control the master and slave
 * boards independantly. This applies to the DPS
 * and DPRAM functions.
 */
#define RT_DPRAM_MASTER 0x10000000
#define RT_DPRAM_SLAVE  0x20000000
#define RT_DPRAM_SMASK  0x30000000
#define RT_DPRAM_SLSB   28

/***********************
   SWITCH ASIC CONTROL
 ***********************/
#define RT_SSET_NORM    6   /* reserved for normal configuration */
#define RT_SSET_OFF     7   /* reserved for disconnect configuration */


/* names of all 10 registers for each SW ASIC */
typedef enum {
  RT_SW_MODE0   = A_ANC_SSET_SW_MODE0,
  RT_SW_MODE1   = A_ANC_SSET_SW_MODE1,
  RT_SW_MODE2   = A_ANC_SSET_SW_MODE2,
  RT_SW_MODE3   = A_ANC_SSET_SW_MODE3,
  RT_SW_R2_VAL0 = A_ANC_SSET_SW_R2_VAL0,
  RT_SW_R2_VAL1 = A_ANC_SSET_SW_R2_VAL1,
  RT_SW_R2_VAL2 = A_ANC_SSET_SW_R2_VAL2,
  RT_SW_R2_VAL3 = A_ANC_SSET_SW_R2_VAL3,
  RT_SW_CTRL    = A_ANC_SSET_SW_CTRL,
  RT_SW_R3_VAL  = A_ANC_SSET_SW_R3_VAL,
  /* alias: mappings of mode and R2 registers */
  RT_SW_MODE_VIHH  = RT_SW_MODE0,
  RT_SW_MODE_RLOAD = RT_SW_MODE1,
  RT_SW_MODE_PPMUH = RT_SW_MODE2,
  RT_SW_MODE_PPMUL = RT_SW_MODE3,
  RT_SW_R2_VIHH    = RT_SW_R2_VAL0,
  RT_SW_R2_RLOAD   = RT_SW_R2_VAL1,
  RT_SW_R2_PPMUH   = RT_SW_R2_VAL2,
  RT_SW_R2_PPMUL   = RT_SW_R2_VAL3,
} RtSwReg;

/* 
 * SW control: allow DG or TG control
 */
typedef enum {
  RT_SW_DB_CTRL,
  RT_SW_TG_CTRL,
} RtSwCtrl;

/*
 * SW mode: these are the modes controlled from DB
 */
typedef enum {
  RT_SW_OFF  = 1<<0,       /* off      */
  RT_SW_NORM = 1<<1,       /* normal   */
  RT_SW_RLD  = 1<<2,       /* rload    */
  RT_SW_VIHH = 1<<3,       /* vihh     */
  RT_SW_PMU  = 1<<4,       /* pmu      */
  RT_SW_CAL  = 1<<5,       /* caldiag  */
} RtSwMode;

typedef struct {
  INT R2;
  INT vihh;
} RtSwR2;

extern STATUS rt_sw_set_ctrl(UINT sset, UINT *vplist, RtSwCtrl *vallist);
extern STATUS rt_sw_get_ctrl(UINT sset, UINT *vplist, RtSwCtrl *vallist);
extern STATUS rt_sw_set_mode(UINT sset, UINT *vplist, RtSwMode *vallist);
extern STATUS rt_sw_get_mode(UINT sset, UINT *vplist, RtSwMode *vallist);
extern STATUS rt_sw_set_rloadR2(UINT sset, UINT *vplist, RtSwR2 *vallist);
extern STATUS rt_sw_get_rloadR2(UINT sset, UINT *vplist, RtSwR2 *vallist);
extern STATUS rt_sw_set_R3(UINT sset, UINT *vplist, INT *vallist);
extern STATUS rt_sw_get_R3(UINT sset, UINT *vplist, INT *vallist);
extern STATUS rt_sw_set_ctrl_mode(UINT sset, UINT *vplist, RtSwCtrl *ctrllist, RtSwMode *modelist);
extern STATUS rt_sw_get_ctrl_mode(UINT sset, UINT *vplist, RtSwCtrl *ctrllist, RtSwMode *modelist);

extern STATUS rt_sw_set_reg(UINT sset, UINT *vplist, RtSwReg reg, UINT *vallist);
extern STATUS rt_sw_get_reg(UINT sset, UINT *vplist, RtSwReg reg, UINT *vallist);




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

typedef enum {
  RT_ADC_GAIN_X1  = 0x0,
  RT_ADC_GAIN_X10 = 0x1,
} RtAdcGain;

typedef enum {
  RT_ADC_TRIG_TG  = 0x0,
  RT_ADC_TRIG_DB = 0x1,
} RtAdcTrig;

typedef struct {
  RtAdcSel sel;
  RtAdcGain gain;
  RtAdcTrig trig;
  UINT sampleCnt;
  UINT averageRate;
  INT  lolim;
  INT  hilim;
} RtAdcSetup;

extern STATUS rt_adc_set_input(RtAdcSel sel, RtAdcGain gain);
extern STATUS rt_adc_get_input(RtAdcSel *sel, RtAdcGain *gain);
extern STATUS rt_adc_set_trig(RtAdcTrig trig);
extern STATUS rt_adc_get_trig(RtAdcTrig *trig);
extern STATUS rt_adc_set_sampling(UINT sampleCnt, UINT averageRate);
extern STATUS rt_adc_get_sampling(UINT *sampleCnt, UINT *averageRate);
extern STATUS rt_adc_set_limit(INT lolim, INT hilim);
extern STATUS rt_adc_get_limit(INT *lolim, INT *hilim);
extern STATUS rt_adc_set_all(RtAdcSetup adcSetup);
extern STATUS rt_adc_get_all(RtAdcSetup *adcSetup);
extern STATUS rt_adc_measure(void);
extern STATUS rt_adc_get_mval(UINT addr, INT *val);
extern STATUS rt_adc_get_busy(BOOL *busy);
extern STATUS rt_adc_get_dual_comparator(UINT *lo_cmp, UINT *hi_cmp);
extern STATUS rt_adc_get_fail(BOOL *fail);



/***************
  PMU CONTROL
 ***************/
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

typedef enum {
  RT_PMU_RNGE_OFF,
  RT_PMU_RNGE_25MA,
  RT_PMU_RNGE_2D5MA,
  RT_PMU_RNGE_250UA,
  RT_PMU_RNGE_25UA,
  RT_PMU_RNGE_2D5UA,
} RtPmuRnge;

typedef enum { 				
  RT_PMU_CLMP_LO = 0x0,
  RT_PMU_CLMP_HI = 0x1,
  /* alias */
  RT_PMU_CLMP_N1_7D5 = RT_PMU_CLMP_LO,
  RT_PMU_CLMP_N5_15 = RT_PMU_CLMP_HI,
} RtPmuClmp;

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

extern STATUS rt_pmu_set_mode_rnge(RtPmuMode pmuMode, RtPmuRnge pmuRnge);
extern STATUS rt_pmu_get_mode(RtPmuMode *pmuMode);
extern STATUS rt_pmu_get_rnge(RtPmuRnge *pmuRnge);
extern STATUS rt_pmu_set_clmp(RtPmuClmp clmp);
extern STATUS rt_pmu_get_clmp(RtPmuClmp *clmp);
extern STATUS rt_pmu_set_trig(RtAdcTrig trig);
extern STATUS rt_pmu_get_trig(RtAdcTrig *trig);
extern STATUS rt_pmu_set_sampling(UINT sampleCnt, UINT averageRate);
extern STATUS rt_pmu_get_sampling(UINT *sampleCnt, UINT *averageRate);
extern STATUS rt_pmu_set_limit(INT lolim, INT hilim);
extern STATUS rt_pmu_get_limit(INT *lolim, INT *hilim);
extern STATUS rt_pmu_set_fval(INT val);
extern STATUS rt_pmu_get_fval(INT *val);
extern STATUS rt_pmu_set_all(RtPmuSetup pmuSetup);
extern STATUS rt_pmu_get_all(RtPmuSetup *pmuSetup);
extern STATUS rt_pmu_measure(void);
extern STATUS rt_pmu_get_mval(UINT addr, INT *val);
extern STATUS rt_pmu_get_mval_real(UINT addr, REAL *val);
extern STATUS rt_pmu_get_dual_comparator(UINT *lo_cmp, UINT *hi_cmp);
extern STATUS rt_pmu_set_bump(INT val);
extern STATUS rt_pmu_get_bump(INT *val);

/* Showbiz addition */
extern STATUS rt_pmu_get_caldac(UINT num, UINT* val);
extern STATUS rt_pmu_get_cmr(UINT num, UINT* val);
extern STATUS rt_pmu_get_calmode(UINT* mode);


/***********************
         PPMU
 ***********************/
typedef enum {
  RT_PPMU_FVMIH,
  RT_PPMU_FVMIL,
}RtPpmuMode;
    
typedef struct {
  RtPpmuMode mode;
  INT fval;
  INT mval;
  INT lolim;
  INT hilim;
  REAL stbl;
} RtPpmuSetup;

extern STATUS rt_ppmu_get_setup (UINT sset, UINT *vplist, RtPpmuSetup *vallist);



/************************
          DPS
 ************************/
typedef enum {
  RT_DPS_VCC0,
  RT_DPS_VCC1,
  RT_DPS_VPP0,
  RT_DPS_VPP1,
#ifdef KALOS96
  RT_DPS_VCC0_M = RT_DPS_VCC0|RT_DPRAM_MASTER,
  RT_DPS_VCC1_M = RT_DPS_VCC1|RT_DPRAM_MASTER,
  RT_DPS_VPP0_M = RT_DPS_VPP0|RT_DPRAM_MASTER,
  RT_DPS_VPP1_M = RT_DPS_VPP1|RT_DPRAM_MASTER,

  RT_DPS_VCC0_S = RT_DPS_VCC0|RT_DPRAM_SLAVE,
  RT_DPS_VCC1_S = RT_DPS_VCC1|RT_DPRAM_SLAVE,
  RT_DPS_VPP0_S = RT_DPS_VPP0|RT_DPRAM_SLAVE,
  RT_DPS_VPP1_S = RT_DPS_VPP1|RT_DPRAM_SLAVE,
#endif
} RtDps;

typedef enum {
  RT_DPS_SEL_MAIN,
  RT_DPS_SEL_ALT,
  RT_DPS_SEL_DZ,
} RtDpsSel;

typedef enum { 				
  RT_DPS_BP_DB_CON,
  RT_DPS_BP_DB_DIS,
  RT_DPS_BP_TG_CLK,
} RtDpsBp;

typedef enum { 				
  RT_DPS_BW_FAST,
  RT_DPS_BW_SLOW,
} RtDpsBw;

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
extern UINT   rt_dps_section(UINT dps);

/* current monitor used for both DPS and channel clamps */
typedef enum { 				
  RT_DPS_MON_VCC0,
  RT_DPS_MON_VCC1,
  RT_DPS_MON_VPP0,
  RT_DPS_MON_VPP1,
  RT_DPS_MON_VCH,  /* chan high clamp */
  RT_DPS_MON_VCL,  /* chan low clamp  */
  RT_DPS_MON_HIZ,  /* mux tri-stated  */
} RtDpsMon;

extern STATUS rt_dps_set_mon(RtDpsMon mon);
extern STATUS rt_dps_get_mon(RtDpsMon *mon);
extern STATUS rt_dps_get_mval(UINT addr, INT *val);


/************************
     CHANNEL CLAMP
 ************************/
typedef enum {
  RT_CLAMP_SEL_MAIN,
  RT_CLAMP_SEL_ALT,
  RT_CLAMP_SEL_HARD,
} RtClampSel;

typedef struct {
  INT vcl_main;
  INT vch_main;
  INT vcl_alt;
  INT vch_alt;
  INT vcl_alrm;
  INT vch_alrm;
  RtClampSel sel;
} RtClampSetup;

extern STATUS rt_clamp_set_vch_volt(UINT lset, INT main, INT alt);
extern STATUS rt_clamp_get_vch_volt(UINT lset, INT *main, INT *alt);
extern STATUS rt_clamp_set_vcl_volt(UINT lset, INT main, INT alt);
extern STATUS rt_clamp_get_vcl_volt(UINT lset, INT *main, INT *alt);
extern STATUS rt_clamp_set_main_alt(RtClampSel sel);
extern STATUS rt_clamp_get_main_alt(RtClampSel *sel);
extern STATUS rt_clamp_set_vch_alrm(UINT lset, INT alrm_val);
extern STATUS rt_clamp_get_vch_alrm(UINT lset, INT *alrm_val);
extern STATUS rt_clamp_set_vcl_alrm(UINT lset, INT alrm_val);
extern STATUS rt_clamp_get_vcl_alrm(UINT lset, INT *alrm_val);
extern STATUS rt_clamp_set_all(UINT lset, RtClampSetup setup);
extern STATUS rt_clamp_get_all(UINT lset, RtClampSetup *setup);



/************************
         ROUTE
 ************************/
typedef enum {
  /* channel levels */
  RT_VIH = A_ANC_LSET_VIH_VAL,
  RT_VIL = A_ANC_LSET_VIL_VAL,
  RT_VOH = A_ANC_LSET_VOH_VAL,
  RT_VOL = A_ANC_LSET_VOL_VAL,
  RT_IOH = A_ANC_LSET_IOH_VAL,
  RT_IOL = A_ANC_LSET_IOL_VAL,
  RT_VT  = A_ANC_LSET_VTH_VAL,
  RT_VIHH= A_ANC_LSET_VIHH_VAL,
  /* DPS */
  RT_DPS_MAIN   = RT_VIH,
  RT_DPS_ALT    = RT_VIL,
  RT_DPS_IHICMP = RT_VOH,
  RT_DPS_ILOCMP = RT_VOL,
  RT_DPS_ILIMIT = RT_IOH,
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

/* set and get Vrload levels for bottom voltage of system Vrload, QX */ 

extern STATUS rt_lvl_set_vrld(UINT lset, INT vrld_val);
extern STATUS rt_lvl_get_vrld(UINT lset, INT *vrld_val);

typedef enum { 	
  RT_RTE_PMU_SW,      
  RT_RTE_PMU_VCC0,
  RT_RTE_PMU_VCC1,
  RT_RTE_PMU_VPP0,
  RT_RTE_PMU_VPP1,
  RT_RTE_PMU_VCH,
  RT_RTE_PMU_VCL,
} RtRtePmu;


extern STATUS rt_rte_pmu_dut_con(UINT *vplist);
extern STATUS rt_rte_pmu_dut_dis(UINT *vplist);
extern STATUS rt_rte_pmu(RtRtePmu route);
extern STATUS rt_rte_dps(RtDps dps, int dpscon, int dutcon);
extern STATUS rt_rte_sw(UINT chan, int sw5, int sw6);
extern STATUS rt_rte_lvl_meas_con(UINT chan, RtLvlReg level);
extern STATUS rt_rte_lvl_meas_dis();

/************************
       Dual Port Ram
 ************************/
extern STATUS  rt_dpram_set_lvl(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_lvl (UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_gain(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_gain(UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_offset(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_offset(UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_sw(UINT sset, UINT chan, RtSwReg  reg, UINT data);
extern STATUS  rt_dpram_get_sw(UINT sset, UINT chan, RtSwReg  reg, UINT *data);


/************************
      Miscelaneous
 ************************/
enum RtPeAlrm {
  RT_PE_ALRM_PE_OVERT = 0x1,  /* PE over temp          */
  RT_PE_ALRM_VCL_TRIP = 0x2,  /* channel lo clamp trip */
  RT_PE_ALRM_VCH_TRIP = 0x4,  /* channel hi clamp trip */
};

extern STATUS rt_pe_set_lsetp(UINT lset);
extern STATUS rt_pe_get_lsetp(UINT *lset);
extern STATUS rt_pe_set_ssetp(UINT sset);
extern STATUS rt_pe_get_ssetp(UINT *sset);
extern STATUS rt_pe_set_lsetp_ram(UINT lsetp, UINT *val);
extern STATUS rt_pe_get_lsetp_ram(UINT *chlist,UINT addr,BYTE* pData);
extern STATUS rt_pe_set_ssetp_ram(UINT ssetp, UINT *val);
extern STATUS rt_pe_get_ssetp_ram(UINT *chlist,UINT addr,BYTE* pData);
extern STATUS rt_pe_get_alrm(UINT *alrm);
extern STATUS rt_pe_get_anc_busy(BOOL *busy);
extern STATUS rt_pe_get_interrupt(BOOL *inte);

extern STATUS rt_anc_get_curvp(UINT *chlist);
extern STATUS rt_pe_get_curlset(UINT *chlist, BYTE *lset);
extern STATUS rt_pe_get_cursset(UINT *chlist, BYTE *sset);

extern STATUS rt_pe_set_pins_power_down(UINT sset);

/* source selection for Kalos 96 */
extern STATUS rt_anc_select_readback(enum RtKalosMode masterORslave);
extern enum RtKalosMode rt_anc_get_readback();

#ifdef __cplusplus
}
#endif

#endif /* rt_analog_DEFINED */
