/*
 *
 *             Copyright 1988, LTX Corporation, Westwood, MA
 *
 *  dp_ap_struct.h  -- This header file contains the structures of the digital
 *                     pin drivers function packets.
 *
 *  Revision:
 *      RTP     97-08-04    added DP_SSDP_REC_READ_PACKED_AP
 *      RTP     97-04-21    HSDP removed DP_SET_CLK_W_VMS_SCALER_AP
 *      RTP     97-01-15    HSDP added DP_SET_CLK_VMS_DIV_AP
 *                                     DP_SET_CLK_W_VMS_SCALER_AP
 *                                     DP_SET_CLK_W_AWS_MUL_DIV_AP
 *                                     DP_MAX_SET_WORDS_4BIT
 *                                     DP_CHAN_ID_4BIT
 *      JEC     95-09-25    Added  DP_HIPER_CMP_MUX for tmux.
 *      JEC     94-Nov-08   5.0 Port, Added ALIGN_WORD and ALIGN_BYTE to enable
 *                          correct struct alignment on Sun's.
 *      RTP     94-May-05   Added LWORD array_size and WORD shift_count to
 *                          DP_SSDP_REC_READ_AP & DP_SSDP_REC_LOAD_AP
 *      Ken     04-01-94    Added struct for reading fail sets back.....
 *      RTP     94-Feb-11   added load_type to DP_SSDP_REC_LOAD_AP
 *      RTP     94-Jan-28   Change modulo to be a union of COUNT and LCOUNT
 *      RTP     94-Jan-24   Added DP_SSDP_REC_LOAD_AP & DP_SSDP_REC_READ_AP
 *      Dan     03-Dec-93   Added the flags, block_addr, & block_size elements to the 
 *                          DP_HSC_CONFIG_AP structure. (spr 4793)
 *      JEC     18-Aug-93   Added DP_SIG_GUARD_AP for setting signal guards on hiper card.
 *      JEC     09-Mar-93   Added DP_CHAN_ID_2BIT for 2-bit pincard id.
 *      SKIP    08-Oct-92   Added new structures DP_MARKER_ARR_AP and DP_RAIL_ARR_AP
 *                          for the rail and marker with array statements added for
 *                          dp high accuracy. For SPR# 3260
 *      Dan     30-Mar-92   Added DP_HSC_SCALER_AP for setting HSC scaler
 *      Dan     19-Mar-92   Added DP_HSC_CONFIG_AP for configuring HSC channels
 *      SKIP    11/14/91    ANSI TASK FORCE
 *      Dan     23-Oct-91   Added DP_HSC_SET_REG_AP for setting HSC registers
 *      SKIP    28-Apr-91   Added DP_CHAN_SPG_CONNECT_AP to support formatter to SPG
 *                          send/recv connections.
 *      Izzy    25-Apr-91   Added DP_CHAN_RD_FAILS_AP
 *      SKIP    21-Apr-91   Added DP_CHAN_LCM_AP structure for formatter LCM
 *                          read and write function packets.
 *      SKIP    15-Apr-91   Added DP_PV_RESIDUE_AP structure ,for read primary vernier
 *                          succesive approximation residue.
 *      JEC     26-Mar-91   Removed DP_DUT_ARRAY_BLK. Not used.
 *      JEC     25-Mar-91   Added ap_ptr field to DP_DUT_ARRAY_BLK.
 *      Wendy   21-Mar-91   Added DP_DUT_EXPR_AP, DP_DUT_ARRAY_AP, DP_DUT_ARRAY_BLK
 *                          for new DP_QUICK syntax .
 *      Izzy    12-Mar-91   Changed hi_lo/on_off_cmd to ppf_cmd in DP_DRIVER_AP
 *      Wendy   08-Mar-91   Added DP_STATIC_DEF_AP,DP_DRIVER_AP, 
 *                          DP_CHAN_CONFIG_AP, DP_CLK_CONFIG_AP,
 *                          DP_TRISTATE_AP for new DP_QUICK syntax
 *      SKIP    29-Nov-90   Added DP_MARK_AP,DP_RAIL_AP 
 *      Ross    02-Apr-90   Removed FLAG structures
 *      Ross    15-Jan-90   Removed DP_LOG structure
 *      JEZ     10-Jan-90   Remove load args from DP_SET_MODE_AP.
 *      Ross    23-Oct-89   Added IPG_START structure
 *      SMH     19-Jun-89   Added pattern manager structures.
 *      DST     25-May-89   Added new Master Clock AP structs
 *      DST     16-May-89   Added DP_LOAD_FAST_ARRAY_AP
 *      SMH      9-MAR-89   Added the DSP function packets. 
 *      JEZ     18-Oct-88   Created from dp_clk.h
 *
 *
 *  Assumes :
 *      "include/dp.h"
 *      
 */
#ifndef DP_AP_STRUCT_H 
#define DP_AP_STRUCT_H 
#include "ltx_std.h"
#include "dp.h"

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*
 *  SET DP MASTER CLOCK | SOURCE1 [, SOURCE2] | ...
 *                      | SOURCE2 [, SOURCE1] |
 *
 *       ... | FREQ   TO <double> [ TIMES <lword> ] | ...
 *           | PERIOD TO <double> [ OVER  <lword> ] |   
 *
 *          ... [ SCALER <word>                               ]  >- SOURCE2 ONLY
 *
 *  SET DP MASTER CLOCK [ EXTERNAL ] HS SOURCE ...
 *
 *       ... | FREQ   TO <double> [ TIMES <lword> ] | ...
 *           | PERIOD TO <double> [ OVER  <lword> ] |   
 *
 *          ... SOURCE2 DIVIDER TO <word>
 *
 */


