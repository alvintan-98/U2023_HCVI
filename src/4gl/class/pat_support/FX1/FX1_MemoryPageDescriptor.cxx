//
// Copyright (C) Trillium A Division of LTX 1996-97
//               ALL RIGHTS RESERVED
//
// Author:       Jim Panopulos
// Module:       EV_MemoryPageDescriptor.cxx
// Created:      Dec 02, 2005
// Description:  
//
// History:


#include <stdio.h>
#include <stdlib.h>
#include <MemoryPageDescriptor.hxx>


#if defined (TPA)

static const int PEC_PER_TPA = (PINS_PER_TPA / PINS_PER_PE);


/************************************************************************************/
/************************************************************************************/
/********** MTO_FLMYCache class *****************************************************/

#define EV_MTO_HANDLE	0x1235


/************************************************************************************/
EV_MTO_FLMCache::
EV_MTO_FLMCache (int mem_id) : EV_BaseTSCache (EV_MTO_HANDLE), MemId (mem_id), 
    NumWords (0), NumPins (0),NumPECs (0), NumFPECs (0), PageDesc (NULL), 
    FailChannels (0), PatgenChan (0), CurrentPageSelection (0), 
    PECRecs (BASE_SHMINFO, 0, 8), HWPECRecs (BASE_SHMINFO, 0, PEC_PER_TPA), 
    FPECRecs (BASE_SHMINFO, 0, 8), PinRecs (BASE_SHMINFO, 0, 8)
{
    for (int ii = 0; ii < PINS_PER_PATI; ii++) {
	UsedFailChan[ii] = FALSE;
    }
}


/************************************************************************************/
EV_MTO_FLMCache::
~EV_MTO_FLMCache ()
{
    EV_MTO_PECRec **pecs = (EV_MTO_PECRec **) HWPECRecs.GetArray ();
    if (pecs != NULL) {
    	for (int ii = 0; ii < PEC_PER_TPA; ii++) {
	    if (pecs[ii] != NULL) {
	    	delete pecs[ii];
	    	pecs[ii] = NULL;
	    }
	}
    }
}


/************************************************************************************/
void EV_MTO_FLMCache::
Zap ()
{
    EV_MTO_PECRec **pecs = (EV_MTO_PECRec **) HWPECRecs.GetArray ();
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


/************************************************************************************/
void EV_MTO_FLMCache::
GenCache (int32 pins, int num_pins)
{
    Zap ();
    int num_sites = 0;
    ev_SiteIterator Iter (cxt -> LoadedSites);
    int site = 0;
    for ( site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
	num_sites++;
    NumWords = 2; // Need to send 2 per transfer.
    PinRecs.Zap ();
    PinRecs.PreSize (num_pins * num_sites);
    EV_MTO_PinRec **prs = (EV_MTO_PinRec **) PinRecs.GetArray ();

    NumPins = 0;
    evPin TempPin;
    for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	int Pin;
	TPAPinIterator PinLoop (pins);
	while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    int t_pin = TempPin.MapToTestCh (site);
	    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		prs[NumPins] = AddPin (NumPins, t_pin, site);
		NumPins++;
	    }
	}
    }
}
	

/************************************************************************************/
EV_MTO_PinRec *EV_MTO_FLMCache::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
    	int pec_num = t_pin / PINS_PER_PE;
	HWPECRecs.PreSize (pec_num);
	EV_MTO_PECRec **bds = (EV_MTO_PECRec **) HWPECRecs.GetArray ();
	tr_assert (bds != NULL);
	if (bds[pec_num] == NULL) {
	    bds[pec_num] = new EV_MTO_PECRec (t_pin & ~(PINS_PER_PE - 1), NumWords, *this);
	    PECRecs.PreSize (NumPECs);
	    EV_MTO_PECRec **cbds = (EV_MTO_PECRec **) PECRecs.GetArray ();
	    cbds[NumPECs++] = bds[pec_num];
	}
	return bds[pec_num] -> AddPin (bit, t_pin, site);
    }
    return NULL;
}









/************************************************************************************/











//************************************************************************************/
/************************************************************************************/
/************* MTO_PECRec class *****************************************************/

