#ifdef CLASS_DOC 
 
NAME
    Data pattern microcode definitions (dpm_ucode_defs.hxx)  
 
BASE CLASS 
    none

SYNOPSIS 

DATA TYPES 

    Nothing special

DESCRIPTION

    This file contains the definition of the bit fields used in the compilation of 
    DPM vectors. The file should be of C type file !

METHODS 
        
NOTES 

REVISION HISTORY 

    09-01-94    Ken      ALIGN_WORD only on the 1st word of the bitfields
    03-29-94    alski    Added the ALIGN_WORD to the structs.
    02-14-94    alski    Added some love from Cupid and removed some quotes
                         that cause a problem on the Sun.
    04-19-93    JHP      Changed the type of the bitfields in dpm_ucode_entry 
                         from unsigned to WORD so that the microtek compiler 
                         doesnt think the bitfield is a minimum of 32 bits 
                         wide
    04-09-93    JHP      Added INCR_DPM_UCODE to describe the structure sent 
                         to the TC/DP when dpm ucode is incrementally loaded.
    04-07-93    Ken      Removed the expr_offset from the struct.
    09-06-91    EYM      Created from dpm_ucode.hxx

    Copyright 1990-1991, LTX Corporation, Westwood, MA

#endif /* CLASS_DOC */

#ifndef DPM_UCODEDEFHXX 
#define DPM_UCODEDEFHXX



typedef struct dpm_ucode_entry
    {
    WORD    label_ref:1 ALIGN_WORD;        /* Signifies label reference in expr_offset */
                                /* not an expression.                       */
    WORD    reg_file:3;      
    WORD    timeset:2;          /* Timing set */
    WORD    dpa_shd:1;
    WORD    burst:1;
    WORD    burst_count:8;
    WORD    wca ALIGN_WORD; 
    } DPM_UCODE_ENTRY;



/* 
 *  Definition of each record that is sent to the TC when incrementally loading 
 *  dpm ucode.  This structure is not used everywhere (often the addr and the 
 *  ucode are simply 'pasted' together without a structure), but it should be 
 *  kept up to date as necessary (the tc uses it)
 */



typedef struct incr_dpm_ucode 
    { 
    LWORD               addr ALIGN_WORD; 
    DPM_UCODE_ENTRY     dpm;
    } INCR_DPM_UCODE; 


 

#endif /* DPM_UCODEDEFHXX */
