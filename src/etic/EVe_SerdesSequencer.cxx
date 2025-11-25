//
// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: EVe_SerdesSequencer.cxx
//
// Created: January, 2010
//
// Function: This ETIC performs pattern sequencing  and other misc. functions
//	     for the serdes (HSIO) hw.
//
//
// History:
//    1/25/10   TNJ  Initial version
//
//

#include <etic/EVe_SerdesSequencer.hxx>
#include "include/etic/EVe_Validate.hxx"
#include <etic/EVe_PinTypeMix.hxx>
#include "stdio.h"
#include "bitset"
#include "vector"
#include "utl_PinML.h"

#ifdef TPA
#else
#include <HSIO_Sequence.hxx>
#include <HSIO_Waveform.hxx>
#endif

extern void SerdesTraceError (const char *filename, int line_num, const char *fmt, ...);

ETIC_DEFINITIONS(EVe_SerdesSequencer);
ETIC_DEFINITIONS(EVe_SerdesSequenceWait); 
ETIC_DEFINITIONS(EVe_SerdesJitterSet); 

// Constructor (TX Start)
#if !TPA
EVe_SerdesSequencer::
EVe_SerdesSequencer (const EV_Pgid& pin_def,
		     int32 start_address,
		     int32 sdram_start_address,
		     bool  triggered,
		     int32 sub_rate,
		     ev_RTLS_serdes_disparity disparity,
		     const ev_MinorId& minor_id,
		     const char *file,
		     unsigned32 line)
    : EVe_BaseEtic (TPA_EticId, LocalEticName, file, line, minor_id),
      symbolLength (0),
      Action (START_TX),
      PinDef (pin_def),
      StartAddress (start_address),
      Triggered (triggered),
      SubRate (sub_rate),
      Disparity (disparity),
      AcqStartAddress (sdram_start_address), // For TX start, SDRAM start address is passed in AcqStartAddress member
      AcqSize (0),
      NumMatchKeys (0),
      status(0),
      currentAddress(-1),
      state(0)
{
    err_msg[0] = '\0';
    SET_TPA_IDS (pin_def);
    SET_TPAS_PER_SITE (pin_def);
    COPY_ETIC_DATA (EVe_SerdesSequencer);
}

// Constructor (RX Start)
EVe_SerdesSequencer::
EVe_SerdesSequencer (const EV_Pgid& pin_def,
		     int32 start_address,
		     bool  triggered,
		     int32 sub_rate,
		     ev_RTLS_serdes_disparity disparity,
		     int32 acq_start_address,
		     int32 acq_size,
		     int32 num_match_keys,
		     unsigned32 match_key_lower[4],
		     unsigned32 match_key_upper[4],
		     unsigned32 match_mask_lower[4],
		     unsigned32 match_mask_upper[4],
		     const ev_MinorId& minor_id,
		     const char *file,
		     unsigned32 line)
    : EVe_BaseEtic (TPA_EticId, LocalEticName, file, line, minor_id),
      symbolLength (0),
      Action (START_RX),
      PinDef (pin_def),
      StartAddress (start_address),
      Triggered (triggered),
      SubRate (sub_rate),
      Disparity (disparity),
      AcqStartAddress (acq_start_address),
      AcqSize (acq_size),
      NumMatchKeys (num_match_keys),
      status(0),
      currentAddress(-1),
      state(0)

{
    err_msg[0] = '\0';
    for (int ii = 0; ii < 4; ii++) {
	MatchKeyDataLower[ii] = match_key_lower[ii];
	MatchKeyDataUpper[ii] = match_key_upper[ii];
	MatchKeyMaskLower[ii] = match_mask_lower[ii];
	MatchKeyMaskUpper[ii] = match_mask_upper[ii];
    } // for (int ii = 0; ...)
    SET_TPA_IDS (pin_def);
    SET_TPAS_PER_SITE (pin_def);
    COPY_ETIC_DATA (EVe_SerdesSequencer);
}

