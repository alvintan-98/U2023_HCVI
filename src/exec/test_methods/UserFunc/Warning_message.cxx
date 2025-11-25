//################################################################################
//   Created:  Jose' Avila, 1998.  Copyright (C) LTX 1998-2001.  All rights reserved.
//   Purpose:  This function enables programmers to output messages to Error tool.
//   History:
//################################################################################

#include "Warning_message.hxx"
#include "Warning_message.mid"

//################################################################# Execute
//#  This is the actual main Method function, where execution starts.     #
//#########################################################################
boolean Warning_message::Execute(void) {

    if (WarningMsg != NULL)
        (void)tr_error_handler(ERR_CONTINUE, STD_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, WarningMsg.getSafeString());
    return(TRUE);
} // End of Warning_message::Execute

//############################################################# CompileDate
//#  The compile time stamp routine.  This function SHOULD not be modfied.#
//#########################################################################
const char* Warning_message::CompileDate() {
   return(__DATE__ " " __TIME__);
} // End of Warning_message::CompileDate
