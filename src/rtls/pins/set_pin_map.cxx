
/******************************************************************************
 *   Copyright (C) LTX 1989.  All rights reserved.      
 *    File: set_pin_map.cxx
 *   Created:  Mark Deome, 3-15-90
 *   Purpose: Implementation of the set_pin_map() RTLS and call_back set_pin_map.
 *   History:
 *   05-01-90  .MED.  Added rtls_id class interface to for id, trace,
 *                    semaphore, and datalog calling. 
 *   03-17-93  vas    Revised for Delta Series
 *   11-17-93  vas    Revised error handling for bad tester pin numbers
 *   12-16-93  vas    Corrected to handle DPS channnels
 *   03-14-94  vas    Updated to use Delta Series hardware config structure
 *   12-08-94  vas    Added configuration check override
 *   12-19-96  vas    Revised for Delta NT (SPR LTXtr08407)
 *   01-08-98  vas    Compiler warning cleanup (SPR LTXtr14591)
 *   05-26-98  jmd    Mods for Synchro DPS' under DNT
 *   07-31-98  vas    Revised for PECHF board (SPR LTXsj22352)
 *    6-17-99  vas    Revised call of evD_pin_flag_reset() for multi-site (SPR LTXun3434)
 *   12-16-02  vas    Revised for pin expansion above 1024 pins (SPR LTXun23525)
 *   08-09-04  vas    Added PECVX/JPEC GTO boards to config (SPR 90653)
******************************************************************************/

#include <stdio.h> 
#include <math.h>
#include <stdlib.h>
#include <param_limits.h> 
//#include <TestProg.hxx>


// ---------------------------------------------------------------------------


extern bool LtxUnitTestProgram;

