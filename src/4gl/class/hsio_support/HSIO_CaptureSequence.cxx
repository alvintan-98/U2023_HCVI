// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//
// Author:
//
// Module: HSIO_CaptureSequence.cxx
//
// Created: May, 2010
//
// Function: defines HSIO capture sequence class
//
//
//
// History:
//    5/17/10   KGong  Initial version
//
//
#include <HSIO_CaptureSequence.hxx>
#include <etic/EVe_SerdesWaveform.hxx>
#include "include/etic/EVe_Validate.hxx"
#include <etic/EVe_SerdesSequencer.hxx>
#include <rtts_stubs.h>
#include <evHsioIterators.hxx>
#include <bitset>

#ifndef TEST_PROG_STAGE3_HXX
#include <TestProg_Stage3.hxx>
#endif

#ifndef HSIO_MEMORYMANAGER_HXX
#endif

extern void SerdesTraceError (const char *filename, int line_num, const char *fmt, ...);

// ***************************************************************************************
//     HSIO_CaptureSequence class
// ***************************************************************************************

HSIO_CaptureSequence::HSIO_CaptureSequence(const char *name,
					   const EV_Pgid &pins,
					   int symbolLength,
					   ev_RTLS_serdes_disparity disparity):
    HSIO_Sequence(HSIO_Sequence::HSIO_CaptureSequence, name, pins, symbolLength, disparity), _numMatchWords(0)
{ 
}

HSIO_CaptureSequence::~HSIO_CaptureSequence()
{
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if (HsioMemoryManagerPtr != NULL) {
	int temp_seqMemPatId = getSeqMemPatId ();
	if (temp_seqMemPatId > 0) {
	    HsioMemoryManagerPtr -> DeletePattern (EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
	    temp_seqMemPatId = -1;
	    setSeqMemPatId (-1);
	    setSeqMemAddr (-1);
	} // if (temp_seqMemPatId > 0)
	int temp_patMemPatId = getPatMemPatId ();
	if (temp_patMemPatId > 0) {
	    HsioMemoryManagerPtr -> DeletePattern (EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
	    temp_patMemPatId = -1;
	    setPatMemPatId (-1);
	    setPatMemAddr (-1);
	    setPatMemSize (0);
	} // if (temp_patMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
}

int HSIO_CaptureSequence::addMatchWord(const char *matchWordStr)
{
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_CaptureSequence::addMatchWord (matchWordStr = %s)", EV_NS(matchWordStr));
    int length = strlen(matchWordStr);

    unsigned int matchWordLower = 0, matchWordUpper = 0, matchWordMaskLower = 0x000FFFFF, matchWordMaskUpper = 0x000FFFFF;
    std::bitset<20> key_lower_bitset, key_upper_bitset, key_mask_lower_bitset, key_mask_upper_bitset;
    key_mask_lower_bitset.set ();
    key_mask_upper_bitset.set ();

    int char_index = 0;
    for (int ii = 0; ii < length; ii++, char_index++)
    {
	char KeyChar = matchWordStr[length - ii - 1];
	bool set_bit = false, set_mask_bit = true, skip_bit = false;
	switch (KeyChar)
	{
	case '0': set_bit = false; set_mask_bit = false; skip_bit = false; break;
	case '1': set_bit = true;  set_mask_bit = false; skip_bit = false; break;
	case ' ': set_bit = false; set_mask_bit = false; skip_bit = true;  break;
	default:  set_bit = false; set_mask_bit = true;  skip_bit = false; break;
	} // switch (KeyChar)
	if (skip_bit == false)
	{
	    if ((char_index >= 0) && (char_index < 20))
	    {
		key_lower_bitset.set (char_index, set_bit);
		key_mask_lower_bitset.set (char_index, set_mask_bit);
	    } // if ((char_index >= 0) && ...)
	    else if ((char_index >= 20) && (char_index < 40))
	    {
		key_upper_bitset.set ((char_index - 20), set_bit);
		key_mask_upper_bitset.set ((char_index - 20), set_mask_bit);
	    } // else if ((char_index >= 21) && ...)
	    else
	    {
		// Key is larger than 40 character, we care about lower 40 characters only
		break; // out of for (int ii = 0; ...)
	    } // else part of else if ((char_index >= 20) && ...)
	} // if (skip_bit == false)
	else
	{
	    char_index--; // skip the white space character
	} // else part of if (skip_bit == false)
    } // for (int ii = 0; ...)
    // Update the return value from the corresponding bitset's
    matchWordLower = key_lower_bitset.to_ulong ();
    matchWordUpper = key_upper_bitset.to_ulong ();
    matchWordMaskLower = key_mask_lower_bitset.to_ulong () & 0x000FFFFF;
    matchWordMaskUpper = key_mask_upper_bitset.to_ulong () & 0x000FFFFF;
    TR_DEBUG4 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::addMatchWord (...): matchWordUpper = 0x%08x, matchWordLower = 0x%08x, matchWordMaskUpper = 0x%08x, matchWordMaskLower = 0x%08x", matchWordUpper, matchWordLower, matchWordMaskUpper, matchWordMaskLower);

    for(int i = 0; i< _numMatchWords; i++)
    {
	if(matchWordLower == _matchWordsLower[i] &&
	   matchWordUpper == _matchWordsUpper[i] &&
	   matchWordMaskLower == _matchWordMasksLower[i] &&
	   matchWordMaskUpper == _matchWordMasksUpper[i])
	{
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::addMatchWord (...): matched at index %d", i);
	    return i;
	}
    }

    // no match found
    if(_numMatchWords == 4)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::addMatchWord (...): if(_numMatchWords == 4)");
	SerdesTraceError(__FILE__, __LINE__, "Fail to add a new match word. There are already 4 match words for this sequence.");
	return -1;
    }

    _matchWordsLower[_numMatchWords] = matchWordLower;
    _matchWordsUpper[_numMatchWords] = matchWordUpper;
    _matchWordMasksLower[_numMatchWords] = matchWordMaskLower;
    _matchWordMasksUpper[_numMatchWords] = matchWordMaskUpper;
    _numMatchWords++;

    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_CaptureSequence::addMatchWord (...) = %d", (_numMatchWords - 1));
    return (_numMatchWords - 1);
}

bool HSIO_CaptureSequence::loadWaveform(const char *wavName,    // send, capture
					const char *match_word, //     , capture
					bool track,             //     , capture
					bool acquire,           //     , capture
					bool out_of_band,       // send 
					bool sync,              //     , capture
					bool jitter,            // send
					int repeat_count,       // send, capture
					int sub_rate)           // send, capture
{
    bool status = true;

    TR_DEBUG8 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_CaptureSequence::loadWaveform (wavName = %s, match_word = %s, track = %d, acquire = %d, out_of_band = %d, sync = %d, repeat_count = %d, sub_rate = %d)", EV_NS(wavName), EV_NS(match_word), (int)track, (int)acquire, (int)out_of_band, (int)sync, repeat_count, sub_rate);
    // is this sequence the current sequence been defined?
    HSIO_SequenceMgr *seqMgr = HSIO_SequenceMgr::getInstance();
    const HSIO_Sequence *defined_seq = seqMgr->getSeqBeingDefined();
    if(defined_seq != this)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (seqMgr->getSeqBeingDefined() != this)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Can only load waveform to the sequence that is currently being defined, which is %s.", 
			 (defined_seq == NULL)? "NONE":defined_seq->getName().c_str());
	return false;
    }

    // find the waveform with this wavName
    HSIO_WaveformMgr *waveMgr = HSIO_WaveformMgr::getInstance();
    HSIO_Waveform *wave = waveMgr->findWaveform(wavName);
    if(wave == NULL)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (wave == NULL)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Waveform with this name, %s, does not exist.",
			 wavName);
	return false;
    }
    
    // pins associated with the waveform to be loaded has to be a subset of the pins of this sequence
    const EV_Pgid &wavePins = wave->getPins();
    if(!(wavePins <= getPins()))
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (!(wavePins <= getPins()))");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Waveform pins have to be a subset of the sequence pins.");
	return false;
    }

    // repeat count equals to zero means symbol count has to be <= 4096. This is here for compare waveform
    if((repeat_count == 0) && (wave->getSymbolCount() > 4096)) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Only waveforms with less or equal to 4096 symbols can be repeated infinitely.");
	return false;
    }

    if((repeat_count == 0) && acquire) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Infinite acquire is not allowed.");
	return false;
    }

    if(out_of_band) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Out_of_band does not apply to capture waveform.");
	return false;
    }

    if(jitter) {
	SerdesTraceError(__FILE__, __LINE__, 
			 "Jitter does not apply to capture waveform.");
	return false;
    }

    // add match is there is any
    int matchWordIndex = -1;
    if(match_word != NULL && strlen(match_word) > 0)
    {
	matchWordIndex = addMatchWord(match_word);
	if(matchWordIndex < 0)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (matchWordIndex < 0)");
	    return false;
	}

	if(sync) {
	    SerdesTraceError(__FILE__, __LINE__, 
			     "Sync and match at the same time is not allowed.");
	    return false;
	}
    }

    // all waveforms have to use the same sub_rate if they chose to use a sub_rate that's not 1
    if((sub_rate != 1) && !isSubRateOK(sub_rate))
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): ((sub_rate != 1) && !isSubRateOK(sub_rate))");
	return false;
    }

    const EV_Pgid &loadedPins = getLoadedPins();
    HSIO_CaptureSeqEntry *captureSeqEntry = NULL;
    bool first_waveform_of_sequence_entry = false;
    if(loadedPins.NumPins() == 0) // first waveform of a sequence entry
    {
	first_waveform_of_sequence_entry = true;
	// add sequence entry, with match_word, track, acquire, sync, repeat_count, sub_rate
	captureSeqEntry = new HSIO_CaptureSeqEntry(track, 
						   sync, 
						   acquire, 
						   (sub_rate != 1),
						   matchWordIndex,
						   wave->getSymbolCount(), 
						   repeat_count);
	_captureSeqEntries.push_back(captureSeqEntry);
    }
    else // not the first waveform of a sequence entry
    {

	captureSeqEntry = _captureSeqEntries[_captureSeqEntries.size()-1];

	if(matchWordIndex != captureSeqEntry->_matchWordIndex)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (matchWordIndex != captureSeqEntry->_matchWordIndex)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The matchWord Index parameter, %d, does not agree with that of the first waveform in this sequence entry, %d.",
			     matchWordIndex, captureSeqEntry->_matchWordIndex);
	    return false;
	}

	if(track!= captureSeqEntry->_track)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (track!= captureSeqEntry->_track)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The track parameter, %s, does not agree with that of the first waveform in this sequence entry, %s.",
			     track?"track":"no track", captureSeqEntry->_track?"track":"no track");
	    return false;
	}

	if(acquire != captureSeqEntry->_acquire)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (acquire != captureSeqEntry->_acquire)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The acquire parameter, %s, does not agree with that of the first waveform in this sequence entry, %s.",
			     acquire?"acquire":"no acquire", captureSeqEntry->_acquire?"acquire":"no acquire");
	    return false;
	}

	if(sync != captureSeqEntry->_sync)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (sync != captureSeqEntry->_sync)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The Sync parameter, %s, does not agree with that of the first waveform in this sequence entry, %s.",
			     sync?"sync":"no sync", captureSeqEntry->_sync?"sync":"no sync");
	    return false;
	}
	
	if(wave->getSymbolCount() != captureSeqEntry->_symbolCount)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (wave->getSymbolCount() != captureSeqEntry->_symbolCount)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The Symbol Count parameter, %d, does not agree with that of the first waveform in this sequence entry, %d.",
			     wave->getSymbolCount(), captureSeqEntry->_symbolCount);
	    return false;
	}

	if(repeat_count != captureSeqEntry->_repeatCount)
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (repeat_count != captureSeqEntry->_repeatCount)");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "The Repeat Count parameter, %d, does not agree with that of the first waveform in this sequence entry, %d.",
			     repeat_count, captureSeqEntry->_repeatCount);
	    return false;
	}

	//  pins associated with the waveform to be loaded can't ovelap with the pins that have already been loaded
	if(wavePins.HasIntersection(loadedPins))
	{
	    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::loadWaveform (...): (wavePins.HasIntersection(loadedPins))");
	    SerdesTraceError(__FILE__, __LINE__, 
			     "Pins associated with the waveform to be loaded can not ovelap with pins whose waveform have already been loaded.");
	    return false;
	}
    }

    // acquire waveform names need to be unique
    if(acquire) {
	for (HSIO_CaptureSeqEntryList::iterator iter(_captureSeqEntries.begin()); iter != _captureSeqEntries.end(); ++iter) 
	{
	    HSIO_CaptureSeqEntry *cse = *iter;
	    if(cse->_acquire)
	    {
		for(HSIO_WaveformList::iterator iter2(cse->_captureWaveforms.begin()); iter2 != cse->_captureWaveforms.end(); ++iter2)
		{
		    if((*iter2) && !strcmp((*iter2)->getName(),wavName)) {
			SerdesTraceError(__FILE__, __LINE__, 
					 "Two acquire waveforms with the same name are not allowed in the same sequence.");
			return false;
		    }
		}
	    }
	}
    }

    // finally, add this waveform
    captureSeqEntry->_captureWaveforms.push_back(wave);
    if(first_waveform_of_sequence_entry)
    {
	captureSeqEntry->_patMemOffset = getPatMemSize();
	int mem_repeat_size_count = captureSeqEntry->_repeatCount;
	if (mem_repeat_size_count == 0) // For infinite rpt, count the memory repeat size as 1
	{
	    mem_repeat_size_count = 1;
	}
	setPatMemSize( captureSeqEntry->_patMemOffset + (acquire ? ((wave->getSymbolCount() >> 1) * mem_repeat_size_count) : 0) );
    }

    addLoadedPins(wavePins);

    // get ready for next sequence entry
    evHsioIterator seqPinsItr(getPins(), evHsioIterator::ev_hsio_chan_grp_2_rx);
    evHsioIterator loadedPinsItr(getLoadedPins(), evHsioIterator::ev_hsio_chan_grp_2_rx);

    if(seqPinsItr == loadedPinsItr)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::loadWaveform (...): (getPins() == getLoadedPins())");
	loadedPins.Clear();
    }
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_CaptureSequence::loadWaveform (...)");
    return true; // good
}

