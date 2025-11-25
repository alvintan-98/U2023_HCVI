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
 
#include <tpa_context.h>

#ifndef ev_GetTime_hxx
#endif

extern int hwbusp_Address;
#define PC_DELAY 1e-3
#define SC_DELAY 500e-6
#define PU_DELAY 3.2
#define PLL_DELAY 10e-3
#define HF_DELAY  10e-6
#define MH_DELAY  3e-6
#define TSSCLR_DELAY 10e-6

static void ev_delay_timer (double delay) {
    
    if (delay < 1.0e-6)
	delay = 1.0e-6;
    volatile double current_time = ev_GetTime();
    double stop_time = current_time + delay;
    while (current_time <= stop_time)
	current_time = ev_GetTime();
}


/* ***************************************************************************** */

int32 rd_RESET(reg_names /*reg_name*/, int32)
{
  return 0;  // This register cannot be read from hardware
}
void wr_RESET (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
    
    if ( value & BIT_0 )  ev_set_delay (PC_DELAY);
    if ( value & BIT_1 )  ev_set_delay (SC_DELAY);
    if ( value & BIT_2 )  ev_set_delay (PU_DELAY);
    if ( value & (BIT_29 | BIT_30 | BIT_31))  ev_set_delay (PLL_DELAY);    
    if ( value & (BIT_28)) ev_set_delay (HF_DELAY);
    if ( value & (BIT_27)) ev_set_delay (MH_DELAY);
    
    if ( value & ( BIT_1 | BIT_2 ) ) {
	ev_conf.ResetCachedSEGEN ();	// Reset the SEGEN cache on PURST and SCLR
	evReg.Write(CBALL, 0, BIT_1 | BIT_3); 
	ev_PPMU_Cache_Reset();
    }

    if (value & BIT_1) {
      // force scan shift load data to be reprogramed.
      if (cxt)
	cxt->SetCurrentScanLoadId(-1);
    }
    
    ev_delay_wait();
    hwbusp_Address = reg_info[_TMTEST1].reg_base_addr & 0xFFFFFFFC;

    /* FX1 PEBIBB rev 28 & 29 contains functionality to move the
     * FAFMTMD hold bit from bit 4 to bit 22. The BIBB uses a cache
     * to support this functionality is only reset upon PURST. It is 
     * not reset upon SCLR. However, the true PATGEN register is 
     * reset upon SCLR. The logic below is to ensure the PEBIBB cache
     * is cleared upon SCLR.
     */
    if ( value & BIT_1 ) {
	evReg.Write (CBALL, 0, 3);
	evReg.Write (FAFMTMD, 0,    0x800020);
	evReg.Write (FAFMTMDCTA, 0, 0x800020);
	evReg.Write (FAFMTMDCTB, 0, 0x800020);
	evReg.Write (FAFMTMDCTC, 0, 0x800020);
	evReg.Write (FAFMTMDCTD, 0, 0x800020);
	evReg.Write (CBALL, 0, 2);
    }
}
 
void wr_RESET_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value);
    if ( value & BIT_0 )  ev_set_delay (PC_DELAY);
    if ( value & BIT_1 )  ev_set_delay (SC_DELAY);
    if ( value & BIT_2 )  ev_set_delay (PU_DELAY);
    if ( value & (BIT_29 | BIT_30 | BIT_31))  ev_set_delay (PLL_DELAY);    
    if ( value & (BIT_28)) ev_set_delay (HF_DELAY);
    if ( value & (BIT_27)) ev_set_delay (MH_DELAY);
    
    if ( value & ( BIT_1 | BIT_2 ) ) {
	ev_conf.ResetCachedSEGEN (TRUE);	// Reset the SEGEN cache on PURST and SCLR
	evReg.Write(CBALL, 0, BIT_1 | BIT_3);
	ev_PPMU_Cache_Reset();
    }
    
    ev_delay_wait();

    /* FX1 PEBIBB rev 28 & 29 contains functionality to move the
     * FAFMTMD hold bit from bit 4 to bit 22. The BIBB uses a cache
     * to support this functionality is only reset upon PURST. It is 
     * not reset upon SCLR. However, the true PATGEN register is 
     * reset upon SCLR. The logic below is to ensure the PEBIBB cache
     * is cleared upon SCLR.
     */
    if ( value & BIT_1 ) {
	evReg.Write (CBALL, 0, 3);
	evReg.Write (FAFMTMD, 0,    0x800020);
	evReg.Write (FAFMTMDCTA, 0, 0x800020);
	evReg.Write (FAFMTMDCTB, 0, 0x800020);
	evReg.Write (FAFMTMDCTC, 0, 0x800020);
	evReg.Write (FAFMTMDCTD, 0, 0x800020);
	evReg.Write (CBALL, 0, 2);
    }
}

