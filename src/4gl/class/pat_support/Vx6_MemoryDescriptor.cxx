//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Jim Panopulos
// Module: Vx6_MemoryDescriptor.cxx
// Created: Feb 22, 2005
// Description:
// Tester Specific Memory Descriptor code for VX6.
//


#if defined(TPA)
	
#include <Vx6_MemoryDescriptor.hxx>

#define PEC_PER_TPA	(PINS_PER_TPA / PINS_PER_PE)

/* ***************************************************************************** */

static boolean EVr_TsintUsed[PINS_PER_TPA/PINS_PER_TSEQ];


void EV_RegHolder::
UpdateNumTsintUsed ()
{
    for (int ii = 0; ii < (PINS_PER_TPA/PINS_PER_TSEQ); ii++) {
	EVr_TsintUsed[ii] = FALSE;
    }

}

/* ***************************************************************************** */

EV_VX6_PECRec::
EV_VX6_PECRec (int32 channel, int32 num_words, EV_VX6_FLMCache &cache) : Cache (cache),
			LastFailIndex (-1), LastUsedIndex (0), HasForcedFailPin (FALSE),
			FPinBit (0), FPinLoc (0), ForcedFailDataCount (0), ForcedFailDataIndex (0),  
			FLMYTCBD_ADDR (0), FAILSD8_ADDR1 (0), FAILSD8_ADDR2 (0), FCNTLD_ADDR (0),
			PinRecs (BASE_SHMINFO, 0, 8), HWPinRecs (BASE_SHMINFO, 0, PINS_PER_PE), FPinRecs (BASE_SHMINFO, 0, 8)
{
    xx.Chan = channel;
    xx.NumPins = 0;
    xx.NumFPins = 0;
    xx.Enabled = FALSE;
    xx.NumWords = num_words + 1;
    EVr_PT_CALC_ADDR (FLMYTCBD_ADDR, FLMYTCBD, xx.Chan);
    EVr_PT_CALC_ADDR ( FAILSD8_ADDR1, FAILSD8, xx.Chan);
    EVr_PT_CALC_ADDR ( FAILSD8_ADDR2, FAILSD8, xx.Chan + 8);
    EVr_PT_CALC_ADDR ( FCNTLD_ADDR, FCNTLD, xx.Chan);
    memset(ForcedFailData, 0, sizeof (ForcedFailData));
}

EV_VX6_PECRec::
~EV_VX6_PECRec ()
{
    EV_VX6_PinRec **pins = (EV_VX6_PinRec **) HWPinRecs.GetArray ();
    for (int ii = 0; ii < PINS_PER_PE; ii++) {
	if (pins[ii] != NULL) {
	    delete pins[ii];
	    pins[ii] = NULL;
	}
    }
}

EV_VX6_PinRec *EV_VX6_PECRec::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
    	int pin_num = t_pin & (PINS_PER_PE - 1);
	HWPinRecs.PreSize (pin_num);
	EV_VX6_PinRec **pins = (EV_VX6_PinRec **) HWPinRecs.GetArray ();
	tr_assert (pins != NULL);
	if (pins[pin_num] == NULL) {
	    pins[pin_num] = new EV_VX6_PinRec (bit, t_pin, site, *this);
	    PinRecs.PreSize (xx.NumPins);
	    EV_VX6_PinRec **cpins = (EV_VX6_PinRec **) PinRecs.GetArray ();
	    cpins[xx.NumPins++] = pins[pin_num];
	    return pins[pin_num];
	}
    }
    return NULL;
}










