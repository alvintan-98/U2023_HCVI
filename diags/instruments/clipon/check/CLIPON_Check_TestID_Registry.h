#pragma once
/*************************************************************************\
* (c) Copyright 2015 LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module : CLIPON_RegisterTest.cpp
// Purpose: Test ID reservations for each Dlog Title
// History: 03/12/2015 Adel Sawaya.  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////

#include "diagRegistryClass.hxx"

static DiagRegistry CLIPON_ck_Registry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     -----           ------
   { "Board ID Chk",                               100000000,      110000000 },
   { "Power Monitor Chk",                          110000000,      120000000 },
   { "Bowtie Voltage Power Monitor Chk",           120000000,      130000000 },
   { "Register Chk",                               130000000,      140000000 },
   { "DC Cal Bus Chk",                             140000000,      150000000 },
   { "Data Bus Chk",                               150000000,      160000000 },
   { "DUT IO Chk",                                 160000000,      170000000 },
   { "Event Bus Chk",                              170000000,      180000000 },
   { "CPI Temperature Sensor Chk",                 180000000,      190000000 },
   { "Register",                                   190000000,      200000000 },
   { "Databus",                                    200000000,      210000000 },

   { "Clean Up",                                   810000000,      820000000 },


   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
