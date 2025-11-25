////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 1996
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      Transfer.hxx
// Created:     Dec 19, 1996
//
// Description: To transfer the region timer array into the waveform datalog.
//
// History:     Date        Comments
//              --------    ----------------------------------------------------
//              12/19/96    Initial implementation by rajanee
//______________________________________________________________________________
//
// Other functions and procedures:
//    transfer_autoprofiler  returns the waveform datalog that contains the
//                           region time event array transformation.
//
//    to_transfer_autoprofiler  Transfers both to a file and a waveform datalog.
//                              The filename will be from the argument, please
//                              refer to
//                                 /vobs/src/include/Profiler/Region_Timer.hxx.
//
////////////////////////////////////////////////////////////////////////////////
//
// Source: /vobs/src/primitives/Profiler/Transfer.cxx
//
////////////////////////////////////////////////////////////////////////////////

#ifndef TRANSFER_HXX
#define TRANSFER_HXX

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include <Profiler/Function_Level.hxx>

// CONSTANT DECLARATION ********************************************************

// CLASS DECLARATION ***********************************************************

class EVW_WFDataLog;

// FUNCTION & PROCEUDRE DECLARATION ********************************************

const EVW_WFDataLog* transfer_autoprofiler( const char* name,
                                            double      start = -1.0,
                                            double      stop  = -1.0,
                                            bool        patch = false );

const EVW_WFDataLog* transfer_autoprofiler( const char*           name,
                                            const Function_Level& fl,
                                            double                time,
                                            double                start = -1.0,
                                            double                stop  = -1.0 ,
                                            bool                  patch = false );

// INLINE DEFINITIONS **********************************************************

//------------------------------------------------------------------------------

#endif // TRANSFER_HXX