typedef struct
    {
    WORD    src_list ALIGN_WORD;       /* SOURCE1, SOURCE2, or BOTH_SOURCES   */
    WORD    rate_option ALIGN_WORD;    /* FREQ_OPTION or PERIOD_OPTION        */
    DOUBLE  rate ALIGN_WORD;           /* Frequency OR Period                 */
    LWORD   scale ALIGN_WORD;          /* Times OR Over option; 0 if not used */
    } DP_SET_CLK_AP;





typedef struct
    {
    WORD    src_list ALIGN_WORD;       /* SOURCE1, SOURCE2, or BOTH_SOURCES   */
    WORD    rate_option ALIGN_WORD;    /* FREQ_OPTION or PERIOD_OPTION        */
    DOUBLE  rate ALIGN_WORD;           /* Frequency OR Period                 */
    LWORD   scale ALIGN_WORD;          /* Times OR Over option; 0 if not used */
    WORD    dp_divider ALIGN_WORD;     /* DP divider value                    */
    } DP_SET_CLK_W_HS_DIVIDER_AP;




/*
 *  SET DP MASTER CLOCK AMS DIVIDER TO <word>]
 */


typedef struct
    {
     WORD    aws_divider ALIGN_WORD;    /* aws divider value  */
    } DP_SET_CLK_AWS_DIV_AP;




/*
 *  CONNECT DP MASTER CLOCK | SOURCE1 | | FREQ OVER    | <word> ...
 *                          | SOURCE2 | | PERIOD TIMES |                
 *
 *           ... TO IPG | <word> | | NORMAL  | MODE
 *                      | <set>  | | CRYSTAL |
 *                      | <list> |
 */


typedef struct
    {
    WORD    src_list ALIGN_WORD;       /* SOURCE1 or SOURCE2           */
    WORD    scale_option ALIGN_WORD;   /* FREQ_OPTION or PERIOD_OPTION */
    WORD    scale ALIGN_WORD;          /* Scale for OVER or TIMES      */
    WORD    clk_mode ALIGN_WORD;       /* NORMAL_MODE or CRYSTAL_MODE  */
                  /* IPG info comes down as separate opcode */
    } DP_CONNECT_CLK_IPG_AP;



                                       
/*
 *  CONNECT DP MASTER CLOCK | SOURCE1 [, SOURCE2] | ...
 *                          | SOURCE2 [, SOURCE1] |
 *
 *          ... TO VMS BUS
 */


typedef struct
    {
    WORD    src_list ALIGN_WORD;       /* SOURCE1, SOURCE2, or BOTH_SOURCES   */
    } DP_CONNECT_CLK_VMS_AP;




/*
 *  DISCONNECT DP MASTER CLOCK | SOURCE1 [, SOURCE2] | ...
 *                             | SOURCE2 [, SOURCE1] |
 *
 *          ... FROM VMS BUS
 */


typedef struct
    {
    WORD    src_list ALIGN_WORD;       /* SOURCE1, SOURCE2, or BOTH_SOURCES   */
    } DP_DISCONNECT_CLK_VMS_AP;




/*
 *  CONNECT DP MASTER CLOCK TO | INTERNAL REFERENCE     |
 *                             | PM CLOCK GEN REFERENCE |
 */


typedef struct
    {
    WORD    ref_type ALIGN_WORD;       /* INTERNAL_REF or PM_CLK_GEN_REF */
    } DP_CLK_REF_AP;



/*
 *  CONNECT DP MASTER CLOCK | INTERNAL REFERENCE | TO PM LINE <wexpr>
 *                          | DOUBLED REFERENCE  |
 *                          | SOURCE1            |
 *                          | SOURCE2            |                   
 */


typedef struct
    {
    WORD    timing_src ALIGN_WORD;     /* int ref, doubled ref, pts1 div 10 pts2 div 10 */
    WORD    pm_bi_line ALIGN_WORD;     /* pacemaker bi-directional line range: 1-4 */
    } DP_CLK_TO_PM_AP;



/*                         
 *  set dp chan |<word>| marker {<t_list> to <float> [|absolute| ref to ...   
 *              |<set> |                                                      
 *              |<list>|                                                      
 *                                                                            
 *  ...<float> [rising [|absolute| ref to <float> falling ] ] ]}, {[]} ]      
 *             [       [|relative|                        ] ] ]               
 *             [                                            ] ]               
 *             [falling[|absolute| ref to <float> falling ] ] ]}, {[]} ]      
 *             [       [|relative|                        ] ] ]               
 */


typedef struct
    {
    WORD    time_set ALIGN_WORD;
    FLOAT   time ALIGN_WORD;
    WORD    rising_abs_rel ALIGN_WORD;
    FLOAT   rising_ref ALIGN_WORD;
    WORD    falling_abs_rel ALIGN_WORD;
    FLOAT   falling_ref ALIGN_WORD;
    } DP_EDGE_AP;



/*part of dp_quick timing marker action packet structure*/



typedef struct
    {
    WORD    mark_flags ALIGN_WORD;
    FLOAT   tn_value ALIGN_WORD;
    } DP_MARKER_STRUCT;



/*dp quick rail action packet*/



