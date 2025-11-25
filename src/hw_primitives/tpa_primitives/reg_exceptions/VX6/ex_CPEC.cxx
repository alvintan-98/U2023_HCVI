//**************************************************************************************
//      Copyright (C) LTX 2001. All rights reserved.
//
//      Module: ex_PECVX.cxx
//
//      Created: Jerry Wang
//
//      Purpose: Register read/write exception handling routines for the PECVX board.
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
//         01-30-01  jw Created (SPR LTXun14290)
//         05-16-02  jw Modified PPRNG to support PEPMEM (SPR LTXun21491)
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
#include <VX6_tester_specific.hxx>
/* ***************************************************************************** */

void wr_PECVX_NOP (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
}

void wr_PECVX_NOP_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 /*value*/)
{
}

int32 rd_PECVX_NOP (reg_names /*reg_name*/, int32 /*instance*/)
{
    return 0;
}

void set_PECVX_NOP (evRegWriteSet &wset)
{
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PECVX_NOP;
    wset[EVr_AllPinWriteReg] = wr_PECVX_NOP;
    wset[EVr_StoredStateReg] = wr_PECVX_NOP_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PECVX_NOP_SS;
}

void config_PECVX_NOP (reg_names reg)
{
    evRegWriteSet wset;
    set_PECVX_NOP (wset);
    evReg.Configure (reg, rd_PECVX_NOP, wset);
}

 

/* ***************************************************************************** */

void wr_PEDIFF (reg_names reg_name, int32 instance, int32 value)
{    
    tr_write (reg_name, instance, value);
    ev_conf.SetCachedPEDIFF (instance, value);
}
 
void wr_PEDIFF_SS (reg_names reg_name, int32 instance, int32 value)
{
    tr_write_SS (reg_name, instance, value);
    ev_conf.SetCachedPEDIFF (instance, value, TRUE);
}
 
void wr_PEDIFF_AP (reg_names reg_name, int32 /*instance*/, int32 value)
{
    tr_write (reg_name, 0, value);
    // Update all cache value of PEDIFF with value
    for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
	ev_conf.SetCachedPEDIFF (tch, value);
    }
}
 
void wr_PEDIFF_AP_SS (reg_names reg_name, int32 /*instance*/, int32 value)
{
    tr_write_SS (reg_name, 0, value);
    // Update all cache value of PEDIFF with value
    for (int tch = 0; tch < MAX_TESTER_PINS; tch++) {
	ev_conf.SetCachedPEDIFF (tch, value, TRUE);
    }
}
 
void config_PEDIFF (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEDIFF;
    wset[EVr_AllPinWriteReg] = wr_PEDIFF_AP;
    wset[EVr_StoredStateReg] = wr_PEDIFF_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEDIFF_AP_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ***************************************************************************** */

int32 rd_FASCPER (reg_names /*reg*/, int32 instance)
{
    int rd_val = tr_read (FASCPER, instance); 
    return rd_val;
}
 
void wr_FASCPER (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (FASCPER, instance, value); 
}
 
void wr_FASCPER_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (FASCPER, instance, value);
}
 
void
config_FASCPER (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
      
    wset[EVr_NormalReg] = wr_FASCPER;
    wset[EVr_AllPinWriteReg] = wr_FASCPER;
    wset[EVr_StoredStateReg] = wr_FASCPER_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FASCPER_SS;
 
    evReg.Configure (reg, rd_FASCPER, wset);
}

/* ***************************************************************************** */

void wr_PEMODE (reg_names /*reg_name*/, int32 instance, int32 value)
{   
    if (value & 0x1000) {
        ev_conf.SetLoadRange (instance, value & 0x800);
    }

    tr_write (PEMODE, instance, value);
}

void wr_PEMODE_AP (reg_names /*reg_name*/, int32 /*instance*/, int32 value)
{   
    if (value & 0x1000) {
        ev_conf.SetLoadRangeAllPin (value & 0x800);
    }

    tr_write (PEMODE, 0, value);
}


void wr_PEMODE_SS (reg_names /*reg_name*/, int32 instance, int32 value)
{   
    if (value & 0x1000) {
        ev_conf.SetLoadRange (instance, value & 0x800);
    }

    tr_write_SS (PEMODE, instance, value);
}

void wr_PEMODE_AP_SS (reg_names /*reg_name*/, int32 /*instance*/, int32 value)
{   
    if (value & 0x1000) {
        ev_conf.SetLoadRangeAllPin (value & 0x800);
    }

    tr_write_SS (PEMODE, 0, value);
}


void config_PEMODE (reg_names reg)
{
    evRegWriteSet wset; 
    wset[EVr_NormalReg] = wr_PEMODE;
    wset[EVr_AllPinWriteReg] = wr_PEMODE_AP;
    wset[EVr_StoredStateReg] = wr_PEMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEMODE_AP_SS;
    evReg.Configure (reg, NULL, wset);
}


/* ******************************************************************** */

unsigned char ev_TGModeDLLCacheValue[EV_MAX_POSSIBLE_TESTER_PINS/2];  // Divide by 2 since the TGMODE is FMT002 reg

void CacheTGModeDLLValue(int32 inst, int32 value)
{
    ev_TGModeDLLCacheValue[inst/2] = (value & 0xF) | 0x80;    // save bits 0-3; ORed with 0x80 to indicate that the value is cached
}


void RestoreTGModeDLLValue(void)     // HELP - this does not support multiple IGENs.
{
    if ((tr_read(TSSMODE,0) & 0x401) == 0) {
	for (int index = 0; index < EV_MAX_POSSIBLE_TESTER_PINS/2; index++) {
	    if (ev_TGModeDLLCacheValue[index] & 0x80) {          // ANDed with 0x80 to check if the value was cached
		tr_write(TGMODE, index << 1, (ev_TGModeDLLCacheValue[index] & 0xF));
	    }
	}
    }
}


