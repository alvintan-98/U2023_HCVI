/*             Copyright 1985, LTX Corporation
 *
 * 
 *  tm_rom.h - TM_ROM data structures and constants
 *
 *  Revision History:
 *      
 *  97-11-17	pk	include vxFudge.h if we haven't included tm_arch.h (until all
 *				TM code includes tm_arch.h, we need this
 *  01/04/95    bkd     Fixed Gb struct: TBOOLs require ALIGN_BYTE, not ALIGN_WORD.
 *  10/05/94    bkd     Added ALIGN_BYTE and ALIGN_WORD macros to enable correct
 *                          struct alignment on SUNs.
 *  11/21/91    SKIP    Added new type VOID (*COOKIE_DRVR_FPTR)(WORD) for cookie_drvr
 *                          field in Gb structure. The old field definition  of
 *                          of LWORD *(cookie_drvr)() is incompatable with the 
 *                          declaration of VOID exec_cookie(WORD cookie_no) in
 *                          the tool box. (ANSI TASK FORCE)
 *  11/11/91    pk      TASK FORCE ANSI, prototype pointer_to_function
 *                          fields in Gb
 */


#ifndef TM_ROM_H
#define TM_ROM_H

#include "include/ltx_std.h"

#ifndef TM_ARCH_H
#endif

/* ADDRESSES
 */
#ifndef VXWORKS
#define  START_LOCAL_RAM    	0x400
#endif	/* VXWORKS */

#define  TM_TC_TALK		(CBUS_BASE | 0xC00000)
#define  PM_RAM_ADR         	(CBUS_BASE | 0xC40000)

#ifndef VXWORKS
#define  START_OF_DBX       	0xF80000
#define  MINIMUM_MEMORY     	0x8000

#define  START_OF_CODE      	0xF00000
#define  NUM_DR_ROUTINES    	14
#define  PM_RAM_SIZE        	128
#endif	/* VXWORKS */

/* THE FOLLOWING DEFINITIONS MUST BE USED TO GENERATE tm.ah
 */

/*cookie dispatcher pointer definition*/

#ifndef BLT_MAH
typedef VOID (*COOKIE_DRVR_FPTR)(WORD);
#endif

/* structure for tm global variables */

#ifdef __cplusplus

#endif
typedef struct
    {
    LWORD   gb_size ALIGN_WORD;           /* sizeof Gb except gb_size */

    WORD    tm_hs ALIGN_WORD;             /* handshake copy                    */
    WORD    tm_state ALIGN_WORD;          /* status register copy              */
    TBOOL   dbx_in ALIGN_BYTE;            /* !0 => dbx is present              */
    TBOOL   code_ok ALIGN_BYTE;           /* !0 => rom checksum ok             */
    TBOOL   pm_ok ALIGN_BYTE;             /* !0 => pm circuits ok              */
    TBOOL   ram_ok ALIGN_BYTE;            /* !0 => no errors checking ram      */
    WORD    cookie ALIGN_WORD;            /* last cookie received              */
    WORD    cmd_cpy ALIGN_WORD;           /* last command code received        */
#ifndef VXWORKS	
    VOID    (*dbx_out)( TEXT *, ...) ALIGN_WORD;      /* ->prommed dbxout routine          */
#else	/* VXWORKS */
    int    (*dbx_out) (const char *, ...) ALIGN_WORD;	
#endif	/* VXWORKS */	
    VOID    (*prog_start)( VOID ) ALIGN_WORD;   /* driver loaded a this address      */
    WORD    loaded ALIGN_WORD;            /* !0 => driver loaded since reset   */
    LWORD   mem_top ALIGN_WORD;           /* what ram_check found out          */

/* fault/alarm processing data
 */
    LWORD   err_code ALIGN_WORD;          /* LTX style driver error code       */
    LWORD  *more ALIGN_WORD;              /* !0 => more error data @here       */
    TEXT   *err_msg ALIGN_WORD;           /* !0 => driver error message        */
    LWORD   flags ALIGN_WORD;             /* 'Action required of TC' flags     */

/* processor state area for stack dumps on unexpected exceptions
 */                                          
    WORD    exception_type ALIGN_WORD;    /* type of exception, from hdlr      */
    LWORD   supv_stack ALIGN_WORD;
    LWORD   user_stack ALIGN_WORD;                                           
    LWORD   user_pc ALIGN_WORD;
    WORD    user_cc ALIGN_WORD;
    LWORD   d_regs[8] ALIGN_WORD;
    LWORD   a_regs[7] ALIGN_WORD;
    LWORD   rega7 ALIGN_WORD;
/* temporary storage for d3-d5 and a3-a5 while dbxout is active
 */
    LWORD   tstk[6] ALIGN_WORD;
    LWORD   stk_tmp ALIGN_WORD;           /* temp storage for stack ptr    */

#ifndef VXWORKS	
    VOID   (*cmd_drvrs[NUM_DR_ROUTINES])(VOID) ALIGN_WORD;
#endif	/* VXWORKS */
	
#ifdef ANSI_OBSOLETE
    LWORD   (*cookie_drvr)(VOID) ALIGN_WORD;
#else
    COOKIE_DRVR_FPTR cookie_drvr ALIGN_WORD;
#endif

/* pointer to diagnostic information, headed by LWORD length, which
 * will be formatted as desired by the diagnostic code which generated
 * the information.
 */
    LWORD  *diag_com ALIGN_WORD;
    }
    Gb ;
