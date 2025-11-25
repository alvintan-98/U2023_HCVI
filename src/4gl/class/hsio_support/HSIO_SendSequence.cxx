// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_SendSequence.cxx
//
// Created: May, 2010
//
// Function: defines HSIO send sequence class
//	
//
//
// History:
//    5/17/10   KGong  Initial version
//
//
#include <HSIO_SendSequence.hxx>
#include <etic/EVe_SerdesWaveform.hxx>
#include "include/etic/EVe_Validate.hxx"
#include <etic/EVe_SerdesSequencer.hxx>
#include <rtts_stubs.h>
#include <evHsioIterators.hxx>

#ifndef TEST_PROG_STAGE3_HXX
#include <TestProg_Stage3.hxx>
#endif

#ifndef HSIO_MEMORYMANAGER_HXX
#endif

extern void SerdesTraceError (const char *filename, int line_num, const char *fmt, ...);

// ***************************************************************************************
//     HSIO_SendSequence class
// ***************************************************************************************

HSIO_SendSequence::HSIO_SendSequence(const char *name,
				     const EV_Pgid &pins,
				     int symbolLength,
				     ev_RTLS_serdes_disparity disparity):
    HSIO_Sequence(HSIO_Sequence::HSIO_SendSequence, name, pins, symbolLength, disparity)
{
}

