/*******************************************************************************
 *
 *             Copyright 1988, LTX Corporation, Westwood, MA
 *
 *  dp_ap_const.h  -- This header file contains the constants of the digital
 *                     pin drivers function packets.
 *
 *  Revision History (Most Recent First):  
 *
 *      rtp     97-01-15    HSDP added HIPER_SSD_AP_ENABLE
 *                                     DP_CLK_AWS_MUL_DIV
 *      rtp     94-Apr-15   Change fault for not in correct mode to optional
 *                          ', logging error into <bool>' in instruction for digital dlog.
 *      Ken     94-Apr-11   Added RD_FAIL_...
 *      Dan     03-Dec-93   Modified some SSD_CONFIG?* constants to use the stop_bit (BIT7).
 *                          Doing it now avoids recompiling in the future. (spr 4793)
 *      JEC     18-Nov-93   SPR 4295 (2nd try) added new constants for faults.
 *      Dan     08-Sep-93   Modified SSD_COMPARE_MASK to mask out the register address.
 *      JEC     08-Aug-93   Added constants for hiper pin signal guards, changed DP_RAILS_NUM_OPT
 *                          from 7 to 9.
 *      Dan     04-May-93   Added SSD_COMPARE_MASK to help determine when a comparator is defined.
 *      RTP     93-Apr-23   Added DP_CLK_VMS320_SCALER for VMS320
 *      Dan     11-Feb-93   Changed the DP_HSC_EXTENDED_SCALER from 64 to 32 in order to 
 *                          maintain back-compatability on the SSD hardware. (SPR 3841)
 *      Dan     22-Jan-93   Added AP constants for the SSD config statement.
 *      Dan     07-Jan-93   Added AP constants SSD_AP_FLAG for the SSD.
 *      RTP     92-Jul-23   Added DP_PRE_I_DATA, DP_PRE_I_DATA_CONTROL, DP_PRE_I_DATA_CLEAR_C, DP_DSP_I_PATTERN
 *      RTP     92-Aug-27   Changed DP_RAW_DATA and DP_RAW_DATA_CONTROL to force a fault
 *                          if old syntax without max operator is used
 *      Dan     30-Mar-92   Added AP constants HSC_NORM_SCALER & HSC_EXTENDED_SCALER for the HSC.
 *      Dan     16-Mar-92   Added AP constants for the High Speed Clock (HSC)
 *      SKIP    12-Dec-91   Changed name of DSP_DATA to DP_DSP_DATA to avoid conflict
 *                          with the declaration in dsp_msg.h ANSI TASK FORCE
 *      SKIP    08-Dec-91   ANSI TASK FORCE Changed definition of DP_818_NO from NULL
 *                          to NO. ltx_std.h defines NULL as ((void*0) for Microtek
 *                          and this is not compatible with numeric types.
 *      SKIP    08-Dec-91   ANSI TASK FORCE Removed EYM's commented DP_CLK_SOURCE1
 *                          and DP_CLK_SOURCE2. It contained an embedded comment
 *                          start character pair causing the Microtek compiler to
 *                          not generated an object file.
 *                          EYM's comment around DP_CLK_S
 *      RTP     07-Oct-91   Added SINGLE_VALUE, MAG_SPECTRUM, and SPECTRUM
 *      SKIP    09-May-91   Changed the values of DP_DVL_REG,DP_DHV_REG, DP_CVL_REG,
 *                          DP_IRSC_REG,DP_ISNK_REG, and DP_VREF_REG from number from 0 to
 *                          6 to their hardware register address values.
 *      Dan     05-May-91   Added constants for formatter connection syntax to SPG
 *      RTP     (!-APR-15   Changed token for reading list to not be 1
 *      Dan     03-Apr-91   Added DP_SPG_SET_SIZE
 *      EYM     20-Feb-91   Modified for ansi c and c++
 *      EYM     06_Dec-90   Deleted redefinition of DP_CLK_SOURCE1 and DP_CLK_SOURCE2
 *     wendy    15-Jan-91   Added dut path calfactor flag constants 
 *     Izzy     17-Mar-91   Changed defs of static c_fmt to be 4 bit format codes.
 *     Izzy     15-Mar-91   Change DP_PPF_A/B to be 0x1201/0x1102 repectively.
 *     wendy    06-Mar-91   Changed DP_STATIC_MODE_SRC_SHIFT    .. to        0x4
 *                                  DP_STATIC_MODE_SRC_SHARE    .. to        0x6
 *                          and added  DP_STATIC_MODE_SRC_SH_D_DA          0x7
 *                                     DP_STATIC_MODE_SRC_SH_D_MASK        0x7
 *     wendy    15-Feb-91   Added defines for new syntax using the DP_QUICK driver
 *                          see the *** ADDED WITH DP_QUICK DRIVER *****
 *                          section
 *     wendy    15-Jan-91   Swapped bit order of DP_RAILS_ISRC and DP_RAILS_ISNK
 *                          to match DP_QUICK function packet
 *     wendy    15-Jan-91   Added DP_PERIOD_DEFAULT 
 *      RTP     90-Nov-30   Added DP_PRE_DATA_CLEAR_C
 *      Ken     24-Oct-90   Added DP_DSP_RD_LIST_W_BOOL, and DP_DSP_RD_BOOL
 *      Ken     17-Oct-90   Added DP_DSP_RD_PROC... constants
 *      SKIP    06-Jun-90   Added DP_CLK_INTERNAL_REF, DP_CLK_DOUBLED_REF,
 *                              DP_CLK_SOURCE1 and DP_CLK_SOURCE2
 *      Ross    12-Jan-90   Moved DP_CPA and DP_WCA to dp_ap_ipg_const.h and renamed with _LOG extension
 *      ALEX    08-Jan-90   Reversed the values of DP_ISRC_REG and DP_ISNK_REG
 *                              to agree with those in "dp_chan_registers.h".
 *      ALEX    04-Jan-90   Added DP_UNLD_ALL_PTTRNS.
 *      JEZ     13-Dec-89   Made  DP_SET_MODE_... dependent on include/dp_chan_registers.h
 *  ALEX & JEZ  10-Nov-89   Added DP_SET_MODE_DRV_ON_OPT_MRK.
 *  	Ken     18-Oct-89   Added DSP_VAR_DATA to indicate variable action packet data
 *      DST     24-JUL-89   Changed DP_VMS20_BD from 8 to 6 (same as DP_DSP_BD)
 *      DST     06-Jun-89   Cleaned up Master Clock related definitions
 *      SMH     12-MAR-89   Added DSP filter defines
 *  	JEZ     18-Oct-88   Created from dp_clk.h and dp_options.h
 *
 *
 *  Depends on  "include/dp_chan_registers.h"
 *              "include/util.h" or "include/tm_util.h"
 *******************************************************************************
 */


#ifndef DP_AP_CONST_H
#define DP_AP_CONST_H

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


/* start dp ipg n at cpm adr <>[, ipg n at cpm adr <>] */

#define DP_IPG_ONE          BIT0
#define DP_IPG_TWO          BIT1

#define ONE                 1
#define TWO                 2


#define DP_IPG_SET_SIZE     2
#define DP_CLK_SET_SIZE     2
#define DP_SPG_SET_SIZE     4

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
#define DP_MARKER_ABS       BIT0
#define DP_MARKER_REL       BIT1
#define DP_MARKER_NO_DIR    BIT2    /* no 'rising' or 'falling' option flag */

#define DP_MARKER_T1        BIT0
#define DP_MARKER_T2        BIT1
#define DP_MARKER_T3        BIT2
#define DP_MARKER_T4        BIT3
#define DP_MARKER_T5        BIT4
#define DP_MARKER_T6        BIT5
#define DP_MARKER_T7        BIT6
#define DP_MARKER_T8        BIT7 

#define DP_MARKER_T_NUM     8

#define DP_MARKER_TMASK (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6 | BIT7)

#define DP_PERIOD_DEFAULT 1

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
 */

#define DP_DRV_A            BIT0
#define DP_CMP_A            BIT1 
#define DP_SIDE_A_MASK      (DP_DRV_A | DP_CMP_A)

#define DP_DRV_B            BIT2
#define DP_CMP_B            BIT3 
#define DP_SIDE_B_MASK      (DP_DRV_B | DP_CMP_B)

#define DP_DRV_MASK         (DP_DRV_A | DP_DRV_B)
#define DP_CMP_MASK         (DP_CMP_A | DP_CMP_B)

/* fmt */
#define DP_SET_MODE_TRISTATE                0
#define DP_SET_MODE_DRIVER                  1
#define DP_SET_MODE_STATIC_FORMAT           2
#define DP_SET_MODE_EDGE                    3
#define DP_SET_MODE_WINDOW                  4
#define DP_SET_MODE_DOUBLET                 5
#define DP_SET_MODE_NC                      6

/************** Added with DP_QUICK driver *********************/
/* muxed options */
#define UNMUXED                             0x0
#define MUXED_DOWN                          0xd2
#define MUXED_UP                            0x2d
#define DRV_A_DOWN_MUXED                    0x82
#define CMP_A_DOWN_MUXED                    0x90
#define DRV_A_MUXED_UP                      0x28
#define CMP_A_MUXED_UP                      0x09
#define DRV_B_DOWN_MUXED                    0x42
#define CMP_B_DOWN_MUXED                    0x50
#define DRV_B_MUXED_UP                      0x24
#define CMP_B_MUXED_UP                      0x05
#define ECL_INTERFACE                       0x33

/* which_ppf */
#define DP_PPF_A                         0x1201
#define DP_PPF_B                         0x1102

/* chip_type */
#define DP_EDGE_COMPARE_MODE                0x0
#define DP_CMP_MODE                         0x0
#define DP_WINDOW_COMPARE_MODE              0x1
#define DP_DOUBLET_COMPARE_MODE             0x2 /**not supported**/
#define DP_TRISTATEABLE_MODE                0x8
#define DP_DRV_MODE                         0x8
#define DP_FOUR_MARKER_MODE                 0xA
#define DP_CLOCK                            0xC
#define DP_XTAL_CLOCK                       0xD

/* data-pre-processing options */
#define TWO_BIT_DPM                         BIT0
#define TWO_BIT_SERIAL                      BIT1 
#define MASK_OR_TRI_INVERT                  BIT2
#define INVERT_DATA                         BIT3

/* control options */                          
#define PATTERN_CONTR                       0x0
#define EXCEPT_FORMAT                       0x1
#define EXCEPT_MARKERS                      0x2
#define EXCEPT_SOURCE                       0x8
#define STATIC_CONTR                        0xb

/*static flags*/
#define STATIC_SOURCE                       BIT0
#define STATIC_MARKERS                      BIT1
#define STATIC_FORMAT                       BIT2
                        
/* tristate formats */
#define DP_TRISTATE_ANRZ4                   0x0
#define DP_TRISTATE_ANRZ                    0x1
#define DP_TRISTATE_ARZ                     0x2
#define DP_TRISTATE_FRZ                     0x3
#define DP_TRISTATE_ZERO_ACTIVE             0x4
#define DP_TRISTATE_ONE_ACTIVE              0x5
#define DP_TRISTATE_NOCHANGE                0x6

/* clock formats */
#define DP_CLK_NOCHANGE                     0x0
#define DP_CLK_CLKHI12                      0x2
#define DP_CLK_CLKLO12                      0x3
#define DP_CLK_CLKHI34                      0x4
#define DP_CLK_CLKLO34                      0x5
#define DP_CLK_CLKHI1234                    0x6
#define DP_CLK_CLKLO1234                    0x7


#define DP_STAT_FLAG_HILO                   0x3
#define DP_STAT_FLAG_ONOFF                  0x2
#define DP_STAT_FLAG_NO                     0x0


/** MARKER VALUES ARE ARRANGED THE WAY THAT THEY WILL  **/
/**  BE STORED IN GATE 22 **/

#define DP_T1_MARKER        BIT3
#define DP_T2_MARKER        BIT2
#define DP_T3_MARKER        BIT1
#define DP_T4_MARKER        BIT0
#define DP_T5_MARKER        BIT3
#define DP_T6_MARKER        BIT2
#define DP_T7_MARKER        BIT1
#define DP_T8_MARKER        BIT0 
                                                                   
#define DP_DUT_LIST         BIT0 
#define DP_DUT_DRV          BIT1 
#define DP_DUT_CMP          BIT2 

#define DP_DUT_BOTH        ( BIT1 | BIT2)

/***************************************************************/

/* t_arg */
#define DP_SET_MODE_TRI_NRZ4                GATE22_LMN_DRVNRZ4 
#define DP_SET_MODE_TRI_NRZ                 GATE22_LMN_DRVNRZ34 
#define DP_SET_MODE_TRI_ARZ                 GATE22_LMN_ARZ34
#define DP_SET_MODE_TRI_FRZ                 GATE22_LMN_FRZ34
#define DP_SET_MODE_TRI_ACTIVE_ZERO         GATE22_LMN_ACTIVE_ZERO34
#define DP_SET_MODE_TRI_ACTIVE_ONE          GATE22_LMN_ACTIVE_ONE34

/* d_arg */
#define DP_SET_MODE_DRV_ON                  GATE22_LMN_ON  
#define DP_SET_MODE_DRV_OFF                 GATE22_LMN_OFF 
#define DP_SET_MODE_DRV_ON_OPT_MRK          GATE22_LMN_ON_OPT_MRK

/* s_arg */
#define DP_SET_MODE_STATIC_FMT_HIGH         GATE22_VWXY_HIGH       
#define DP_SET_MODE_STATIC_FMT_LOW          GATE22_VWXY_LOW        
#define DP_SET_MODE_STATIC_FMT_CLKHI12      GATE22_VWXY_CLKHI12    
#define DP_SET_MODE_STATIC_FMT_CLKLO12      GATE22_VWXY_CLKLO12    
#define DP_SET_MODE_STATIC_FMT_CLKHI34      GATE22_VWXY_CLKHI34    
#define DP_SET_MODE_STATIC_FMT_CLKLO34      GATE22_VWXY_CLKLO34    
#define DP_SET_MODE_STATIC_FMT_CLKHI1234    GATE22_VWXY_CLKHI1234  
#define DP_SET_MODE_STATIC_FMT_CLKLO1234    GATE22_VWXY_CLKLO1234  
#define DP_SET_MODE_STATIC_FMT_XTAL_BIT     BIT15

#define DP_SET_MODE_NO_FAIL                 8
#define DP_SET_MODE_DONT_CARE               0

