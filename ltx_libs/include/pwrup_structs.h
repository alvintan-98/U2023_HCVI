/*
**      This source file is the property of LTX Corporation.
**              Copyright 1987-1994, LTX Corporation, Westwood, MA.
**
**  include/pwrup_structs.h
**  
**      Assumes:
**              include/head_util.h     -- for MAX_HEAD_NUM & HEAD_SET_TYPE
**              include/tm_types.h      -- for MAX_MTM_MEM_CT
** 
** Revision History:
**
**  02-06-03    yux     Separated the CRATE_PS_DATA part from CRATE_DATA
**  02-04-30    yux     Change to all use natual pack on the structs. Slightly rearranged some of
**                      the stuctures to reduce mem usage
**  00-07-17    alam    Added start_channel to SLOT_DATA struct
**  99-12-21    pssm    SPR LTXun07581 - Included field first_channel, last_channel and
**                      channel_step in structure TMID_CONFIG
**  09-29-99    gjr     Introduced NULL_INIT... defines to help eliminate purify
**                      UMR errors.
**  09-20-99    gjr     Added BASELINE_LIST to structs.
**  10-10-94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to structures to 
**                          enable correct struct alignment on SUNs.
**  02-14-92    FLB     Changed the legal_type field of the SLOT_INFO struct from
**                          LWORD to WORD because it is actually an array of WORDs
**                          which are acted upon in pairs.
**  11-18-91    jfs     ANSI Conversion.
**  10-23-90    FLB     Altered struct SLOT_INFO such that the union 'assoc' preceeds
**                          the associated 'first' and 'last' fields because that is
**                          how the tables have been initialized.
**  10-03-90    FLB     Added, to struct SLOT_INFO, fields assoc_first, assoc_last and
**                          'union assoc' so that
**                          slots can described how they associate with TMs other slots.
**                      Replaced array field assigned in struct TMID_CONFIG with 
**                          field config_rtn so that there would be a configuration
**                          routine associated with each TM and the multiple entries
**                          can have their head assignments checked through the use of
**                          a separate table where there is only one entry per TM.
**                      Added field dev_type to struct SLOT_DATA to make data base
**                          searches easier by indicating the results of comapring the
**                          info, config and data fields while validating the slot.
**  06-08-89    FLB     Changed the rev_level field in struct CRATE_INFO and
**                          the crate_rev_level field in struct CRATE_DATA
**                          from type COUNT to type WORD to be compatible with
**                          that of field rev_level in struct BOARD_DATA which
**                          is used of eeprom interfacing.
**  06-05-89    FLB     Deleted definition of RTAB_ENTRY since it must be shared with
**                          the TC it now resides in the new file fixrrt.h.
**  05-22-89    FLB     Added fields tc_based, sgl_head_only, and mtm_ctrl_id
**                          to struct TMID_CONFIG so that additional intellegence can
**                          be placed in the power up sequence, and the TC can trust
**                          the information gotten from the TCIF.
**                      Altered struct RTAB_ENTRY as follows:
**                          split WORD field mult into two fields tc_based and mult
**                              since this is what the TC needs,
**                          added field bank as is now expected by the TC,
**                          deleted field tm_en since the TC only expects this for a
**                              multiple TM.
**                          This allows both multiple and single TM's to use the
**                          same resource table entry header at fixrrt time.
**                      Replaced struct MTAB_ENTRY with struct MTM_CONFIG.  Multiple
**                          TMs will now be configured dynamically to ease the
**                          maintenance requirements when more multiple TMs are
**                          added to the system.
**                      Added comments explaining fields of structs SLOT_INFO, and
**                          SLOT_CONFIG.
**                      Changed 'head' fields in structs SLOT_DATA and CRATE_DATA
**                          from COUNT to HEAD_SET_TYPE.
**                      Replaced field "COUNT tmid;" with field "TMID_CONFIG *tm_config;"
**                          so that the TM configuration data would be available at
**                          resource table build time.
*/
#ifndef PWRUP_STRUCTS_H
#define PWRUP_STRUCTS_H
                            
#include "include/head_util.h"
#include "include/tm_types.h"
#include "include/pps.h"
#include "include/tm_baselines.h"
/***********************************************************************************
 *      DATA STRUCTURES, MOSTLY FOR POWERUP
 ***********************************************************************************
 */

/* Special clock and enable lines used to power on/off and to use the ADC.
 */

