//################################################################################
//   Created:  Jose Avila.  Copyright (C) LTX 1990-2002.  All rights reserved.
//   Purpose:  UserFunction file Connected_to_tester.
//             Returns TRUE, if running in the hardware, and FALSE if in the Simulator.
///   History:
//    7-13-2002  -LDO-  Comment cleanup.
//################################################################################
                                                                                           
#include "Connected_to_tester.hxx"
#include "Connected_to_tester.mid"

//################################################################# Execute
//#  This is the actual main Userfunction, where execution starts.        #
//#########################################################################
boolean Connected_to_tester::Execute(void) {
    return(tr_sp->hwp_to_hw);
}

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not be modfied.#
//#########################################################################
const char* Connected_to_tester::CompileDate() {
    return(__DATE__ " " __TIME__);
} // End of Connected_to_tester::Execute::CompileDate
