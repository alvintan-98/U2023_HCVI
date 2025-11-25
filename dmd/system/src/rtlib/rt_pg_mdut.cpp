/**********************************************************************
 *  Module:     rt_pg_mdut.c
 *  Author:     Lan Hu
 *              Created on 1/22/2002
 *  	        Copyright 2001-2002, Credence Systems Corp.
 *  Purpose:    This file contains the run time library for Kalos2 
 *              Multi DUT
 *  Document:   $/Kalos2/Doc/rt_pg.fm
 *
 *  Notes:		Two OMNIs per board, one Multi DUT circuitry per OMNI
 *
 *  Error Handlding:
 *
 *    1. Check UINT values to be within range;
 *    2. Check pointers to be not null;
 *         
 **********************************************************************/

#include "rt_mc.h"
#include "rt_i960.h"
#include <stdio.h>


#define MAX_FDUT_OR_DDUT_LD_SET 0xf  /* max value of either fail DUT 
                                        or dead DUT load set          */
#define MAX_LD_SET              0xff /* max val of one load set field */
#define DUT_MUX_MAX_SEL         48   /* max input sel for the channel
                                        fail to DUT steering mux      */

