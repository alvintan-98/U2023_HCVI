/*
 *   This source file is the property of LTX Corporation.
 *             Copyright 1985-1994, LTX Corporation
 *
 * pm_defs.h -- include file for basic PaceMaker definitions.
 *
 * Revision History:
 *
 *  02-05-02    phu     Disabled ALIGN_WORD/BYTE from structure defs.
 *  98-03-25    cheil   Added defines for PM Combo/PM Clock Distribution boards.
 *  96-07-15    rjn     SPR 8974: Keep track of line running for emulator. Needed
 *                           in device tool. Added new structures.
 *  07-20-94    bkd     Changed ALIGN_WORD to ALIGN_BYTE for BYTE-sized data fields.
 *  03-30-94    alski   Added ALIGN_WORD to structs.
 *  04-08-92    FLB     Added VOLATILE to definitions of hardware interface structs.
 *  12-10-91    FLB     Changed DTAB to PM_DTAB to prevent multiple definitions and
 *                          changed it to accept VOID args per ANSI standard.
 *                      Added multiple inclusion protection.
 *  10-23-90    AMM     Changed DTAB struct from VOID to LWORD since conversion to ANSI
 *                          says no returns allowed for VOID functions
 *  06-08-90    FLB     Added fields tp_clk_starts and preload_pipes to struct PM_IMAGE
 *                          so that the driver would be able to determine if the
 *                          clock was started by the test program and if the 'no pipeline'
 *                          option was used.
 *  05-08-90    FLB     Added definitions of PM_MAX_BIDIR_LINES and
 *                          PM_MAX_LINES to size compiler sets.
 *  05-03-90    FLB     Changed field 'clock_bus' from LWORD to CLK_BUS_TYPE so that
 *                          the code can be changed to use WORD transfers to the
 *                          hardware while using LWORD logic when appropriate.
 *  04-09-90    FLB     Added definitions necessary to define resource allotments.
 *  03-22-90    FLB     Deleted fields calibration, w_ee_adr_trim, and xtal_trim_dac
 *                          from PM_IMAGE_STR since there is no reason to keep a
 *                          shadow of information which cannot be accessed by
 *                          Cadence syntax.  Keeping a shadow of this information
 *                          causes the need to define which resource state they are
 *                          associated with in order to handle head swapping and
 *                          resource sharing and dedication.
 *  03-12-90    FLB     Changed field page[6] in PM_IMAGE_STR to ev_ram_page
 *                          because all boards should always use the same page.
 *                      Deleted definition of REG6 and replaced the r6 field
 *                          with ee_prom_trim which is R/W since this is
 *                          more mneumonic.
 *                      Deleted field ee_prom_trim from PM_IMAGE_STR since
 *                          there is no sence keeping the value of an I/O
 *                          port into 64 bytes of memory.
 *                      Deleted fields w_msw_fgate, w_lsw_fgate, w_msw_fcntr,
 *                          w_lsw_fcntr and cpu_clk_ld_cntrs from PM_IMAGE_STR 
 *                          since there is no value in keeping a shadow of 
 *                          these port registers.
 *  03-05-90    FLB     Created DDS_VAL_TYPE to hold all the status values associated
 *                          with a DDS.
 *                      Added the dds1 and dds2 fields to PM_IMAGE_STR and removed 
 *                          unnecessary fields w_byte_nco1, w_nco1_mode, w_dds_range,
 *                          clear_dds1, start_dds1, stop_dds1, w_byte_nco2, w_nco2_mode,
 *                          w_dds_range, clear_dds2, start_dds2, stop_dds2,
 *                          ld_strb_nco, ld_strb_nco2 and empty1 through empty8.
 *                      Created PLL_VAL_TYPE to hold all the status values associated
 *                          with a PLL.
 *                      Added the pll field to PM_IMAGE_STR and removed unnecessary
 *                          fields start_pll, stop_pll, and w_pll_ref_div.
 *                      Added definitions of PM_CTR_LINES_MASK, PM_EVT_LINES_MASK,
 *                          PM_BIDIR_LINES_MASK, PM_UNI_LINES_MASK and PM_ALL_LINES_MASK
 *                          to help make the code more readable.
 *  02-28-90    FLB     Added field tm_regs to structure PM_STRING so that both the
 *                          generic TM registers and the PM specific registers
 *                          would be accessible via a single pointer.
 *                      Deleted
 *                              #define PM_REGS_OFFSET    sizeof(TM_STR)
 *                          and
 *                              #define TM_BASE_ADDR      0x000         
 *                          since they are no longer needed.
 *  02-26-90    FLB     Added '_BD' (board index) and '_CLR' (clear_reg) definitions 
 *                          so that the register arrays could be named rather than 
 *                          indexed directly by these magic numbers.
 *                      Added definitions of MAX_LOOP and MAX_LABEL, from event_seq.h,
 *                          since they are needed more globally then previously.
 *  02-02-90    FLB     Added fields 'cmd_and_status' and 'blast_intr' to struct TM_STR
 *                          so that it could be placed directly at the base address.
 *                      Added fields local_gate, global_gate, spare_1, spare_2,
 *                          proc_mem_addr_hi, proc_mem_addr_lo, proc_mem_data,
 *                          action_pkt_addr_hi, action_pkt_addr_lo, action_pkt_data,
 *                          send_mem_addr_hi, send_mem_addr_lo, send_mem_data, 
 *                          rcv_mem_addr_hi, rcv_mem_addr_lo, rcv_mem_data, 
 *                          spare_1_addr_hi, spare_1_addr_lo, spare_1_data, 
 *                          spare_2_addr_hi, spare_2_addr_lo, spare_2_data, and
 *                          spare so that it would properly reflect all the TM fields
 *                          as defined in tm_reg_defs.h.  This makes the address of
 *                          the TM_STR at the PM base and PM_STRING immediatly follow it.
 *                      Replaced definitions 'PM_BASE_ADDR 0x1C00240' and 
 *                          'TM_BASE_ADDR 0x1C00204' with 'PM_REGS_OFFSET sizeof(TM_STR)' 
 *                          and 'TM_REGS_OFFSET 0x000' respectively so that the actual
 *                          base address which they depend upon can be gotten from
 *                          the TCIF inventory routines just like all the other TMs.
 *  ??-??-??    ???     Original file.
 */

