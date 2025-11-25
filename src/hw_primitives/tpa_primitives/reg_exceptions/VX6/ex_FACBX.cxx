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
#include <tr_typedefs.h>
#include <reg_arrays.h>
#include <tester_config.h>
#include <rtus_bit_codes.h>
#include <tr_reg_bit_values.h>
#include <primitives.h>
#include <tpa.h>
#include <rtts_macros.h>
#include <reg_exceptions.h>
#include <tpa_context.h>
#include <ev_stored_state.h>
#include <hwp.h>
#include <tpa_test_context.h>
#include <RegHandler.hxx>
#include <ev_ltsmap.h>



void wr__TSSMODEAB (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write (_TSSMODEAB, inst, value);
}
 
void wr__TSSMODEAB_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write_SS (_TSSMODEAB, inst, value);
}
 
void config__TSSMODEAB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr__TSSMODEAB;
    wset[EVr_AllPinWriteReg] = wr__TSSMODEAB;
    wset[EVr_StoredStateReg] = wr__TSSMODEAB_SS;
    wset[EVr_AllPinWriteSSReg] = wr__TSSMODEAB_SS;
    evReg.Configure (reg, NULL, wset);
}


/* ******************************************************************** */


void wr__TSSMODEAC (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write (_TSSMODEAC, inst, value);
}
 
void wr__TSSMODEAC_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write_SS (_TSSMODEAC, inst, value);
}
 
void config__TSSMODEAC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr__TSSMODEAC;
    wset[EVr_AllPinWriteReg] = wr__TSSMODEAC;
    wset[EVr_StoredStateReg] = wr__TSSMODEAC_SS;
    wset[EVr_AllPinWriteSSReg] = wr__TSSMODEAC_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ****************  FACFX hardware primitives **************************/

void config__FCTSSMODE1(reg_names)
{
	// No exception needed
	// evReg.Configure (reg, NULL, wset);
}

void config__FCRESET1(reg_names)
{
	// No exception needed
	// evReg.Configure (reg, NULL, wset);
}

