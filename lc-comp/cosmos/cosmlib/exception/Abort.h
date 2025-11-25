/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 * Contains abort interface usable in Windows / Linux 
 *   with all processes / tools / threads.
 *
 *  Concept is that all runtime threads will call:  COSMOS_ABORT_CHECK(...)
 *   at various times in the execution flow of runtime active threads.
 *
 *   If an abort is active, an 
 *        std::exception->Cosmos::BaseException->BaseAbort exception 
 *    is thrown, using the standard C++ exception handler to clean 
 *    up any needed information.  The top-level handler within the thread
 *    is expected to be setup to properly handle the abort message without
 *    letting it be treated as a Exception condition.  
 *   The abort captures the position it was detected at and using the 
 *   exception structure can accumulate these as it is processed up the
 *   call stack.
 *
 *  The checkPoint mechanism is very light-weight, talking approx 110ns on
 *   a 2Ghz or faster CPU when the abort is not activated.
 *
 *   The Check MUST be performed within any wait loops performed and is 
 *   built into the low-level system wait methods, such as:
 *
 *      Cosmos::MutexCondition::wait 
 *      Cosmos::MicroSecDelay::wait / isDone 
 *
 *   This should result in NO direct usage of this mechansim in any driver
 *   code where the standard system mechanisms handle this correctly.
 *
 *   Where direct access is performed, BaseAbort::MaxCheckPointMicroSec must 
 *   be used as the maximum time between performing a COSMOS_ABORT_CHECK.
*/
/*
Acknowledgments: 
     Developed based on XTOS abort concept that was yet to be implemented.
*/

#include "BaseAbort.h"

//-----------------------------------------------------------------------------
// Internal usage.
#define COSMOS_ABORT_CHECK(method,info)\
    { if (Cosmos::BaseAbort::CheckPoint()) \
          throw Cosmos::BaseAbort(method,info,__FILE__,__LINE__); }

//-----------------------------------------------------------------------------