typedef struct
    {
    WORD    flags ALIGN_WORD;
    FLOAT   dvh ALIGN_WORD;
    FLOAT   dvl ALIGN_WORD;
    FLOAT   cvh ALIGN_WORD;
    FLOAT   cvl ALIGN_WORD;
    FLOAT   vref ALIGN_WORD;
    FLOAT   isrc ALIGN_WORD;
    FLOAT   isnk ALIGN_WORD;
    } DP_RAIL_AP;




    /* 
    SR4.4 version of set dp chan <chan_id > marker ... action packet which allows 
    array(s) of marker values when <chan_id> is a list
    */


typedef struct
    {
    WORD                no_of_chans ALIGN_WORD;
    WORD                period ALIGN_WORD;
    DP_MARKER_STRUCT    marker_info ALIGN_WORD;
    } DP_MARKER_ARR_AP;



    /* 
    SR4.4 version of set dp chan <chan_id > <  rail_id> ... action packet which allows 
    array(s) of rails values when <chan_id> is a list
    */



typedef struct
    {
    WORD    no_of_chans ALIGN_WORD;
    WORD    flags ALIGN_WORD;
    FLOAT   dvh ALIGN_WORD;
    FLOAT   dvl ALIGN_WORD;
    FLOAT   cvh ALIGN_WORD;
    FLOAT   cvl ALIGN_WORD;
    FLOAT   vref ALIGN_WORD;
    FLOAT   isrc ALIGN_WORD;
    FLOAT   isnk ALIGN_WORD;
    } DP_RAIL_ARR_AP;



/*
    Used in setting signal guards on hiper card.
*/



typedef struct
    {
    WORD    no_of_chans ALIGN_WORD;
    WORD    flags ALIGN_WORD;
    FLOAT   sgh ALIGN_WORD;
    FLOAT   sgl ALIGN_WORD;
    } DP_SIG_GUARD_AP;




/*
 *  Temporary function packet to setup clock info for the calc. of 
 *  timing edges.   (Only for Jan `89 Synchromaster)
 */


typedef struct
    {
    FLOAT f_tick_rate ALIGN_WORD;   
    WORD  t0_count ALIGN_WORD;
    } DP_EDGE_CLK_AP;



/*                         
 *      SET DP CHAN |<word>| ||DRV_A| <drv_fmt> | [      |DRV_A| <drv_fmt>| ] 
 *                  |<set> | ||DRV_B|           | [      |DRV_B|          | ] 
 *                  |<list>| |                  | [|AND| |                | ] 
 *                           |                  | [| , | |                | ] 
 *                           ||CMP_A| <cmp_fmt> | [      |CMP_A| <cmp_fmt>| ] 
 *                           ||CMP_B|           | [      |CMP_B|          | ] 
 */



typedef struct
    {
    WORD    pin_setup ALIGN_WORD;   
    WORD    fmt_a ALIGN_WORD;   
    WORD    enb_flag_a ALIGN_WORD;   
    WORD    t_list_a ALIGN_WORD;   
    WORD    source_a ALIGN_WORD;   
    WORD    apg_a ALIGN_WORD;   
    WORD    fmt_b ALIGN_WORD;   
    WORD    enb_flag_b ALIGN_WORD;   
    WORD    t_list_b ALIGN_WORD;   
    WORD    source_b ALIGN_WORD;   
    WORD    apg_b ALIGN_WORD;   
    } DP_STATIC_MODE_AP;




/****************** NEW SYNTAX WITH DP_QUICK *************************************/
/*                                                                               :
 *         set dp chan |<set_expr> | static definition to ...                    :
 *                     |<word_expr>|                                             :
 *                     |<list_expr>|                                             :
 *                                                                               :
 *         ... || drv_a | [ format | disabled    | ] | ...                       :
 *             || drv_b |          | rz          |   |                           :
 *             |                   | irz         |   |                           :
 *             |                   | ro          |   |                           :
 *             |                   | iro         |   |                           :
 *             |                   | nrz         |   |                           :
 *             |                   | inrz        |   |                           :
 *             |                   | sbc         |   |                           :
 *             |                   | isbc        |   |                           :
 *             |                   | manchester  |   |                           :
 *             |                   | imanchester |   |                           :
 *             |                   | snrz        |   |                           :
 *             |                   | isnrz       |   |                           :
 *             |                   | pwm         |   |                           :
 *             |                   | ipwm        |   |                           :
 *             |                                     |                           :
 *             || cmp_a | [ format | masked      | ] |                           :
 *             || cmp_b |          | logic       |   |                           :
 *             |                   | logic_float |   |                           : 
 *             |                   | hi[gh]      |   |                           :
 *             |                   | lo[w]       |   |                           :
 *             |                   | data        |   |                           :
 *             |                   | idata       |   |                           :
 *                                                                               :
 *                                                                               :
 *  ... [ |with| [ marker[s] | t1 | [,t...] | enabled |] ...                     :
 *        |,   |             | t2 |         | masked  |                          :
 *                           | t3 |                                              : 
 *                           | t4 |                                              : 
 *                           | t5 |                                              :
 *                           | t6 |                                              :
 *                           | t7 |                                              :
 *                           | t8 |                                              :
 *                                                                               :
 *                                                                               :
 *  ... [ source |      cpm        | ]                                           :
 *               |      dpm        |                                             :
 *               |  lssd | shift   |                                             :
 *               |     serial      |                                             :
 *               | share | share_d |                                             :
 *               |  share_d[d]_da  |                                             :
 *               | share_d[d]_mask |                                             :
 *               |      apg        |    <---- not implemented yet in syntax      :
 *                                                                               :
 */



