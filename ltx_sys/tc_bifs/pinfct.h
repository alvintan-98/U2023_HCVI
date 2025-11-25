/*******************************************************************************
 *  Copyright 1998, LTX Corporation, Westwood, MA
 *
 *  pinfct.h -- Prototypes for "pin" functions.
 *
 * Revision History:
 *
 * date     id   comments
 * ======== ==== ===============================================================
 *
 * 06-05-03 cheil Added QTMU
 * 06-02-01 krg     Added FXTMU
 * 05-03-15 mrl     Added DIGHSB
 * 05-03-15 mrl     Added HCOVI
 * 03-04-02 son  SPR LTXun25718 - Added set_sites()
 * 02-09-26 bkd  Added dpro_ptc() and dpro_ptc_list()
 * 02-03-01 jvf  SPR LTXun19945 - Added awghr_ptc() and awghr_ptc_list()
 * 02-02-25 jvf  SPR LTXun19945 - Added dighr_ptc() and dighr_ptc_list()
 * 00-08-07 dlr  Added rfmp support
 * 99-11-16 pssm included prototypes for cps_ptc and cps_ptc_list
 * 
 *******************************************************************************/

#ifndef PINFCT_H
#define PINFCT_H

#include "include/ltx_std.h"

/* Simple BIFs */

VOID pin_resource(VOID);
VOID pin_connection(VOID);
VOID pin_instrument(VOID);

VOID ap_ptc(VOID);
VOID apcbits_ptc(VOID);
VOID fxcbits_ptc(VOID);
VOID aws_ptc(VOID);
VOID cbits_ptc(VOID);
VOID dp_ptc(VOID);
VOID dps_ptc(VOID);
VOID pps_ptc(VOID);
VOID sms_ptc(VOID);
VOID user_instrument_ptc(VOID);
VOID vref_ptc(VOID);
VOID servo_ptc(VOID);
VOID sampvm_ptc(VOID);
VOID qdcl_ptc(VOID);
VOID hsdvr_ptc(VOID);
VOID dfilter_ptc(VOID);
VOID dcload_ptc(VOID);
VOID ag_ptc(VOID);
VOID rfp_ptc(VOID);
VOID rfmp_ptc(VOID);
VOID cps_ptc(VOID);
VOID vxgto_ptc(VOID);
VOID extmop_ptc(VOID);
VOID dighr_ptc(VOID);
VOID awghs_ptc(VOID);
VOID dighs_ptc(VOID);
VOID dighsb_ptc(VOID);
VOID awghr_ptc(VOID);
VOID ovi_ptc(VOID);   
VOID hcovi_ptc(VOID); 
VOID fcs_ptc(VOID);     
VOID awg_ptc(VOID);   
VOID dig_ptc(VOID);    
VOID ddp_ptc(VOID);  
VOID cxrf_ptc(VOID);   
VOID ppvi_ptc(VOID);     
VOID vi16_ptc(VOID);     
VOID ovicb_ptc(VOID);     
VOID hcovicb_ptc(VOID);     
VOID hvvi_ptc(VOID);     
VOID cxhvdp_ptc(VOID);     
VOID dpro_ptc(VOID);
VOID sia_ptc(VOID);
VOID gtom_ptc(VOID);
VOID fx1tmu_ptc(VOID);
VOID qtmu_ptc(VOID);
VOID vs1k_ptc(VOID);

VOID ap_ptc_list(VOID);
VOID apcbits_ptc_list(VOID);
VOID fxcbits_ptc_list(VOID);
VOID aws_ptc_list(VOID);
VOID cbits_ptc_list(VOID);
VOID dp_ptc_list(VOID);
VOID dps_ptc_list(VOID);
VOID pps_ptc_list(VOID);
VOID sms_ptc_list(VOID);
VOID user_instrument_ptc_list(VOID);
VOID vref_ptc_list(VOID);
VOID servo_ptc_list(VOID);
VOID sampvm_ptc_list(VOID);
VOID qdcl_ptc_list(VOID);
VOID hsdvr_ptc_list(VOID);
VOID dfilter_ptc_list(VOID);
VOID dcload_ptc_list(VOID);
VOID ag_ptc_list(VOID);
VOID rfp_ptc_list(VOID);
VOID rfmp_ptc_list(VOID);
VOID cps_ptc_list(VOID);
VOID vxgto_ptc_list(VOID);
VOID extmop_ptc_list(VOID);
VOID dighr_ptc_list(VOID);
VOID awghr_ptc_list(VOID);
VOID dighs_ptc_list(VOID);
VOID dighsb_ptc_list(VOID);
VOID awghs_ptc_list(VOID);
VOID ovi_ptc_list(VOID);    
VOID hcovi_ptc_list(VOID);     
VOID fcs_ptc_list(VOID);     
VOID awg_ptc_list(VOID);   
VOID dig_ptc_list(VOID);    
VOID ddp_ptc_list(VOID);  
VOID cxrf_ptc_list(VOID);   
VOID ppvi_ptc_list(VOID);     
VOID vi16_ptc_list(VOID);     
VOID ovicb_ptc_list(VOID);     
VOID hcovicb_ptc_list(VOID);     
VOID hvvi_ptc_list(VOID);     
VOID cxhvdp_ptc_list(VOID);     
VOID dpro_ptc_list(VOID);
VOID sia_ptc_list(VOID);
VOID gtom_ptc_list(VOID);
VOID qtmu_ptc_list(VOID);
VOID vs1k_ptc_list(VOID);

VOID user_instrument_id(VOID);

/* Called by syntax */
VOID pin_test_value(VOID);

VOID pin_activate_conn(VOID);

VOID pin_activate_site(VOID);

VOID convert_multisite(VOID);

VOID get_active_sites(VOID);
VOID get_expr_site(VOID);

VOID set_sites(VOID);

VOID test_value_with_mode(VOID);
VOID test_value(VOID);
VOID get_test_pins(VOID);
VOID extm_limit_struct(VOID);


VOID dlog_text(VOID);

VOID debug_text(VOID);

#endif /* PINFCT_H */