#ifndef PM_DEFS_H
#define PM_DEFS_H

#include "include/ltx_std.h"

#include <mtplib/mtp_endian.hxx>
#include <byteswap.h>

/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 * extern "C"
 *     {
 * #endif
 */
 
#define MAX_LABEL          50   /* max possible number of timeline labels    */ 
#define MAX_LOOP            4   /* max depth of timeline loop nesting        */
                                /* NOTE: changing MAX_LOOP requires changing *
                                 * 'static WORD ram_no[]' in event_seq_cd.c *
                                 */

/* Since BiDirectional bus contention will be allowed, 
 * the maximum number of drivers must be defined here 
 * so that it is accessible to both the driver and the status page.
 */
#define MAX_BIDIR_CONNECTIONS   4

/* The compiler needs to know the max number of lines in each category
 */
#define PM_MAX_BIDIR_LINES      4
#define PM_MAX_LINES            8
#define PM_EVENT_LINES          2

/*
 * Although the PM boards actually respond to TM Enables 1..4, the previously
 * hard-coded address of 0x1c00240 indicates that TM Enable 1 is sufficient.
 * At the time of muxing, the TCIF thought that Enable 0 was correct.  It will
 * be changed, as part of muxing, to 1 so that all addressing matches what was
 * assumed previously.  This note is placed here to document the fact that the
 * hardware actually responds to multiple TM Enable lines.
 */

/* Masks for the bit patterns used to control the PM lines
 */
#define PM_ALL_LINES_MASK       (0xFF)

#define PM_CTR_LINES_MASK       (0xCF)
#define PM_EVT_LINES_MASK       (0x30)

#define PM_BIDIR_LINES_MASK     (0x0F)
#define PM_UNI_LINES_MASK       (0xF0)

/* constants for pulses
 */
#define EVENT_SEQ_STOP    0x8000
#define EVENT_SEQ_START   0x4000
#define INT_CLEAR         0x0800
#define CLEAR_CAL         0x1000
 
/* constants for calibration word
 */
#define FIVE_SIX          0x002C

/* constants for pacemaker dynamic status
 */
#define RUNNING           0x2000
#define EVENT_INT         0x4000
#define STOP_INT          0x8000  
 
/* configuration constants
 */
#define EVENT_ONLY        0x0001
#define EVENT_CTR         0x0002
#define FULL_SYS          0x0003

#define PM_EVENT_BOARD    0x0001
#define PM_COUNTER_BOARD  0x0002
#define PM_CLK_GEN_BOARD  0x0004
#define PM_COMBO_BOARD    0x0008
#define PM_CLK_DIST_BOARD 0x0010
#define PM_DIRECT_DUT     0x0020

#define PM_EVENT_IU       "pm_event"
#define PM_COUNTER_IU     "pm_counter"
#define PM_CLK_GEN_IU     "pm_clk_gen"
#define PM_COMBO_IU       "pm_combo"
#define PM_CLK_DIST_IU    "mclk_distrib"
#define PM_DIRECT_DUT_IU  "direct_dut_pm"
    
#define BIT_SET           0x0001
#define INTERRUPT_TC      0x8000


#define ED_RAM_SIZE       0x0080
#define ES_RAM_SIZE       0x0800

#define GATE_MASK         0x0007
#define CLK_MUX_MASK      0x000F

/* clock source mux select definitions
 */

#define RTC_A             0x0000        /* 20 MHz A (replaced by clk_gen) */
#define PMLINE_1          0x0001
#define PMLINE_2          0x0002
#define PMLINE_3          0x0003
#define PMLINE_4          0x0004
#define PMLINE_5          0x0005
#define PMLINE_6          0x0006
#define PMLINE_7          0x0007
#define PMLINE_8          0x0008
#define PLL_CONN          0x0009        
#define DDS1_CONN         0x000A
#define DDS2_CONN         0x000B
#define RTC_B             0x000C        /* 20 MHz B */
#define MHZ_1             0x000D        /* RTC_A / 20 (event seq clock) */
#define COMP_CLK          0x000E        /* TC generated Hi/Lo signal levels (clock edge in MSByte of CALIBRATION field) */
#define EXT_CLK           0x000F        /* External to tester (input on rear) */
#define SRC1_CONN         0x0040
#define SRC2_CONN         0x0050
#define DUT_CONN          0x0060
#define INT_REF_CONN      0x0080
#define DBL_REF_CONN      0x00C0
#define STATUS_SRC1       0x0010
#define STATUS_SRC2       0x0011
#define STATUS_DUT        0x0012
#define STATUS_INT_REF    0x0013
#define STATUS_DBL_REF    0x0014
#define STATUS_UNKNOWN    0x0015
    
/* pll definitions---yury
*/ 

/* meas_sel data bits--yury
*/

#define MAIN_CLK_SEL_INT   ~0x0300
#define MAIN_CLK_SEL_EXT    0x0100
#define MAIN_CLK_SEL_MC     0x0200
#define INT_100MHZ_ON      ~0X4000
 
#define PLL_CLK_DDS_EN      0x8000 
#define DDS_CLK_SEL_INT    ~0x00C0
#define DDS_CLK_SEL_PLL     0X0040
 
#define PLL_CLK_SEL_INT    ~0X3C00
#define PLL_CLK_SEL_PMLINE  0X2000 
#define PLL_PMCLKLINE_SEL   0X0400 

#define MEAS_INT_REF       ~0X003F
#define MEAS_AC_REF         0X0008
#define MEAS_MC_REF         0X0010
#define MEAS_PLL_SIG        0X0018
#define MEAS_DDS1_SIG       0X0020
#define MEAS_DDS2_SIG       0X0028
#define MEAS_PM_PLL_REF     0X0030
#define MEAS_PMCLKS        ~0X0007


/* ext_ref_out data bits--yury
 */

#define INT_100MHZ_DIS      0x0020 

#define PLL_PMCLK_DIS       0X00BF
#define PLL_PMCLK_EN        0X0040
#define PMCLKLINE_DIS       0X00FF       
#define PMCLKLINE_EN        0X0100 

#define PM_20MHZ_OUT_DIS    0X0010
#define PM_MC_REF_OUT_EN    0X0004
#define PM_AC_REF_OUT_EN    0X0008 

#define PMCLK_MEAS_DIS     ~0X0001
#define PMCLK_MEAS_EN       0X0003
#define MEAS_CLKS_EN        0X0002  


/* fcounters_mode data bits -- yury
 */

#define SEL_MSW_FGATE       0X0001
#define SEL_LSW_FGATE       0X0002
#define SEL_MSW_FCNTR       0X0004
#define SEL_LSW_FCNTR       0X0008
#define W_MSW_FGATE         0X4010
#define W_LSW_FGATE         0X4020
#define W_MSW_FCNTR         0X4040
#define W_LSW_FCNTR         0X4080
#define START_CNTRS_MEAS    0X8000  


/* nco_mode data bits
 */

#define NCO_CHIP_SEL_ON     0X0001
#define NCO_COS_ON          0X0002
#define NCO_TWS_COMP_OFF    0X0004

//some structures in this file has double, need to WORD align it


typedef struct  
    {
    LWORD (*fn)(VOID);
    } PM_DTAB;                                  


/* pacemaker register structures and substructures
 */
typedef struct
    {
        BITFIELD2(    /* Linux Endian issue */
            BYTE stop ALIGN_BYTE,
            BYTE start ALIGN_BYTE
            )    
    } START_STOP;

typedef union
    {
    WORD stop_start ALIGN_WORD;
    START_STOP ss ALIGN_WORD_UNPACKED;
    } STARTSTOP;

typedef struct
    {
        BITFIELD2(    /* Linux Endian issue */
            BYTE gate ALIGN_BYTE,
            BYTE output ALIGN_BYTE
            )    
    } DISABLER;
                
typedef union
    {
    WORD dis_output ALIGN_WORD;
    DISABLER dis ALIGN_WORD_UNPACKED;
    } DIS_OUT;

typedef struct
    {
        BITFIELD2(    /* Linux Endian issue */
            BYTE event ALIGN_BYTE,
            BYTE inst ALIGN_BYTE
            )    
    } MIX;
    
typedef union
    {
    WORD event_inst ALIGN_WORD;
    MIX  ei ALIGN_WORD_UNPACKED;
    } EV_INST;   

typedef struct
    {
    WORD data ALIGN_WORD;
    WORD inst_29116 ALIGN_WORD;
    EV_INST evi ALIGN_WORD;   
    } EV_SEQ_RAM;
                                            
 typedef struct                             /* offset read/write */
    {                                       
    WORD        r_vector ALIGN_WORD;                   /* 00 -  r   */
    WORD        multicast ALIGN_WORD;                  /* 02 -    w */
    } CC_STR;

/*
 * The TM_STR structure is used to properly map onto the normal TM registers.
 * The address space of the PaceMaker follows the space normally reserved for TMs.
 * The names of the fields at 0x04..0x10 existed before the structure was fully
 * filled out so they were left in order to minimize the changes needed in the 
 * routines using this structure.  The structure was filled out completely so that
 * the PM_STRING would fall at the correct address by immediately following TM_STR.
 */
typedef struct
    {
    WORD        cmd_and_status ALIGN_WORD;             /* 0x00 -  r/w */
    WORD        blast_intr ALIGN_WORD;                 /* 0x02 -unused*/
    WORD        select_vector ALIGN_WORD;              /* 0x04 -    w */
    WORD        int_mask ALIGN_WORD;                   /* 0x06 -    w */
    WORD        reg_clear ALIGN_WORD;                  /* 0x08 -    w */
    WORD        vector_mode ALIGN_WORD;                /* 0x0A -    w */
    WORD        en_alarm ALIGN_WORD;                   /* 0x0C -    w */
    WORD        dis_alarm ALIGN_WORD;                  /* 0x0E -    w */
    WORD        alarm_clear ALIGN_WORD;                /* 0x10 -    w */ 
    WORD        local_gate ALIGN_WORD;                 /* 0x12 -unused*/
    WORD        global_gate ALIGN_WORD;                /* 0x14 -unused*/
    WORD        spare_1 ALIGN_WORD;                    /* 0x16 -unused*/
    WORD        spare_2 ALIGN_WORD;                    /* 0x18 -unused*/
    WORD        proc_mem_addr_hi ALIGN_WORD;           /* 0x1A -unused*/
    WORD        proc_mem_addr_lo ALIGN_WORD;           /* 0x1C -unused*/
    WORD        proc_mem_data ALIGN_WORD;              /* 0x1E -unused*/
    WORD        action_pkt_addr_hi ALIGN_WORD;         /* 0x20 -unused*/
    WORD        action_pkt_addr_lo ALIGN_WORD;         /* 0x22 -unused*/
    WORD        action_pkt_data ALIGN_WORD;            /* 0x24 -unused*/
    WORD        send_mem_addr_hi ALIGN_WORD;           /* 0x26 -unused*/
    WORD        send_mem_addr_lo ALIGN_WORD;           /* 0x28 -unused*/
    WORD        send_mem_data ALIGN_WORD;              /* 0x2A -unused*/
    WORD        rcv_mem_addr_hi ALIGN_WORD;            /* 0x2C -unused*/
    WORD        rcv_mem_addr_lo ALIGN_WORD;            /* 0x2E -unused*/
    WORD        rcv_mem_data ALIGN_WORD;               /* 0x30 -unused*/
    WORD        spare_1_addr_hi ALIGN_WORD;            /* 0x32 -unused*/
    WORD        spare_1_addr_lo ALIGN_WORD;            /* 0x34 -unused*/
    WORD        spare_1_data ALIGN_WORD;               /* 0x36 -unused*/
    WORD        spare_2_addr_hi ALIGN_WORD;            /* 0x38 -unused*/
    WORD        spare_2_addr_lo ALIGN_WORD;            /* 0x3A -unused*/
    WORD        spare_2_data ALIGN_WORD;               /* 0x3C -unused*/
    WORD        spare ALIGN_WORD;                      /* 0x3E -unused*/
    } TM_STR;

/* pll regs unions -yury */

typedef union
    {
    WORD        r_msw_fgate ALIGN_WORD;
    WORD        cpu_clk_ld_cntrs ALIGN_WORD;
    } REG1;

typedef union
    {
    WORD        r_lsw_fgate ALIGN_WORD;
    WORD        w_cntrs_mode ALIGN_WORD;
    } REG2;

typedef union
    {
    WORD        r_msw_fcntr ALIGN_WORD;
    WORD        w_meas_sel ALIGN_WORD;
    } REG3; 

typedef union
    {
    WORD        r_lsw_fcntr ALIGN_WORD;
    WORD        w_ext_ref_out ALIGN_WORD;
    } REG4;

typedef union
    {
    WORD        r_cntrs_status ALIGN_WORD;
    WORD        w_empty5 ALIGN_WORD;
    } REG5;

typedef union
    {
    LWORD   all ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                WORD    unidir ALIGN_WORD,
                WORD    bidir ALIGN_WORD
                )
        } sw_sel;
    struct
        {
              WORD    unidir ALIGN_WORD;
              WORD    bidir ALIGN_WORD;
        } hw_sel;
    } CLK_BUS_TYPE;

