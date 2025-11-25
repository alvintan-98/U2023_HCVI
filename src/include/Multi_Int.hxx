//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Int32.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_INT_HXX
#define MULTI_INT_HXX

#include <Multi_Int32.hxx>

/* we now have some global methods "EVt_ABS" for example that are expanded in the Multi_Arith_Type.hxx
 * which cause multiple definitions between ev_multi_int32 and ev_multi_int32 (these are the same)
 * so lets just typedef ev_multi_int32 to be a ev_multi_int32 since ev_multi_int32 is going away to reduce
 * 64 headaches
 * 
 * Brune 7/2004 GCC port
 * */



#if 0

#include <stdio.h>
#include <stdlib.h>

#ifdef _my_type
#undef _my_type
#endif

#ifdef my_no_type
#undef my_no_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define _my_type int
#define ev_multi_my_type ev_multi_int32
#define arith_type 1
#define mod_type 1
#define my_no_type TR_NO_INT

#include <Multi_Type.hxx>

#endif

#endif
