/* Files depends on the following includes:
 *
 *      tm.h
 *      tc_cmds.h
 *
 */

/* Status structure of a piece of hardware */

/*             Copyright 1984, LTX Corporation, Westwood, MA
 */ 
/*  Revision: 
 *      02-05-21    ming    Changed SYMBOL_LIST to use LL. ALIGNMENT project
 *      02-05-16    ming    Changed P_LIST to use LL. ALIGNMENT project
 *      95-08-03    jfs     Added variable decls for RF01, RF02 SD project SPR6975.
 *      03/11/95    pk      SPR #6152 - remove DPS_STAT definition - it's been
 *                              replaced with DPS_STATUS struct defined in
 *                              dps_status.h
 *      08/02/94    jfs     Completed incomplete structure definitions to help in gdb.
 *      04/21/94    alb     Added COUNT * parameter to print_hw
 *      03/06/94    alb     R5.0: add IPC_MSG & parameter to rd_status
 *      11/22/93    pk      SPR #2807 - change dbg_alrms() prototype
 *      11/14/91    Ruth    ANSI TASK FORCE
 *      09/24/91    REC     corrected ansification problems with hardware pin lists
 *      01/30/91    Ruth    - modified for ansi and c++
 *      4/24/89     ajb     - moved MAX_NO_CBITS from here to cbits_ops.h
 *      10/05/88    JRH     - delete old UTM_STAT struct.
 *      07/21/88    JRH     - add Cbits to status display.
 */
#ifndef HSD_TAB_H
#define HSD_TAB_H

#include <util/ltx_trans_path.h>
#include "include/cbits_ops.h"
#include "include/tc_cmds.h"
#include "include/dp_status_page.h"
#include "include/hsd.h"
#include "include/ipc_msg.hxx"

