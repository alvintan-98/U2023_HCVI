//
// Copyright (C) Trillium A Division of LTX 1999
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: evx_commands.hxx
// Created: May 28, 1999
// Description:  This file is to hold the signatures for the functions
// used in evx_commands.cxx.
//

#ifndef EVX_COMMANDS_HXX
#define EVX_COMMANDS_HXX

#include <include/ltx_std.h>


/*********************************************************************
ev_reset_exec is used by enVison tools to send a reset command
to envif.  To send a hard reset to envif, execute this command
twice. To log a reason for the reset to Tester Archive, pass a 
string describing why the reset was initiated (256 chars max). 
*********************************************************************/
void ev_reset_exec(const char* reason = NULL);


/*********************************************************************
ev_mtbfErrorLog is used by enVision tools to send write data
into the mtbf log files.
int sig - The signal number that was used to catch the event.
TEXT *event - The event that you want to enter in the log.
              Typically this is either "crash" or "hang".
	      If the program crashed then "crash" should be
	      entered.
TEXT *object_name - The name of the object or program that 
                     cuased the event.
TEXT *comment - Any comment that should be associated with the event.
                If comment is NULL then a common comment is used.
*********************************************************************/
void ev_mtbfErrorLog(int sig, const TEXT *event, const TEXT *object_name, const TEXT *comment = NULL, boolean fatal = FALSE, int (*trace_func)(const char *cmd) = NULL);



// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
#endif