boolean EV_VX6_PECRec::
CacheForcedFailData (int fail_pin)
{
  // This function will read LOGD and get the Forced fail pin fails.
  // The forced fail pin should be the only fails on this PEC 
  // for this function.  
  // This function stuffs ForcedFailData.

  boolean ret = FALSE;

  // Get the number of fails for this PEC
  LastFailIndex = evReg.Read(BFCNT, xx.Chan) - 1;
  int32 tssof_cnt = evReg.Read(_CTSOF16, xx.Chan);  // get the STOP ON FAIL Count
  
  if ((LastFailIndex + 1) >= tssof_cnt) { // PEC is full of Forced Fails
    LastFailIndex = tssof_cnt - 1;
    ret = TRUE;
  }
  
  // Since this is the only pin failing then we just get all the fails
  int fail_index = 0;
  for (fail_index = 0; fail_index <= LastFailIndex; fail_index++) {
    ReadForcedFailCount (fail_index, fail_pin, ForcedFailData[fail_index].Count,  ForcedFailData[fail_index].Code);
  }
  ForcedFailDataCount = fail_index;
  return ret;
}
	  

boolean EV_VX6_PECRec::
CacheForcedFailDataX2 (int fail_pin)
{
  // This function will read LOGD and get the Forced fail pin fails.
  // The forced fail pin should be the only fails on this PEC 
  // for this function.  
  // This function stuffs ForcedFailData.

  boolean ret = FALSE;

  // Get the number of fails for this PEC
  // BFCNT has 1/2 the number of fails in the logs.
  LastFailIndex = (evReg.Read(BFCNT, xx.Chan) << 1) - 1;
  int32 tssof_cnt = evReg.Read(_CTSOF16, xx.Chan);  // get the STOP ON FAIL Count
  
  if ((LastFailIndex + 1) >= tssof_cnt) { // PEC is full of Forced Fails
    LastFailIndex = tssof_cnt - 1;
    ret = TRUE;
  }

  EV_VX6_PinRec **pins = (EV_VX6_PinRec **) HWPinRecs.GetArray ();
  if (pins[FPinLoc] == NULL)
    return ret;
  
  // Since this is the only pin failing then we just get all the fails.
  // Need to see what cycle the fail is on so need to check FAILSD8 for which 
  // cycle has the fail.
  int fail_index = 0;
  int fail_count = 0;
  while ((fail_index <= LastFailIndex) && (fail_index != EVf_Done)) {
    fail_index = pins[FPinLoc] -> GetFailIndexX2 (TRUE, LastFailIndex);
    if (fail_index != EVf_Done) {
      ReadForcedFailCountX2 (fail_index, fail_pin, ForcedFailData[fail_count].Count,  ForcedFailData[fail_count].Code);
      fail_count ++;
    }
  }
  ForcedFailDataCount = fail_count;
  return ret;
}
	  

void EV_VX6_PECRec::
ReadForcedFailCount (int fail_index, int Pin, int32 &fail_count, int32 &fail_code)
{
  // This function will read FCNTLD and CPMALD at the given index
  // and fill in fail_count and fail_code
  
  // IF this Pin is the Forced Fail Pin then we need to get the fail code
  if ((HasForcedFailPin == TRUE) && (FPinLoc == (Pin & (PINS_PER_PE - 1)))) {
    // get the fail count and fail address
    evReg.Write (LGPTR, Pin, fail_index);
    fail_count = evReg.Read (FCNTLD, Pin);
    int32 fail_addr = (evReg.Read (CPMALD, Pin) & 0xFFF);

    // store original data to write back after we get what we want
    unsigned32 orig_start = evReg.Read (IGSTART, 0);
    evReg.Write (IGSTART, 0, fail_addr);
    fail_code = evReg.Read (IGDAT, 0);
    evReg.Write (IGSTART, 0, orig_start);    

    TR_DEBUG2 (TR_APG_SELECT, BIT_13, 0, "EV_VX6_PECRec::ReadForcedFailCount () - fail_addr = %d, fail_code = %d", fail_addr, fail_code);
  }

}