void wr_TGMODE (reg_names /*reg*/, int32 inst, int32 value)
{
    // The code below is to fix a hardware bug dealing with writing DLL values in TGMODE reg.
    // This exception should be based on hardware config. The bug is present in TGENZ
    // and fixed in TGENZT. At present there is no config check available.
    if (value & 0x80) {
	// since the DLL Range write enable bit is high, cache the bits 0-3
	CacheTGModeDLLValue(inst, value);
    }

    tr_write (TGMODE, inst, value );
}
 
void wr_TGMODE_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    // The code below is to fix a hardware bug dealing with writing DLL values in TGMODE reg.
    // This exception should be based on hardware config. The bug is present in TGENZ
    // and fixed in TGENZT. At present there is no config check available.
    if (value & 0x80) {
	// since the DLL Range write enable bit is high, cache the bits 0-3
	CacheTGModeDLLValue(inst, value);
    }
    tr_write_SS (TGMODE, inst, value);
}
 
void config_TGMODE (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr_TGMODE;
    wset[EVr_AllPinWriteReg] = wr_TGMODE;
    wset[EVr_StoredStateReg] = wr_TGMODE_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODE_SS;
    evReg.Configure (reg, NULL, wset);
}


/* ******************************************************************** */


int32 rd_PEPPCH (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEPPCH (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PEPPCH_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PEPPCH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEPPCH;
    wset[EVr_AllPinWriteReg] = wr_PEPPCH;
    wset[EVr_StoredStateReg] = wr_PEPPCH_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPPCH_SS;
    evReg.Configure (reg, rd_PEPPCH, wset);
}

/* ******************************************************************** */

int32 rd_PEPPCL (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEPPCL (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PEPPCL_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PEPPCL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEPPCL;
    wset[EVr_AllPinWriteReg] = wr_PEPPCL;
    wset[EVr_StoredStateReg] = wr_PEPPCL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPPCL_SS;
    evReg.Configure (reg, rd_PEPPCL, wset);
}

/* ******************************************************************** */

int32 rd_PEPPMU (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEPPMU (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PEPPMU_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PEPPMU (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEPPMU;
    wset[EVr_AllPinWriteReg] = wr_PEPPMU;
    wset[EVr_StoredStateReg] = wr_PEPPMU_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPPMU_SS;
    evReg.Configure (reg, rd_PEPPMU, wset);
}

/* ******************************************************************** */

int32 rd_PPRNG (reg_names /*reg*/, int32 instance)
{
    return (tr_read (PPRNG, instance));
}
 
void wr_PPRNG (reg_names /*reg*/, int32 instance, int32 value)
{
    if (value &(BIT_11 | BIT_5 | BIT_3))
        ev_conf.SetPPmuMeasRange (instance, value);

    tr_write (PPRNG, instance, value); 
}
 
void wr_PPRNG_SS (reg_names /*reg*/, int32 instance, int32 value)
{

    if (value &(BIT_11 | BIT_5 | BIT_3))
        ev_conf.SetPPmuMeasRange (instance, value);

    tr_write_SS (PPRNG, instance, value); 
}
 
void
config_PPRNG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPRNG;
    wset[EVr_AllPinWriteReg] = wr_PPRNG;
    wset[EVr_StoredStateReg] = wr_PPRNG_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPRNG_SS;
    evReg.Configure (reg, rd_PPRNG, wset);
}


/* ******************************************************************** */

int32 rd_PELVSW (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PELVSW (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PELVSW_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PELVSW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PELVSW;
    wset[EVr_AllPinWriteReg] = wr_PELVSW;
    wset[EVr_StoredStateReg] = wr_PELVSW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PELVSW_SS;
    evReg.Configure (reg, rd_PELVSW, wset);
}

/* ***************************************************************************** */

void wr_PEINT (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write (reg_name, instance, value);
}
void wr_PEINT_2TP (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_2TP (reg_name, instance, value);
}
void wr_PEINT_SS (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_SS (reg_name, instance, value);
}
void wr_PEINT_2TP_SS (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_2TP_SS (reg_name, instance, value);
}
int32 rd_PEINT(reg_names /*reg_name*/, int32 instance)
{

  return(tr_read(PEINT, instance));
}

void config_PEINT (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PEINT;
    wset[EVr_AllPinWriteReg] = wr_PEINT;
    wset[EVr_StoredStateReg] = wr_PEINT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEINT_SS;
    evReg.Configure (reg, rd_PEINT, wset);
}

/* ******************************************************************** */

int32 rd_PESLEW (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PESLEW (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PESLEW_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PESLEW (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PESLEW;
    wset[EVr_AllPinWriteReg] = wr_PESLEW;
    wset[EVr_StoredStateReg] = wr_PESLEW_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PESLEW_SS;
    evReg.Configure (reg, rd_PESLEW, wset);
}

/* ******************************************************************** */

int32 rd_PEIBAL (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEIBAL (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PEIBAL_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PEIBAL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEIBAL;
    wset[EVr_AllPinWriteReg] = wr_PEIBAL;
    wset[EVr_StoredStateReg] = wr_PEIBAL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEIBAL_SS;
    evReg.Configure (reg, rd_PEIBAL, wset);
}


/* ******************************************************************** */

int32 rd_PESTAT (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PESTAT (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PESTAT_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PESTAT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PESTAT;
    wset[EVr_AllPinWriteReg] = wr_PESTAT;
    wset[EVr_StoredStateReg] = wr_PESTAT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PESTAT_SS;
    evReg.Configure (reg, rd_PESTAT, wset);
}


/* ******************************************************************** */

int32 rd_PPMEASDLY (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PPMEASDLY (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PPMEASDLY_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PPMEASDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPMEASDLY;
    wset[EVr_AllPinWriteReg] = wr_PPMEASDLY;
    wset[EVr_StoredStateReg] = wr_PPMEASDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPMEASDLY_SS;
    evReg.Configure (reg, rd_PPMEASDLY, wset);
}

/* ******************************************************************** */

int32 rd_PPCMUXDLY (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PPCMUXDLY (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PPCMUXDLY_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PPCMUXDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPCMUXDLY;
    wset[EVr_AllPinWriteReg] = wr_PPCMUXDLY;
    wset[EVr_StoredStateReg] = wr_PPCMUXDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPCMUXDLY_SS;
    evReg.Configure (reg, rd_PPCMUXDLY, wset);
}

/* ******************************************************************** */

int32 rd_PPRNGDLY (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PPRNGDLY (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PPRNGDLY_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PPRNGDLY (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPRNGDLY;
    wset[EVr_AllPinWriteReg] = wr_PPRNGDLY;
    wset[EVr_StoredStateReg] = wr_PPRNGDLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPRNGDLY_SS;
    evReg.Configure (reg, rd_PPRNGDLY, wset);
}

/* ******************************************************************** */

int32 rd_PPAV (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PPAV (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_PPAV_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_PPAV (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PPAV;
    wset[EVr_AllPinWriteReg] = wr_PPAV;
    wset[EVr_StoredStateReg] = wr_PPAV_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PPAV_SS;
    evReg.Configure (reg, rd_PPAV, wset);
}


/* ***************************************************************************** */

void wr_PETEST (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write (reg_name, instance, value);
}
void wr_PETEST_2TP (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_2TP (reg_name, instance, value);
}
void wr_PETEST_SS (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_SS (reg_name, instance, value);
}
void wr_PETEST_2TP_SS (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_2TP_SS (reg_name, instance, value);
}
int32 rd_PETEST(reg_names /*reg_name*/, int32 instance)
{

  return(tr_read(PETEST, instance));
}

void config_PETEST (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PETEST;
    wset[EVr_AllPinWriteReg] = wr_PETEST;
    wset[EVr_StoredStateReg] = wr_PETEST_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PETEST_SS;
    evReg.Configure (reg, rd_PETEST, wset);
}

/* ***************************************************************************** */

void wr_PEPMEM (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write (reg_name, instance, value);
}

void wr_PEPMEM_SS (reg_names reg_name, int32 instance, int32 value)
{
    
    tr_write_SS (reg_name, instance, value);
}

int32 rd_PEPMEM(reg_names /*reg_name*/, int32 instance)
{

  return(tr_read(PEPMEM, instance));
}

void config_PEPMEM (reg_names reg)
{
    evRegWriteSet wset;
    wset[EVr_NormalReg] = wr_PEPMEM;
    wset[EVr_AllPinWriteReg] = wr_PEPMEM;
    wset[EVr_StoredStateReg] = wr_PEPMEM_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEPMEM_SS;
    evReg.Configure (reg, rd_PEPMEM, wset);
}


/* ***************************************************************************** */

int32 readback1 (reg_names, int32 instance)
{
    return tr_read (FATG1, instance);
}

int32 readback2 (reg_names, int32 instance)
{
    return tr_read (FATG2, instance);
}

int32 readback3 (reg_names, int32 instance)
{
    return tr_read (FATG3, instance);
}

int32 readback4 (reg_names, int32 instance)
{
   return tr_read (FATG4, instance);
}


/* ***************************************************************************** */

int32 readback_TGD1 (reg_names, int32 instance)
{
    return tr_read (TGD1, instance);
}

int32 readback_TGD2 (reg_names, int32 instance)
{
    return tr_read (TGD2, instance);
}

int32 readback_TGD3 (reg_names, int32 instance)
{
    return tr_read (TGD3, instance);
}

int32 readback_TGD4 (reg_names, int32 instance)
{
   return tr_read (TGD4, instance);
}


/* ***************************************************************************** */

int32 readback_TGR1 (reg_names, int32 instance)
{
    return tr_read (TGR1, instance);
}

int32 readback_TGR2 (reg_names, int32 instance)
{
    return tr_read (TGR2, instance);
}

int32 readback_TGR3 (reg_names, int32 instance)
{
    return tr_read (TGR3, instance);
}

int32 readback_TGR4 (reg_names, int32 instance)
{
   return tr_read (TGR4, instance);
}

/* ***************************************************************************** */


void wr_FATG1 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_FATG1_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (FATG1, instance, value);
}

void
config_FATG1 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG1;
    wset[EVr_AllPinWriteReg] = wr_FATG1;
    wset[EVr_StoredStateReg] = wr_FATG1_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG1_SS;

    evReg.Configure (reg, readback1, wset);
}


/* ***************************************************************************** */

void wr_FATG2 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_FATG2_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (FATG2, instance, value);
}

void
config_FATG2 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG2;
    wset[EVr_AllPinWriteReg] = wr_FATG2;
    wset[EVr_StoredStateReg] = wr_FATG2_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG2_SS;

    evReg.Configure (reg, readback2, wset);
}


/* ***************************************************************************** */

void wr_FATG3 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_FATG3_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (FATG3, instance, value);
}

void
config_FATG3 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG3;
    wset[EVr_AllPinWriteReg] = wr_FATG3;
    wset[EVr_StoredStateReg] = wr_FATG3_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG3_SS;

    evReg.Configure (reg, readback3, wset);
}


/* ***************************************************************************** */

void wr_FATG4 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_FATG4_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (FATG4, instance, value);
}

void
config_FATG4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_FATG4;
    wset[EVr_AllPinWriteReg] = wr_FATG4;
    wset[EVr_StoredStateReg] = wr_FATG4_SS;
    wset[EVr_AllPinWriteSSReg] = wr_FATG4_SS;

    evReg.Configure (reg, readback4, wset);
}

/* ***************************************************************************** */

//void config_PESLEW (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PESTAT (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PEPPMU (reg_names reg)	{ config_PECVX_NOP (reg); }

//void config_PPMEASDLY (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PPCMUXDLY (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PPRNGDLY (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PPRNG (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PPAV (reg_names reg)	{ config_PECVX_NOP (reg); }
//void config_PEISRC (reg_names reg)      { config_PECVX_NOP (reg); }
//void config_PEISNK (reg_names reg)      { config_PECVX_NOP (reg); }

/* ***************************************************************************** */


void wr__TSSMODE4 (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write (_TSSMODE4, inst, value);
}
 
void wr__TSSMODE4_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write_SS (_TSSMODE4, inst, value);
}
 
void config__TSSMODE4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr__TSSMODE4;
    wset[EVr_AllPinWriteReg] = wr__TSSMODE4;
    wset[EVr_StoredStateReg] = wr__TSSMODE4_SS;
    wset[EVr_AllPinWriteSSReg] = wr__TSSMODE4_SS;
    evReg.Configure (reg, NULL, wset);
}


/* ******************************************************************** */


void wr__TSSMODE16 (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write (_TSSMODE16, inst, value);
}
 
void wr__TSSMODE16_SS (reg_names /*reg*/, int32 inst, int32 value)
{
    tr_write_SS (_TSSMODE16, inst, value);
}
 
void config__TSSMODE16 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
 
    wset[EVr_NormalReg] = wr__TSSMODE16;
    wset[EVr_AllPinWriteReg] = wr__TSSMODE16;
    wset[EVr_StoredStateReg] = wr__TSSMODE16_SS;
    wset[EVr_AllPinWriteSSReg] = wr__TSSMODE16_SS;
    evReg.Configure (reg, NULL, wset);
}

/* ******************************************************************** */
#if defined (VX6)

void wr_TGR1 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR1_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR1, instance, value);
}

void config_TGR1 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR1;
    wset[EVr_AllPinWriteReg] = wr_TGR1;
    wset[EVr_StoredStateReg] = wr_TGR1_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR1_SS;

    evReg.Configure (reg, readback_TGR1, wset);
}

