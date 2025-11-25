//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: Multi_evS_search_errors.hxx
// Created: Oct. 29, 2004
// Description:
//
#ifndef MULTI_EVS_SEARCH_ERRORS_HXX
#define MULTI_EVS_SEARCH_ERRORS_HXX

#include <stdlib.h>
#include <Multi_Print_Type.hxx>

#undef _my_type
#undef ev_multi_my_type
#undef arith_type

#define _my_type evS_search_errors
#define ev_multi_my_type ev_multi_search_errors
#define print_type TYPE_INT


enum evS_search_errors
{
    EVS_NO_ERRORS,
    EVS_NO_TRANSITION_FAIL, // no transitions - always low
    EVS_NO_TRANSITION_PASS, // no transitions - always high 
    EVS_NO_FAIL_TO_PASS_TRANSITION, // Transition pass to fail only
    EVS_NO_PASS_TO_FAIL_TRANSITION, // Transition fail to pass only
    EVS_MULTI_TRIP,	// multiple transitions (not implemented)
    EVS_BAD_DATA,	// nbad search data
    EVS_NOT_AT_TEST,	// not at valid test condition (cannot find flow node)
    EVS_NO_MCL_CELLS,	// no cells in reduced Master Cell List 
    EVS_NO_AXIS_DEFINED, // no Axis object defined
    EVS_BAD_SEARCH_METHOD, // unsupported search method
    EVS_OUT_OF_AXIS_RANGE, // out of the range of the Axis object
    EVS_USER_ABORT,	// search aborted by user
    EVS_NO_LAST_TEST   // Invalid last etic or rtls for search
};


#include <Multi_Type.hxx>

#endif
