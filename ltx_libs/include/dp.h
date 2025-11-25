/* 
 *  This header file is the property of LTX Corporation.
 *
 *          Copyright 1988, LTX Corporation
 *
 *
 *
 * DP.H -- defines for the DP driver
 *
 *  Assumes include/tm_util.h
 *          include/dp_ap_const.c
 *
 *  Revision:   
 *
 *      95-09-28    JEC     Added TMUX_MAX_STATES
 *      94-Jan-13   RTP     VMS id offsets to include/vms_pwrup_consts.h
 *      03/11/94    pk      set DP_MAX_CHAN back to 144 - changing it will force a recompile of
 *                              any test program with patterns
 *      02/22/94    pk      increase DP_MAX_CHAN from 144 -> 160
 *      92-Mar-09   JHP     Put #ifndef around the definition of STATUS_OK
 *      92-Jan-14   RTP     moved NO_VMS20, NO_VMS8, and MAX_VMS8_VMS20 here from hsd.h
 *      12_Dec-91   SKIP    Moved DPC register defines for the simulator to 
 *                          new file dp_sim_dpc_reg.h to avoid tail chasing
 *                          dependency between this file and dp_data.ph"
 *      15-Nov-91   SKIP    ANSI TASK FORCE
 *      04-May-91   SKIP    Added hardware and simulator definitions for DPC dynamic 
 *                          memory refresh register (REFRESH_CTRL). Also added the 
 *                          constant REFRESH_INIT_CNT to define the value to write 
 *                          into the register . Added for stored states.
 *      03-May-91   Izzy    Added DP_MAX_STATES
 *      28-Feb-91   Dan     Added SPG_TEMPLATE_CNT for number of template lines
 *      25-sep-90   ejg     Changed DP_MAX_CHAN from 96 to 144
 *      07-May-90   Ross    Moved sequencer defines to dp_seq.h
 *      03-May-90   ejg     Updates for microtek compiler
 *      20-Apr-90   Izzy    Changed DEF_RECV_DELAY from 0x60 to 0x80
 *      13-Mar-90   Ross    Added SEQ_FREE definition
 *      31-Jan-90   Ross    Added IMPORT of smart_jump_table[]
 *      13-Dec-89   JEZ     removed chan specific stuff, cleaned up
 *      10-Oct-89   DST     Added SPG_DEBUG, DEBUG_SPG definitions
 *      28-Sep-89   JEZ     ADDED DEBUG_PAT debug bit; move PPF TG defines from dp_chan_struct
 *      19-Jul-89   DST     Fixed SMART_PC for Simulator
 *      25-May-89   DST     Deleted DP_MAX_CLK_MASK, changed DP_MAX_CLK to 1
 *      28-Apr-89   Ross    Added IPG_WR_REG declararion for prim structures
 *      14-Mar-89   JEZ     Moved fmtr specific stuff to dp_chan.h
 *      23-Jun-88   JEZ     Created.
 */
#ifndef DP_H 
#define DP_H 