typedef struct
    {
    WORD    which_ppf ALIGN_WORD;   
    WORD    chip_type ALIGN_WORD;   
    WORD    flags ALIGN_WORD;
    WORD    static_format ALIGN_WORD;   
    WORD    static_marker ALIGN_WORD;   
    WORD    static_source ALIGN_WORD;   
    } DP_STATIC_DEF_AP;



/*                                                                                :
 *                                                                                :
 *                                                                                :
 *     set dp chan |<set_expr> | driver | to static   | hi[gh] | |                :
 *                 |<word_expr>|        |             | lo[w]  | |                :
 *                 |<list_expr>|        |             | on     | |                :
 *                                      |             | off    | |                :
 *                                      |                        |                :
 *                                      |    hi[gh]              |                :
 *                                      |    lo[w]               |                :
 *                                      |    on                  |                :
 *                                      |    off                 |                :
 *                                      |    off_hi[gh]          |                :
 *                                      |    off_lo[w]           |                :
 *                                      |                        |                :
 *                                      | to config[uration]     |                :
 *                                      |                        |                :
 *                                                                                :
 */



typedef struct
    {
    WORD    to_static ALIGN_WORD;   
    WORD    static_flgs ALIGN_WORD;   
    WORD    ppf_cmd ALIGN_WORD;   
    } DP_DRIVER_AP;



/*                                                                                 :
 *                                                                                 :
 *  Set dp chan |<set_expr> | config[uration] to ...                               :
 *              |<word_expr>|                                                      :
 *              |<list_expr>|                                                      :
 *                                                                                 :
 *      [  | drv_a | |   clock     |  format to | no_change |                      :
 *         | drv_b | | xtal clock  |            | clkhi12   |                      :
 *                                              | clkhi34   |                      :
 *                                              | clkhi1234 |                      :
 *                                              | clklo12   |                      :
 *                                              | clklo34   |                      :
 *                                              | clklo1234 |                      :
 *                                                                                 :
 */


typedef struct
    {
    WORD    which_ppf ALIGN_WORD;   
    WORD    chip_type ALIGN_WORD;   
    WORD    clk_format ALIGN_WORD;   
    } DP_CLK_CONFIG_AP;


/*                                                                                 :
 *                                                                                 :
 *  Set dp chan |<set_expr> | config[uration] to ...                               :
 *              |<word_expr>|                                                      :
 *              |<list_expr>|                                                      :
 *                                                                                 :
 *      [| | drv_a | | driver_only | |   [ | two bit | serial| |  ...              :
 *       | | drv_b | | trisateable | |     |         | dpm   | |                   :
 *       |                           |     |   invert_d[ata]   |                   :
 *       | | cmp_a | |    edge     | |     | | invert_da     | |                   :
 *       | | cmp_b | |   window    | |     | | invert_mask   | |                   :
 *                                                                                 :
 *                                                                                 :
 *                                                                                 :
 *      [with | static  | control [ except for | format  | [and ...] ] ] [, ...]   :
 *            | pattern |                      | source  |                         :
 *                                             | markers |                         :
 *                                                                                 :
 */


typedef struct
    {
    WORD    which_ppf ALIGN_WORD;   
    WORD    chip_type ALIGN_WORD;   
    WORD    data_options ALIGN_WORD;   
    WORD    control_opt ALIGN_WORD;   
    } DP_CHAN_CONFIG_AP;



/*                                                                                 :
 *                                                                                 :
 *                                                                                 :
 *         ... [ | tristate_a |    | no_change|                                    :
 *               | tristate_b |    | arz      |                                    :
 *                                 | frz      |                                    :
 *                                 | anrz     |                                    :
 *                                 | anrz4    |                                    :
 *                                 | active_1 |                                    :
 *                                 | active_0 |                                    :
 */



typedef struct
    {
    WORD    which_ppf ALIGN_WORD;   
    WORD    tristate_fmt ALIGN_WORD;   
    } DP_TRISTATE_AP;



/*                                                                              
 *             
 *             
 *     set dp chan |<set_expr> | dut path [ | drv  | calfactors to < float_expr>
 *                 |<word_expr>|            | cmp  |
 *                              
 *                              
 */


typedef struct
    {
    WORD    flag ALIGN_WORD;   
    FLOAT   value ALIGN_WORD;
    } DP_DUT_EXPR_AP;




/*                                                                               
 *             
 *     set dp chan |<list_expr> | dut path [ | drv  | calfactors to < float_array_expr>
 *                                           | cmp  |
 */


typedef struct
    {
    WORD    flag ALIGN_WORD;   
    WORD   count ALIGN_WORD;
    } DP_DUT_ARRAY_AP;




/************************** ABOVE ADDED WITH DP_QUICK ***************************/

/*                                                                            
 *      set dp chan |<word>| mode to [|  muxed|] [load <l_arg>] ...            :
 *                  |<set> |          |unmuxed|                                :
 *                  |<list>|                                                   :
 *                                                                             :
 *       ... {[       ||DRV_A| [|tristate <t_arg>            |] |]}   { }      :
 *            [       ||DRV_B|  |static format [xtal] <s_arg>|  |]             :
 *            [       |         |driver <d_arg>              |  |]             :        
 *            [ |and| |                                         |]             :
 *            [ | , | ||CMP_A| [|edge   |] [no_fail]            |]             :
 *            [       ||CMP_B|  |window |                       |]             :
 *            [       |         |doublet|                       |]             :
 *
 */



