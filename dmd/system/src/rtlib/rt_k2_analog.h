#ifndef rt_k2_analog_DEFINED
#define rt_k2_analog_DEFINED


#include "rt_pmudps.h"


#ifdef __cplusplus
extern "C" {
#endif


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


/************************
         ROUTE
 ************************/


extern STATUS rt_rte_sw(UINT chan, int sw5, int sw6);

/* Extra channels are channels beyond 48 normal channels in a slice,
These channels are named locally from slice point of view, say
channels XCH48, XCH49, XCH50 ....XCH52 of slice n. The definition of these
channels together with corresponding rt dpram functions provide
a support for setting/getting levels, gain and offset for these 
channels from channel point of view. Although they are actually
mapped to different DPSs and clamps. */

/*
typedef enum  {
  XCH48 = 48,					  // Extra channel 48 
  XCH49 = 49,					  // Extra channel 49 
  XCH50 = 50,					  // Extra channel 50 
  XCH51 = 51,					  // Extra channel 51 
  XCH52 = 52,					  // Extra channel 52 
  XCH_MIN =XCH48,
  XCH_MAX =XCH52,
}RtExtraCh;
*/

/************************
       Dual Port Ram
 ************************/
/*
 * gls 3/30/04
 */
#if 0
extern STATUS  rt_dpram_set_lvl(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_lvl (UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_gain(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_gain(UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_offset(UINT lset, UINT chan, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_offset(UINT lset, UINT chan, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_sw(UINT sset, UINT chan, RtSwReg  reg, UINT data);
extern STATUS  rt_dpram_get_sw(UINT sset, UINT chan, RtSwReg  reg, UINT *data);

extern STATUS  rt_dpram_set_dps_lvl (RtDps dps, RtDpsLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_dps_lvl (RtDps dps, RtDpsLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_dps_gain (RtDps dps, RtDpsLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_dps_gain (RtDps dps, RtDpsLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_dps_offset (RtDps dps, RtDpsLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_dps_offset (RtDps dps, RtDpsLvlReg reg, UINT *data);

extern STATUS  rt_dpram_set_xch_lvl(UINT slice, RtExtraCh xch, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_xch_lvl (UINT slice, RtExtraCh xch, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_xch_gain(UINT slice, RtExtraCh xch, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_xch_gain(UINT slice, RtExtraCh xch, RtLvlReg reg, UINT *data);
extern STATUS  rt_dpram_set_xch_offset(UINT slice, RtExtraCh xch, RtLvlReg reg, UINT data);
extern STATUS  rt_dpram_get_xch_offset(UINT slice, RtExtraCh xch, RtLvlReg reg, UINT *data);
#endif

/************************
      Miscelaneous
 ************************/
/*
enum RtPeAlrm {
  RT_PE_ALRM_PE_OVERT = 0x1,  // PE over temp          
  RT_PE_ALRM_VCL_TRIP = 0x2,  // channel lo clamp trip 
  RT_PE_ALRM_VCH_TRIP = 0x4,  // channel hi clamp trip 
};
*/

/*extern STATUS rt_pe_set_lsetp(UINT lset);
extern STATUS rt_pe_get_lsetp(UINT *lset);
extern STATUS rt_pe_set_lsetp_ram(UINT lsetp, UINT *val);
extern STATUS rt_pe_get_lsetp_ram(UINT *chlist,UINT addr,BYTE* pData);*/


/* Since there is only one lset in K2, function rt_pe_set_lsetp()
was deleted. However we need a function to start the updating of
levels from ANC SRAM to analog controller. This function will only
need to be called after system power up or after ANC reset */

extern STATUS rt_pe_start_lvl_update();

extern STATUS rt_pe_set_ssetp(UINT sset);
extern STATUS rt_pe_get_ssetp(UINT *sset);
extern STATUS rt_pe_set_ssetp_ram(UINT ssetp, UINT *val);
extern STATUS rt_pe_get_ssetp_ram(UINT *chlist,UINT addr,BYTE* pData);

extern STATUS rt_pe_get_alrm(UINT *slices, UINT *alrm);
extern STATUS rt_pe_get_anc_busy(BOOL *busy);
extern STATUS rt_pe_get_interrupt(UINT *slices, UINT *interrupt);

extern STATUS rt_anc_get_curvp(UINT *chlist);
extern STATUS rt_pe_get_curlset(UINT *chlist, BYTE *lset);
extern STATUS rt_pe_get_cursset(UINT *chlist, BYTE *sset);

extern STATUS rt_pe_set_pins_power_down(UINT sset);

/* source selection for Kalos 96 */
/* extern STATUS rt_anc_select_readback(enum RtKalosMode masterORslave); */

#ifdef __cplusplus
}
#endif

#endif /* rt_k2_analog_DEFINED */
