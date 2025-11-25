/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jeff McAlpine
 * dc100_status_page.h  --  
 * 
 *******************************************************************************
 */

#ifndef DC100_STATUS_PAGE_H
#define DC100_STATUS_PAGE_H

#include "ltx_std.h"


typedef struct
{
    FLOAT   answer  ; /* -110.0 to 110.0 */
    FLOAT   max_val ; /* -110.0 to 110.0 */
    FLOAT   max_dev ; /* 0.0 to max_val */
    WORD    port    ; /* Discon, Balanced, SE +/-, CAL, CMRR */
    WORD    channel ; /* NONE, 1 to 4 */
    WORD    dvm_cxn ; /* Discon, Conn */
    WORD    mode    ; /* ?, HR, NL, DF */
    WORD    result  ; /* VAL(0), AVG(1) */
    WORD    lpf     ; /* OFF, ON */
    WORD    nulled  ; /* presently nulled? */
    WORD    points  ; /* 0 to 32768(0x8000) - for averaging */
    /* THE FOLLOWING ARE FOR DEBUGGING ONLY */
    WORD    vrng    ;
    COUNT   adc_1   ;
    COUNT   adc_2   ;
    LWORD   raw     ;
    WORD    p2g     ;

} DC100_STATUS_T;


/* This is the size of PACKED struct -- used by EDITOR */
#define DC100_STATUS_T_LEN sizeof(DC100_STATUS_T)

/* measure mode definitions */
#define DC100_MODE_UNDEF    0
#define DC100_MODE_HR       1
#define DC100_MODE_NL       2
#define DC100_MODE_DF       3

/* port definitions */
#define DC100_PORT_DCON     0
#define DC100_PORT_BAL      1
#define DC100_PORT_SEPLUS   2
#define DC100_PORT_SEMINUS  3
#define DC100_PORT_CAL      4
#define DC100_PORT_CMRR     5
#define DC100_PORT_UNKWN    6


    

    
/*
 * Local Variables:
 * c-file-style: "ltx"
 * End:
 *
 */
#endif

