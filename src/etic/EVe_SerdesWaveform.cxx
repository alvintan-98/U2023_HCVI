//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: EVe_SerdesWaveform.cxx
//
// Created: January, 2010
//
// Function: This ETIC performs pattern sequencing  and other misc. functions
//       for the serdes (HSIO) hw.
//
//
// History:
//    1/25/10   TNJ  Initial version
//
//
#include <etic/EVe_SerdesWaveform.hxx>
#include "include/etic/EVe_Validate.hxx"
#include <etic/EVe_PinTypeMix.hxx>
#include "stdio.h"
#include "bitset"
#include "vector"
#include "utl_PinML.h"


#ifdef TPA
#else
#endif

ETIC_DEFINITIONS(EVe_SerdesWaveform);

#if !TPA
EVe_SerdesWaveform::
EVe_SerdesWaveform (Action_Code act, const EV_Pgid& pin_def,
        unsigned int symbol_count, HsioMemType memory_type,int address, bool is_multi_array,
    const ev_MinorId& minor_id,
    const char *file, unsigned32 line)
: EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
  Action(act),
  PinDef(pin_def),
  symbolCount(symbol_count),
  memoryType(memory_type),
  loadAddr(address),
  isMultiArray(is_multi_array),
  abort_load(false)
{
    WriteDataIndex = 0;
    ReadDataIndex = 0;
    SetStatusBits (EVe_BaseEtic::InternalEtic);
    SetStatusBits (EVe_BaseEtic::ForceAsynchronous);

    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_SerdesWaveform);
}
#endif

ETIC_DEFINITIONS(EVe_SerdesWaveformDCV); 

#if !TPA
EVe_SerdesWaveformDCV::
EVe_SerdesWaveformDCV ( Action_Code act,
      const int tChan,
      const char *wave_name,
      int32 *array,
      unsigned int symbol_count,
      boolean isBram,
      unsigned int load_addr,
      boolean isCmp,
      int rpt_cnt,
      const ev_MinorId& minor_id,
      const char *file, 
      unsigned32 line)
: EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
  Action(act),
  tChannel(tChan),
  waveformName(wave_name),
  waveform(array),
  symbolCount(symbol_count),
  isBram(isBram),
  startLoadAddr(load_addr),
  isCompare(isCmp),
  rptCount(rpt_cnt)
{   
    WriteDataIndex = 0;
    ReadDataIndex = 0;
    abort_load = false;

    SetStatusBits (EVe_BaseEtic::InternalEtic);
    SetStatusBits (EVe_BaseEtic::ForceAsynchronous);

    SET_TPA_IDS(tChan);
    COPY_ETIC_DATA(EVe_SerdesWaveformDCV);
}
#endif

ETIC_DEFINITIONS(EVe_SerdesWaveformCopy); 

#if !TPA
EVe_SerdesWaveformCopy::
EVe_SerdesWaveformCopy( const EV_Pgid& pin_def,
      HsioMemType src_memory_type,
            int src_addr, 
      unsigned32 data_size,
            HsioMemType dest_memory_type, 
      int dest_addr, 
      int rpt_cnt,
      const ev_MinorId& minor_id,
      const char *file, 
      unsigned32 line)

: EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
  pgId(pin_def),
  srcMemType(src_memory_type),
  srcAddr(src_addr), 
  dataSize(data_size),
  destMemType(dest_memory_type),
  destAddr(dest_addr),
  repeatCnt(rpt_cnt)
{   
    SetStatusBits (EVe_BaseEtic::InternalEtic);
    SET_TPA_IDS(pin_def);
    SET_TPAS_PER_SITE(pin_def);
    COPY_ETIC_DATA(EVe_SerdesWaveformCopy);
}
#endif
 
/* ***************************************************************************** */
/* EVe_SerdesWaveform ETIC */
/* ***************************************************************************** */

// For the SDRAM model, the master waveform/patterns will be loaded into HW as soon as user defines them.
// These master copy of the waveform/patterns will be loaded in upper address space for those pins.
// When user uses this waveform in multiple sequencers and/or with RPT argument, it will be copied
// from the master waveform/patterns to the respective slave waveform/patterns.
// Hence at a time there will be one master waveform/pattern and more than one slave waveform/pattern.
// This is needed since the SDRAM does not have true sequencer. All the waveform/pattern the user defined
// sequence is using needs to be loaded in that order.
// Example: If the user wants to define two sequences for the same set of pins, one using patterns
//          (A,B,C) and the other using patterns (B,C,A), the SDRAM will be loaded with ((A,B,C),(B,C,A)).
//          If the user want to repeat pattern B 3 times, it will be loaded as (A,B,B,B,C).
// That's the price we pay for not having a HW sequencer for the SDRAM. For the BRAM
// model, the HW has a sequencer, and the patterns can be loaded once, in the order
// they are received, and then played out in any order, just like more typical digital HW.
// 
#if !TPA

extern int report_fault (const char *filename, int line_num, unsigned int status, const char *fmt, ...);

// This function is similar to TraceError() in /vobs/ltx_drivers/msd/etic/EVm_Trace.cpp
void SerdesTraceError(const char *filename, int line_num, const char *fmt, ...)
{
    char details[1024];

    va_list fap;
    va_start(fap, fmt);
    vsprintf(details, fmt, fap);
    va_end(fap);

    report_fault(filename, line_num, 0x7e042001/*SERDES_FAULT_STS*/, details);
}

