#pragma once
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

// Description: Test ID reservations for each Dlog Title

#include "diagRegistryClass.hxx"

// ---------------------------------------------------------------------------

static DiagRegistry MMW_SLOT_Registry[] = {
    //////////////////////////////////////////////////////////////////////////
    // Description                              First           Last
    // ---------------------------------------  ---------       ---------
    { "Trigger Chk",                           100000000,      100500000 },


    ///////////////////////////////////////////////////////////////////////

    { "", 0, 0 } // Array terminator

};

// ---------------------------------------------------------------------------