/* l_arg */
#define DP_SET_MODE_LOAD_ON                 TH_REG_ON    
#define DP_SET_MODE_LOAD_OFF                TH_REG_OFF  
#define DP_SET_MODE_LOAD_NORM               TH_REG_NORM  
#define DP_SET_MODE_LOAD_TERM_LO            TH_REG_TERM_LO   
#define DP_SET_MODE_LOAD_TERM_HI            TH_REG_TERM_HI  
#define DP_SET_MODE_LOAD_NC                 0xFFFF
                                 
/*                                                                             
 *      SET DP CHAN |<word>| ||DRV_A| <drv_fmt> | [      |DRV_A| <drv_fmt>| ]  
 *                  |<set> | ||DRV_B|           | [      |DRV_B|          | ]  
 *                  |<list>| |                  | [|AND| |                | ]  
 *                           |                  | [| , | |                | ]  
 *                           ||CMP_A| <cmp_fmt> | [      |CMP_A| <cmp_fmt>| ]  
 *                           ||CMP_B|           | [      |CMP_B|          | ]  
 */
/* pin setup */
#define DP_STATIC_MODE_DX                   (BIT8)
#define DP_STATIC_MODE_CX                   (BIT9)
#define DP_STATIC_MODE_XD                   (BIT0)
#define DP_STATIC_MODE_XC                   (BIT1)
#define DP_STATIC_MODE_DD                   (DP_STATIC_MODE_DX | DP_STATIC_MODE_XD)
#define DP_STATIC_MODE_CC                   (DP_STATIC_MODE_CX | DP_STATIC_MODE_XC)
#define DP_STATIC_MODE_DC                   (DP_STATIC_MODE_DX | DP_STATIC_MODE_XC)
                       
/* d_fmt */
#define DP_STATIC_MODE_DFMT_NO_CHANGE       0   /* 0xFFF */
#define DP_STATIC_MODE_DFMT_AMI_CHANGE      1   /* 0xFFF */
#define DP_STATIC_MODE_DFMT_SBC             2   /* 0x2   */
#define DP_STATIC_MODE_DFMT_ISBC            3   /* 0x3   */
#define DP_STATIC_MODE_DFMT_NRZ             4   /* 0x4   */
#define DP_STATIC_MODE_DFMT_INRZ            5   /* 0x5   */
#define DP_STATIC_MODE_DFMT_MANCHESTER      6   /* 0x6   */
#define DP_STATIC_MODE_DFMT_IMANCHESTER     7   /* 0x7   */
#define DP_STATIC_MODE_DFMT_SNRZ            8   /* 0x8   */
#define DP_STATIC_MODE_DFMT_ISNRZ           9   /* 0x9   */
#define DP_STATIC_MODE_DFMT_PWM             10  /* 0xA   */
#define DP_STATIC_MODE_DFMT_IPWM            11  /* 0xB   */
#define DP_STATIC_MODE_DFMT_RZ              12  /* 0xC   */
#define DP_STATIC_MODE_DFMT_IRZ             13  /* 0xD   */
#define DP_STATIC_MODE_DFMT_RO              14  /* 0xE   */
#define DP_STATIC_MODE_DFMT_IRO             15  /* 0xF   */

#define DP_STATIC_MODE_DRV_OFF              16  /* 0xDEAD */

/* c_fmt */                                 
#define DP_STATIC_MODE_CFMT_NO_FAIL         0x0
#define DP_STATIC_MODE_CFMT_FLOAT           0x2
#define DP_STATIC_MODE_CFMT_LOGIC           0x4
#define DP_STATIC_MODE_CFMT_LOGIC_FLOAT     0x6
#define DP_STATIC_MODE_CFMT_HIGH            0x8
#define DP_STATIC_MODE_CFMT_LOW             0xa
#define DP_STATIC_MODE_CFMT_DATA            0xc
#define DP_STATIC_MODE_CFMT_IDATA           0xe
/*#define DP_STATIC_MODE_CFMT_DATA_TS         8 */
/*#define DP_STATIC_MODE_CFMT_IDATA_LS        9 */
/*#define DP_STATIC_MODE_CFMT_ITS_DATA        10*/
/*#define DP_STATIC_MODE_CFMT_IDATA_HIGH      11*/
/*#define DP_STATIC_MODE_CFMT_DATA_XITION     12*/
/*#define DP_STATIC_MODE_CFMT_IDATA_XITION    13*/

#define DP_STATIC_MODE_CMP_MASKED           14  /* 0xDEAD */

/* marker info */
#define DP_STATIC_MODE_MRK_ENB              BIT0
#define DP_STATIC_MODE_MRK_MASK             BIT1
#define DP_STATIC_MODE_MRK_NULL             0

/* source info */
#define DP_STATIC_MODE_SRC_CPM              0x1
#define DP_STATIC_MODE_SRC_SERIAL           0x2
#define DP_STATIC_MODE_SRC_APG              0x3
#define DP_STATIC_MODE_SRC_DPM              0x5
#define DP_STATIC_MODE_SRC_SHIFT            0x4       /* 0xFFFF */
#define DP_STATIC_MODE_SRC_SHARE            0x6       /* 0xFFFF */ /* 0x6 or 0x7 ???? */
#define DP_STATIC_MODE_SRC_SH_D_DA          0x7
#define DP_STATIC_MODE_SRC_SH_D_MASK        0x7