// Constructor (Stop Sequence)
EVe_SerdesSequencer::
EVe_SerdesSequencer (const EV_Pgid& pin_def,
                     Action_Code actionCode,
		     const ev_MinorId& minor_id,
		     const char *file,
		     unsigned32 line)
    : EVe_BaseEtic (TPA_EticId, LocalEticName, file, line, minor_id),
      symbolLength (0),
      Action (actionCode),
      PinDef (pin_def),
      status(0),
      currentAddress(-1),
      state(0)
{
    err_msg[0] = '\0';
    SET_TPA_IDS (pin_def);
    SET_TPAS_PER_SITE (pin_def);
    COPY_ETIC_DATA (EVe_SerdesSequencer);
}
#endif

#if !TPA


// Besides pin type, param check should also check for the modulo 4 symbol waveform length and
// the minimum 16 symbol pattern length.
boolean EVe_SerdesSequencer::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp= FALSE;
    char error_msg[512];

    if(ETIC_NEED_PARAM_CHECK()) {
        ev_pintype_states_t types_used;
        evc_TesterResourceGroups groups;
        get_tester_resource_pins(groups,(EV_Pgid)PinDef,evHSIO,ev_MaxResourceType);
        if (groups.GetNonMemberPins().Valid()) {
            pin_type_mix(groups.GetNonMemberPins(), types_used );
            if (!types_used.NullPin) {
                sprintf(error_msg,"One or more pins are not capable of serdes sequence function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
                ret_val = FALSE;
                err_disp= TRUE;
            }
        }
    }

    if (ret_val == FALSE) {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesSequencer::ParamCheck");
    }
    return ret_val;
}

EVe_SerdesSequenceWait::
EVe_SerdesSequenceWait( const EV_Pgid& pgid,
			int seg_addr,
			tr_float_t time_out,
			bool track,
			bool sync,
			bool match,
			bool acquire,
			unsigned int  acquireLastSymbol,
			const ev_MinorId& minor_id,
			const char *file, 
			unsigned32 line)
    : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
      _pgid(pgid),
      _segAddr(seg_addr),
      _timeout(time_out),
      _track(track),
      _sync(sync),
      _match(match),
      _acquire(acquire),
      _acquireLastSymbol(acquireLastSymbol),
      _status(0)

{		
    SetStatusBits (EVe_BaseEtic::InternalEtic);

    SET_TPA_IDS(pgid);
    SET_TPAS_PER_SITE(pgid);
    COPY_ETIC_DATA(EVe_SerdesSequenceWait);
}

boolean EVe_SerdesSequenceWait::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp = FALSE;
    char error_msg[512];
    if(ETIC_NEED_PARAM_CHECK())
    {
        ev_pintype_states_t types_used;
        evc_TesterResourceGroups groups;
        get_tester_resource_pins(groups,(EV_Pgid)_pgid,evHSIO,ev_MaxResourceType);
        if (groups.GetNonMemberPins().Valid())
        {
            pin_type_mix(groups.GetNonMemberPins(), types_used );
            if (!types_used.NullPin)
            {
                sprintf(error_msg,"One or more pins are not capable of serdes sequence function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
                ret_val = FALSE;
                err_disp= TRUE;
            }
        }

        if( BadParameter( (reg_names)EVp_PIN_DEF, (int)_pgid, _pgid ) )
        {
            ret_val = FALSE;
        }
    }
    if (ret_val == FALSE)
    {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesSequenceWait::ParamCheck");
    }
    return ret_val;
}

EVe_SerdesJitterSet::
EVe_SerdesJitterSet( const EV_Pgid& pgid,
		     ev_RTLS_serdes_jitter_type jitter_type,
		     const ev_multi_int32& amplitude,
		     const ev_multi_float& frequency,
		     const ev_MinorId& minor_id,
		     const char *file, 
		     unsigned32 line)
    : EVe_BaseEtic(TPA_EticId, LocalEticName, file, line, minor_id),
      _pgid(pgid),
      _jitterType(jitter_type),
      _amplitude(amplitude),
      _frequency(frequency)
{		
    SetStatusBits (EVe_BaseEtic::InternalEtic);

    SET_TPA_IDS(pgid);
    SET_TPAS_PER_SITE(pgid);
    COPY_ETIC_DATA(EVe_SerdesJitterSet);
}