/*
 *  The following definitions are to be used as indexes into the 'event_status',
 *  'page', 'ed_ctr' and 'ed_ram' array fields so that the code will make more
 *  sense without having to refer to a bit map.
 *  NOTE that the 'clear_reg' array field may not be indexed this way because
 *  there is no register assigned to ALL BOARDS.
 */
#define ALL_BDS     0   /* all boards together */
#define EVENT_BD    1   /* event board */
#define COUNTER_BD  2   /* counter board */
#define CLK_GEN_BD  3   /* clock generator board */
#define SPARE_BD    4   /* spare board (rename when it has a function!) */
#define EV__CTR_BD  5   /* event and counter boards together */

/*
 *  The following definitions are meant to be used as indexes into the 'clear_reg'
 *  array field so that the code will make more sense without need of a bit map.
 */
#define EVENT_CLR   0   /* event board */                                 
#define COUNTER_CLR 1   /* counter board */                               
#define CLK_GEN_CLR 2   /* clock generator board */                       
#define SPARE_CLR   3   /* spare board (rename when it has a function!) */
#define EV__CTR_CLR 4   /* event and counter boards together */           

typedef VOLATILE struct struct_pm_string
    {
    TM_STR        tm_regs          ALIGN_WORD;           /* 00..3F - r&w */
    WORD          divide[8]        ALIGN_WORD;           /* 40+ 00 -   w */
    CLK_BUS_TYPE  clock_bus        ALIGN_WORD;           /* 40+ 10 -   w */
    DIS_OUT       disable          ALIGN_WORD;           /* 40+ 14 -   w */
    WORD          gate_sel         ALIGN_WORD;           /* 40+ 16 -   w */
    WORD          gate_sel1        ALIGN_WORD;           /* 40+ 18 -   w */
    WORD          clk_start_sel    ALIGN_WORD;           /* 40+ 1A -   w */
    WORD          clk_start_sel1   ALIGN_WORD;           /* 40+ 1C -   w */
    WORD          clk_stop_sel     ALIGN_WORD;           /* 40+ 1E -   w */
    WORD          clk_stop_sel1    ALIGN_WORD;           /* 40+ 20 -   w */
    STARTSTOP     force            ALIGN_WORD;           /* 40+ 22 -   w */
    WORD          pulses           ALIGN_WORD;           /* 40+ 24 -   w */
    WORD          enable_load      ALIGN_WORD;           /* 40+ 26 -   w */
    STARTSTOP     comp             ALIGN_WORD;           /* 40+ 28 -   w */
    WORD          polarity         ALIGN_WORD;           /* 40+ 2A -   w */
    STARTSTOP     pm_clk           ALIGN_WORD;           /* 40+ 2C -   w */
    WORD          div_clear        ALIGN_WORD;           /* 40+ 2E -   w */
    WORD          micro_data       ALIGN_WORD;           /* 40+ 30 - r/w */
    WORD          micro_inst       ALIGN_WORD;           /* 40+ 32 - r/w */
    EV_INST       evi              ALIGN_WORD;           /* 40+ 34 - r/w */
    WORD          ss_116           ALIGN_WORD;           /* 40+ 36 -   w */
    WORD          ss_10a           ALIGN_WORD;           /* 40+ 38 -   w */
    WORD          es_ctr           ALIGN_WORD;           /* 40+ 3A -   w */
    WORD          event_status[6]  ALIGN_WORD;           /* 40+ 3C -   w */
    WORD          page[6]          ALIGN_WORD;           /* 40+ 48 -   w */
    WORD          ed_ctr[6]        ALIGN_WORD;           /* 40+ 54 -   w */
    WORD          clear_reg[5]     ALIGN_WORD;           /* 40+ 60 -   w */
    WORD          calibration      ALIGN_WORD;           /* 40+ 6A -   w */
    WORD          soft_alarm       ALIGN_WORD;           /* 40+ 6C -   w */
    EV_SEQ_RAM    es_ram           ALIGN_WORD;           /* 40+ 6E - r/w */ 
    WORD          ed_ram[6]        ALIGN_WORD;           /* 40+ 74 - r/w */
    WORD          w_ee_adr_trim    ALIGN_WORD;           /* 40+ 80 -     */
    WORD          xtal_trim_dac    ALIGN_WORD;           /* 40+ 82 -     */
    WORD          clear_cntrs      ALIGN_WORD;           /* 40+ 84 -     */
    WORD          w_msw_fgate      ALIGN_WORD;           /* 40+ 86 -     */
    WORD          w_lsw_fgate      ALIGN_WORD;           /* 40+ 88 -     */
    WORD          w_msw_fcntr      ALIGN_WORD;           /* 40+ 8A -     */
    WORD          w_lsw_fcntr      ALIGN_WORD;           /* 40+ 8C -     */
    REG1          r1               ALIGN_WORD;           /* 40+ 8E -     */
    REG2          r2               ALIGN_WORD;           /* 40+ 90 -     */
    REG3          r3               ALIGN_WORD;           /* 40+ 92 -     */
    REG4          r4               ALIGN_WORD;           /* 40+ 94 -     */
    REG5          r5               ALIGN_WORD;           /* 40+ 96 -     */
    WORD          ee_prom_trim     ALIGN_WORD;           /* 40+ 98 - r/w */ 
    WORD          w_empty_cg6      ALIGN_WORD;           /* 40+ 9A -     */
    WORD          w_empty_e        ALIGN_WORD;           /* 40+ 9C -     */
    WORD          start_pll        ALIGN_WORD;           /* 40+ 9E -     */
    WORD          stop_pll         ALIGN_WORD;           /* 40+ A0 -     */
    WORD          start_dds1       ALIGN_WORD;           /* 40+ A2 -     */
    WORD          stop_dds1        ALIGN_WORD;           /* 40+ A4 -     */
    WORD          start_dds2       ALIGN_WORD;           /* 40+ A6 -     */
    WORD          stop_dds2        ALIGN_WORD;           /* 40+ A8 -     */
    WORD          w_pll_ref_div    ALIGN_WORD;           /* 40+ AA -     */
    WORD          w_byte_nco1      ALIGN_WORD;           /* 40+ AC -     */
    WORD          ld_strb_nco      ALIGN_WORD;           /* 40+ AE -     */
    WORD          w_nco1_mode      ALIGN_WORD;           /* 40+ B0 -     */
    WORD          w_dds1_range     ALIGN_WORD;           /* 40+ B2 -     */
    WORD          clear_dds1       ALIGN_WORD;           /* 40+ B4 -     */
    WORD          w_byte_nco2      ALIGN_WORD;           /* 40+ B6 -     */
    WORD          ld_strb_nco2     ALIGN_WORD;           /* 40+ B8 -     */
    WORD          w_nco2_mode      ALIGN_WORD;           /* 40+ BA -     */
    WORD          w_dds2_range     ALIGN_WORD;           /* 40+ BC -     */
    WORD          clear_dds2       ALIGN_WORD;           /* 40+ BE -     */
    WORD          w_empty4         ALIGN_WORD;           /* 40+ C0 -     */
    WORD          w_empty5         ALIGN_WORD;           /* 40+ C2 -     */
    WORD          w_empty6         ALIGN_WORD;           /* 40+ C4 -     */
    WORD          w_empty7         ALIGN_WORD;           /* 40+ C6 -     */
    WORD          w_empty8         ALIGN_WORD;           /* 40+ C8 -     */
    WORD          pll_res[11]      ALIGN_WORD;           /* 40+ CA -     */
    WORD          r_y_bus          ALIGN_WORD;           /* 40+ E0 - r   */
    WORD          junk[2]          ALIGN_WORD;           /* 40+ E2 -     */
    WORD          r_counter[8]     ALIGN_WORD;           /* 40+ E6 - r   */
    WORD          r_es_ctr         ALIGN_WORD;           /* 40+ F6 - r   */
    WORD          r_cal[2]         ALIGN_WORD;           /* 40+ F8 - r   */
    WORD          r_status         ALIGN_WORD;           /* 40+ FC - r   */
    WORD          enable_osc       ALIGN_WORD;           /* 40+ FE - w   */
    WORD          test_ref_sel     ALIGN_WORD;           /* 40+100 - w   */
    WORD          w_empty9         ALIGN_WORD;           /* 40+102 -     */
    CLK_BUS_TYPE  combo_src        ALIGN_WORD;           /* 40+104 - w   */
    WORD          ev_seq_log       ALIGN_WORD;           /* 40+108 - w   */
    WORD          rd_log_ctr       ALIGN_WORD;           /* 40+10A - r   */
    WORD          head_select      ALIGN_WORD;           /* 40+10C - w   */
    WORD          xtal_ctl_dac     ALIGN_WORD;           /* 40+10E - w   */
    WORD          enable_dbl       ALIGN_WORD;           /* 40+110 - w   */
    } PM_STRING;

