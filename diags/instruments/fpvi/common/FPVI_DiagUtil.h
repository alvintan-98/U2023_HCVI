#pragma once
/**************************************************************************
 * (c) Copyright 2023-2023, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: FPVI_DiagUtil.h
//
// Purpose: Utility functions for use by FPVI diags.
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/PinSupport.h" // for UTL::PinML

// ---------------------------------------------------------------------------

class FPVI_DcvUtil {
public:
    enum: int {INVALID = -1};

    // Returns an equivalent PinML and IPinML for VI A pins from the input pin list iPins.
    static void getAPins(const utl_IPinML &iPins, UTL::PinML &viAPins, utl_IPinML &viAiPins);

    static int getRelChannelId(const int instrRelId);

};

// ---------------------------------------------------------------------------