/* ***************************************************************************** */

void wr_TGR1CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR1CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR1CTA, instance, value);
}

void config_TGR1CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR1CTA;
    wset[EVr_AllPinWriteReg] = wr_TGR1CTA;
    wset[EVr_StoredStateReg] = wr_TGR1CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR1CTA_SS;

    evReg.Configure (reg, readback_TGR1, wset);
}

/* ***************************************************************************** */

void wr_TGR1CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR1CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR1CTB, instance, value);
}

void config_TGR1CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR1CTB;
    wset[EVr_AllPinWriteReg] = wr_TGR1CTB;
    wset[EVr_StoredStateReg] = wr_TGR1CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR1CTB_SS;

    evReg.Configure (reg, readback_TGR1, wset);
}

/* ***************************************************************************** */

void wr_TGR1CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR1CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR1CTC, instance, value);
}

void config_TGR1CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR1CTC;
    wset[EVr_AllPinWriteReg] = wr_TGR1CTC;
    wset[EVr_StoredStateReg] = wr_TGR1CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR1CTC_SS;

    evReg.Configure (reg, readback_TGR1, wset);
}

/* ***************************************************************************** */

void wr_TGR1CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR1CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR1CTD, instance, value);
}

void config_TGR1CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR1CTD;
    wset[EVr_AllPinWriteReg] = wr_TGR1CTD;
    wset[EVr_StoredStateReg] = wr_TGR1CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR1CTD_SS;

    evReg.Configure (reg, readback_TGR1, wset);
}

