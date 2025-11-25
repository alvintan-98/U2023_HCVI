//**************************************************************************************
//      Copyright (C) LTX 2001. All rights reserved.
//
//      Module: ex_GLOBAL.cxx
//
//      Created: Jerry Wang 
//
//      Purpose: Register read/write exception handling routines for the GLOBAL board.
//               which is a pseudo board that contains the global registers that are
//               replicated in each PATI (TSMODE, IGDAT, IGINS etc.)      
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
//         02-02-01  jw  Created (SPR LTXun14290)
//         05-09-02  jw  Add CBALL (SPR LTXun21397)
//         05-10-02  jw  Add _TMCBALL (SPR LTXun21397)
//         
//**************************************************************************************
 
#include <primitives.h>
#include <hwp.h>
#include <pin_group.h>
#include <tpa_context.h>
#include <tpa_test_context.h>
#include <tester_config.h>
#include <RegHandler.hxx>
#include <tr_reg_bit_values.h>

extern int hwbusp_Address;
extern void RestoreTGModeDLLValue(void);
#define PC_DELAY 200e-3
#define SC_DELAY 200e-3
#define PU_DELAY 3.2

/* ***************************************************************************** */

int32 rd_RESET (reg_names reg, int32 instance)
{
    return tr_read (reg, instance);
}
 
void wr_RESET (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
    if ( value & 0x1 )  ev_set_delay (PC_DELAY);
    if ( value & 0x2 )  ev_set_delay (SC_DELAY);
    if ( value & 0x4 )  ev_set_delay (PU_DELAY);
    
    ev_delay_wait();
    hwbusp_Address = reg_info[_TMTEST1].reg_base_addr & 0xFFFFFFFC;
}
 
void wr_RESET_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value);
    if ( value & 0x1 )  ev_set_delay (PC_DELAY);
    if ( value & 0x2 )  ev_set_delay (SC_DELAY);
    if ( value & 0x4 )  ev_set_delay (PU_DELAY);
    
    ev_delay_wait();
}

void config_RESET (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_RESET;
    wset[EVr_AllPinWriteReg] = wr_RESET;
    wset[EVr_StoredStateReg] = wr_RESET_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RESET_SS;
 
    evReg.Configure (reg, rd_RESET, wset);
}

void config__FCRESET (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_RESET;
    wset[EVr_AllPinWriteReg] = wr_RESET;
    wset[EVr_StoredStateReg] = wr_RESET_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RESET_SS;
 
    evReg.Configure (reg, rd_RESET, wset);
}

void config__TMRESET (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_RESET;
    wset[EVr_AllPinWriteReg] = wr_RESET;
    wset[EVr_StoredStateReg] = wr_RESET_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RESET_SS;
 
    evReg.Configure (reg, rd_RESET, wset);
}

/* ***************************************************************************** */

void wr_CBALL(reg_names reg_name, int32, int32 value)
{
  tr_write (reg_name, 0, value);

  boolean AllPinIsOn = (boolean)(value & 0x1);

  evMultiPinMap::SetAllPinWrite(AllPinIsOn);
  ev_conf.SetAllPinWrite( AllPinIsOn );

  evReg.UpdateControl ((AllPinIsOn) ? EVr_AllPinWriteOn : EVr_AllPinWriteOff);
}

void wr_CBALL_SS (reg_names reg_name, int32, int32 value)
{
  tr_write_SS (reg_name, 0, value);

  boolean AllPinIsOn = (boolean)(value & 0x1);

  evMultiPinMap::SetAllPinWrite(AllPinIsOn);
  ev_conf.SetAllPinWrite( AllPinIsOn );

  evReg.UpdateControl ((AllPinIsOn) ? EVr_AllPinWriteOn : EVr_AllPinWriteOff);
}

void config_CBALL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_CBALL;
    wset[EVr_AllPinWriteReg] = wr_CBALL;
    wset[EVr_StoredStateReg] = wr_CBALL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_CBALL_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ***************************************************************************** */

void wr__TMCBALL (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write (_TMCBALL, inst, value );
}
 
void wr__TMCBALL_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write_SS (_TMCBALL, inst, value);
}
 
void config__TMCBALL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr__TMCBALL;
    wset[EVr_AllPinWriteReg] = wr__TMCBALL;
    wset[EVr_StoredStateReg] = wr__TMCBALL_SS;
    wset[EVr_AllPinWriteSSReg] = wr__TMCBALL_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void wr_TSSMODE (reg_names /*reg*/, int32 inst, int32 value)
{
    // The code below is to fix a hardware bug dealing with writing DLL values in TGMODE reg.
    // This exception should be based on hardware config. The bug is present in TGENZ
    // and fixed in TGENZT. At present there is no config check available.
    if (value & 0x3) {
	// since the Test Run ON bit is high, restore the DLL bits 0-3 of TGMODE for all pins
	RestoreTGModeDLLValue();
    }

    tr_write (TSSMODE, inst, value);
}
 
void wr_TSSMODE_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    // The code below is to fix a hardware bug dealing with writing DLL values in TGMODE reg.
    // This exception should be based on hardware config. The bug is present in TGENZ
    // and fixed in TGENZT. At present there is no config check available.
    if (value & 0x3) {
	// since the Test Run ON bit is high, restore the DLL bits 0-3 of TGMODE for all pins
	RestoreTGModeDLLValue();
    }
    tr_write_SS (TSSMODE, inst, value);
}
 
void config_TSSMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    //SPR 74022 2003/05/02 -mpb-
    //If the baseline is less than 5 we have olde TGENZs to we need to enable the
    //register exceptions for TSSMODE so the TGENZ DLL values will get reloaded.
    if (ev_conf.GetBaseline() < 5)
    {
       wset[EVr_NormalReg] = wr_TSSMODE;
       wset[EVr_AllPinWriteReg] = wr_TSSMODE;
       wset[EVr_StoredStateReg] = wr_TSSMODE_SS;
       wset[EVr_AllPinWriteSSReg] = wr_TSSMODE_SS;
       evReg.Configure (reg, NULL, wset);
    }
}

/* ******************************************************************** */


