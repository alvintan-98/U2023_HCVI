#pragma once
/****************************************************************************\
* (c) Copyright 2020, Cohu, Inc.                                             *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of Cohu. Unless otherwise agreed to in writing         *
*   by Cohu, you have no license to use or exploit this program, and         *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of Cohu. All Rights Reserved.                   *
\****************************************************************************/

 // Description: Test ID reservations for each Dlog Title 

#include <diagRegistryClass.hxx>

static DiagRegistry WDSP_cal_Registry[] 
= {
//////////////////////////////////////////////////////////////////////////
// Description                                 First           Last
// ---------------------------------------     --------        -------
   { "SGMA Generator Cal",                     10000000,       50000000 },
   { "SGMA Generator Cal Check",               50000000,       60000000 },
   ///////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};