/* ***************************************************************************** */

void wr_TGR2 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR2_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR2, instance, value);
}

void config_TGR2 (reg_names reg){
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR2;
    wset[EVr_AllPinWriteReg] = wr_TGR2;
    wset[EVr_StoredStateReg] = wr_TGR2_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR2_SS;

    evReg.Configure (reg, readback_TGR2, wset);
}

/* ***************************************************************************** */

void wr_TGR2CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR2CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR2CTA, instance, value);
}

void config_TGR2CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR2CTA;
    wset[EVr_AllPinWriteReg] = wr_TGR2CTA;
    wset[EVr_StoredStateReg] = wr_TGR2CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR2CTA_SS;

    evReg.Configure (reg, readback_TGR2, wset);
}

/* ***************************************************************************** */

void wr_TGR2CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR2CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR2CTB, instance, value);
}

void config_TGR2CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR2CTB;
    wset[EVr_AllPinWriteReg] = wr_TGR2CTB;
    wset[EVr_StoredStateReg] = wr_TGR2CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR2CTB_SS;

    evReg.Configure (reg, readback_TGR2, wset);
}

/* ***************************************************************************** */

void wr_TGR2CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR2CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR2CTC, instance, value);
}

void config_TGR2CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR2CTC;
    wset[EVr_AllPinWriteReg] = wr_TGR2CTC;
    wset[EVr_StoredStateReg] = wr_TGR2CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR2CTC_SS;

    evReg.Configure (reg, readback_TGR2, wset);
}

/* ***************************************************************************** */

void wr_TGR2CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR2CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR2CTD, instance, value);
}

void config_TGR2CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR2CTD;
    wset[EVr_AllPinWriteReg] = wr_TGR2CTD;
    wset[EVr_StoredStateReg] = wr_TGR2CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR2CTD_SS;

    evReg.Configure (reg, readback_TGR2, wset);
}

/* ***************************************************************************** */

void wr_TGR3 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR3_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR3, instance, value);
}

void
config_TGR3 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR3;
    wset[EVr_AllPinWriteReg] = wr_TGR3;
    wset[EVr_StoredStateReg] = wr_TGR3_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR3_SS;

    evReg.Configure (reg, readback_TGR3, wset);
}

/* ***************************************************************************** */

void wr_TGR3CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR3CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR3CTA, instance, value);
}

void
config_TGR3CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR3CTA;
    wset[EVr_AllPinWriteReg] = wr_TGR3CTA;
    wset[EVr_StoredStateReg] = wr_TGR3CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR3CTA_SS;

    evReg.Configure (reg, readback_TGR3, wset);
}

/* ***************************************************************************** */

void wr_TGR3CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR3CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR3CTB, instance, value);
}

void
config_TGR3CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR3CTB;
    wset[EVr_AllPinWriteReg] = wr_TGR3CTB;
    wset[EVr_StoredStateReg] = wr_TGR3CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR3CTB_SS;

    evReg.Configure (reg, readback_TGR3, wset);
}

/* ***************************************************************************** */

void wr_TGR3CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR3CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR3CTC, instance, value);
}

