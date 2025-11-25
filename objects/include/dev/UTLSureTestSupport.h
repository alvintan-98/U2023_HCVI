/*************************************************************************\
* (c) Copyright 2002-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/// @file 
/// @brief Defines SureTest related model support objects and associated @ref ModelSupport APIs.
/// @SureTest ModelSupport
///
/// This file contains model support objects for accessing the generic objects needed by SureTest.
///
/// class UTLSureTestSupport - Support object for the SureTest to check for CPU instructions in a pattern or pattern burst.

#include "dev/UTLCommonDigitalSupport.h"

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// UTLSureTestSupport class - Class for SureTest model support.
// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/// @brief %UTLSureTestSupport class - SureTest Model Support
/// @par
/// The %UTLSureTestSupport class is used to see if a pattern or burst contains a CPU micro-instruction

class UTLSureTestSupport {
public:

    /// This method returns true if the specified burst or pattern uses CPU instructions.
    /// (REPEAT_CPU, or LOOP_CPU/END_LOOP_CPU).
        static bool ContainsCpuMicroInstruction(const UTL::StringS& BurstOrPatterName);

};




