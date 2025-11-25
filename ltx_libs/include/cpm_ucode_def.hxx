#ifdef CLASS_DOC 
 
NAME
    Control pattern microcode definitions (cpm_ucode_defs.hxx)  
 
BASE CLASS 
    none

SYNOPSIS 

DATA TYPES 

    Nothing special

DESCRIPTION

    This file contains the definition of the bit fields used in the compilation of 
    CPM vectors.

METHODS 
        
NOTES 

REVISION HISTORY 

 *  09-02-94    Ken     Fixed Sun Alignment problems
    03-29-94    alski   Added ALIGN_WORD to structs.
    09-06-91    EYM     Moved in CPM_UCODE_ENTRY portion of CPM_UCODE
                        from cpm_ucode.hxx
    06-12-91    Ken     Created from cpm_vect.hxx

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef CPM_UCODEDEFHXX 
#define CPM_UCODEDEFHXX
 
#define MAX_PINS    288
 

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

#define SEQ_GOTO                0x00
#define SEQ_CALL                0x01        
#define SEQ_EXIT_D              0x02
#define SEQ_ENDFOR_D            0x03
#define SEQ_ENDLOOP             0x0c
#define SEQ_CALL_CO             0x0d
#define SEQ_RETURN              0x0E                
#define SEQ_JMPS                0x0f

#define SEQ_OP_MASK             0x0F
#define SEQ_COND_MASK           0x00
#define SEQ_COND_NEG_MASK       0x10
#define SEQ_UNCOND_MASK         0x20  
#define SEQ_SPEC_MASK           0x30 
#define SEQ_CLASS_MASK          0x30

#define SEQ_SPEC_CONTINUE       0x30
#define SEQ_SPEC_FOR_D          0x31
#define SEQ_SPEC_DECR           0x32
#define SEQ_SPEC_LOOP           0x33
#define SEQ_SPEC_POP_D          0x34
#define SEQ_SPEC_PUSH_D         0x35
#define SEQ_SPEC_RESET_SP       0x36
#define SEQ_SPEC_POP            0x38
#define SEQ_SPEC_PUSH_C         0x39
#define SEQ_SPEC_SWAP           0x3a
#define SEQ_SPEC_PUSH_C_LOAD_D  0x3b
#define SEQ_SPEC_LOAD_D         0x3c    
#define SEQ_SPEC_SET            0x3e
#define SEQ_SPEC_CLEAR          0x3f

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




struct cpm_ucode_entry
    {
    /* Word 0: */
    WORD    igdat:16 ALIGN_WORD;           /* First field in the Control microcode  */
 
    /*Word 1: */
    WORD    loop_start:1 ALIGN_WORD;       /* Loop start field  */
    WORD    mode:1;             /* Mode field  */
    WORD    flag:1;             /* flag field  */
    WORD    smpg:1;             /* Serial Match page number  */
    WORD    load_intr:1;        /* Load interrupt field     */
    WORD    sdp:2;              /* SDP, SDPE, SHD instructions coded  */

        /* Load Counters */
    WORD    load_ctr1:1;            /* Load counter 1 active high  */
    WORD    load_ctr1_active_low:1; /* Load counter 1 active low  */
    WORD    load_ctr2_active_low:1; /* Load counter 2 active low  */
    WORD    load_ctr3_active_low:1; /* Load counter 3 active low  */
    WORD    load_ctr4_active_low:1; /* Load counter 4 active low  */

        /* Decrement counters  */
    WORD    decr_ctr1_active_low:1; /* Decrement counter 1 active low  */
    WORD    decr_ctr2:1;            /* Decrement counter 2  */
    WORD    decr_ctr3:1;            /* Decrement counter 3  */
    WORD    decr_ctr4:1;            /* Decrement counter 4 active low  */

    /*WORD 2: */
    WORD    expr:1 ALIGN_WORD;                 /* Spare field - used by compiler to  */
                                                   /* indicate that igdat is an expression  */
                                                   /* table index, rather than a constant */
    WORD    sap:1;
    WORD    wcm:1;
    WORD    pe_dpa:1;
    WORD    laa:1;
    WORD    label_ref:1;            /* Spare Field - Used by compiler to */
                                                   /*    indicate that the igdat field is */
                                                   /*    a label reference rather than an */
                                                   /*    expression table index or constant */
    WORD    ldal:1;                 /* Load lower word of dpm address */
    WORD    ldau:1;                 /* Load upper word of dpm address */
    WORD    sel_cond:1;
    WORD    burst:1;    

    WORD    igins_seq:6;            /* Opcode encoding for the sequencer goes here (jmps, jsr, etc.)  */

    /*WORD 3: */
    WORD    spare1:10 ALIGN_WORD;         /* Ten spare bits  */
    WORD    tss:2;                        /* Value for the tss instruction  */
    WORD    spare2:1;                     /* Spare field  */

    WORD    shift:3;                /* Shift coded  */

    /*WORD 4: */
    WORD wca_cpa ALIGN_WORD;                       /* index into WCM table  */
    };


 
typedef struct cpm_ucode_entry CPM_UCODE_ENTRY;


#endif

