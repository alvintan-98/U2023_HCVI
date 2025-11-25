//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Int32.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_INT32_HXX
#define MULTI_INT32_HXX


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

#define _my_type int32
#define ev_multi_my_type ev_multi_int32
#define arith_type 1
#define mod_type 1    
#define my_no_type TR_NO_INT

#include <Multi_Type.hxx>

typedef ev_multi_int32 ev_multi_int;

#endif