#define NCO_SIZE    6   /* 48 bits loaded in 6 different bytes */

typedef struct
    {
    WORD    started ALIGN_WORD;
    WORD    nco_mode ALIGN_WORD;
    WORD    range ALIGN_WORD;
    WORD    data_type ALIGN_WORD;
    DOUBLE  data_val ALIGN_WORD;
    WORD    times_over ALIGN_WORD;
    WORD    nco_data[NCO_SIZE+1] ALIGN_WORD; /* one added to hold zero for conversion algorithm */
    } DDS_VAL_TYPE;

typedef struct
    {
    WORD    started ALIGN_WORD;
    WORD    mul ALIGN_WORD;
    WORD    div ALIGN_WORD;
    WORD    a_ctr_nib[3] ALIGN_WORD;
    WORD    n_ctr_nib[3] ALIGN_WORD;
    WORD    ref_ctr_nib[3] ALIGN_WORD;
    } PLL_VAL_TYPE;

typedef struct
    {
    WORD            divide[8] ALIGN_WORD;
    WORD            phase[8] ALIGN_WORD;
    CLK_BUS_TYPE    clock_bus ALIGN_WORD;
    DIS_OUT         disable ALIGN_WORD;
    WORD            gate_sel ALIGN_WORD;
    WORD            gate_sel1 ALIGN_WORD;
    WORD            clk_start_sel ALIGN_WORD;
    WORD            clk_start_sel1 ALIGN_WORD;
    WORD            clk_stop_sel ALIGN_WORD;
    WORD            clk_stop_sel1 ALIGN_WORD;
    WORD            tp_clk_starts ALIGN_WORD;
    WORD            preload_pipes ALIGN_WORD;
    STARTSTOP       force ALIGN_WORD;
    WORD            enable_load ALIGN_WORD;
    STARTSTOP       comp ALIGN_WORD;
    WORD            polarity ALIGN_WORD;
    STARTSTOP       pm_clk ALIGN_WORD;
    WORD            event_status[6] ALIGN_WORD;
    WORD            ev_ram_page ALIGN_WORD;
    WORD            clear_cntrs ALIGN_WORD;
    WORD            w_cntrs_mode ALIGN_WORD;
    WORD            w_meas_sel ALIGN_WORD;
    WORD            w_ext_ref_out ALIGN_WORD;
    WORD            w_empty5 ALIGN_WORD;
    WORD            w_empty6 ALIGN_WORD;
    WORD            w_empty_e ALIGN_WORD;
    DDS_VAL_TYPE    dds1 ALIGN_WORD;
    DDS_VAL_TYPE    dds2 ALIGN_WORD;
    PLL_VAL_TYPE    pll ALIGN_WORD;
    WORD            enable_osc       ALIGN_WORD;
    WORD            test_ref_sel     ALIGN_WORD;          
    WORD            pm_select        ALIGN_WORD; 
    CLK_BUS_TYPE    combo_src        ALIGN_WORD; 
    WORD            ev_seq_log       ALIGN_WORD; 
    WORD            rd_log_ctr       ALIGN_WORD;
    WORD            head_select      ALIGN_WORD;  
    WORD            xtal_ctl_dac     ALIGN_WORD;   
    WORD            enable_dbl       ALIGN_WORD;   
    } PM_IMAGE_STR;

