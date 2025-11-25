/*******************************************************************************
 *             Copyright 2001, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_quad_port.c  --  
 *
 * Revision History
 * Date       Who     What
 *
 * 12-04-02   son     Alignment project: removed TCOS-related codes
 * 04-10-02   phud    Added CAST_OK to several pointer conversions.
 * 04-03-02   phud    Fixed RFMP_QUAD_PORT_DATA_SPACE * pointer conversions.
 *
 *******************************************************************************
 */
#include  <stdio.h>
#include  <stdlib.h>
#include  <math.h>

#include "include/ltx_std.h"
#include "include/values.h"
#include "include/head_util.h"
#include "include/cctm_conv.h"
#include "include/pwrup_types.h"
#include "include/tm_types.h"
#include "include/tc_tm_ss.h"
#include "include/status.h"
#include "include/status_text.h"
#include "include/tc_sts.h"
#include "include/global_opcodes.h"
#include "include/rrt.h"
#include "include/rrt_conv.h"
#include "include/intp.h"
#include "include/tm_alarm.h"
#include "include/tc_util.h"
#include "include/pwrup_slots.h"
#include "include/apdisp.ph" 
#include "include/tc_mm.h"    
#include "include/tc_runtimes.ph"
#include "include/tc_resources.ph"
#include "include/tmid.h"
#include "include/cadence_set.h"
#include "include/rfmp.h"
#include "include/rfmp_hw_regs.h"
#include "include/rfmp_fcttab.h"
#include "include/rfmp_quad_port_ops.h"
#include "include/tc_setdbg.ph" 
#include "include/tc_dbg_macros.h"
#include "include/tc_drvr_misc.ph"
#include "include/tc_tm_ss.ph"
#include "include/tc_pinmap.ph"
#include "include/tc_bif_structs.h"
#include "include/rfmp_quad_port_sts.blt.h"
#include "include/rfmp_quad_port.ph"
#include "include/tc_inventory_iudb.h"
#include "include/tc_apk.ph"
#include "evx_include/tester_resource.h"
#include "include/tc_pr.h"
#include "tc/card_addr.hxx"
#include "include/saps.h"
#include "tc/tm_support.hxx"
#include "mtplib/bswap.h"
#include <sys/types.h>

/********************************************************************************/
/*******   static DEFINITIONS & STRUCTS     ************************************/
/********************************************************************************/
#define AP_WORD(src, dst)    (dst) = *src++

#define AP_LWORD(src, dst)   cpw(sizeof(LWORD) , src++, &dst)
#define AP_FLOAT(src, dst)   cpw(sizeof(FLOAT) , src++, &dst)
#define AP_DOUBLE(src, dst)  cpw(sizeof(DOUBLE), src++, &dst)


#define IS_RFMP_QUAD_PORT_MOD(mod)  ( (mod) != NO_ENTRY )

typedef struct
    {
    LWORD size;
    BYTE  data[sizeof(DOUBLE)];
    } RFMP_QUAD_PORT_DATA;

typedef struct
    {
    WORD module;
    WORD site;
    } RFMP_QUAD_PORT_MOD_SITE_MAP;


typedef struct
    {
    BOOL                   needs_settle_time;   /* If hardware was set, set this */
    HEAD_ID_TYPE           cur_head;
    HEAD_SET_TYPE          assigned_heads;
    WORD                   meas_mod_to_digitizer_map[RFMP_MEAS_MOD_PER_HEAD][RFMP_MEAS_MOD_PER_HEAD];
    RFMP_QUAD_PORT_STATE   cur_state[MAX_HEAD_NUM];
    RFMP_QUAD_PORT_STATE  *cur_state_ptr;
    RFMP_QUAD_PORT_STS_BUF status_buf;
    RFMP_QUAD_PORT_DATA    data_buf;
    LWORD                 *buffer_pointer;  /* ptr to data to be sent to TC; (status/data buf) */
    TC_TM_SS_T            *ss_table_ptr;    /* ptr to one of 3 ptrs from the array below    */
    TC_TM_SS_T            *ss_table[MAX_HEAD_NUM+1]; /* ss_table[] is ptr to ss tables for  */
                                                     /* NO_HEAD(to *NULL), hd1, hd2         */
    RFMP_QUAD_PORT_MOD_SITE_MAP port_mod_site_map[RFMP_MAX_QUAD_PORTS];
    } RFMP_QUAD_PORT_DATA_SPACE;

/********************************************************************************/
/*******   static PROTOTYPES       *********************************************/
/********************************************************************************/
/* Utilities */
VOID rfmp_quad_sts_fail(LWORD *sts, const char *fname, LWORD line, LWORD msg);
VOID rfmp_quad_fault (DEV_ENT *dev, LWORD err_sts);
WORD rfmp_get_site_from_port   ( WORD port );
WORD rfmp_get_module_from_port ( WORD port );
FLOAT rfmp_quad_linear_gain_to_db(FLOAT gain);
FLOAT rfmp_quad_dbgain_to_offset(WORD port, FLOAT dbgain, LWORD *sts);
FLOAT rfmp_quad_gain_to_offset(WORD port, FLOAT gain, LWORD *sts);
BOOL rfmp_quad_port_mod_is_present (WORD head, BOOL reset_cache, LWORD *sts);
VOID init_quad_port_data_map ( RFMP_QUAD_PORT_MOD_SITE_MAP *map );
static LWORD send_rfmp_tm_settle_time (VOID);

extern BOOL using_sim;

