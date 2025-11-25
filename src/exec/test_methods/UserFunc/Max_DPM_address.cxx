//################################################################################
//   Created:  Jose Avila,  Date 3-20-2002.  Copyright (C) LTX 2002.  All rights reserved.
//   Purpose:  Return the last DPM address configured on the tester in use.
//   History:
//################################################################################

#include "Max_DPM_address.hxx"
#include "Max_DPM_address.mid"
#include <tester_struct.h> // for ev_ts

//################################################################# Execute
//#  This is the actual main TestMethod function, where execution starts  #
//#########################################################################
int Max_DPM_address::Execute(void) {
Region_Timer rt("Max_DPM_address::Execute", __FILE__, __LINE__, 0);
    return(ev_ts->UserConfig.DPM.max);
} // End of Max_DPM_address::Execute

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not me modfied.#
//#########################################################################
const char* Max_DPM_address::CompileDate() {
    return __DATE__ " " __TIME__;
} // End of Max_DPM_address::CompileDate
