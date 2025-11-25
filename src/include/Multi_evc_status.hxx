//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Brian Paulson
// Module: Multi_evc_status.hxx
// Created: May 04, 2006
// Description:
//
#ifndef MULTI_EVC_STATUS_HXX
#define MULTI_EVC_STATUS_HXX

#include <stdlib.h>
#include <evc_EnumTypes.hxx>

#ifdef _my_type
#undef _my_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#ifdef arith_type
#undef arith_type
#endif

#define _my_type EVc_status
#define ev_multi_my_type ev_multi_evc_status
#define print_type TYPE_INT


#include <Multi_Type.hxx>

#endif
