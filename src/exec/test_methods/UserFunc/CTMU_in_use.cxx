//################################################################################
//   Created:  Jose Avila,  Date 3-14-2002.  Copyright (C) LTX 2002.  All rights reserved.
//   Purpose:  Return TRUE if CTMU is being used.
//   History:
//################################################################################

#include "CTMU_in_use.hxx"
#include "CTMU_in_use.mid"
#include <tester_struct.h> // for ev_ts

//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
boolean CTMU_in_use::Execute(void) {
Region_Timer rt("CTMU_in_use::Execute", __FILE__, __LINE__, 0);
    return(ev_ts->UserConfig.ctmu);
} // End of CTMU_in_use::Execute

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#########################################################################
const char* CTMU_in_use::CompileDate() {
    return __DATE__ " " __TIME__;
} // End of CTMU_in_use::CompileDate
