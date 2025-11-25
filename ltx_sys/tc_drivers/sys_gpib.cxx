/* 
 *  This source file is the property of LTX Corporation.
 *          Copyright 1985, LTX Corporation
 */

/*
 * sys_gpib.c -- System GPIB driver.
 *
 *  Revision History:   (Most Recent First)
 *
 *  02-04-19    phud    Fixed LWORD pointer casts.
 *  02-04-11    phud    Fixed a suspicious cast in sgp_timeout(). 
 *  97-05-09    gjr     Added sgp_talk_std to make the talk format the same
 *                      for the system and user gpib's 
 *  12-11-91    FLB     Added TCOS conditionals to create simulator stubs.
 *                      Also modified interfaces to match the Muxed driver interfaces.
 *                      Moved FPTR from sgpib.h to here and changed it to SGPIB_FPTR
 *                          to ensure that it is unique.
 *                      Moved objects sgp_ctrl, sgp_enable, sgp_ap, sgp_strbuf and
 *                          sgp_status from sys_gpiblib.c back to here and made them
 *                          static because they are not used in the 'lib'.
 *                      Stubbed routines to make this file simulator compatible.
 *                      Created new routine sgpib_pwrup_init so that its prototype
 *                          would match that required for the init field of a DEV_ENT
 *                          while the sgpib_init matches that for an action packet fct.
 *  12-10-91    HCM     ANSI Conversion
 *  10-05-90    AMM     Made routine sgp_read return a NULL string if 'data_avail'
 *                          flag is clear (NO), removed gen_fault.
 *                      Made routine sgp_listen step through all of its commands
 *                          so that it could return a NULL string upon call of
 *                          sgp_rec_string if a device is not on the bus.
 *                      Added timeout variable to driver globals.
 *  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
 *                          Added tc_dbg_macros.h to include list
 *  04-17-90    FLB     Changed assignment of tout_ct from 
 *                              sgp_status.timeout / SGP_TOUT_FACTOR
 *                          to
 *                              tc_loops_to_wait(sgp_status.timeout)
 *                          so that the code will work at different processing speeds.
 *              ???     Original Code.
 */

#include  <stdio.h>
#include  <string.h>
#include "include/ltx_std.h" 
#include "include/intp.h"
#include "include/busses.h"
#include "include/sysgpib.h"
#include "include/global_opcodes.h"
#include "include/sgpib.h" 
#include "include/status.h"
#include "include/gpib_sts.h" 
#include "include/rrt.h"
#include "include/align.hxx"

#include "include/tc_delay.ph"                              
#include "include/tc_runtimes.ph" 
#include "include/tc_setdbg.ph"
#include "include/tc_timer_lib.ph"
#include "include/tc_businit.ph"
#include "include/sys_gpiblib.ph"
#include "include/sys_gpib.ph"
#include "include/tc_pr.h"
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;

typedef VOID (* SGPIB_FPTR)(VOID) ;

/*These register pointers are initialized in sgp_pwrup_init()*/
static WORD *sgp_ctrl = (WORD*)NULL;         /*0xDFC81A;*/
static WORD *sgp_enable = (WORD*)NULL;       /*0xDFC81E;*/
VOLATILE WORD *sgp_reg = (WORD*)NULL; /*0xDFC00E;*/


/* Driver globals.
 */
static WORD        *sgp_ap          = NULL ;
static STR_BUF      sgp_strbuf      = {0, {0, 0, 0}} ;
static SGP_STATUS_T sgp_status      = {0, 0, 0, NULL, 0, 0} ;

/* #if defined( SUN_TCOS ) */
/* #else */
static WORD    sgp_dummy_word_reg = 0 ;
/* #endif */

/*  static FUNCTIONS  */

static VOID sys_gpib
    (
    FAST WORD *ap,
    DEV_ENT   *dev
    );
static VOID sgp_glb_func 
    (
    WORD opcode
    );
static LWORD *sgp_read 
    (
    DEV_ENT *dev
    );
