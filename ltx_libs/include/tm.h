/*             Copyright 1985, LTX Corporation
 *
 * 
 *  tm.h - TM_ROM data structures and constants
 *
 *      Revision History:
 *      11/11/91    pk      TASK FORCE ANSI, prototype pointer_to_function
 *                              fields in Gb
 *
 */
#ifndef TM_H
#define TM_H


/* ADDRESSES
 */
#define  START_LOCAL_RAM    0x400
#define  TM_TC_TALK	        0xC00000
#define  PM_RAM_ADR         0xC40000
#define  START_OF_DBX       0xF80000
#define  MINIMUM_MEMORY     0x8000

#define  START_OF_CODE      0xF00000
#define  NUM_DR_ROUTINES    14
#define  PM_RAM_SIZE        128

/* THE FOLLOWING DEFINITIONS MUST BE USED TO GENERATE tm.ah
 */
/* structure for tm global variables */
typedef struct
    {
    LWORD   gb_size;           /* sizeof Gb except gb_size */
/* tm internal states */
    WORD    tm_hs;             /* handshake copy                */
    WORD    tm_state;          /* status register copy          */
    TBOOL   dbx_in;            /* !0 => dbx is present          */
    TBOOL   code_ok;           /* !0 => rom checksum ok         */
    TBOOL   pm_ok;             /* !0 => pm circuits ok          */
    TBOOL   ram_ok;            /* !0 => no errors sizing ram    */
    WORD    cookie;            /* last cookie received          */
    WORD    cmd_cpy;           /* last command code received    */
    VOID    (*dbx_out)( TEXT *, ...);      /* ->prommed dbxout routine          */
    VOID    (*prog_start)( VOID );   /* driver loaded a this address      */
    LWORD   mem_top;           /* what ram_check found out      */
    WORD    exception_type;    /* type of exception, from hdrl  */
/* processor state area */               
    LWORD   supv_stack;
    LWORD   user_stack;                                           
    LWORD   user_pc;
    WORD    user_cc;
    LWORD   d_regs[8];
    LWORD   a_regs[7];
    LWORD   rega7;
/* temporary storage for d3-d5 and a3-a5 while dbxout is active */
    LWORD   tstk[6];
    LWORD   stk_tmp;           /* temp storage for stack ptr    */
    LWORD   (*cmd_drvrs[NUM_DR_ROUTINES])();
    LWORD   (*cookie_drvr)();
    }
    Gb ;

/* structure for tc-tm communication */
typedef struct
    {
    WORD    dma_hi;
    WORD    dma_low;
    WORD    hs;
    WORD    command;
    WORD    clr_command;
    WORD    tm_status;
    }
    Tm_tc_talk ;

#define CLR_CMD_REG     (tm_tc_talk->clr_command = 1)


#endif  /* TM_H */
