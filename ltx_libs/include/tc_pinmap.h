/* 
 *  tc_pinmap.h -- Include file for tc_pinmap.c
 *
 *  Revision History:
 *  
 *  98-07-01  bobg   Created.
 */

#ifndef TC_PINMAP_H
#define TC_PINMAP_H

#include "include/ltx_std.h"

/* Return codes for fns in tc_pinmap.ph */
#define PINMAP_NULL_ENTRY 0xffff
#define PINMAP_SYS_ERR    0xfffe
#define PINMAP_BOUND_ERR  0xfffd

#define is_pinmap_null(val)         ((val) == PINMAP_NULL_ENTRY)
#define is_pinmap_err(val)          ((val) == PINMAP_BOUND_ERR | (val) == PINMAP_SYS_ERR)
#define is_pinmap_null_or_err(val)  ((val) >= PINMAP_BOUND_ERR)

/* Masks for pin_info_vector */
#define PIN_RESOURCE_MASK  0x0003

typedef struct
    { 
    WORD *data;  /* Points to malloc'ed memory containing all pinmap and apk data */
    WORD *pin_instr_to_ipin_array; 
    WORD *ipin_site_to_chan_array; 
    WORD *pin_info_vector; 
    WORD *pin_activate_vector; 
    WORD *pin_deactivate_vector; 
    WORD n_pins;
    WORD n_instrs;
    WORD n_sites;
    WORD n_pin_groups;
    WORD first_pin_group;
    } PINMAP_STRUCT;

#endif
