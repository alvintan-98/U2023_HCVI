/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File:     VX6_HardwareGlobals.cxx

    Created:  Rajshri Kumar

    Purpose:  Tester specific reg_test.h  for HardwareTool.

    History:

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include "tester_config.h"
#include "statement_id.h"
#if !defined(PHASE_EV_LIB)
#include "rtls_stubs.h"
#endif
#include "rtus_stubs.h"
#include "primitives.h"
#include "param_enums.h"
#include "TestProg.hxx"
#include "rtts_stubs.h"
#include "HWT_Primitives.hxx"
#include "pattern_load.h"


#if defined(PHASE_EXEC_LIB)

struct evH_reg_dummy_struct evH_reg_info[] = {
#include "VX6_reg_test.h"
  { NULL, NULL, 0, 0, 0, 0, 0, 0, NULL }
};

#endif				/* if PHASE_EXEC_LIB */