/************************************************************************************/
EV_MTO_PECRec::
EV_MTO_PECRec (int32 channel, int32 num_words, EV_MTO_FLMCache &cache) : 
    Cache (cache), PinRecs (BASE_SHMINFO, 0, 8), HWPinRecs (BASE_SHMINFO, 0, PINS_PER_PE), FPinRecs (BASE_SHMINFO, 0, 8)
{
    xx.Chan = channel;
    xx.NumPins = 0;
    xx.NumFPins = 0;
    xx.Enabled = FALSE;
    xx.NumWords = num_words;
}


/************************************************************************************/
EV_MTO_PECRec::
~EV_MTO_PECRec ()
{
    EV_MTO_PinRec **pins = (EV_MTO_PinRec **) HWPinRecs.GetArray ();
    for (int ii = 0; ii < PINS_PER_PE; ii++) {
	if (pins[ii] != NULL) {
	    delete pins[ii];
	    pins[ii] = NULL;
	}
    }
}


/************************************************************************************/
EV_MTO_PinRec *EV_MTO_PECRec::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
    	int pin_num = t_pin & (PINS_PER_PE - 1);
	HWPinRecs.PreSize (pin_num);
	EV_MTO_PinRec **pins = (EV_MTO_PinRec **) HWPinRecs.GetArray ();
	tr_assert (pins != NULL);
	if (pins[pin_num] == NULL) {
	    pins[pin_num] = new EV_MTO_PinRec (bit, t_pin, site, xx.NumWords, *this);
	    PinRecs.PreSize (xx.NumPins);
	    EV_MTO_PinRec **cpins = (EV_MTO_PinRec **) PinRecs.GetArray ();
	    cpins[xx.NumPins++] = pins[pin_num];
	    return pins[pin_num];
	}
    }
    return NULL;
}










/************************************************************************************/
/************************************************************************************/
/************* MTO_PinRec class *****************************************************/

/************************************************************************************/
EV_MTO_PinRec::
EV_MTO_PinRec (int32 bit, int32 t_pin, int32 site, int32 num_words, EV_MTO_PECRec &rec) : 
    NumWords (num_words), PEC (rec)
{
    xx.Enabled = FALSE;
    xx.FailPin = FALSE;
    xx.Site = site;
    xx.Chan = t_pin;
    xx.Bit = bit;
}


/************************************************************************************/
EV_MTO_PinRec::
~EV_MTO_PinRec ()
{
}


#endif   //  #if defined (TPA)


/************************************************************************************/
/***  RegCap Burst Read Support Struct Member Functions  ****************************/
/***  These funciotns are defined for both TPA and EVTC  ****************************/
/************************************************************************************/

/*************************************************************************************
 * FX2 32 Pin Conversion Notes:
 * 
 * Search for 'FX232' for comments concerning conversion tasks
 ************************************************************************************/

/*************************************************************************************
 * The following defines have the same names (and definitions) as defines found in
 * ltx_drivers/msd/etic/FXSys/FXWavemem.h.  These defines and those need to be moved
 * to a common home.
 ************************************************************************************/
#define CH_NUM_CHAN_PER_PEC  (16)
#define CH_NUM_FX2_CHAN_PER_PEC  (32)
// returns a base chan # (0..511) given an extended channel # (0..1023)
#define PEC_BASE_CHAN(c) ((c) & FX1_512PIN_MASK)
// returns a pec index given a tester channel (pec board index 0..31)
#define PEC_IDX_FROM_CHAN(c) (((c) & FX1_512PIN_MASK) / CH_NUM_CHAN_PER_PEC)
// return a board channel index (0..31) given a tester channel
#define CHIDX_FROM_TCH(c) (((c) % PINS_PER_PE) + (((c) >= 512) ? 16 : 0))


/************************************************************************************/
void EV_PECLookups::
Clear(void)
{
  ID = 0;

  memset((void *)PecSite, 0, sizeof(PecSite));
  memset((void *)PecPin,  0, sizeof(PecPin) );
}

/************************************************************************************/
void EV_RegCapInfo::
Clear(void)
{
  ID      = 0;
  PECmsk  = 0;
  CapCont = (unsigned32)FALSE;

  memset((void *)BufSz, 0, sizeof(BufSz));
  memset((void *)SmID,  0, sizeof(SmID));
}