/*
 *  Set dp chan <ch_expr> <rail arg> to <fexpr>, ... test statement options.
 */
#define DP_RAILS_DVH                BIT0
#define DP_RAILS_DVL                BIT1
#define DP_RAILS_CVH                BIT2
#define DP_RAILS_CVL                BIT3
#define DP_RAILS_VREF               BIT4
#define DP_RAILS_ISRC               BIT5
#define DP_RAILS_ISNK               BIT6
#define DP_RAILS_SGH_TMP            BIT7
#define DP_RAILS_SGL_TMP            BIT8

#define DP_RAILS_HIPER_PRES         BIT7 /* used in alarm reg only */
#define DP_RAILS_DELTA_V_LG         BIT8 /* used in alarm reg only */
#define DP_RAILS_DELTA_V_SM         BIT9 /* used in alarm reg only */

#define DP_RAILS_SGH                BIT0
#define DP_RAILS_SGL                BIT1

#define DP_RAILS_DRV_MASK           (DP_RAILS_DVH | DP_RAILS_DVL)
#define DP_RAILS_CMP_MASK           (DP_RAILS_CVH | DP_RAILS_CVL | DP_RAILS_VREF)

#define DP_RAILS_OPT_MASK           (BIT0 | BIT1 | BIT2 | BIT3 | BIT4 | BIT5 | BIT6)
#define DP_RAILS_NUM_OPT            9

#define DP_RAILS_INVALID            1234567.0 

/*
 *  Set dp chan <ch_expr> <> data reg to <wexpr> ;  test statement options.
 */
#define DP_DVH_REG      0x29
#define DP_DVL_REG      0x28
#define DP_CVH_REG      0x2d
#define DP_CVL_REG      0x2c
#define DP_VREF_REG     0x2e
#define DP_ISRC_REG     0x2b
#define DP_ISNK_REG     0x2a

/*
 *  load dp [chan <chan_id>] pattern from <file> [ at {|cpm adr <lword>|} {} ]
 *                                                     |dpm adr <lword>|     
 */  
#define DP_LD_PAT_CPM       BIT0
#define DP_LD_PAT_DPM       BIT1
#define DP_LD_PAT_CPM_DPM   (BIT0 | BIT1)
#define DP_LD_PAT_PINS      BIT2

#define DP_LD_PAT_DEF_ADR  -1 
#define NEXT_FREE_LOC      -1

/*
 *  unload dp (pattern[s] <pat_list>)/(all patterns) on ipg <wexpr>
 */
#define DP_UNLD_ALL_PTTRNS  0

/*
 *  Load dp processor memory ... test statement options.
 */
#define DP_LD_MEM_WORD      1
#define DP_LD_MEM_LWORD     2
#define DP_LD_MEM_FLOAT     3


/*
 *  SET DP MASTER CLOCK | SOURCE1 [, SOURCE2] | ...
 *                      | SOURCE2 [, SOURCE1] |
 *                      | HS SOURCE           |
 *
 *       ... | FREQ   TO <double> [TIMES <lword>] [OVER  <LWORD>] |
 *           | PERIOD TO <DOUBLE> [OVER  <LWORD>] [TIMES <lword>] |   
 *
 */
#define DP_CLK_SOURCE1             0
#define DP_CLK_SOURCE2             1
#define DP_CLK_BOTH_SOURCES        2
#define DP_CLK_VMS320_SCALER       4
#define DP_CLK_NO_LIMIT_TESTS      8

#define DP_CLK_CONNECT_SRC2     BIT4
#define DP_CLK_EXTERNAL_SRC2    BIT5
#define DP_CLK_HS_SOURCE2       BIT6

#define DP_CLK_CONNECT_HD_SRC2  BIT7

#define DP_CLK_FREQ_OPTION      0
#define DP_CLK_PERIOD_OPTION    1     


/*
 *  CONNECT DP MASTER CLOCK | SOURCE1 | | FREQ OVER    | <word> ...
 *                          | SOURCE2 | | PERIOD TIMES |                
 *
 *           ... TO IPG | <word> | | NORMAL  | MODE
 *                      | <set>  | | CRYSTAL |
 *                      | <list> |
 */
#define DP_CLK_NORMAL_MODE      0
#define DP_CLK_CRYSTAL_MODE     1     

/*
 *  CONNECT DP MASTER CLOCK TO | INTERNAL REFERENCE     |
 *                             | PM CLOCK GEN REFERENCE |
 */
#define DP_CLK_CONN_INTERNAL_REF    0
#define DP_CLK_CONN_PM_CLK_GEN_REF  1     

/*
 *  CONNECT DP MASTER CLOCK | INTERNAL REFERENCE | TO PM LINE <wexpr>
 *                          | DOUBLED REFERENCE  |
 *                          | SOURCE1            |
 *                          | SOURCE2            |                   
 */
#define DP_CLK_INTERNAL_REF         3
#define DP_CLK_DOUBLED_REF          2

/*
 *  set dp clk |<word>| |freq   to source <double> [times <lword>]|  
 *             |<set> | |period to source <double> [over <lword>] |  
 */
#define DP_CLK_SET_FLAG     BIT0
#define DP_CLK_FREQ_FLAG    BIT1
#define DP_CLK_TIMES_FLAG   BIT2
#define DP_CLK_OVER_FLAG    BIT3

/*
 *  connect dp clk | reference to |internal source| |
 *                                |pm line <word> |
 *                 | pts2 to head                   |
 */
#define DP_CONN_CLK_PTS2    2
#define DP_CONN_CLK_PM      1
#define DP_CONN_CLK_INT     0

/*
 *  connect dp ipg <word> to |clk  <word> |freq over   | <word> | 
 *                                        |period times|          
 */                                           
#define DP_CONN_IPG_FREQ    YES
#define DP_CONN_IPG_PERIOD  NO

/*
 *      load dp vms20 |<word>| source with waveform
 *                    |<set> |                                 
 *                                                             
 *       ... |               data <farray>, [control <warray>]| ...
 *           |     prescaled data <warray>, [control <warray>]|
 *           |            control <warray>                    |
 *           |       data_control <larray>                    |
 *           | data_clear_control <warray>                    |   
 *
 *       ... at address <word> |through address <word> |
 *                             |for <word> points      |
 */
#define DP_DSP_PATTERN         BIT0
#define DP_PRE_DATA            BIT1
#define OLD_DP_RAW_DATA            BIT2
#define DP_PRE_DATA_CONTROL    BIT3
#define OLD_DP_RAW_DATA_CONTROL    BIT4
#define DP_CONTROL             BIT5
#define DP_PRE_DATA_CLEAR_C    BIT6

#define DP_RAW_DATA            BIT7
#define DP_RAW_DATA_CONTROL    BIT8

#define DP_PRE_I_DATA           BIT9
#define DP_PRE_I_DATA_CONTROL   BIT10
#define DP_PRE_I_DATA_CLEAR_C   BIT11
#define DP_DSP_I_PATTERN        BIT12

#define DP_FLT_DATA_CLR_CONTROL BIT13


/*
 *      ... <device> |<word>| ....
 *                   |<set> | 
 *                   |<list>| 
 */
#define DP_CHAN_BD      0
#define DP_CHAN_A_BD    1
#define DP_CHAN_B_BD    2
#define DP_CHAN_AB_BD   4
#define DP_IPG_BD       5
#define DP_DSP_BD       6
#define DP_DPG_BD       7
#define DP_SPG_BD       8
#define DP_APG_BD       9
#define DP_APA_BD       10
#define DP_CLOCK_BD     11 
#define DP_VMS20_BD     6
#define DP_VMS8_BD      12 

/*
 *  read dp chan <chan_id> [side | a |] pattern fail flag[s] into ...
 *                               | b |
 *
 *          | set <set>     |
 *      ... | list <list>   |
 *          | bool <bool>   |
 */
#define DP_PAT_FLAG_SET     BIT0
#define DP_PAT_FLAG_LIST    BIT1
#define DP_PAT_FLAG_BOOL    BIT2

#define MEMORY_TYPE     0xf

/*
 *  Offsets into opcode lists for each type of memory access.
 */
#define DP_REG          0
#define DP_SMEM         1
#define DP_DMEM         2 

/*
 *  818 Shift Flag Definitions.
 */
#define DP_818_RIGHT        0x10
#define DP_818_LEFT         0x20
#define DP_818_NO           NO  /* 0 (zero) */

/*
 *  Direction Flag Definitions.
 */
#define DP_DIR_HOLD         0
#define DP_DIR_INCR         1
#define DP_DIR_DECR         -1

/*
 *  Order Flag Definitions.
 */
#define DP_MSB_FIRST     0x00
#define DP_LSB_FIRST     0x10

/*
 * Block flag settings - Indicates single/multiple word write 
 */
#define DP_IMMEDIATE_DATA   0
#define DP_INDIRECT_DATA    1

/*
 *  Defaults for optional specifications. 
 */
#define DP_DIR_DEFAULT      DP_DIR_HOLD
#define DP_PACKED_DEFAULT   1
#define DP_FOR_DEFAULT      1



/* connect statements */

#define DP_CVH              BIT0
#define DP_CVL              BIT1

#define DP_TIMELINE_A       BIT0
#define DP_TIMELINE_B       BIT1
#define DP_TIMELINE_C       BIT2
#define DP_TIMELINE_INV     BIT3    

/* start dp pulse counter options */

#define DP_NO_FOR_OPTION        0
#define DP_FOR_LWORD_CYCLES     1
#define DP_FOR_FLOAT_SECS       2


/*............................ DSP CONSTANTS .................................*/