/* Channel parsing */
static VOID  rfmp_qp_drvr_ch_word             (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_ch_set              (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_ch_clist            (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_ch_vd_list          (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_pin_clist           (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_pin_vlist           (DEV_ENT *dev);
static VOID  rfmp_qp_drvr_pin_word            (DEV_ENT *dev);
static VOID  rfmp_check_ch_list_for_repeats ( WORD *in_list, DEV_ENT *dev );

/* RFMP_QUAD_PORT driver functions */
static LWORD rfmp_quad_port_serial_meas     (DEV_ENT *dev);
static LWORD rfmp_quad_port_reset           (VOID);
static LWORD rfmp_quad_port_connect_src     (TC_STACK_LIST port_list);
static LWORD rfmp_quad_port_connect_msr     (TC_STACK_LIST port_list);
static LWORD rfmp_quad_port_disconnect_all  (WORD option, BOOL force_set);
static LWORD rfmp_quad_port_disconnect_ch   (TC_STACK_LIST port_list,WORD option, BOOL force_set);
static LWORD rfmp_quad_port_set_conn        (TC_STACK_LIST port_list,
                                              WORD option, WORD src_option,
                                              BOOL  force_set);
static LWORD rfmp_quad_port_set_src_offset  (TC_STACK_LIST port_list,
                                              FLOAT *offset_volts, BOOL force_set);
static LWORD rfmp_quad_port_store_st        (WORD state);
static LWORD rfmp_quad_port_load_st         (WORD state, BOOL force_set );

static LWORD set_quad_port_to_state ( RFMP_QUAD_PORT_STATE *st, BOOL force_set );
static LWORD set_quad_port_mod_to_state ( WORD module_num,
                                           RFMP_QUAD_PORT_MOD_ST *st, BOOL force_set );
static LWORD rfmp_quad_port_reset_module (WORD module);
static VOID rfmp_quad_port_status(DEV_ENT *dev);
static LWORD *rfmp_quad_port_send_data(DEV_ENT *dev);
static VOID  rfmp_quad_port_disp(WORD *apk, DEV_ENT *dev);
static BOOL  rfmp_quad_port_global_ops(WORD opcode, DEV_ENT *dev);
static BOOL  rfmp_quad_port_local_ops(WORD opcode, DEV_ENT *dev);

static LWORD set_quad_port_to_source (WORD module_num,
                                       RFMP_QUAD_SRC_TYPE src_typ, BOOL force_set);
static LWORD set_quad_port_to_measure (WORD module_num,
                                        WORD rfmp_site_num, BOOL force_set) ;
static LWORD set_quad_port_offset (WORD module_num,
                                    WORD rfmp_site_num, FLOAT offset_voltage,
                                    BOOL force_set) ;
static LWORD send_switch_data_to_module ( WORD module_num, BYTE sw_data, BOOL force_set );
static LWORD send_dac_data_to_site ( WORD module_num,
                                      WORD rfmp_site_num, WORD dac_data, BOOL force_set );
static LWORD send_array_to_scm_serial_bus (WORD data_ct, WORD *addr_data, BOOL refresh_cache);
static LWORD get_rfmp_qp_chans  ( DEV_ENT *dev, WORD *tm_apk, WORD *apk_len, BOOL swap );
static LWORD get_rfmp_qp_opdata ( WORD *tm_apk, WORD *apk_len,
                                   WORD *flags, LWORD *num_meas, LWORD *local_var );
static BOOL rfmp_qp_chans_are_serial(VOID);
static VOID rfmp_qp_meas_mod_to_digitizer_reset (WORD hd);
static WORD rfmp_qp_mod_to_dig_map ( WORD hd, WORD meas_mod );
static WORD rfmp_qp_dig_map( WORD hd, WORD port );
static WORD rfmp_qp_quad_port_to_tm_chan_map ( WORD quad_port );

/********************************************************************************/
/*******      GLOBAL VARIABLES      *********************************************/
/********************************************************************************/
/* This is the global pin and chan list */
static WORD   rfmp_quad_pin_glbl_list [4+1];
static WORD   rfmp_quad_port_glbl_list[RFMP_MAX_QUAD_PORTS + 1];

/* This global prevents the need to pass the dev pointer to the lowest driver levels.
 */
RFMP_QUAD_PORT_DATA_SPACE *rfmp_quad_port_data;

/* Global action packet pointer.
**     Used only by routines called from rfmp_quad_port_disp routine
**     and is only valid during the scope of that call.
*/
static DATA_PTR rfmp_quad_port_ap = {0};

VOID rfmp_quad_sts_fail(LWORD *sts, const char *fname, LWORD line, LWORD msg)
    {
    msg |= RFMP_QUAD_PORT_STS; /* does not hurt */
    *sts = msg;

    /* status message text translations are not defined in the hardware TC */
    pr (P_LOG, "Status Failed: File %s, line %ld, msg %s\n",
              fname, line,  dsp_status_text(msg) );

    }

VOID rfmp_quad_fault (DEV_ENT *dev, LWORD err_sts)
    {
    err_sts |= RFMP_QUAD_PORT_STS; /* does not hurt */
    dev->flt_code = err_sts;
    gen_fault (err_sts, NO);
    }


WORD rfmp_get_site_from_port   ( WORD port )
    {
    WORD out_site = NO_ENTRY;
    if ( RFMP_QUAD_PORT_IN_RANGE(port) )
        {
        out_site = rfmp_quad_port_data->port_mod_site_map[port-1].site;
        }
    return out_site;
    }
    
WORD rfmp_get_module_from_port ( WORD port )
    {
    WORD out_mod = NO_ENTRY;
    if ( RFMP_QUAD_PORT_IN_RANGE(port) )
        {
        out_mod = rfmp_quad_port_data->port_mod_site_map[port-1].module;
        }
    return out_mod;
    }

FLOAT rfmp_quad_linear_gain_to_db(FLOAT gain)
    {
    FLOAT gain_db;
    gain_db = (20.0 *log10(gain));
    return(gain_db);
    }


FLOAT rfmp_quad_dbgain_to_offset(WORD port, FLOAT dbgain, LWORD *sts)
    {
    FLOAT  offset = 0;
    LWORD  sz;
    WORD          ap[10]; /* should be enough space */
    WORD          apk_len;
    WORD          tmid        = TM_RFMP;
    WORD          ch_opcode   = RFMP_PORT_WORD;
    WORD          opcode      = RFMP_GET_OFFSET_FROM_DBGAIN;
    WORD          module, site;
    FLOAT         f_val;

    /* Tolerate non-quad-ports, but do not act on them */
    module = rfmp_get_module_from_port (port);
    if ( ! IS_RFMP_QUAD_PORT_MOD(module) ) return 0;
    if (! rfmp_quad_port_mod_is_present (rfmp_quad_port_data->cur_head, NO, sts))
        {
        return 0;
        }

    /* Get the rest of the needed info */
    site   = rfmp_get_site_from_port (port);

    /* Build up the action packet */
    if(need_swap(tmid))
        {
        apk_len = SWAPS(1);
        ap[apk_len++] = SWAPS(ch_opcode);
        ap[apk_len++] = SWAPS(port);
        ap[apk_len++] = SWAPS(opcode);
        f_val = SWAPF(dbgain);
        cpw( sizeof(FLOAT) , &f_val, &(ap[apk_len]) );
        apk_len += (sizeof(FLOAT)/sizeof(WORD));
        ap[apk_len++] = SWAPS(TM_EOAP);
        ap[0] = SWAPS(apk_len);
        }
    else
        {
        apk_len = 1;
        ap[apk_len++] = ch_opcode;
        ap[apk_len++] = port;
        ap[apk_len++] = opcode;
        cpw( sizeof(FLOAT) , &dbgain, &(ap[apk_len]) );
        apk_len += (sizeof(FLOAT)/sizeof(WORD));
        ap[apk_len++] = TM_EOAP;
        ap[0] = apk_len;
        }
   
    /* Send the action packet to the rfmp */
    DEBUG_CODE(if (debug_rfmp_quad_port) show_ap (ap,"RFMP_GET_OFFSET_FROM_DBGAIN"););
    *sts = tc_send_apk (tmid, ap);

    /* Now read back the answer */
    if (STS_OK == *sts)
        {
    /* intel platform = small endianess; need to swap bytes from big endian data */
        *sts = tc_get_data (tmid, sizeof(FLOAT), &sz, &offset, VD_SWAP_32);
        }
    
    /* Store the offset values for the current state */
    if (STS_OK == *sts)
        {
        rfmp_quad_port_data->cur_state_ptr->mod_state[module-1].dac_db_offset[site-1] = dbgain;
        }
    
    return offset;
    }

FLOAT rfmp_quad_gain_to_offset(WORD port, FLOAT gain, LWORD *sts)
    {
    FLOAT dbgain;
    FLOAT offset = 0;
    if (gain > 0)
        {
        dbgain  =  rfmp_quad_linear_gain_to_db(gain);
        offset  =  rfmp_quad_dbgain_to_offset( port, dbgain, sts );
        }
    else
        {
        rfmp_quad_sts_fail(sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_GAIN_VAL);
        }
        
    return offset;
    }

/*-h- BOOL rfmp_quad_port_mod_is_present (WORD hd, BOOL reset_cache, LWORD *sts) 
 * 
 *       hd        - The hd we are on
 *       reset_cache - Whether to reset the cache
 *       *sts        - The returned status
 *
 *   This function tells us whether a quad port module is present.
 *   If called with head == 0 and reset_cache == TRUE, the cache is
 *   reset without doing anything else.
 */
BOOL rfmp_quad_port_mod_is_present (WORD hd, BOOL reset_cache, LWORD *sts)
    {
    static BOOL  is_present[MAX_HEAD_NUM] = {FALSE};
    static BOOL  first_time[MAX_HEAD_NUM] = {TRUE};
    TC_STACK_SET chan_set = { 0, NULL };
    WORD         set_data[SET_NUM_WORDS(1)];  /* channel 1 */
    const char  *iu_name = "rfmp_is_quad_port_scm";
    WORD         iu_chan = 1;
    WORD         i;

    if (TRUE == reset_cache)
        {
        if (hd == 0)
            {
            first_time[0] = TRUE;
            first_time[1] = TRUE;
            }
        else first_time[hd-1] = TRUE;
        }
    if (hd == 0)  return FALSE;
    
    if (TRUE == first_time[hd-1])
        {
        for (i = 0; i < SET_NUM_WORDS(1); i++)  set_data[i] = 0;
        first_time[hd-1] = FALSE;
        chan_set.set_data = set_data;
        chan_set.set_size = SET_NUM_WORDS(1);  /* channel 1 */
        ltx_set_element ( iu_chan, &chan_set );
        is_present[hd-1] =  tc_inv_iu_set_present ( iu_name, &chan_set, sts);
        }

#ifdef DEBUG_ON
    if (debug_rfmp_quad_port)
        {
        if (TRUE == is_present[hd-1]) pr (P_LOG,"  IU '%s' is present on head %d\n", iu_name, hd) ;
        else                          pr (P_LOG,"  IU '%s' is absent on head %d\n", iu_name, hd) ;
        }
#endif
    return (is_present[hd-1]);
    }

/*-h- VOID init_quad_port_data_map ( RFMP_QUAD_PORT_MOD_SITE_MAP *map ) 
 * 
 *       *map - The map to initialize
 *  This routine initializes a quad port site map.
 */
VOID init_quad_port_data_map ( RFMP_QUAD_PORT_MOD_SITE_MAP *map )
    {
    WORD i;
    RFMP_QUAD_PORT_MOD_SITE_MAP local_port_mod_site_map[RFMP_MAX_QUAD_PORTS] =
        {
        /* Port      Module     Site */  
        /*  1 */  {        2,        4 }, 
        /*  2 */  { NO_ENTRY, NO_ENTRY }, 
        /*  3 */  {        1,        4 },
        /*  4 */  {        3,        4 }, 
        /*  5 */  {        6,        4 }, 
        /*  6 */  { NO_ENTRY, NO_ENTRY }, 
        /*  7 */  {        4,        4 }, 
        /*  8 */  {        5,        4 }, 
        /*  9 */  {        3,        2 }, 
        /* 10 */  {        1,        2 }, 
        /* 11 */  { NO_ENTRY, NO_ENTRY }, 
        /* 12 */  {        4,        2 }, 
        /* 13 */  {        2,        2 }, 
        /* 14 */  {        6,        2 }, 
        /* 15 */  { NO_ENTRY, NO_ENTRY }, 
        /* 16 */  {        5,        2 }, 
        /* 17 */  {        1,        1 }, 
        /* 18 */  { NO_ENTRY, NO_ENTRY }, 
        /* 19 */  {        2,        1 }, 
        /* 20 */  {        4,        1 }, 
        /* 21 */  {        5,        1 }, 
        /* 22 */  { NO_ENTRY, NO_ENTRY }, 
        /* 23 */  {        3,        1 }, 
        /* 24 */  {        6,        1 }, 
        /* 25 */  {        4,        3 }, 
        /* 26 */  {        2,        3 }, 
        /* 27 */  { NO_ENTRY, NO_ENTRY }, 
        /* 28 */  {        5,        3 }, 
        /* 29 */  {        3,        3 }, 
        /* 30 */  {        6,        3 }, 
        /* 31 */  { NO_ENTRY, NO_ENTRY }, 
        /* 32 */  {        1,        3 }, 
        /* 33 */  { NO_ENTRY, NO_ENTRY }, 
        /* 34 */  { NO_ENTRY, NO_ENTRY },
        };

    for (i = 0; i < RFMP_MAX_QUAD_PORTS; i++)
        {
        map[i] = local_port_mod_site_map[i];
        }
    return;
    }

/*-h- static VOID rfmp_quad_port_disp(WORD *apk, DEV_ENT *dev) 
 * 
 *       *apk - The action packet pointer
 *       *dev - The device
 *
 *  This function loops over the action packets received
 *  and dispatching on them until it hits a fault or TM_EOAP.
 */
static VOID rfmp_quad_port_disp(WORD *apk, DEV_ENT *dev)
    {
    HEAD_ID_TYPE        hdnum;
    WORD                ap_len;
    WORD                op;

    rfmp_quad_port_data = (CAST_OK RFMP_QUAD_PORT_DATA_SPACE *)(dev->data_space);
    hdnum = rfmp_quad_port_data->cur_head;

    rfmp_quad_port_data->needs_settle_time = FALSE;
    rfmp_quad_port_ap.wptr = apk;
    ap_len = *rfmp_quad_port_ap.wptr++;
    op = *rfmp_quad_port_ap.wptr++;

#ifdef DEBUG_ON
    if (debug_rfmp_quad_port)
        {
        pr (P_LOG,"********** rfmp_quad_port: Action packet received\n");
        pr (P_LOG,"Current head settings:\n");
        pr (P_LOG,"rfmp_quad_port_data->cur_head = 0x%x\n", hdnum);
        pr (P_LOG,"rfmp_quad_port_data->assigned_heads = 0x%x\n",
               rfmp_quad_port_data->assigned_heads);
        show_ap(apk, ">RFMP_QUAD_PORT");
        }
#endif

    dev->flt_code = STS_OK ;   /* clear any previous fault */
    while (dev->flt_code == STS_OK)
        {
        if (op == TM_EOAP) /* First, check for EOAP */
            {
            DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG,"********** RFMP_QUAD_PORT: EOAP\n"););
            break;
            }
        else if (op <= TM_MAX_GLOBAL_OP) /* handle global opcodes here */
            {
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"RFMP_QUAD_PORT: Global Opcode %d\n",op););
            rfmp_quad_port_global_ops(op, dev);
            }
        else if (op <= RFMP_QUAD_PORT_MAX_OPCODE) /* handle RFMP_QUAD_PORT opcodes here */
            {
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"RFMP_QUAD_PORT: Opcode %d\n",op););
            rfmp_quad_port_local_ops(op,dev);
            }
        else   /* out of range opcodes */
            {
            rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_OPCODE_FOUND);
            rfmp_quad_fault (dev, dev->flt_code);
            break;
            }

        /* Now get next opcode */
        op = *rfmp_quad_port_ap.wptr++;
        DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG,"next opcode is 0x%x (%d)\n\n\n", op, op););
        }

    /* If we set hardware, then send a settle time to the rfmp */
    if ( (STS_OK == dev->flt_code) &&
         (TRUE == rfmp_quad_port_data->needs_settle_time) )
        {
        dev->flt_code = send_rfmp_tm_settle_time();
        if (STS_OK != dev->flt_code) rfmp_quad_fault (dev, dev->flt_code);
        }
    }

/*-h- static BOOL rfmp_quad_port_global_ops(WORD opcode, DEV_ENT *dev) 
 * 
 *       opcode - The global opcode
 *       *dev   - The device
 *
 *   This function dispatches on the global opcode.
 */