typedef struct  
   {
   BYTE desc ALIGN_BYTE;                    /* 0 = NONE, 1 = LINE , 2 = EVENT */ 
   BYTE value ALIGN_BYTE;                   /* range 1 - 127                 */                                                                  
   } SETUP; 
                                                                 
/* answer structure(measure-statement) */

/* This struct does not seem to be used in code */
typedef struct   /*yury*/
    {
    LWORD size ALIGN_WORD;
    union
        {
            /* not used in code; no endian issue */            
        LWORD count ALIGN_WORD;
        DOUBLE freq ALIGN_WORD;
        } data;
    } PM_DATA_BUF;
  

/*  internal gate status  */
     
typedef struct
    {                                
   WORD start_evt[8] ALIGN_WORD;          /*  range 1 - 127                  */
   WORD stop_evt[8] ALIGN_WORD;           /*     ""                         */
     }  GATE_STAT;
                     
    
/* The next set of definitions are used to define the information in the PM_ALLOT_HW
 * command which is similar to that for the TM_ALLOT_PINS.  An actual structure 
 * cannot be defined because it is of variable length.  
 *
 *  There are 4 possible resource allotment sets corresponding to 'req shared',
 *           'opt shared', 'req unshared' and 'opt unshared'.
 *
 *  These resource allotment sets can be described as follows:
 *
 *      WORD    |   byte 1  |   byte 0  |
 *        0     | number of bits in set | (All unused bits in a word must be 0)
 *        1     | PM lines  | PM clocks |
 *        2     | CG conn's | CG res's  |
 *
 *          The "CG res's" map into bits as follows:
 *              |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |
 *              |DDS ref|       |       |       | CG ref|  DDS2 |  DDS1 |  PLL  |
 *
 *          The "CG conn's" map into bits as follows:
 *              |   7   |   6   |   5   |   4   |   3   |   2   |   1   |   0   |
 *              |DDS con|       |       |       |       |       |  CG ref conn  |
 *
 *  PM clocks and lines are simply encoded by bit position, clock 1 occupying bit
 *  position 0 and clock 8 occupying bit position 7.  When clocks are allotted,
 *  the associated line must also be allotted.
 *  
 *  The clock_gen_ref and dds_ref bit(s) in the resource allotment set will be
 *  set only when there is an allot statement for the clock_gen_ref without an
 *  associated connection.  This will mean that the program is allowed to alter 
 *  the reference source at runtime.  When a fixed connection has been established, 
 *  explicitly or implicitly, the information will be passed down in the next word 
 *  to indicate the required connection.  The presence of these connections is 
 *  indicated by the first word which indicates the quantity of information in the 
 *  set being processed.  
 *  The CG_ref_conn will be encoded in 2 bits using the values normally sent in the 
 *  action packet which does not use 0.  If a 0 is found, then no connection will
 *  be assumed.  
 *  The DDS_conn will be passed in the most significant bit of the byte so that its 
 *  presence can be determined by checking for its inclusion in the 'size' parameter.  
 *  A 0 will indicate connectin with CG_REF and a 1 will indicate PM_PLL.  
 *  This leaves 5 bits which can be used for a PLL_REF connection should it become 
 *  necessary.
 */     