/************************************************************************************/
void EV_RegCapToPECLookup::
Clear(void)
{
  ID = 0;

  memset((void *)Lookup,  0, sizeof(Lookup));
}


#if defined (TPA)

// KLUDGE!  PEC_PER_TPA is 128 when run as FX1, Regcap code needs this to be 32
static const int PEC_PER_TPA_RC = 32;
#define REGCAP_START_ADDR  (0x0)

/********** REGCAP_FLMYCache class *****************************************************/

#define EV_REGCAP_HANDLE	0x2346

/************************************************************************************/
EV_REGCAP_FLMCache::
EV_REGCAP_FLMCache (int mem_id) : EV_BaseTSCache (EV_REGCAP_HANDLE), MemId (mem_id), NumWords (3), 
				  NumPins (0),NumPECs (0), NumFPECs (0), FailChannels (0), PatgenChan (0), 
				  PECRecs (BASE_SHMINFO, 0, 8), 
				  HWPECRecs (BASE_SHMINFO, 0, PEC_PER_TPA_RC), 
				  FPECRecs (BASE_SHMINFO, 0, 8), 
				  PinRecs (BASE_SHMINFO, 0, 8)
{
    for (int ii = 0; ii < PINS_PER_PATI; ii++) {
	UsedFailChan[ii] = FALSE;
    }
}


/************************************************************************************/
EV_REGCAP_FLMCache::
~EV_REGCAP_FLMCache ()
{
    EV_REGCAP_PECRec **pecs = (EV_REGCAP_PECRec **) HWPECRecs.GetArray ();
    if (pecs != NULL) {
    	for (int ii = 0; ii < PEC_PER_TPA_RC; ii++) {
	    if (pecs[ii] != NULL) {
	    	delete pecs[ii];
	    	pecs[ii] = NULL;
	    }
	}
    }
}


/************************************************************************************/
void EV_REGCAP_FLMCache::
Zap ()
{
    EV_REGCAP_PECRec **pecs = (EV_REGCAP_PECRec **) HWPECRecs.GetArray ();
    if (pecs != NULL) {
    	for (int ii = 0; ii < PEC_PER_TPA_RC; ii++) {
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


/************************************************************************************/
void EV_REGCAP_FLMCache::
GenCache (int32 pins, int num_pins)
{
    Zap ();
    int num_sites = 0;
    ev_SiteIterator Iter (cxt -> LoadedSites);
    int site = 0;
    for ( site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	num_sites++;
    }

    PinRecs.Zap ();
    PinRecs.PreSize (num_pins * num_sites);
    EV_REGCAP_PinRec **prs = (EV_REGCAP_PinRec **) PinRecs.GetArray ();

    NumPins = 0;
    evPin TempPin;
    for (site = Iter.Start (); !Iter.Done (); site = Iter.Next ()) {
	int Pin;
	TPAPinIterator PinLoop (pins);
	while ((Pin = PinLoop.Next ()) != TR_NULL_PIN) {
	    TempPin.Set (Pin);
	    int t_pin = TempPin.MapToTestCh (site);
	    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		prs[NumPins] = AddPin (NumPins, t_pin, site);
		NumPins++;
	    }
	}
    }
}
	

/************************************************************************************/
EV_REGCAP_PinRec *EV_REGCAP_FLMCache::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
        // FX232 - Need a macro to calculate pec_num from tester pin  JAD
        int pec_num = PEC_IDX_FROM_CHAN(t_pin);
	HWPECRecs.PreSize (pec_num);
	EV_REGCAP_PECRec **bds = (EV_REGCAP_PECRec **) HWPECRecs.GetArray ();
	tr_assert (bds != NULL);
	if (bds[pec_num] == NULL) {
	    // FX232 - The expression (PEC_BASE_CHAN(t_pin) & ~(PINS_PER_PE - 1) 
	    // yields the first channel on this board (0,16,...,496)
	    // for boards 0 to 31 given a t_pin 0..1023
	    bds[pec_num] = new EV_REGCAP_PECRec (PEC_BASE_CHAN(t_pin) & ~(PINS_PER_PE - 1), NumWords, *this);
	    PECRecs.PreSize (NumPECs);
	    EV_REGCAP_PECRec **cbds = (EV_REGCAP_PECRec **) PECRecs.GetArray ();
	    cbds[NumPECs++] = bds[pec_num];
	}
	return bds[pec_num] -> AddPin (bit, t_pin, site);
    }
    return NULL;
}












