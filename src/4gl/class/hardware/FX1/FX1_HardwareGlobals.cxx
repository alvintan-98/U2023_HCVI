/* *****************************************************************************
    Copyright (C) LTX 1989.  All rights reserved.      

    File:     VX6_HardwareGlobals.cxx

    Created:  Rajshri Kumar

    Purpose:  Tester specific reg_test.h  for HardwareTool.

    History:

   ***************************************************************************** */
#include <stdio.h>
#include <stdlib.h>
#include "HWT_Primitives.hxx"



struct evH_reg_dummy_struct evH_reg_info[] = {
#include "FX1_reg_test.h"
  { NULL, NULL, 0, 0, 0, 0, 0, 0, NULL }
};


