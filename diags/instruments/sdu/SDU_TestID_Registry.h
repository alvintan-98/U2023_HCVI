#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: SDU_TestID_Registry.h
// Created: June 15, 2010
// Description:
//             Implementation of class for SDU CBIT functionality test.
//
// History:
//            2010/06/18  -mpb- Created.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <diagRegistryClass.hxx>

static DiagRegistry SDU_ck_Registry[]
= {
   //////////////////////////////////////////////////////////////////////////
   // Description                                         First           Last+1
   // ------------------------------------------          -----           ------
   { "SDU Register Test",                                100000000,       110000000 },
   { "SDU Reference Clock Status",                       110000000,       120000000 },
   { "SDU CBITs Test",                                   120000000,       130000000 },
   { "SDU Scope Sync Test",                              130000000,       140000000 },
   { "SDU DUT Board Utility Power Test",                 140000000,       150000000 },
   { "SDU DUT Board Status Signal Test",                 150000000,       160000000 },
   { "SDU DC Bus Test",                                  160000000,       170000000 },
   { "SDU DUT Board Register Bus Test",                  170000000,       180000000 },
   { "SDU DUT Board I2C Bus Test",                       180000000,       190000000 },
   { "SDU DUT Board I2C EEPROM Bus Test",                190000000,       200000000 },
   { "SDU DUT Board SPI Bus Test",                       200000000,       210000000 },
   { "SDU DUT Board Event Bus Test",                     210000000,       220000000 },
   { "SDU DUT Board IO Test",                            220000000,       230000000 },
   { "SDU Power Monitor Test",                           400000000,       410000000 },
   { "Cleanup",                                          410000000,       420000000 },
   //////////////////////////////////////////////////////////////////////////
   { "", 0, 0 } // Array terminator
};

const int TEST_ID_SLOT_INC = 100000;
