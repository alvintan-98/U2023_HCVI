//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_EV_Pgid.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_EV_PGID_HXX
#define MULTI_EV_PGID_HXX

#include <stdio.h>
#include <stdlib.h>
#include <Pgid.hxx>

#ifdef _my_type
#undef _my_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define _my_type EV_Pgid
#define ev_multi_my_type ev_multi_EV_Pgid

#include <Multi_Type.hxx>

#endif