#define DSP_CHAN_SET_SIZE       16

/*
 *  connect dp dsp <chan_id> to ipg <word> [ clock only ]
 */

#define DSP_CON_CLOCK_ONLY      BIT1

/*
 *  Wait for dsp ... test statement options.
 */

#define DSP_WAIT_PROC           1
#define DSP_WAIT_MEAS           2

/*
 *  Load dsp ... test statement options.
 */

#define DSP_LOAD_PRE_FLAG       BIT0
#define DSP_LOAD_DATA_FLAG      BIT1
#define DSP_LOAD_CNTRL_FLAG     BIT2
#define DSP_LOAD_PAT_FLAG       BIT3
#define DSP_LOAD_PTS_FLAG       BIT4

#define DSP_FOR_N_POINTS        BIT1
#define DSP_TO_ADDRESS          BIT2
#define DSP_VAR_DATA            BIT3
/*
 *  Set dp dsp ... jitter control ... test statement options.
 */
#define DSP_JIT_END_SEGMENT     BIT13

/*
 *  Set dp dsp ... waveform control ... test statement options.
 */
#define DSP_END_SEGMENT         BIT0
#define DSP_INCR_JITTER         BIT1
#define DSP_NEW_SEGMENT         BIT2
#define DSP_STOP_TIMING_GEN     BIT3
#define DSP_LOAD_JITTER         BIT4

#define DSP_NOT_END_SEGMENT     BIT8
#define DSP_NOT_LOAD_JITTER     BIT9
#define DSP_NOT_NEW_SEGMENT     BIT10
#define DSP_NOT_STOP_TIMING_GEN BIT11
#define DSP_NOT_INCR_JITTER     BIT12

#define DSP_WAVE_CTRL_NUM       5
#define DSP_WAVE_CTRL_MASK      (DSP_END_SEGMENT | DSP_NEW_SEGMENT | DSP_INCR_JITTER | DSP_STOP_TIMING_GEN | DSP_LOAD_JITTER)

#define DSP_INCR_DEFAULT        1

/*
 * set dp dsp synthesizier/digitizier to lpf <value>
 */

#define DSP_MEA_LPF_1MHZ        BIT0
#define DSP_MEA_LPF_2MHZ        BIT1
#define DSP_MEA_LPF_65MHZ       BIT2
#define DSP_MEA_LPF_8MHZ        BIT3
#define DSP_MEA_LPF_OFF         (BIT5 | BIT6)

#define DSP_SRC_LPF_1MHZ        BIT4
#define DSP_SRC_LPF_2MHZ        BIT5
#define DSP_SRC_LPF_65MHZ       BIT6
#define DSP_SRC_LPF_8MHZ        BIT7
#define DSP_SRC_LPF_OFF         (BIT5 | BIT6)

/*
 * set dp dsp source to gaussian on/off
 */

#define DSP_GAUSSIAN_ON         BIT2
#define DSP_GAUSSIAN_OFF        BIT3

/*
 * set dp dsp source/measure to impedance hiz/ z50/ z75
 */

#define DSP_HI_IMPEDANCE        BIT3
#define DSP_IMPEDANCE_50        BIT2
#define DSP_IMPEDANCE_75        0

/*
 * set dp dsp source to balenced/ single ended + /single ended -
 */

#define DSP_SRC_BALANCED        (BIT0 | BIT3)
#define DSP_SRC_SE_PLUS         (BIT0 | BIT4)
#define DSP_SRC_SE_MINUS        (BIT1 | BIT3)

/*
 * set dp dsp source to impedance to z50/z75
 */

#define DSP_SRC_IMPEDANCE_50    BIT2
#define DSP_SRC_IMPEDANCE_75    0

/*
 * set dp dsp source to mix bus on/off
 */

#define DSP_MIX_BUS_ON          BIT4
#define DSP_MIX_BUS_OFF         BIT5

/*
 * set dp dsp measure to impedance to z50/z75/hiz
 */

#define DSP_MEA_IMPEDANCE_50    (BIT2 | BIT15)
#define DSP_MEA_IMPEDANCE_75    BIT5
#define DSP_MEA_IMPEDANCE_HI    0

/*
 * set dp dsp measure to balenced/ single ended + /single ended -
 */

#define DSP_MEA_BALANCED        0
#define DSP_MEA_SE_PLUS         BIT3
#define DSP_MEA_SE_MINUS        BIT0

/*
 * set dp dsp measure to termination to balenced/ ground / offset source
 */

#define DSP_TERM_GROUND         BIT2
#define DSP_TERM_OFFSET_SRC     BIT1
#define DSP_TERM_BALANCED       0

/*                                                   
 *  connect dp vms20 |<word>|  measure [ to dut/source ] 
 */

#define DSP_CONNECT_TO_DUT      0
#define DSP_CONNECT_TO_SRC      BIT1

/*
 *      clear dp vms20 <chan_id> jitter/waveform from address <> for/through
 */

#define DP_DSP_JITTER           BIT1
#define DP_DSP_WAVEFORM         BIT2