static VOID sgp_init ( VOID );
static VOID sgp_sap_talk ( VOID );
static VOID sgp_talk ( VOID );
static VOID sgp_string_send 
    (
    BOOL    dev_list,
    LWORD   devices,
    STRING *str,
    BOOL    end 
    );
static VOID sgp_listen ( VOID );
static VOID sgp_timeout ( VOID );
static VOID sgp_ifc ( VOID );
static VOID sgp_en_remote ( VOID );
static VOID sgp_dis_remote ( VOID );
static VOID sgp_dev_clear ( VOID );
static VOID sgp_sel_dev_clear ( VOID );
static VOID sgp_trigger ( VOID );
static VOID sgp_unt_unl ( VOID );
static VOID sgp_poll ( VOID );
static VOID sgp_srq ( VOID );
static VOID sgp_st_page ( VOID );
static VOID sgp_test ( VOID );
static VOID sgp_talk_std ( VOID );


/* Function pointer table.
 */

static SGPIB_FPTR sgpib_func[] = 
    { 
    (SGPIB_FPTR)NULL,   /*  0 (63) */
    sgp_init,           /*  1 (64) */
    sgp_en_remote,      /*  2 (65) */
    sgp_dis_remote,     /*  3 (66) */
    sgp_talk,           /*  4 (67) */
    sgp_sap_talk,       /*  5 (68) */
    sgp_listen,         /*  6 (69) */   
    sgp_timeout,        /*  7 (70) */
    sgp_trigger,        /*  8 (71) */
    sgp_dev_clear,      /*  9 (72) */
    sgp_sel_dev_clear,  /* 10 (73) */
    sgp_unt_unl,        /* 11 (74) */
    sgp_poll,           /* 12 (75) */
    sgp_srq,            /* 13 (76) */
    sgp_st_page,        /* 14 (77) */
    sgp_test,           /* 15 (78) */
    sgp_talk_std,       /* 16 (79) */
    } ;




/*-h- VOID sys_gpib (ap)
 *
 *          WORD *ap ;      - action packet pointer
 *
 *  System GPIB driver dispatcher.
 */
static  VOID sys_gpib
    (
    FAST WORD *ap,
    DEV_ENT  *dev
    )
    {
    FAST WORD length ;
    FAST WORD opcode ;
    COUNT     n ;
    BYTE      *ptr ;

    length = *ap++ ;

    opcode = *ap++ ;
    sgp_ap = ap ;

    if (opcode > SGP_MAX_OPCODE)
        {
        gen_fault (GPIB_SYS_BAD_OPCODE, NO) ;
        return ;
        }
#ifdef DEBUG_ON
    if (debug_gpib)
        {
        pr (P_LOG,">SYS GPIB : Action packet received: \n") ;
        /* #if defined( SUN_TCOS ) */
        if( !using_sim )
            printf ("   base   : 0x%08x ?= 0x%08x\n", (INT)lbif_regs[SGP_INTR_BASE], (INT)dev->base.bptr) ;
        /* #else */
        else
            pr (P_LOG, "   base   : 0x%08x ?= 0x%08lx\n", 0xDFC000, (LWORD)dev->base.bptr) ;
        /* #endif */
        for (n = (length - 2)*sizeof(WORD), ptr = (BYTE *)ap ; n ; n--)
            pr (P_LOG,"%02x ", *ptr++) ;

        pr (P_LOG,"\n") ;
        }
#endif
    if (opcode <= TM_MAX_GLOBAL_OP)
        sgp_glb_func (opcode) ;
    else
        (*sgpib_func [opcode - TM_MAX_GLOBAL_OP])() ;
    }



/*-h- VOID sgp_glb_func (opcode)
 *
 *          WORD opcode ;       - opcode
 *
 *  Execute any global TM functions.
 */
static VOID sgp_glb_func 
    (
    WORD opcode
    )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB: global opcode = %d (ignored).\n", opcode) ;
#endif
    }




/*-h- LWORD sgp_read ()
 *
 *  Entry point for TC to read data from the system GPIB driver.
 *  Returns pointer to data length and data.  Returns NULL if
 *  there is no data available.
 */