typedef struct
    {
    WORD    ppf ALIGN_WORD;
    WORD    fmt ALIGN_WORD;
    WORD    arg ALIGN_WORD;
    } DP_SET_MODE_AP;



/*--------------------------------------------------------------*/

/*-------------------------------------------------------*/
/*------------------ CHAN RAILS STRUCTURES --------------*/
/*-------------------------------------------------------*/

/*-------------------------------------------------------*
 *                                                       *
 *      . . .  | dvh | to <float> . . .                  *
 *             | dvl |                                   *
 *                                                       * 
 *-------------------------------------------------------*/



typedef struct
    {          
    WORD    which_drv ALIGN_WORD;
    FLOAT   dvh ALIGN_WORD;
    FLOAT   dvl ALIGN_WORD;
    } DP_DRV_RAIL_AP;



/*-------------------------------------------------------*
 *                                                       *
 *      . . .  | cvh  | to <float> . . .                 *
 *             | cvl  |                                  *
 *             | vref |                                  *
 *                                                       * 
 *-------------------------------------------------------*/



typedef struct
    {                   
    WORD    which_cmp ALIGN_WORD;
    FLOAT   cvh ALIGN_WORD;
    FLOAT   cvl ALIGN_WORD;
    FLOAT   vref ALIGN_WORD;
    } DP_CMP_RAIL_AP;



/*-------------------------------------------------------*
 *                                                       *
 *      . . .  isnk to <float> . . .                     *
 *                                                       * 
 *-------------------------------------------------------*/



typedef struct
    {
    FLOAT   isnk ALIGN_WORD;
    } DP_ISNK_RAIL_AP;



/*-------------------------------------------------------*
 *                                                       *
 *      . . .  isrc to <float> . . .                     *
 *                                                       * 
 *-------------------------------------------------------*/



typedef struct
    {
    FLOAT   isrc ALIGN_WORD;
    } DP_ISRC_RAIL_AP;



/*-------------------------------------------------------*/
/*---------------- CHANNEL INFO PACKET STRUCTURES -------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    device_type ALIGN_WORD;
    WORD    member_id ALIGN_WORD;
    } DP_WORD_CHAN_ID;





typedef struct 
    {
    WORD    device_type ALIGN_WORD;
    WORD    set_size ALIGN_WORD;
    WORD    masks[DP_MAX_SET_WORDS] ALIGN_WORD;
    } DP_SET_CHAN_ID;



/* The structure below replaces DP_SET_CHAN_ID.  It was 
   needed when the pin-card id information went from 1 bit
   per channel to 2 bits per channel.
*/

#define DP_MAX_SET_WORDS_2BIT ((DP_MAX_CHAN * 2) + 15)/16



typedef struct 
    {
    WORD    device_type ALIGN_WORD;
    WORD    set_size ALIGN_WORD;
    WORD    masks[DP_MAX_SET_WORDS_2BIT] ALIGN_WORD;
    } DP_CHAN_ID_2BIT;





typedef struct {
    WORD    set_size ALIGN_WORD;
    WORD    masks[DP_MAX_SET_WORDS] ALIGN_WORD;
    } LCL_SET;





typedef struct
    {
    WORD    device_type ALIGN_WORD;
    WORD   *null ALIGN_WORD;
    } DP_VD_LIST_ID;





typedef struct
    {
    WORD    device_type ALIGN_WORD;
    WORD    list_size ALIGN_WORD;
    WORD    list_members[DP_MAX_CHAN] ALIGN_WORD;
    } DP_C_LIST_ID;




/*-------------------------------------------------------*/
/*---------- TARGET ADDRESS SETUP PACKETS ---------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    counter_act ALIGN_WORD;
    LWORD   address ALIGN_WORD;
    } DP_ADDRESS_FP;



/*-------------------------------------------------------*/
/*---------- PRIMITIVE TRANSFER PACKET STRUCTURE --------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    shft_reg ALIGN_WORD;
    WORD    shft_direction ALIGN_WORD;
    WORD    packed_val ALIGN_WORD;
    WORD    mem_width ALIGN_WORD;
    WORD    data_width ALIGN_WORD;
    WORD    block_flag ALIGN_WORD;
    WORD    for_count ALIGN_WORD;
    WORD    data_ptr ALIGN_WORD;
    } DP_PRIM_SET_FP;





typedef struct
    {
    WORD    shft_reg ALIGN_WORD;
    WORD    shft_direction ALIGN_WORD;
    WORD    packed_val ALIGN_WORD;
    WORD    mem_width ALIGN_WORD;
    WORD    data_width ALIGN_WORD;
    WORD    for_count ALIGN_WORD;
    WORD    data_ptr ALIGN_WORD;
    } DP_PRIM_READ_FP;



/*-------------------------------------------------------*/
/*---------------- CPM LOAD DATA STRUCTURES -------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    n_pins ALIGN_WORD;
    WORD    n_vectors ALIGN_WORD;
    WORD    dpr_address ALIGN_WORD;
    } DP_CPM_WORD_STRCT;





typedef struct
    {
    WORD    n_words ALIGN_WORD;
    WORD    n_rem_bits ALIGN_WORD;
    WORD    n_vectors ALIGN_WORD;
    WORD    dpr_address ALIGN_WORD;
    } DP_CPM_MWORD_STRCT;



/*-------------------------------------------------------*/
/*------- HARDWARE CHANNEL INFORMATION STRUCTURES -------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    dac_adr ALIGN_WORD;
    WORD    dac_data ALIGN_WORD;
    } DP_DAC_WRITE_FP;



/*-------------------------------------------------------*/
/*------- HARDWARE CHANNEL INFORMATION STRUCTURES -------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    num_ipg ALIGN_WORD;
    WORD    identifiers[DP_MAX_IPG] ALIGN_WORD;
    } DP_IPG_CHAN_INFO;





typedef struct
    {
    WORD    num_chan ALIGN_WORD;
    WORD    identifiers[DP_MAX_CHAN] ALIGN_WORD;
    } DP_DF4_CHAN_INFO;





typedef struct
    {
    WORD    num_dsp ALIGN_WORD;
    WORD    identifiers[DSP_MAX_PIN] ALIGN_WORD;
    } DP_DSP_CHAN_INFO;




/*-------------------------------------------------------*/
/*--------------- LEARN READ STRUCTURE ------------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    chan_id ALIGN_WORD;     /* Learn memory channel id               */
    WORD    n_points ALIGN_WORD;    /* Number of learn memory points to read */
    WORD    address ALIGN_WORD;     /* Learn memory address to be read       */
    WORD    data_ptr ALIGN_WORD;    /* DPR pointer for the return location   */
    } DP_LEARN_READ_FP;