void
config_TGR3CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR3CTC;
    wset[EVr_AllPinWriteReg] = wr_TGR3CTC;
    wset[EVr_StoredStateReg] = wr_TGR3CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR3CTC_SS;

    evReg.Configure (reg, readback_TGR3, wset);
}

/* ***************************************************************************** */

void wr_TGR3CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR3CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR3CTD, instance, value);
}

void
config_TGR3CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR3CTD;
    wset[EVr_AllPinWriteReg] = wr_TGR3CTD;
    wset[EVr_StoredStateReg] = wr_TGR3CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR3CTD_SS;

    evReg.Configure (reg, readback_TGR3, wset);
}

/* ***************************************************************************** */

void wr_TGR4 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR4_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR4, instance, value);
}

void config_TGR4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR4;
    wset[EVr_AllPinWriteReg] = wr_TGR4;
    wset[EVr_StoredStateReg] = wr_TGR4_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR4_SS;

    evReg.Configure (reg, readback_TGR4, wset);
}

/* ***************************************************************************** */

void wr_TGR4CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR4CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR4CTA, instance, value);
}

void config_TGR4CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR4CTA;
    wset[EVr_AllPinWriteReg] = wr_TGR4CTA;
    wset[EVr_StoredStateReg] = wr_TGR4CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR4CTA_SS;

    evReg.Configure (reg, readback_TGR4, wset);
}

/* ***************************************************************************** */

void wr_TGR4CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR4CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR4CTB, instance, value);
}

void config_TGR4CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR4CTB;
    wset[EVr_AllPinWriteReg] = wr_TGR4CTB;
    wset[EVr_StoredStateReg] = wr_TGR4CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR4CTB_SS;

    evReg.Configure (reg, readback_TGR4, wset);
}

/* ***************************************************************************** */

void wr_TGR4CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR4CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR4CTC, instance, value);
}

void config_TGR4CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR4CTC;
    wset[EVr_AllPinWriteReg] = wr_TGR4CTC;
    wset[EVr_StoredStateReg] = wr_TGR4CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR4CTC_SS;

    evReg.Configure (reg, readback_TGR4, wset);
}

/* ***************************************************************************** */

void wr_TGR4CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGR4CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGR4CTD, instance, value);
}

void config_TGR4CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGR4CTD;
    wset[EVr_AllPinWriteReg] = wr_TGR4CTD;
    wset[EVr_StoredStateReg] = wr_TGR4CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGR4CTD_SS;

    evReg.Configure (reg, readback_TGR4, wset);
}

/* ***************************************************************************** */

void wr_TGD1 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD1_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD1, instance, value);
}

void config_TGD1 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD1;
    wset[EVr_AllPinWriteReg] = wr_TGD1;
    wset[EVr_StoredStateReg] = wr_TGD1_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD1_SS;

    evReg.Configure (reg, readback_TGD1, wset);
}

/* ***************************************************************************** */

void wr_TGD1CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD1CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD1CTA, instance, value);
}

void config_TGD1CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD1CTA;
    wset[EVr_AllPinWriteReg] = wr_TGD1CTA;
    wset[EVr_StoredStateReg] = wr_TGD1CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD1CTA_SS;

    evReg.Configure (reg, readback_TGD1, wset);
}

/* ***************************************************************************** */

void wr_TGD1CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD1CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD1CTB, instance, value);
}

void config_TGD1CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD1CTB;
    wset[EVr_AllPinWriteReg] = wr_TGD1CTB;
    wset[EVr_StoredStateReg] = wr_TGD1CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD1CTB_SS;

    evReg.Configure (reg, readback_TGD1, wset);
}

/* ***************************************************************************** */

void wr_TGD1CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD1CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD1CTC, instance, value);
}

void config_TGD1CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD1CTC;
    wset[EVr_AllPinWriteReg] = wr_TGD1CTC;
    wset[EVr_StoredStateReg] = wr_TGD1CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD1CTC_SS;

    evReg.Configure (reg, readback_TGD1, wset);
}

/* ***************************************************************************** */

void wr_TGD1CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD1CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD1CTD, instance, value);
}

void config_TGD1CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD1CTD;
    wset[EVr_AllPinWriteReg] = wr_TGD1CTD;
    wset[EVr_StoredStateReg] = wr_TGD1CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD1CTD_SS;

    evReg.Configure (reg, readback_TGD1, wset);
}

/* ***************************************************************************** */

void wr_TGD2 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD2_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD2, instance, value);
}

void config_TGD2 (reg_names reg){
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD2;
    wset[EVr_AllPinWriteReg] = wr_TGD2;
    wset[EVr_StoredStateReg] = wr_TGD2_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD2_SS;

    evReg.Configure (reg, readback_TGD2, wset);
}

/* ***************************************************************************** */

void wr_TGD2CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD2CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD2CTA, instance, value);
}

void config_TGD2CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD2CTA;
    wset[EVr_AllPinWriteReg] = wr_TGD2CTA;
    wset[EVr_StoredStateReg] = wr_TGD2CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD2CTA_SS;

    evReg.Configure (reg, readback_TGD2, wset);
}

/* ***************************************************************************** */

void wr_TGD2CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD2CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD2CTB, instance, value);
}

void config_TGD2CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD2CTB;
    wset[EVr_AllPinWriteReg] = wr_TGD2CTB;
    wset[EVr_StoredStateReg] = wr_TGD2CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD2CTB_SS;

    evReg.Configure (reg, readback_TGD2, wset);
}

/* ***************************************************************************** */

void wr_TGD2CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD2CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD2CTC, instance, value);
}

void config_TGD2CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD2CTC;
    wset[EVr_AllPinWriteReg] = wr_TGD2CTC;
    wset[EVr_StoredStateReg] = wr_TGD2CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD2CTC_SS;

    evReg.Configure (reg, readback_TGD2, wset);
}

/* ***************************************************************************** */

void wr_TGD2CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD2CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD2CTD, instance, value);
}

void config_TGD2CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD2CTD;
    wset[EVr_AllPinWriteReg] = wr_TGD2CTD;
    wset[EVr_StoredStateReg] = wr_TGD2CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD2CTD_SS;

    evReg.Configure (reg, readback_TGD2, wset);
}

/* ***************************************************************************** */

void wr_TGD3 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD3_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD3, instance, value);
}

void
config_TGD3 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD3;
    wset[EVr_AllPinWriteReg] = wr_TGD3;
    wset[EVr_StoredStateReg] = wr_TGD3_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD3_SS;

    evReg.Configure (reg, readback_TGD3, wset);
}

/* ***************************************************************************** */

void wr_TGD3CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD3CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD3CTA, instance, value);
}

void
config_TGD3CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD3CTA;
    wset[EVr_AllPinWriteReg] = wr_TGD3CTA;
    wset[EVr_StoredStateReg] = wr_TGD3CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD3CTA_SS;

    evReg.Configure (reg, readback_TGD3, wset);
}

/* ***************************************************************************** */

void wr_TGD3CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD3CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD3CTB, instance, value);
}

void
config_TGD3CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD3CTB;
    wset[EVr_AllPinWriteReg] = wr_TGD3CTB;
    wset[EVr_StoredStateReg] = wr_TGD3CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD3CTB_SS;

    evReg.Configure (reg, readback_TGD3, wset);
}

/* ***************************************************************************** */

void wr_TGD3CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD3CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD3CTC, instance, value);
}

void
config_TGD3CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD3CTC;
    wset[EVr_AllPinWriteReg] = wr_TGD3CTC;
    wset[EVr_StoredStateReg] = wr_TGD3CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD3CTC_SS;

    evReg.Configure (reg, readback_TGD3, wset);
}

/* ***************************************************************************** */

void wr_TGD3CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD3CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD3CTD, instance, value);
}

void
config_TGD3CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD3CTD;
    wset[EVr_AllPinWriteReg] = wr_TGD3CTD;
    wset[EVr_StoredStateReg] = wr_TGD3CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD3CTD_SS;

    evReg.Configure (reg, readback_TGD3, wset);
}

/* ***************************************************************************** */

void wr_TGD4 (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD4_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD4, instance, value);
}

void config_TGD4 (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD4;
    wset[EVr_AllPinWriteReg] = wr_TGD4;
    wset[EVr_StoredStateReg] = wr_TGD4_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD4_SS;

    evReg.Configure (reg, readback_TGD4, wset);
}

/* ***************************************************************************** */

void wr_TGD4CTA (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD4CTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD4CTA, instance, value);
}

void config_TGD4CTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD4CTA;
    wset[EVr_AllPinWriteReg] = wr_TGD4CTA;
    wset[EVr_StoredStateReg] = wr_TGD4CTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD4CTA_SS;

    evReg.Configure (reg, readback_TGD4, wset);
}

/* ***************************************************************************** */

void wr_TGD4CTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD4CTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD4CTB, instance, value);
}

void config_TGD4CTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD4CTB;
    wset[EVr_AllPinWriteReg] = wr_TGD4CTB;
    wset[EVr_StoredStateReg] = wr_TGD4CTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD4CTB_SS;

    evReg.Configure (reg, readback_TGD4, wset);
}

/* ***************************************************************************** */

void wr_TGD4CTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD4CTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD4CTC, instance, value);
}

void config_TGD4CTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD4CTC;
    wset[EVr_AllPinWriteReg] = wr_TGD4CTC;
    wset[EVr_StoredStateReg] = wr_TGD4CTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD4CTC_SS;

    evReg.Configure (reg, readback_TGD4, wset);
}

/* ***************************************************************************** */

void wr_TGD4CTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGD4CTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGD4CTD, instance, value);
}

void config_TGD4CTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGD4CTD;
    wset[EVr_AllPinWriteReg] = wr_TGD4CTD;
    wset[EVr_StoredStateReg] = wr_TGD4CTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGD4CTD_SS;

    evReg.Configure (reg, readback_TGD4, wset);
}

/* ***************************************************************************** */

void wr_TGMODECTA (reg_names reg, int32 instance, int32 value)
{
   tr_write (reg, instance, value);
}

void wr_TGMODECTA_SS (reg_names /*reg*/, int32 instance, int32 value)
{
   ev_FastMarkerWriteSS (TGMODECTA, instance, value);
}

void config_TGMODECTA (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGMODECTA;
    wset[EVr_AllPinWriteReg] = wr_TGMODECTA;
    wset[EVr_StoredStateReg] = wr_TGMODECTA_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODECTA_SS;

    evReg.Configure (reg, readback4, wset);
}

/* ***************************************************************************** */

void wr_TGMODECTB (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGMODECTB_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGMODECTB, instance, value);
}

void config_TGMODECTB (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGMODECTB;
    wset[EVr_AllPinWriteReg] = wr_TGMODECTB;
    wset[EVr_StoredStateReg] = wr_TGMODECTB_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODECTB_SS;

    evReg.Configure (reg, readback4, wset);
}

/* ***************************************************************************** */

void wr_TGMODECTC (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGMODECTC_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGMODECTC, instance, value);
}

void config_TGMODECTC (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGMODECTC;
    wset[EVr_AllPinWriteReg] = wr_TGMODECTC;
    wset[EVr_StoredStateReg] = wr_TGMODECTC_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODECTC_SS;

    evReg.Configure (reg, readback4, wset);
}


/* ***************************************************************************** */

void wr_TGMODECTD (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_TGMODECTD_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (TGMODECTD, instance, value);
}

void config_TGMODECTD (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_TGMODECTD;
    wset[EVr_AllPinWriteReg] = wr_TGMODECTD;
    wset[EVr_StoredStateReg] = wr_TGMODECTD_SS;
    wset[EVr_AllPinWriteSSReg] = wr_TGMODECTD_SS;

    evReg.Configure (reg, readback4, wset);
}

/* ***************************************************************************** */

void wr_PESSCTL (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value);
}

void wr_PESSCTL_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    ev_FastMarkerWriteSS (PESSCTL, instance, value);
}

void config_PESSCTL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PESSCTL;
    wset[EVr_AllPinWriteReg] = wr_PESSCTL;
    wset[EVr_StoredStateReg] = wr_PESSCTL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PESSCTL_SS;

    evReg.Configure (reg, readback4, wset);
}

