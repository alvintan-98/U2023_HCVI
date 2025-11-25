//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Neela Majumder
// Module: Multi_evc_Pgid.hxx
// Created: Oct 21, 1994
// Description:
//

#ifndef MULTI_EVC_PGID_HXX
#define MULTI_EVC_PGID_HXX

#if (PHASE_EXEC_LIB || PHASE_EXEC_TOOLS)
			// Since evc_Pgid.cxx compiles only under EXEC_LIB
#include <stdio.h>
#include <stdlib.h>
#include <evc_Pgid.hxx>
#include <Multi_Print_Type.hxx>

#ifdef _my_type
#undef _my_type
#endif

#ifdef ev_multi_my_type
#undef ev_multi_my_type
#endif

#define _my_type evc_Pgid
#define ev_multi_my_type ev_multi_evc_Pgid

#define print_type TYPE_EVC_PGID
#include <Multi_Type.hxx>

#endif  /* PHASE_EXEC_LIB || PHASE_EXEC_TOOLS */

#endif