//
typedef struct
    {
    WORD mux_clk /*ALIGN_WORD*/;
    WORD power_ff_clk /*ALIGN_WORD*/;
    WORD adc_clk /*ALIGN_WORD*/;
    WORD other_ena /*ALIGN_WORD*/;
    }   LINES;
//

#define NULL_INIT_LINES  {0,0,0,0}


/* NAME_FILTER_ENTRY is a buffer that holds an entry in the board
 * name_filter_list database.
 */
typedef struct _NAME_FILTER_ENTRY NAME_FILTER_ENTRY;
struct _NAME_FILTER_ENTRY
    {
    NAME_FILTER_ENTRY *next;
    WORD    namelen;
    TEXT*   name;
    WORD    filterlen;
    TEXT*   filter;
    WORD    pn_pfx;
    WORD    id;
    WORD    var_min;
    WORD    var_max;
    };
#define NULL_INIT_NAME_FILTER_ENTRY {NULL,0,NULL,0,NULL,0,0,0,0}


/* Data in the eeproms for each board. added pn_pfx for extm boards */
typedef struct
    {
    WORD   id         ALIGN_WORD;
    WORD   variation  ALIGN_WORD;
    WORD   rev_level  ALIGN_WORD;
    WORD   pn_pfx     ALIGN_WORD;
    LWORD  snum       ALIGN_WORD; 
    LWORD  hss_offset ALIGN_WORD;
    VOID   *hss_ptr   ALIGN_WORD;
    }  BOARD_DATA;
#define NULL_INIT_BOARD_DATA  {0,0,0,0,0,0,NULL}
     
/* TMID assignment table. */

//Rev: changed two BOOL to be WORD to reduce mem usage
//
typedef struct
    {
    WORD    dev_type /*ALIGN_WORD*/;               /* tm device type */
    COUNT   ctrl_number /*ALIGN_WORD*/;            /* controller number */
    WORD    tmid /*ALIGN_WORD*/;                   /* tmid */
    WORD    tc_based /*ALIGN_WORD*/;               /* tm driver is tc based (no load required) */
    WORD    sgl_head_only /*ALIGN_WORD*/;          /* may be assigned to only one head */
    WORD    use_socket /*ALIGN_WORD*/;	           /* comm uses socket such as for digital driver (vx) */
    WORD    mtm_ctrl_id /*ALIGN_WORD*/;            /* tmid of this tm's multiple controller */
    VOID    (*config_rtn)() /*ALIGN_WORD*/;        /* routine to call to configure this TM after loading */
    COUNT   first_channel;                     /* first channel assigned to this controller */
    COUNT   last_channel;                      /* last channel assigned to this controller */
    COUNT   channel_step;                      /* channel step in this controller */
    /* BOOL    assigned[MAX_HEAD_NUM] ALIGN_WORD; whether assigned on each head */
    }  TMID_CONFIG;
//

#define NULL_INIT_TMID_CONFIG {0,0,0,NO,NO,0,NULL,NO,0,0,0}

//rev: changed two BOOL to be WORD to reduce mem usage
//
typedef struct
    {
    WORD            mtmid /*ALIGN_WORD*/;
    WORD            tc_based /*ALIGN_WORD*/;
    WORD            sent_to_tc /*ALIGN_WORD*/;
    WORD            tmid_list[MAX_MTM_MEM_CT] /*ALIGN_WORD*/;
    }  MTM_CONFIG;
//

#define NULL_INIT_MTM_CONFIG  {0,0,NO,{NO},{{0}}}

/********************************************************************
 *
 *  Board data. 
 */
   
/* Information determined by hardware. */

//
typedef struct
    {
    COUNT   slot /*ALIGN_WORD*/;       /* official slot number */
    union
        {
        COUNT   tm_en /*ALIGN_WORD*/;      /* NO_EN defined as (-1) - for synchro boards*/
        COUNT   reg /* ALIGN_WORD */;     /* register ID - for envision digital boards*/
        } addr; /* this is not really the address of the board, but it provide information about how to read the board*/
    WORD    eeprom /*ALIGN_WORD*/;     /* eeeprom enable mask */
    COUNT   ct /*ALIGN_WORD*/;         /* number of entries in legal type list */
    WORD  *legal_type /*ALIGN_WORD*/;  /* pointer to list of legal (board,variation) pairs */
    union
        {
        WORD ctrl_slot /*ALIGN_WORD*/;  /* slot in this crate containing controller for this board */
        COUNT tmid /*ALIGN_WORD*/;      /* TM associated with this slot (usually mult; bank implied by 1st/last */
        } assoc;

    WORD assoc_first /*ALIGN_WORD*/; /* first pin or pin_board_slot this slot is associated with */
    WORD assoc_last /*ALIGN_WORD*/;  /* last pin or pin_board_slot this slot is associated with */
    }  SLOT_INFO;
