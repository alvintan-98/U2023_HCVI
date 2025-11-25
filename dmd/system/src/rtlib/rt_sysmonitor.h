#ifndef rt_sysmonitor_DEFINED
#define rt_sysmonitor_DEFINED

#include <assert.h>
//#include <rt_units.h>
#include "rt_common.h"
#include "/vobs/dmd/system/include/rtlib/ktypes_64.h"
#include "/vobs/dmd/system/include/rtlib/osid.h"

#ifdef __cplusplus
extern "C" {
#endif


/******************************************
 ***         System Monitor             ***
 ******************************************/
//##ModelId=3FCF75B20307
typedef enum {
  /* PE ASIC TEMPERATURE */      
  RT_SYSM_PE0_TEMP  = 0,
  RT_SYSM_PE1_TEMP  = 1,
  RT_SYSM_PE2_TEMP  = 2,
  RT_SYSM_PE3_TEMP  = 3,
  RT_SYSM_PE4_TEMP  = 4,
  RT_SYSM_PE5_TEMP  = 5,
  RT_SYSM_PE6_TEMP  = 6,
  RT_SYSM_PE7_TEMP  = 7,
  RT_SYSM_PE8_TEMP  = 8,
  RT_SYSM_PE9_TEMP  = 9,
  RT_SYSM_PE10_TEMP = 10,         
  RT_SYSM_PE11_TEMP = 11,
  /* SW ASIC TEMPERATURE */      
  RT_SYSM_SW0_TEMP  = 12,
  RT_SYSM_SW1_TEMP  = 13,
  RT_SYSM_SW2_TEMP  = 14,
  RT_SYSM_SW3_TEMP  = 15,
  RT_SYSM_SW4_TEMP  = 16,
  RT_SYSM_SW5_TEMP  = 17,
  /* DPS TEMPERATURE */          
  RT_SYSM_DPS_TEMP  = 18,
  /* TG ASIC TEMPERATURE */      
  RT_SYSM_TG0_TEMP  = 19,
  RT_SYSM_TG1_TEMP  = 20,
  RT_SYSM_TG2_TEMP  = 21,
  RT_SYSM_TG3_TEMP  = 22,
  RT_SYSM_TG4_TEMP  = 23,
  RT_SYSM_TG5_TEMP  = 24,
  RT_SYSM_TG6_TEMP  = 25,
  RT_SYSM_TG7_TEMP  = 26,
  RT_SYSM_TG8_TEMP  = 27,
  /* PG ASIC TEMPERATURE */
  RT_SYSM_PG0_TEMP  = 28,
  RT_SYSM_PG1_TEMP  = 29,
  RT_SYSM_PG2_TEMP  = 30,
  /* TG ASIC CTLVDD */
  RT_SYSM_TG0CTLVDD  = 31,   
  RT_SYSM_TG1CTLVDD  = 32,   
  RT_SYSM_TG2CTLVDD  = 33,   
  RT_SYSM_TG3CTLVDD  = 34,   
  RT_SYSM_TG4CTLVDD  = 35,   
  RT_SYSM_TG5CTLVDD  = 36,   
  RT_SYSM_TG6CTLVDD  = 37,   
  RT_SYSM_TG7CTLVDD  = 38,   
  RT_SYSM_TG8CTLVDD  = 39,   
  /* KALOS VOLTAGES */
  RT_SYSM_P3D3_VOLT  = 40,        
  RT_SYSM_P5_VOLT    = 41,   
  RT_SYSM_DGT_VOLT   = 42,   
  RT_SYSM_AGND_VOLT  = 43,   
  RT_SYSM_BDZ_VOLT   = 44,   
  RT_SYSM_P14_VOLT   = 45,   
  RT_SYSM_P20_VOLT   = 46,   
  RT_SYSM_P10D5_VOLT = 47,   
  RT_SYSM_N2_VOLT    = 48,   
  RT_SYSM_N5D2_VOLT  = 49,   
  RT_SYSM_N15_VOLT   = 50,
  RT_SYSM_DGTAGND_VOLT = 51,

  /* Kalos-II Heat Evaluation */
  RT_SYSM_PE12_TEMP = 52,
  RT_SYSM_PE13_TEMP = 53,
  RT_SYSM_PE14_TEMP = 54,
  RT_SYSM_PE15_TEMP = 55,
  RT_SYSM_PE16_TEMP = 56,
  RT_SYSM_PE17_TEMP = 57,
  RT_SYSM_NUMTYPES
} RtSysmonKey;

extern STATUS rt_sysmonitor(int anc, RtSysmonKey key, INT *val);
extern STATUS rt_sysmonitor_get_mval(int anc, RtSysmonKey key, UINT addr, INT *val);
extern STATUS rt_sysmonitor_get_mux(int anc, RtSysmonKey* key);
extern STATUS rt_sysmonitor_set_mux(int anc, RtSysmonKey key);
extern STATUS rt_sysmonitor_get_type(RtSysmonKey key, RtUnitType* type);
/*
 * definition used for system monitor 
 */
#define N_rt_system     52    /* Number of rt_system devices       */
#define N_DSP_ASICS      1    /* Number of DSP asics               */
#define N_TGCTLVDD       9    /* Number of TGCTLVDD asics          */
#define N_VOLTAGES      12    /* Number of VOLTAGE devices         */

 /*
 * Aliases and derived valued used by system monitor
 */
#define SM_pe_bgn 0
#define SM_sw_bgn N_PE_ASICS
#define SM_dsp_bgn ( N_PE_ASICS+N_SW_ASICS )
#define SM_tg_bgn ( N_PE_ASICS+N_SW_ASICS+N_DSP_ASICS )
#define SM_pg_bgn ( N_PE_ASICS+N_SW_ASICS+N_DSP_ASICS+N_BDTG_ASICS)
#define SM_tgctlvdd_bgn 0
#define SM_volt_bgn N_TGCTLVDD
#define SM_voltages N_VOLTAGES+N_TGCTLVDD
#define SM_temp_asics SM_pg_bgn+N_PGASICS

#ifdef __cplusplus
}
#endif

#endif

