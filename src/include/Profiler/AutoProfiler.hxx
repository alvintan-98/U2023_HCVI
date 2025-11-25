////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1997
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      AutoProfiler.hxx
// Created:     Jan 30, 1997
//
// Description: An interface to the AutoProfiler's mechanism -- enable, disable,
//              reset, and transfer.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              01/30/97    Initial implementation by rajanee
//______________________________________________________________________________
//
// Other functins and procedures:
//    enable_profiler      enables the autoprofiler in the appropriate processor
//                         given by sending a message to ghost.
//
//    disable_profiler     disables the autoprofiler in the appropriate
//                         processor given by sending a message to ghost.
//
//    reset_profiler       resets the autoprofiler's region timer array in the
//                         appropriate processor given by sending a message to
//                         ghost.
//
//    transfer_profiler    transfers the autoprofiler's region timer array in
//                         the appropriate processor given into the waveform
//                         datalog to be displayed by sending a message to
//                         ghost.
//
//    show_list_profiler   shows the region timer list of the appropriate
//                         processor by sending a message to ghost.
//
//    show_level_profiler  shows the region timer list in a function level of
//                         the appropriate processor by sending a message to a
//                         ghost.
//
//    show_summary_profiler  shows the region time summary as a percentage of a
//                           total time by sending a message to a ghost
//
//    processing_profiler  is called by one of the cases in Ghost.cxx main loop
//                         to process the message structure dealing with the
//                         autoprofiler - enable, disable, reset, or transfer.
//
//    getting_beginning_time_profiler  is called at the beginning of the test
//                                     program to capture the time when the test
//                                     program starts.
//
//    getting_ending_time_profiler     is called at the end of the test program
//                                     to capture the time when the test
//                                     programs ends.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/AutoProfiler.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef AUTOPROFILER_HXX
#define AUTOPROFILER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

// CONSTANT DECLARATION ********************************************************

enum profiler_status { PROFILER_IDLE = 0, PROFILER_RESET, PROFILER_START,
                       PROFILER_TRANSFER, PROFILER_DAMAGED, PROFILER_LAST }; 

// CLASS DECLARATION ***********************************************************

struct msgstruct;

// FUNCTION & PROCEUDRE DECLARATION ********************************************

void processing_profiler( msgstruct& msg );

//------------------------------------------------------------------------------

#endif // AUTOPROFILER_HXX