//

#define NULL_INIT_SLOT_INFO  {0,{0},0,0,NULL,{0},0,0}

/* User configuration data. */
typedef struct _BASELINE_LIST
    {
    struct _BASELINE_LIST  *next;
    TEXT                   *iu_name;
    enum TM_BASELINE_MODE  mode;
    WORD                   baseline;
    } BASELINE_LIST;
#define NULL_INIT_BASELINE_LIST  {NULL,NULL,0,0}

//rev: slightly changed order to reduce mem usage
//
typedef struct
    {
    COUNT         dev_type /*ALIGN_WORD*/;
    COUNT         mult_ctr /*ALIGN_WORD*/;   /* bank assignment */
    BOARD_DATA    board_spec /*ALIGN_WORD*/;
    BOOL          optional /*ALIGN_WORD*/;
    WORD          hssbox   /*ALIGN_WORD*/;
    BASELINE_LIST *bl_list;
    }  SLOT_CONFIG;
#define NULL_INIT_SLOT_CONFIG  {0,0,NULL_INIT_BOARD_DATA,NO,BAD_HSS_BOX_OR_SLOT,NULL}

/* Board data. */

#define	MAX_BRD_NAME_LEN 	( 32 )  //	matches the define in tc_bif_structs.h

//rev: rearranged the struct to reduce mem usage
//     use string pointer instead of char array to save memory
//
typedef struct
    {
    COUNT           slot /*ALIGN_WORD*/;
    WORD            head /*ALIGN_WORD*/;  //this is actually not necessary since the crate has this information
    SLOT_INFO      *info /*ALIGN_WORD*/;  //pointer to global pwrup table, don't delete when free board
    SLOT_CONFIG    *config /*ALIGN_WORD*/;//this is how the board is configured
    BOARD_DATA      data /*ALIGN_WORD*/;  //this is the actual hardware data
    TMID_CONFIG    *tm_config /*ALIGN_WORD*/; //pointer to global pwrup table, don't delete when free board
    COUNT           dev_type /*ALIGN_WORD*/;
    COUNT           start_channel /*ALIGN_WORD*/;	
    TEXT            brd_name      [ MAX_BRD_NAME_LEN ] /*ALIGN_BYTE*/ ;    
    TEXT            extm_drvr_name[ MAX_BRD_NAME_LEN ] /*ALIGN_BYTE*/ ;
    NAME_FILTER_ENTRY *name_filter;  //added for inventory
    }  SLOT_DATA;
//

#define NULL_INIT_SLOT_DATA  {0,0,NULL,NULL,NULL,NULL,0,0,NULL, NULL,NULL}


/********************************************************************
 *
 *  Power level data.
 */
   

//
typedef struct              
    {
    COUNT    vm /*ALIGN_WORD*/;
    COUNT    slot /*ALIGN_WORD*/;
    FLOAT    level /*ALIGN_WORD*/;
    WORD     adc_setup /*ALIGN_WORD*/;
    FLOAT    tolerance /*ALIGN_WORD*/;
    }  PS_INFO;
//

#define NULL_INIT_PS_INFO  {0,0,0.0,0,0.0}
        

//rev: slightly rearranged
//
typedef struct
    {
    COUNT    vm /*ALIGN_WORD*/;
    BYTE     volt_count /*ALIGN_BYTE*/;
    PS_INFO *info /*ALIGN_WORD*/;
    FLOAT    voltage /*ALIGN_WORD*/;
    BOOL     ok /*ALIGN_WORD*/;
    }  PS_DATA;
//

#define NULL_INIT_PS_DATA  {0, 0, NULL,0.0,NO}

/*********************************************************************
 *
 *  Crate data.
 */


//
typedef struct
    {
    WORD         rev_level /*ALIGN_WORD*/;
    COUNT        crate_type /*ALIGN_WORD*/;
    LINES       *pwr_lines /*ALIGN_WORD*/;
    SLOT_INFO   *bp_info /*ALIGN_WORD*/;
    COUNT        board_ct /*ALIGN_WORD*/;
    SLOT_INFO   *board_info /*ALIGN_WORD*/;
    COUNT        psctrl_ct /*ALIGN_WORD*/;
    PS_INFO     *psctrl_info /*ALIGN_WORD*/;
    COUNT        ps_ct /*ALIGN_WORD*/;
    PS_INFO     *ps_info /*ALIGN_WORD*/;
    }  CRATE_INFO;
