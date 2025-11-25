/*******************************************************************************
 *             Copyright 1999, LTX Corporation, Westwood, MA
 *
 * Author: Jerry Rubino
 * rfmp_enum_strings.c  --  Strings that go with rfmp enumerated variables
 * 
 *******************************************************************************
 *
 *  00-08-18    gjr     Added other useful functions
 *  00-08-07    dlr     Created from rfp_enum_strings.c
 *  00-08-15    dlr     Added 5'th RF gen
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "include/head_util.h"
#include "include/rfmp_enum_strings.h"

#define RFMP_UNDERLINE "================================================="

//Note: MAX_HEAD_NUM is defined as 1 now

WORD rfmp_port_to_meas_mod_map[RFMP_MAX_PORTS] = RFMP_PORT_TO_MEAS_MOD_MAP;
WORD rfmp_meas_mod_to_digitizer_map[MAX_HEAD_NUM][RFMP_MEAS_MOD_PER_HEAD] = {RFMP_MEAS_MOD_TO_DIGITIZER_MAP};//,RFMP_MEAS_MOD_TO_DIGITIZER_MAP};

#ifdef RFMP_TEMPLATE  /* Cut and paste as needed */
TEXT *get__str ( WORD index )
    {
    switch ( index )
        {
        case   :  return "";
        default:  return "";
        }
    return "";
    }
#endif



