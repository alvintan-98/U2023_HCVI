//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Double.hxx
// Created: Nov 08, 1994
// Description:
//

#ifndef MULTI_DOUBLE_HXX
#define MULTI_DOUBLE_HXX

#include <stdio.h>
#include <stdlib.h>
#include <Multi_Print_Type.hxx>

#ifdef _my_type
#undef _my_type
#endif

#ifdef my_no_type
#undef my_no_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define _my_type double
#define ev_multi_my_type ev_multi_double
#define arith_type 1
#define print_type TYPE_DOUBLE
#define my_no_type TR_NO_FLOAT

#include <Multi_Type.hxx>


#endif