static LWORD *sgp_read
    (
    DEV_ENT *dev
    )
    {
    if (!sgp_status.data_avail)
        {
        strcpy( sgp_strbuf.str.txt, "" ) ;
        sgp_strbuf.str.len = sgp_strbuf.str.maxlen = strlen( sgp_strbuf.str.txt ) ;
        sgp_strbuf.size = sgp_strbuf.str.maxlen + 2 ;
        }
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG,">SYS_GPIB: Read data ... at 0x%08lx.\n", (LWORD)sgp_status.read_data_ptr ) ;
#endif
    sgp_status.data_avail = NO ;
    return (sgp_status.read_data_ptr) ;
    }





/*-h- static VOID sgp_init ()
 *
 *  Enable GPIB by masking the gpib control register with the
 *  appropriate mask, clearing the gpib status, disabling all
 *  gpib lines and writing to the gpib enable register.
 *  Execute IFC.
 *
 *  Action packet format:
 *          ap ->   [ SGP_INIT  (word) ]
 */
static VOID sgp_init ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Initialization.\n") ;
#endif                     
    *sgp_ctrl   = DIS_INTS ;        /* Disable interrupts   */
    *sgp_reg    = CLEAR_BUS ;       /* Clear bus            */
    *sgp_enable = YES ;             /* Enable               */
    sgp_shadow  = 0 ;
    sgp_ifc () ;                    /* Interface clear      */

    sgp_status.timeout    = SGP_DEF_TOUT ;
    sgp_status.data_avail = NO ;
    sgp_status.interrupts = NO ;
    }

/*-h- VOID sgp_pwrup_init ()
 *
 */
VOID sgp_pwrup_init
    (
    DEV_ENT     *dev
    )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG,"> SYS GPIB: Driver initialization.\n") ;
#endif                     
    dev->apdisp    = sys_gpib ;
    dev->get_data  = sgp_read ;

    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
        sgp_ctrl   = (WORD*)lbif_regs[SGP_CONTR_REG];
        sgp_enable = (WORD*)lbif_regs[SGP_EN_STB];
        sgp_reg    = (WORD*)lbif_regs[SGPIB];
        sgp_ctrl   = (WORD*)lbif_regs[SGP_CONTR_REG];
        sgp_enable = (WORD*)lbif_regs[SGP_EN_STB];
        sgp_reg    = (WORD*)lbif_regs[SGPIB];
        }
    /* #else */   /* simulator needs dummy addresses */
    else
        {
        sgp_reg     = &sgp_dummy_word_reg ;
        sgp_ctrl    = &sgp_dummy_word_reg ;
        sgp_enable  = &sgp_dummy_word_reg ;
        }
    /* #endif */

    sgp_init () ;
    }               



/*-h- VOID sgp_sap_talk ()
 *            
 *  Send SAP data string found in action packet over GPIB bus.
 *  Action packet format:
 *
 *      ap ->   [ eoi mode        (word) ]
 *              [ string address   (ptr) ]
 *              [ device mode     (word) ]
 *              [ device address (lword) ]
 *
 *  The eoi mode indicates whether the (eoi) handshake line is
 *  asserted with the last data byte.  
 */
static VOID sgp_sap_talk ( VOID )
    {                       
    BOOL    eoi ;
    STRING *str ;
    BOOL    dev_list ;
    LWORD   devices ;

    eoi      = (*sgp_ap++ == SEND_END ? YES : NO) ;
    str      = (STRING *)alignGetLong(sgp_ap);
    sgp_ap  += 2 ;
    dev_list = (*sgp_ap++ == DEV_LIST ? YES : NO) ;
    devices  = alignGetLong(sgp_ap);
    sgp_ap  += 2 ;

#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Talk (SAP).\n") ;
#endif
    sgp_string_send (dev_list, devices, str, eoi) ;
    }



/*-h- VOID sgp_talk ()
 *            
 *  Send data string found in action packet over GPIB bus.
 *  Action packet format:
 *
 *      ap ->   [ eoi mode        (word) ]
 *              [ string        (string) ]
 *              [ device mode     (word) ]
 *              [ device address (lword) ]
 *
 *  The eoi mode indicates whether the (eoi) handshake line is
 *  asserted with the last data byte.  
 */
static VOID sgp_talk ( VOID )
    {
    BOOL    eoi ;
    STRING *str ;
    BOOL    dev_list ;
    LWORD   devices ;

    eoi      = (*sgp_ap++ == SEND_END ? YES : NO) ;
    str      = (STRING *)sgp_ap ;
    sgp_ap  += (str->len + 1) >> 1 ;
    dev_list = (*sgp_ap++ == DEV_LIST ? YES : NO) ;
    devices  = alignGetLong(sgp_ap);
    sgp_ap  += 2 ;

#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Talk (Constant string).\n") ;
#endif
    sgp_string_send (dev_list, devices, str, eoi) ;
    }


/*-h- VOID sgp_talk_std ()
 *            
 *  Send data string found in action packet over GPIB bus.
 *  Action packet format:
 *
 *      ap ->   [ device addresses           (word)   ]
 *              [ end of devices list flag   (word)   ]
 *              [ flag for an immediate list (word)   ]
 *              [ string                     (string) ]
 *              [ eoi mode                   (word)   ]
 *
 *  The eoi mode indicates whether the (eoi) handshake line is
 *  asserted with the last data byte.  The action packet format
 *  is set up to be the same as for the user_gpib.
 */
static VOID sgp_talk_std ( VOID )
    {
    BOOL    eoi ;
    STRING  *str ;
    BOOL    dev_list;  
    WORD    devices[MAX_GPIB_DEVICES] ;
    WORD    cnt;

    /* Get the device addresses */
    dev_list = YES;   /* Since we build the list here, pass it by reference */
    cnt = 0;
    while ( *sgp_ap != SGP_EOL )
        {
        cnt++;
        devices [ cnt ] = *sgp_ap++;
        }
    sgp_ap++;           /* increment past the sgp_eol flag */
    devices[0] = cnt;

    /* Get the string to send */
    if ( *sgp_ap++ != GP_IMMED )
        {
        str = ( STRING *)alignGetLong(sgp_ap);
        sgp_ap += 2 ;
        }

    else   /* String in action packet --- IMMEDIATE (0) */
        {
        str = ( STRING *)sgp_ap ;
        sgp_ap += ( str->maxlen + 1 )/2 + 1 ;
        }

    /* Get the handshake mode */
    eoi      = (*sgp_ap++ == SEND_END ? YES : NO) ;

    /* Send the data out for processing */
    sgp_string_send (dev_list, (LWORD)devices, str, eoi) ;
    }


/*-h- VOID sgp_string_send (dev_list, devices, str, end)
 *
 *      BOOL    dev_list ;      - device list?
 *      LWORD   devices ;       - device or device list address
 *      STRING *str ;           - string to send
 *      BOOL    end ;           - EOI?
 *
 *  Sends string.
 */
static VOID sgp_string_send 
    (
    BOOL    dev_list,
    LWORD   devices,
    STRING *str,
    BOOL    end 
    )
    {
/* Send Untalk and Unlisten commands, then the device listen addresses.
 */
    if (!sgp_command (UNT))
        return ;
    if (!sgp_command (UNL))
        return ;

    if (dev_list)
        {
        if (!sgp_dev_list ( (WORD *)devices, LISTEN))
            return ;
        }
    else
        {
        if (!sgp_device ( (WORD)devices, LISTEN))
            return ;
        }

/* Send the string and then unlisten and untalk commands.
 */
    sgp_send_string (str, end) ;

    sgp_command (UNL) ;
    }
                                 



/*-h- VOID sgp_listen ()
 *             
 *  Receive data string.
 *  Places string at sgp_buffer.
 */