void config_RESET (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_RESET;
    wset[EVr_AllPinWriteReg] = wr_RESET;
    wset[EVr_StoredStateReg] = wr_RESET_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RESET_SS;
 
    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));    
    rset[EVr_NormalReadReg] = rd_RESET;
    rset[EVr_AllPinReadReg] = rd_RESET;	

    evReg.Configure (reg, rset, wset);
}

void config__FCRESET (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_RESET;
    wset[EVr_AllPinWriteReg] = wr_RESET;
    wset[EVr_StoredStateReg] = wr_RESET_SS;
    wset[EVr_AllPinWriteSSReg] = wr_RESET_SS;
 
    evRegReadSet rset;
    rset[EVr_NormalReadReg] = tr_read;
    rset[EVr_AllPinReadReg] = tr_read;	

    evReg.Configure (reg, rset, wset);
}

/* ***************************************************************************** */

int32 rd_CBALL(reg_names /*reg_name*/, int32)
{
  int32 value = evReg.GetReadControl () == EVr_AllPinReadReg ? BIT_0 : 0; // all-pin-write
  value |= ev_conf.GetCachedAutoIncr() & BIT_2; //auto-incr
  
   return value;
}

void wr_CBALL(reg_names reg_name, int32, int32 value)
{
    tr_write (reg_name, 0, value);

    if (value & BIT_1) {	// Check All-Pin write protect
	boolean AllPinIsOn = (boolean)(value & BIT_0);

	evMultiPinMap::SetAllPinWrite(AllPinIsOn);
	ev_conf.SetAllPinWrite( AllPinIsOn );

	evReg.UpdateControl ((AllPinIsOn) ? EVr_AllPinWriteOn : EVr_AllPinWriteOff);
    }
    if (value & BIT_3) 	
        ev_conf.SetCachedAutoIncr(value & BIT_2); 
}

void wr_CBALL_SS (reg_names reg_name, int32, int32 value)
{
    tr_write_SS (reg_name, 0, value);

    if (value & BIT_1) {	// Check All-Pin write protect
	boolean AllPinIsOn = (boolean)(value & BIT_0);

	evMultiPinMap::SetAllPinWrite(AllPinIsOn);
	ev_conf.SetAllPinWrite( AllPinIsOn );

	evReg.UpdateControl ((AllPinIsOn) ? EVr_AllPinWriteOn : EVr_AllPinWriteOff);
    }
    if (value & BIT_3)	
        ev_conf.SetCachedAutoIncr(value & BIT_2); 
}

void config_CBALL (reg_names reg)
{
    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));
    rset[EVr_NormalReadReg] = rd_CBALL;
    rset[EVr_AllPinReadReg] = rd_CBALL;
    
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_CBALL;
    wset[EVr_AllPinWriteReg  ] = wr_CBALL;
    wset[EVr_StoredStateReg  ] = wr_CBALL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_CBALL_SS;
    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

int32 rd_SEGEN (reg_names /* reg */, int32 instance)
{
    int32 value = evReg.Read (_FCSEGEN, instance);
    ev_conf.SetCachedSEGEN (value);
	
    return value;
}

void wr_SEGEN (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_16) {
	ev_conf.SetCachedSEGEN (value);
    }
    tr_write (reg, inst, value);
}

void wr_SEGEN_SS (reg_names reg, int32 inst, int32 value)
{
    if (value & BIT_16) {
	ev_conf.SetCachedSEGEN (value, TRUE);
    }
    tr_write_SS (reg, inst, value);
}

void config_SEGEN (reg_names reg)
{
    evRegReadSet rset;
    memset (rset, char (0), sizeof (rset));
    rset[EVr_NormalReadReg] = rd_SEGEN;
    rset[EVr_AllPinReadReg] = rd_SEGEN;
    
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_SEGEN;
    wset[EVr_AllPinWriteReg  ] = wr_SEGEN;
    wset[EVr_StoredStateReg  ] = wr_SEGEN_SS;
    wset[EVr_AllPinWriteSSReg] = wr_SEGEN_SS;
    evReg.Configure (reg, rset, wset);
}