HSIO_SendSequence::~HSIO_SendSequence()
{
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if (HsioMemoryManagerPtr != NULL) {
	int temp_seqMemPatId = getSeqMemPatId ();
	if (temp_seqMemPatId > 0) {
	    HsioMemoryManagerPtr -> DeletePattern (EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
	    temp_seqMemPatId = -1;
	    setSeqMemPatId (-1);
	    setSeqMemAddr (-1);
	} // if (temp_seqMemPatId > 0)
	int temp_patMemPatId = getPatMemPatId ();
	if (temp_patMemPatId > 0) {
	    HsioMemoryManagerPtr -> DeletePattern (EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
	    temp_patMemPatId = -1;
	    setPatMemPatId (-1);
	    setPatMemAddr (-1);
	    setPatMemSize (0);
	} // if (temp_patMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
}

bool HSIO_SendSequence::loadWaveform(const char *wavName,    // send, capture
				     const char *match_word, //     , capture
				     bool track,             //     , capture
				     bool acquire,           //     , capture
				     bool out_of_band,       // send,
				     bool sync,              //     , capture
				     bool jitter,            // send
				     int repeat_count,       // send, capture
				     int sub_rate)           // send, capture
{
    bool status = true;

    TR_DEBUG8 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_SendSequence::loadWaveform (wavName = %s, match_word = %s, track = %d, acquire = %d, out_of_band = %d, sync = %d, repeat_count = %d, sub_rate = %d)", EV_NS(wavName), EV_NS(match_word), (int)track, (int)acquire, (int)out_of_band, (int)sync, repeat_count, sub_rate);
    // is this sequence the current sequence been defined?
    HSIO_SequenceMgr *seqMgr = HSIO_SequenceMgr::getInstance();
    const HSIO_Sequence *defined_seq = seqMgr->getSeqBeingDefined();
    if(defined_seq != this)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (seqMgr->getSeqBeingDefined() != this)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Can only load waveform to the sequence that is currently being defined, which is %s.", 
			 (defined_seq == NULL)? "NONE": defined_seq->getName().c_str());
	return false;
    }

    // find the waveform with this wavName
    HSIO_WaveformMgr *waveMgr = HSIO_WaveformMgr::getInstance();
    HSIO_Waveform *wave = waveMgr->findWaveform(wavName);
    if(wave == NULL)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (wave == NULL)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Waveform with this name, %s, does not exist.",
			 wavName); 
	return false;
    }
    
    // pins associated with the waveform to be loaded has to be a subset of the pins of this sequence
    const EV_Pgid &wavePins = wave->getPins();
    if(!(wavePins <= getPins()))
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (!(wavePins <= getPins()))");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Waveform pins have to be a subset of the sequence pins.");
	return false;
    }

    // repeat count equals to zero means symbol count has to be <= 4096.
    if((repeat_count == 0) && (wave->getSymbolCount() > 4096)) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Only waveforms with less or equal to 4096 symbols can be repeated infinitely.");
	return false;
    }

    if(match_word != NULL)
    {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Matchword does not apply to send waveform.");
	return false;
    }

    if(track) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Track does not apply to send waveform.");
	return false;
    }

    if(sync) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Sync does not apply to send waveform.");
	return false;
    }

    if(acquire) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Acquire does not apply to send waveform.");
	return false;
    }
	
    // all waveforms have to use the same sub_rate if they chose to use a sub_rate that's not 1
    if((sub_rate != 1) && !isSubRateOK(sub_rate))
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): ((sub_rate != 1) && !isSubRateOK(sub_rate))");
	return false;
    }

    const EV_Pgid &loadedPins = getLoadedPins();
    HSIO_SendSeqEntry *sendSeqEntry = NULL;
    bool first_waveform_of_sequence_entry = false;
    if(loadedPins.NumPins() == 0) // first waveform of a sequence entry
    {
	first_waveform_of_sequence_entry = true;
	// add sequence entry, with match_word, track, acquire, sync, repeat_count, sub_rate
	sendSeqEntry = new HSIO_SendSeqEntry(out_of_band, jitter, (sub_rate !=1), wave->getSymbolCount(), repeat_count);
	_sendSeqEntries.push_back(sendSeqEntry);
    }
    else // not the first waveform of a sequence entry
    {

	sendSeqEntry = _sendSeqEntries[_sendSeqEntries.size()-1];

	if(out_of_band != sendSeqEntry->_outOfBand)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (out_of_band != sendSeqEntry->_outOfBand)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The out_of_band parameter, %s, does not agree with that of the first waveform in this sequence entry, %s.",
			     out_of_band?"oob":"no oob", sendSeqEntry->_outOfBand?"oob":"no oob");
	    return false;
	}

	if(jitter != sendSeqEntry->_jitter)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (jitter != sendSeqEntry->_jitter)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The jitter parameter, %s, does not agree with that of the first waveform in this sequence entry, %s.",
			     jitter?"jitter":"no jitter", sendSeqEntry->_jitter?"jitter":"no jitter");
	    return false;
	}

	if(wave->getSymbolCount() != sendSeqEntry->_symbolCount)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (wave->getSymbolCount() != sendSeqEntry->_symbolCount)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The symbol count parameter, %d, does not agree with that of the first waveform in this sequence entry, %d.",
			     wave->getSymbolCount(), sendSeqEntry->_symbolCount);
	    return false;
	}

	if(repeat_count != sendSeqEntry->_repeatCount)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (repeat_count != sendSeqEntry->_repeatCount)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The repeat count parameter, %d, does not agree with that of the first waveform in this sequence entry, %d.",
			     repeat_count, sendSeqEntry->_repeatCount);
	    return false;
	}

	//  pins associated with the waveform to be loaded can't ovelap with the pins that have already been loaded
	if(wavePins.HasIntersection(loadedPins))
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::loadWaveform (...): (wavePins.HasIntersection(loadedPins))");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "Pins associated with the waveform to be loaded can not ovelap with pins whose waveform have already been loaded.");
	    return false;
	}
    }

    // finally, add this waveform
    sendSeqEntry->_sendWaveforms.push_back(wave);
    if(first_waveform_of_sequence_entry)
    {
	sendSeqEntry->_patMemOffset = getPatMemSize();
	int mem_repeat_size_count = sendSeqEntry->_repeatCount;
	if (mem_repeat_size_count == 0) // For infinite rpt, count the memory repeat size as 1
	{
	    mem_repeat_size_count = 1;
	}
	setPatMemSize( sendSeqEntry->_patMemOffset + ((wave->getSymbolCount() >> 1) * mem_repeat_size_count) );
    }

    addLoadedPins(wavePins);

    // get ready for next sequence entry
    evHsioIterator seqPinsItr(getPins(), evHsioIterator::ev_hsio_chan_grp_2_tx);
    evHsioIterator loadedPinsItr(getLoadedPins(), evHsioIterator::ev_hsio_chan_grp_2_tx);

    if(seqPinsItr == loadedPinsItr)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::loadWaveform (...): (getPins() == getLoadedPins())");
	loadedPins.Clear();
    }
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_SendSequence::loadWaveform (...)");
    return true;
}