boolean EVe_SerdesJitterSet::
ParamCheck() const
{
    boolean ret_val = TRUE;
    boolean err_disp = FALSE;
    char error_msg[512];
    if(ETIC_NEED_PARAM_CHECK())
    {
        ev_pintype_states_t types_used;
        evc_TesterResourceGroups groups;
        get_tester_resource_pins(groups,(EV_Pgid)_pgid,evHSIO,ev_MaxResourceType);
        if (groups.GetNonMemberPins().Valid())
        {
            pin_type_mix(groups.GetNonMemberPins(), types_used );
            if (!types_used.NullPin)
            {
                sprintf(error_msg,"One or more pins are not capable of serdes sequence function:\n   %s",EV_NS(groups.GetNonMemberPins().GetName()));
                ret_val = FALSE;
                err_disp= TRUE;
            }
        }

        if( BadParameter( (reg_names)EVp_PIN_DEF, (int)_pgid, _pgid ) )
        {
            ret_val = FALSE;
        }
    }
    if (ret_val == FALSE)
    {
        if( err_disp == TRUE )
            StoreTextError(error_msg, "EVe_SerdesJitterSet::ParamCheck");
    }
    return ret_val;
}


// SerdesSequencerInit resets the SDRAM sequence memory manager, so that newly defined
// sequences are stored at the start of SDRAM address space again. This could be as
// simple as resetting the defined sequence map.
bool serdes_sequencer_init(boolean init_sequence,
			   boolean init_waveform,
			   const char * /* source_file */,
			   unsigned32 /* line_num */,
			   boolean /* param_check */)
{
    if (init_sequence) {
	HSIO_SequenceMgr *seqMgr = HSIO_SequenceMgr::getInstance();
	if (seqMgr != NULL) {
	    seqMgr->removeAllSequences();
	    seqMgr->setSeqBeingDefined(NULL);
	} // if (seqMgr != NULL)
    } // if (init_sequence)
    if (init_waveform) {
	HSIO_WaveformMgr *waveformMgr = HSIO_WaveformMgr::getInstance();
	if (waveformMgr != NULL) {
	    waveformMgr->removeAllWaveforms();
	} // if (waveformMgr != NULL)
    } // if (init_waveform)
    return true;
} // serdes_sequencer_init (...)


bool ev_start_serdes_sequencer (int32 pgid,
                                int32 start_addr,
                                int32 sdram_start_addr,
                                bool triggered,
                                int32 sub_rate,
                                ev_RTLS_serdes_disparity disparity)
{
    const ev_MinorId minor_id (ev_MinorId::NIL);
    // Ensure the pgid is available on TPA side
    EVe_VerifyPinGroup (pgid);
    // Create the etic command to start the TX sequencer for given pins
    EVe_SerdesSequencer *etic = new EVe_SerdesSequencer (pgid,
                                                         start_addr,
                                                         sdram_start_addr,
                                                         triggered,
                                                         sub_rate,
                                                         disparity);
    // Check the parameters
    if (etic -> ParamCheck () == FALSE) {
        etic -> SetStatusBits (EVe_BaseEtic::ParamError);
        etic -> SetParamCheckFail (TRUE);
        return false;
    } // if (etic -> ParamCheck () == FALSE)
    //Send etic command to tpa
    etic -> DoRPC (TRUE);
    // check for error, report error if any
    if(etic->status) {
	SerdesTraceError(__FILE__, __LINE__, "%s", etic->err_msg);	
        return false;
    }
    return true; // good
} // ev_start_serdes_sequencer ()

