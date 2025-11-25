/**********************************************************************
     Created:   Ted Johns
     Module:    FX1_EVe_SerdesSequencer.cxx
     Description:
     History:
***********************************************************************/

#include <etic/EVe_SerdesSequencer.hxx>


#ifdef TPA
#include <etic/FX1_EVe_SerdesUtilities.hxx>
#include <tr_hsio_reg_bit_values.h>
#include <ev_HsioTiming.hxx>
#include "include/evHsioIterators.hxx"
#endif

#if TPA

// Temp. Hack, Niraj : DCV / Calibration group needs to identify what they needs to do
extern int UTL_GetFirstHsioResource ();
#define HSIOTX1P (UTL_GetFirstHsioResource ())

void EVe_SerdesSequencer::
Execute ()
{
    if (Action == START_TX) {
	// Use the following parameters to program the start of TX Sequence
	//   PinDef,
	//   StartAddress,
	//   SdramStartAddress (in AcqStartAddress),
	//   Triggered,
	//   SubRate,
	//   Disparity
	// Return the status code in 'status' variable (0 for success, non-zero to indicate error code)

	// Note : Use the TR_DEBUG (...) statements, so as we could output the register write sequence for debug
	//        Use BIT_0 for high-level debug (entry/exit of the major drivers)
	//            BIT_1 for middle-level debug (to dump values which control the decision making)
	//            BIT_2 for lower-level debug (inside a for loop kind of thing)
	//            BIT_16 for all register writes made to the hardware
	// Example:
	//   int32 reg_SLNCHCTL_value = 1234; // Set the appropriate register value
	//   evReg.Write (SLNCHCTL, hsio_tch, reg_SLNCHCTL_value);
	//   TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_16, FALSE, "Write (SLNCHCTL, %d, 0x%08x)", hsio_tch, reg_SLNCHCTL_value);

	bool ready = getTxLaunchStatus(PinDef);			// Make sure the HW is ready to launch.
#if defined(PHASE_TPA)  // report error only if it is running on the HW
	if (!ready) { 
	    TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_3, 0, "FX1_EVe_SerdesSequencer - StartTxSequence - Not ready for launch.");
            sprintf(err_msg, "Failed to start TX sequence.  At least one lane is not ready for launch.");
            status = -1; // error
            return;
	}
#endif

	configTxSdram(PinDef, AcqStartAddress);			// Configure the SDRAM for TX usage. This also primes the
								// SD with the SDRAM starting point, and is required
								// because the seg index pointer only works for BRAM.

	setTxSeqVars(PinDef, StartAddress, SubRate, Disparity);	// Set start address & replication rate

        if(!setupTxJitterTableIfNotAlready(PinDef, err_msg)) {
            status = -1; // error
            return;
        }

	if(!StartTxSequence(PinDef, Triggered, err_msg)) {		// Sequence prime (and start if !triggered).
            status = -1; // error
            return;
        }
        
    } // if (Action == START_TX)
    else if (Action == START_RX) {
	// Use the following parameters to program the start of RX Sequence
	//   PinDef,
	//   StartAddress,
	//   Triggered,
	//   SubRate,
	//   Disparity,
	//   AcqStartAddress;
	//   AcqSize;
	//   NumMatchKeys;
	//   MatchKeyDataLower[4];
	//   MatchKeyDataUpper[4];
	//   MatchKeyMaskLower[4];
	//   MatchKeyMaskUpper[4];
	// Return the status code in 'status' variable (0 for success, non-zero to indicate error code)

	// To support Action = Start_CMP, we would need a bool flag to select configRxCmpSdram. (TJ)

	bool ready = getRxLaunchStatus(PinDef);			// Make sure the HW is ready to launch.
#if defined(PHASE_TPA)  // report error only if it is running on the HW
	if (!ready) {
	    TR_DEBUG0(EV_HSIO_LOAD_SEQUENCE, BIT_3, 0, "FX1_EVe_SerdesSequencer - StartRxSequence - Not ready for launch.");
            sprintf(err_msg, "Failed to start RX sequence.  At least one lane is not ready for launch.");
            status = -1; // error
            return;
	}
#endif
	configRxAcqSdram(PinDef, AcqStartAddress, AcqSize);	// Configure the SDRAM for RX acquire. This also
	                                                        // primes the SD with the SDRAM starting point,
	                                                        // and is required because the seg index pointer
                                                                // only works for BRAM.

	setRxSeqVars(PinDef, StartAddress, SubRate, Disparity);	// Set start address & replication rate
	setMatchKeyData(PinDef, NumMatchKeys,
			MatchKeyDataLower, MatchKeyDataUpper,
			MatchKeyMaskLower, MatchKeyMaskUpper);	// Set the match key data and mask.

	if(!StartRxAcqSequence(PinDef, Triggered, err_msg)) {		// Sequence prime (and start if !triggered).
            status = -1; // error
            return;
        }
    } // else if (Action == START_RX)
    else if (Action == STOP) {
	// Use the following parameters to stop the TX/RX Sequence
	//   PinDef
	// Note: In case of "all" the PinDef would contain both TX and RX pins.
	//       In case of individual sequencer stop, it would only contain either TX pins or RX pins.
	// Return the status code in 'status' variable (0 for success, non-zero to indicate error code)

	if(!StopSequences(PinDef, err_msg)) {		// Asynchronous (cpu) stop. Returns running sequences to HKA.
            status = -1; // error
            return;
        }
    } // else if (Action == STOP)
    else if (Action == GET_STATE) {

        int chnl = TR_NULL_PIN;
	// get state from this loop, if _pgid contains TX pins
	evHsioIterator Loop (PinDef, evHsioIterator::ev_hsio_chan_grp_4_tx);
	while ((chnl = Loop.Next ()) != TR_NULL_PIN) 
	{
	    ev_SiteNumber site = Loop.Site(); 
	    if (site == ev_NoSite) site = 1;
	    int tx_launch_status = evReg.Read(STXLNCHST, chnl);
	    state[site] = (tx_launch_status & EVr_SERDES_TX_SEGMGR_STATE) >> 1;
	    // different site may have different currentAddress, but it is OK for our purpose, 
	    // as long as these currentAddresss belong to the same sequence.
	    currentAddress = (tx_launch_status & EVr_SERDES_TX_CURRENT_SEGORD_ADDR ) >> 4;
	}

	// get state from this loop, if _pgid contains RX pins
	evHsioIterator Loop2 (PinDef, evHsioIterator::ev_hsio_chan_grp_4_rx);
	while ((chnl = Loop2.Next ()) != TR_NULL_PIN) 
	{
	    ev_SiteNumber site = Loop2.Site(); 
	    if (site == ev_NoSite) site = 1;
	    int rx_launch_status = evReg.Read(SRXLNCHST, chnl);
	    state[site] = (rx_launch_status & EVr_SERDES_RX_SEGMGR_STATE) >> 1;
	    // different site may have different currentAddress, but it is OK for our purpose, 
	    // as long as these currentAddresss belong to the same sequence.
	    currentAddress = (rx_launch_status & EVr_SERDES_RX_CURRENT_SEGORD_ADDR ) >> 4;
	}

    } // else if (Action == GET_STATE)
    else if (Action == ANY_UKA) {

        int chnl = TR_NULL_PIN;
	// get TX pin UKA status
	evHsioIterator Loop (PinDef, evHsioIterator::ev_hsio_chan_grp_4_tx);
	while ((chnl = Loop.Next ()) != TR_NULL_PIN) 
	{
	    int tx_launch_status = evReg.Read(STXLNCHST, chnl);
	    if(((tx_launch_status & EVr_SERDES_TX_SEGMGR_STATE) >> 1) == 1/*UKA*/) 
	    {
		status = -1;
		return;
	    }
	}

	// get RX pin UKA status
	evHsioIterator Loop2 (PinDef, evHsioIterator::ev_hsio_chan_grp_4_rx);
	while ((chnl = Loop2.Next ()) != TR_NULL_PIN) 
	{
	    int rx_launch_status = evReg.Read(SRXLNCHST, chnl);
	    if(((rx_launch_status & EVr_SERDES_RX_SEGMGR_STATE) >> 1) == 1/*UKA*/) 
	    {
		status = -1;
		return;
	    }
	}
    } // else if (Action == ANY_UKA)
    else {
	// Unknown command
	sprintf(err_msg, "Unknow command in etic EVe_SerdesSequencer.");
	status = -1; // error
    } // final else part
} // EVe_SerdesSequencer::Execute ()

