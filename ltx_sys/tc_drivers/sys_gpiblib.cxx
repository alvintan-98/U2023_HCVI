/* 
**  This source file is the property of LTX Corporation.
**          Copyright 1985-1994, LTX Corporation
**
**
**  sys_gpiblib.c   ---     System GPIB Library Routines.
**
** Revision History:   (Most Recent First)
**  
 *	99-05-19	aday	Cadence / Envision speedup project
**  06-28-94    bkd     Changed volatile to VOLATILE so that APOLLO compiler will
**                          stop its warnings about not supporting volatile keyword.
**  02-04-92    FLB     Added use of 'volatile' so that wait loops would work.
**  12-11-91    FLB     Moved objects sgp_ctrl, sgp_enable, sgp_ap, sgp_strbuf and
**                          sgp_status back to sys_gpib.c from here and made them
**                          static because they are not used here.
**                      Changed timeout from to static because it is not used
**                          elsewhere.
**                      Added TCOS conditionals to create simulator stubs.
**  12-10-91    HCM     ANSI Conversion (ANSI Task Force);
**                      Moved Registers and Driver Globals variables from sys_gpib.c
**  01-02-91    AMM     Removed CR-LF.
**  10-30-90    AMM     Added CR-LF to send_string along with last byte transmision handshake
**                          in order to stay compatible with user GPIB.
**  10-04-90    AMM     Added use of global variable timeout to signal a timeout on
**                          the last sys gpib read/write and removed gen_fault
**                          calls to routines sgp_get_byte and sgp_put_byte.  Made
**                          sgp_rec_string routine return a null string for debugging.
**                          Driver no longer timesout.
**  09-18-90    AMM     Added macro calls to conditionaly compile debug code for final configuration
**                          Added tc_dbg_macros.h to include list
**
*/

#include  <stdio.h>
#include  <string.h>
#include "include/ltx_std.h"  
#include "include/intp.h"
#include "include/global_opcodes.h"
#include "include/busses.h"
#include "include/sysgpib.h"
#include "include/sgpib.h"
#include "include/status.h"
#include "include/gpib_sts.h"
#include "include/tc_setdbg.ph" 
#include "include/tc_timer_lib.ph"
#include "include/tc_businit.ph"
#include "include/sys_gpiblib.ph"
#include "include/tc_pr.h"
#include "include/align.hxx"
#include "include/tm_types.h"
#include "include/tmid.h"
#include "include/tc_main.ph"

/*  static FUNCTIONS  */

static BOOL sgp_put_byte(WORD data);
static BYTE sgp_get_byte(BOOL *flag);

/* Registers and Driver Globals moved from sys_gpib.c */
                          

/* Driver globals.
 */
 WORD        sgp_shadow      = {0} ;
 LWORD       tout_ct         = {0} ;   /* timeout loop count */
static BOOL        timeout         = {0} ;   /* timeout flag */

/* #if ! defined( SUN_TCOS ) */
static const char *sgp_dummy_rec_string = NULL ;
/* #endif */
/*
** For unifying TC simulator and tester libraries
*/
extern BOOL using_sim;
               

/*-h- BOOL sgp_command (cmd)
 *
 *          WORD  cmd   - command to send
 *
 *  Send command over gpib bus.
 *  Returns NO if timed out.
 */
BOOL sgp_command(WORD cmd)
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG,"   ... send cmd (0x%04x).\n", cmd) ;
#endif

/* Assert ATN and send command.
 */                                
    sgp_shadow |= ATN ;
    return (sgp_put_byte (cmd)) ;
    }


/*-h- BOOL sgp_device (dev, mode)
 *
 *          WORD  dev ;         - device address
 *          WORD  mode ;        - mode (TALK or LISTEN)
 *
 *  Sends talk or listen address for the device.
 *  Returns NO if timed out.
 */
BOOL sgp_device(WORD dev, WORD mode)
    {
#ifdef DEBUG_ON
    if (debug_gpib)
        pr (P_LOG,"   ... set device %d to %s.\n", dev, (mode == TALK ? "talk" : "listen")) ;
#endif
    return (sgp_command ((dev & DEVICE_ADDR) | mode)) ;
    }


/*-h- BOOL sgp_dev_list (dlist, mode)
 *
 *          WORD *dlist ;
 *          WORD  mode ;
 *
 *  Sends listen or talk addresses of devices in list.
 *  Returns NO if timed out.
 */
BOOL sgp_dev_list(WORD *dlist, WORD mode)
    {
    COUNT  n ;
    WORD  *l ;

#ifdef DEBUG_ON
    if (debug_gpib)
        {
        l = dlist ;
        pr (P_LOG,"   ... set device list (len = %d) to %s:\n", *l, (mode == TALK ? "talk" : "listen")) ;
        pr (P_LOG,"       ") ;
        for (n = *l++ ; n ; n--)
            pr (P_LOG,"%d ", *l++) ;
        pr (P_LOG,"\n") ;
        }
#endif
    for (n = *dlist++ ; n ; n--)
        {
        if (!sgp_command ((*dlist++ & DEVICE_ADDR) | mode))
            return (NO) ;
        }
    return (YES) ;
    }


/*-h- VOID sgp_multi_cmd (cmd, dlist, device)
 *
 *          WORD    cmd ;       - command 
 *          BOOL    dlist ;     - whether list of devices
 *          LWORD   device ;    - device or list address
 *
 *  Sends command to specified device(s).
 */
VOID sgp_multi_cmd(WORD cmd, BOOL dlist, LWORD device)
    {
    sgp_command (UNT) ;
    sgp_command (UNL) ;

    if (dlist)
        sgp_dev_list ( (WORD *)device, LISTEN) ;
    else
        sgp_device ( (WORD)device, LISTEN) ;

    sgp_command (cmd) ;
    sgp_command (UNT) ;
    sgp_command (UNL) ;
    }


/*-h- BOOL sgp_put_byte (data)
 *
 *          WORD data ;         - data to send 
 *
 *  Sends one byte of data over gpib bus.
 *  Returns NO if timed out.
 */
static BOOL sgp_put_byte(WORD data)
    {
    FAST LWORD t ;

/* Clear out the data bits.  With DAV (data valid) unasserted,
 * put the data on the bus.
 */
    timeout     = NO ;
    sgp_shadow &= CLEAR_DATA ;
    sgp_shadow &= ~(DAV | NRFD) ;
    *sgp_reg    = ~sgp_shadow ;
    sgp_shadow |= (data & DATA) ;
    *sgp_reg    = ~sgp_shadow ;
    tc_wait (1) ;

/* When the listener(s) unassert NRFD (not ready for data) to indicate
 * ready for data, assert DAV.
 */
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        *sgp_reg |= NRFD ; /* Fake simulator ready for data */
    /* #endif */
    for (t = tout_ct ; !(*sgp_reg & NRFD) ; )
        {
        if (!t--)
            {
#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"SYS GPIB: Timeout in sgp_put_byte.\n") ;
#endif
            timeout = YES ;
            return (NO) ;
            }
        }

    sgp_shadow |= DAV ;           
    *sgp_reg    = ~sgp_shadow ;

/* When the listener(s) unassert NDAC (not data accepted) to indicate
 * data accepted, unassert DAV.
 */
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        *sgp_reg |= NDAC ; /* Fake simulator data accepted */
    /* #endif */
    for (t = tout_ct ; !(*sgp_reg & NDAC) ; )
        {
        if (!t--)
            {
#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"SYS GPIB: Timeout in sgp_put_byte.\n") ;
#endif
            timeout = YES ;
            return (NO) ;
            }
        }

    sgp_shadow &= ~DAV ;
    *sgp_reg    = ~sgp_shadow ;
    return (YES) ;
    }


/*-h- BYTE sgp_get_byte (flag)
 *
 *      BOOL *flag ;
 *
 *  Receives one byte of data from gpib bus.
 *  Returns received data.
 *  If times out, returns EOS with flag set to YES.
 */
static BYTE sgp_get_byte(BOOL *flag)
    {   
    WORD  data ;
    FAST LWORD t ;

/* Clear out data and indicate ready for data by unasserting NRFD
 * (not ready for data), then wait for DAV (data valid) to be
 * asserted by the talker.
 */
    timeout     = NO ;
    sgp_shadow |= NDAC;
    sgp_shadow &= CLEAR_DATA ;
    sgp_shadow &= ~NRFD ;
    *sgp_reg    = ~sgp_shadow ;
                           
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        *sgp_reg &= ~DAV ; /* Fake simulator data valid */
    /* #endif */
    for (t = tout_ct ; *sgp_reg & DAV ; )
        {
        if (!t--)
            {
#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"SYS GPIB: Timeout in sgp_get_byte.\n") ;
#endif
            timeout = YES ;
            *flag = YES ;
            return (EOS) ;
            }
        }

/* When DAV has been asserted by the talker, assert NRFD and read
 * the data.  Then unassert NDAC (not data accepted) to indicate that
 * the data has been accepted.  If the EOI is asserted, set the
 * eoi flag.
 */
    sgp_shadow |= NRFD ;
    *sgp_reg    = ~sgp_shadow ;

    /* #if defined( SUN_TCOS ) */
    if( !using_sim )
        {
        data        = ~(*sgp_reg) ; 
    
        if (data & EOI)
            *flag = YES ;
        }
    /* #else */
    else
        {
        if (sgp_dummy_rec_string == NULL)
            {
            data  = 0 ;
            *flag = YES ;
            }
        else
            {
            data = *sgp_dummy_rec_string ;
            if (data != EOS)
                sgp_dummy_rec_string++ ;
            *flag = ((*sgp_dummy_rec_string == EOS) ? YES : NO) ;
            }
        }
    /* #endif */

    sgp_shadow &= ~NDAC ;
    *sgp_reg    = ~sgp_shadow ;           

/* Wait for the talker to unassert DAV to acknowledge, then assert
 * NDAC to complete.
 */
    /* #if ! defined( SUN_TCOS ) */
    if( using_sim )
        *sgp_reg |= DAV ;  /* Fake simulator data valid */
    /* #endif */
    for (t = tout_ct ; !(*sgp_reg & DAV) ; )
        {
        if (!t--)
            {
#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"SYS GPIB: Timeout in sgp_get_byte.\n") ;
#endif
            timeout = YES ;
            *flag = YES ;
            return (EOS) ;
            }
        }
    *sgp_reg    = ~sgp_shadow ;

/* Clear out data field and return just the data byte.
 */
    sgp_shadow &= CLEAR_DATA ;
    return ((BYTE)(data & DATA)) ;
    }


/*-h- VOID sgp_send_string (str, eoi)
 *
 *          STRING *str ;       - string to send
 *          BOOL    eoi ;       - whether EOI sent with last byte
 *
 *  Sends data string over gpib bus.
 * 
 *  Revision History:
 *  12-10-91    HCM     Change LWORD sgp_send_string to VOID sgp_send_string
 *                      (ANSI Task Force)
 */
VOID sgp_send_string(FAST STRING *str, BOOL eoi)
    {
    FAST LCOUNT n ; 

#ifdef DEBUG_ON
    if (debug_gpib)
        {
        pr (P_LOG,"   ... Send string at (0x%08lx) %s EOI:  ", (LWORD)str, (eoi ? "with" : "without")) ;
        sgp_pr_string (str->txt, str->len) ;
        }
#endif

/* Unassert ATN.
 */
    sgp_shadow &= ~ATN ;
    *sgp_reg    = ~(sgp_shadow & CLEAR_DATA) ;

/* Send out string.   If eoi is true then assert EOI with last byte.
 */
    if (eoi)
        {
        for (n = 0 ; n < str->len - 1 ; n++)
            {
            if (!sgp_put_byte (str->txt[n]))
                return ;
            }
        
        sgp_shadow |= EOI ;
        if (!sgp_put_byte (str->txt[n]))
            return ;
        sgp_shadow &= ~EOI ;
        }
    else
        {
        for (n = 0 ; n < str->len ; n++)
            {
            if (!sgp_put_byte (str->txt[n]))
                return ;
            }
        }

/* Assert ATN.
 */
    sgp_shadow |= (ATN | NRFD);
    *sgp_reg    = ~(sgp_shadow & CLEAR_DATA) ;
    return;     /* return (YES) ; removed becuase now function  */
                /* expects VOID returned                        */
    }                  


/*-h- WORD *sgp_rec_string (str, end, data)
 *
 *          STRING *str ;           - destination string
 *          WORD    end ;           - type of end of input
 *          WORD   *data ;          - pointer to more data (in ap)
 *
 *  Receives data string into (str).  Depending on the (end) mode
 *  additional data from the action packet is used.  Returns pointer
 *  to next (data) position.
 */
WORD *sgp_rec_string (FAST STRING *str, WORD end, WORD *data)
    {
    INT        ct ;
    BOOL       flag ;
    FAST COUNT n = 0;
    STRING    *match ;
    COUNT      i ;
    BYTE       dummy ;

    /* #if ! defined( SUN_TCOS ) */
        /* Since the static sgp_get_byte routine is only called by this routine,
         * we will setup a default string for sgp_get_byte to walk through.
         * The string's terminating EOS will signal EOI.
         */
    if( using_sim )
        sgp_dummy_rec_string = "Simulated Read Data.";
    /* #endif */

    sgp_shadow = (sgp_shadow & ~ATN) | NRFD | NDAC ;
    *sgp_reg   = ~(sgp_shadow & CLEAR_DATA) ;

    switch (end)
        {
/*  Until EOI handshake line is asserted by talker (default).
 *  Characters are read in until the talker asserts EOI.  Overflowing
 *  characters, if any, are thrown away.  (In the overflow condition,
 *  `intp_err` is checked for an abort condition.)
 */
        case FOR_DEFAULT:
        case FOR_END:
#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"   ... Read until EOI.\n") ;
#endif
                /* Changed < to <= below because MAX_STR_LEN changed from 256 to 255 */
            for (n = 0, flag = NO ; (n <= MAX_STR_LEN) && !flag ; )
                str->txt[n++] = sgp_get_byte (&flag) ;
            if(timeout)
                break ;
            if (!flag)
                {
#ifdef DEBUG_ON
                if (debug_gpib)
                    pr (P_LOG,"      !! Overflowing string -- may abort.\n") ;
#endif
                while (!flag)
		    {
		    if (evtc_is_resetting || tc_glb_err)
		        {
                        if (evtc_is_resetting && hanging_tm < 0)
                            {
                            hanging_tm = TM_SYS_GPIB;
                            pr (P_FILE, ">> User requested reset while waiting for tm %s BYTE_INPUT_RDY!\n", tmid_to_tmname(hanging_tm));
                            }
                        break;
			}
                    dummy = sgp_get_byte (&flag) ;
		    }
                }
            break ;

/*  Until a string matching one in the action packet is found, or
 *  until the talker asserts EOI or the string overflows.
 */
        case FOR_STRING:

            if ((LWORD)data & 0x3)  /* if not lword aligned */
                match = (STRING *)alignGetLong(data);
            else
                match = (STRING *)(*(CAST_OK LWORD *)data);

            data += sizeof(LWORD)/sizeof(WORD);                     

#ifdef DEBUG_ON
            if (debug_gpib)
                {
                pr (P_LOG,"   ... Read until matches string:  \n") ;
                sgp_pr_string (match->txt, match->len) ;
                }
#endif
                /* Changed < to <= below because MAX_STR_LEN changed from 256 to 255 */
            for (n = 0, i = 0, flag = NO ; (n <= MAX_STR_LEN) && !flag ; n++) 
                {
                str->txt[n] = sgp_get_byte (&flag) ;
                if(timeout)
                    break ;
                if (str->txt[n] == match->txt[i])
                    {         
                    if (++i >= match->len)    
                        {    
                        n++;
                        break ;
                        }
                    }
                else
                    i = 0 ;
                }
            break ;

/*  Reads specified number of bytes up to the maximum string length,
 *  or until EOI is asserted.
 */
        case FOR_COUNT:
            if ((LWORD)data & 0x3)     /* if not on 4-byte boundary */
                ct = alignGetInt(data);
            else
                ct = *(CAST_OK INT *)data; 
            if (ct > MAX_STR_LEN)
                ct = MAX_STR_LEN ;
            data += sizeof(INT)/sizeof(WORD) ;

#ifdef DEBUG_ON
            if (debug_gpib)
                pr (P_LOG,"   ... Read %d characters.\n", ct) ;
#endif
            for (n = 0, flag = NO ; (n < ct) && !flag ; n++)
                str->txt[n] = sgp_get_byte (&flag) ;
            break ;
        }

/* Set the string length fields according to a timeout error
 */         
    if(timeout)     /* if timeout, return a NULL string */
        {
        strcpy( str->txt, "" );
        str->maxlen = str->len = strlen(str->txt) ;
        }
    else            /* else, return what was read */
        str->maxlen = str->len = n ;

    sgp_shadow |= ATN; 
    *sgp_reg    = ~(sgp_shadow & CLEAR_DATA) ;

    return (data) ;
    }                  