#define PM_PLL_RES_BIT      0x01
#define PM_DDS1_RES_BIT     0x02
#define PM_DDS2_RES_BIT     0x04
#define PM_CG_REF_RES_BIT   0x08
#define PM_DDS_REF_RES_BIT  0x80

#define PM_ALL_CG_RES_BITS  0x8F

#define PM_CG_REF_CONN_BITS 0x03
#define PM_DDS_REF_CONN_BIT 0x80

#define PM_ALL_NC_RES_MASK  0x008FFFFF  /* All non-connect res's (cg, lns, clks) */
#define PM_ALL_RES_MASK     0x838FFFFF  /* All res's (con, cg, lns, clks) */

typedef union
    {
    WORD    all ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                BYTE    lines ALIGN_BYTE,
                BYTE    counters ALIGN_BYTE
                )
        } s;
    } PM_LINES_ALLOT_TYPE;

typedef union
    {
    WORD    all ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                BYTE    cg_conn_map ALIGN_BYTE,
                BYTE    cg_resources ALIGN_BYTE
                )
        } s;
    } PM_CG_ALLOT_TYPE;

typedef union
    {
    LWORD   all ALIGN_WORD;
    struct
        {
            BITFIELD2(    /* Linux Endian issue */
                PM_CG_ALLOT_TYPE    clk_gen ALIGN_WORD,
                PM_LINES_ALLOT_TYPE clocks ALIGN_WORD
                )
        } sw_s;
    struct
        {
              PM_CG_ALLOT_TYPE    clk_gen ALIGN_WORD;
              PM_LINES_ALLOT_TYPE clocks ALIGN_WORD;
        } hw_s;
    } PM_ALLOT_UNION;