bool ev_start_serdes_sequencer (int32 pgid,
                                int32 start_addr,
                                bool triggered,
                                int32 sub_rate,
                                ev_RTLS_serdes_disparity disparity,
                                int32 acq_start_address,
                                int32 acq_size,
                                int32 num_match_keys,
                                unsigned32 MatchKeyDataLower[4],
                                unsigned32 MatchKeyDataUpper[4],
                                unsigned32 MatchKeyMaskLower[4],
                                unsigned32 MatchKeyMaskUpper[4])
{
    const ev_MinorId minor_id (ev_MinorId::NIL);
    // Ensure the pgid is available on TPA side
    EVe_VerifyPinGroup (pgid);
    // Create the etic command to start the RX sequencer for given pins
    EVe_SerdesSequencer *etic = new EVe_SerdesSequencer (pgid,
                                                         start_addr,
                                                         triggered,
                                                         sub_rate,
                                                         disparity,
                                                         acq_start_address,
                                                         acq_size,
                                                         num_match_keys,
                                                         MatchKeyDataLower,
                                                         MatchKeyDataUpper,
                                                         MatchKeyMaskLower,
                                                         MatchKeyMaskUpper);
    // Check the parameters
    if (etic -> ParamCheck () == FALSE) {
        etic -> SetStatusBits (EVe_BaseEtic::ParamError);
        etic -> SetParamCheckFail (TRUE);
        return false;
    } // if (etic -> ParamCheck () == FALSE)
    //Send etic command to tpa
    etic -> DoRPC (TRUE);
    // check for error, report error if any
    if(etic->status) {
	SerdesTraceError(__FILE__, __LINE__, "%s", etic->err_msg);	
        return false;
    }
    return true; // good
} // ev_start_serdes_sequencer ()


bool ev_get_serdes_sequence_state(const EV_Pgid &pgid, char *seq_name, ev_multi_int &state)
{
    const ev_MinorId minor_id (ev_MinorId::NIL);
    // Ensure the pgid is available on TPA side
    EVe_VerifyPinGroup (pgid);
    // Create the etic command to get the run state for the given pin, idle, UKA, HKA,...
    EVe_SerdesSequencer *etic = new EVe_SerdesSequencer (pgid, EVe_SerdesSequencer::GET_STATE);
    // Check the parameters
    if (etic -> ParamCheck () == FALSE) {
	etic -> SetStatusBits (EVe_BaseEtic::ParamError);
	etic -> SetParamCheckFail (TRUE);
	return false;
    } // if (etic -> ParamCheck () == FALSE)
    //Send etic command to tpa
    etic -> DoRPC (TRUE);
    // check for error, report error if any
    if(etic->status) {
	SerdesTraceError(__FILE__, __LINE__, "%s", etic->err_msg);	
        return false;
    }

    state = etic->state;

    HSIO_SequenceMgr *segMgr = HSIO_SequenceMgr::getInstance();
    const HSIO_Sequence *seq = segMgr->findSeqWithPgidAndSeqAddr(pgid, etic->currentAddress);

    if(seq_name != NULL) {
	if(seq != NULL) {
	    strcpy(seq_name, seq->getName().c_str());
	}
	else {
	    seq_name[0] = '\0';
	}
    }

    return true; // good
}


bool ev_wait_serdes_sequence (const EV_Pgid& pgid,
			      int seg_addr,
			      tr_float_t timeout,
			      bool track,
			      bool sync,
			      bool match,
			      bool acquire,
			      unsigned int  acquire_last_symbol,
			      ev_multi_int32 &status,
			      const char *source_file,
			      unsigned32 line_num,
			      boolean /* param_check */)
{
    const ev_MinorId& minor_id(ev_MinorId::NIL);
    EVe_VerifyPinGroup(pgid);

    EVe_SerdesSequenceWait* seqWait =
        new EVe_SerdesSequenceWait(pgid,
				   seg_addr,
				   timeout,
				   track,
				   sync,
				   match,
				   acquire,
				   acquire_last_symbol,
                                   minor_id,
                                   source_file,
                                   line_num);

    // Check the parameters
    if(seqWait->ParamCheck()==FALSE){
        seqWait->SetStatusBits(EVe_BaseEtic::ParamError);
        seqWait->SetParamCheckFail(TRUE);
        return false;
    }
    else {
        //Send data to tpa
        seqWait->DoRPC(TRUE);
	status = seqWait->_status;
    }

    return true;
} // ev_serdes_serdes_wait ()


#endif  // !TPA