/* ***************************************************************************** */

int32 rd_PEBIBBCT (reg_names /*reg*/, int32 instance)
{
    int rd_val = tr_read (PEBIBBCT, instance); 
    return rd_val;
}
 
void wr_PEBIBBCT (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (PEBIBBCT, instance, value);
}
 
void wr_PEBIBBCT_AP (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write (PEBIBBCT, instance, value);
}

void wr_PEBIBBCT_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (PEBIBBCT, instance, value); 
}
 
void wr_PEBIBBCT_SS_AP (reg_names /*reg*/, int32 instance, int32 value)
{
    tr_write_SS (PEBIBBCT, instance, value);
}
 
void
config_PEBIBBCT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEBIBBCT;
    wset[EVr_AllPinWriteReg] = wr_PEBIBBCT_AP;
    wset[EVr_StoredStateReg] = wr_PEBIBBCT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEBIBBCT_SS_AP;
    evReg.Configure (reg, rd_PEBIBBCT, wset);
}

/* ***************************************************************************** */

int32 rd_PEVTRM (reg_names /*reg*/, int32 instance)
{
    int rd_val = 0;
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	rd_val = tr_read (PEVTRM, instance);
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    rd_val = tr_read (PESSVTT, (((instance - SSCP0) & 0x3F) * 16));
    }
    
    return rd_val;
}
 
void wr_PEVTRM (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write (PEVTRM, instance, value); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write (PESSVTT, (((instance - SSCP0) & 0x3F) * 16), value);
    } 
}
 
void wr_PEVTRM_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write_SS (PEVTRM, instance, value);
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write_SS (PESSVTT, (((instance - SSCP0) & 0x3F) * 16), value);
    }
}
 
void
config_PEVTRM (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
      
    wset[EVr_NormalReg] = wr_PEVTRM;
    wset[EVr_AllPinWriteReg] = wr_PEVTRM;
    wset[EVr_StoredStateReg] = wr_PEVTRM_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEVTRM_SS;
 
    evReg.Configure (reg, rd_PEVTRM, wset);
}

/* ***************************************************************************** */

int32 rd_PESSVTT (reg_names /*reg*/, int32 instance)
{
    int rd_val= 0;
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	rd_val = tr_read (PESSVTT, instance); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    rd_val = tr_read (PESSVTT, (((instance - SSCP0) & 0x3F) * 16)); 
    }
    return rd_val;
}
 
void wr_PESSVTT (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write (PESSVTT, instance, value); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write (PESSVTT, (((instance - SSCP0) & 0x3F) * 16), value); 
    }
}
 
void wr_PESSVTT_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write_SS (PESSVTT, instance, value);
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write_SS (PESSVTT, (((instance - SSCP0) & 0x3F) * 16), value); 
    }
}
 
void
config_PESSVTT (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
      
    wset[EVr_NormalReg] = wr_PESSVTT;
    wset[EVr_AllPinWriteReg] = wr_PESSVTT;
    wset[EVr_StoredStateReg] = wr_PESSVTT_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PESSVTT_SS;
 
    evReg.Configure (reg, rd_PESSVTT, wset);
}

/* ***************************************************************************** */

#endif

int32 rd_PEDVH (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEDVH (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVH (instance, value);
    tr_write (reg, instance, value);
} 
 
void wr_PEDVH_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVH (instance, value, TRUE);
    tr_write_SS (reg, instance, value);
}
 
void
config_PEDVH (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEDVH;
    wset[EVr_AllPinWriteReg] = wr_PEDVH;
    wset[EVr_StoredStateReg] = wr_PEDVH_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEDVH_SS;
    evReg.Configure (reg, rd_PEDVH, wset);
}

/* ********************************************************************** */

int32 rd_PEDVL (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PEDVL (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVL (instance, value);
    tr_write (reg, instance, value);
}
 
void wr_PEDVL_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPEDVL (instance, value, TRUE);
    tr_write_SS (reg, instance, value);
}
 
void
config_PEDVL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PEDVL;
    wset[EVr_AllPinWriteReg] = wr_PEDVL;
    wset[EVr_StoredStateReg] = wr_PEDVL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PEDVL_SS;
    evReg.Configure (reg, rd_PEDVL, wset);
}

/* ***************************************************************************** */
int32 rd_PECAL (reg_names /*reg*/, int32 instance)
{
    int rd_val= 0;
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	rd_val = tr_read (PECAL, instance); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    rd_val = tr_read (PECAL, MAP_SS_CHAN_TO_PEC_CHAN(instance)); 
    }
    return rd_val;
}
 
void wr_PECAL (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write (PECAL, instance, value); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write (PECAL, MAP_SS_CHAN_TO_PEC_CHAN(instance), value); 
    }
}
 
void wr_PECAL_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write_SS (PECAL, instance, value);
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    tr_write_SS (PECAL, MAP_SS_CHAN_TO_PEC_CHAN(instance), value); 
    }
}
 
void
config_PECAL (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
      
    wset[EVr_NormalReg] = wr_PECAL;
    wset[EVr_AllPinWriteReg] = wr_PECAL;
    wset[EVr_StoredStateReg] = wr_PECAL_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PECAL_SS;
 
    evReg.Configure (reg, rd_PECAL, wset);
}

/* ***************************************************************************** */

int32 rd_PESWNG (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_PESWNG (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPESWNG (instance, value);
    tr_write (reg, instance, value);
}
 
void wr_PESWNG_SS (reg_names reg, int32 instance, int32 value)
{
    ev_conf.SetCachedPESWNG (instance, value, TRUE);
    tr_write_SS (reg, instance, value);
}
 
void
config_PESWNG (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_PESWNG;
    wset[EVr_AllPinWriteReg] = wr_PESWNG;
    wset[EVr_StoredStateReg] = wr_PESWNG_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PESWNG_SS;
    evReg.Configure (reg, rd_PESWNG, wset);
}

/* ********************************************************************** */
int32 rd_PERLY (reg_names /*reg*/, int32 instance)
{
    int rd_val = 0;
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS)) 
	rd_val = tr_read (PERLY, instance); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK))
	    rd_val = tr_read (PESSCTL, (((instance - SSCP0) & 0x3F) * 16));
    }
    return rd_val;
}
 
