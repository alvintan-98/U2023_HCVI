//**************************************************************************************
//      Copyright (C) LTX 2001. All rights reserved.
//
//      Module: ex_FACB.cxx
//
//      Created: Ravi Kant
//
//      Purpose: Register read/write exception handling routines for the FACB board.
//               Tester configuration specific register read/write routine setup. The
//               proper register read/write routines are determined according to the
//               tester hardware configuration and are stored in the global register
//               read/write routine address tables of evReg (class RegHandler).
//
//      Limitations & Side effects:
//
//      Coding and Maintenance Information:
//
//      History:
//         15-05-02  crk Created 
//         
////**************************************************************************************
 

#include <stdio.h>
#include <assert.h>
#include <reg_exceptions.h>

/* ******************************************************************** */
/* At present there are no exceptions for FACFX.                        */
/* ******************************************************************** */