bool HSIO_CaptureSequence::endDefinition()
{
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_CaptureSequence::endDefinition ()");
    // is this sequence the current sequence been defined?
    HSIO_SequenceMgr *seqMgr = HSIO_SequenceMgr::getInstance();
    const HSIO_Sequence *defined_seq = seqMgr->getSeqBeingDefined();
    if(defined_seq != this)
    {
	TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::endDefinition (): (seqMgr->getSeqBeingDefined() != this)");
	SerdesTraceError(__FILE__, __LINE__, 
			 "Can only call end sequence on the sequence that is currently being defined, which is %s.",
			 (defined_seq == NULL)? "NONE":defined_seq->getName().c_str());
	return false;
    }
    seqMgr->setSeqBeingDefined(NULL);
   
    // allocate pattern memory
    EV_HsioMemoryManager *HsioMemoryManagerPtr = GetHsioMemoryManagerPtr ();
    if (HsioMemoryManagerPtr != NULL) {
	int temp_patMemPatId = HsioMemoryManagerPtr -> AllocatePattern (EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, getPins(), getPatMemSize(), EVr_PT_NO_PMID, false, 4);
	if (temp_patMemPatId > 0) {
	    setPatMemPatId (temp_patMemPatId);
	    int temp_PatMemAddr = HsioMemoryManagerPtr -> GetPidAddr (EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, temp_patMemPatId);
	    setPatMemAddr (temp_PatMemAddr);
	} // if (temp_patMemPatId > 0)
	else {
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::endDefinition (): AllocatePattern(EV_HSIO_RX_SDRAM_PIN_MEMORY_MANAGER, ...) = %d", temp_patMemPatId);
	    SerdesTraceError(__FILE__, __LINE__, "Failed to get HSIO memory manager while trying to allocate memory for waveforms.");
	    return false;
	} // else part of if (temp_patMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::endDefinition (): setPatMemPatId(%d), setPatMemAddr(%d)", getPatMemPatId(), getPatMemAddr());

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

    int numEntries = _captureSeqEntries.size();
    hsio_seq_attr_struct *seqAttrArray = new hsio_seq_attr_struct[numEntries];
    int i = 0;
    for (HSIO_CaptureSeqEntryList::iterator iter(_captureSeqEntries.begin()); iter != _captureSeqEntries.end(); ++iter, i++) 
    {
	HSIO_CaptureSeqEntry *captureSeqEntry = *iter;
	HSIO_Waveform *wave = NULL;
	HSIO_WaveformList::iterator iter2(captureSeqEntry->_captureWaveforms.begin());
	wave = *iter2;

	seqAttrArray[i].waveform_start_address = getPatMemAddr() + captureSeqEntry->_patMemOffset;
	seqAttrArray[i].waveform_length = wave->getSymbolCount();
	seqAttrArray[i].rpt_cnt = captureSeqEntry->_repeatCount;
	seqAttrArray[i].track = captureSeqEntry->_track;
	seqAttrArray[i].sync = captureSeqEntry->_sync;
	seqAttrArray[i].acquire = captureSeqEntry->_acquire;
	seqAttrArray[i].subrate_used = captureSeqEntry->_useSubRate;
	seqAttrArray[i].oob = false;
	seqAttrArray[i].jitter = false;
	seqAttrArray[i].match_key_index = captureSeqEntry->_matchWordIndex;
	TR_DEBUG10 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::endDefinition (): seqAttrArray[%d] - (wf_start_addr = %d, wf_length = %d, rpt_cnt = %d, track = %d, sync = %d, acquire = %d, sub_rate_used = %d, oob = %d, match_key_index = %d)", i, seqAttrArray[i].waveform_start_address, seqAttrArray[i].waveform_length, seqAttrArray[i].rpt_cnt, (int)(seqAttrArray[i].track), (int)(seqAttrArray[i].sync), (int)(seqAttrArray[i].acquire), (int)(seqAttrArray[i].subrate_used), (int)(seqAttrArray[i].oob), seqAttrArray[i].match_key_index);
    }

    // get the address for the sequence and load the sequence itself
    if (HsioMemoryManagerPtr != NULL) {
	int temp_seqMemPatId = HsioMemoryManagerPtr -> AllocatePattern (EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER, getPins(), _captureSeqEntries.size(), EVr_PT_NO_PMID, false, 1);
	if (temp_seqMemPatId > 0) {
	    setSeqMemPatId (temp_seqMemPatId);
	    int temp_seqMemAddr = HsioMemoryManagerPtr -> GetPidAddr (EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER, temp_seqMemPatId);
	    setSeqMemAddr (temp_seqMemAddr);
	} // if (temp_seqMemPatId > 0)
	else {
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Error HSIO_CaptureSequence::endDefinition (): AllocatePattern(EV_HSIO_RX_SEQUENCE_MEMORY_MANAGER, ...) = %d", temp_seqMemPatId);
	    SerdesTraceError(__FILE__, __LINE__, "Failed to get HSIO memory manager while trying to allocate memory for sequence.");
	    delete [] seqAttrArray;
	    return false;
	} // else part of if (temp_seqMemPatId > 0)
    } // if (HsioMemoryManagerPtr != NULL)
    TR_DEBUG2 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::endDefinition (): setSeqMemPatId(%d), setSeqMemAddr(%d)", getSeqMemPatId(), getSeqMemAddr());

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
    // int32 ev_hsio_load_sequence (tr_tpa_number tpa_number, int32 tx_seq, int32 seq_pgid, int32 seq_start_address, void *seq_entries_array, tr_capture_block_size seq_entries_array_size);
    EVe_VerifyPinGroup (getPins ());  // Download the Pgid to TPA
    TR_DEBUG4 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::ev_hsio_load_sequence (TPA_0, 0, seq_pgid = %d, seq_start_address = %d, seqAttrArray = 0x%08x, seq_entries_array_size = %d)", (int)(getPins()), getSeqMemAddr(), (void *) seqAttrArray, (numEntries * sizeof (hsio_seq_attr_struct)));
    // Need to load the sequence information for the LoadedSites
    ev_SiteInfo CachedActiveSites = EV_CURTP -> GetActiveSites ();
    set_active_sites (EV_CURTP -> GetLoadedSites ());
    ev_hsio_load_sequence (TPA_0,                                         // tr_tpa_number tpa_number, 
			   0,                                             // int32 tx_seq, 
			   getPins(),                                     // int32 seq_pgid, 
			   getSeqMemAddr(),                               // int32 seq_start_address,
			   (void *) seqAttrArray,                         // void *seq_entries_array, 
			   numEntries * sizeof (hsio_seq_attr_struct));   // tr_capture_block_size seq_entries_array_size);
    // Restore the active sites
    set_active_sites (CachedActiveSites);
    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_CaptureSequence::endDefinition ()");
    setSeqDefCompleted(true);
    delete [] seqAttrArray;
    return true;
}

bool HSIO_CaptureSequence::start(bool triggered)
{
    bool status = true;;
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Enter HSIO_CaptureSequence::start (triggered = %d)", (int)triggered);
    // load sequence start address, sub_rate, and 4 match keys
    // Note: Pass (getPatMemSize () * 2) as acquisition size, since its in terms of 10-bit symbols
    TR_DEBUG12 (EV_HSIO_LOAD_SEQUENCE, BIT_1, 0, "Inside HSIO_CaptureSequence::start (...), ev_start_serdes_sequencer (getPins() = %d, getSeqMemAddr () = %d, triggered = %d, getSubRate () = %d, getDisparity () = %d, getPatMemAddr () = %d, (getPatMemSize () * 2) = %d, _numMatchWords = %d, _matchWordsLower[0] = 0x%08x, _matchWordsUpper[0] = 0x%08x, _matchWordMasksLower[0] = 0x%08x, _matchWordMasksUpper[0] = 0x%08x)", (int)(getPins ()), getSeqMemAddr (), (int)triggered, getSubRate (), (int)(getDisparity ()), getPatMemAddr (), (getPatMemSize () * 2), _numMatchWords, _matchWordsLower[0], _matchWordsUpper[0], _matchWordMasksLower[0], _matchWordMasksUpper[0]);
    status = ev_start_serdes_sequencer (getPins (), getSeqMemAddr (), triggered, getSubRate (), getDisparity (), getPatMemAddr (), (getPatMemSize () * 2), _numMatchWords, _matchWordsLower, _matchWordsUpper, _matchWordMasksLower, _matchWordMasksUpper);
    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_0, 0, "Exit HSIO_CaptureSequence::start (...) = %d", (int)(status == 0));
    return status;
} // HSIO_CaptureSequence::start ()

