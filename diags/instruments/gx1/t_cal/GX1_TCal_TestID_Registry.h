///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2013 by LTX-Credence, Milpitas, California.              //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    LTX-Credence reserves all rights, title and interest with respect  //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Author : Sam Kirk
// Module : GX1_TCal_TestID_Registry.h
// Created: 04/19/2013
// Description:
//    GX1 Timing Calibration and Timing Verification Test IDs.
//
//    Once these Test IDs are created and released, they may only be added to.
//    This ensures backward compatbility of logged data with future releases.
//
//    The IDs need only be unique, however, within the scope of GX1 Timing
//    Calibration and Timing Verification since separate log files for GX1
//    Calibration and Verification are used  apart from those in GX1 Checkers
//    and GX Levels Calibration and Verification and any assorted GX1
//    Utilities.
//
//    Note also that separate files for Timing Calibration and Timing
//    Verification are created even though the IDs are defined here and
//    defined to completely separate.
//
// History:
//    04/19/2013  -skirk- Created. 
//
///////////////////////////////////////////////////////////////////////////
#pragma once

#if !defined (CLASSDIAGREGISTRY_HXX)
#include <diagRegistryClass.hxx>
#endif

static DiagRegistry GX1_TCal_Registry[]
= {
///////////////////////////////////////////////////////////////////////////
// Description                                      First           Last
// ---------------------------------------          -----           ------
   { "TCal: Vernier Span Cal",                      110000000,      120000000 },
   { "TCal: Fixture Cal",                           120000000,      125000000 },
   { "TCal: Incident Edge DriveAlign Cal",          125000000,      130000000 },
   { "TCal: Drive Alignment Cal",                   130000000,      140000000 },
   { "TCal: Compare Alignment Cal",                 140000000,      150000000 },
   
   { "TVrf: By-8 pin group Timing Accuracy Vrf",    220000000,      230000000 },
   { "TVrf: Compare Edge Placement Accuracy",       230000000,      240000000 },   
   { "TVrf: Manual Drive Align Verify",             250000000,      260000000 },   
   { "TVrf: Drive Alignment Verify",                270000000,      280000000 },   
   { "TVrf: Vernier Span Vrf",                      280000000,      280010000 },
   { "TVrf: Vernier Linearity Vrf",                 280010000,      280020000 },
   { "TVrf: Timing Verify (Odd_Even FB)",           280020000,      290000000 },
   { "TDR Measure",                                 290000000,      295000000 },
   { "Timing FB Continuity Verify",                 300000000,      310000000 },


///////////////////////////////////////////////////////////////////////////

   { "", 0, 0 } // Array terminator

};