static VOID sgp_listen ( VOID )
    {
    WORD end ;

#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Listen.\n") ;
#endif
    sgp_command (UNT) ;
    sgp_command (UNL) ;
    sgp_device (*sgp_ap++, TALK) ;

    end    = *sgp_ap++ ;

    sgp_ap = sgp_rec_string (&sgp_strbuf.str, end, sgp_ap) ;

    sgp_command (UNT) ;

    sgp_strbuf.size          = sgp_strbuf.str.maxlen + 2 ;
    sgp_status.read_data_ptr = &(sgp_strbuf.size) ;
    sgp_status.data_avail    = YES ;
    }




/*-h- VOID sgp_timeout ()
 *
 *  Set gpib timeout.
 *  Action packet format:
 *
 *          ap ->   [ timeout in seconds  (float) ]
 *
 *  NOTE:  Timeouts are handled by determining how long a wait
 *         loop takes.  The wait loop used in the "put" and "get"
 *         routines take appropximately 3.3 microseconds.  The
 *         "timeout loop count" is set to the actual timeout desired
 *         divided by the loop time (3.3 e-6).
 */
static VOID sgp_timeout ( VOID )
    {
    FLOAT time ;

/* Get the timeout value from the action packet and make sure
 * that its within the min/max bounds.
 */
    if ((LWORD)sgp_ap & 0x3)
        memcpy(&time, sgp_ap, sizeof(FLOAT));
    else
        time    = *(CAST_OK FLOAT *)sgp_ap ;
    sgp_ap += 2 ;

    if (time < SGP_MIN_TIME)
        {
        gen_fault (GPIB_SYS_BAD_TIMEOUT, NO) ;
        sgp_status.timeout = SGP_MIN_TIME ;
        }
    else if (time > SGP_MAX_TIME)
        {
        gen_fault (GPIB_SYS_BAD_TIMEOUT, NO) ;
        sgp_status.timeout = SGP_MAX_TIME ;
        }
    else
        sgp_status.timeout = time ;

/* Calculate the timeout loop ct.
 */
    tout_ct = tc_loops_to_wait(sgp_status.timeout) ;

#ifdef DEBUG_ON
    if (debug_gpib)
        {
        pr (P_LOG," SYS GPIB : Set timeout to %f seconds (loop ct = %ld).\n", time, tout_ct) ;
        if (time != sgp_status.timeout)
            pr (P_LOG,"          ... But set to %g.\n", sgp_status.timeout) ;
        }
#endif
    }



/*-h- VOID sgp_ifc ()
 *
 *  Interface clear.  (System Controller Command)
 */
static VOID sgp_ifc ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Interface Clear.\n") ;
#endif
    sgp_shadow |= IFC ;
    *sgp_reg    = ~sgp_shadow ;

    tc_wait (1) ;       /* 1 millisecond wait */

    sgp_shadow &= ~IFC ;
    *sgp_reg    = ~sgp_shadow ;
    }
 

       
/*-h- VOID sgp_en_remote ()
 *             
 *  Remote enable.  (System Controller Command)
 */
static VOID sgp_en_remote ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Enable remote.\n") ;
#endif    
    sgp_shadow |= REN ;
    *sgp_reg    = ~sgp_shadow ;
    }



/*-h- VOID sgp_dis_remote ()
 *            
 *  Remote disable.  (System Controller Command)
 */
static VOID sgp_dis_remote ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Disable remote.\n") ;
#endif
    sgp_shadow &= ~REN ;   
    *sgp_reg    = ~sgp_shadow ;
    tc_wait (1) ;   /* 1 millisecond delay */
    }



/*-h- VOID sgp_dev_clear ()
 *
 *  Universal Device clear (DCL).
 */
static VOID sgp_dev_clear ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Universal Device Clear.\n") ;
#endif
    sgp_command (DCL) ;
    }
    


/*-h- VOID sgp_sel_dev_clear ()
 *
 *  Select Device clear.  (SDCL)
 *  Action packet format:
 *
 *          ap ->   [ mode            (word) ]
 *                  [ device address (lword) ]
 *
 *  The mode indicates whether there is a device list or only a 
 *  single device.
 */