#ifndef TCOS
/* Flags for en_by_gate. Initialized to EBG_OFF
 *   Gets set to EBG_ON in connect statement with enabled by gate option
 *   Gets set to EBG_DONE after gate has been turned on to prevent re-starting
 */
#define EBG_OFF  0
#define EBG_ON   1
#define EBG_DONE 2
    
typedef struct
    {        
    BYTE    gate_num[8] ALIGN_BYTE;
    BYTE    en_by_gate[8] ALIGN_BYTE;
    BYTE    start_line[8] ALIGN_BYTE;
    BYTE    stop_line[8] ALIGN_BYTE;
    OLD_BOOL    running[8] ALIGN_WORD;
    OLD_BOOL    lo[8] ALIGN_WORD;
    OLD_BOOL    hi[8] ALIGN_WORD;
    OLD_BOOL    enabled[4] ALIGN_WORD;
    } EM_CLK;

typedef struct 
    {
    BYTE   start_line[8] ALIGN_BYTE;
    BYTE   stop_line[8] ALIGN_BYTE;
    OLD_BOOL   running[8] ALIGN_WORD;
    } EM_GATE;

#endif


    
/* Special 'C++' define not needed */
/* #ifdef _LTX_CXX
 *     }
 * #endif
 */
 
#endif /* PM_DEFS_H */