bool HSIO_CaptureSequence::wait(const char *wavName,
				tr_float_t timeout,
				ev_multi_int32 &fail_status)
{
    HSIO_Waveform *wave = NULL;

    // if a waveform name was given
    if((wavName != NULL) && (strlen(wavName) != 0))
    {
	// find the waveform with this wavName
	HSIO_WaveformMgr *waveMgr = HSIO_WaveformMgr::getInstance();
	wave = waveMgr->findWaveform(wavName);
	if(wave == NULL)
	{
	    SerdesTraceError(__FILE__, __LINE__,
			     "Waveform with this name %s does not exist.", wavName);
	    return false;
	}
    }

    // is this waveform in the sequence? 
    // if no wavefom name was given(wave == NULL), we'll still step through the sequence, just to get "sync" value
    bool waveform_found = false;
    bool seq_sync = false, seq_track = false, seq_match = false, seq_acquire = false;
    HSIO_CaptureSeqEntry *captureSeqEntry = NULL;
    int seqMemOffset = 0;
    for (HSIO_CaptureSeqEntryList::iterator iter(_captureSeqEntries.begin()); iter != _captureSeqEntries.end(); ++iter, ++seqMemOffset) 
    {
	captureSeqEntry = *iter;

	if(captureSeqEntry->_sync) seq_sync = true;
	if(captureSeqEntry->_track) seq_track = true;
	if(captureSeqEntry->_matchWordIndex >= 0) seq_match = true;
	if(captureSeqEntry->_acquire) seq_acquire = true;
	for(HSIO_WaveformList::iterator iter2(captureSeqEntry->_captureWaveforms.begin()); iter2 != captureSeqEntry->_captureWaveforms.end(); ++iter2)
	{
	    if(wave == *iter2) // found the waveform in the sequence
	    {
		waveform_found = true;
		break;
	    }
	}
        if(waveform_found) break;
    }

    if((wave != NULL) && !waveform_found) // user wants to wait on a specific waveform
    {
	SerdesTraceError(__FILE__, __LINE__,
			 "Waveform with this name %s does not exist in this sequence %s.", wavName, getName().c_str());
	return false;
    }

    // get the status
    if(captureSeqEntry != NULL)
    {
	bool track = (wave == NULL) ? seq_track : captureSeqEntry->_track;
	bool match = (wave == NULL) ? seq_match : (captureSeqEntry->_matchWordIndex >= 0);
	bool acquire = (wave == NULL) ? seq_acquire : captureSeqEntry->_acquire;
	if(!ev_wait_serdes_sequence((wave == NULL) ? getPins(): wave->getPins(),
				    getSeqMemAddr()+ seqMemOffset, 
				    timeout, 
				    track, 
				    seq_sync, 
				    match, 
				    acquire,
				    getPatMemSize() << 1,
				    fail_status))
	{
	    return false;
	}

        // print debug messages
	ev_SiteIterator Iter(EV_CURTP->GetActiveSites());

	for (ev_SiteNumber site = Iter.Start(); !Iter.Done(); site = Iter.Next()) 
	{
	    TR_DEBUG1 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, " ---------- Site = %d ----------", site);

	    // timeout status
	    if(fail_status[site] & HSIO_WAIT_SEQ_STATUS_TIMED_OUT)
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Timed out");
		}
	    }
	    else
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Not timed out");
		}
	    }

	    // track status
	    if(track)
	    {
		if(fail_status[site] & HSIO_WAIT_SEQ_STATUS_CDR_NOT_LOCKED)
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Track Requested. Track Failed");
		    }

		}
		else
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Track Requested. Track Succeeded");
		    }
		}
	    }
	    else
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Track Not Requested");
		}
	    } // end of track status

	    // sync status
	    if(seq_sync)
	    {
		if(fail_status[site] & HSIO_WAIT_SEQ_STATUS_SYNC_NOT_FOUND)
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Sync Requested. Sync Failed");
		    }

		}
		else
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Sync Requested. Sync Succeeded");
		    }
		}
	    }
	    else
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Sync Not Requested");
		}
	    } // end of sync status

	    // match status
	    if(match)
	    {
		if(fail_status[site] & HSIO_WAIT_SEQ_STATUS_MATCH_NOT_FOUND)
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Match Requested. Match Failed");
		    }

		}
		else
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Match Requested. Match Succeeded");
		    }
		}
	    }
	    else
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Match Not Requested.");
		}
	    } // end of match status

	    // acquire status
	    if(acquire)
	    {
		if(fail_status[site] & (HSIO_WAIT_SEQ_STATUS_ACQUIRE_UNDERFLOW | HSIO_WAIT_SEQ_STATUS_ACQUIRE_COUNT_TOO_SMALL))
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Acquire Requested. Acquire Failed");
		    }

		}
		else
		{
		    if(wave)
		    {
			TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Acquire Requested. Acquire Succeeded");
		    }
		}
	    }
	    else
	    {
		if(wave)
		{
		    TR_DEBUG0 (EV_HSIO_LOAD_SEQUENCE, BIT_4, 0, "Acquire Not Requested");
		}
	    } // end of acquire status

	} // end of site loop

    } // end of if(captureSeqEntry != NULL)
    return true;
}