static VOID sgp_sel_dev_clear ( VOID )
    {
    BOOL  dev_list ;
    LWORD dev ;

#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Select Device Clear.\n") ;
#endif          
    dev_list = (*sgp_ap++ == DEV_LIST ? YES : NO) ;
    dev      = alignGetLong(sgp_ap);
    sgp_ap  += 2 ;

    sgp_multi_cmd (SDCL, dev_list, dev) ;
    }
    



/*-h- VOID sgp_trigger ()
 *             
 *  Group trigger.  (GET)
 *  Action packet format:
 *
 *      ap ->   [ mode            (word) ]
 *              [ device address (lword) ]
 *
 *  The mode indicates whether to send command to a single device
 *  or to a list of devices.
 */
static VOID sgp_trigger ( VOID )
    {
    BOOL  dev_list ;
    LWORD dev ;
          
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Trigger.\n") ;
#endif
    dev_list = (*sgp_ap++ == DEV_LIST ? YES : NO) ;
    dev      = alignGetLong(sgp_ap);
    sgp_ap  += 2 ;

    sgp_multi_cmd (GET, dev_list, dev) ;
    }




/*-h- VOID sgp_unt_unl () ;
 *
 *    Send UNT and UNL commands over bus. 
 */
static VOID sgp_unt_unl ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Untalk / Unlisten.\n") ;
#endif
    sgp_command (UNT) ;
    sgp_command (UNL) ;
    }
  


/*-h- VOID sgp_poll ()
 */
static VOID sgp_poll ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," > Unimplemented system gpib function.\n") ;
#endif
    }



/*-h- VOID sgp_srq ()
 */
static VOID sgp_srq ( VOID )
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYS GPIB : Unimplemented system gpib function.\n") ;
#endif
    }

   

/*-h- VOID sgp_st_page ()
 *
 *  Send system gpib status.
 */
static VOID sgp_st_page ( VOID ) 
    {                        
    sgp_status.size          = sizeof(SGP_STATUS_T) - sizeof(LWORD) ;
    sgp_status.bus_status    = ~(*sgp_reg) ;
    sgp_status.read_data_ptr = &(sgp_status.size) ;
    sgp_status.data_avail    = YES ;

#ifdef DEBUG_ON
    if (debug_gpib)
        {
        pr (P_LOG,"> System GPIB Status:\n") ;
        pr (P_LOG,"       bus timeout:       %g\n", sgp_status.timeout) ;
        pr (P_LOG,"       bus status:        0x%04x\n", sgp_status.bus_status) ;
        pr (P_LOG,"       interrupt pending? %s\n", sgp_status.interrupts ? "YES" : "NO") ;
        pr (P_LOG,"       status data size:  %ld\n", sgp_status.size) ;
        pr (P_LOG,"       status data ptr:   0x%08lx\n", (LWORD)sgp_status.read_data_ptr) ;
        }
#endif
    }




/*-h- VOID sgp_test () 
 *
 *  Tests gpib by walking a TRUE (=0) through all 16 bits on the
 *  bus and reading back from the readback register.  Action packet
 *  must specify the number of 16 bit repitions.
 *
 *  Action packet format:
 *          ap ->   [ SGP_TEST    (word) ]
 *                  [ loop count  (count) ]
 */
static VOID sgp_test ( VOID )
    {
    COUNT ct ;
    WORD  status ;
    COUNT n ;

    ct = *sgp_ap++ ;

#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG," SYSTEM GPIB TEST: loop ct = %d.\n", ct) ;
#endif

    while ( ct-- )
        {
        for ( n = 0 ; n < 16 ; n++ )
            {
            *sgp_reg = ~( 1 << n ) ;
            tc_wait (10) ;

            status = ~(*sgp_reg) ;
#ifdef DEBUG_ON
            pr (P_LOG, "GPIB = %04X\n", status ) ;
#endif
            tc_wait (1000) ;
            }
        }
    }


