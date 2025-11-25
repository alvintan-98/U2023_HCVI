#ifndef rt_pe_DEFINED
#define rt_pe_DEFINED


#include "system/include/rtlib/rt_common.h"



#ifdef __cplusplus
extern "C" {
#endif

/*
// INT type values in uV and nA 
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

// REAL type values in V and A 
typedef struct {
  REAL vil;
  REAL vih;
  REAL voh;
  REAL vol;
  REAL ioh;
  REAL iol;
  REAL vt;
  REAL vihh;
} RtLvlSetup_real;
*/
/* macros used for converting between IOH/IOL and VIOH/VIOL */
#define RtIloadI2V(i)  (VOLT((log10(i)-log10(MICROAMP(100)))))
#define RtIloadV2I(v)  ((INT)(MICROAMP(100)*pow(10,(double)v/VOLT(1))))

/* macros used for converting between IOH/IOL and VIOH/VIOL in fundamental units V and A */
#define RtIloadFI2V(i)  (log10(i)+4.0)
#define RtIloadFV2I(v)  (1e-4*pow(10.0,v))


/* broadcast type */
/* same as K1, take integer values in uV and nA, lset is dummy */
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

/* new in K2, take real values in V and A, no lset parameter */
extern STATUS rt_lvl_set_vih_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_vih_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_vil_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_vil_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_voh_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_voh_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_vol_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_vol_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_ioh_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_ioh_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_iol_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_iol_real (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_vt_real  (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_vt_real  (UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_vihh_real(UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_get_vihh_real(UINT *vplist, REAL *vallist);
extern STATUS rt_lvl_set_all_real (UINT *vplist, RtLvlSetup_real *lvlSetup);
extern STATUS rt_lvl_get_all_real (UINT *vplist, RtLvlSetup_real *lvlSetup);



/* channel type */
/* same as K1, take integer values in uV and nA, lset is dummy */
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

/* new in K2, take real values in V and A, no lset parameter */
extern STATUS rt_lvl_set_chan_vih_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_vih_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_vil_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_vil_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_voh_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_voh_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_vol_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_vol_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_ioh_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_ioh_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_iol_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_iol_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_vt_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_vt_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_vihh_real(UINT chan, REAL val);
extern STATUS rt_lvl_get_chan_vihh_real(UINT chan, REAL *val);
extern STATUS rt_lvl_set_chan_all_real(UINT chan, RtLvlSetup_real lvlSetup);
extern STATUS rt_lvl_get_chan_all_real(UINT chan, RtLvlSetup_real *lvlSetup);

/* special boundary functions for IOH and IOL */
extern STATUS rt_lvl_set_IOH_bndry(REAL *bndry);
extern STATUS rt_lvl_set_IOL_bndry(REAL *bndry);
extern STATUS rt_lvl_get_IOH_bndry(REAL *bndry);
extern STATUS rt_lvl_get_IOL_bndry(REAL *bndry);


/* functions to get current active set of IOH/IOL gain offset */

//extern STATUS rt_lvl_get_chan_iload_calset(UINT chan, RtLvlReg reg, UINT *lset);


/***********************
   SWITCH ASIC CONTROL
 ***********************/
//##ModelId=3FCF75B20253
#define RT_SSET_NORM    6   /* reserved for normal configuration */
#define RT_SSET_OFF     7   /* reserved for disconnect configuration */



// names of all 6 registers for switches of each channel 
/*
typedef enum {
  RT_SW_CTRL	= A_ANC_BC_SW_REG0,
  RT_SW_MODE1	= A_ANC_BC_SW_REG1,
  RT_SW_MODE2   = A_ANC_BC_SW_REG2,
  RT_SW_MODE3   = A_ANC_BC_SW_REG3,
  RT_SW_MODE4	= A_ANC_BC_SW_REG4,
  RT_SW_MODE5	= A_ANC_BC_SW_REG5,
  // alias: mappings of mode registers 
  RT_SW_MODE_NORM  = RT_SW_MODE1,
  RT_SW_MODE_VIHH  = RT_SW_MODE2,
  RT_SW_MODE_PMU   = RT_SW_MODE3,
  RT_SW_MODE_OFF   = RT_SW_MODE4,
  RT_SW_MODE_TG_LOW= RT_SW_MODE5,
   //
   // obsoleted - to be removed after all references
   // have been removed.
   //
   //   RT_SW_MODE0   = 0,
   //   RT_SW_R2_VAL0 = 0,
   //   RT_SW_R2_VAL1 = 0,
  //    RT_SW_R2_VAL2 = 0,
  //    RT_SW_R2_VAL3 = 0,
  //    RT_SW_R3_VAL  = 0,
  //    RT_SW_MODE_RLOAD = 0,
  //    RT_SW_MODE_PPMUH = 0,
  //    RT_SW_MODE_PPMUL = 0,
  //    RT_SW_R2_VIHH    = 0,
  //    RT_SW_R2_RLOAD   = 0,
  //    RT_SW_R2_PPMUH   = 0,
  //    RT_SW_R2_PPMUL   = 0,
} RtSwReg;
*/


/* 
 * SW control: allow DG or TG control
 */
/*
typedef enum {
  RT_SW_DB_CTRL,
  RT_SW_TG_CTRL,
} RtSwCtrl;
*/

/*
 * SW mode: these are the modes controlled from DB
 */
/*
typedef enum {
  RT_SW_OFF  = 1<<0,       // off      
  RT_SW_NORM = 1<<1,       // normal   
  RT_SW_VIHH = 1<<2,       // vihh     
  RT_SW_PMU  = 1<<3,       // pmu      
} RtSwMode;
*/

/*
typedef struct {
  INT R2;
  INT vihh;
} RtSwR2;
*/

extern STATUS rt_sw_set_ctrl(UINT sset, UINT *vplist, RtSwCtrl *vallist);
extern STATUS rt_sw_get_ctrl(UINT sset, UINT *vplist, RtSwCtrl *vallist);
extern STATUS rt_sw_set_mode(UINT sset, UINT *vplist, RtSwMode *vallist);
extern STATUS rt_sw_get_mode(UINT sset, UINT *vplist, RtSwMode *vallist);
extern STATUS rt_sw_set_ctrl_mode(UINT sset, UINT *vplist, RtSwCtrl *ctrllist, RtSwMode *modelist);
extern STATUS rt_sw_get_ctrl_mode(UINT sset, UINT *vplist, RtSwCtrl *ctrllist, RtSwMode *modelist);

extern STATUS rt_sw_set_reg(UINT sset, UINT *vplist, RtSwReg reg, UINT *vallist);
extern STATUS rt_sw_get_reg(UINT sset, UINT *vplist, RtSwReg reg, UINT *vallist);
/*
extern STATUS rt_sw_set_rloadR2(UINT sset, UINT *vplist, RtSwR2 *vallist);
extern STATUS rt_sw_get_rloadR2(UINT sset, UINT *vplist, RtSwR2 *vallist);
extern STATUS rt_sw_set_R3(UINT sset, UINT *vplist, INT *vallist);
extern STATUS rt_sw_get_R3(UINT sset, UINT *vplist, INT *vallist);
*/


/***********************
         PPMU
 ***********************/
/*typedef enum {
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
*/


/* set and get Vrload levels for bottom voltage of system Vrload, QX */ 
/*
extern STATUS rt_lvl_set_vrld(UINT lset, INT vrld_val);
extern STATUS rt_lvl_get_vrld(UINT lset, INT *vrld_val);
*/
#ifdef __cplusplus
}
#endif

#endif /* rt_pe_DEFINED */