#ifdef  _LTX_CXX
    extern "C" {
#endif

typedef struct car_struct 
    {
    FLOAT   speed;
    WORD    oil_pres;
    WORD    gear;
    WORD    heat_on;
    FLOAT   heat_val;
    WORD    fan;
    WORD    light_val;
    WORD    high_beam;
    WORD    trunk;
    WORD    turn_on;
    WORD    turn_val;
    } CAR_STRUCT; 

typedef struct _rs232_stat
    {
    WORD    speed;
    WORD    bpc;
    WORD    stb;
    WORD    par;
    WORD    mod;
    WORD    line;
    WORD    echo;
    WORD    chan;
    WORD    e_chr;
    union { /* no endian issue since not used */
        BYTE    partial[4];
        LWORD   entire;
    } rec_term;
    } RS232_STAT; 

typedef struct _ugpib_stat {
    WORD    remote;
    FLOAT   tm_out;
    WORD    srq_pend;
    } UGPIB_STAT;

typedef struct _cbits_stat{
    BYTE    bit[MAX_NO_CBITS];  /* MAX_NO_CBITS found in cbits_ops.h */
    } CBITS_STAT;
/*
typedef struct {
    WORD    seta;
    WORD    reada;
    WORD    setb;
    WORD    readb;
    } CBITS_STAT; 
 */

typedef struct _phctr_stat
    {
    WORD  signal;          /* last signal - null, if none. */
    WORD  th_power;        /* test head power on?  Yes or NO */ 
    WORD  data_to_tc;      /* data for tc pending? YES or NO */
    LWORD read_data_ptr;   /* address of most current data to tc */
    } PHCTR_STAT;

typedef struct _phgpib_stat
    { 
    WORD  remote;          /* remote enabled?  YES or NO */
    WORD  srq_int;         /* srq interrupt enabled?  YES or NO */
    WORD  dev_ct;          /* if srq int enabled, device count */
    WORD  device[15];      /* if srq int enabled, device list */
    WORD  halt_type;       /* halt type - immediate or after tip */
    FLOAT timeout;         /* timeout duration in seconds */
    } PHGPIB_STAT;

typedef struct _tone_type
    {
    INT freq;              /* frequency in Hz */
    INT volume;            /* volume */
    INT period;            /* period in seconds */
    } TONE_TYPE;

typedef struct _phoc_stat
    {
    WORD       led;        /* led on or off */
    WORD       key;        /* key(s) pending?  YES or NO */
    TONE_TYPE  tone[3];    /* parameters for preset tones */
    } PHOC_STAT;
                        
typedef struct _phpp_stat
    {            
    WORD  port_abc;        /* port enabled ?  b0=a,b1=b,b2=c */
    WORD  d_port;          /* port d mask */
    } PHPP_STAT;

/*
 * typedef struct
 *    {
 *
 *  structure can be found in "ap_status_page.h"
 *
 *    } AP_STAT;
 */

/*
 * typedef struct
 *   {
 *
 *    structure can be found in "tmu_status_page.h"
 *
 *   } TMU_STAT;
 *
 */

typedef struct _tc_sts_req_t_ext
    { 
    TC_STS_REQ_T    hdr;
    WORD            *data;
    } tc_sts_req_t_ext; 
    
typedef struct _tc_r_sts_req_t_ext
    { 
    TC_R_STS_REQ_T    hdr;
    WORD              *data;
    } tc_r_sts_req_t_ext; 
    
extern BOOL                  set_hwstat (LWORD size);
extern COUNT                 print_hw (SYMBOL_LIST_LL *hwlist, COUNT row, 
                                       COUNT col, COUNT *scroll_row);
extern COUNT                 pr_alarms (COUNT col, COUNT row, LWORD type);
extern COUNT                 dbg_alrms ( COUNT col, COUNT row, LWORD type);
extern VOID                  append_hdr(const char *string, const char *string2, HTFMT *format);
extern VOID                  append_str (COUNT n, HTTAB *tab);
extern VOID                  chng_offset (HTTAB *tab, BOOL skip);
extern COUNT                 get_ctlr_no (WORD pin_no);
extern VOID                  dummy_funct (void);
extern WORD                  get_stat_opcd (COUNT id);
extern COUNT                 pr_dp (HTTAB *hwr, COUNT cur_row, COUNT col, P_LIST_LL *plst, COUNT tid, COUNT *pr_dp_header, WORD switch_value);
extern COUNT                 pr_dp_clk (HTTAB *hwr1, HTTAB *hwr2, COUNT cur_row, COUNT col, COUNT tid);
extern COUNT                 pr_ap (HTTAB *hwr, COUNT cur_row, COUNT col, P_LIST_LL *plst, P_LIST_LL **mark_pin_ls, COUNT struct_size, COUNT *pr_ap_header, WORD switch_mask);
extern COUNT                 pr_gen_mtx (HTTAB *hwr, COUNT cur_row, COUNT col, BYTE *ret_val, COUNT skip_val, COUNT start_ent, COUNT stop_ent);
extern COUNT                 pr_lines (COUNT col, COUNT cur_row, BOOL prln2);
extern COUNT                 pr_mtx_hdr (HTTAB *item, COUNT col, COUNT row);
extern VOID                  rd_status (IPC_MSG &msg, tc_r_sts_req_t_ext *rep, LWORD req_size);
extern VOID                  restore_offs (HTTAB *tab, COUNT *offs);
extern VOID                  req_status (tc_sts_req_t_ext *var, COUNT send_size, tc_r_sts_req_t_ext *rep, LWORD rd_size);
extern VOID                  req_html_status (tc_sts_req_t_ext *var, COUNT send_size, tc_r_sts_req_t_ext *rep);
extern VOID                  send_extm_switches (TC_SEND_SWITCHES_T  *var);
extern VOID                  sv_offs (HTTAB *tab, COUNT *offs);
extern VOID                  dp_hwstat (void);
extern VOID                  get_ipg_debug_status (DP_IPGS_DEBUG_STATUS *igen_stat);
extern VOID                  dp_debug_bit (WORD ipg_id, WORD bit, WORD action, WORD adr);
extern char                  *dps_get_hs_ls_lf_string(WORD value); 
extern char                  *dps_get_hf_string(WORD value);       
extern char                  *dps_get_rpl_mux_string(WORD value);  

extern TC_SHORT_ALARM_STS_T  alrmstat;
extern TC_LONG_ALARM_STS_T   lalrmstat;
extern LWORD                 hwstat_size;
extern COUNT                 match_value;
extern LCOUNT                index1;
extern LCOUNT                index2;
extern LCOUNT                index3;
extern LCOUNT                hindex;
extern LCOUNT                hindex2;
extern COUNT                 cur_col;
extern COUNT                 cur_row;
extern BOOL                  already_printed;
extern BOOL                  hdr_prntd;
extern BOOL                  pr_ln2_hdr;
extern COUNT                 end_line;

extern TEXT                  mtx_hdr1[];
extern TEXT                  mtx_hdr2[];
extern COUNT                 cur_line;

extern TEXT                  ln_title1[MAX_NO_LINES][MAX_NO_CHARS];
extern TEXT                  ln_title2[MAX_NO_LINES][MAX_NO_CHARS];
extern TEXT                  values[MAX_NO_LINES][MAX_NO_CHARS];

extern COUNT                 mscount;
extern COUNT                 apcount;
extern COUNT                 dpscount;  
extern P_LIST_LL             *ap_mark_pin;
extern P_LIST_LL             *dps_mark_pin;
extern P_LIST_LL             *dp_mark_pin;
extern P_LIST_LL             *sms_mark_pin;
extern P_LIST_LL             dpro_mark_pin;
extern BYTE *hwstat;
extern  WORD pin_nums[];
extern tc_r_sts_req_t_ext *apin_ap_base;    

extern LWORD                 rf01_switches;
extern LWORD                 rf02_switches;
#ifdef  _LTX_CXX
    }
#endif

#endif
