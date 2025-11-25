//
// Copyright (C) Trillium A Division of LTX 1994
//               ALL RIGHTS RESERVED
//
// Author: Fannie Ho
// Module: MicroFlow.hxx
// Created: May 24, 1993
// Description: This is the header file of the MicroFlow object. Source Code
//              in $ms/4gl/class/MicroFlow/MicroFlow.cxx. Please refer to the
//              MicroFlow document in $ms/doc/tech for more detail description.
//

#ifndef MICRO_FLOW_HXX
#define MICRO_FLOW_HXX

#include <ev_timer.hxx>
#include <TMBaseMid.hxx>
#include <TMBaseMid_internal.hxx>
#include <array_typedefs.hxx>
#include <PinGroupExpr.hxx>
#include <array_typedefs.hxx>

#ifdef UNUSED_CADENCE
// Categories of event.
enum event_type
{
   MF_FIRST_TYPE = 0,
   MF_DEFAULT = 0,   // Default event type
   MF_GOTO,          // Goto execute a specific event
   MF_RETURN,        // Terminate the execution sequence and generate a result
   // back to the call
   MF_BASESYMBOL,    // Execute a MicroFlow or Level object
   MF_EXPRESSION,    // Execute an expression
   MF_METHOD,        // Execute an event which is programmed by the user
   MF_VALUEFROMTM,   // Execute an expression defined in the test method
   MF_SERIALMODE,    // Execute some events on each site individually
   MF_RESULT_MODE,   // Gather up fail information for each row.
   MF_NOP,           // No operation 
   MF_SET_VARIABLE,  // Execute TM variable write
   MF_GET_VARIABLE,  // Execute TM variable read
   MF_DPRO_SET_VAR,  // Execute DPRO variable write
   MF_DPRO_GET_VAR,  // Execute DPRO variable read
   MF_HEADER,        // For tool use only
   MF_ERROR,         // For tool use only
   MF_LAST_TYPE
};

// Return type of the Exec function in ev_EventRow. 
enum result_type
{
   MF_NextEvent,   // execute next event
   MF_GotoEvent,   // execute specific event
   MF_ReturnEvent, // terminate execution
   MF_SerialEvent,  // execute some events in each site serially
   MF_ResultEvent, // how do we process method results
   MF_AbortEvent   // LTXtr13676 Abort uflow execution when soft reset is pressed
};

// Flag to indicate whether the Value expr of event MF_VALUEFROMTM is
// determined by the TestMethod or the initial value. Use only when
// event type is MF_VALUEFROMTM.
enum tm_source 
{
   MF_SOURCE_DEFAULT,  // initial display is '??' 
   MF_SOURCE_FROMTM,   // the Value expr of event MF_VALUEFROMTM is
   // determined by the Test Method.
   MF_SOURCE_FROMINIT  // the Value expr of event MF_VALUEFROMTM is
   // determined by the default value.
};
#endif // UNUSED_CADENCE

// Local Variables:
// mode: c++
// c-file-style: "Ellemtel"
// End:
#endif