void EV_VX6_PECRec::
ReadForcedFailCountX2 (int fail_index, int Pin, int32 &fail_count, int32 &fail_code)
{
  // This function will read FCNTLD and CPMALD at the given index
  // and fill in fail_count and fail_code
  
  // IF this Pin is the Forced Fail Pin then we need to get the fail code
  if ((HasForcedFailPin == TRUE) && (FPinLoc == (Pin & (PINS_PER_PE - 1)))) {
    // get the fail count and fail address
    evReg.Write (LGPTR, Pin, fail_index);
    fail_count = (evReg.Read (FCNTLD, Pin) << 1) + ((fail_index & 1) ? 1 : 0);  // multiply by 2 then add 1 if odd index.
    int32 fail_addr = (evReg.Read (CPMALD, Pin) & 0xFFF);

    // store original data to write back after we get what we want
    unsigned32 orig_start = evReg.Read (IGSTART, 0);
    evReg.Write (IGSTART, 0, fail_addr);
    fail_code = evReg.Read (IGDAT, 0);
    evReg.Write (IGSTART, 0, orig_start);    
  }
}







void EV_VX6_PECRec::
SetForcedFailPinPec(int fail_pin)
{
  // Set this PEC to show it has the forced fail pin.
  HasForcedFailPin = TRUE;

  // Set the Bit position on this PEC that is the Forced Fail Pin
  FPinBit = 1 << (fail_pin & (PINS_PER_PE - 1));
  FPinLoc = (fail_pin & (PINS_PER_PE - 1));

}




void EV_VX6_PECRec::
CachePinFailIndexes (boolean PecInFlmyMode)
{
  // If this is the ForcedFailPin PEC and the PEC is not in FLMY mode then 
  // don't cache the fail indexes.  It's easier just to read the fails
  // off the PECs during that time.
  
  if ((PecInFlmyMode == TRUE) || (HasForcedFailPin == FALSE)) {
    // Normal way of caching Fail Pin Indexes from PECs in FLMY mode.

    LastUsedIndex = 0;  // Start at first index.

    // calculate the number of 32 bit reads
    int32 word_cnt = (LastFailIndex >> 5) + 1;  // shift by 5 bits to divide by 32.
  
    // Now iterate thru fail pins on this PEC to cache fails
    EV_VX6_PinRec **pins = (EV_VX6_PinRec **) FPinRecs.GetArray ();
    for (int ii = 0; ii < xx.NumFPins; ii++) {
      pins[ii] -> CachePinFailIndexes (word_cnt);
    }
  }
  
}













/* ***************************************************************************** */

EV_VX6_PinRec::
EV_VX6_PinRec (int32 bit, int32 t_pin, int32 site, EV_VX6_PECRec &rec) : PEC (rec),
		PrevForcedFailIndex (-1), APFDAT_ADDR (0)
{
    xx.Enabled = FALSE;
    xx.FailPin = FALSE;
    xx.Site = site;
    xx.Chan = t_pin;
    xx.Bit = bit;

    EVr_PT_CALC_ADDR (APFDAT_ADDR, APFDAT, xx.Chan);
    memset(FailCache, 0, sizeof (FailCache));
}

EV_VX6_PinRec::
~EV_VX6_PinRec ()
{
}

void EV_VX6_PinRec::
CachePinFailIndexes (int word_count)
{
  // Cache pin fails

  // turn EXEC ON
  evReg.Write (CBALL, xx.Chan, 0xC);

  // write LGPTR to 0 to get the beginning of the fails
  evReg.Write (LGPTR, xx.Chan, 0);

  // Get the fails for the pin
  int word_index = 0;
  for ( word_index = 0; word_index < word_count; word_index++) {
    FailCache[word_index] = EVr_PT_READ (APFDAT, xx.Chan, APFDAT_ADDR);
  }

  // Turn EXEC_OFF
  evReg.Write (CBALL, xx.Chan, 0x8);
  
  tr_assert (word_index <= EV_MAX_APFDAT_WORDS);
}




