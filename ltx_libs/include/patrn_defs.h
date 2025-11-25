/*
 *             Copyright 1991, LTX Corporation, Westwood, MA
 * 
 * patrn_defs.h  --  contains constants, and macros for the Digital
 *                   Editor/Compiler
 * NOTE:                                
 *
 *  05-14-96  Ken   Added #define DP_OP_SRCCONT  23
 *  04-07-93  Ken   Added SHD_ENABLED for wcm values
 *  03-19-93  JHP   Added comments to TLOOP, TEACH, and LEARN
 *  06-18-91  EYM   Created the file from patrn.h
 */
                 
/************************************************************************
 *                                                                      *
 *  Generic Pattern defines                                             *
 *                                                                      *
 ************************************************************************
 */

#ifndef PATRN_DEFS_H 
#define PATRN_DEFS_H 

/*  Required for C++ V2.0  */
#ifdef  _LTX_CXX
    extern "C" {
#endif


#define     NO_VCT_LWORDS   5       /* Set for 256 pins                            */
#define     NO_CODE_LWORDS  6     
#define     MAX_WCM_MEMORY  4096    /* Set for 4096 waveform control addresses    */
#define     MAX_VWCM_HASH   1037    /* A prime number of vwcm entries in the vwcm hash table */

#define FORMAT_UNSPECIFIED  01  /* Unspecified format in a VWCM entry */
/* 
Format B is assumed to immediately follow format A for purposes of easy comparison                             
*/

#define A_PAT_SOURCE_MASK   0x10            /* Pattern source for format on A side of pin n */
#define A_SHD_ENABLE_MASK   0x20            /* SHD enable for A side of pin n */
#define B_PAT_SOURCE_MASK   0x01            /* Pattern source for format on B side of pin n */
#define B_SHD_ENABLE_MASK   0x02            /* SHD enable for B side of pin n */

#ifndef PI
#define PI 3.14159265                       /* Needed for vms8 compilation */
#endif

/************************************************************************
 *                                                                      *
 *     Waveform Control Memory Defintions                               *
 *                                                                      *
 ************************************************************************
 */

#define NO_FORMAT       0x8000      /* used to indicate a NULL format has been specified */
#define DR_DEFAULT_FMT  TEACH_DEFAULT
#define DR_DEF_EDGE     0xF0

/*...........................................................
 :                                                          :
 :    Driver on/off Field             ---- ---- ---- ---X   :
 :                                                          :
 :..........................................................:
 */

#define DRIVER_OFF      0x0000      /* format off for drive and format masked for compare */
#define DRIVER_ON       0x0001      /* all formats not meeting condition 1 */

/*...........................................................
 :                                                          :
 :    Driver Format Field             ---- XXXX ---- ----   :
 :                                                          :
 :..........................................................:
 */

#define DR_NO_CHG       0x0000      /*                                      - no_change     */
#define DR_NO_CHGX      0x0100      /*                                      - ami_change    */
#define DR_SBC          0x0200      /*                                      - sbc           */
#define DR_ISBC         0x0300      /*                                      - isbc          */
#define DR_NRZ          0x0400      /*                                      - nrz           */
#define DR_INRZ         0x0500      /*                                      - inrz          */
#define DR_MNCH         0x0600      /*                                      - manchester    */
#define DR_IMNCH        0x0700      /*                                      - imanchester   */
#define DR_SNRZ         0x0800      /*                                      - snrz          */
#define DR_ISNRZ        0x0900      /*                                      - isnrz         */
#define DR_PWM          0x0A00      /*                                      - pwm           */
#define DR_IPWM         0x0B00      /*                                      - ipwm          */
#define DR_RZ           0x0C00      /*                                      - rz            */
#define DR_IRZ          0x0D00      /*                                      - irz           */
#define DR_RO           0x0E00      /*                                      - ro            */
#define DR_IRO          0x0F00      /*                                      - iro           */
                      
/*...........................................................
 :                                                          :
 :    Comparator Format Field         ---- XXX0 ---- ----   :
 :                                                          :
 :..........................................................:
 */

#define CMP_DEFAULT_FMT TEACH_DEFAULT | CMP_MASKED 
#define CMP_DEF_EDGE    0xF0
#define CMP_MASKED      0x01

/* Compare Format    */

#define CM_NO_FAIL      0x0000      /* Default                              - no_fail       */
#define CM_FLOAT        0x0200      /*                                      - float         */
#define CM_LOG          0x0400      /*                                      - logic         */
#define CM_LOG_FLT      0x0600      /*                                      - logic_float   */
#define CM_HI           0x0800      /*                                      - hi            */
#define CM_LO           0x0A00      /*                                      - lo            */
#define CM_DATA         0x0C00      /*                                      - data          */
#define CM_IDATA        0x0E00      /*                                      - idata         */

/* Alternate names for formats for dual pins */

#define CM_IDATA_TS     0x0400      /* synonym for logic                    - idata_ts      */
#define CM_DATA_TS      0x0600      /* synonym for logic_float              - data_ts       */
#define CM_TS_DATA      0x0800      /* synonym for hi                       - ts_data       */
#define CM_TS_IDATA     0x0A00      /* synonym for lo                       - ts_idata      */
#define CM_DATA_X       0x0C00      /* synonym for data                     - data_transition */
#define CM_IDATA_X      0x0E00      /* synonym for idata                    - idata_transition */

/*...........................................................
 :                                                          :
 :    Data Source Field               ---- ---- ---- XXX-   :
 :                                                          :
 :..........................................................:
 */

#define DATA_Z          0x0000  /* static bit z                         - source z          */
#define DATA_CPM        0x0002  /* CPM                                  - source cpm        */
#define DATA_SER        0x0004  /* Send data (serial) or teach data     - source serial     */
#define DATA_APG        0x0006  /* APG                                  - source apg        */
#define DATA_LSSD       0x0008  /* LSSD-data                            - source lssd       */
#define DATA_DPM        0x000A  /* DPM                                  - source dpm        */
#define DATA_SHARE      0x000C  /* SHARE-DATA                           - source shift      */
#define DATA_SHR_DA     0x000E  /* SHARE-DATA and SHARE-DA              - source share      */
#define SOURCE_MASK     0x000E  /* Mask to obtain entire source field */


/*...........................................................
 :                                                          :
 :    Edge Mask Field                 ---- ---- XXXX ----   :
 :                                                          :
 :..........................................................:
 */

#define EDGE_MSK        0xF0
#define EDGE_1          0x10    /*                                      - edge 1 enabled    */
#define EDGE_2          0x20    /*                                      - edge 2 enabled    */
#define EDGE_3          0x40                            /* ... */
#define EDGE_4          0x80                            /* ... */
#define EDGE_5          0x10                            /* ... */
#define EDGE_6          0x20                            /* ... */
#define EDGE_7          0x40                            /* ... */
#define EDGE_8          0x80                            /* ... */

                      

/*...........................................................
 :                                                          :
 :    Teach/Learn Format Field        -XXX ---- ---- ----   :
 :                                                          :
 :..........................................................:
 */

/*
 *  The following definitions refer to the offsets within the WCM as stored in the
 *  compiler.  These masks should be right shifted by 12 when creating the actual
 *  values to be sent to the hardware
 */

#define TLOOP           0x1000  /* tloop Active low            */
#define TEACH           0x2000  /* teach Active low            */
#define LEARN           0x4000  /* learn Active high           */

#define TEACH_DEFAULT   0x3000  /* Since they are active low, these bits should be 1
                                   by default */
#define TEACH_POS_SENSE_MASK    LEARN
#define TEACH_NEG_SENSE_MASK    (TEACH | TLOOP)

/*...........................................................
 :                                                          :
 :    SHD Enabled Format Field        X--- ---- ---- ----   :
 :                                                          :
 :..........................................................:
 */

#define SHD_ENABLED     0x8000                                                                

/*
 ********************************************************************************
 *******************************    Constants    ********************************
 ********************************************************************************
 */

#define FORMAT_A        0x00
#define FORMAT_B        0x01

#define PPF_A           0x01
#define PPF_B           0x02

#define PPF_CMP         0x00
#define PPF_DRV         0x01

#define     FMT_FLAG        1
#define     PIN_FLAG        2
#define     TERMINATE_FLAG  3

/* ------------------ Drive Tristate, static format and Load Values  -------------------*/

#define DP_TRI_DEF      0x01
#define DP_LD_DEF       0x02
#define DP_CMP_DEF      0x04
#define DP_NOF_DEF      0x08
#define DP_STATIC_DEF   0x10
#define DP_DRIVER_DEF   0x20

/* Tristate  */

#define TRI_NRZ4        0x00
#define TRI_NRZ         0x01
#define TRI_ARZ         0x02
#define TRI_FRZ         0x03
#define TRI_ACT0        0x04
#define TRI_ACT1        0x05
#define TRI_DRV_ON      0x06
#define TRI_DRV_OFF     0x07                            

#define STATIC_HIGH     0x01
#define STATIC_LOW      0x02
#define STATIC_CLKHI12  0x03
#define STATIC_CLKLO12  0x04
#define STATIC_CLKHI34  0x05
#define STATIC_CLKLO34  0x06
#define STATIC_CLKHI1234 0x07
#define STATIC_CLKLO1234 0x08

#define LD_ON           0x00
#define LD_OFF          0x01
#define LD_NORM         0x02
#define LD_INV          0x03
#define LD_TERM_LO      0x04
#define LD_TERM_HI      0x05
#define LD_TERM_ECL     0x06
#define LD_TERM_TTL     0x07

/* ------------------ COMPARE Mode and NoFail  -------------------*/

#define CMP_EDGE        0x04
#define CMP_WINDOW      0x05
#define CMP_INTERVAL    0x06

#define CMP_NO_FAIL     0x01
#define CMP_ENB_FAIL    0x00
#define CMP_UNDEFINED   0x80

/* Compare Invert       ---X----    */

#define CMP_NO_INV      0x00  /* Default */
#define CMP_INV         0x10

/* ------------------ PIN FUNCTION DEFINITIONS  -------------------*/

#define DEFAULT_PIN_FCT 0x00

/*
 ********************************************************************************
 ******************************* SPG Compilation ********************************
 ********************************************************************************
 */

#define SPG_OP_STEP     0x01
#define SPG_OP_MOVE_ADR 0x02
#define SPG_OP_LAU      0x03
#define SPG_OP_LAL      0x04
#define SPG_OP_TBIT     0x05
#define SPG_OP_TWORD    0x06
#define SPG_OP_RESUME   0x07
#define SPG_OP_PAUSE    0x08
#define SPG_OP_MASK     0x0F

#define SPGS_DEFAULT    0x00

#define SPGS_STEP       0x04
#define SPGS_MOVE_ADR   0x08
#define SPGS_LAU        0x01
#define SPGS_LAL        0x02
#define SPGS_PAUSE      0x0F
#define SPGS_RESUME     0x0E

#define SPGR_DEFAULT    0x00

#define SPGR_STEP       0x04
#define SPGR_MOVE_ADR   0x08
#define SPGR_LAU        0x01
#define SPGR_LAL        0x02
#define SPGR_TBIT       0x10
#define SPGR_TWORD      0x20
#define SPGR_PAUSE      0x0F
#define SPGR_RESUME     0x0E

/*
 ********************************************************************************
 *******************************      Opcodes    ********************************
 ********************************************************************************
 */
#define DP_OP_NOP       1
#define DP_OP_COND      2
#define DP_OP_CINT      3
#define DP_OP_JSR       4
#define DP_OP_CJSR      5
#define DP_OP_JMP       6
#define DP_OP_CJMP      7
#define DP_OP_INTL      8
#define DP_OP_RPT       9
#define DP_OP_LDAU     10
#define DP_OP_LDAL     11
#define DP_OP_LAA      12
#define DP_OP_SHD      13
#define DP_OP_WCM      14
#define DP_OP_FLAG     15
#define DP_OP_MODE     16
#define DP_OP_LC1      17
#define DP_OP_LC2      18
#define DP_OP_LC3      19
#define DP_OP_LC4      20
#define DP_OP_RET      21
#define DP_OP_CRET     22
#define DP_OP_POP      23
#define DP_OP_DC1      24
#define DP_OP_DC2      25
#define DP_OP_DC3      26
#define DP_OP_DC4      27
#define DP_OP_SDP      28
#define DP_OP_SDPE     29
#define DP_OP_SAP      30
#define DP_OP_TSS      31
#define DP_OP_MDA      32
#define DP_OP_SEQ      33
#define DP_OP_JMP_D    34                 
#define DP_OP_CJMP_D   35
#define DP_OP_JMPS     36 
#define DP_OP_CJMPS    37
#define DP_OP_FOR_D    38
#define DP_OP_LOOP     39
#define DP_OP_DECR     40
#define DP_OP_LOAD_D   41
#define DP_OP_SET      42
#define DP_OP_SMPG     43
#define DP_OP_SLOC     44
#define DP_OP_SCOND    45
#define DP_OP_PRS      46
#define DP_OP_ESJSR    47
#define DP_OP_DSJSR    48
#define DP_OP_JSRI     49
#define DP_OP_SM0      50
#define DP_OP_SM1      51
#define DP_OP_SMS      52
#define DP_OP_SMSI     53
#define DP_OP_PXDL     54
#define DP_OP_PXDU     55

#define DP_OP_SYNSTA    1
#define DP_OP_SYNLDA    2
#define DP_OP_SYNFFL    3
#define DP_OP_SYNFFP    4
#define DP_OP_SYNMSK    5
#define DP_OP_SYNSDS    6
#define DP_OP_SYNSDC    7
#define DP_OP_SHIFT     8
#define DP_OP_SDATA0    9
#define DP_OP_SDATA1   10
#define DP_OP_JTRSTA   11
#define DP_OP_JTRLDA   12
#define DP_OP_JTRINC   13
#define DP_OP_SYNST    14
#define DP_OP_SYNSP    15
#define DP_OP_DIGSTA   16
#define DP_OP_DIGCNT   17
#define DP_OP_DSPCMD   18
#define DP_OP_DIGDIV   19
#define DP_OP_DIGST    20
#define DP_OP_DIGSP    21
#define DP_OP_DIGMEAS  22
#define DP_OP_SRCCONT  23
 
/*
 ********************************************************************************
 ******************      Conditions for Control pattern microcode    ************
 ********************************************************************************
 */
                
/* These names are the hardware names for the conditionals, and the CADENCE
   syntax names could be different.  These values are placed into IGDAT when
   the sel cond bit is set for the 
   
    The normal values are used with the COND instruction and the INT
    values are used with the SCOND instruction.  The values are retrieved from
    two arrays defined in dp_asm.c, and the order is IMPORTANT any change in 
    ordering must be reflected in a change to the array initializers in dp_asm.c
*/                                                                              

#define DP_COND_NZC1              1
#define DP_COND_NRM_NZC1       0x80
#define DP_COND_INT_NZC1     0x8000

#define DP_COND_NZC2              2
#define DP_COND_NRM_NZC2       0x81
#define DP_COND_INT_NZC2     0x8100

#define DP_COND_NZC3              3
#define DP_COND_NRM_NZC3       0x82
#define DP_COND_INT_NZC3     0x8200

#define DP_COND_NZC4              4
#define DP_COND_NRM_NZC4       0x83
#define DP_COND_INT_NZC4     0x8300


#define DP_COND_F1                5
#define DP_COND_NRM_F1         0x84
#define DP_COND_INT_F1       0x8400
                               

#define DP_COND_F2                6
#define DP_COND_NRM_F2         0x85
#define DP_COND_INT_F2       0x8500

#define DP_COND_F3                7
#define DP_COND_NRM_F3         0x86
#define DP_COND_INT_F3       0x8600

#define DP_COND_F4_INTRUPT        8
#define DP_COND_NRM_F4_INTRUPT 0x87
#define DP_COND_INT_F4_INTRUPT  0x8700

#define DP_COND_FAIL0             9
#define DP_COND_NRM_FAIL0      0x88
#define DP_COND_INT_FAIL0  0x8800

#define DP_COND_FAIL1            10
#define DP_COND_NRM_FAIL1      0x89
#define DP_COND_INT_FAIL1    0x8900

#define DP_COND_FAIL2            11
#define DP_COND_NRM_FAIL2      0x8a
#define DP_COND_INT_FAIL2    0x8a00

#define DP_COND_FAIL3            12
#define DP_COND_NRM_FAIL3      0x8b
#define DP_COND_INT_FAIL3    0x8b00

#define DP_COND_VIOLATION1       13
#define DP_COND_NRM_VIOLATION1 0x8c
#define DP_COND_INT_VIOLATION1 0x9800

#define DP_COND_VIOLATION2       14
#define DP_COND_NRM_VIOLATION2 0x8d
#define DP_COND_INT_VIOLATION2 0x9900

#define DP_COND_APGF             15
#define DP_COND_NRM_APGF       0x8e
#define DP_COND_INT_APGF     0x9a00

#define DP_COND_DPA_BRANCH       16
#define DP_COND_NRM_DPA_BRANCH 0x8f   
#define DP_COND_INT_DPA_BRANCH 0x9b00

#define DP_COND_EVENT            17
#define DP_COND_NRM_EVENT      0x90
#define DP_COND_INT_EVENT    0x9c00

#define DP_COND_PG_COND1         18
#define DP_COND_NRM_PG_COND1   0x91
#define DP_COND_INT_PG_COND1 0x9100

#define DP_COND_PG_COND2         19
#define DP_COND_NRM_PG_COND2   0x92
#define DP_COND_INT_PG_COND2 0x9200

#define DP_COND_PG_COND3         20
#define DP_COND_NRM_PG_COND3   0x93
#define DP_COND_INT_PG_COND3 0x9300

#define DP_COND_SMATCH1          21
#define DP_COND_NRM_SMATCH1    0x9c
#define DP_COND_INT_SMATCH1  0x9500

#define DP_COND_SMATCH2          22
#define DP_COND_NRM_SMATCH2    0x9d
#define DP_COND_INT_SMATCH2  0x9600

#define DP_COND_SMATCH3          23
#define DP_COND_NRM_SMATCH3    0x9e
#define DP_COND_INT_SMATCH3  0x9700

#define DP_COND_SMATCH4          24
#define DP_COND_NRM_SMATCH4    0x9f
#define DP_COND_INT_SMATCH4  0x9d00

#define DP_COND_PM_CLOCK1        25
#define DP_COND_NRM_PM_CLOCK1  0x98
#define DP_COND_INT_PM_CLOCK1  0x98

#define DP_COND_PM_CLOCK2        26
#define DP_COND_NRM_PM_CLOCK2  0x99
#define DP_COND_INT_PM_CLOCK2  0x99

#define DP_COND_PM_CLOCK3        27
#define DP_COND_NRM_PM_CLOCK3  0x9a
#define DP_COND_INT_PM_CLOCK3  0x9a

#define DP_COND_PM_CLOCK4        28
#define DP_COND_NRM_PM_CLOCK4  0x9b
#define DP_COND_INT_PM_CLOCK4  0x9b

#define DP_COND_PLL_LOCK         29
#define DP_COND_NRM_PLL_LOCK   0x94
#define DP_COND_INT_PLL_LOCK 0x9400

#define DP_COND_LATE_MATCH       30
#define DP_COND_NRM_LATE_MATCH 0x95
#define DP_COND_INT_LATE_MATCH 0x95

#define DP_COND_HIGH             31
#define DP_COND_NRM_HIGH       0x96
#define DP_COND_INT_HIGH       0x96

#define DP_COND_CONT             32
#define DP_COND_NRM_CONT       0x97
#define DP_COND_INT_CONT       0x97

#define DP_COND_JSRI			 33
#define DP_COND_NRM_JSRI		0x8e00
#define DP_COND_INT_JSRI		0x8e00

#define DP_COND_INT_ENABLE      0x4000

/*
Modes for control pattern microcode
*/

#define DP_MODE_IFL_MATCH   0x0003
#define DP_MODE_TCI         0x0030
#define DP_MODE_SWC         0x00c0
#define DP_MODE_IFL         0x0300
#define DP_MODE_STFAIL      0x6000
#define DP_MODE_STOP        0x8000

/*
Flags for control pattern microcode 
*/
#define DP_FLAG_F1          0x0003
#define DP_FLAG_F2          0x000c
#define DP_FLAG_F3          0x0030
#define DP_FLAG_F4_INTRUPT  0x00c0
#define DP_FLAG_CONT        0x0300
#define DP_FLAG_PG_FLAG1    0x0c00
#define DP_FLAG_SPARE       0x3000
#define DP_FLAG_APGF        0xc000


/* Values for the AM 29C111 sequencer opcodes defined in terms of our mneomonics.
   The sequencer mnuemonics are in the comment field  */

#define SEQUENCER_GOTO      0x00
#define SEQUENCER_CALL      0x01        
#define SEQUENCER_EXIT_D    0x02
#define SEQUENCER_ENDFOR_D  0x03
#define SEQUENCER_ENDLOOP   0x0c
#define SEQUENCER_CALL_CO   0x0d
#define SEQUENCER_RETURN    0x0E                
#define SEQUENCER_JMPS      0x0f

#define SEQUENCER_OP_MASK   0x0F
#define SEQUENCER_CONDITIONAL_MASK          0x00
#define SEQUENCER_CONDITIONAL_NEG_MASK      0x10
#define SEQUENCER_UNCONDITIONAL_MASK        0x20  
#define SEQUENCER_SPECIAL_MASK              0x30 
#define SEQUENCER_CLASS_MASK                0x30

#define SEQUENCER_SPECIAL_CONTINUE  0x30
#define SEQUENCER_SPECIAL_FOR_D     0x31
#define SEQUENCER_SPECIAL_DECR      0x32
#define SEQUENCER_SPECIAL_LOOP      0x33
#define SEQUENCER_SPECIAL_POP_D     0x34
#define SEQUENCER_SPECIAL_PUSH_D    0x35
#define SEQUENCER_SPECIAL_RESET_SP  0x36
#define SEQUENCER_SPECIAL_POP       0x38
#define SEQUENCER_SPECIAL_PUSH_C    0x39
#define SEQUENCER_SPECIAL_SWAP      0x3a
#define SEQUENCER_SPECIAL_PUSH_C_LOAD_D 0x3b
#define SEQUENCER_SPECIAL_LOAD_D    0x3c    
#define SEQUENCER_SPECIAL_SET       0x3e
#define SEQUENCER_SPECIAL_CLEAR     0x3f

/* Values for the SDP field of WORD2 */
#define SDP_NOP     0x00  /* Do nothing */
#define SDP_SDPE    0x01  /* SDPE instruction */
#define SDP_SDP     0x02  /* SDP instruction */
#define SDP_SHD     0x03  /* SHD instruction */

/* Values for the shift field of WORD4 */
#define SHIFT_NOP   0x03    /* do nothing */
#define SHIFT_LOAD0 0x00    /* Load shift 0 */
#define SHIFT_POS   0x02    /* Shift positive */
#define SHIFT_LOAD1 0x04    /* Load shift 1 */
#define SHIFT_NEG   0x06    /* Shift negative */

/* Values encoded into the cpy_sel field */

#define CPY_NOP     0x00
#define CPY_SYNSTA  0x01
#define CPY_SYNMSK  0x02
#define CPY_JTRSTA  0x03
#define CPY_DIGDIV  0x04
#define CPY_DSPCMD  0x05
#define CPY_DIGSTA  0x06
#define CPY_DIGCNT  0x07


#define TYPE1_CONFLICT  0x01
#define SDATA_CONFLICT  0x02
#define SYN_CONFLICT    0x04

#define VMS8_PIN    0x8000
#define VMS20_PIN   0x4000
#define CPM_PIN     0x2000
#define SPGR_PIN    0x1000
#define SPGS_PIN    0x0800
#define PIN_MASK    0xF800
                    

#ifdef  _LTX_CXX
    }
#endif

#endif /* patrn_defs_h */