boolean EVe_SerdesWaveform::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp = FALSE;
    char error_msg[512];
    if(ETIC_NEED_PARAM_CHECK())
    {
        ev_pintype_states_t types_used;
        evc_TesterResourceGroups groups;
        get_tester_resource_pins(groups,(EV_Pgid)PinDef,evHSIO,ev_MaxResourceType);
        if (groups.GetNonMemberPins().Valid())
        {
            pin_type_mix(groups.GetNonMemberPins(), types_used );
            if (!types_used.NullPin) {
                sprintf(error_msg,"One or more pins are not capable of serdes_waveform function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
                ret_val = FALSE;
                err_disp= TRUE;
            }
        }

        if( BadParameter( (reg_names)EVp_PIN_DEF, (int)PinDef, PinDef ) )
        {
            ret_val = FALSE;
        }
        // Besides pin type, we need also check for the modulo 4 symbol waveform length and
        // the minimum 16 symbol pattern length.
        if( symbolCount < 16  || (symbolCount % 4 != 0) )
        {
            sprintf(error_msg,"Waveform's length must be 16 symbols or greater and modulo 4. Current waveform length in symbol count is:\n   %d", symbolCount);
            ret_val = FALSE;
            err_disp= TRUE;
        }
    }
    if (ret_val == FALSE)
    {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesWaveform::ParamCheck");
    }
    return ret_val;
}

boolean EVe_SerdesWaveformDCV::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp = FALSE;
    char error_msg[512];
    if(ETIC_NEED_PARAM_CHECK())
    {
        //test channel checking
        if ( tChannel < HSIOTX1P || tChannel > HSIORX64N )
        {
            sprintf(error_msg,"Wrong HSIO tester channel :\n   %d", tChannel);
            ret_val = FALSE;
            err_disp= TRUE;
        }

        if ( startLoadAddr < 0 || ( startLoadAddr%2 != 0 ) )
        {
            sprintf(error_msg,"Pattern start address should be modulo 2 :\n   %d", startLoadAddr);
            ret_val = FALSE;
            err_disp= TRUE;
        }

        // we need also check for the modulo 4 symbol waveform length and
        // the minimum 16 symbol pattern length.
        if( symbolCount < 16  || (symbolCount % 4 != 0) )
        {
            sprintf(error_msg,"Waveform's length must be 16 symbols or greater and modulo 4. Current waveform length in symbol count is:\n   %d", symbolCount);
            ret_val = FALSE;
            err_disp= TRUE;
        }
    }
    if (ret_val == FALSE)
    {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesWaveform::ParamCheck");
    }
    return ret_val;
}

boolean EVe_SerdesWaveformCopy::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp = FALSE;
    char error_msg[512];
    if(ETIC_NEED_PARAM_CHECK())
    {
        ev_pintype_states_t types_used;
        evc_TesterResourceGroups groups;
        get_tester_resource_pins(groups,(EV_Pgid)pgId,evHSIO,ev_MaxResourceType);
        if (groups.GetNonMemberPins().Valid())
        {
            pin_type_mix(groups.GetNonMemberPins(), types_used );
            if (!types_used.NullPin)
            {
                sprintf(error_msg,"One or more pins are not capable of serdes_waveform function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
                ret_val = FALSE;
                err_disp= TRUE;
            }
        }

        if( BadParameter( (reg_names)EVp_PIN_DEF, (int)pgId, pgId ) )
        {
            ret_val = FALSE;
        }
    }
    if (ret_val == FALSE)
    {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesWaveformCopy::ParamCheck");
    }
    return ret_val;
}


void copy_master_to_slave (const EV_Pgid& pgid,
                           HsioMemType src_memory_type,
                           int src_addr,
                           unsigned32 data_size,
                           HsioMemType dest_memory_type,
                           int dest_addr,
                           int rpt_cnt,
                           const char *source_file,
                           unsigned32 line_num,
                           boolean /* param_check */)
{
    // Need to load the sequence information for the LoadedSites
    ev_SiteInfo CachedActiveSites = EV_CURTP -> GetActiveSites ();
    set_active_sites (EV_CURTP -> GetLoadedSites ());

    const ev_MinorId& minor_id(ev_MinorId::NIL);
    EVe_VerifyPinGroup(pgid);

    EVe_SerdesWaveformCopy* wfCopy =
        new EVe_SerdesWaveformCopy(pgid,
                                   src_memory_type,
                                   src_addr,
                                   data_size,
                                   dest_memory_type,
                                   dest_addr,
                                   rpt_cnt,
                                   minor_id,
                                   source_file,
                                   line_num);

    // Check the parameters
    if(wfCopy->ParamCheck()==FALSE){
        wfCopy->SetStatusBits(EVe_BaseEtic::ParamError);
        wfCopy->SetParamCheckFail(TRUE);
    }
    else {
        //Send data to tpa
        wfCopy->DoRPC(TRUE);
    }
    // Restore the active sites
    set_active_sites (CachedActiveSites);
} // copy_master_to_slave ()

        

#endif  // !TPA