int32 EV_VX6_PinRec::
GetFailIndexX2 (boolean is_start_count, int32 last_index)
{
  // Get the fail index of where the fail is.
  // Iterate through the memory until a fail is found.
  // last_index is the last index used on this pin's PEC.

  const int BITS_PER_WORD = 32;
  unsigned32 fail_data = 0;
  int fail_bit = 0;
  boolean fail_found = FALSE;

  // Calculate where the first read of memory should be and the last read from memory.
  // The first read should be where PrevFailIndex is plus 1 in terms of words.
  // The last read should be where last_index is in terms of words.
  // FAILSD8 reads 1 index at a time.  LGPTR increments by 1 to get the next index.

  int start_word = (PrevForcedFailIndex + 1);
  int cur_index = start_word;
  int pec_loc = xx.Chan & 0x7;  // find which Bit of PEC we're interested in.
  unsigned32 pec_bits = 0xF << (pec_loc * 4);   // FAILSD8 is 8 pins per read.

  for (cur_index = start_word; cur_index <= last_index; cur_index++) {
    // Read the logs and see where the fail occured
    evReg.Write (LGPTR, xx.Chan, cur_index);
    fail_data = evReg.Read (FAILSD8, xx.Chan);
    if ((fail_data & pec_bits)  != 0) { // found fail
      if (is_start_count)  // store last index only if it's for the beginning count
	PrevForcedFailIndex = cur_index;
      return cur_index;
    }
  }
  
  // made it here so didn't find any more fails for this pin
  return EVf_Done;
  
}









/* ***************************************************************************** */

#define EV_FLM_HANDLE	0x1234

EV_VX6_FLMCache::
EV_VX6_FLMCache (int mem_id) : EV_BaseTSCache (EV_FLM_HANDLE), FPinNum (0), FPinCount (0), 
				FPinCode (0), LastFailCount (EVf_Done), StartFailCount (EVf_Done),
				EndFailCount (EVf_Done), FailPinPecInFlmy (FALSE), FailPinCountsCached (FALSE), ForceFailCacheFull (FALSE), 
				GetMoreFailCache (FALSE), MoreFailsFromRef (FALSE), MemId (mem_id), 
				NumWords (0), NumPins (0),NumPECs (0), NumFPECs (0), PECRecs (BASE_SHMINFO, 0, 8),
				HWPECRecs (BASE_SHMINFO, 0, PEC_PER_TPA), FPECRecs (BASE_SHMINFO, 0, 8), PinRecs (BASE_SHMINFO, 0, 8)
{

}


EV_VX6_FLMCache::
~EV_VX6_FLMCache ()
{
    EV_VX6_PECRec **pecs = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
    if (pecs != NULL) {
    	for (int ii = 0; ii < PEC_PER_TPA; ii++) {
	    if (pecs[ii] != NULL) {
	    	delete pecs[ii];
	    	pecs[ii] = NULL;
	    }
	}
    }
}

void EV_VX6_FLMCache::
GenCache (int32 pins, int num_pins, int fail_pin)
{
    FPinNum = fail_pin;
    if ((FPinNum >= 0) && (FPinNum < PINS_PER_TPA)) {
	Zap ();
	int num_sites = 0;
    	ev_SiteIterator Iter (cxt -> LoadedSites);
	int site = 0;
    	for ( site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
	    num_sites++;
	NumWords = ((num_pins * num_sites) + 31) / 32;
	PinRecs.Zap ();
	PinRecs.PreSize (num_pins * num_sites + 1);
	EV_VX6_PinRec **prs = (EV_VX6_PinRec **) PinRecs.GetArray ();

	NumPins = 0;
	prs[NumPins++] = AddPin (0, FPinNum, 0);

    	evPin TempPin;
    	for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	    int Pin;
	    TPAPinIterator PinLoop (pins);
	    while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
    	    	TempPin.Set (Pin);
		int t_pin = TempPin.MapToTestCh (site);
		if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		    prs[NumPins] = AddPin (NumPins - 1, t_pin, site);
		    NumPins++;
		}
	    }
	}
	// Mark the PEC that the Fail Pin belongs to 
	SetForcedFailPinPec();
    }
}

