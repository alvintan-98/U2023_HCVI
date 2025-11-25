/* pif_types.h  - header file for pif types
 */
/*
 *             Copyright 1996, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~ 
 *
 *  97-10-10    jrm     Added rsp flag to PIF_HEAD_STATE_T.
 *  96-06-05    bnk     Added copies of site and die position information
 *                      to pif head state information.
 *  96-05-23    bnk     Added prober_response to pifrc file.
 *  96-04-26    bnk     Created
 */
#ifndef PIF_TYPES_H
#define PIF_TYPES_H

#include <util/ltx_trans_path.h>
#include "ltx_std.h"
#include "head_util.h"
#include "ph_prb.h"
#include "pif_lib.h"

/***********************************************/
/* pif command lookup table type declarations  */
/***********************************************/



typedef struct pif_cmd_tbl_rec_t
    {
    COUNT         timeout ALIGN_WORD;
    TEXT          prober_syntax[MAX_COMMAND_LEN] ALIGN_BYTE;
    TEXT          prober_response[MAX_RESP_LEN] ALIGN_BYTE;
    } PIF_CMD_TBL_REC_T;





typedef struct pif_cmd_tbl_t
    {
    PIF_CMD_TBL_REC_T    pif_cmds[MAX_PROBER_COMMANDS] ALIGN_WORD;
    COUNT                default_timeout ALIGN_WORD;
    TEXT                 prober_name [MAX_PROBER_NAME_LEN] ALIGN_BYTE;
    } PIF_CMD_TBL_T;



/***********************************************/
/* pif state information type declarations     */
/***********************************************/
/*  NOTE:  Duplicate copies of site and die position information are kept */
/*         due to the fact that it is possible to receive subsequent Test */
/*         Starts with sites and die position information from the prober */
/*         between binning the device and the end of on_start depending   */
/*         on how much time elapses between device binning and the end of */
/*         on_start (the longer the more likely the Test Start will occur */
/*         before the end of on_start).  It is not desirable to update    */
/*         the die information before running the next on_start.  Thus,   */
/*         the two copies which will only be guaranteed to be in synch    */
/*         (i.e. equal) after the PIF sends the TC_RUN_TP message to the  */
/*         TC.  "current_sites" and "current_die_coords" reflect the data */
/*         most recently received from the prober."sites" and "die_coords"*/
/*         reflect the data in effect for the duration of the current     */
/*         execution of on_start (i.e. data pertaining to the current     */
/*         DUT).                                                          */



typedef struct pif_data_t
    {
    BIN              bins[16] ALIGN_WORD;          /* Bin and inkcode for 16 sites   */
    COUNT            current_die_coords[2] ALIGN_WORD; /* Most current die position information received from the prober */
    COUNT            die_coords[2] ALIGN_WORD;     /* Current die pos registers      */
    WORD             current_sites ALIGN_WORD;     /* Most current available test sites received from the prober */
    WORD             sites ALIGN_WORD;             /* Available test sites           */
    COUNT            bin_count ALIGN_WORD;         /* Number of sites to be binned   */
    } PIF_DATA_T;





typedef struct pif_head_state_t
    {
    PIF_DATA_T       pif_data ALIGN_WORD;          /* pif data stored for easy retrieval by the TC */
    PIF_CMD_TBL_T   *prober_type ALIGN_WORD;       /* pointer to prober_syntax_table entry */
                                                   /* for prober attached to the current head */
    LWORD            prb_sts_flags ALIGN_WORD;     /* product status flags */
    INT              ud ALIGN_WORD;                /* device descriptor */
    COUNT            previous_state ALIGN_WORD;    /* the previous state in the finite state machine */
    COUNT            current_state ALIGN_WORD;     /* the current state in the finite state machine */
    COUNT            status_vector ALIGN_WORD;     /* conditional status vector */
    COUNT            cmd_flag ALIGN_WORD;          /* command flag. non-zero when command present */
    COUNT            cmd ALIGN_WORD;               /* command token id */
    COUNT            head ALIGN_WORD;              /* head number */
    COUNT            gpib_address ALIGN_WORD;      /* prober gpib address */
    TEXT             cmdstr[MAX_COMMAND_LEN] ALIGN_BYTE;    /* command string */
    BOOL             rsp ALIGN_WORD;               /* response required flag */
    BOOL             xy_w_ts ALIGN_WORD;           /* XY coordinates sent with Test Start flag */

    } PIF_HEAD_STATE_T;





typedef struct pif_state_t
    {
    PIF_HEAD_STATE_T    pif_head_state[MAX_HEAD_NUM] ALIGN_WORD;
    BOOL                pif_loaded ALIGN_WORD;
    }  PIF_STATE_T;



#endif /* PIF_TYPES_H */