#ifdef _LTX_CXX
extern "C" 
    {
#endif

/*-------------------------------------------------------*/
/*------------------ DP DEBUG defines -------------------*/
/*-------------------------------------------------------*/

#define SEQUENCER   0x0080
#define PRIMITIVES  0x0100
#define IPG_DEBUG   0x0200
#define CHAN_DEBUG  0x0400
#define DSP_DEBUG   0x0800
#define CLK_DEBUG   0x1000
#define PAT_DEBUG   0x2000
#define SPG_DEBUG   0x4000

/*-----  Conditionally compiled debug macros  -----*/  

#ifdef DEBUG

#define DEBUG_SEQ(a)    if (debug_flag & SEQUENCER) \
                             a
#define DEBUG_PRIM(a)   if (debug_flag & PRIMITIVES) \
                             a
#define DEBUG_IPG(a)    if (debug_flag & IPG_DEBUG) \
                             a
#define DEBUG_CHAN(a)   if (debug_flag & CHAN_DEBUG) \
                             a
#define DEBUG_DSP(a)    if (debug_flag & DSP_DEBUG) \
                             a
#define DEBUG_CLK(a)    if (debug_flag & CLK_DEBUG) \
                             a
#define DEBUG_MBR(a)    if (debug_flag & ((CHAN_DEBUG) | (DSP_DEBUG))) \
                             a
#define DEBUG_PAT(a)    if (debug_flag & PAT_DEBUG) \
                             a
#define DEBUG_SPG(a)    if (debug_flag & SPG_DEBUG) \
                             a

#else

#define DEBUG_SEQ(a)    /*(a)*/
#define DEBUG_PRIM(a)   /*(a)*/
#define DEBUG_IPG(a)    /*(a)*/
#define DEBUG_CHAN(a)   /*(a)*/
#define DEBUG_DSP(a)    /*(a)*/
#define DEBUG_CLK(a)    /*(a)*/
#define DEBUG_MBR(a)    /*(a)*/
#define DEBUG_PAT(a)    /*(a)*/
#define DEBUG_SPG(a)    /*(a)*/

#endif

/*-------------------------------------------------------*/
/*--------------------- DP defines ----------------------*/
/*-------------------------------------------------------*/

#define DP_MAX_ANSWER       1024
#define DP_MAX_ACT_PKT      1024

#define DP_MAX_CHAN          144

#define DSP_MAX_PIN           16

#define DP_MAX_CLK             1

#define DP_MAX_STATES        100
#define TMUX_MAX_STATES      200

#define DP_MAX_IPG             2
#define IPG_1                  1
#define IPG_2                  2

#define DP_LIST_SIZE           0
#define DP_MAX_SET_WORDS       ((DP_MAX_CHAN+15)/16)

#ifndef STATUS_OK
#define STATUS_OK              0
#endif
#define STATUS_ERROR      0xffff

#define MAX_MEM_WIDTH         80
#define DSP_ADDRESS            0   
#define MAX_LEARN_MEM     0x4000


/*-------------------------------------------------------*/
/*---------------- DPC Hardware Registers ---------------*/
/*-------------------------------------------------------*/

#ifndef SIM

#define HDWR_CTRL    (WORD *) 0x800000
#define HW_STATUS    (WORD *) 0x800002
#define I_RESULT     (WORD *) 0x800008
#define X_RESULT     (WORD *) 0x80000a
#define I_COMMAND    (WORD *) 0x800010
#define X_COMMAND    (WORD *) 0x800012
#define SMART_PC     (WORD *) 0x800018 
#define PIPE_BASE    (WORD *) 0x8c0010
#define SMART_BASE   (WORD *) 0x900000
#define LOG_COUNTER  (WORD *) 0x800014
#define LOG_BASE     (WORD *) 0xb00000
#define REFRESH_CTRL (WORD *) 0x80000c

#define RESET_SMART             (WORD *) 0x980002
#define PRE_SET_SMART(ADDR)     (WORD *) ( 0x980000 + ADDR * 8 ) 
#define DPC_REVISION_ADDRESS    (WORD *) 0xac0000

#endif

#define SET_HDWR_CTRL(val)  *HDWR_CTRL = val;
#define SET_I_COMMAND(val)  *I_COMMAND = val;
#define SET_X_COMMAND(val)  *X_COMMAND = val;

#define REV_B_BOARD        0xbaba        /* Value for revision B board. */
#define REV_B_TEST_ADR     0xaaaa        /* test address for revision b init. */
#define REV_B_RESET        0xc108        /* Reset the smart sequencer from HDWR_CTRL */
#define REV_B_CLK_RESET    0xf108        /* Reset the clock chip on sequencers. */
#define REV_B_SEQ_DEF      0x0108        /* Normal running state with log off. */
#define REV_B_LOG_ON       0x010b        /* Normal running state with log on. */

#define SMART_BUSY         0x0001        /* Smart sequencer is busy */
#define INIT_STATE         0xf000
#define RST_SEQS           0xc000        /* Reset the fast and smart sequencers */
#define F_LOG_ON           0xc109        /* Turn on the fast command log        */
#define DP_LOG_OFF            0x0100        /* Turn the log memory off             */                                                                                  


#define DEF_RECV_DELAY     0x0080        /* Default receive delay until receive lines are calibrated */

#define REFRESH_INIT_CNT    0xef57      /* Refresh counter intialization value  1uS, 700ns pulse width */

/*-------------------------------------------------------*/
/*---------------- DP memory data widths ----------------*/
/*-------------------------------------------------------*/

#define CPM_UCODE_WIDTH        80
  
/*-------------------------------------------------------*/
/*---------- DUAL PORT MEMORY MACROS --------------------*/
/*-------------------------------------------------------*/

/* DUAL PORT MEMORY */                        

#define  DUAL_PORT_PAGE_0           0
#define  DUAL_PORT_PAGE_1           1

#define  DPR_LWORD_SIZE             0x8000
#define  DUAL_PORT_SEQ_RESERVED     0x00200
#define  DUAL_PORT_DATA_BUF_OFFSET  0x05000
#define  DUAL_PORT_PAGE_SIZE        0x10000
#define  DUAL_PORT_MAX_DATA_BUFF    0x0B000

#ifndef SIM

#define  DUAL_PORT_PAGE_0_ADR       0x400000

#else 

extern     BYTE        *dual_port_page_0_adr;
#define  DUAL_PORT_PAGE_0_ADR       dual_port_page_0_adr

#endif

#define  DUAL_PORT_PAGE_1_ADR       (DUAL_PORT_PAGE_0_ADR + DUAL_PORT_PAGE_SIZE)

#define  DUAL_PORT_PPP_STRUCTURES_0 (DUAL_PORT_PAGE_0_ADR + DUAL_PORT_SEQ_RESERVED)
#define  DUAL_PORT_PPP_STRUCTURES_1 (DUAL_PORT_PAGE_1_ADR + DUAL_PORT_SEQ_RESERVED)

#define  DUAL_PORT_DATA_BUFFER_0    (DUAL_PORT_PAGE_0_ADR + DUAL_PORT_DATA_BUF_OFFSET)
#define  DUAL_PORT_DATA_BUFFER_1    (DUAL_PORT_PAGE_1_ADR + DUAL_PORT_DATA_BUF_OFFSET)
                                                                                   
#define  SEQ_MALLOC( no_of_bytes )  seq_parm_ptr; \
                                    seq_parm_ptr += (no_of_bytes);  

#define  SEQ_FREE( no_of_bytes )    seq_parm_ptr -= (no_of_bytes);


/*-------------------------------------------------------*/
/*---------- PPP READ / WRITE STRUCTS -------------------*/
/*-------------------------------------------------------*/
                                  
/* write structs */
#define IPG_WR_UCODE        0
#define IPG_WR_REG          1
#define IPG_WR_MEM          2
#define CHAN_WR_SHDW_REG    3
#define CHAN_WR_TG          4
#define CHAN_WR_PV          5
#define CHAN_WR_GATE        6
#define CHAN_WR_TV          7
#define CHAN_WR_STATIC      8
#define CHAN_WR_DAC         9
#define CHAN_WR_REG         10

#define MAX_WR_STRUCT   (CHAN_WR_REG + 1)
                   
/* read structs */
#define IPG_RD_REG          0
#define IPG_RD_MEM          1
#define CHAN_RD_GATE        2
#define CHAN_RD_SHDW_REG    3
#define CHAN_RD_REG         4

#define MAX_RD_STRUCT   (CHAN_RD_REG + 1)  
                   

/*-------------------------------------------------------*/
/*------------------ DPC Memory Map ---------------------*/
/*-------------------------------------------------------*/

/* SMART SEQUENCER */
#define  SMART_SEQ_LOAD_ADR     0x900000


/*-------------------------------------------------------*/
/*------------------- LIST MACROS -----------------------*/
/*-------------------------------------------------------*/

#define ADD_TO_LIST(size, end, data)    *end++ = data; \
                                        *size += 1;

/*-------------------------------------------------------*/
/*-------------- CHANNEL NUMBER DEFINES -----------------*/
/*-------------------------------------------------------*/

#define PATTERN_CRATE           0xf000
#define FIRST_PATTERN_CRATE     0
#define CRATE_INCREMENT         0x1000
#define FIRST_SLOT              0
#define SLOT_INCREMENT          0x100
#define INDEX_MASK              0x0003
#define MAX_SLOT_CRATE          0x0c00

/*-------------------------------------------------------*/
/*------------------- CHECKER DEFINES -------------------*/
/*-------------------------------------------------------*/

#define TEST_OFFSET             50
#define WRD_1_OFFSET            1
#define WRD_2_OFFSET            2
#define WRD_3_OFFSET            3

/*-------------------------------------------------------*/
/*--------------------- DSP DEFINES ---------------------*/
/*-------------------------------------------------------*/

#define MAX_DMA_DSP_UCODE_WORDS MAX_DMA_WORD_XFER
#define MAX_DSP_UCODE_TRANS     MAX_DMA_WORD_XFER/2
#define MAX_DSP_MEAS_TRANS      (DUAL_PORT_MAX_DATA_BUFF/2)-2
#define DSP_JIT_MEM_SIZE        0xffff
#define DSP_BANK_2              0x8000
#define DSP_END_BANK_2          0xffff

#define NO_VMS20                4   /* will be 16 someday */
#define NO_VMS8                 4   

/* maximum number of VMS's */
#if (NO_VMS20 > NO_VMS8)
#define     MAX_VMS8_VMS20      NO_VMS20
#else
#define     MAX_VMS8_VMS20      NO_VMS8
#endif

/*-------------------------------------------------------*/
/*------ Defines for the DP CHAN extension commands -----*/
/*-------------------------------------------------------*/

#define DP_XCMD_CHAN            0x0000
#define DP_XCMD_CHANA           0x0200
#define DP_XCMD_CHANB           0x0100
#define DP_XCMD_CHANAB          0x0300

/*-------------------------------------------------------*/
/*--------------------- SPG DEFINES ---------------------*/
/*-------------------------------------------------------*/

#define SPG_TEMPLATE_CNT        22    /* number of lines in spg templates */

#ifdef _LTX_CXX
    }
#endif

#endif /* DP_H  */

