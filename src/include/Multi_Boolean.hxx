//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_Boolean.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_BOOLEAN_HXX
#define MULTI_BOOLEAN_HXX

#include <stdio.h>
#include <stdlib.h>

#ifdef _my_type
#undef _my_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define _my_type boolean
#define ev_multi_my_type ev_multi_boolean

#include <Multi_Type.hxx>

#endif
