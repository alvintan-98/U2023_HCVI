/******************************************************************
 *  Module:     rt_pg_chan_mux.c
 *  Author:     Lisa Xiang
 *				Creatd on 5/21/2001
 *  	        Copyright 2001, Credence System, Inc.
 *  Purpose:    This file contains the run time library for setting 
 *              PG bit-channel steering muxes.
 *  Note:		1. All the "get" functions need to be modified when 
 *				   more OMNIs are added.
 ******************************************************************/

#include "rt_mc.h"
#include "rt_i960.h"
#include "stdio.h"

/* Typical values for each "datalist" element ranges from 0 to 35,
 * but the mux output can be forced to 0 by letting the "datalist" 
 * element value=36. Other element values are invalid.
 */
#define MAX_CH_DAT_SEL	37
#define MAX_CH_ADD_SEL  RT_SCRAM_HI