void wr_PERLY (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write (PERLY, instance, value); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK)){
	    int pessctl_val = 0;
            if((instance >= SSCP0) && (instance <= SSCP_CLOCK)){  // TRUE clock
                if ((value & EVr_MEAS_RELAY_ON) == EVr_MEAS_RELAY_ON)
                    pessctl_val |= EVr_SSCP_MEAS_RELAY_ON;
		
                else if ((value & EVr_MEAS_RELAY_OFF) == EVr_MEAS_RELAY_OFF)
		    pessctl_val |= EVr_SSCP_MEAS_RELAY_OFF;
		
                if ((value & EVr_DUT_RELAY_ON) == EVr_DUT_RELAY_ON)
		    pessctl_val |= EVr_SSCP_DUT_RELAY_ON;
		
                else if ((value & EVr_DUT_RELAY_OFF) == EVr_DUT_RELAY_OFF)
		    pessctl_val |= EVr_SSCP_DUT_RELAY_OFF;
            }
	    
            if((instance >= SSCN0) && (instance <= SSCN_CLOCK )){  // COMPLEMENT clock
                if ((value & EVr_MEAS_RELAY_ON) == EVr_MEAS_RELAY_ON)
                    pessctl_val |= EVr_SSCN_MEAS_RELAY_ON;
		
                else if ((value & EVr_MEAS_RELAY_OFF) == EVr_MEAS_RELAY_OFF)
		    pessctl_val |= EVr_SSCN_MEAS_RELAY_OFF;
		
                if ((value & EVr_DUT_RELAY_ON) == EVr_DUT_RELAY_ON)
		    pessctl_val |= EVr_SSCN_DUT_RELAY_ON;
		
                else if ((value & EVr_DUT_RELAY_OFF) == EVr_DUT_RELAY_OFF)
		    pessctl_val |= EVr_SSCN_DUT_RELAY_OFF;
            }
	    
            if (pessctl_val != 0)
                tr_write(PESSCTL, (((instance - SSCP0) & 0x3F) * 16), pessctl_val);		 
	}
    }
}
 
void wr_PERLY_SS (reg_names /*reg*/, int32 instance, int32 value)
{
    if((instance >= 0) && (instance < EV_NUM_LOGIC_PINS))
	tr_write_SS (PERLY, instance, value); 
    else{
	if((instance >= ev_FIRST_EXT_SS_CLOCK) && (instance <= ev_LAST_EXT_SS_CLOCK)){
	    int pessctl_val = 0;
            if((instance >= SSCP0) && (instance <= SSCP_CLOCK)){  // TRUE clock
                if ((value & EVr_MEAS_RELAY_ON) == EVr_MEAS_RELAY_ON)
                    pessctl_val |= EVr_SSCP_MEAS_RELAY_ON;
		
                else if ((value & EVr_MEAS_RELAY_OFF) == EVr_MEAS_RELAY_OFF)
		    pessctl_val |= EVr_SSCP_MEAS_RELAY_OFF;
		
                if ((value & EVr_DUT_RELAY_ON) == EVr_DUT_RELAY_ON)
		    pessctl_val |= EVr_SSCP_DUT_RELAY_ON;
		
                else if ((value & EVr_DUT_RELAY_OFF) == EVr_DUT_RELAY_OFF)
		    pessctl_val |= EVr_SSCP_DUT_RELAY_OFF;
            }
	    
            if((instance >= SSCN0) && (instance <= SSCN_CLOCK)){  // COMPLEMENT clock
                if ((value & EVr_MEAS_RELAY_ON) == EVr_MEAS_RELAY_ON)
                    pessctl_val |= EVr_SSCN_MEAS_RELAY_ON;
		
                else if ((value & EVr_MEAS_RELAY_OFF) == EVr_MEAS_RELAY_OFF)
		    pessctl_val |= EVr_SSCN_MEAS_RELAY_OFF;
		
                if ((value & EVr_DUT_RELAY_ON) == EVr_DUT_RELAY_ON)
		    pessctl_val |= EVr_SSCN_DUT_RELAY_ON;
		
                else if ((value & EVr_DUT_RELAY_OFF) == EVr_DUT_RELAY_OFF)
		    pessctl_val |= EVr_SSCN_DUT_RELAY_OFF;
            }
	    
            if (pessctl_val != 0)
                tr_write_SS(PESSCTL, (((instance - SSCP0) & 0x3F) * 16), pessctl_val);		 
	}
    }
}
 
void
config_PERLY (reg_names  reg )
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
      
    wset[EVr_NormalReg] = wr_PERLY;
    wset[EVr_AllPinWriteReg] = wr_PERLY;
    wset[EVr_StoredStateReg] = wr_PERLY_SS;
    wset[EVr_AllPinWriteSSReg] = wr_PERLY_SS;
 
    evReg.Configure (reg, rd_PERLY, wset);
}

/* ***************************************************************************** */

int32 rd_DCLCR (reg_names reg, int32 instance)
{
    return (tr_read (reg, instance));
}
 
void wr_DCLCR (reg_names reg, int32 instance, int32 value)
{
    tr_write (reg, instance, value); 
}
 
void wr_DCLCR_SS (reg_names reg, int32 instance, int32 value)
{
    tr_write_SS (reg, instance, value); 
}
 
void
config_DCLCR (reg_names reg)
{
    evRegWriteSet wset;
    memset (wset, char (0), sizeof (wset));
    wset[EVr_NormalReg] = wr_DCLCR;
    wset[EVr_AllPinWriteReg] = wr_DCLCR;
    wset[EVr_StoredStateReg] = wr_DCLCR_SS;
    wset[EVr_AllPinWriteSSReg] = wr_DCLCR_SS;
    evReg.Configure (reg, rd_DCLCR, wset);
}

/* ******************************************************************** */