static BOOL  rfmp_quad_port_global_ops(WORD opcode, DEV_ENT *dev)
    {
    LWORD sts = STS_OK;
    WORD   data;
    WORD   cky;
    WORD   state;
    WORD   junk;  
    DOUBLE ddata;
    FLOAT  fdata;
    LWORD  ldata;
    WORD   wdata;
    LWORD  daddr,faddr,laddr,waddr;
    RFMP_QUAD_PORT_DATA       *rfmp_quad_port_data_buf_ptr =
                                      &(rfmp_quad_port_data->data_buf);

    switch (opcode)
        {
        /* Unused opcodes that we can't fault on that have 1 word apk's */
        case TM_EV_CLEAR :
        case TM_ALLOT_SS :
            AP_WORD(rfmp_quad_port_ap.wptr, junk ); /* suck it up */
            break;
            
        case TM_STORE_STATE :
            AP_WORD(rfmp_quad_port_ap.wptr, state); 
            AP_WORD(rfmp_quad_port_ap.wptr, junk ); /* skip past unused word in apk */
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_STORE_STATE: state = %d\n", state););
            sts = rfmp_quad_port_store_st(state);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case TM_RESTORE_STATE :
            AP_WORD(rfmp_quad_port_ap.wptr, state); 
            AP_WORD(rfmp_quad_port_ap.wptr, junk ); /* skip past unused word in apk */
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_RESTORE_STATE: state = %d\n", state););
            sts = rfmp_quad_port_load_st(state, FALSE);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;

        case TM_SET_WORD:
            AP_LWORD(rfmp_quad_port_ap.lptr, waddr);
            AP_WORD(rfmp_quad_port_ap.wptr,            wdata);
            DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG," TM_SET_WORD: Addr: 0x%lx Word: 0x%x\n", (LWORD)waddr, wdata););
            sts = tc_tm_set_word((WORD *)waddr, wdata);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
                
        case TM_SET_LWORD:
            AP_LWORD(rfmp_quad_port_ap.lptr, laddr);
            AP_LWORD(rfmp_quad_port_ap.lptr, ldata);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_SET_LWORD: Addr: 0x%lx Lword: 0x%lx\n", (LWORD)laddr, ldata););
            sts = tc_tm_set_lword((CAST_OK LWORD *)laddr, ldata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            break;
                
        case TM_SET_FLOAT:
            AP_LWORD(rfmp_quad_port_ap.lptr, faddr);
            AP_FLOAT(rfmp_quad_port_ap.fptr, fdata);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_SET_FLOAT: Addr: 0x%lx FLOAT: %f\n", (LWORD)faddr, fdata););
            sts = tc_tm_set_float((CAST_OK FLOAT *)faddr, fdata);
            if (STS_OK != sts)   rfmp_quad_fault (dev, sts);
            break;
                
        case TM_SET_DOUBLE:
            AP_LWORD(rfmp_quad_port_ap.lptr, daddr);
            AP_DOUBLE(rfmp_quad_port_ap.dptr, ddata);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_SET_DOUBLE: Addr: 0x%lx DOUBLE: %e\n", (LWORD)daddr, ddata););
            sts = tc_tm_set_double((CAST_OK DOUBLE *)daddr, ddata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            break;

        case TM_READ_WORD:
            AP_LWORD(rfmp_quad_port_ap.lptr, waddr);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_READ_WORD: Addr: 0x%lx\n", (LWORD)waddr););
            sts = tc_tm_read_word((WORD *)waddr, &wdata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            else
                {
                DEBUG_CODE(if (debug_rfmp_quad_port)     pr (P_LOG,"                  Wdata: 0x%x\n", wdata););
                rfmp_quad_port_data_buf_ptr->size = sizeof(WORD);
                *(WORD *)(&rfmp_quad_port_data_buf_ptr->data[0]) = wdata;
                rfmp_quad_port_data->buffer_pointer = (CAST_OK LWORD *)rfmp_quad_port_data_buf_ptr;
                }
            break;
                
        case TM_READ_LWORD:
            AP_LWORD(rfmp_quad_port_ap.lptr, laddr);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_READ_LWORD: Addr: 0x%lx\n", (LWORD)waddr););
            sts = tc_tm_read_lword((CAST_OK LWORD *)laddr, &ldata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            else
                {
                DEBUG_CODE(if (debug_rfmp_quad_port)     pr (P_LOG,"                  Ldata: 0x%lx\n", ldata););
                rfmp_quad_port_data_buf_ptr->size = sizeof(LWORD);
                *(CAST_OK LWORD *)(&rfmp_quad_port_data_buf_ptr->data[0]) = ldata;
                rfmp_quad_port_data->buffer_pointer = (CAST_OK LWORD *)rfmp_quad_port_data_buf_ptr;
                }
            break;
                
        case TM_READ_FLOAT:
            AP_FLOAT(rfmp_quad_port_ap.lptr, faddr);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_READ_FLOAT: Addr: 0x%lx\n", (LWORD)faddr););
            sts = tc_tm_read_float((CAST_OK FLOAT *)faddr, &fdata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            else
                {
                DEBUG_CODE(if (debug_rfmp_quad_port)     pr (P_LOG,"                  Fdata: %f\n", fdata););
                rfmp_quad_port_data_buf_ptr->size = sizeof(FLOAT);
                *(CAST_OK FLOAT *)(&rfmp_quad_port_data_buf_ptr->data[0]) = fdata;
                rfmp_quad_port_data->buffer_pointer = (CAST_OK LWORD *)rfmp_quad_port_data_buf_ptr;
                }
            break;
                
        case TM_READ_DOUBLE:
            AP_LWORD(rfmp_quad_port_ap.lptr, daddr);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_READ_DOUBLE: Addr: 0x%lx\n", (LWORD)daddr););
            sts = tc_tm_read_double((CAST_OK DOUBLE *)daddr, &ddata);
            if (STS_OK != sts) rfmp_quad_fault (dev, sts);
            else
                {
                DEBUG_CODE(if (debug_rfmp_quad_port)     pr (P_LOG,"                  Ddata: %e\n", ddata););
                rfmp_quad_port_data_buf_ptr->size = sizeof(DOUBLE);
                *(CAST_OK DOUBLE *)(&rfmp_quad_port_data_buf_ptr->data[0]) = ddata;
                rfmp_quad_port_data->buffer_pointer = (CAST_OK LWORD *)rfmp_quad_port_data_buf_ptr;
                }
            break;
                
        case TM_SET_ACTIVE_HEAD:
            AP_WORD(rfmp_quad_port_ap.wptr,            data);
#ifdef DEBUG_ON
            if (debug_rfmp_quad_port)
                pr (P_LOG," TM_SET_ACTIVE_HEAD: head %d    headset: 0x%x\n",
                       data , rfmp_quad_port_data->assigned_heads);
#endif
            /* first check if active head is in set of heads assigned to us */
            if (data != rfmp_quad_port_data->assigned_heads)
                {
                rfmp_quad_port_data->cur_head = NO_HEAD;
#ifdef DEBUG_ON
                if (debug_rfmp_quad_port)
                    pr (P_LOG,"     Active head not in assigned headset: \n"
                           "         setting cur_head = NO_HEAD\n");
#endif
                }
            else
                {
                /* Set the current head to the default (safe) state, then reset cur_head */
                if (rfmp_quad_port_data->cur_head != NO_HEAD) rfmp_quad_port_reset ();
                rfmp_quad_port_data->cur_head = (HEAD_ID_TYPE)data;
                }

            /* Set the ss_table pointer.  The ss_table is NULL/unallocated for NO_HEAD. */
            rfmp_quad_port_data->ss_table_ptr  =
                rfmp_quad_port_data->ss_table[rfmp_quad_port_data->cur_head];

            /* check if new active head is NO_HEAD */
            if (rfmp_quad_port_data->cur_head == NO_HEAD)
                {
                rfmp_quad_port_data->cur_state_ptr = (RFMP_QUAD_PORT_STATE *)NULL;
                }         
            else
                {
                /* Set the cur_state, then the new head to the default (safe) state */
                rfmp_quad_port_data->cur_state_ptr = &rfmp_quad_port_data->cur_state[data-1];
                rfmp_quad_port_reset ();
                }

#ifdef DEBUG_ON
            if (debug_rfmp_quad_port)
                pr (P_LOG,"        cur_state_ptr = 0x%08lx    ss_table_ptr = 0x%08lx\n",
                       (LWORD)rfmp_quad_port_data->cur_state_ptr, (LWORD)rfmp_quad_port_data->ss_table_ptr);
#endif
            break;

        case TM_ASSIGN_HEAD:
            AP_WORD(rfmp_quad_port_ap.wptr,            data);
            rfmp_quad_port_data->assigned_heads = (HEAD_SET_TYPE)data;
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_ASSIGN_HEAD: head_set: 0x%x\n", data););
            break;

        case TM_EXEC_COOKIE:
            AP_WORD(rfmp_quad_port_ap.wptr,            cky);
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," TM_EXEC_COOKIE: cookie: 0x%x\n", cky););
            
            switch (cky)
                {
                case CK_REINITIALIZE:
                    DEBUG_CODE(if (debug_rfmp_quad_port)         pr (P_LOG,"        (CK_REINITIALIZE)\n"););
                    rfmp_quad_port_init(dev);
                    break;

                default:
                    DEBUG_CODE(if (debug_rfmp_quad_port)         pr (P_LOG,"        cookie (%d) not supported.\n", cky););                        
                    break;
                }
            break;

        case TM_SET_DEBUG_FLAG:
            AP_WORD(rfmp_quad_port_ap.wptr,            debug_rfmp_quad_port);
            print_debug_switch("debug_rfmp_quad_port", debug_rfmp_quad_port);
            break ;

        default:
            break;
        }
    return TRUE;
    }

/*-h- static BOOL rfmp_quad_port_local_ops(WORD opcode, DEV_ENT *dev) 
 * 
 *       opcode - The global opcode
 *       *dev   - The device
 *
 *   This function dispatches on the global opcode.
 */
static BOOL  rfmp_quad_port_local_ops(WORD opcode, DEV_ENT *dev)
    {
    LWORD sts = STS_OK;
    WORD  state;
    WORD  option  = 0;
    WORD  option1 = 0;
    WORD  junk;
    WORD  offset_units;
    FLOAT offset;
    FLOAT offset_volts;
    DOUBLE offset_freq;
    TC_STACK_LIST port_list;
    TC_STACK_LIST ok_port_list;
    WORD   ok_port_list_data[RFMP_MAX_QUAD_PORTS];
    WORD   port;
    FLOAT  voltage_list[RFMP_MAX_QUAD_PORTS + 1];
    WORD   i,qp_idx;
    WORD   module, site;
    WORD   hd;

    if (opcode != RFMP_QUAD_PORT_INIT) hd = rfmp_quad_port_data->cur_head;
    switch (opcode)
        {
        case RFMP_QUAD_PORT_CH_WORD         :
            rfmp_qp_drvr_ch_word(dev);
            break;

        case RFMP_QUAD_PORT_CH_SET          :
            rfmp_qp_drvr_ch_set(dev);
            break;

        case RFMP_QUAD_PORT_CH_LIST         :
            rfmp_qp_drvr_ch_clist(dev);
            break;

        case RFMP_QUAD_PORT_VD_LIST         :
            rfmp_qp_drvr_ch_vd_list(dev);
            break;

        case RFMP_QUAD_PORT_CH_PIN          :
            rfmp_qp_drvr_pin_word (dev);
            break;

        case RFMP_QUAD_PORT_CH_PLIST        :
            rfmp_qp_drvr_pin_clist(dev);
            break;

        case RFMP_QUAD_PORT_VD_PLIST        :
            rfmp_qp_drvr_pin_vlist(dev);
            break;

        case RFMP_QUAD_PORT_INIT            :
            rfmp_quad_port_init(dev);
            break;
            
        case RFMP_QUAD_PORT_RD_STATUS       :
            rfmp_quad_port_status(dev);
            break;
            
        case RFMP_QUAD_PORT_RESET           :
            sts = rfmp_quad_port_reset ();
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case RFMP_QUAD_PORT_CONNECT_SRC     :
        case RFMP_QUAD_PORT_CONNECT_MSR     :
            port_list.list_size = rfmp_quad_port_glbl_list[0];
            port_list.list_data = &(rfmp_quad_port_glbl_list[1]);
            if (RFMP_QUAD_PORT_CONNECT_SRC == opcode) sts = rfmp_quad_port_connect_src(port_list);
            else                                      sts = rfmp_quad_port_connect_msr(port_list);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case RFMP_QUAD_PORT_DISCONNECT_ALL  :
            AP_WORD(rfmp_quad_port_ap.wptr,option);
            sts = rfmp_quad_port_disconnect_all (option, FALSE); 
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case RFMP_QUAD_PORT_DISCONNECT_CH  :
            port_list.list_size = rfmp_quad_port_glbl_list[0];
            port_list.list_data = &(rfmp_quad_port_glbl_list[1]);
            AP_WORD(rfmp_quad_port_ap.wptr,option);
            sts = rfmp_quad_port_disconnect_ch (port_list, option, FALSE); 
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case RFMP_QUAD_PORT_SET            :
            port_list.list_size = rfmp_quad_port_glbl_list[0];
            port_list.list_data = &(rfmp_quad_port_glbl_list[1]);
            ok_port_list.list_size = 0;
            ok_port_list.list_data = &(ok_port_list_data[0]);

            AP_WORD(rfmp_quad_port_ap.wptr,option);
            if (RFMP_QUAD_SET_SRC == option) AP_WORD(rfmp_quad_port_ap.wptr,option1);
            if (RFMP_QUAD_SET_OFFSET == option)
                {
                AP_WORD (rfmp_quad_port_ap.wptr, offset_units);
                AP_FLOAT(rfmp_quad_port_ap.fptr, offset);
                
                if (! rfmp_quad_port_mod_is_present(hd, NO, &sts)) break;
                if (STS_OK != sts) { rfmp_quad_fault (dev, sts); break; }

                for (i = 0; i < port_list.list_size; i++)
                    {
                    port = port_list.list_data[i];
                    module = rfmp_get_module_from_port (port);
                    if ( IS_RFMP_QUAD_PORT_MOD(module) )
                        {
                        qp_idx = ok_port_list.list_size;
                        ok_port_list.list_data[qp_idx] = port;
                        ok_port_list.list_size++;
                        if (RFMP_QUAD_SET_VOLT_OFFSET == offset_units)
                            {
                            voltage_list[qp_idx] = offset;
                            }
                        else if (RFMP_QUAD_SET_LINEAR_GAIN == offset_units)
                            {
                            voltage_list[qp_idx] = rfmp_quad_gain_to_offset(port, offset,&sts);
                            if (STS_OK != sts)  break; 
                            }
                        else if (RFMP_QUAD_SET_DB_GAIN     == offset_units)
                            {
                            voltage_list[qp_idx] = rfmp_quad_dbgain_to_offset(port, offset,&sts);
                            if (STS_OK != sts)  break; 
                            }
                        else
                            {
                            rfmp_quad_sts_fail(&sts, __FILE__, __LINE__,
                                               RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
                            break;
                            }
                        }
                    }
                if (STS_OK == sts)
                    {
                    sts = rfmp_quad_port_set_src_offset (ok_port_list, voltage_list, TRUE);
                    }
                }
            else sts = rfmp_quad_port_set_conn (port_list, option, option1, TRUE);

            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;

        case RFMP_QUAD_PORT_UPDATE_OFFSET   :
            port_list.list_size = rfmp_quad_port_glbl_list[0];
            port_list.list_data = &(rfmp_quad_port_glbl_list[1]);
            ok_port_list.list_size = 0;
            ok_port_list.list_data = &(ok_port_list_data[0]);

            if (! rfmp_quad_port_mod_is_present(hd, NO, &sts)) break;
            if (STS_OK != sts) { rfmp_quad_fault (dev, sts); break; }

            for (i = 0; i < port_list.list_size; i++)
                {
                port = port_list.list_data[i];
                module = rfmp_get_module_from_port (port);
                site   = rfmp_get_site_from_port (port);
                if ( IS_RFMP_QUAD_PORT_MOD(module) )
                    {
                    qp_idx = ok_port_list.list_size;
                    ok_port_list.list_data[qp_idx] = port;
                    ok_port_list.list_size++;

                    offset = rfmp_quad_port_data->cur_state_ptr->mod_state[module-1].dac_db_offset[site-1];
                    voltage_list[qp_idx] = rfmp_quad_dbgain_to_offset(port, offset,&sts);
                    }
                }
            if (STS_OK == sts)
                { 
                sts = rfmp_quad_port_set_src_offset (ok_port_list, voltage_list, TRUE);
                }
            if (STS_OK != sts) { rfmp_quad_fault (dev, sts); break; }
            break;
            
        case RFMP_QUAD_PORT_STORE_ST        :
            AP_WORD(rfmp_quad_port_ap.wptr, state); 
            AP_WORD(rfmp_quad_port_ap.wptr, junk ); /* skip past unused word in apk */
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," RFMP_QUAD_PORT_STORE_ST: state = %d\n", state););
            sts = rfmp_quad_port_store_st(state);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;
            
        case RFMP_QUAD_PORT_LOAD_ST         :
            AP_WORD(rfmp_quad_port_ap.wptr, state); 
            AP_WORD(rfmp_quad_port_ap.wptr, junk ); /* skip past unused word in apk */
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG," RFMP_QUAD_PORT_LOAD_ST: state = %d\n", state););
            sts = rfmp_quad_port_load_st(state, FALSE);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);
            break;

        case RFMP_QUAD_PORT_SER_MEAS :
            sts = rfmp_quad_port_serial_meas (dev);
            if (STS_OK != sts)  rfmp_quad_fault (dev, sts);

            /* Do not send another apk when a readback is expected */
            rfmp_quad_port_data->needs_settle_time = FALSE;
            break;

            
                
        default:
            break;
        }
    return TRUE;
    }
            