/*-------------------------------------------------------*/
/*----------- START PULSE COUNTER STRUCTURE -------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    cnt_type ALIGN_WORD;    /* Counter type - lword, float or forever */
    union
        {
        LWORD   count ALIGN_WORD;
        FLOAT   period ALIGN_WORD;
        }time ALIGN_WORD;

    } DP_START_PULSE_FP;


/*-------------------------------------------------------*/
/*--------------- LOAD DSP WAVEFORM MEMORY --------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    data_type ALIGN_WORD;   /* Determine the type of data transfer   */
    WORD    flag_ac ALIGN_WORD;     /* Flag to incicate stop adr or count    */
    WORD    mem_adr ALIGN_WORD;     /* Start address in memory to be loaded  */
    union 
        {    
        LWORD   count ALIGN_WORD;      /* Count of the data items to be loaded  */
        LWORD   addr ALIGN_WORD;       /* Stop address in memory                */
        WORD    bnk_cnt[2] ALIGN_WORD; /* Counts for each bank of memory        */
        } stop ALIGN_WORD;

    WORD    data_ptr ALIGN_WORD;       /* Source data pointer                   */
    } DP_DSP_MEM_TRANS_FP ;


/*-------------------------------------------------------*/
/*----------- SET DSP WAVEFORM CONTROL MEMORY -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    flag_ac ALIGN_WORD;     /* Flag to incicate stop adr or count    */
    WORD    mem_adr ALIGN_WORD;     /* Start address in memory to be loaded  */
    union 
        {    
        LWORD   count ALIGN_WORD;      /* Count of the data items to be loaded  */
        LWORD   addr ALIGN_WORD;       /* Stop address in memory                */
        WORD    bnk_cnt[2] ALIGN_WORD; /* Counts for each bank of memory        */
        } stop ALIGN_WORD;

    WORD    incr_by ALIGN_WORD;        /* Increment value for the memory addr   */
    WORD    ctrl_val ALIGN_WORD;       /* Source data pointer                   */
    } DP_DSP_SET_CTRL_FP;


/*-------------------------------------------------------*/
/*--------------- READ DSP LEARN MEMORY -----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    flag_ac ALIGN_WORD;     /* Flag to incicate stop adr or count    */
    WORD    mem_adr ALIGN_WORD;     /* Start address in memory to be loaded  */
    union 
        {    
        LWORD   count ALIGN_WORD;      /* Count of the data items to be loaded  */
        LWORD   addr ALIGN_WORD;       /* Stop address in memory                */
        WORD    bnk_cnt[2] ALIGN_WORD; /* Counts for each bank of memory        */
        } stop ALIGN_WORD;

    WORD    data_ptr ALIGN_WORD;       /* Source data pointer                   */
    } DP_DSP_LRN_MEM_READ_FP;


/*-------------------------------------------------------*/
/*--------------- DSP CPM LOAD STRUCTURE ----------------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    n_vectors ALIGN_WORD;   /* Number of CPM vectors to transferd    */
    WORD    pointer ALIGN_WORD;     /* DPR pointer for the pattern location  */
    } DSP_CPM_TRANS;



/*-------------------------------------------------------*/
/*----------- SET DSP WAVEFORM CONTROL MEMORY -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    mem_type ALIGN_WORD;    /* Flag to incicate control type to be cleared */
    WORD    flag_ac ALIGN_WORD;     /* Flag to incicate stop adr or count    */
    WORD    mem_adr ALIGN_WORD;     /* Start address in memory to be loaded  */
    union 
        {    
        LWORD   count ALIGN_WORD;      /* Count of the data items to be loaded  */
        LWORD   addr ALIGN_WORD;       /* Stop address in memory                */
        WORD    bnk_cnt[2] ALIGN_WORD; /* Counts for each bank of memory        */
        } stop ALIGN_WORD;

    } DP_DSP_CTRL_CLR_FP;