//************************************************************************************/
/************************************************************************************/
/************* REGCAP_PECRec class *****************************************************/

/************************************************************************************/
EV_REGCAP_PECRec::
EV_REGCAP_PECRec (int32 channel, int32 num_words, EV_REGCAP_FLMCache &cache) : 
  Cache (cache), 
  PinRecs (BASE_SHMINFO, 0, 8), 
  HWPinRecs (BASE_SHMINFO, 0, CH_NUM_FX2_CHAN_PER_PEC), 
  FPinRecs (BASE_SHMINFO, 0, 8), 
  RegCaPMemPtr(NULL), 
  SmPtr(NULL), 
  SmID(EV_RC_STATEMACHINE_16_ID), 
  RCLookup (NULL), 
  MemAlg(0xffffffff),
  StartVector(0),
  IsFx2(false)
{
    xx.Chan = channel;
    xx.NumPins = 0;
    xx.NumFPins = 0;
    xx.Enabled = FALSE;
    xx.NumWords = num_words;
    // FX232 - channel is the first channel on this pec (0, 16, ..,496)
    HWPecNum = channel / PINS_PER_PE;
    // Is this an FX2 Pec?
    evTestChAttr * pconf = ev_conf.GetTesterChannelAttr (xx.Chan);
    IsFx2 = (pconf->IsAttrFlagSet(evAttr_PECHD) || 
             pconf->IsAttrFlagSet(evAttr_PECHS));
}


/************************************************************************************/
EV_REGCAP_PECRec::
~EV_REGCAP_PECRec ()
{
    EV_REGCAP_PinRec **pins = (EV_REGCAP_PinRec **) HWPinRecs.GetArray ();
    // FX232 - What's the limit for this loop?  JAD
    for (int ii = 0; ii < CH_NUM_FX2_CHAN_PER_PEC; ii++) {
	if (pins[ii] != NULL) {
	    delete pins[ii];
	    pins[ii] = NULL;
	}
    }
    if(NULL != RCLookup) {
      delete [] RCLookup;
    }
}


/************************************************************************************/
EV_REGCAP_PinRec *EV_REGCAP_PECRec::
AddPin (int32 bit, int32 t_pin, int32 site)
{
    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
        // FX232 - Need a macro to calculate pin_num from tester pin JAD
        int pin_num = CHIDX_FROM_TCH(t_pin);
	HWPinRecs.PreSize (pin_num);
	EV_REGCAP_PinRec **pins = (EV_REGCAP_PinRec **) HWPinRecs.GetArray ();
	tr_assert (pins != NULL);
	if (pins[pin_num] == NULL) {
	    pins[pin_num] = new EV_REGCAP_PinRec (bit, t_pin, site, xx.NumWords, *this);
	    PinRecs.PreSize (xx.NumPins);
	    EV_REGCAP_PinRec **cpins = (EV_REGCAP_PinRec **) PinRecs.GetArray ();
	    cpins[xx.NumPins++] = pins[pin_num];
	    return pins[pin_num];
	}
    }
    return NULL;
}











/************************************************************************************/
/************************************************************************************/
/************* REGCAP_PinRec class *****************************************************/

/************************************************************************************/
EV_REGCAP_PinRec::
EV_REGCAP_PinRec (int32 bit, int32 t_pin, int32 site, int32 num_words, EV_REGCAP_PECRec &rec) : 
    NumWords (num_words), PEC (rec), RegCapChIdx(-1)
{
    xx.Enabled = FALSE;
    xx.FailPin = FALSE;
    xx.Site = site;
    xx.Chan = t_pin;
    xx.Bit = bit;
}


/************************************************************************************/
EV_REGCAP_PinRec::
~EV_REGCAP_PinRec ()
{
}

#endif // #if defined (TPA)