#ifdef __cplusplus

#endif

/* structure for tc <-> tm communication
 */
typedef struct
    {
    WORD    dma_hi ALIGN_WORD;         /* processor memory address counter  0 */
    WORD    dma_low ALIGN_WORD;
    WORD    hs ALIGN_WORD;             /* tm->tc handshake register         4 */
    WORD    command ALIGN_WORD;        /* tc->tm command register           6 */
    WORD    clr_command ALIGN_WORD;    /* write here to clear ^             8 */
    WORD    tm_status ALIGN_WORD;      /* tm->tc status register            A */
    WORD    no_regs ALIGN_WORD;        /* unused addresses                  C */
    WORD    rst_al_clr ALIGN_WORD;     /* resets TC cleared flag            E */
    WORD    set_alarm ALIGN_WORD;      /* writing here sets SW alarm latch 10 */
    WORD    clr_alarm ALIGN_WORD;      /* writing here clears SW alm latch 12 */
    WORD    rd_alarm ALIGN_WORD;       /* reading here shows whether TC    14 */
                                       /* has issued cleared alarms           */
    }
    Tm_tc_talk ;

/*  This bit definition is for the flag telling when the TC has
 *  cleared alarms.
 */
#define TC_ALARMS_CLEARED   0x0002

/* the idle mask for TM_ROM is only TM_RDY and TM_MEM_RDY_BIT
 */
#define TM_ROM_IDLE_MASK 0x0089

#ifndef VXWORKS
#define CLR_CMD_REG     (tm_tc_talk->clr_command = 1)
#else	/* VXWORKS */

#define CLR_CMD_REG		{(tm_tc_talk->clr_command = 1); EIEIO_SYNC;}
#define SET_HS_REG(_val)	{(tm_tc_talk->hs = gb->tm_hs = _val); EIEIO_SYNC;}
#define SET_STS_REG(_val)	{(tm_tc_talk->tm_status = gb->tm_state = _val); EIEIO_SYNC;}
#define OR_STS_REG(_val)	{(tm_tc_talk->tm_status = gb->tm_state |= _val); EIEIO_SYNC;}
#define AND_STS_REG(_val)	{(tm_tc_talk->tm_status = gb->tm_state &= _val); EIEIO_SYNC;}

#endif	/* VXWORKS */

/*  Constants defined for use by those driver writers favoring
 *  address constants over structure references.  This list must be
 *  maintained by hand if the Gb structure above is modified.
 */

#ifndef VXWORKS
#define GB_GB_SIZE          0  
#define GB_TM_HS            4  
#define GB_TM_STATE         6  
#define GB_DBX_IN           8  
#define GB_CODE_OK          9  
#define GB_PM_OK            10 
#define GB_GB_RAM_OK        11 
#define GB_COOKIE           12 
#define GB_CMD_CPY          14 
#define GB_DBX_OUT          16 
#define GB_PROG_START       20 
#define GB_LOADED           24 
#define GB_MEM_TOP          26 
#define GB_ERR_CODE         30 
#define GB_MORE             34 
#define GB_ERR_MSG          38 
#define GB_FLAGS            42 
#define GB_EXCEPTION_TYPE   46 
#define GB_SUPV_STACK       48 
#define GB_USER_STACK       52 
#define GB_USER_PC          56 
#define GB_USER_CC          60 
#define GB_D_REGS           62 
#define GB_A_REGS           94 
#define GB_REGA7            122
#define GB_TSTK             126
#define GB_STK_TMP          150
#define GB_CMD_DRVRS        154
#define GB_COOKIE_DRVR      210
#define GB_DIAG_COM         214
#define GB_SIZEOF_GB        470
#endif	/* VXWORKS */

#endif	/* TM_ROM_H */