void EVe_SerdesSequenceWait::Execute()
{
#define MATCH_FOUND_RAM_SIZE 32

    // loop through channels, status from different pins of the same site are aggregated
    int chnl = TR_NULL_PIN;
    int brd_num = -1;
    int lodi_any_fault = 0;
    evHsioIterator Loop (_pgid, evHsioIterator::ev_hsio_chan_grp_4_rx);
    while ((chnl = Loop.Next ()) != TR_NULL_PIN) 
    {
	ev_SiteNumber site = Loop.Site(); 
	if (site == ev_NoSite) site = 1;
	int index_0_to_3 = ((chnl - HSIOTX1P) & 0xC) >> 2;

	// check for lodi error
	int cur_brd_num = (chnl - HSIOTX1P)/EV_HSIO_CHANNELS_PER_BRD;
	if(cur_brd_num != brd_num) { // need to re-read BFAULT for different board
	    brd_num = cur_brd_num;
	    lodi_any_fault = evReg.Read(BFAULT, chnl) & EVr_BFAULT_ANY_FAULT;
	}
	_status[site] |= lodi_any_fault;

	// has play list execution finished?
	if(pollHsioForState (SDONEST, chnl, EVr_SDONEST_SD_TX_DONE | EVr_SDONEST_SD_RX_DONE, EVr_SDONEST_SD_TX_DONE | EVr_SDONEST_SD_RX_DONE, _timeout)) 
	{
	    _status[site] |= HSIO_WAIT_SEQ_STATUS_TIMED_OUT;
	    _timeout = 0; // only wait once
	}

	// any error from timing driver?
	if(evHsioTiming::getFirstError()) {
	    _status[site] |= HSIO_WAIT_SEQ_STATUS_LAPIS_LOCK_FAILURE;
	}

	// get the signal detected and tracked status
	evReg.Write(SIGDETMSK, chnl, 0x8000 | (0x1FF & ~(1 << (index_0_to_3 + 4))));
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Write ( SIGDETMSK, %5d, 0x%08x)", chnl, 0x8000 | (0x1FF & ~(1 << (index_0_to_3 + 4))));
	evReg.Write(CDRLOCKMSK, chnl, 0x8000 | (0x1FF & ~(1 << (index_0_to_3 + 4))));
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Write (CDRLOCKMSK, %5d, 0x%08x)", chnl, 0x8000 | (0x1FF & ~(1 << (index_0_to_3 + 4))));
	// have to read SERRORST register 4 times per SD even though it's a format 16 register.
	// because we are changing SIGDETMSK and CDRLOCKMSK register contents every time
	int32 error_status = evReg.Read(SERRORST, chnl);
	TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read (  SERRORST, %5d) = 0x%08x", chnl, error_status);

	if((error_status & EVr_SERRORST_SD_SDRAM_CPU_FAULT))
	{   // write to SDram attempted while it was busy
	    _status[site] |= HSIO_WAIT_SEQ_STATUS_SDRAM_CPU_FAULT;
	}
	if((error_status & EVr_SERRORST_SD_TRACK_ERROR))
	{   // track mode change was too fast for Lapis
	    _status[site] |= HSIO_WAIT_SEQ_STATUS_TRACK_ERROR;
	}

	if(_track)
	{
	    if(!(error_status & EVr_SERRORST_SD_LAPIS_SIGDET))
	    {
		// signal not detected
		_status[site] |= HSIO_WAIT_SEQ_STATUS_SIGNAL_NOT_DETECTED;
	    }
	    if(!(error_status & EVr_SERRORST_SD_LAPIS_CDRLOCK))
	    {
		// not tracked
		_status[site] |= HSIO_WAIT_SEQ_STATUS_CDR_NOT_LOCKED;
	    }
	}

	if(_sync)
	{
	    // SSYNCFND register has 3 fields: sync found, sync count, sync offset
	    // we are currently only returning the sync found bit back to the user
	    int32 sync_found = evReg.Read(SSYNCFND, chnl);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read (  SSYNCFND, %5d) = 0x%08x", chnl, sync_found);
	    if(!(sync_found & EVr_SSYNCFND_SD_SYNC_FOUND))
	    {
		// sync not found
		_status[site] |= HSIO_WAIT_SEQ_STATUS_SYNC_NOT_FOUND;
	    }
	}

	if(_match)
	{
	    int32 match_found_ctrl_reg =  evReg.Read(SMCHFNDCTL, chnl);
	    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read (SMCHFNDCTL, %5d) = 0x%08x", chnl, match_found_ctrl_reg);
	    if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE) {
		// We are setup to log all the matches, hence check each matches and find whether it passed or failed
		int32 num_matches = ((match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_CNT) >> 8);
		evReg.Write(SMCHFNDCTL, chnl, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE); // start reading from index 0
		TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Write (SMCHFNDCTL, %5d, 0x%08x)", chnl, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE);
		int i;
		for(i=0; i < num_matches; i++)
		{
		    int32 match_found_data1_reg = evReg.Read(SMCHFNDD1, chnl);
		    int32 match_seg_addr = (match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_SEGORD_ADDR) >> 1;
		    TR_DEBUG3 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read ( SMCHFNDD1, %5d) = 0x%08x, match_seg_addr = %d", chnl, match_found_data1_reg, match_seg_addr);
		    evReg.Read(SMCHFNDD2, chnl); // advance the index pointer
		    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read ( SMCHFNDD2, %5d) = ignored", chnl);
		    if(_segAddr == match_seg_addr)
		    {
			if ((match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_FOUND) != EVr_SMCHFNDD1_SD_MCH_FOUND) {
			    // matched failed
			    _status[site] |= HSIO_WAIT_SEQ_STATUS_MATCH_NOT_FOUND;
			    break;
			}
			else {
			    break; // match found
			}
		    }
                    else if(_segAddr > match_seg_addr) {
			// match infor for this segment is not logged. This should not happen.
		        _status[site] |= HSIO_WAIT_SEQ_STATUS_MATCH_NOT_KNOW;
			break; 
                    }
		}
		// we didn't make a pass/fail decision by looking at first 32 entries 
		if(i == MATCH_FOUND_RAM_SIZE) 
		{
		    // we don't know if this segment is a pass or fail
		    _status[site] |= HSIO_WAIT_SEQ_STATUS_MATCH_NOT_KNOW;
		}
	    } // if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE)
	    else {
		// We are setup to log only the failing matches, hence check each failing matches
		int32 num_failed_matches = ((match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_CNT) >> 8);
		evReg.Write(SMCHFNDCTL, chnl, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE); // start reading from index 0
		TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Write (SMCHFNDCTL, %5d, 0x%08x)", chnl, EVr_SMCHFNDCTL_SD_MCH_FND_IND_WE);
		int i;
		for(i=0; i < num_failed_matches; i++)
		{
		    int32 match_found_data1_reg = evReg.Read(SMCHFNDD1, chnl);
		    int32 failed_seg_addr = (match_found_data1_reg & EVr_SMCHFNDD1_SD_MCH_SEGORD_ADDR) >> 1;
		    TR_DEBUG3 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read ( SMCHFNDD1, %5d) = 0x%08x, failed_seg_addr = %d", chnl, match_found_data1_reg, failed_seg_addr);
		    evReg.Read(SMCHFNDD2, chnl); // advance the index pointer
		    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read ( SMCHFNDD2, %5d) = ignored", chnl);
		    if(_segAddr < failed_seg_addr)
		    {
			// match found
			break;
		    }
		    else if(_segAddr == failed_seg_addr)
		    {
			// matched failed
			_status[site] |= HSIO_WAIT_SEQ_STATUS_MATCH_NOT_FOUND;
			break;
		    }
		}
		// we didn't make a pass/fail decision by looking at first 32 entries
                // Also, hardware tried to write to log more failed match segments.
		if((i == MATCH_FOUND_RAM_SIZE) && (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_OVERFLOW))
		{
                    // we don't know if this segment is among those failed segments that were not logged
		    _status[site] |= HSIO_WAIT_SEQ_STATUS_MATCH_NOT_KNOW;
		}
	    } // else part of if (match_found_ctrl_reg & EVr_SMCHFNDCTL_SD_MCH_FND_MODE)
	}

	if(_acquire)
	{
	    int32 acquired_symbol_count = 0;
	    if(error_status & (EVr_SERRORST_SD_ACQ_FIFO_UNDERFLOW0 << index_0_to_3))
	    {
		// if there is under flow, acquired symbols before the underflow are valid
		acquired_symbol_count = evReg.Read(SACQFLCNT, chnl) - 4;
		_status[site] |= HSIO_WAIT_SEQ_STATUS_ACQUIRE_UNDERFLOW;
		TR_DEBUG3 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read ( SACQFLCNT, %5d) = 0x%08x, acquired_symbol_count = %d", chnl, (acquired_symbol_count + 4), acquired_symbol_count);
	    }
	    else
	    {
		// if there is no underflow, all the symbols acquired are valid
		acquired_symbol_count = evReg.Read(SACQCNT, chnl);
		TR_DEBUG3 (EV_HSIO_LOAD_SEQUENCE, BIT_24, 0, "EVe_SerdesSequenceWait::Execute - Read (   SACQCNT, %5d) = 0x%08x, acquired_symbol_count = %d", chnl, acquired_symbol_count, acquired_symbol_count);
	    }
	    if(_acquireLastSymbol > acquired_symbol_count)
	    { 
		// acquire not OK
		_status[site] |= HSIO_WAIT_SEQ_STATUS_ACQUIRE_COUNT_TOO_SMALL;
	    }
	}
    }
}