/* ******************************************************************** */

void wr_TSSCLR (reg_names reg, int32 inst, int32 value)
{
    if ((value & (BIT_1 | BIT_0)) == (BIT_1 | BIT_0)) {
	value = 0xB9A0A0A0;	// Pass down the TSDLY Start/Stop value for CT/CH PATGEN
	tr_write (reg, inst, value);
	ev_delay_timer (TSSCLR_DELAY);
    }
}

void wr_TSSCLR_SS (reg_names reg, int32 inst, int32 value)
{
    // Protect against being called as part of Stored State
    ev_SS_Exception (reg, inst, value);
}

void config_TSSCLR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_TSSCLR;
    wset[EVr_AllPinWriteReg  ] = wr_TSSCLR;
    wset[EVr_StoredStateReg  ] = wr_TSSCLR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSSCLR_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void wr_TSSMODE (reg_names reg, int32 inst, int32 value)
{
    if ((value & (BIT_31 | BIT_30)) == (BIT_31 | BIT_30)) {
	// Native TSSMODE write
	value &= ~(BIT_31 | BIT_30);
    }
    else if ((value & (BIT_1 | BIT_0)) == (BIT_1 | BIT_0)) {		// Execute from idle
	// Non-Native TSSMODE write
	evReg.Write (TSSCLR, 0, (BIT_1 | BIT_0));	// Use evReg.Write as TSSCLR has exception defined
	ev_conf.SyncToFirmware();
    }
    else if ((value & (BIT_11 | BIT_10)) == (BIT_11 | BIT_10)) {	// Continue from Keep Alive
	ev_conf.SyncToFirmware();
    }
    tr_write (reg, inst, value);
}

void wr_TSSMODE_SS (reg_names reg, int32 inst, int32 value)
{
    if ((value & (BIT_31 | BIT_30)) == (BIT_31 | BIT_30)) {
	// Native TSSMODE write
	value &= ~(BIT_31 | BIT_30);
    }
    else if ((value & (BIT_1 | BIT_0)) == (BIT_1 | BIT_0)) {
	// Non-Native TSSMODE write
	evReg.Write (TSSCLR, 0, (BIT_1 | BIT_0));	// Use evReg.Write as TSSCLR has exception defined
	ev_conf.SyncToFirmware();
    }
    else if ((value & (BIT_11 | BIT_10)) == (BIT_11 | BIT_10)) {	// Continue from Keep Alive
	ev_conf.SyncToFirmware();
    }
    tr_write_SS (reg, inst, value);
}

void config_TSSMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_TSSMODE;
    wset[EVr_AllPinWriteReg  ] = wr_TSSMODE;
    wset[EVr_StoredStateReg  ] = wr_TSSMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TSSMODE_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void wr_DPASTR (reg_names reg, int32 inst, int32 value)
{
    // Do the same write twice. This is to avoid a hardware bug where
    // after the pattern execution the first write to DPASTR is ignored.
    tr_write (reg, inst, value);
    tr_write (reg, inst, value);
}

void wr_DPASTR_SS (reg_names reg, int32 inst, int32 value)
{
    // Do the same write twice. This is to avoid a hardware bug where
    // after the pattern execution the first write to DPASTR is ignored.
    tr_write_SS (reg, inst, value);
    tr_write_SS (reg, inst, value);
}

void config_DPASTR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_DPASTR;
    wset[EVr_AllPinWriteReg  ] = wr_DPASTR;
    wset[EVr_StoredStateReg  ] = wr_DPASTR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DPASTR_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */

void wr_LGPTR (reg_names reg, int32 inst, int32 value)
{
    if ((value & BIT_31) && (cxt != NULL))
	cxt->GetFailsCache().WriteLGPTR(inst, value);
    else  {
        tr_write (reg, inst, (value & ~BIT_31));
	cxt->GetFailsCache().ResetLastLGPTR();
      }
}

void config_LGPTR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg       ] = wr_LGPTR;
    wset[EVr_AllPinWriteReg  ] = wr_LGPTR;
    wset[EVr_StoredStateReg  ] = wr_LGPTR;
    wset[EVr_AllPinWriteSSReg] = wr_LGPTR;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */
