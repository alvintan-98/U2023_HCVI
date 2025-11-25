/*
 *      This source file is the property of LTX Corporation.
 *          Copyright 1998, LTX Corporation, Westwood, MA.
 *                  
 *
 *  tc_pinmap.c   --  Functions that handle pinmaps and multisite
 *
 *  Revision History:  
 *
 *  07-02-14    ptomashe   Added evQFVI
 *  06-02-17    cheil   Added evQTMU
 *  06-02-01    krg     Added evFXTMU
 *  05-03-15    mrl     Added evDIGHSB
 *  05-03-15    mrl     Added evHCOVI
 *  02-09-26    bkd     Added evDPRO
 *  02-07-22    ming    ALIGNMENT: Changed to use tc_msg.
 *  02-04-18    phu     Added CAST_OK to a LWORD * pointer conversion.
 *  02-03-01    jvf     SPR LTXun19945 - Added evAWGHR
 *  02-02-25    jvf     SPR LTXun19945 - Added evDIGHR
 *  00-12-19    dlr     Fixed loaded_sites size for 2'nd head, SPR LTXun14813 
 *  00-12-14    dlr     Exported get_site_index to make loaded_sites available SPR LTXun09135 
 *  00-10-10    dlr     Added RFMP pinmap calls.
 *  00-02-21    bkd     Added DEBUG_PINS for printing certain info only if debug_pins flag is set.
 *  98-07-01    bobg    Created.
 */

#include <stdio.h>
#include <string.h>


#include "include/tc_pinmap.h"
#include "include/tc_runtimes.ph"
#include <sys/types.h>

/* #define MTP_TESTING  // Uncomment for testing */

static PINMAP_STRUCT pinmap;
static SITE_SET last_active_sites;
static WORD loaded_sites[MAX_SITES];

static LWORD *curr_pinname_ptr;

#ifdef DEBUG_ON
#define DEBUG_PINS(x)  if (debug_pins) x
#else
#define DEBUG_PINS(x)
#endif


/*-h- WORD pin_to_ipin(WORD pin, WORD instr)
 *
 *    WORD   pin   - pin 
 *    WORD   instr - Instrument id
 *
 *   Given pin and instrument id, returns "instrumented pin", which encodes
 *   the pin and instrument id.  
 *   NULL ENTRY: Returns PINMAP_NULL_ENTRY (0xffff, which is in the array)
 *   ON ERROR:   Returns PINMAP_SYS_ERR (system error: no active head or no pinmap)
 *               Returns PINMAP_BOUND_ERR (out of bounds error)
 */

WORD pin_to_ipin(WORD pin, WORD instr)
{
    PINMAP_STRUCT *pinmap_ptr;

    pinmap_ptr = &pinmap;
    if (!pinmap_ptr->data)
        return PINMAP_SYS_ERR;

    if (pin >= pinmap_ptr->n_pins || instr >= pinmap_ptr->n_instrs)
        return PINMAP_BOUND_ERR;

    return (pinmap_ptr->pin_instr_to_ipin_array + pinmap_ptr->n_instrs * pin)[instr];
}















    