/*
 *  set dp vms20 <chan_id> jitter adr counter/source timing reg/source adr counter to <word>
 */

#define DSP_JITTER_ADDR         BIT1
#define DSP_SRC_TIMING_REG      BIT2
#define DSP_SRC_ADR_COUNTER     BIT3 

/*
 *  read dp vms20 <ch_expr> measure memory from adr [] as data/volts into <array> ;
 */  

#define DP_DSP_DATA                BIT3

#define DP_DSP_WITH_RELAYS      BIT1
#define DP_DSP_WITHOUT_RELAYS   BIT2

/*
 *  read dp vms20 <ch_expr> processor results from adr into...
 */                                                           
#define DP_DSP_RD_LIST          BIT1 
#define DP_DSP_RD_LIST_W_BOOL   BIT2
#define DP_DSP_RD_BOOL          BIT3

/*
 *  read dp vms20 <ch_expr> gain [mag] spectrum into...
 */

#define SINGLE_VALUE    1
#define MAG_SPECTRUM    2
#define SPECTRUM        3
#define GAIN_PHASE_SPECTRUM 4

/*
 *  set dp vms20/vms8 <ch_expr> source/measure scaler to <word>
 */

#define DSP_MEASURE_CLK         YES
#define DSP_SOURCE_CLK          NO

/*
 *  set dp vms20/vms8 <ch_expr> to type vmshr/vmshs [all/formatter/cif/...]
 */

#define VMSHR_TYPE              2
#define VMSHS_TYPE              1


/*
 *  connect dp chan <ch_expr>  | drv_a/cmp_a [drv_b/cmp/b] |  to spg send <w_expr> ;
 *                             | drv_b/cmp_b [drv_a/cmp_a] |
 *
 *  connect dp chan <ch_expr> cmp_a/cmp_b to spg recv_h/recv_l <w_expr> ;
 *
 * and
 *  disconnect dp chan from spg recv_h/recv_l <w_expr> ;
 */
#define DP_SOURCE_TEACH         0
#define DP_SOURCE_SPG           BIT0
#define DP_SEND_MUXA            BIT9
#define DP_SEND_MUXB            BIT8

#define DP_TARGET_RECV_H        BIT1
#define DP_TARGET_RECV_L        0
#define DP_RECV_MUXA            0
#define DP_RECV_MUXB            BIT0
#define DP_CONNECT_RECV         BIT2
#define DP_DISCONNECT_RECV      0

/*............................ HSC/SSD CONSTANTS .................................*/
#define HSX_AP_DISABLE              0
#define HSX_AP_ENABLE               1

#define HSX_CONFIG_CLKHI            0x0006
#define HSX_CONFIG_CLKLO            0x0106
#define HSX_CONFIG_UNMUXED          0x0403
#define HSX_CONFIG_MUXED_UP         0x0503
#define HSX_CONFIG_MUXED_DOWN       0x0603

#define SSD_CONFIG_RZ               0x9006
#define SSD_CONFIG_IRZ              0x9106
#define SSD_CONFIG_RO               0x1d06
#define SSD_CONFIG_IRO              0x1c06
#define SSD_CONFIG_NRZ              0x9806
#define SSD_CONFIG_INRZ             0x9906
#define SSD_CONFIG_HIGH             0x0806
#define SSD_CONFIG_LOW              0x0906
#define SSD_CONFIG_NOCHANGE         0x0c06
#define SSD_COMPARE_DATA            0xc006
#define SSD_COMPARE_LOGIC           0xe006
#define SSD_RECORD_DATA             0xa006

#define HSX_CONFIG_UNCHANGED        0

#define SSD_COMPARE_MASK            ((SSD_COMPARE_DATA | SSD_COMPARE_LOGIC | SSD_RECORD_DATA) & 0x7f00)

#define DP_HSX_DELAY_CALC           0
#define DP_HSX_IMMEDIATE_CALC       1

#define DP_HSC_NORM_SCALER          5
#define DP_HSC_EXTENDED_SCALER      32
#define DP_SSD_NORM_SCALER          16
#define DP_SSD_EXTENDED_SCALER      32

#define SSD_AP_FLAG                 0x8000
#define HSD_AP_FLAG                 0x4000

#define SSD_RECORD_DEFAULT          1
#define SSD_RECORD_ADDRESS          0
#define SSD_RECORD_LABEL            2


/*----------------- Read failing chans info -------------------------------------------*/

#define NUMBER_FAILING_OPTIONS  5

#define RD_FAIL_CPA         0x0001
#define RD_FAIL_DPA         0x0002
#define RD_FAIL_CYCLE       0x0004
#define RD_FAIL_CTR_VALUE   0x0008
#define RD_LOG_ERROR_BOOL   0x0010


#define RD_FAIL_ON_CHAN     0x0010

#define RD_FAIL_IPG         0x8000

#ifdef  _LTX_CXX
    }
#endif


#endif /* DP_AP_CONST_H */