EV_VX6_PinRec *EV_VX6_FLMCache::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
    	int pec_num = t_pin / PINS_PER_PE;
	HWPECRecs.PreSize (pec_num);
	EV_VX6_PECRec **bds = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
	tr_assert (bds != NULL);
	if (bds[pec_num] == NULL) {
	    bds[pec_num] = new EV_VX6_PECRec (t_pin & ~(PINS_PER_PE - 1), NumWords, *this);
	    PECRecs.PreSize (NumPECs);
	    EV_VX6_PECRec **cbds = (EV_VX6_PECRec **) PECRecs.GetArray ();
	    cbds[NumPECs++] = bds[pec_num];
	}
	return bds[pec_num] -> AddPin (bit, t_pin, site);
    }
    return NULL;
}

void EV_VX6_FLMCache::
Zap ()
{
    EV_VX6_PECRec **pecs = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
    if (pecs != NULL) {
    	for (int ii = 0; ii < PEC_PER_TPA; ii++) {
	    if (pecs[ii] != NULL) {
	    	delete pecs[ii];
	    	pecs[ii] = NULL;
	    }
	}
    }
    NumPins = 0;
    NumPECs = 0;
    PinRecs.Zap ();
    PECRecs.Zap ();
    HWPECRecs.Zap ();
}






boolean EV_VX6_FLMCache::
SetForcedFailPinPec()
{
  // Set the Forced Fail Pin PEC so it knows it has the forced fail pin
  // Returns TRUE if PEC was set.

  boolean ret = FALSE;

  EV_VX6_PECRec **pecs = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
  if (pecs == NULL)
    return ret;

  if ((FPinNum >= 0) && (FPinNum < PINS_PER_TPA)) {
    int pec_num =  FPinNum / PINS_PER_PE;
    if (pecs[pec_num] != NULL)
	pecs[pec_num] -> SetForcedFailPinPec (FPinNum);
    ret = TRUE;
  }

  return ret;
}












boolean EV_VX6_FLMCache::
CacheForcedFailData ()
{
  // Get the count of when the forced fail occured.
  // lowest_fail_count is the lowest count among PECs with a fail.

  boolean ret = FALSE;
  
  EV_VX6_PECRec **pecs = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
  if (pecs == NULL)
    return ret;

  if ((FPinNum >= 0) && (FPinNum < PINS_PER_TPA)) {
    int pec_num =  FPinNum / PINS_PER_PE;
    if (pecs[pec_num] != NULL) {
	ret = pecs[pec_num] -> CacheForcedFailData (FPinNum);
    }
  }
  
  return ret;
}


boolean EV_VX6_FLMCache::
CacheForcedFailDataX2 ()
{
  // Get the count of when the forced fail occured.
  // lowest_fail_count is the lowest count among PECs with a fail.

  boolean ret = FALSE;
  
  EV_VX6_PECRec **pecs = (EV_VX6_PECRec **) HWPECRecs.GetArray ();
  if (pecs == NULL)
    return ret;

  if ((FPinNum >= 0) && (FPinNum < PINS_PER_TPA)) {
    int pec_num =  FPinNum / PINS_PER_PE;
    if (pecs[pec_num] != NULL) {
	ret = pecs[pec_num] -> CacheForcedFailDataX2 (FPinNum);
    }
  }
  
  return ret;
}


boolean EV_VX6_FLMCache::
CachePinFailIndexes ()
{
  // Cache all the pin fails for this run.
  // Returns TRUE if cache was successful.

  boolean ret = FALSE;

  EV_VX6_PECRec **bds = (EV_VX6_PECRec **) FPECRecs.GetArray ();
  for (int ii = 0; ii < NumFPECs; ii++) {
    bds[ii] -> CachePinFailIndexes (FailPinPecInFlmy);
    ret = TRUE;
  }
  
  return ret;
}







#endif			/* #if defined(TPA) */