/*-------------------------------------------------------*/
/*----------- SET DSP WAVEFORM CONTROL MEMORY -----------*/
/*-------------------------------------------------------*/



typedef struct
    {
    WORD    block_size ALIGN_WORD;
    OLD_BOOL    end_block ALIGN_WORD;
    WORD    data[1024] ALIGN_WORD;
    } DMA_TRANS;



/*-------------------------------------------------------------------------
 *      DP_LOAD_FAST_ARRAY_AP                                                                   
 *
 *      Syntax: LOAD DP FAST SEQUENCER AT ADR <l_addr> ...                   
 *                 ... FOR <w_expr> INSTRUCTIONS WITH <w_array>              
 *                         
 *-------------------------------------------------------------------------
 */



typedef struct                                                  
    {
    LWORD   start_adr ALIGN_WORD;
    WORD    num_instr ALIGN_WORD;
    } DP_LOAD_FAST_ARRAY_AP;


 
/*-------------------------------------------------------------------------------
 *      DP_START_IPG_CPM
 *
 *  Syntax: start dp ipg <word> at cpm adr <word> [, ipg <word> at cpm adr <word>
 *
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD start_2_ipgs ALIGN_WORD;
    WORD ipg_a ALIGN_WORD;
    WORD addr_a ALIGN_WORD;
    WORD ipg_b ALIGN_WORD;
    WORD addr_b ALIGN_WORD;
    } DP_IPG_START_AP;




/*-------------------------------------------------------------------------------
 *      DP_CHAN_PV_RESIDUE
 *
 *  syntax:     read dp chan | word |   | marker | | t1 | | value | into float 
 *                           | set  |              | .. | | error |            
 *                                                 | t8 |                      
 *  read dp chan | list |   | marker | | t1 | | value | into float_array       
 *
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD marker ALIGN_WORD;
    WORD count ALIGN_WORD;
    WORD data_ptr ALIGN_WORD;
    } DP_PV_RESIDUE_AP;




/*-------------------------------------------------------------------------------
 *      DP_CHAN_LCM_READ, DP_CHAN_LCM_WRITE
 *                                                                      
 *  syntax:     set dp chan | <word> | calfactor <wexpr> to <wexpr>     
 *                          | <set>  |                                  
 *                                                                      
 *              set dp chan | <list> | calfactor <wexpr> to <w_array>   
 *                                                                      
 *              read dp chan | <word> | calfactor <wexpr> into <word>
 *                           | <set>  |                               
 *                                                          
 *              read dp chan | <list> | calfactor <wexpr> into <w_array>
 *
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD lcm_adr ALIGN_WORD;
    WORD data_cnt ALIGN_WORD;
    WORD list_flag ALIGN_WORD;
    WORD data_ref ALIGN_WORD;
    } DP_CHAN_LCM_AP;




/*-------------------------------------------------------------------------------
 *           DP_CHAN_RD_QFAILS                                                          
 *  syntax: 
 *
 *      read dp chan <chan_id> failures [on [| cmp_a |] [| high |] comparators] ...
 *                                           | cmp_b |   | low  |               
 *
 *                          ... into | boolean | 
 *                                   |   set   |
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD options ALIGN_WORD;
    WORD data_typ ALIGN_WORD;
    WORD max_chan ALIGN_WORD;
    WORD ans_area ALIGN_WORD;
    } DP_CHAN_RD_FAILS_AP;




/*-------------------------------------------------------------------------------
 *           DP_CHAN_RD_FAIL_CHAN_SGL                                                          
 *  syntax: 
 *
 *       read dp failing chans into <set_var> [,cpa into <int>] [,dpa into <int>] ....
 *       
 *               [, cycle into <int>] [on chan <chan_id>]
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD ipg ALIGN_WORD;
    WORD crate_mask ALIGN_WORD;
    WORD options ALIGN_WORD;      /* options  (16#02XX == cmp_a, 16#100 == cmp_b, 2 == hi_fail, 1 ==lo_fail) */
    WORD data_typ ALIGN_WORD;     /* data type (0 == OLD_BOOL, 1 == SET, 2 == list) */
    WORD max_chan ALIGN_WORD;
    WORD ans_area ALIGN_WORD;
    } DP_CHAN_RD_1ST_FAILS_AP;




/*-------------------------------------------------------------------------------
 *           DP_CHAN_SPG_CONNECT                                                          
 *  syntax: 
 *       T.B.D.
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD    connect_info ALIGN_WORD;
    WORD    spg_chan ALIGN_WORD;
    } DP_CHAN_SPG_CONNECT_AP;



/*-------------------------------------------------------------------------------
 *           DP_HSC_SET_REG_AP                                                          
 *  syntax: 
 *
 *      set dp chan |<word>| hsc reg <word> to <word>
 *                  |<set> |
 *                  |<list>|
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD reg_adr ALIGN_WORD;
    WORD data ALIGN_WORD;
    } DP_HSC_SET_REG_AP;



/*-------------------------------------------------------------------------------
 *           DP_HSC_CONFIG_AP                                                          
 *  syntax: 
 *
 *  set dp chan |<word>| hsc config[uration] to { | format | clkhi | | } [,{}] :
 *              |<set> |                          |        | clklo | |         :
 *              |<list>|                          | unmuxed          |         :
 *                                                | muxed_up         |         :
 *                                                | muxed_down       |         :
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD flags ALIGN_WORD;
    WORD format ALIGN_WORD;
    WORD mux_mode ALIGN_WORD;
    WORD block_addr ALIGN_WORD;
    WORD block_size ALIGN_WORD;
    } DP_HSC_CONFIG_AP;


  /* The original must remain 
     new function packets may contain the record_type etc
     if record_type == 1, EOAP
     if record_type == 0 or 2, get the text string
*/