void EVe_SerdesJitterSet::Execute()
{
    int chnl = TR_NULL_PIN;

    evHsioIterator Loop (_pgid, evHsioIterator::ev_hsio_chan_grp_16_tx);  // fmt016, one per TX SD chnl
    while (((chnl = Loop.Next ()) != TR_NULL_PIN)) {
        int sd_idx = (chnl - HSIOTX1P) / EV_HSIO_CHANNELS_PER_SD;
	if(ev_conf.HSIO_Jitter_State.GetHSIOJitterType(sd_idx) != _jitterType)
	{
	    // set jitter injection type (sine, triangle, square)
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterType(sd_idx, _jitterType);
	    // mark cache dirty, this will force a jitter table reload at next sequence execution
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterLoaded(sd_idx, false);
	}

	if(ev_conf.HSIO_Jitter_State.GetHSIOJitterAmplitude(sd_idx) != _amplitude)
	{
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterAmplitude(sd_idx, _amplitude);
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterLoaded(sd_idx, false);
	}

	if(ev_conf.HSIO_Jitter_State.GetHSIOJitterFrequency(sd_idx) != _frequency)
	{
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterFrequency(sd_idx, _frequency);
	    ev_conf.HSIO_Jitter_State.SetHSIOJitterLoaded(sd_idx, false);
	}
    } // while
}

#endif
