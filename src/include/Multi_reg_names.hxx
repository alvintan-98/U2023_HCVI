//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_reg_names.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_REG_NAMES_HXX
#define MULTI_REG_NAMES_HXX

#include <stdio.h>
#include <stdlib.h>
#if STAGE <= 2
#include <stage_dependencies.h>
#else
#include <register_names.h>
#endif

#ifdef my_type
#undef my_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define my_type reg_names
#define ev_multi_my_type ev_multi_reg_names

#include <Multi_Type.hxx>

#endif