//

#define NULL_INIT_CRATE_INFO {0,0,NULL,NULL,0,NULL,0,NULL,0,NULL}


//
typedef struct
    {
    COUNT           num /*ALIGN_WORD*/;
    WORD            head /*ALIGN_WORD*/;
    COUNT           crate_type /*ALIGN_WORD*/;
    WORD            crate_rev_level /*ALIGN_WORD*/;
    BOOL            force_power /*ALIGN_WORD*/;
    BOOL            optional /*ALIGN_WORD*/;
    BOOL            powerup /*ALIGN_WORD*/;
    BOOL            error /*ALIGN_WORD*/;
    BOOL            fatal_error /*ALIGN_WORD*/;
    COUNT           board_ct /*ALIGN_WORD*/;     //all slots in this crate
    SLOT_DATA      *board_data /*ALIGN_WORD*/;
    COUNT           bd_alloc_ct; //how much memory is allocated for the board_data    
    }  CRATE_DATA;
//

//this is the crate power supply structure, it is only used on Synchro legacy crates
//these fields are separated from the original CRATE_DATA strucutre to make it simpler
typedef struct
{
    LINES          *pwr_lines;  //how to get voltage level
    COUNT           psctrl_ct;  //how many PS control
    PS_DATA        *psctrl_data;//PS control data
    COUNT           ps_ct;      //how many PS
    PS_DATA        *ps_data;    //PS data
} CRATE_PS_DATA;
/*********************************************************************
 *
 *  User testhead board data
 */

////
typedef struct
    {
    WORD       bkpln_id    /*ALIGN_WORD*/;
    WORD       var_min     /*ALIGN_WORD*/;
    WORD       var_max     /*ALIGN_WORD*/;
    WORD       num_slots   /*ALIGN_WORD*/;
    WORD       *user_slots /*ALIGN_WORD*/;
    }  TH_USER_SLOT_DATA;
////




/*********************************************************************
 *
 *  PPS config data.
 */

//Note: this strucutre is used for action packet(with is WORD aligned), so care
//must be taken to ensure it's OK to use these structures as action packet, an extra
//field (pkt_len) is added to achieve this - yux 06/24/2002
//Note: PPS_MAX_CHAN is defined as 32 (in pps.h), so this "PPS_HD_CFG_DATA" structure is
//actually natually aligned, otherwise we need to manually do it
//
typedef struct
    {
    WORD  head_num                                /*ALIGN_WORD*/;
    WORD  even_up                                 /*ALIGN_WORD*/;
    WORD  head_amp_dev_type  [(PPS_MAX_CHAN+3)/4] /*ALIGN_WORD*/;
    WORD  head_amp_variation [(PPS_MAX_CHAN+3)/4] /*ALIGN_WORD*/;
    WORD  head_amp_rev_level [(PPS_MAX_CHAN+3)/4] /*ALIGN_WORD*/;
    LWORD head_amp_snum      [(PPS_MAX_CHAN+3)/4] /*ALIGN_WORD*/;
    }   PPS_HD_CFG_DATA;
//



//
typedef struct
    {
    WORD            data_size            /*ALIGN_WORD*/;
    WORD            controller_type      /*ALIGN_WORD*/;
    WORD            controller_var       /*ALIGN_WORD*/;
    WORD            controller_rev_level /*ALIGN_WORD*/;
    PPS_HD_CFG_DATA head_data[MAX_HEAD_NUM]         /*ALIGN_WORD*/;
    }   PPS_CONFIG_DATA;
//



//
typedef struct
{
    //we add the apk_len field here so that "data" will be natually aligned on a 4 bytes boundary,
    //this way, we don't have to pack all those PPS structures WORD aligned in order to translate
    //it into an action packet(which is an array of WORD) - yux 06/24/2002
    WORD            apk_len;  
    WORD            tm_cnfg_opcode /*ALIGN_WORD*/;
    PPS_CONFIG_DATA data           /*ALIGN_WORD*/;
    WORD            eoap           /*ALIGN_WORD*/;
}   PPS_CONFIG_PKT;
//


#endif /* PWRUP_STRUCTS_H */