typedef struct
    {
    WORD flags ALIGN_WORD;
    WORD format ALIGN_WORD;
    WORD mux_mode ALIGN_WORD;
    WORD block_addr ALIGN_WORD;
    WORD block_size ALIGN_WORD;

    WORD record_type ALIGN_WORD;
    TEXT str_len1 ALIGN_BYTE;
    TEXT str_len2 ALIGN_BYTE;
      /*    TEXT record_label[32] ALIGN_BYTE; MAYBE, MAYBE NOT */
    } DP_HSC_CONFIG_WREC_TYPE_AP;



/*-------------------------------------------------------------------------------
 *           DP_HSC_SCALER_AP                                                          
 *  syntax: 
 *
 *  set dp chan |<word>| hsc rate scaler to <word> [extended]                  :
 *              |<set> |                                                       :
 *              |<list>|                                                       :
 *                                                                             :
 *                                                                             :
 *          
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD scaler ALIGN_WORD;
    WORD max_scaler ALIGN_WORD;
    } DP_HSC_SCALER_AP;




/*------------------------------------------------------------------------------
 *           DP_SSDP_REC_LOAD_AP                                               :
 *  syntax:                                                                    :
 *                                                                             :
 * load dp chan |<word>| ssd record memory at ...                              :
 *              |<set> |                                                       :
 *              |<list>|                                                       :
 *                                                                             :
 *      ... | <label> [with offset <word>] [for <word> ipg vectors] | ...      :
 *          |adr <lword> [with offset <word>] for <word> ipg vectors|          :
 *                                                                             :
 *          ... with <warray> [modulo <integer>]                               :
 *                                                                             :
 *------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD    hi_address ALIGN_WORD;
    WORD    address ALIGN_WORD;
    WORD    offset ALIGN_WORD;
    WORD    hi_length ALIGN_WORD;
    WORD    length ALIGN_WORD;
    union 
        {    
        LCOUNT   i ALIGN_WORD;
        COUNT    s[2] ALIGN_WORD;
        } modulo ALIGN_WORD;

    WORD    load_type ALIGN_WORD;
    WORD    shift_count ALIGN_WORD;
    LWORD   array_size ALIGN_WORD;
    } DP_SSDP_REC_LOAD_AP;



/*------------------------------------------------------------------------------
 *           DP_SSDP_REC_READ_AP                                               :
 *  syntax:                                                                    :
 *                                                                             :
 * read dp chan |<word>| ssd record memory from ...                            :
 *              |<set> |                                                       :
 *              |<list>|                                                       :
 *                                                                             :
 *      ... | <label> [with offset <word>] [for <word> ipg vectors] | ...      :
 *          |adr <lword> [with offset <word>] for <word> ipg vectors|          :
 *                                                                             :
 *          ... ||cvl| data into <warray>       | ...                          :
 *              ||cvh|                          |                              :
 *              |compare data into |<lwarray>  ||                              :
 *                                 |<int_array>|                               :
 *                                                                             :
 *              ... [modulo <integer>] [overflow into <bool_var]               :
 *                                                                             :
 *--------------------------------------------------------------------------------
 */


typedef struct
    {
    WORD    hi_address ALIGN_WORD;
    WORD    address ALIGN_WORD;
    WORD    offset ALIGN_WORD;
    WORD    hi_length ALIGN_WORD;
    WORD    length ALIGN_WORD;
    union 
        {    
        LCOUNT   i ALIGN_WORD;
        COUNT    s[2] ALIGN_WORD;
        } modulo ALIGN_WORD;

    WORD    read_type ALIGN_WORD;
    WORD    overflow_flag ALIGN_WORD;
    WORD    shift_count ALIGN_WORD;
    LWORD   array_size ALIGN_WORD;
    } DP_SSDP_REC_READ_AP;




typedef struct
    {
    WORD    hi_address ALIGN_WORD;
    WORD    address ALIGN_WORD;
    WORD    offset ALIGN_WORD;
    WORD    hi_length ALIGN_WORD;
    WORD    length ALIGN_WORD;
    union 
        {    
        LCOUNT   i ALIGN_WORD;
        COUNT    s[2] ALIGN_WORD;
        } modulo ALIGN_WORD;

    WORD    read_type ALIGN_WORD;
    WORD    overflow_flag ALIGN_WORD;
    WORD    shift_count ALIGN_WORD;
    LWORD   array_size ALIGN_WORD;

    union 
        {    
        LCOUNT   i ALIGN_WORD;
        COUNT    s[2] ALIGN_WORD;
        } packed_size ALIGN_WORD;

    } DP_SSDP_REC_READ_PACKED_AP;


/*-------------------------------------------------------*/
/*----------- SET HIPER PIN COMPARATOR MUXES  -----------*/
/*-------------------------------------------------------*/


typedef struct
    {
    WORD    device_type ALIGN_WORD;
    WORD    member_id ALIGN_WORD;
    WORD    hi_lo_mux ALIGN_WORD; 
    } DP_HIPER_CMP_MUX;



#ifdef _LTX_CXX
    }
#endif

#endif /* DP_AP_STRUCT_H  */