bool HSIO_SendSequence::endDefinition()
{
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_SendSequence::endDefinition ()");
    // is this sequence the current sequence been defined?
    HSIO_SequenceMgr *seqMgr = HSIO_SequenceMgr::getInstance();
    const HSIO_Sequence *defined_seq = seqMgr->getSeqBeingDefined();
    if(defined_seq != this)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::endDefinition (): (seqMgr->getSeqBeingDefined() != this)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Can only call end sequence on the sequence that is currently being defined, which is %s.",
			 (defined_seq == NULL)? "NONE": defined_seq->getName().c_str());
	return false;
    }
    seqMgr->setSeqBeingDefined(NULL);
   
    // allocate pattern memory
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if (HsioMemoryManagerPtr != NULL) {
	int temp_patMemPatId = HsioMemoryManagerPtr -> AllocatePattern (EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, getPins(), getPatMemSize(), EVr_PT_NO_PMID, false, 4);
	if (temp_patMemPatId > 0) {
	    setPatMemPatId (temp_patMemPatId);
	    int temp_PatMemAddr = HsioMemoryManagerPtr -> GetPidAddr (EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
	    setPatMemAddr (temp_PatMemAddr);
	} // if (temp_patMemPatId > 0)
	else {
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::endDefinition (): AllocatePattern(EV_HSIO_TX_SDRAM_PIN_MEMORY_MANAGER, ...) = %d", temp_patMemPatId);
	    SerdesTraceError(__FILE__, __LINE__, "Failed to get HSIO memory manager while trying to locate waveform data.");
	    return false;
	} // else part of if (temp_patMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::endDefinition (): setPatMemPatId(%d), setPatMemAddr(%d)", getPatMemPatId(), getPatMemAddr());

    // iterate through sequence entries to copy master copies to their destinations, also fill in hsio_seq_attr_struct array
    /* typedef struct {
       int32 waveform_start_address;  // always in hardware address terms
       int32 waveform_length;         // always in user symbol count terms
       int32 rpt_cnt;                 // defaults to 1, 0 indicates infinite repeat
       bool track;                    // RX attr
       bool sync;                     // RX attr
       bool acquire;                  // RX attr
       bool subrate_used;             // TX replication, RX decimation
       bool oob;                      // TX attr
       char match_key_index;          // RX attr, -1 (invalid), 0 to 3 (valid)
       } hsio_seq_attr_struct;
    */

    int numEntries = _sendSeqEntries.size();
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::endDefinition (): numEntries = %d", numEntries);
    hsio_seq_attr_struct *seqAttrArray = new hsio_seq_attr_struct[numEntries];
    int i = 0;
    for (HSIO_SendSeqEntryList::iterator iter(_sendSeqEntries.begin()); iter != _sendSeqEntries.end(); ++iter, i++) 
    {
	HSIO_SendSeqEntry *sendSeqEntry = *iter;
	int mem_repeat_size_count = sendSeqEntry->_repeatCount;
	if (mem_repeat_size_count == 0) // For infinite rpt, count the memory repeat size as 1
	{
	    mem_repeat_size_count = 1;
	}
	HSIO_Waveform *wave = NULL;
	for (HSIO_WaveformList::iterator iter2(sendSeqEntry->_sendWaveforms.begin()); iter2 != sendSeqEntry->_sendWaveforms.end(); ++iter2) 
	{
	    wave = *iter2;
	    TR_DEBUG5 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::endDefinition (): copy_master_to_slave (Pins=%d, SrcType=SDRAM, SrcAddr=%d, SrcSize=%d, DestType=SDRAM, DestAddr=%d, RptCnt=%d)", (int)(wave->getPins()), wave->getWaveformDataAddress(), (wave->getSymbolCount() / 2), (getPatMemAddr()+ sendSeqEntry->_patMemOffset), mem_repeat_size_count);
	    copy_master_to_slave ( wave->getPins(),                               // const EV_Pgid& pgid, 
				   HSIO_SDRAM,                                    // HsioMemType src_memory_type, 
				   wave->getWaveformDataAddress(),                // int src_addr, 
				   (wave->getSymbolCount() / 2),                  // unsigned32 src_size,    There are two symbols per data
				   HSIO_SDRAM,                                    // HsioMemType dest_memory_type, 
				   getPatMemAddr()+ sendSeqEntry->_patMemOffset,  // int dest_addr, 
				   mem_repeat_size_count);                        // int rpt_cnt = 1
	}

	seqAttrArray[i].waveform_start_address = getPatMemAddr() + sendSeqEntry->_patMemOffset;
	seqAttrArray[i].waveform_length = wave->getSymbolCount() * mem_repeat_size_count;
 	seqAttrArray[i].rpt_cnt = (sendSeqEntry->_repeatCount == 0) ? 0 : 1;
	seqAttrArray[i].track = false;
	seqAttrArray[i].sync = false;
	seqAttrArray[i].acquire = false;
	seqAttrArray[i].subrate_used = sendSeqEntry->_useSubRate;
	seqAttrArray[i].oob = sendSeqEntry->_outOfBand;
	seqAttrArray[i].jitter = sendSeqEntry->_jitter;
	seqAttrArray[i].match_key_index = -1;
	TR_DEBUG10 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::endDefinition (): seqAttrArray[%d] - (wf_start_addr = %d, wf_length = %d, rpt_cnt = %d, track = %d, sync = %d, acquire = %d, sub_rate_used = %d, oob = %d, match_key_index = %d)", i, seqAttrArray[i].waveform_start_address, seqAttrArray[i].waveform_length, seqAttrArray[i].rpt_cnt, (int)(seqAttrArray[i].track), (int)(seqAttrArray[i].sync), (int)(seqAttrArray[i].acquire), (int)(seqAttrArray[i].subrate_used), (int)(seqAttrArray[i].oob), seqAttrArray[i].match_key_index);
    }

    // get the address for the sequence and load the sequence itself
    if (HsioMemoryManagerPtr != NULL) {
	int temp_seqMemPatId = HsioMemoryManagerPtr -> AllocatePattern (EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER, getPins(), _sendSeqEntries.size(), EVr_PT_NO_PMID, false, 1);
	if (temp_seqMemPatId > 0) {
	    setSeqMemPatId (temp_seqMemPatId);
	    int temp_seqMemAddr = HsioMemoryManagerPtr -> GetPidAddr (EV_HSIO_TX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
	    setSeqMemAddr (temp_seqMemAddr);
	} // if (temp_seqMemPatId > 0)
	else {
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_SendSequence::endDefinition (): AllocatePattern(...) = %d", temp_seqMemPatId);
	    SerdesTraceError(__FILE__, __LINE__, "Failed to get HSIO memory manager while trying to allocate memory for sequence.");
	    delete [] seqAttrArray;
	    return false;
	} // else part of if (temp_seqMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::endDefinition (): setSeqMemPatId(%d), setSeqMemAddr(%d)", getSeqMemPatId(), getSeqMemAddr());

    // load sequence
    //
    // API to load the TX and RX sequence to the hardware
    //     tpa_number             - TPA number (always TPA_0)
    //     tx_seq                 - 1 for TX, 0 for RX sequence
    //     seq_pgid               - Pins the load the sequence to
    //     seq_start_address      - Starting address for the sequence (valid values from 0 to 1023)
    //     seq_entries_array      - Array of hsio_seq_attr_struct to be loaded to hardware (needs void *)
    //     seq_entries_array_size - Size of seq_entries_array = num_seq_entries * sizeof (hsio_seq_attr_struct)
    // Returns 0 for success, non-zero to indicate error condition
    // int32 ev_hsio_load_sequence (tr_tpa_number tpa_number, int32 tx_seq, int32 seq_pgid, int32 seq_start_address, void *seq_entries_array, tr_send_block_size seq_entries_array_size);
    EVe_VerifyPinGroup (getPins ());  // Download the Pgid to TPA
    TR_DEBUG4 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::ev_hsio_load_sequence (TPA_0, 1, seq_pgid = %d, seq_start_address = %d, seqAttrArray = 0x%08x, seq_entries_array_size = %d)", (int)(getPins()), getSeqMemAddr(), (void *) seqAttrArray, (numEntries * sizeof (hsio_seq_attr_struct)));
    // Need to load the sequence information for the LoadedSites
    ev_SiteInfo CachedActiveSites = EV_CURTP -> GetActiveSites ();
    set_active_sites (EV_CURTP -> GetLoadedSites ());
    ev_hsio_load_sequence (TPA_0,                                         // tr_tpa_number tpa_number, 
			   1,                                             // int32 tx_seq, 
			   getPins(),                                     // int32 seq_pgid, 
			   getSeqMemAddr(),                               // int32 seq_start_address,
			   (void *) seqAttrArray,                         // void *seq_entries_array, 
			   numEntries * sizeof (hsio_seq_attr_struct));   // tr_send_block_size seq_entries_array_size);
    // Restore the active sites
    set_active_sites (CachedActiveSites);
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_SendSequence::endDefinition ()");
    setSeqDefCompleted(true);
    delete [] seqAttrArray;
    return true;
}

bool HSIO_SendSequence::start(bool triggered)
{
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_SendSequence::start (triggered = %d)", (int)triggered);
    // load sequence start address and sub_rate
    TR_DEBUG6 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_SendSequence::start (...), ev_start_serdes_sequencer (pgid = %d, SeqAddr = %d, PatMemAddr = %d, triggered = %d, SubRate = %d, Disparity = %d)", (int)(getPins ()), getSeqMemAddr (), getPatMemAddr (), (int)triggered, getSubRate (), (int)(getDisparity ()));
    if(!ev_start_serdes_sequencer (getPins (), getSeqMemAddr (), getPatMemAddr (), triggered, getSubRate (), getDisparity ()))
    {
	return false;
    }

    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_SendSequence::start (...) = %d", (int)true);
    return true; // good
} // HSIO_SendSequence::start ()

bool HSIO_SendSequence::wait(const char * /* wavName */,
			     tr_float_t /* timeout */,
			     ev_multi_int32 &fail_status)
{
    SerdesTraceError(__FILE__, __LINE__, "waiting on send sequence!");
    fail_status = 0;
    return false;
}

int HSIO_SendSequence::getCaptureWaveformPatMemAddr(const char * /* wavName */)
{
    SerdesTraceError(__FILE__, __LINE__, "getting acquire address from send sequence!");
    return -1;
}

void HSIO_SendSequence::debugDump(FILE *fp, int /* indent */) const
{
    fprintf(fp, "Start of HSIO_SendSequence::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this); // 32_to_64_porting
    fprintf(fp, "End of HSIO_SendSequence::debugDump ()\n");
}