VOID rfmp_quad_port_init(DEV_ENT *dev)
    {
    RFMP_QUAD_PORT_STATE rfmp_quad_port_init_state = RFMP_QUAD_PORT_DEFAULT_STATE;
    HEAD_ID_TYPE         head_num = NO_HEAD;
    HEAD_ID_TYPE         reinit_head_num = NO_HEAD;
    BOOL                 new_ds;
    RFMP_QUAD_PORT_DATA_SPACE *dspace;

#ifdef DEBUG_ON
    if (debug_rfmp_quad_port)
        {
        pr (P_LOG,">RFMP_QUAD_PORT: Initialization\n");
        }
#endif

    dev->flt_code  = STS_OK ;
    
    /* Allocate the device's data space */
    if (!dev->data_space) /* if not already allocated */
        {
        dev->data_space = (BYTE *)tcalloc(sizeof(RFMP_QUAD_PORT_DATA_SPACE), 1);
        if (!dev->data_space)   /* did tcalloc fail? */
            {
            rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_OUT_OF_MEMORY);
            return;
            }
        new_ds = TRUE;

        /* There is no head currently set, so we will initialize our
        ** rfmp_quad_port_data struct to reflect this
        */
        ((CAST_OK RFMP_QUAD_PORT_DATA_SPACE *)(dev->data_space))->cur_head = NO_HEAD;
        }
    else
        {
        new_ds = FALSE;
        }

    dspace = (CAST_OK RFMP_QUAD_PORT_DATA_SPACE *)dev->data_space;
    init_quad_port_data_map ( dspace->port_mod_site_map );
    reinit_head_num = dspace->cur_head;
    rfmp_quad_port_data = dspace;
    if ((reinit_head_num == NO_HEAD) || (reinit_head_num == 1))
        {
        rfmp_qp_meas_mod_to_digitizer_reset(1);
        }
    if ((reinit_head_num == NO_HEAD) || (reinit_head_num == 2))
        {
        rfmp_qp_meas_mod_to_digitizer_reset(2);
        }
    
    /* Initialize the rfmp_data structure */
    rfmp_quad_port_data->assigned_heads = 1; //hard coded
    rfmp_quad_port_data->buffer_pointer = NULL;

    /* Initialize the remainder of the device entry */
    dev->ckdisp    = tctm_ckdisp;
    dev->apdisp    = rfmp_quad_port_disp;     
    dev->get_data  = rfmp_quad_port_send_data;   
    /* dev->rd_alarms =    NOT USED */  
    
    /* Initialize the pointers for the stored state table */
    if (!new_ds)
        {
        /* if the data space already existed, the stored state and cur_state table must be
        ** freed before the pointers are NULLed.
        */
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == 1))
            {
            tcfree(rfmp_quad_port_data->ss_table[1]);
            }
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == 2))
            {
            tcfree(rfmp_quad_port_data->ss_table[2]);
            }
        }   

    /* Set all pointers to ss tables to NULL; memory will be allocated
    ** shortly for heads in hdset.  Thus, ss_table[0] (the NO_HEAD case)
    ** and any heads not it hdset will be NULL.
    ** Also, initialize all elements of cur_state array.
    */
    for (head_num = NO_HEAD; head_num <= MAX_HEAD_NUM; head_num++)
        {
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == head_num))
            {
            rfmp_quad_port_data->ss_table[head_num] = (TC_TM_SS_T *)NULL;
            }
        }

    /* Allocate the memory for the stored states for all heads in the hdset  */
    head_num = 1; //hard coded
        {
        if ((reinit_head_num == NO_HEAD) || (reinit_head_num == head_num))
            {
            rfmp_quad_port_data->ss_table[head_num] =
                allot_tc_tm_ss_tbl(sizeof(RFMP_QUAD_PORT_STATE), RFMP_QUAD_PORT_MAX_STATES);
            if ( rfmp_quad_port_data->ss_table[head_num] != NULL )
                {
                rfmp_quad_port_data->ss_table_ptr = rfmp_quad_port_data->ss_table[head_num];
                init_tc_tm_ss_table(rfmp_quad_port_data->ss_table_ptr, &rfmp_quad_port_init_state);
                }
            else rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__,
                                      RFMP_QUAD_PORT_OUT_OF_MEMORY);
            }
        }

#ifdef DEBUG_ON
    if (debug_rfmp_quad_port)
        {
        if (dev->flt_code)
            {
            pr (P_LOG,">rfmp_quad_port_init() returning with flt_code=0x%08lx\n", dev->flt_code);
            }
        else pr (P_LOG,">exiting rfmp_quad_port_init()\n");
        }
#endif
    }

#define MAX_RFMP_MEAS_APK_WORDS 40
/*-h- static VOID rfmp_quad_port_serial_meas(DEV_ENT *dev) 
 * 
 *  This function determines if a serial measure capability is needed
 *  and controls the measure from here if so.
 *
 *  The input action packet format is:
 *               [Ports]
 *               [Opcode]
 *               [TM_EOAP]
 *
 */
static LWORD rfmp_quad_port_serial_meas(DEV_ENT *dev)
    {
    LWORD sts = STS_OK;
    WORD  tm_apk[MAX_RFMP_MEAS_APK_WORDS];
    WORD  tm_qp_apk[MAX_RFMP_MEAS_APK_WORDS];
    WORD  nop_apk[] = {3, RFMP_NO_OP, TM_EOAP };
    WORD  nop_apk_swap[] = {SWAPS(3), SWAPS(RFMP_NO_OP), SWAPS(TM_EOAP) };
    WORD  apk_len, apk_qp_len;
    WORD  apk_chan_idx  ;
    WORD  apk_opdata_idx;
    WORD  flags         = 0;
    LWORD num_meas      = NO_ENTRY;    
    LWORD local_var     = NO_ENTRY;
    WORD  ch,i;
    WORD  qp_ch_idx;
    WORD  port, module, site;
    LWORD l_val;
    BOOL endian_swap = need_swap(TM_RFMP);

    /* First get all the data out of the action packet */
    apk_len = 1;
    if (STS_OK == sts)
        {
        apk_chan_idx = apk_len; 
        sts = get_rfmp_qp_chans  ( dev, tm_apk, &apk_len, endian_swap );
        }
    if (STS_OK == sts)
        {
        apk_opdata_idx = apk_len;
        sts = get_rfmp_qp_opdata ( tm_apk, &apk_len,
                                   &flags, &num_meas, &local_var );
        }

    /* Do not pop off the TM_EOAP so the dispatcher can end */
    if(endian_swap)
        {
        tm_apk[apk_len++] = SWAPS(TM_EOAP);
        tm_apk[0] = SWAPS(apk_len);
        }
    else
        {
        tm_apk[apk_len++] = TM_EOAP;
        tm_apk[0] = apk_len;
        }

    /* If ports do not indicate serial measure, just send the action packet */
    if (STS_OK == sts)
        {
        if (! rfmp_qp_chans_are_serial()) sts = tc_send_apk (TM_RFMP, tm_apk);
        else
            {
            /* Create new action packets to clear the serial buf and perform
             * measurements 1 port at time.
             */
            apk_qp_len = 1;
            if(endian_swap)
                {
                tm_qp_apk[apk_qp_len++] = SWAPS(RFMP_CLEAR_SERIAL_BUF);
                tm_qp_apk[apk_qp_len++] = SWAPS(TM_EOAP)    ;
                tm_qp_apk[0]            = SWAPS(apk_qp_len) ;
                }
            else
                {
                tm_qp_apk[apk_qp_len++] = RFMP_CLEAR_SERIAL_BUF;
                tm_qp_apk[apk_qp_len++] = TM_EOAP    ;
                tm_qp_apk[0]            = apk_qp_len ;
                }
            if (STS_OK == sts) sts = tc_send_apk (TM_RFMP, tm_qp_apk);
             
            /* send the chans one at a time. */
            flags |= (WORD)FL_LOCAL_MEASURE;
            flags |= (WORD)FL_AVERAGE;
            if (NO_ENTRY == local_var) local_var =  RFMP_INTERNAL_LOCAL_VAR;
            local_var |= RFMP_QUAD_SERIAL_LOCAL_VAR;  /* Add in the serial flag */
            
            if (NO_ENTRY == num_meas)  num_meas  = 1;
            apk_qp_len = 1;

            /* Fill in chans */
            if(endian_swap)
                tm_qp_apk[apk_qp_len++] = SWAPS(RFMP_PORT_WORD);
            else
                tm_qp_apk[apk_qp_len++] = RFMP_PORT_WORD;
            qp_ch_idx = apk_qp_len++; /* Save the index, and fill in the data later */
            
            /* Fill in opdata, eoap, and length */
            /* tm_apk should already be swapped */
            tm_qp_apk[apk_qp_len++] = tm_apk[apk_opdata_idx];  /* opcode */
            if(endian_swap)
                {
                tm_qp_apk[apk_qp_len++] = SWAPS(flags)      ;
                l_val = SWAPL(local_var);
                cpw(sizeof(LWORD) , &l_val, &tm_qp_apk[apk_qp_len]);
                apk_qp_len += sizeof(LWORD)/sizeof(WORD);
                l_val = SWAPL(num_meas);
                cpw(sizeof(LWORD) , &l_val, &tm_qp_apk[apk_qp_len]);
                apk_qp_len += sizeof(LWORD)/sizeof(WORD);

                tm_qp_apk[apk_qp_len++] = SWAPS(TM_EOAP)    ;
                tm_qp_apk[0]            = SWAPS(apk_qp_len) ;
                }
            else
                {
                tm_qp_apk[apk_qp_len++] = flags      ;

                cpw(sizeof(LWORD) , &local_var, &tm_qp_apk[apk_qp_len]);
                apk_qp_len += sizeof(LWORD)/sizeof(WORD);
            
                cpw(sizeof(LWORD) , &num_meas, &tm_qp_apk[apk_qp_len]);
                apk_qp_len += sizeof(LWORD)/sizeof(WORD);

                tm_qp_apk[apk_qp_len++] = TM_EOAP    ;
                tm_qp_apk[0]            = apk_qp_len ;
                }

            /* Now fill in the channel number, set the quad port measure and send the apk */
            for (ch = 1; ch <= rfmp_quad_port_glbl_list[0]; ch++)
                {
                port = rfmp_quad_port_glbl_list[ch];
                
                /* SET QUAD PORT MEAS HERE (only if it is a quad port) */
                module = rfmp_get_module_from_port (port);
                if (NO_ENTRY != module)
                    {
                    site =  rfmp_get_site_from_port (port);
                    if (STS_OK == sts) sts  = set_quad_port_to_measure ( module, site, YES );
                    }

                /* Send the apk */
                if(endian_swap)
                    tm_qp_apk[qp_ch_idx] = SWAPS(port);
                else
                    tm_qp_apk[qp_ch_idx] = port;
                sts = tc_send_apk (TM_RFMP, tm_qp_apk);
                if (STS_OK != sts) return sts;

                /* Now send a no-op to the TM.  This prevents us from continuing
                 * and changing up the hardware until the measurement is complete
                 */
                if(endian_swap)
                    sts = tc_send_apk (TM_RFMP, nop_apk_swap);
                else
                    sts = tc_send_apk (TM_RFMP, nop_apk);
                if (STS_OK != sts) return sts;
                }

            /* Send original channel stuff for any possible queries */
            apk_qp_len = 1;
            for (i = apk_chan_idx; i < apk_opdata_idx; i++)
                {
                /* tm_apk already swapped */
                tm_qp_apk[apk_qp_len++] = tm_apk[i];
                }
            if(endian_swap)
                {
                tm_qp_apk[apk_qp_len++] = SWAPS(TM_EOAP)    ;
                tm_qp_apk[0]            = SWAPS(apk_qp_len) ;
                }
            else
                {
                tm_qp_apk[apk_qp_len++] = TM_EOAP    ;
                tm_qp_apk[0]            = apk_qp_len ;
                }
            if (STS_OK == sts) sts = tc_send_apk (TM_RFMP, tm_qp_apk);
            
            /* Now if it is the internal local variable, read it back */
            local_var &= ~RFMP_QUAD_SERIAL_LOCAL_VAR;  /* Take out the serial flag */
            if ( (STS_OK == sts) && (RFMP_INTERNAL_LOCAL_VAR == local_var) )
                {
                apk_qp_len = 1;
            
                /* Send the opdata and eoap */
                if(endian_swap)
                    {
                    tm_qp_apk[apk_qp_len++] = SWAPS(RFMP_READ_LOCAL_VAR);
                    tm_qp_apk[apk_qp_len++] = SWAPS(NO_ENTRY);

                    local_var = RFMP_INTERNAL_LOCAL_VAR;
                    l_val = SWAPL(local_var);
                    cpw(sizeof(LWORD) , &l_val, &tm_qp_apk[apk_qp_len]);
                    apk_qp_len += sizeof(LWORD)/sizeof(WORD);
            
                    tm_qp_apk[apk_qp_len++] = SWAPS(TM_EOAP)    ;
                    tm_qp_apk[0]            = apk_qp_len ;
                    }
                else
                    {
                    tm_qp_apk[apk_qp_len++] = RFMP_READ_LOCAL_VAR;
                    tm_qp_apk[apk_qp_len++] = NO_ENTRY;

                    local_var = RFMP_INTERNAL_LOCAL_VAR;
                    cpw(sizeof(LWORD) , &local_var, &tm_qp_apk[apk_qp_len]);
                    apk_qp_len += sizeof(LWORD)/sizeof(WORD);
            
                    tm_qp_apk[apk_qp_len++] = TM_EOAP    ;
                    tm_qp_apk[0]            = apk_qp_len ;
                    }
                sts = tc_send_apk (TM_RFMP, tm_qp_apk);
                }
            }
        }
    
    return sts;
    }