int HSIO_CaptureSequence::getCaptureWaveformPatMemAddr(const char *wavName)
{
    // find the waveform with this wavName
    HSIO_WaveformMgr *waveMgr = HSIO_WaveformMgr::getInstance();
    HSIO_Waveform *wave = waveMgr->findWaveform(wavName);
    if(wave == NULL)
    {
	SerdesTraceError(__FILE__, __LINE__,
			 "Waveform with this name %s does not exist.", wavName);
	return -1;
    }

    // is this waveform in the sequence?
    for (HSIO_CaptureSeqEntryList::iterator iter(_captureSeqEntries.begin()); iter != _captureSeqEntries.end(); ++iter) 
    {
	HSIO_CaptureSeqEntry *captureSeqEntry = *iter;

	for(HSIO_WaveformList::iterator iter2(captureSeqEntry->_captureWaveforms.begin()); iter2 != captureSeqEntry->_captureWaveforms.end(); ++iter2)
	{
	    if(wave == *iter2) // found the waveform in the sequence
	    {
		if(captureSeqEntry->_acquire)
		{
		    return (getPatMemAddr() + captureSeqEntry->_patMemOffset);
		}
		else
		{
		    SerdesTraceError(__FILE__, __LINE__,
				     "Failed to get waveform memory address for waveform %s. It is not an acquire waveform.",
				     wavName);
		    return -1;
		}
	    }
	}
    }
  
    SerdesTraceError(__FILE__, __LINE__,
		     "Waveform with this name %s does not exist in this sequence %s.", wavName, getName().c_str());

    return -1;
}

void HSIO_CaptureSequence::debugDump(FILE *fp, int /* indent */) const
{
    fprintf(fp, "Start of HSIO_CaptureSequence::debugDump ()\n");
    fprintf(fp, "	This = %p\n", this); // 32_to_64_porting
    fprintf(fp, "End of HSIO_CaptureSequence::debugDump ()\n");
}

