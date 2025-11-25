/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File: ev_pt_alloc.cxx

    Purpose: Implementation of the ev_pt_alloc() RTLS and call_back routine. 

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:

   ***************************************************************************** */
#include <stdio.h> 
#include <math.h>
#include "tr_typedefs.h" 
#include "tester_config.h"
#include "reg_arrays.h"
#include <tpa_stage3.h>
#include "tr_error_codes.h"
#include "pattern_load.h"
#include "packet.h"
#include "rtls_stubs.h"
#include "rtus_stubs.h"
#include "rtts_stubs.h"
#include "rtls_id.hxx"
#include "tpa_rtts.hxx"

/* ***************************************************************************** */
/* RTLS */
/* ***************************************************************************** */

int32
evX_ev_PT_alloc (pt_alloc_struct *, packet_t **r_packet_ptr)
{
    int32 return_value = 0;
    single_int_struct *first_tpa_params = NULL;
    single_int_struct *receive_ptr;
 
    for (int i = 0; i<MAX_TPA; i++) {
	if (r_packet_ptr[i] != NULL) {
	    receive_ptr = (single_int_struct *) r_packet_ptr[i] -> parameter_area;
	    if (first_tpa_params == NULL) {
		first_tpa_params = receive_ptr;
		return_value = receive_ptr -> returned;
	    }
	    else
		if (return_value != receive_ptr -> returned) {
		    return_value = EVe_TPA_NON_SYNC;
		}
	}
    }
    return (return_value);
}

/* ***************************************************************************** */