/*-h- static VOID rfmp_quad_port_status(DEV_ENT *dev)
**
*/
static VOID rfmp_quad_port_status(DEV_ENT *dev)
    {
    WORD i,j;
    WORD dac_data;
    FLOAT dac_volt_offset;
    FLOAT dac_db_offset;
    
    RFMP_QUAD_PORT_STS_BUF *rfmp_quad_port_status_buf_ptr = &(rfmp_quad_port_data->status_buf);
    RFMP_QUAD_PORT_STATUS  *qp_status = &(rfmp_quad_port_data->status_buf.rfmp_quad_port_status);
    RFMP_QUAD_PORT_STATE   *qp_state  = rfmp_quad_port_data->cur_state_ptr;

    /* Copy the current state info into the quad port status */
    for (i = 0; i < NUM_RFMP_QUAD_MODULES; i++)
        {
        qp_status->mod_state[i].switch_state = qp_state->mod_state[i].switch_state;
        for (j = 0; j < NUM_RFMP_QUAD_DACS; j++)
            {
            dac_db_offset   = qp_state->mod_state[i].dac_db_offset[j];
            dac_data        = qp_state->mod_state[i].dac_data[j];
            dac_volt_offset = DAC_WORD_TO_DAC_VOLTS(dac_data,RFMP_QUAD_DAC_MIN_VOLTS,RFMP_QUAD_DAC_MAX_VOLTS);
            qp_status->mod_state[i].dac_data[j]      = dac_data;
            qp_status->mod_state[i].dac_db_offset[j] = dac_db_offset;
            qp_status->mod_state[i].dac_offset[j]    = dac_volt_offset;
            }
        }
    
    /**************************************************/
    /** set up the pointers for rfmp_quad_port_send_data() **/
    /**************************************************/
    rfmp_quad_port_status_buf_ptr->size =
        sizeof (RFMP_QUAD_PORT_STS_BUF) - sizeof (LWORD); /* all but size field (includes pad) */
    rfmp_quad_port_data->buffer_pointer = (CAST_OK LWORD *)rfmp_quad_port_status_buf_ptr;
    }


/*-h- static LWORD *rfmp_quad_port_send_data(DEV_ENT *dev)
**
**    Called by the TC to read data from the rfmp_quad_port driver.
**  Returns pointer to the data or status buffer pointed to
**  by buffer_pointer.
**    rfmp_quad_port_status() sets buffer_pointer to point to the status
**  buffer it has placed the status info in.  If there were
**  any other routines that needed to return data to the TC,
**  they would set buffer_pointer to point to their own data
**  buffers.
*/
static LWORD *rfmp_quad_port_send_data(DEV_ENT *dev)
    {
    LWORD *rfmp_quad_port_data_ptr = rfmp_quad_port_data->buffer_pointer;

#ifdef DEBUG_ON
    WORD  *data;
    LWORD size, i;

    if (debug_rfmp_quad_port)
        {
        pr (P_LOG,">RFMP_QUAD_PORT: rfmp_quad_port_send_data() called.  rfmp_quad_port_data_ptr = 0x%lx\n",
               (LWORD)rfmp_quad_port_data_ptr);
        pr (P_LOG,">rfmp_quad_port_data: \n");
        pr (P_LOG,"     address:  0x%08lx\n", (LWORD)rfmp_quad_port_data_ptr);
        pr (P_LOG,"     size   :  %ld bytes\n", *rfmp_quad_port_data_ptr);
        pr (P_LOG,"     data (words):\n");

        
        /* print out info in buffer */
        size = *rfmp_quad_port_data_ptr/2;   /* size is in bytes, we print out words */
        data = (WORD *) (rfmp_quad_port_data_ptr+2);  /* move past size and pad to actual data */
        for (i=1; i <= size; i++)
            {
            pr (P_LOG,"\t%d", *data++);
            if (!(i % 8))
                pr (P_LOG,"\n");
            }
        pr (P_LOG,"\n");
        }
#endif

    return (rfmp_quad_port_data_ptr);
    }


/*-h- static VOID rfmp_qp_drvr_ch_word(DEV_ENT *dev) 
** 
**  This function checks to see which rfmp channel is being talked to.
**  It stores this info in the global list.
*/
static VOID rfmp_qp_drvr_ch_word(DEV_ENT *dev)
    {
    WORD         in_chan;

    AP_WORD(rfmp_quad_port_ap.wptr, in_chan);

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"in_chan = %d\n", in_chan););

    if ( in_chan > RFMP_MAX_QUAD_PORTS )
        {
        DEBUG_CODE( pr (P_LOG, "Chan %d is larger than max rfmp chan(%d) - Aborting\n",
                            in_chan, RFMP_MAX_QUAD_PORTS ));
        rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
        rfmp_quad_fault (dev, dev->flt_code);
        }

    rfmp_quad_pin_glbl_list[0]  = 0;           /* elements in the list */
    rfmp_quad_port_glbl_list[0] = 1;           /* elements in the list */
    rfmp_quad_port_glbl_list[1] = in_chan;     /* list element */

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list",rfmp_quad_port_glbl_list););    
    }


/*-h- static VOID rfmp_qp_drvr_pin_word(DEV_ENT *dev) 
** 
**  This function checks to see which rfmp channel/pin is being talked to.
**  It stores this info in the global list.
*/
static VOID rfmp_qp_drvr_pin_word(DEV_ENT *dev)
    {
    WORD         in_pin;
    
    AP_WORD(rfmp_quad_port_ap.wptr, in_pin);

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"in_pin = %d\n", in_pin););

    rfmp_quad_pin_glbl_list[0]  = 1;           /* elements in the list */
    rfmp_quad_pin_glbl_list[1]  = in_pin;      /* elements in the list */
    pin_to_chan_list(evRFMP, in_pin, rfmp_quad_port_glbl_list, RFMP_MAX_QUAD_PORTS);

    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););
    }


/*-h- static VOID rfmp_qp_drvr_ch_set(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the set size, and check to make sure the set is not higher than
**       the largest RFMP chan
**    2) Copy the action packet to a local array, and advance the pointer
**       past the set.
**    3) Create the global channel list for this action packet.  This is
**       needed because some syntax needs this info.
*/
static VOID rfmp_qp_drvr_ch_set(DEV_ENT *dev)
    {
    WORD    set_size;
    WORD    set_offset;
    WORD    set_num_wds;
    WORD    index;
    WORD    *st;
    WORD    word;
    WORD    elem;
    WORD    n;
    WORD    bit_pos;
    WORD    set_data[SET_NUM_WORDS(RFMP_MAX_QUAD_PORTS)];
    
    AP_WORD(rfmp_quad_port_ap.wptr, set_size);;   /* get # of bits in  pattern */

    DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG, "set number of bits = %d\n", set_size ); );
    if ( set_size > RFMP_MAX_QUAD_PORTS )
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Chans in set (%d max) are larger than max rfmp chan(%d) - Aborting\n", set_size, RFMP_MAX_QUAD_PORTS););
        rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
        rfmp_quad_fault (dev, dev->flt_code);
        }

    set_num_wds = SET_NUM_WORDS(set_size);                /* Convert to number of words */
    DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG, "set number of words = %d\n", set_num_wds ); );

    /* Advance the pointer and load it into the array */
    for ( n = 0; n < set_num_wds; n++ )
        {
        AP_WORD(rfmp_quad_port_ap.wptr, set_data[n]);
        DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG, "set_data[%d] = %d\n", n, set_data[n] ); );
        }
        
    /*******************************************************
    * Build the global channel list out of the set
    *******************************************************/
    rfmp_quad_pin_glbl_list[0]  = 0;           /* elements in the list */
    rfmp_quad_port_glbl_list[0] = 0;           /* initialize */
    
    /* Point to last word in set ( lower set elements ) */
    st = &set_data[set_num_wds - 1];

    for ( elem = 1; elem <= set_size; elem++ )
        {
        /* Find which word in the set contains the element by calculating
         * the negative offset from the beginning of the set.
         */ 
        index = ( elem-1 )/ BITS(WORD) ;

        /* If element within set size, check if bit is set within set.  */
        if ( set_num_wds >= index + 1 )
            {
            if ( *( st - index ) & ( 1 << ( ( elem-1 ) % BITS(WORD) )) )
                {
                rfmp_quad_port_glbl_list[0] = rfmp_quad_port_glbl_list[0] +1;  /* elems in the set */
                rfmp_quad_port_glbl_list[ rfmp_quad_port_glbl_list[0] ] = elem;  /* list element */

                if (debug_rfmp_quad_port)
                    {
                    pr (P_LOG,"current set elements = %d, element = %d = %d\n",
                           rfmp_quad_port_glbl_list[0], elem,
                           rfmp_quad_port_glbl_list[ rfmp_quad_port_glbl_list[0] ]);

                    }
                }
            }                    
        }

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););    
    }


/*-h- static VOID rfmp_qp_drvr_ch_clist(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the list, and advance the pointer to the next function ptr
**    2) Check to make sure the list has no elements higher than the largest RFMP
**       chan and that there are no channel repeats.
**    3) Create the global channel list for this action packet.  This is
**       needed because we occasionally have to send apk's to rfmp's.
*/
static VOID rfmp_qp_drvr_ch_clist(DEV_ENT *dev)
    {
    WORD    *list_size = rfmp_quad_port_glbl_list;       /* init to global list size */
    WORD    *list_data = rfmp_quad_port_glbl_list+1;     /* init to global list data */
    WORD    n;

    /* Read the chan list size into the global chan list size */
    rfmp_quad_pin_glbl_list[0]  = 0;           /* elements in the list */
    AP_WORD(rfmp_quad_port_ap.wptr, (*list_size));

    if ( *list_size > RFMP_MAX_QUAD_PORTS )
        {
        DEBUG_CODE( pr (P_LOG, "List size %d is larger than max rfmp chan(%d)\n",
                            *list_size , RFMP_MAX_QUAD_PORTS));
        rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
        rfmp_quad_fault (dev, dev->flt_code);
        }
    
    /* Read the chan list data into the global chan list data */
    for ( n = 0; n < *list_size; n++ )
        {
        AP_WORD(rfmp_quad_port_ap.wptr, list_data[n]); 
        }

    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););
    }
    

/*-h- static VOID rfmp_qp_drvr_pin_clist(DEV_ENT *dev) 
** 
**  This function does the following:
**    1) Read in the list, and advance the pointer to the next function ptr
**    2) Convert pin list to chan list
**    3) Create the global channel list for this action packet.  This is
**       needed because we occasionally have to send apk's to rfmp's.
*/
static VOID rfmp_qp_drvr_pin_clist(DEV_ENT *dev)
    {
    WORD *pin_list;
    WORD  len;
    WORD  i;
    
    /* set pin_list ptr to list in apk */
    pin_list = rfmp_quad_port_ap.wptr;
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("pin_list", pin_list););

    /* convert pin list to channel list */
    for (i = 0; i <= pin_list[0]; i++) rfmp_quad_pin_glbl_list[i] = pin_list[i];
    pin_list_to_chan_list(evRFMP, pin_list, rfmp_quad_port_glbl_list, RFMP_MAX_QUAD_PORTS);

    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););

    /* bump ap_ptr past list data in apk */
    AP_WORD(rfmp_quad_port_ap.wptr, len);  /* get list len */
    rfmp_quad_port_ap.wptr += len;  /* just bump ptr past data */
    }
    

/*-h- static VOID rfmp_qp_drvr_ch_vd_list(DEV_ENT *dev) 
** 
**       VOID -
** 
*/
static VOID rfmp_qp_drvr_ch_vd_list(DEV_ENT *dev)
    {
    LWORD   ladr;
    WORD    *list_addr = NULL;
    WORD    *list_size = rfmp_quad_port_glbl_list;       /* init to global list size */
    WORD    *list_data = rfmp_quad_port_glbl_list+1;     /* init to global list data */
    WORD    n;

    rfmp_quad_pin_glbl_list[0] = 0;
    
    /* Read the chan list size into the global chan list size */
    AP_LWORD(rfmp_quad_port_ap.lptr, ladr);
    list_addr = (WORD *)ladr;
    *list_size = *list_addr++;

    if ( *list_size > RFMP_MAX_QUAD_PORTS )
        {
        DEBUG_CODE( pr (P_LOG, "List size %d is larger than max rfmp chan(%d)\n",
                            *list_size , RFMP_MAX_QUAD_PORTS));
        rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
        rfmp_quad_fault (dev, dev->flt_code);
        }
    
    /* Read the chan list data into the global chan list data */
    for ( n = 0; n < *list_size; n++ )
        {
        list_data[n] = list_addr[n];
        }

    rfmp_check_ch_list_for_repeats ( rfmp_quad_port_glbl_list, dev ); 
        
    /* See if the built list corresponds to the word/set/list we put in */
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););    
    }


/*-h- static VOID rfmp_qp_drvr_pin_vlist(DEV_ENT *dev) 
** 
*/
static VOID rfmp_qp_drvr_pin_vlist(DEV_ENT *dev)
    {
    LWORD ladr;
    WORD *pin_list;
    WORD  i;
    WORD  len;

    /* set pin_list ptr to list in apk */
    AP_LWORD(rfmp_quad_port_ap.lptr, ladr);
    pin_list = (WORD *)ladr;
    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("pin_list", pin_list););

    /* convert pin list to channel list */
    for (i = 0; i <= pin_list[0]; i++) rfmp_quad_pin_glbl_list[i] = pin_list[i];
    pin_list_to_chan_list(evRFMP, pin_list, rfmp_quad_port_glbl_list, RFMP_MAX_QUAD_PORTS);

    DEBUG_CODE(if (debug_rfmp_quad_port) print_tc_list("rfmp_quad_port_glbl_list", rfmp_quad_port_glbl_list););
    }


static LWORD rfmp_quad_port_reset (VOID)
    {
    LWORD sts = STS_OK;
    RFMP_QUAD_PORT_STATE st = RFMP_QUAD_PORT_DEFAULT_STATE;
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_reset"  ););

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Head is %d at call to rfmp_quad_port_reset\n", 
				rfmp_quad_port_data->cur_head));
        
    /* This resets the current head meas mod to digitizer map */
    rfmp_qp_meas_mod_to_digitizer_reset (rfmp_quad_port_data->cur_head);
 
    /* This resets the serial bus cached addresses */
    send_array_to_scm_serial_bus (0, NULL, YES);
    
    /* This resets the inventory cache */
    rfmp_quad_port_mod_is_present (0,YES,NULL);
    
    /* Now set the default state */
    sts = set_quad_port_to_state( &st, TRUE );
    return sts;
    }

static LWORD rfmp_quad_port_connect_src   (TC_STACK_LIST port_list)
    {
    LWORD sts = STS_OK;
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_connect_src"  ););
    sts = rfmp_quad_port_set_conn  (port_list, RFMP_QUAD_SET_SRC,
                                    RFMP_QUAD_INTERNAL_SRC, FALSE);
    return sts;
    }

static LWORD rfmp_quad_port_connect_msr   (TC_STACK_LIST port_list)
    {
    LWORD sts = STS_OK;
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_connect_msr"  ););
    sts = rfmp_quad_port_set_conn  (port_list, RFMP_QUAD_SET_MSR, NO_ENTRY, TRUE);
    return sts;
    }

static LWORD rfmp_quad_port_disconnect_all (WORD option,
                                            BOOL force_set) 
    {
    LWORD sts = STS_OK;
    WORD port;
    WORD module, site;
    BYTE reg_val;
    WORD port_data[RFMP_MAX_QUAD_PORTS];
    TC_STACK_LIST port_list;
    
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_disconnect_all"  ););

    port_list.list_size = 0;
    port_list.list_data = port_data;

    /* Create the port list */
    for (port = 1; port <= RFMP_MAX_QUAD_PORTS; port++)
        {
        module = rfmp_get_module_from_port (port);
        site   = rfmp_get_site_from_port (port);
        if ( module == NO_ENTRY ) continue;

        port_list.list_data[port_list.list_size] = port;
        port_list.list_size++;
        }

    /* Submit the query */
    sts = rfmp_quad_port_disconnect_ch ( port_list, option, force_set );
    return sts;
    }

static LWORD rfmp_quad_port_disconnect_ch (TC_STACK_LIST port_list,WORD option,
                                            BOOL force_set)
    {
    LWORD sts = STS_OK;
    WORD i,port;
    WORD module, site;
    BYTE reg_val;
    LWORD module_set = 0;
    
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_disconnect_ch"  ););
    for (i = 0; i <= port_list.list_size; i++)
        {
        port   = port_list.list_data[i];
        module = rfmp_get_module_from_port (port);
        site   = rfmp_get_site_from_port (port);
        if ( module == NO_ENTRY ) continue;

        if (RFMP_SRC_AND_MEAS == option) { RFMP_QUAD_SET_TO_RESET(reg_val);}
        else if (RFMP_SOURCE  == option) { RFMP_QUAD_SET_TO_SRC_OFF(reg_val);}
        else if (RFMP_MEASURE == option) { RFMP_QUAD_SET_MSR_OFF(reg_val,site);}
        else
            {
            rfmp_quad_sts_fail(&sts, __FILE__, __LINE__,
                                RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
            break;
            }

        if ( (RFMP_SRC_AND_MEAS == option) || (RFMP_SOURCE  == option) )
            {
            if (0 == (module_set & (1 << module)))
                {
                sts =  send_switch_data_to_module ( module, reg_val, force_set );
                module_set |= (1 << module);
                }
            }
        else  sts =  send_switch_data_to_module ( module, reg_val, force_set );
        if (STS_OK != sts) break;
        }
    return sts;
    }

/*-h- static LWORD rfmp_quad_port_set_conn (TC_STACK_LIST port_list, WORD option, WORD src_option) 
 * 
 *       port_list  - The list of ports to set
 *       option     - reset/src/or measure
 *       src_option - internal/external
 *
 *  This sets up the module connections
 */
static LWORD rfmp_quad_port_set_conn  (TC_STACK_LIST port_list,
                                        WORD option, WORD src_option, BOOL force_set)
    {
    LWORD sts = STS_OK;
    WORD  i, port, module, site;
    LWORD module_set = 0;
    LWORD mod_set_bit;
    
    DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG,"Called %s\n", "rfmp_quad_port_set_conn"  ););

    for (i = 0; i < port_list.list_size; i++)
        {
        port = port_list.list_data[i];
        if ( ! RFMP_QUAD_PORT_IN_RANGE(port) )
            {
            rfmp_quad_sts_fail(&sts, __FILE__, __LINE__,RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
            return sts;
            }
        
        module = rfmp_get_module_from_port (port);
        if ( module == NO_ENTRY ) continue;

#ifdef POOH
        /* Only set the same module once */
        mod_set_bit = 1 << module;
        if (mod_set_bit & module_set) continue;
        else                          module_set |= mod_set_bit;
#endif
        if (RFMP_QUAD_SET_RESET == option) sts = rfmp_quad_port_reset_module (module);
        else if (RFMP_QUAD_SET_MSR == option)
            {
            site = rfmp_get_site_from_port (port);
            sts  = set_quad_port_to_measure ( module, site, force_set );
            }
        else if (RFMP_QUAD_SET_SRC == option)
            {
            sts = set_quad_port_to_source ( module,
                                            (RFMP_QUAD_SRC_TYPE)src_option, force_set);
            }
        else rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);

        if (STS_OK != sts) return sts;
        }
        
    
    return sts;
    }

static LWORD rfmp_quad_port_set_src_offset  (TC_STACK_LIST port_list,
                                              FLOAT *offset_volts,BOOL force_set)
    {
    LWORD sts = STS_OK;
    WORD  i, port, module, site;
    
    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_set_src_offset"  ););

    for (i = 0; i < port_list.list_size; i++)
        {
        port = port_list.list_data[i];
        if ( ! RFMP_QUAD_PORT_IN_RANGE(port) )
            {
            rfmp_quad_sts_fail(&sts, __FILE__, __LINE__,RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
            return sts;
            }
        
        module = rfmp_get_module_from_port (port);
        site   = rfmp_get_site_from_port (port);
        if ( module == NO_ENTRY ) continue;

        sts = set_quad_port_offset (module, site, offset_volts[i], force_set);
        if (STS_OK != sts) break;
        }
    
    return sts;
    }

static LWORD rfmp_quad_port_store_st  (WORD state)
    {
    LWORD sts = STS_OK;
    RFMP_QUAD_PORT_STATE *ss_table  = (CAST_OK RFMP_QUAD_PORT_STATE *)rfmp_quad_port_data->ss_table_ptr;
    RFMP_QUAD_PORT_STATE *cur_state = rfmp_quad_port_data->cur_state_ptr;

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_store_st"  ););
    if ( (NULL == ss_table) || (NULL == cur_state) )
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        return sts;
        }
    if ( (0 == state) || (RFMP_QUAD_PORT_MAX_STATES < state) )
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_STORED_STATE);
        return sts;
        }

    ss_table[state-1] = *cur_state;
    return sts;
    }

static LWORD  rfmp_quad_port_load_st   (WORD state, BOOL force_set)
    {
    LWORD sts = STS_OK;
    RFMP_QUAD_PORT_STATE *ss_table  = (CAST_OK RFMP_QUAD_PORT_STATE *)rfmp_quad_port_data->ss_table_ptr;

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Called %s\n", "rfmp_quad_port_load_st"  ););
    if (NULL == ss_table)
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        return sts;
        }
    if ( (0 == state) || (RFMP_QUAD_PORT_MAX_STATES < state) )
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_STORED_STATE);
        return sts;
        }
    
    sts = set_quad_port_to_state ( &(ss_table[state-1]), force_set );
    return sts;
    }


static LWORD set_quad_port_to_state ( RFMP_QUAD_PORT_STATE *st, BOOL force_set )
    {
    LWORD sts = STS_OK;
    WORD  mod;

    DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Head is %d at call to set_quad_port_to_state", 
				rfmp_quad_port_data->cur_head));
    for (mod = 1; mod <= NUM_RFMP_QUAD_MODULES; mod++)
        {
        /* Save the first bad status, but continue to set the other modules */
        if (STS_OK == sts) sts = set_quad_port_mod_to_state( mod,
                                                             &(st->mod_state[mod-1]),
                                                             force_set);
        else                     set_quad_port_mod_to_state( mod,
                                                             &(st->mod_state[mod-1]),
                                                             force_set );
        }
    return sts;
    }

static LWORD set_quad_port_mod_to_state ( WORD module_num,
                                           RFMP_QUAD_PORT_MOD_ST *st, BOOL force_set )
    {
    LWORD sts = STS_OK;
    WORD site;
    RFMP_QUAD_DAC dac;
    WORD i;
    RFMP_QUAD_PORT_STATE *cur_state = rfmp_quad_port_data->cur_state_ptr;
    
    for (site = 1; site <= RFMP_QUAD_PORT_MAX_SITES; site++)
        {
        dac = RFMP_QUAD_SITE_TO_DAC(site);

        /* Preserve a bad status, but keep resetting */
        if (STS_OK == sts)
            {
            sts = send_dac_data_to_site(module_num, site, st->dac_data[dac], force_set);
            }
        else      send_dac_data_to_site(module_num, site, st->dac_data[dac], force_set);
        }

    /* Save the first bad status, but continue to set the other modules */
    if (STS_OK == sts) sts = send_switch_data_to_module ( module_num, st->switch_state, force_set );
    else                     send_switch_data_to_module ( module_num, st->switch_state, force_set );

    /* Keep the rest of the TM state current (dac dB offset) */
    if (STS_OK == sts)
        {
        for (i = 0; i < NUM_RFMP_QUAD_DACS; i++)
            {
            cur_state->mod_state[module_num-1].dac_db_offset[i] = st->dac_db_offset[i];
            }
        }
    
    return sts;
    }

static LWORD rfmp_quad_port_reset_module (WORD module)
    {
    LWORD sts = STS_OK;
    RFMP_QUAD_PORT_MOD_ST st = NULL_RFMP_QUAD_PORT_MOD_ST;

    /* Set the default state */
    sts = set_quad_port_mod_to_state( module, &st, TRUE );
    return sts;
    }

static LWORD set_quad_port_to_source (WORD module_num,
                                       RFMP_QUAD_SRC_TYPE src_typ, BOOL force_set)
    /*-----------------------------------------------------*/
    /*--  Set the selected RFMP Quad Port to External Source Mode. */
    /*-----------------------------------------------------*/
    {
    BYTE  data = 0;
    LWORD sts = STS_OK;

    if ( RFMP_QUAD_MODULE_IN_RANGE(module_num) )
        {
        if      (RFMP_QUAD_IDLE_SRC     == src_typ) { RFMP_QUAD_SET_TO_RESET(data); }
        else if (RFMP_QUAD_INTERNAL_SRC == src_typ) { RFMP_QUAD_SET_TO_TM_SRC(data);}
        else if (RFMP_QUAD_EXTERNAL_SRC == src_typ) { RFMP_QUAD_SET_TO_EXT_SRC(data);}
        else
            {
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"ERROR: enum quantity out of range\n"););
            rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
            return sts;
            }
        sts = send_switch_data_to_module ( module_num, data, force_set );
        }
    else
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Selected Quad port module %d is not valid!\n", module_num) ;);
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_MODULE_VALUE);
        return sts;
        }
    return sts;
    } 

static LWORD set_quad_port_to_measure (WORD module_num,
                                        WORD rfmp_site_num, BOOL force_set)
    /*-----------------------------------------------------*/
    /*--  Set the selected RFMP Quad Port to Serial Measure Mode. */
    /*-----------------------------------------------------*/
    {
    BYTE  data = 0;
    LWORD sts = STS_OK;

    if ( ! RFMP_QUAD_SITE_IN_RANGE( rfmp_site_num) )
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Selected Site number %d is not valid!\n", rfmp_site_num) ;);
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_SITE_VALUE);
        }
    else
        {
        RFMP_QUAD_SET_TO_MSR(data,rfmp_site_num);
        sts = send_switch_data_to_module ( module_num, data, force_set );
        }

    return sts;
    } 

/*-h- static LWORD set_quad_port_offset (WORD module_num, WORD rfmp_site_num, FLOAT volt_offset)
 * 
 *       module_num     - Which port module to write to
 *       rfmp_site_num  - Which site number to write to
 *       volt_offset - How much voltage offset should there be?
 *       force_set   - If true, set the offset regardless of the
 *                     current setting.
 *
 *   This function sets the adjustable attenuators on the quad port
 *   module 
 */
static LWORD set_quad_port_offset (WORD module_num,WORD rfmp_site_num,
                                    FLOAT volt_offset, BOOL force_set)
                                    
    {
    /*-----------------------------------------------------*/
    /*--  Set the selected RFMP Quad Port source offset level. */
    /*-----------------------------------------------------*/
    WORD  dac_data;
    LWORD sts = STS_OK;
    FLOAT max_volts = RFMP_QUAD_DAC_MAX_VOLTS;
    FLOAT min_volts = RFMP_QUAD_DAC_MIN_VOLTS;
    
    if ( (volt_offset > max_volts) || (volt_offset < min_volts) )
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"DAC offset voltage %f V is not valid!\n", volt_offset) ;);
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_OFFSET_VALUE);
        return sts;
        }
    else
        {
        dac_data = DAC_VOLTS_TO_DAC_WORD(volt_offset,min_volts,max_volts);
        sts = send_dac_data_to_site (module_num, rfmp_site_num, dac_data,force_set);
        }
    return sts;
    } 

/*-h- static LWORD send_switch_data_to_module ( WORD module_num, BYTE sw_data, BOOL force_set  ) 
 * 
 *       module_num - The module number to set
 *       sw_data    - The switch state of the module
 *       force_set  - If TRUE, set the switch regardless of it's current state.
 *
 *  Sets all the switches on a quad port module.  Returns status.
 */
static LWORD send_switch_data_to_module ( WORD module_num, BYTE sw_data, BOOL force_set )
    {
    LWORD sts = STS_OK;
    WORD  address = 0;
    WORD  data = 0;
    WORD  send_bits ;
    WORD  mod_adr[NUM_RFMP_QUAD_MODULES] = RFMP_QUAD_MODULE_ADDRS;
    RFMP_QUAD_PORT_STATE *cur_state = rfmp_quad_port_data->cur_state_ptr;

    force_set = TRUE;
    if (NULL == cur_state)
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        }
    else if ( ! RFMP_QUAD_MODULE_IN_RANGE(module_num) )
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Selected Quad port module %d is not valid!\n", module_num) ;);
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_MODULE_VALUE);
        }
    else  /* We are cool */
        {
        address   = RFMP_QUAD_BASE_ADDR + RFMP_QUAD_PARALLEL + mod_adr[module_num-1] ;
        data      = (WORD)sw_data & 0x00ff;

        /* If we are already at this setting, do not do the write */
        if ( (TRUE == force_set) ||
             (data != cur_state->mod_state[module_num-1].switch_state) )
            {
            send_bits = address + data ;
            send_array_to_scm_serial_bus (1, &send_bits, NO );
            cur_state->mod_state[module_num-1].switch_state = data;
            }
        }
    return sts;
    }

/*-h- static LWORD send_dac_data_to_site ( WORD module_num, WORD rfmp_site_num, WORD dac_data, BOOL force_set ) 
 * 
 *       module_num     - Which port module to write to
 *       rfmp_site_num  - Which site number to write to
 *       dac_data       - The WORD-encoded voltage offset
 *       force_set      - If TRUE, set the switch regardless of it's current state.
 *
 *   This function sets the adjustable attenuators on the quad port
 *   module to offset the sources.
 */
static LWORD send_dac_data_to_site ( WORD module_num,WORD rfmp_site_num,
                                      WORD dac_data, BOOL force_set )
    {
    LWORD sts = STS_OK;
    WORD  address = 0;
    WORD  data = 0;
    WORD  send_bits[2] ;
    WORD  msb_data, lsb_data, site_bit ;
    WORD  dac_bits[NUM_RFMP_QUAD_DACS] = RFMP_QUAD_DAC_BITS;
    WORD  mod_adr[NUM_RFMP_QUAD_MODULES] = RFMP_QUAD_MODULE_ADDRS;
    WORD  msb_mask  = 0x000f;  /* Lowest 4 bits */
    WORD  lsb_mask  = 0x00ff;  /* Lowest 8 bits */
    RFMP_QUAD_PORT_STATE *cur_state = rfmp_quad_port_data->cur_state_ptr;

    force_set = TRUE;
    
    if (NULL == cur_state)
        {
        rfmp_quad_sts_fail(&sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        return sts;
        }
    else if ( ! RFMP_QUAD_MODULE_IN_RANGE(module_num) )
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Selected Quad port module %d is not valid!\n", module_num););
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_MODULE_VALUE);
        return sts;
        }
    else  /* We are cool */
        {
        if ( ! RFMP_QUAD_SITE_IN_RANGE( rfmp_site_num) )
            {
            DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"Selected Site number %d is not valid!\n", rfmp_site_num) ;);
            rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_SITE_VALUE);
            return sts;
            }
        /* If we are already at this setting, do not do the write */
        if ( (TRUE == force_set) ||
             (dac_data != cur_state->mod_state[module_num-1].dac_data[rfmp_site_num-1]) )
            {
            address = RFMP_QUAD_BASE_ADDR + RFMP_QUAD_SERIAL + mod_adr[module_num-1] ;
            site_bit = RFMP_QUAD_DAC_MOD;

            if      (rfmp_site_num == 1 )   site_bit += dac_bits[RFMP_QUAD_DAC_1] ;
            else if (rfmp_site_num == 2 )   site_bit += dac_bits[RFMP_QUAD_DAC_2] ;
            else if (rfmp_site_num == 3 )   site_bit += dac_bits[RFMP_QUAD_DAC_3] ;
            else /* (rfmp_site_num == 4 )*/ site_bit += dac_bits[RFMP_QUAD_DAC_4] ;
            
            msb_data    = (dac_data >> 8) & msb_mask;  /* The top bits of data */
            lsb_data    = dac_data & lsb_mask ;        /* The lower bits of data */

            send_bits[0]    = address + site_bit + msb_data;
            send_bits[1]    = address + lsb_data;
            send_array_to_scm_serial_bus (2, send_bits, NO);
            cur_state->mod_state[module_num-1].dac_data[rfmp_site_num-1] = dac_data;
            }
        }
    return sts;
    }

/*-h- static LWORD send_array_to_scm_serial_bus (WORD data_ct, WORD *addr_data, BOOL refresh_cache) 
 * 
 *       data_ct       - The number of WORDs
 *       *addr_data    - The WORD address/data array to send
 *       refresh_cache - Refreshes the cached base addresses
 *
 *  This sends an array of data to the scm serial bus.  To refresh
 *  the cached vals without writing to the bus, set data_ct to 0.
 */
static LWORD send_array_to_scm_serial_bus (WORD data_ct, WORD *addr_data,
                                            BOOL refresh_cache)
    {
    LWORD sts = STS_OK;
    static WORD  *base_addr[MAX_HEAD_NUM] = {NULL};
    WORD  slot = SLOT_SA;
    WORD  i;
    BOOL  quad_port_is_present;
    WORD  head = 1; //hard coded

    refresh_cache = TRUE;
    
    quad_port_is_present = rfmp_quad_port_mod_is_present (head, refresh_cache, &sts);
    if ( (STS_OK != sts) || (FALSE == quad_port_is_present) ) return sts;
    
    /* This resets the cached vals */
    if (TRUE == refresh_cache)  for (i=0; i<MAX_HEAD_NUM;i++) base_addr[i] = NULL;
    if (data_ct == 0) return sts;

    if (NULL == addr_data)
        {
        DEBUG_CODE(if (debug_rfmp_quad_port)  pr (P_LOG,"ERROR: Null address/data to write\n"););
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        return sts;
        }

    if (NULL == base_addr[head - 1])
        {
        DEBUG_CODE(if (debug_rfmp_quad_port) pr (P_LOG,"ERROR: Null base addr for writing\n"););
        rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__, RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
        }
    else
        {
#ifdef DEBUG_ON
        if (debug_rfmp_quad_port)
            {
            pr (P_LOG,"RFMP Sending %d WORDs to TC base address %lx\n",
                   data_ct, (LWORD)base_addr[head-1]);
            pr (P_LOG,"   WORD#    WORD_VAL\n");
            pr (P_LOG,"   =====    ========\n");
            for (i = 0; i < data_ct; i++) pr (P_LOG,"    %5d    %d\n",i,addr_data[i]);
            }
#endif

        /* Write to the base address the data*/
        for ( i = 0; i < data_ct; i++)
            {
            *(base_addr[head - 1]) = addr_data[i];
            }

        rfmp_quad_port_data->needs_settle_time = TRUE;
        }
    
    return sts;
    }




/*-h- static VOID rfmp_check_ch_list_for_repeats ( WORD *in_list, DEV_ENT *dev ) 
** 
**       *in_list - The list to check
**
**  This function checks a channel list to make sure there are no
**  repeated elements.  It throws a fault if there are.
*/
static VOID rfmp_check_ch_list_for_repeats ( WORD *in_list, DEV_ENT *dev )
    {
    WORD n;
    BOOL is_already_in_list[RFMP_MAX_QUAD_PORTS + 1] = {FALSE};

    for ( n = 1; n <= in_list[0]; n++ )
        {
        if ( is_already_in_list[ in_list[n] ] )
            {
            DEBUG_CODE( pr (P_LOG, "Channel %d is in the channel list twice - Aborting\n", in_list[n] ));
            rfmp_quad_sts_fail ( &dev->flt_code, __FILE__, __LINE__, RFMP_QUAD_PORT_BAD_CHAN_NUMBER);
            rfmp_quad_fault (dev, dev->flt_code);
            return;
            }
        else
            {
            is_already_in_list[ in_list[n] ] = TRUE;
            }
        }
    }


static LWORD send_rfmp_tm_settle_time (VOID)
    {
    WORD          ap[10]; /* should be enough space */
    WORD          apk_len;
    FLOAT         settle_time = 100e-6;  /* seconds */
    WORD          tmid        = TM_RFMP;
    WORD          opcode      = RFMP_SET_SETTLE_TIME;
    LWORD         sts         = STS_OK;
    FLOAT         f_val;

    /* Build up the action packet */
    if(need_swap(tmid))
        {
        apk_len = 1;
        ap[apk_len++] = SWAPS(opcode);
        f_val = SWAPF(settle_time);
        cpw( sizeof(FLOAT) , &f_val, &(ap[apk_len]) );
        apk_len += (sizeof(FLOAT)/sizeof(WORD));

        ap[apk_len++] = SWAPS(TM_EOAP);
        ap[0] = apk_len;
        }
    else
        {
        apk_len = 1;
        ap[apk_len++] = opcode;

        cpw( sizeof(FLOAT) , &settle_time, &(ap[apk_len]) );
        apk_len += (sizeof(FLOAT)/sizeof(WORD));

        ap[apk_len++] = TM_EOAP;
        ap[0] = apk_len;
        }

    /* Send the action packet to the rfmp */
    DEBUG_CODE(if (debug_rfmp_quad_port) show_ap (ap,"RFMP_SET_SETTLE_TIME"););
    sts = tc_send_apk (tmid, ap);
    
    rfmp_quad_port_data->needs_settle_time = TRUE;
    return sts;
    }


/*-h- LWORD get_rfmp_qp_chans ( WORD *tm_apk, WORD *apk_len, BOOL swap ) 
 * 
 *       *tm_apk  - The pointer to an action packet array to fill in
 *       *apk_len - The length of the action packet so far
 *
 *  This function empties out an action packet array and copies the contents
 *  to the global channel list.  It also translates VD_DATA to Const data.
 */
LWORD get_rfmp_qp_chans  ( DEV_ENT *dev, WORD *tm_apk, WORD *apk_len, BOOL swap )
    {
    LWORD sts = STS_OK;
    WORD  rfmp_opcode;
    WORD  loc_len, loc_len_start;
    WORD  i;

    /*************************************************************/
    /* First get the channel data out of the action packet */
    /*************************************************************/
    AP_WORD(rfmp_quad_port_ap.wptr, rfmp_opcode);
    switch (rfmp_opcode)
        {
        case RFMP_PORT_WORD   : rfmp_qp_drvr_ch_word(dev)      ; break;
        case RFMP_PORT_SET    : rfmp_qp_drvr_ch_set(dev)       ; break;
        case RFMP_PORT_LIST_C : rfmp_qp_drvr_ch_clist(dev)     ; break;
        case RFMP_PORT_LIST_V : rfmp_qp_drvr_ch_vd_list(dev)   ; break;
        case RFMP_PIN         : rfmp_qp_drvr_pin_word (dev)    ; break;
        case RFMP_PIN_LIST_C  : rfmp_qp_drvr_pin_clist(dev)    ; break;
        case RFMP_PIN_LIST_V  : rfmp_qp_drvr_pin_vlist(dev)    ; break;
        default :
            rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__,
                                 RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
            return sts;
        }

    /*************************************************************/
    /* Now create a new action packet with just constant members */
    /*************************************************************/

    /* First the opcode */
    loc_len_start = loc_len = *apk_len;
    if      (rfmp_opcode == RFMP_PIN_LIST_V)  tm_apk[loc_len++] = RFMP_PIN_LIST_C;
    else if (rfmp_opcode == RFMP_PORT_LIST_V) tm_apk[loc_len++] = RFMP_PORT_LIST_C;
    else if (rfmp_opcode == RFMP_PORT_SET)    tm_apk[loc_len++] = RFMP_PORT_LIST_C;
    else                                      tm_apk[loc_len++] = rfmp_opcode;

    /* Now the channels */
    switch (rfmp_opcode)
        {
        case RFMP_PORT_WORD   :
            tm_apk[loc_len++] = rfmp_quad_port_glbl_list[1];
            break;

        case RFMP_PORT_SET    :
        case RFMP_PORT_LIST_C :
        case RFMP_PORT_LIST_V :
            for (i = 0; i <= rfmp_quad_port_glbl_list[0]; i++)
                { tm_apk[loc_len++] = rfmp_quad_port_glbl_list[i]; }
            break;

        case RFMP_PIN         :
            tm_apk[loc_len++] = rfmp_quad_pin_glbl_list[1];
            break;

        case RFMP_PIN_LIST_C  :
        case RFMP_PIN_LIST_V  :
            for (i = 0; i <= rfmp_quad_pin_glbl_list[0]; i++)
                { tm_apk[loc_len++] = rfmp_quad_pin_glbl_list[i]; }
            break;

        default :
            rfmp_quad_sts_fail ( &sts, __FILE__, __LINE__,
                                 RFMP_QUAD_PORT_SW_INTERNAL_ERROR);
            return sts;
        }

    *apk_len = loc_len;
    /* swap */
    if(swap)
        {
        for (i=loc_len_start; i<loc_len; i++)
            tm_apk[i] = SWAPS(tm_apk[i]);
        }
    
    return sts;
    }

/*-h- LWORD get_rfmp_qp_opdata ()
 * 
 *  This function gets the data out of the action packet for the
 *  opcode function packet.
 */
LWORD get_rfmp_qp_opdata ( WORD *tm_apk, WORD *apk_len,
                           WORD *flags, LWORD *num_meas, LWORD *local_var )
    {
    LWORD sts = STS_OK;
    WORD  i;
    WORD  loc_len, loc_len_start;
    WORD  loc_flags;
    LWORD loc_num_meas, loc_loc_var;
    WORD  loc_opcode;

    loc_len_start = loc_len = *apk_len;

    AP_WORD(rfmp_quad_port_ap.wptr, loc_opcode );
    tm_apk[loc_len++] = loc_opcode;
    
    AP_WORD(rfmp_quad_port_ap.wptr, loc_flags );
    tm_apk[loc_len++] = loc_flags;
    
    if ( loc_flags & (WORD)FL_LOCAL_MEASURE )
        {
        AP_LWORD(rfmp_quad_port_ap.lptr, loc_loc_var );
        /* ENDIAN_ISSUE: When running on PC based Linux, we need to swap data to small endian
           Note: The original code assumes that we only care the lowest WORD of the lword. */        
	/* Intel platform */
        if (!using_sim)
            {
            //loc_loc_var = SWAPL(loc_loc_var);
            tm_apk[loc_len++] = SWAPS(loc_loc_var);
            tm_apk[loc_len++] = 0;
            }
        else
            {
            tm_apk[loc_len++] = 0;
            tm_apk[loc_len++] = loc_loc_var;
            }
        *local_var = loc_loc_var;
        }

    if ( loc_flags & (WORD)FL_AVERAGE )
        {
        /* ENDIAN_ISSUE: When running on PC based Linux, we need to swap data to small endian
           Note: The original code assumes that we only care the lowest WORD of the lword. */
        AP_LWORD(rfmp_quad_port_ap.lptr, loc_num_meas );
	/* Intel platform */
        if (!using_sim)
            {
            loc_num_meas = SWAPL(loc_num_meas);
            tm_apk[loc_len++] = loc_num_meas;
            tm_apk[loc_len++] = 0;
            }
        else
            {
            tm_apk[loc_len++] = 0;
            tm_apk[loc_len++] = loc_num_meas;
            }
        *num_meas  = loc_num_meas;
        }

    *flags     = loc_flags;
    *apk_len   = loc_len;
    
    return sts;
    }


/*-h- BOOL rfmp_qp_chans_are_serial(VOID) 
 * 
 *  This function checks to see if two or more chans are on the same digitizer
 */
BOOL rfmp_qp_chans_are_serial(VOID)
    {
    WORD i, dig, port;
    BOOL same_dig[RFMP_MAX_DIGITIZER];
    BOOL is_serial = FALSE;

    /* init the module array */
    for (i = 0; i < RFMP_MAX_DIGITIZER; i++) same_dig[i] = FALSE;

    /* If two or more chans are on the same module, it is serial */
    for (i = 0; i < rfmp_quad_port_glbl_list[0]; i++)
        {
        port = rfmp_quad_port_glbl_list[i+1];
        dig = rfmp_qp_dig_map( rfmp_quad_port_data->cur_head , port );
        if ( FALSE == same_dig[dig] ) same_dig[dig] = TRUE;
        else
            {
            is_serial = TRUE;
            break;
            }
        }

    return is_serial;
    }


/*-h- VOID rfmp_meas_mod_to_digitizer_reset (VOID) 
 * 
 *  Resets the digitizer map to original value
 */
static VOID rfmp_qp_meas_mod_to_digitizer_reset (WORD hd)
    {
    WORD i;
    WORD lcl_map[RFMP_MEAS_MOD_PER_HEAD] = RFMP_MEAS_MOD_TO_DIGITIZER_MAP;
    for (i = 0; i < RFMP_MEAS_MOD_PER_HEAD; i++)
        {
        rfmp_quad_port_data->meas_mod_to_digitizer_map[hd-1][i] = lcl_map[i];
        }
    }



/*-h- WORD rfmp_mod_to_dig_map ( WORD hd, WORD meas_mod ) 
 * 
 *       hd       - The head we are on
 *       meas_mod - The measure module
 * 
 *  Returns the digitizer value for the module input.  Digitizer
 *  values are from 0-3, and modules are from 0-3.
 */
static WORD rfmp_qp_mod_to_dig_map ( WORD hd, WORD meas_mod )
    {
    WORD out_digit = 0;
    if ( meas_mod < RFMP_MEAS_MOD_PER_HEAD )
        {
        out_digit = rfmp_quad_port_data->meas_mod_to_digitizer_map[hd-1][meas_mod];
        }
    else pr (P_LOG,"Error: File %s, Line %d, meas_mod input = %d\n", __FILE__, __LINE__, meas_mod);
    return out_digit;
    }

/*-h- WORD rfmp_dig_map( WORD port ) 
 * 
 *       port - The port to get the digitizer for
 *
 *  Returns the digitizer value for the port input.  Digitizer
 *  values are from 0-3, and ports are from 1-32.
 */
static WORD rfmp_qp_dig_map( WORD hd, WORD port )
    {
    WORD out_digit = 0;
    WORD meas_mod;
    static WORD rfmp_port_to_meas_mod_map[RFMP_MAX_PORTS] = RFMP_PORT_TO_MEAS_MOD_MAP;
    BOOL qp_is_present;
    LWORD sts = STS_OK;

    qp_is_present = rfmp_quad_port_mod_is_present (hd, NO, &sts);

    /* If there is a quad port, remap the quad port chan to a tm port */
    if (TRUE  == qp_is_present) port = rfmp_qp_quad_port_to_tm_chan_map ( port );
    if ( (port >= 1) && (port <= RFMP_MAX_PORTS) )
        {
        meas_mod  = rfmp_port_to_meas_mod_map[port-1];
        out_digit = rfmp_qp_mod_to_dig_map (hd,meas_mod);
        }
    else pr (P_LOG,"Error: File %s, Line %d, port input = %d\n", __FILE__, __LINE__, port);
    return out_digit;
    }


static WORD rfmp_qp_quad_port_to_tm_chan_map ( WORD quad_port )
    {
    static WORD port_map[RFMP_MAX_QUAD_PORTS] = RFMP_QUAD_TO_PORT_MAP;
    WORD out_chan = 0;
    if ( (quad_port > 0) && (quad_port <= RFMP_MAX_QUAD_PORTS) )
        {
        out_chan = port_map[quad_port-1];
        }
    return out_chan;
    }

