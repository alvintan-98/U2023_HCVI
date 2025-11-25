#include <UTLErrorHandlerSA.hxx>
#include "FXWaveMem.h"
#include "EVm_Iterator.h"
#include "EVm_ChanMap.h"
#include "EVm_ChanMapImp.h"
#include "EVm_WriteReg.h"
#include <EVm_Trace.h>
#include <tester_struct.h>
#include "VirtualSlotTable.h"
#include <vector>
#include <algorithm>
#include "dev/UTL_ModelSupport.h"
#include "UnisonDriver.h"

using std::vector;

// number of DSP licenses acquired
int DSP_License = 0;

extern EV_Pgid CopyPgidToPersistent(const EV_Pgid & from);
static void ev_CreateInvalidHWError(const EV_Pgid & pins, char *hwErrorMsg);
static boolean EnhancedCaptureSetupOk(void);

static int MaxRegCapMem = 1 << 24;

// Returns true if the board specified by "board" is an FX2 type.
// "board" is actually a channel
boolean IsFx2Board(int board)
{
  boolean retval = false;
  evTestChAttr *pconf = EV_CURTP -> GetTesterChannelAttr (board);
  if(NULL != pconf) {
    // returns true if board is a PECHD
    if((pconf->IsAttrFlagSet(evAttr_PECHD)) == true) {
      retval = true;
    }
  }
  return retval;
}

// Returns true if the board specified by "board" is an FXHS type.
// "board" is actually a channel
boolean IsHSBoard(int board)
{
  boolean retval = false;
  evTestChAttr *pconf = EV_CURTP -> GetTesterChannelAttr (board);
  if(NULL != pconf) {
    // returns true if board is a PECHD
    if((pconf->IsAttrFlagSet(evAttr_PECHS)) == true) {
      retval = true;
    }
  }
  return retval;
}

/*
 * Fx2ChannelMapper
 * Map channels (obtained from a pinlist) to their required pmdp code and to their
 * board channel. Also, determine whether each PEC used for a capture needs to be
 * in 32 bit mode or not.
 */
Fx2ChannelMapper::Fx2ChannelMapper(void) :
  Bit32ModeReqMask(0),
  PmdpCode(new short[CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC]),
  CapChannel(new short[CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC])
{
  memset(PmdpCode, (char)-1, sizeof(short) * (CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC));
  memset(CapChannel, (char)-1, sizeof(short) * (CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC));
}

Fx2ChannelMapper::~Fx2ChannelMapper()
{
  delete [] PmdpCode;
  delete [] CapChannel;
}

// Initialize a channel mapper in non-mux, 2x mux, or 4x mux mode.
void Fx2ChannelMapper::Init(const EV_Pgid& pins, int MuxMode)
{
    int NumPins = pins.NumPins();
    int NumSites = 1;
    int ChanNum[CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC];
    int idx = 0;
    MsdChannelIterator CIter (pins);
	
	//initalize ChanNum
	for(int i = 0 ; i < CH_NUM_CARDS * CH_NUM_FX2_CHAN_PER_PEC ; ++i)
		ChanNum[i] = 0;
	
    for(int chan = CIter.Start(); !CIter.Done(); chan = CIter.Next()) {
        ChanNum[idx] = chan;
	idx++;
    }

    if(NumPins >=1 ) {
	NumSites = idx/NumPins;
    }

    // this is used for PMDP code assignment
  unsigned16 NumChanPerPg[CH_NUM_CARDS * CH_NUM_PATGEN_PER_PEC];
  memset(NumChanPerPg, 0, sizeof(unsigned16) * (CH_NUM_CARDS * CH_NUM_PATGEN_PER_PEC));

  // this is used for parallel capture, to allocate bit position in capture memory. Capture memory can be up to 32 bit wide
  unsigned16 CurrChanOnBd[CH_NUM_CARDS];
  memset(CurrChanOnBd, 0, sizeof(unsigned16) * (CH_NUM_CARDS));

  // we try to allocate adjacent memory locations for adjacent pins in the capture definition
  for (int siteIdx = 0; siteIdx < NumSites; siteIdx++) {
      for(int pinIdx = NumPins - 1; pinIdx >= 0; pinIdx --) {
	  int chan = ChanNum[siteIdx + pinIdx*NumSites];
    int MuxChOfs = (MuxMode == 1) ? 0 : 1;
    unsigned short pat_gen_idx = PGIDX_FROM_TCH(chan);
    unsigned short pec_idx = PEC_IDX_FROM_CHAN(chan); // i.e. board idx

    for(int MuxChIdx = (MuxMode - 1); MuxChIdx >= 0; MuxChIdx--) {
      int ochan;
      switch(MuxMode) {
       case 1:    // Non-mux mode
	 // Always use the first available PMDP resource.  PmdpCode is the # that
	 // goes in the PMDP register for chan.
	 PmdpCode[chan + MuxChOfs] = NumChanPerPg[pat_gen_idx];
	 // Capchannel is a # 0..31 that represents a position in the sersel registers
	 // (0..15 for Capsersel_0, 16..31 for Capsersel_512).  It is derived from the
	 // PatGen used by chan, chan's position in the patgen, and whether chan is 
	 // > or < 512.  CpaChannel is the number than goes in the CapDatSel register
	 // for the Pin that chan is derived from.
	 CapChannel[chan + MuxChOfs] = CurrChanOnBd[pec_idx];
	 break;
       case 2:    // 2x mux mode
	 // Pmdp resources are used in pairs.  The mux chan goes to the even numbered slot,
	 // the slave chan goes to the odd.  PmdpCode is the # that goes in the PMDP 
	 // register for chan.
	 ochan = chan + MuxChOfs;
	 PmdpCode[ochan] = NumChanPerPg[pat_gen_idx] + MuxChOfs;
	 // Capchannel is a # 0..31 that represents a position in the sersel registers
	 // (0..15 for Capsersel_0, 16..31 for Capsersel_512).  It is derived from the
	 // PatGen used by chan, chan's position in the patgen, and whether chan is 
	 // > or < 512.  CpaChannel is the number than goes in the CapDatSel register
	 // for the Pin that chan is derived from.
	 CapChannel[ochan] = CurrChanOnBd[pec_idx] + MuxChOfs;
	 break;
       case 4:    // 4x mux mode
	 // NOTE: 4x mux mode is supported only on HS cards and FX2ChannelMapper is 
	 // required only for cards operating in 32 channel mode.  This code can be
	 // evaluated and enabled when 32 channel HS is implemented.

	 // Pmdp resources are used in groups of 4.  The mux chan is channel 2 of a group of 4.
	 // ochan = chan + MuxChOfs;
 // PmdpCode[ochan] = NumChanPerPg[pat_gen_idx] + MuxChOfs + 2;
 // Capchannel is a # 0..31 that represents a position in the sersel registers
	 // (0..15 for Capsersel_0, 16..31 for Capsersel_512).  It is derived from the
	 // PatGen used by chan, chan's position in the patgen, and whether chan is 
	 // > or < 512.  CpaChannel is the number than goes in the CapDatSel register
	 // for the Pin that chan is derived from.
	   // CapChannel[ochan] = CurrChanOnBd[pec_idx] + MuxChOfs;
	 break;
      }
      MuxChOfs--;
    }
    if(CurrChanOnBd[pec_idx] >= 16) {
      Bit32ModeReqMask |= (1 << pec_idx);
    }
    NumChanPerPg[pat_gen_idx] += MuxMode;
    CurrChanOnBd[pec_idx] += MuxMode;
      }
  }
}

FxWaveform FxWaveform::NIL;
// CapPerBoardSetup initialization
CapPerBoardSetup::CapPerBoardSetup(void) :
  SerSel_0(0), 
  SerSel_512(0), 
  NumDatSel(0), 
  BdUsed(false), 
  DataShifted(false), 
  CapBitUsed0(0), 
  CapBitUsed512(0)
{
  int idx;

  for(idx = 0; idx < CH_NUM_FX2_CHAN_PER_PEC; ++idx) {
    DatSel[idx] = 0;
  }

  for(idx = 0; idx < CH_NUM_SITES + 1; ++idx) {
    SiteChMask[idx] = 0;
    SiteLsbOfs[idx] = 0;
  }

  for(idx = 0; idx < ENH_MAX_SITES_PER_BD + 1; ++idx) {
    SiteList[idx] = 0;
  }
  SiteListSz = 0;
}

CapPerBoardSetup::~CapPerBoardSetup()
{
  // Nothing to do here
}

// Since we cannot turn off capture bits on FX1 but only route them to enabled or disabled
// Regcap input bits, we need to modify the CapPerBoardSetup DatSel array so that unused
// bits in the array will point to a disabled bit on the input bus to ensure we don't
// capture data that is in intended for another bit.
void CapPerBoardSetup::FixupDatSel(void)
{
  // If all 16 capture bits are defined, we don't need to do anything
  if(0xffffffff == SerSel_0) {
    return;
  }
  // We need the index of any unused sersel bit
  int idx;
  for(idx = 0; idx < CH_NUM_CHAN_PER_PEC; ++idx) {
    if(0 == (SerSel_0 & (0x3 << (idx * 2)))) {
      break;
    }
  }
    // We will use UnusedChan to stuff the DatSel array unused bit positions
    int UnusedChan = idx;

  for(idx = 0; idx < CH_NUM_CHAN_PER_PEC; ++idx) {
    if(0 == (CapBitUsed0 & (1 << idx))) {
      DatSel[idx] = UnusedChan;
    }
  }
}

const CapPerBoardSetup & EnhancedCaptureSetup::GetPerBdSetup(int idx)
{
  static CapPerBoardSetup zilch;
  return ((0 <= idx) && (CH_NUM_CARDS > idx)) ? BdSetup[idx] : zilch;
}

unsigned int * EnhancedCaptureSetup::GetSiteList(int idx)
{
  return ((CH_NUM_CARDS <= idx) ? NULL : BdSetup[idx].SiteList);
}


unsigned int * EnhancedCaptureSetup::GetSiteBdList(int idx)
{
  if((0 < idx) && (CH_NUM_SITES >= idx)) {
    return SiteBdList[idx];
  }
  return NULL;
}

static boolean AddUniqueToList(unsigned int * list, int * listsz, unsigned int uniqueval)
{
  boolean retval = false;  // Assumes unique value not added
  if(0 == *listsz) {
    // List is empty, let's put something on it
    *list = uniqueval;
    (*listsz)++;
    retval = true;  // A new value was added
  }
  else {
    int idx;
    for(idx = 0; idx < *listsz; ++idx) {
      if(*(list + idx) == uniqueval) break;
    }
    if(idx == *listsz) {
      // uniqueval is not on list yet
      *(list + idx) = uniqueval;
      (*listsz)++;
      retval = true;  // A new value was added
    }
  }
  return retval;
}

static int IndexOfSite(int site, CapPerBoardSetup & bdsetup) {
  int bdsiteidx;
  // Find the site in the BdSetup SiteList for this board
  for(bdsiteidx = 0; bdsiteidx < ENH_MAX_SITES_PER_BD; ++bdsiteidx) {
    if(site == bdsetup.SiteList[bdsiteidx]) {
      break;
    }
  }
  // Did we find it?
  if(ENH_MAX_SITES_PER_BD == bdsiteidx) {
    // No, we didn't find it
    return -1;
  }
  // Yes, we did find it
  return bdsiteidx;
}

boolean EnhancedCaptureSetup::SitePerBoardSetup(const EV_Pgid& pins, unsigned int capsize)
{
  const int MuxMode       = 1;
  boolean   retstatus     = true;
  int       NumPins       = pins.NumPins();
  int       numcapboards  = 0;
  int       TotalCapSize  = capsize * ((NumPins > CH_NUM_CHAN_PER_PEC) ? 2 : 1);

  MsdChannelIterator pinIter (pins, MSD_LOADED_SITES);
  int newsite = -1;
  int bdnum = -1;

  Fx2ChannelMapper cmap;
  cmap.Init(pins, MuxMode);
  Is32PinCaptureMode = cmap.Bit32ModeRequired();

  int datselidx[CH_NUM_CARDS];
  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    datselidx[idx] = NumPins - 1;
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
  }

  for(int chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    bdnum =  PEC_IDX_FROM_CHAN(chan);
    newsite = pinIter.Site();

    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum));
      isfx2chk[bdnum] = true;
    }

    //    if(oldsite != newsite) {
    if(AddUniqueToList(SiteBdList[newsite], &(SiteNumBds[newsite]), bdnum)) {
      BdSetup[bdnum].BdUsed = true;
      BdSetup[bdnum].SiteLsbOfs[newsite] = 0;
      CapMemBase[bdnum] = TotalCapSize * numcapboards;
      CapMemWordSz[bdnum] = (NumPins > CH_NUM_CHAN_PER_PEC) ? 2 : 1;
      ++numcapboards;
    }
    if(true == isfx2pec[bdnum]) {
      int AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);

      if(16 <= AfterPmdpChan) {
	  BdSetup[bdnum].SerSel_512 |= (0x3 << (2 * (AfterPmdpChan - 16)));
      } 
      else {
	BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * AfterPmdpChan));
      }

      BdSetup[bdnum].DatSel[datselidx[bdnum]] = AfterPmdpChan;

      if(16 <= datselidx[bdnum]) {
	BdSetup[bdnum].CapBitUsed512 |= (1 << (datselidx[bdnum] - 16));
      }
      else {
	BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[bdnum]);
      }

      datselidx[bdnum]--;

      BdSetup[bdnum].SiteChMask[newsite] |= (1 << CHIDX_FROM_TCH(chan));
    }
    else {
      BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * CHIDX_FROM_TCH(chan)));
      
      BdSetup[bdnum].DatSel[datselidx[bdnum]] = CHIDX_FROM_TCH(chan);

      BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[bdnum]);

      datselidx[bdnum]--;

      BdSetup[bdnum].SiteChMask[newsite] |= (1 << CHIDX_FROM_TCH(chan));
    }
  }
  
  return retstatus;
}

// Use this SierPerBoardSetSetup function when one or more boards require 32-bit mode.
// All boards are set in 32-bit mode and the setup will handle siites of any width up
// to 32 pins
boolean EnhancedCaptureSetup::SitePerBoardSetSetup32PinMode(const EV_Pgid& pins, Fx2ChannelMapper & cmap)
{
  const boolean SetupStatusOK = true;
  int NumPins = pins.NumPins();

  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
  }

  // Return if more than 16 pins per site and not all PECs are FX2
  if(16 < NumPins) {
    EV_Pgid tmp_pgid = Caller.GetBaseBoards(pins);
    MsdPinIterator boards(tmp_pgid);
    for (boards.Start(); !boards.Done(); boards.Next()) {
      if(!IsFx2Board(boards.Pin().GetTCNum()) && !IsHSBoard(boards.Pin().GetTCNum()))  {
	return !SetupStatusOK;
      }
    }
  }

  boolean retstatus  = true;

  MsdChannelIterator pinIter (pins, MSD_LOADED_SITES);
  int site = -1;
  int bdnum = -1;
  int datselidx[CH_NUM_SITES+1];
  for(int idx = 0; idx < (CH_NUM_SITES+1); ++idx) {
    datselidx[idx] = NumPins - 1;
  }

  int bdidx = 0;
  for(int chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    site = pinIter.Site();
    bdnum = PEC_IDX_FROM_CHAN(chan);
    BdSetup[bdnum].BdUsed = true;

    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum));
      isfx2chk[bdnum] = true;
    }

    if(AddUniqueToList(BdList, &NumBds, bdnum)) {
      // A unique board # was added
      SiteBdList[site][SiteNumBds[site]] = bdidx; 
      ++SiteNumBds[site];
      ++bdidx;
    }

    if(true == isfx2pec[bdnum]) {
      int AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);

      if(16 <= AfterPmdpChan) {
	  BdSetup[bdnum].SerSel_512 |= (0x3 << (2 * (AfterPmdpChan -16)));
      } 
      else {
	BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * AfterPmdpChan));
      }

      BdSetup[bdnum].DatSel[datselidx[site]] = AfterPmdpChan;

      if(16 <= datselidx[site]) {
	BdSetup[bdnum].CapBitUsed512 |= (1 << (datselidx[site] - 16));
      }
      else {
	BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);
      }

      datselidx[site]--;
    }
    else {
      BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * CHIDX_FROM_TCH(chan)));
      
      BdSetup[bdnum].DatSel[datselidx[site]] = CHIDX_FROM_TCH(chan);

      BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);

      datselidx[site]--;
    }
  }

  return SetupStatusOK;
}

// Use this SierPerBoardSetSetup function when in 16-bit mode and the site width is > 16.
// There is an additional restriction that is checked in this function, each card may
// contain either upper 16 pins or lower 16 pins, but not both.
boolean EnhancedCaptureSetup::SitePerBoardSetSetup16Bit32Pin(const EV_Pgid& pins, Fx2ChannelMapper & cmap)
{
  const boolean SetupStatusOK = true;
  int NumPins = pins.NumPins();

  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  boolean isupperpinset[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
    isupperpinset[idx] = false;
  }

  boolean retstatus  = true;

  MsdChannelIterator pinIter (pins, MSD_LOADED_SITES);
  int site = -1;
  int bdnum = -1;
  int datselidx[CH_NUM_SITES+1];
  for(int idx = 0; idx < (CH_NUM_SITES+1); ++idx) {
    datselidx[idx] = NumPins - 1;
  }

  int bdidx = 0;
  for(int chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    site = pinIter.Site();
    bdnum = PEC_IDX_FROM_CHAN(chan);
    BdSetup[bdnum].BdUsed = true;

    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum));
      isfx2chk[bdnum] = true;
    }

    // Verify that each card in the capture contains either pins from the lower data word or the upper
    // data word, but not both.
    if(true == isupperpinset[bdnum]) {
      // Verify that each pin flag (upper or lower) is same as the first one set
      if(BdSetup[bdnum].DataShifted != (datselidx[site] >= 16)) {
	return !SetupStatusOK;
      }
    }
    else {
      // Set the flag true if board is used for upper pins, false if lower
      BdSetup[bdnum].DataShifted = (datselidx[site] >= 16);
      isupperpinset[bdnum] = true;
    }
    

    if(AddUniqueToList(BdList, &NumBds, bdnum)) {
      // A unique board # was added
      SiteBdList[site][SiteNumBds[site]] = bdidx; 
      ++SiteNumBds[site];
      ++bdidx;
    }

    if(true == isfx2pec[bdnum]) {
      int AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);

      if(16 <= AfterPmdpChan) {
	  BdSetup[bdnum].SerSel_512 |= (0x3 << (2 * (AfterPmdpChan - 16)));
      } 
      else {
	BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * AfterPmdpChan));
      }

      if(16 <= datselidx[site]) {
	BdSetup[bdnum].DatSel[datselidx[site] - 16] = AfterPmdpChan;
      }
      else {
	BdSetup[bdnum].DatSel[datselidx[site]] = AfterPmdpChan;
      }

      if(16 <= datselidx[site]) {
	BdSetup[bdnum].CapBitUsed0 |= (1 << (datselidx[site] - 16));
      }
      else {
	BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);
      }

      datselidx[site]--;
    }
    else {
      BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * CHIDX_FROM_TCH(chan)));
      
      BdSetup[bdnum].DatSel[datselidx[site]] = CHIDX_FROM_TCH(chan);

      BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);

      datselidx[site]--;
    }
  }

  return SetupStatusOK;
}

// Use this SierPerBoardSetSetup function when in 16-bit mode and the site width is <= 16.  
boolean EnhancedCaptureSetup::SitePerBoardSetSetup16Bit16Pin(const EV_Pgid& pins, Fx2ChannelMapper & cmap)
{
  const boolean SetupStatusOK = true;
  int NumPins = pins.NumPins();

  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
  }

  MsdChannelIterator pinIter (pins, MSD_LOADED_SITES);
  int site = -1;
  int bdnum = -1;
  int datselidx[CH_NUM_SITES+1];
  for(int idx = 0; idx < (CH_NUM_SITES+1); ++idx) {
    datselidx[idx] = NumPins - 1;
  }

  int bdidx = 0;
  for(int chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    site = pinIter.Site();
    bdnum = PEC_IDX_FROM_CHAN(chan);
    BdSetup[bdnum].BdUsed = true;

    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum));
      isfx2chk[bdnum] = true;
    }

    if(AddUniqueToList(BdList, &NumBds, bdnum)) {
      // A unique board # was added
      SiteBdList[site][SiteNumBds[site]] = bdidx; 
      ++SiteNumBds[site];
      ++bdidx;
    }

    if(true == isfx2pec[bdnum]) {
      int AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);

      if(16 <= AfterPmdpChan) {
	  BdSetup[bdnum].SerSel_512 |= (0x3 << (2 * (AfterPmdpChan - 16)));
      } 
      else {
	BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * AfterPmdpChan));
      }

      BdSetup[bdnum].DatSel[datselidx[site]] = AfterPmdpChan;

      if(16 <= datselidx[site]) {
	BdSetup[bdnum].CapBitUsed512 |= (1 << (datselidx[site] - 16));
      }
      else {
	BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);
      }

      datselidx[site]--;
    }
    else {
      BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * CHIDX_FROM_TCH(chan)));
      
      BdSetup[bdnum].DatSel[datselidx[site]] = CHIDX_FROM_TCH(chan);

      BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx[site]);

      datselidx[site]--;
    }
  }

  return SetupStatusOK;
}



// In this setup mode we have a site spread across multiple boards, or 
// multiple sites each spread across their own set of unique boards.
// There are 3 scenarios under which this mode may be used>
// 1. The number of pins per site is <= 16.  In this scenario FX1 and FX2
//    cards may be mixed with no restrictions.
// 2. The number of pins is > 16 and no card is required to be in 32 pin mode.
//    Again, in this scenario FX1 and FX2 cards may be mixed freely.
//    NOTE: In this scenario, each card taht participates in the capture must
//    have only pins that are <= 16 OR > 16.  It may not have both.
// 3. The number  of pins is irrelevent but at least one card requires 
//    32 pin mode.  In this scenario all cards must be FX2 cards and all cards
//    Will be in 32 pin mode.
// 
//
// Below are illustrations of how pins will be assigned positions in capture
// memory for each of the above scenarios, so that each pin is in its natural 
// bit position on its pin card.  If the data from all cards for a capture is 
// OR'ed you will get the full data for that card.  
//
// Scenario 1 - 16 pins per site, one site shown
//   |xxx           xx| PEC0
//   |     xx    xx   | PEC1
//   |   xx   xxx     | PEC2
//
// Scenario 2 = 32 pins per site with no 32 pin mode requirement
//         MSB Cards                LSB Cards
//   |     *****    **| PEC0  |***    ***      | PEC1
//   |*****     ****  | PEC2  |   ***    ******| PEC3
//
// The readbacks froom  the LSB cards are or'ed and this value is
// assigned to the user read value.  MSB card values are or'ed and
// shifted up 16 bits (fro 32 bit readback) and or'ed into the user
// read value.
//
// Scenario 3 - All cards in 32 pin mode (dut width is irrelevent)
//   |xx    xx    xx    xx    xx    xx| PEC0
//   |  xxxx        xxxx              | PEC1
//   |        xxxx        xxxx  xxxx  | PEC2
boolean EnhancedCaptureSetup::SitePerBoardSetSetup(const EV_Pgid& pins, unsigned int capsize)
{
  // Before we start the setup there are some things to verify first. The
  // # of pins must be 32 or less, and if any card requires 32 bit mode then
  // all cards must be FX2 cards.  Finally, if the capture is > 16 bits and
  // it is a 16-bit mode capture, then each card amy contain bits from the
  // upper 16 or lower 16, but not both.  This las will be checked in a 
  // subsequnt function call.

  const boolean SetupStatusOK = true;
  const int     MuxMode       = 1;

  // Are we < 32 pins per site?
  int NumPins = pins.NumPins();
  // Return if more than 32 pins per site
  if(32 < NumPins) {
    CapSetupMode = C_NO_SETUP;
    return !SetupStatusOK;
  }

  // Check to see if 32-bit mode is required
  Fx2ChannelMapper cmap;
  cmap.Init(pins, MuxMode);
  Is32PinCaptureMode = cmap.Bit32ModeRequired();
  if(true == cmap.Bit32ModeRequired()) {
    if(true == SitePerBoardSetSetup32PinMode(pins, cmap)) {
      CapSetupMode = C_SITE_PER_BD_SET_SETUP_32B;
      return SetupStatusOK;
    }
    else {
      CapSetupMode = C_NO_SETUP;
      return !SetupStatusOK;
    }
  }

  // If we get here then no card requires 32 bit mode.  Check to see if NumPins 
  // is > 16 and determine which setup to call based on that.
  if(16 < NumPins) {
    if(true == SitePerBoardSetSetup16Bit32Pin(pins, cmap)) {
      CapSetupMode = C_SITE_PER_BD_SET_SETUP_16B32P;
      return SetupStatusOK;
    }
    else {
      CapSetupMode = C_NO_SETUP;
      return !SetupStatusOK;
    }
  }

  // If we get here then we are 16 bit mode and <= 16 pins per site
  if(true == SitePerBoardSetSetup16Bit16Pin(pins, cmap)) {
    CapSetupMode = C_SITE_PER_BD_SET_SETUP_16B16P;
    return SetupStatusOK;
  }
  else {
    CapSetupMode = C_NO_SETUP;
    return !SetupStatusOK;
  }
}

boolean EnhancedCaptureSetup::MultiSitePerBoardSetup(const EV_Pgid& pins, unsigned int capsize)
{
  const int MuxMode  = 1;
  boolean  retstatus = true;
  MsdChannelIterator pinIter (pins, MSD_LOADED_SITES);
  int      NumPins   = pins.NumPins();


  Fx2ChannelMapper cmap;
  cmap.Init(pins, MuxMode);
  Is32PinCaptureMode = cmap.Bit32ModeRequired();

  int chan;
  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
  }
  
  for(chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    int bdnum = PEC_IDX_FROM_CHAN(chan);
    BdSetup[bdnum].BdUsed = true;

    AddUniqueToList(BdSetup[bdnum].SiteList, &(BdSetup[bdnum].SiteListSz), pinIter.Site());
    // Only a maximum of 4 sites is supported
    if(4 < BdSetup[bdnum].SiteListSz) {
      return false;
    }
    SiteBdLoc[pinIter.Site()] = bdnum;
  }

  int SiteBitOffset[CH_NUM_CARDS];
  memset(SiteBitOffset, (char)0, (sizeof(int) * CH_NUM_CARDS));

  // Now check to make sure the number of sites on each board is legal.  Legal #s are:
  // 0, 1, 2, or 4.  3 and > 4 are not supported at this time.
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    int numsites = BdSetup[idx].SiteListSz;
    if((numsites != 0) && (numsites != 1) && (numsites != 2) && (numsites != 4)) {
      retstatus = false;
      break;
    }
    // If this board has any sites, determine the capture width and the offset
    // of each site in the capture memory
    if(0 < numsites) {
      int CapBits = ((numsites * NumPins) > 16) ? 32 : 16;
      SiteBitOffset[idx] = CapBits / numsites;
    }
  }

  // Now that we know how many sites are present on each board we can begin to assign capture channels to
  // the channels of each site and create the masks and shift values needed to extract the data for
  // individual sites.
  // First, we will need the # of pins on each site.
  int numpins = pins.NumPins();
  unsigned int lsitelist[CH_NUM_SITES]; // Keep track of sites encountered so once per site actions can be performed
  int lsize = 0;                        // Track the # entries in lsitelist

  int SiteChanIdx[CH_NUM_SITES+1];
  memset(SiteChanIdx, (char)0, ((CH_NUM_SITES+1) * sizeof(int)));
  int site = -1;
  for(chan = pinIter.Start(); !pinIter.Done(); chan = pinIter.Next()) {
    int bdnum = PEC_IDX_FROM_CHAN(chan);
    site = pinIter.Site();
    int siteidx = IndexOfSite(site, BdSetup[bdnum]);

    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum));
      isfx2chk[bdnum] = true;
    }

    // Have we seen this site before?
    if(AddUniqueToList(lsitelist, &lsize, site)) {
      BdSetup[bdnum].SiteLsbOfs[site] = SiteBitOffset[bdnum] * siteidx;
      SiteChanIdx[site] = (numpins - 1);
    }

    if(true == isfx2pec[bdnum]) {
      int AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);

      if(16 <= AfterPmdpChan) {
	  BdSetup[bdnum].SerSel_512 |= (0x3 << (2 * (AfterPmdpChan - 16)));
      } 
      else {
	BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * AfterPmdpChan));
      }

      int datselidx = BdSetup[bdnum].SiteLsbOfs[site] + SiteChanIdx[site];
      BdSetup[bdnum].DatSel[datselidx] = AfterPmdpChan;

      if(datselidx < 16) {
	BdSetup[bdnum].CapBitUsed0 |= (1 << datselidx);
      }
      else {
	BdSetup[bdnum].CapBitUsed512 |= (1 << (datselidx - 16));
      }
      BdSetup[bdnum].SiteChMask[site] |= (1 << (BdSetup[bdnum].SiteLsbOfs[site] + SiteChanIdx[site]--));
    }
    else {
      BdSetup[bdnum].SerSel_0 |= (0x3 << (2 * (BdSetup[bdnum].SiteLsbOfs[site] + SiteChanIdx[site])));
      
      
      int datselidx = BdSetup[bdnum].SiteLsbOfs[site] + SiteChanIdx[site];
      BdSetup[bdnum].DatSel[datselidx] = CHIDX_FROM_TCH(chan);
      
      BdSetup[bdnum].CapBitUsed512 |= (1 << (datselidx - 16));
      
      BdSetup[bdnum].SiteChMask[site] |= (1 << (BdSetup[bdnum].SiteLsbOfs[site] + SiteChanIdx[site]--));
    }
  }

  return retstatus;
}

// EnhancedCaptureSetup implementation
EnhancedCaptureSetup::EnhancedCaptureSetup(const FxWaveformMemory & caller, 
					   const FxWaveform * wave,
					   const EV_Pgid& pins, 
					   const int MuxMode, 
					   const unsigned int capsize) :
  Wave(wave), CapSetupMode(C_NO_SETUP), NumSites(0), DefStatus(MSD_ERROR), Caller(caller), NumBds(0)
{
  int idx;

  // First, determine if Enhanced capture is supported by the baseline of this tester
  // (PECFX board baseline 3 or greater is required)
  // If no PECFX boards are installed then EnhancedCaptureSetupOk returns true.
  if(false == EnhancedCaptureSetupOk()) return;  // Insuffient baseline, return with DefStatus still false

  // Next verify that all boards are either FX2 or FXHS.  If not, we can't do an enhanced capture.
  // This restriction is incorrect and needs to be fixed. See SPR131969.
  MsdChannelIterator iterator (pins, MSD_LOADED_SITES);
  boolean IsBdChecked[CH_NUM_CARDS];
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    IsBdChecked[idx] = false;
  }
  for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
    int bidx = PEC_IDX_FROM_CHAN(chan);
    int bdchan = PEC_BASE_FROM_CHAN(chan);
    if(false == IsBdChecked[bidx]) {
      if((false == IsFx2Board(bdchan)) && (false == IsHSBoard(bdchan))) {
	// Not an FX2 compatible card, return with DefStatus still false
	return;
      }
      IsBdChecked[bidx] = true;
    }
  }

  //Init the rest of the variables
  for(idx = 0; idx < CH_NUM_SITES + 1; ++idx) {
    SiteNumBds[idx] = 0;
    SiteBdLoc[idx] = -1;
    for(int idx2 = 0; idx2 < CH_NUM_CARDS; ++idx2) {
      SiteBdList[idx][idx2] = 0;
    }
  }

  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    CapMemBase[idx]   = 0;
    CapMemWordSz[idx] = 0;
    BdList[idx]       = 0;
  }

  // Determine the serial/parallel capture mode.  We will exclude all serial modes as these
  // always occur in natural order and don't need enhancements to their efficiency
  unsigned short mode = wave->GetMode() & FXWAVE_DATATYPE;
  if (0 == (mode & FXWAVE_PARALLEL) || wave->GetWidth() == 1) {
    return;
  }

  // Now, begin to determine the most efficient capture mode for this capture.
  // If this is a 4x mux capture, we will use the originally defined capture method
  if(4 ==  MuxMode) {
    return;
  }

  // If this is a 2x mux capture, our only option is to do bit twizzling to unscramble the mux'ed pins.
  if(2 == MuxMode) {
    // john, not implemented yet, uncomment when bit twizzling is coded for 32 channel mode
    // CapSetupMode = C_BIT_TWIZZLE_SETUP;
    return;
  }

#define C_UNINITIALIZED (-1)

  int NumPins = pins.NumPins();
  boolean IsOneSitePerBoard = true;
  boolean IsOneBoardPerSite = true;
  int SitePerBoard[CH_NUM_CARDS];
  int BoardPerSite[CH_NUM_SITES+1];

  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    SitePerBoard[idx] = C_UNINITIALIZED;
  }

  for(idx = 0; idx < CH_NUM_SITES + 1; ++idx) {
    BoardPerSite[idx] = C_UNINITIALIZED;
  }

  for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
    int bidx = PEC_IDX_FROM_CHAN(chan);
    int site = iterator.Site();

    if(C_UNINITIALIZED == SitePerBoard[bidx]) {
      SitePerBoard[bidx] = site;
    }
    else if(SitePerBoard[bidx] != site) {
      IsOneSitePerBoard = false;
    }

    if(C_UNINITIALIZED == BoardPerSite[site]) {
      BoardPerSite[site] = bidx;
    }
    else if(BoardPerSite[site] != bidx) {
      IsOneBoardPerSite = false;
    }
  }

  // With what we know now, we can decide on any of the first three capture options
  if((true == IsOneSitePerBoard) && (true == IsOneBoardPerSite)) {
    if(true == SitePerBoardSetup(pins, capsize)) {
      CapSetupMode = C_SITE_PER_BD_SETUP;
      DefStatus = MSD_OK;
    }
  }
  else if((true == IsOneSitePerBoard) && (false == IsOneBoardPerSite)) {
    if(true == SitePerBoardSetSetup(pins, capsize)) {
      // CapSetupMode is set inside the call to SitePerBoardSetSetup(...)
      DefStatus = MSD_OK;
    }
  }
  else if((false == IsOneSitePerBoard) && (true == IsOneBoardPerSite)) {
    if(true == MultiSitePerBoardSetup(pins, capsize)) {
      CapSetupMode = C_MULTI_SITE_PER_BD_SETUP;
      DefStatus = MSD_OK;
    }
  }

  if(C_NO_SETUP == CapSetupMode) {
    DefStatus = MSD_ERROR;
    // We weren't able to determine a capture mode.  No setup will be done here.  Capture will
    // proceed according to the original method.
  }
  if(MSD_OK == DefStatus) {
    // We're about to return with a valid capture def, but there is one thing left to do.
    // There is a problem with the FX1 regcap in that unused capture bits (in capdatsel)
    // must be directed to a disabled bit (or bits) in the capsersel register in order to
    // keep these bits from capturing unintended data.
    for(int bidx = 0; bidx < CH_NUM_CARDS; ++bidx) {
      if(true == BdSetup[bidx].BdUsed) {
	// Only on FX1 boards
	if((false == IsFx2Board(bidx * CH_NUM_CHAN_PER_PEC)) && (false == IsHSBoard(bidx * CH_NUM_CHAN_PER_PEC))) {
	  BdSetup[bidx].FixupDatSel();
	}
      }
    }

  }
}

EnhancedCaptureSetup::~EnhancedCaptureSetup()
{
  // Nothing to do here
}

// Implementation of Mux Mode bit steering code
FxMuxCaptureDef::FxMuxCaptureDef(void) 
{
  IsParallel        = false;
  NumberOfBoards    = 0;
  ListOfPins        = MSDCreatePgid();
  MuxMode           = 1;
  CaptureSize       = 0;
  NumberOfChannels  = 0;
  CaptureWidth      = 0;
  SrcElementSz      = 0;
  DstElementSz      = 0;
  CD_Array          = NULL;
  UD_Array          = NULL;
  PerPinInfo        = NULL;
  DstSize           = 0;
  DstSize32         = 0;
}

FxMuxCaptureDef::~FxMuxCaptureDef(void)
{
  if (CD_Array) {
    delete [] CD_Array;
    CD_Array = NULL;
  }
  if (PerPinInfo) {
    delete [] PerPinInfo;
    PerPinInfo = NULL;
  }
  if (IS_PGID (((int)ListOfPins))) {
    MSDDeallocatePgid(ListOfPins);
    ListOfPins = EV_Pgid::NIL;
  }
}

static void GetDstMaskAndElemOffsetParallel16(int bit, int muxmode, int elemsz, unsigned short & mask, int & offset)
{
  int bitdec = 16 * muxmode;
  int ofs    = 0;

  while(bit >= bitdec) {
    bit -= bitdec;
    ofs++;
  }
  mask = 1 << bit / muxmode;
  offset = ofs + ((bit % muxmode) * (elemsz / muxmode));
}

static void GetDstMaskAndElemOffsetParallel32(int bit, int muxmode, int elemsz, unsigned int & mask, int & offset)
{
  int bitdec = 32 * muxmode;
  int ofs    = 0;

  while(bit >= bitdec) {
    bit -= bitdec;
    ofs++;
  }
  mask = 1 << bit / muxmode;
  offset = ofs + ((bit % muxmode) * ((elemsz * 2) / muxmode));
}

static boolean IsValidChannelForMuxMode(int mode, int channel)
{
  switch(mode)
    {
    case 1:
      // Any channel is valid in by 1 (no mux) mode
      return true;
      break;
    case 2:
      // Only even channels valid in by 2 mux mode
      return (channel % 2) == 0;
      break;
    case 4:
      // Only 3rd channel of group of 4 valid in by 4 mux mode
      return (channel % 4) == 2;
      break;
    }
  return false;
}

// Expects EV_Pgid & boards to contain only board base channels
// e.g. channel #s less than 512
static int GetCaptureMemoryOffset(int chan, EV_Pgid & boards, int cap_depth)
{
  int base_chan = PEC_BASE_CHAN(chan);  // Equivalent chan in range of 0..511
  int offset = 0;
  MsdPinSiteIterator i(boards, MSD_LOADED_SITES);

 for (i.Start(); !i.Done(); i.Next()) {
   if((base_chan - (base_chan % 16)) == i.Pin().GetTCNum()) {
     return offset;
   }
   offset += cap_depth;
 }
 // Should never get here but...
 return -1;
}

MSD_STATUS FxMuxCaptureDef::Init(const FxWaveformMemory & caller, 
				 const EV_Pgid& pins, 
				 const unsigned int length, 
				 int muxmode)  // Init for parallel
{
  MsdChannelIterator iterator (pins, MSD_LOADED_SITES);
  int chan;

  // In 4 way mux mode only HS boards are allowed.  This is checked here
  if(4 == muxmode) {
    boolean    NonHSBoardFound = false;
    unsigned32 IsHSChecked     = 0;

    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if(0  == (IsHSChecked & (1 << PEC_IDX_FROM_CHAN(chan)))) {
	if(true ==  !IsHSBoard(PEC_BASE_FROM_CHAN(chan))) {
	  NonHSBoardFound = true;
	}
	IsHSChecked |= (1 << PEC_IDX_FROM_CHAN(chan));
      }
    }
    // Any non-HS cards mean we can't proceed with Capture
    if(true == NonHSBoardFound) {
        char hwErrorMsg[256];
        ev_CreateInvalidHWError(pins, hwErrorMsg);
        EV_String errorStr;
        errorStr.sprintf ("DSP Capture in 4X mux mode is only supported on HS Digital.\n");
        errorStr += "Please see below for additional information.\n";
        errorStr += "  Pin                          Site   Channel   FX Digital\n";
        errorStr += "----------------------------------------------------------\n";
        errorStr += hwErrorMsg;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
      return MSD_UNSUPPORTED_HW;
    }
  }

  IsParallel = true;
  // Number of pins specified by user
  int NumberOfPins = pins.NumPins();
  int TotalPins    = NumberOfPins * muxmode;

  EV_Pgid tmp_pgid = caller.GetBaseBoards(pins, true);   // call the base boards of loaded sites
  NumberOfBoards = tmp_pgid.NumPins();
  CaptureWidth = NumberOfPins;

  ev_SiteInfo sites( MSDGetSiteInfo(MSD_LOADED_SITES));
  int NumSites = sites.NumberOfSites();

  int idx = 0;
  MsdPinIterator boards(tmp_pgid);
  for (boards.Start(); !boards.Done(); boards.Next()) {
    ListOfBoards[idx] = ((boards.Pin().GetTCNum()) / 16);  // Use the board # here
    ++idx;
  }

  ListOfPins.Clear();
  MuxMode = muxmode;

  Fx2ChannelMapper cmap;
  cmap.Init(pins, MuxMode);
  Is32PinCaptureMode = cmap.Bit32ModeRequired();

  CaptureSize = (((length + 0x03) & 0xFFFFFFFC)/ MuxMode)*((Is32PinCaptureMode)? 2 : 1); // The size of 1 board's worth of capture, it's 16 bit wide 
  SrcElementSz = 1;
  // If more than 16 pins specified, it will take more than 1 16-bit destination array vector to store them
  DstElementSz = (((NumberOfPins - 1) / 16) + 1) * muxmode;
  // 16-bit read interface
  DstSize = length * (((NumberOfPins - 1) / 16) + 1);
  DstSize32    = length; // since capture is at most 32 bit wide right now

  CDSize = (((CaptureSize) + 8) * NumberOfBoards); // +8 accounts for possible regcap read boundary offsets

  PerPinInfo = new MuxPinDefInfo[NumberOfPins * MuxMode * NumSites];
  for(int i = 0; i < NumberOfPins * MuxMode * NumSites; i++) {
      PerPinInfo[i].Channel = (-1); // initialize all pins to null pin
  }
  int MuxPinDefIdx[CH_NUM_SITES];
  memset(MuxPinDefIdx, (char)0, sizeof(int) * CH_NUM_SITES);
  int CapMemOffset;
  NumberOfChannels = 0;

  CD_Array = new unsigned short[CDSize];  

  boolean isfx2pec[CH_NUM_CARDS];
  boolean isfx2chk[CH_NUM_CARDS];
  for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
    isfx2pec[idx] = false;
    isfx2chk[idx] = false;
  }

  for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
    // Cleanup and bail if invalid channel specified in user pinlist
    if(!IsValidChannelForMuxMode(MuxMode, chan)) {
      delete [] CD_Array;
      // delete [] UD_Array;
      delete [] PerPinInfo;
      CD_Array = NULL;
      // UD_Array = NULL;
      PerPinInfo = NULL;
      return MSD_BAD_PARAM;
    }

    int Site = iterator.Site() - 1;
    int bdnum = PEC_IDX_FROM_CHAN(chan);
    //Keep track of whether each pec has fx2 registers or not
    if(false == isfx2chk[bdnum]) {
      isfx2pec[bdnum] = IsFx2Board(PEC_BASE_FROM_IDX(bdnum)) || IsHSBoard(PEC_BASE_FROM_IDX(bdnum))  ;
      isfx2chk[bdnum] = true;
    }

    CapMemOffset = GetCaptureMemoryOffset(chan, tmp_pgid, CaptureSize);
    // If offset was not calculated (meaning there is a channel and board mismatch)
    // cleanup and bail
    if(-1 == CapMemOffset) {
      delete [] CD_Array;
      // delete [] UD_Array;
      delete [] PerPinInfo;
      CD_Array = NULL;
      // UD_Array = NULL;
      PerPinInfo = NULL;
      return MSD_ERROR;
    }

    // Iterate over all channels for the current mux mode
    int MuxChIdx;
    int MuxChOfs = (MuxMode == 1) ? 0 : 1;
    for(MuxChIdx = (MuxMode - 1); MuxChIdx >= 0; MuxChIdx--) {
      if((1 == MuxMode) || (2 == MuxMode)) {
	int CapChan = cmap.GetCaptureChannel(chan + MuxChOfs);
	PerPinInfo[NumberOfChannels].SrcElementOffset = 0;
	int ch1 = ((isfx2pec[bdnum]) ? CapChan : chan + MuxChOfs);
	PerPinInfo[NumberOfChannels].Channel = chan;
	PerPinInfo[NumberOfChannels].SrcMask = 1 << ((isfx2pec[bdnum]) ? CapChan : CHIDX_FROM_TCH(chan + MuxChOfs));
	PerPinInfo[NumberOfChannels].CapMemOffset = CapMemOffset;
	
	GetDstMaskAndElemOffsetParallel16(((TotalPins - 1) - MuxPinDefIdx[Site]), MuxMode, DstElementSz, PerPinInfo[NumberOfChannels].DstMask16, PerPinInfo[NumberOfChannels].DstElementOffset16);
	GetDstMaskAndElemOffsetParallel32(((TotalPins - 1) - MuxPinDefIdx[Site]), MuxMode, DstElementSz, PerPinInfo[NumberOfChannels].DstMask32, PerPinInfo[NumberOfChannels].DstElementOffset32);
	PerPinInfo[NumberOfChannels].DstSite = Site;
	ListOfPins +=  EVm_ChannelToPgid((isfx2pec[bdnum]) ? CapChan : chan + MuxChOfs);
	MuxChOfs--;      // This will go negative in by 4 mux mode
	MuxPinDefIdx[Site]++;
	NumberOfChannels++;
      }
      else {  // Only for 4x MuxMode
	PerPinInfo[NumberOfChannels].SrcElementOffset = 0;
	PerPinInfo[NumberOfChannels].Channel = chan;
	PerPinInfo[NumberOfChannels].SrcMask = 1 << (CHIDX_FROM_TCH(chan) + MuxChOfs);
	PerPinInfo[NumberOfChannels].CapMemOffset = CapMemOffset;
      //      GetMaskAndElemOffset((chan + MuxChOfs), PerPinInfo[MuxPinDefIdx].DstMask, PerPinInfo[MuxPinDefIdx].DstElementOffset);
	GetDstMaskAndElemOffsetParallel16(((TotalPins - 1) - MuxPinDefIdx[Site]), MuxMode, DstElementSz, PerPinInfo[NumberOfChannels].DstMask16, PerPinInfo[NumberOfChannels].DstElementOffset16);
	GetDstMaskAndElemOffsetParallel32(((TotalPins - 1) - MuxPinDefIdx[Site]), MuxMode, DstElementSz, PerPinInfo[NumberOfChannels].DstMask32, PerPinInfo[NumberOfChannels].DstElementOffset32);
	PerPinInfo[NumberOfChannels].DstSite = Site;
      ListOfPins +=  EVm_ChannelToPgid(chan + MuxChOfs);
      MuxChOfs--;      // This will go negative in by 4 mux mode
	MuxPinDefIdx[Site]++;
	NumberOfChannels++;      }
    }
  }

  return MSD_OK;
}

MSD_STATUS FxMuxCaptureDef::Init(const FxWaveformMemory & caller, 
				 const EV_Pgid& pins, 
				 const unsigned int length, 
				 const unsigned short width, 
				 const boolean msb, 
				 int muxmode)  // Init for serial
{
  if(1 == muxmode) {
    MuxMode = muxmode;
    return MSD_OK;
  }

  MsdChannelIterator iterator (pins, MSD_LOADED_SITES);
  int chan;

  // In 4 way mux mode only HS boards are allowed.  This is checked here
  if(4 == muxmode) {
    boolean    NonHSBoardFound = false;
    unsigned32 IsHSChecked     = 0;

    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if(0  == (IsHSChecked & (1 << PEC_IDX_FROM_CHAN(chan)))) {
	if(true ==  !IsHSBoard(PEC_BASE_FROM_CHAN(chan))) {
	  NonHSBoardFound = true;
	}
	IsHSChecked |= (1 << PEC_IDX_FROM_CHAN(chan));
      }
    }
    // Any non-HS cards mean we can't proceed with Capture
    if(true == NonHSBoardFound) {
        char hwErrorMsg[256];
        ev_CreateInvalidHWError(pins, hwErrorMsg);
        EV_String errorStr;
        errorStr.sprintf ("DSP Capture in 4X mux mode is only supported on HS Digital.\n");
        errorStr += "Please see below for additional information.\n";
        errorStr += "  Pin                          Site   Channel   FX Digital\n";
        errorStr += "----------------------------------------------------------\n";
        errorStr += hwErrorMsg;
        UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
      return MSD_UNSUPPORTED_HW;
    }
  }

  IsParallel = false;
  // Number of pins specified by user
  int NumberOfPins = pins.NumPins();
  int TotalPins    = NumberOfPins * muxmode;

  EV_Pgid tmp_pgid = caller.GetBaseBoards(pins, true);
  NumberOfBoards   = tmp_pgid.NumPins();
  CaptureWidth     = width;

  int idx = 0;
  MsdPinIterator boards(tmp_pgid);
  for (boards.Start(); !boards.Done(); boards.Next()) {
    ListOfBoards[idx] = ((boards.Pin().GetTCNum()) / 16);  // Use the board # here
    ++idx;
  }

  ListOfPins.Clear();
  MuxMode      = muxmode;
  SrcElementSz = ((width - 1) / 16) + 1;
  CaptureSize  = length * SrcElementSz;    // The size of 1 board's worth of capture 
  // If more than 16 pins specified, it will take more than 1 16-bit destination array vector to store them
  DstElementSz = SrcElementSz;
  // 16-bit read interface
  DstSize      = CaptureSize;


  CD_Array = new unsigned short[CDSize = ((CaptureSize + 8) * NumberOfBoards)];  // +8 accounts for possible regcap read boundary offsets
  // UD_Array = new unsigned short[UDSize = (CaptureSize * DstElementSz * MuxMode)];
  PerPinInfo = NULL;  // Unused in serial mode capture

  return MSD_OK;

}

// FxHistogramDef constructor for Parallel Mode Histogram Defs
FxHistogramDef::FxHistogramDef(const EV_Pgid pgid, 
			       unsigned int  conversions, 
			       unsigned int  numconverters, 
			       boolean       is2comp, 
			       short       * table, 
			       unsigned int  tsize
			       ) : Pgid(pgid), NumADCBits(0), NumConversions(conversions), NumConverters(numconverters), 
				   ParWords(1), Is2Comp(is2comp), IsParallel(true), WTSize(tsize), IsMsb(false),
				   IsInterleavedSerial(false)
{
  boolean IsMemReqOK = true;
  int idx;
  char errbuf[256];

  WeightTable = NULL;
  if(0 < WTSize) {
    WeightTable = new short[WTSize];
    for(idx = 0; idx < WTSize; ++idx) {
      WeightTable[idx] = table[idx];
    }
  }

  DefStatus = MSD_OK;
  InitArrays(true);

  // Verify the histogram setup.  Make sure the user has not specified any illegal conditions.
  NumPins = Pgid.NumPins();
  // Find the number of adc channels.  If weight table is not being used it is the number if pins in the pinlist.
  if(NULL == WeightTable) {
    NumADCBits = NumPins;
  }
  else {
    NumADCBits = 0;
    for(idx = 0; idx < WTSize; ++idx) {
      if(-1 != WeightTable[idx]) {
	NumADCBits++;
      }
    }
  }

  if(24 < NumADCBits) {
    DefStatus = MSD_BAD_PARAM;
    sprintf(errbuf, "Max ADC Bits = 24 but ADC Bits Defined%s= %d (FxHistogramDef::Define)", (NULL == WeightTable) ? " " : " in bit weight array ", NumADCBits);
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);;
    return;
  }
  if(6 > NumADCBits) {
    DefStatus = MSD_BAD_PARAM;
    sprintf(errbuf, "Min ADC Bits = 6 but ADC Bits Defined%s= %d (FxHistogramDef::Define)", (NULL == WeightTable) ? " " : " in bit weight array ", NumADCBits);
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);;
    return;
  }

  // Verify that the required regcap memory does not exceed the maximum available
  if(((1 << NumADCBits) * NumConverters) > MaxRegCapMem) {
    DefStatus = MSD_BAD_PARAM;
    sprintf(errbuf, "%d ADC bits * %d converters requires requires more than %d regcap memory", NumADCBits, NumConverters, MaxRegCapMem);
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);;
  }
  
  // Do we need to set ParWords?
  if(NULL != WeightTable) {
    // Verify that the weight table size is not greater than 4X the ADC bus size (NumPins)
    if(WTSize > (4 * NumPins)) {
      DefStatus = MSD_BAD_PARAM; 
      sprintf(errbuf, "Bit Weight Array Max size exceeded.  Max size allowable is 4 * <NumPins> or %d elements", (4 * NumPins));
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);;
      return;
    }
    // NumPins and WTSize are valid, we can set ParWords based on their values
    ParWords = (0 == (WTSize % NumPins)) ? (WTSize / NumPins) : ((WTSize - (WTSize % NumPins)) / NumPins) + 1;
  }

 MsdChannelIterator iterator (Pgid, MSD_ACTIVE_SITES);
  for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
    int card = PEC_IDX_FROM_CHAN(chan);
    int histsite = iterator.Site() - 1;  // .Site() returns user site 1..n
    // Only set the site for a card once
    if(-1 == PeCardSite[card]) {
      PeCardSite[card] = histsite;
    };
    if(histsite != PeCardSite[card]) {
      // ERROR - Only 1 site per card allowed
      DefStatus = MSD_BAD_PARAM;
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "More than 1 parallel site defined on a single PEC", NULL, __FILE__, __LINE__);
      return;
    }
    if(-1 == HistSiteCard[histsite]) {
      HistSiteCard[histsite] = card;
    }
    if(card != HistSiteCard[histsite]) {
      // Error - Only channels from one card for a site
      DefStatus = MSD_BAD_PARAM;
      UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "A histogram site may contain pins only from a single PEC", NULL, __FILE__, __LINE__);
      return;
    }
  }
}


// FxHistogramDef constructor for Serial Mode Histogram Defs
FxHistogramDef::FxHistogramDef(const EV_Pgid pgid, 
			       unsigned int numadcbits,
			       unsigned int conversions, 
			       unsigned int numconverters, 
			       boolean is2comp, 
			       boolean msb
			       ) : Pgid(pgid), NumADCBits(numadcbits), NumConversions(conversions), NumConverters(numconverters), 
				   ParWords(1), Is2Comp(is2comp), IsParallel(false), WTSize(-1), IsMsb(msb)
{
  char errbuf[256];
  boolean IsSerialOK = true;
  boolean IsMemReqOK = true;
  int failadc        = NumConverters;
  int failconv       = 0;
  WeightTable        = NULL;
  DefStatus          = MSD_OK;
  InitArrays(false);

  // Verify the histogram setup.  Make sure the user has not specified any illegal conditions.
  NumPins = Pgid.NumPins();

  if(24 < NumADCBits) {
    DefStatus = MSD_BAD_PARAM;
    sprintf(errbuf, "Max ADC Bits = 24 but ADC Bits Defined = %d (FxHistogramDef::Define)", NumADCBits);
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);
    return;
  }
  if(6 > NumADCBits) {
    DefStatus = MSD_BAD_PARAM;
    sprintf(errbuf, "Min ADC Bits = 6 but ADC Bits Defined = %d (FxHistogramDef::Define)", NumADCBits);
    UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errbuf, NULL, __FILE__, __LINE__);
    return;
  }

  // Serial can either have a pinlist of size 1 and 1 or more for numconverters or it can have a pinlist
  // of more than one pin with numconverters == 1.  It cannot have both.
  // Serial histograms may not define more than a single pin.
  if((NumPins > 1) && (NumConverters > 1)) {
    DefStatus = MSD_BAD_PARAM;
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Serial histograms may define multiple serial streams or interleaving, but not both");
    return;
  }

  MsdChannelIterator iterator (Pgid, MSD_ACTIVE_SITES);
  if(1 == NumConverters) {
    IsInterleavedSerial = false;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = sites.NumberOfSites();

    int pidx = 0;
    for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {

      int histsite = iterator.Site() - 1;  // .Site() returns user site 1..n

      if(NULL == SiteADCMap[histsite]) {
	SiteADCMap[histsite] = GetNewADCChans(NumPins);
      }
      if(NULL == PECChanMap[chan / 16]) {
	PECChanMap[chan / 16] = GetNewPECChans();
      }
      if(8 <= PeCardSite[chan / 16]) {
	DefStatus = MSD_BAD_PARAM;
	UTL_ReportError (UTL_ERR_INVALID_PARAMETER, "A maximum of 8 serial streams may be defined per site", NULL, __FILE__, __LINE__);
	return;
      }
      SiteADCMap[histsite][SitePinCount[histsite]++] = chan;
      PECChanMap[PEC_IDX_FROM_CHAN(chan)][PeCardSite[PEC_IDX_FROM_CHAN(chan)]] = chan;
      // Fill out the ADC offset map used for concurrent serial.  Each location gets an index
      // of the adc for the card given the site and adc #
// SiteADCOfsMap[PEC_IDX_FROM_CHAN(chan)][pidx % numSites][(pidx / numSites) % NumPins] = PeCardSite[PEC_IDX_FROM_CHAN(chan)];
      SiteADCOfsMap[PEC_IDX_FROM_CHAN(chan)][histsite][(pidx / numSites) % NumPins] = PeCardSite[PEC_IDX_FROM_CHAN(chan)];
      // Bump the number of ADCs defined for this card.  When we finish, this array
      // will contain the number of ADCs defined per card
      ++PeCardSite[PEC_IDX_FROM_CHAN(chan)];
      ++pidx;
    }

    // In an interleaved setup only a single pin may be defined per pec
    for(int idx = 0; idx < 32; ++idx) {
      if(8 < PeCardSite[idx]) {
	IsSerialOK = false;
      }
      if(((1 << NumADCBits) * PeCardSite[idx]) > MaxRegCapMem) {
	IsMemReqOK = false;
	failconv   = PeCardSite[idx];
      }
    }
    if(!IsSerialOK) {
      DefStatus = MSD_BAD_PARAM;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only a maximum of 8 ADCs pin per Pin Card in concurrent or interleaved serial mode are allowed", NULL, __FILE__, __LINE__);
    }
    if(!IsMemReqOK) {
      DefStatus = MSD_BAD_PARAM;    
      sprintf(errbuf, "%d ADC bits * %d converters requires requires more than %d regcap memory", NumADCBits, failconv, MaxRegCapMem);
      UTL_ReportError (UTL_ERR_GENERIC_WARNING, errbuf, NULL, __FILE__, __LINE__);
    }
    return;
  }

  // If we got here we are dealing with a 1 pin pinlist and > 1 converters.
  IsInterleavedSerial = true;
  for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {

    int histsite = iterator.Site() - 1;  // .Site() returns user site 1..n

    if(NULL == SiteADCMap[histsite]) {
      SiteADCMap[histsite] = GetNewADCChans(1);
    }

    // One last check.  In interleaved serial only one serial source per card is allowed.
    // Therefore, each "chan" must be on a different card.
    if(NULL != PECChanMap[chan / 16]) {
      // Multiple serial streams on a single card
      DefStatus = MSD_BAD_PARAM;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "In interleaved serial histogram mode only a single pin may be defined on a single PEC", NULL, __FILE__, __LINE__);
      return;
    }

    PECChanMap[PEC_IDX_FROM_CHAN(chan)] = GetNewPECChans();

    if(8 <= PeCardSite[PEC_IDX_FROM_CHAN(chan)]) {
      DefStatus = MSD_BAD_PARAM;
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "A maximum of 8 interleaved converters may be defined per site", NULL, __FILE__, __LINE__);
      return;
    }
    SiteADCMap[histsite][SitePinCount[histsite]++] = chan;
    PECChanMap[PEC_IDX_FROM_CHAN(chan)][PeCardSite[PEC_IDX_FROM_CHAN(chan)]] = chan;
    // Bump the number of ADCs defined for this card.  When we finish, this array
    // will contain the number of ADCs defined per card
    PeCardSite[PEC_IDX_FROM_CHAN(chan)] += NumConverters;
  }
}

FxHistogramDef::~FxHistogramDef()
{
  int idx;
  if (NULL != WeightTable) {
    delete [] WeightTable;
    WeightTable = NULL;
  }
  for(idx = 0; idx < CH_NUM_SITES; ++idx) { if(NULL != SiteADCMap[idx]) { delete[] SiteADCMap[idx]; SiteADCMap[idx] = NULL; }}
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) { if(NULL != PECChanMap[idx]) { delete[] PECChanMap[idx]; PECChanMap[idx] = NULL; }}
}


void FxHistogramDef::InitArrays(boolean IsParallel)
{
  int idx;
  int peinit = (IsParallel) ? -1 : 0;
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) { 
    PeCardSite[idx]    = peinit; 
    SitePinCount[idx]  = 0;
    PECChanMap[idx]    = NULL;
  }

  for(idx = 0; idx < CH_NUM_SITES; ++idx) { 
    HistSiteCard[idx]  = -1; 
    SiteADCMap[idx]    = NULL;
  }

  if(!IsParallel) {
    int sidx, cidx;
    for(cidx = 0; cidx < CH_NUM_CARDS; ++cidx) {
      for(sidx = 0; sidx < CH_NUM_SITES; ++sidx) {
	for(idx = 0; idx < 8; ++idx) {
	  SiteADCOfsMap[cidx][sidx][idx] = -1;
	}
      }
    }
  }
}

int * FxHistogramDef::GetNewADCChans(int NumPins)
{
  int idx;
  int * ch = new int[NumPins];
  for(idx = 0; idx < NumPins; ++idx) { ch[idx] = -1; }
  return ch;
}

int * FxHistogramDef::GetNewPECChans(void)
{
  int idx;
  int * ch = new int[8];
  for(idx = 0; idx < 8; ++idx) { ch[idx] = -1; }
  return ch;
}

///////////////////////////////////////////////////////////////////////////
FxHistogramReadCache::FxHistogramReadCache(int numADCBits, 
					   int numADC,
					   FxHistogramDef * hdef
					   ) : NumADCBits(numADCBits), 
					       StoreSize(1 << numADCBits),
					       NumADC(numADC),
					       HistDef(hdef),
					       IsParallel(true)
{
  int idx;
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    CacheMem[idx] = NULL;
    CacheSize[idx] = -1;
    CacheSet[idx] = false;
  }
}

FxHistogramReadCache::FxHistogramReadCache(int numADCBits, 
					   FxHistogramDef * hdef
					   ) : NumADCBits(numADCBits), 
					       StoreSize(1 << numADCBits),
					       HistDef(hdef), 
					       IsParallel(false)
{
  int idx;
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    CacheMem[idx] = NULL;
    CacheSize[idx] = -1;
    CacheSet[idx] = false;
  }
}

FxHistogramReadCache::~FxHistogramReadCache()
{
  int idx;
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    if(NULL != CacheMem[idx]) { 
      delete [] CacheMem[idx];
      CacheMem[idx] = NULL;
    }
  }
}

void FxHistogramReadCache::Clear(void)
{
  int idx;
  for(idx = 0; idx < CH_NUM_CARDS; ++idx) {
    if(NULL != CacheMem[idx]) {
      memset(CacheMem[idx], 0, sizeof(unsigned int ) * CacheSize[idx]);
      CacheSet[idx] = false;
    }
  }
}

///////////////////////////////////////////////////////////////////////////

FxWaveform::FxWaveform()
{
	name = (char *)0;
	start = 0;
	length = 0;
	width = 0;
	mode = 0;
	pgid = EV_Pgid::NIL;
	data = (ev_multi_int32 *)0;
    slotMap16 =       (FxWaveformSlotMap16*)   0;
    serialRegSendSlotMap =       (FxWaveformSerialRegSendSlotMapArray*)   0;
    serialCaptureSlotMap =       (FxWaveformSerialCaptureSlotMapArray*)   0;
    MuxCaptureDef =   (FxMuxCaptureDef *)      0;
    HistogramDef  =   (FxHistogramDef *)       0;
    HistogramRCache = (FxHistogramReadCache *) 0;
    EnhCapSetup     = (EnhancedCaptureSetup *) 0;
    FX2ChanMap      = (Fx2ChannelMapper *)     0;
    FxWaveParams    = (FxWaveformParams *)     0;

    // Initialize the Bit mode data member.
    NumOfBdForBitMode = 0;
}

// The function of a destructor is carried on in the Unload member function

MSD_STATUS FxWaveform::Define (const char * wavename, const EV_Pgid& _pgid, const unsigned short _mode, const unsigned short _width, const unsigned int len)
{
	Unload ();

	if (!wavename || wavename == NULL || !_pgid.NumPins() )
        {
            EV_String errorStr;
            errorStr.sprintf ("FxWaveform::Define - Invalid waveform name: \"%s\" or number of pins: %d", wavename, _pgid.NumPins() );
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
            return MSD_BAD_PARAM;
        }

	name = strdup (wavename);
	start = 0;
	length = len;
	width = _width;
	mode = _mode;
	pgid = CopyPgidToPersistent(_pgid);
	data = (ev_multi_int32 *)0;

	// Set the dirty flag. Resolve will be done in enable regsend/cap statements.
	mode |= FXWAVE_BDCACHE_DIRTY;

	// If waveform is FXWAVE_SEND, check whether "Switch on size" is fixed by HW
	if ((mode & FXWAVE_SEND) && (Check_HW_fix_of_switch_on_size ())) {
	    mode |= FXWAVE_HW_FIX_SWONSZ;
	}

	return MSD_OK;
}

MSD_STATUS FxWaveform::ResolveBoardCache ()
{
  if (mode & (FXWAVE_SEND | FXWAVE_CAPTURE)) {  // Update RegSend.
	// Initialize BitMode data member.
	NumOfBdForBitMode = 0;

	// 1. Find the boards to be used for regsend. And update the bit mode.
	unsigned32 SendCapBdBit    = 0;     // bit0 = bd0, bit1 = bd1, bit2 = bd2, ...
	int32 SendCap32BitBdStatus = 0;     // bit0 = 0 (bd0 16-bit mode) bit0 = 1 (bd 0 32-bit mode) ...
	int   UsedChanNo [MAX_FX1_PATGEN];
	int   BdChanBit  [MAX_CPM_BOARDS];  // bit0 = ch0, bit1 = ch1, ..., bit5 = ch512, ...
	memset (UsedChanNo,  0, MAX_FX1_PATGEN * sizeof (int));   // Initialize to all 0
	memset (BdChanBit,   0, MAX_CPM_BOARDS * sizeof (int));   // Initialize to all 0

	MsdChannelIterator chanLoop(pgid);
	for (chanLoop.Start(); !chanLoop.Done(); chanLoop.Next()) {
	    int ChanNo          = chanLoop.Channel();
	    int LowerChanNo     = ChanNo & FX1_512PIN_MASK;
	    int PatGenNo        = LowerChanNo / CH_NUM_PATGEN_PER_PEC;
	    int ShiftBitOfBdNum = LowerChanNo / PINS_PER_FARM;
	    SendCapBdBit |=  1 << ShiftBitOfBdNum;  // Update SendCapBdBit
	    UsedChanNo [PatGenNo]++;  // Increase the UsedChanNo.
	    if (UsedChanNo [PatGenNo] > CH_NUM_PATGEN_PER_PEC) { // 32-bit mode
		SendCap32BitBdStatus |=  1 << ShiftBitOfBdNum;  // Update SendCap32BitBdStatus to 32-bit mode 
	    }
	    // JAD The following if is for regsend only. Capture chooses pins 
	    // the same way for serial and parallel
	    if ((mode & FXWAVE_SERIAL) && (mode & FXWAVE_SEND)) {
		int ShiftBitOfBdChan = (ChanNo < 512) ? (ChanNo % 16) : (ChanNo % 16 + 16);
		BdChanBit [ShiftBitOfBdNum] |= (1 << ShiftBitOfBdChan);
		if ((BdChanBit [ShiftBitOfBdNum] & 0xffff) && (BdChanBit [ShiftBitOfBdNum] & 0xffff0000)) { // Serial RegSend - 32bit mode condition.
		    SendCap32BitBdStatus |=  1 << ShiftBitOfBdNum;  // Update SendCap32BitBdStatus to 32-bit mode 
		}
	    }
	}
	if (SendCap32BitBdStatus) {
	    mode |=  FXWAVE_32BIT_MODE;  // Turn on  32-bit mode
	}
	else {
	    mode &= ~FXWAVE_32BIT_MODE;  // Turn off 32-bit mode
	}
	// 2. Update the board array and bit mode array.
	int board_index = 0;
	while (SendCapBdBit != 0) {
	    if (SendCapBdBit & 0x1) {
		RegSendCapBdArr        [NumOfBdForBitMode] = board_index;                  // Update the bit mode board array
		RegSendCap32BitModeArr [NumOfBdForBitMode] = SendCap32BitBdStatus & 0x01 ; // Update the Regsend/cap bitmode array
		NumOfBdForBitMode++;
	    }
	    board_index++;
	    SendCapBdBit         = SendCapBdBit >> 1;
	    SendCap32BitBdStatus = SendCap32BitBdStatus >> 1;
	}
    }
    //    else if (mode & FXWAVE_CAPTURE) {  // Update RegCap
    //    }

    // Reset FXWAVE_BDCACHE_DIRTY bit
    mode &= ~FXWAVE_BDCACHE_DIRTY;

	return MSD_OK;
}

FxWaveform::FxWaveform (FxWaveform&c)
{
	name = (c.name)?strdup(c.name):(char*)0;
	start = c.start;
	length = c.length;
	width = c.width;
	mode = c.mode;
	pgid = c.pgid;
	if (c.data) Emulate(c.data);
	slotMap16 = new FxWaveformSlotMap16(*c.slotMap16);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//slotMap16 = c.slotMap16;
	serialRegSendSlotMap = new FxWaveformSerialRegSendSlotMapArray(*c.serialRegSendSlotMap);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
        //serialRegSendSlotMap = c.serialRegSendSlotMap;
        serialCaptureSlotMap = new FxWaveformSerialCaptureSlotMapArray(*c.serialCaptureSlotMap);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
        //serialCaptureSlotMap = c.serialCaptureSlotMap;
	MuxCaptureDef = new FxMuxCaptureDef(*c.MuxCaptureDef);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//MuxCaptureDef = c.MuxCaptureDef;
	HistogramDef = new FxHistogramDef (*c.HistogramDef);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//HistogramDef = c.HistogramDef;
	HistogramRCache = new FxHistogramReadCache (*c.HistogramRCache);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//HistogramRCache = c.HistogramRCache;
	EnhCapSetup = new EnhancedCaptureSetup(*c.EnhCapSetup);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//EnhCapSetup = c.EnhCapSetup;
	FX2ChanMap = new Fx2ChannelMapper(*c.FX2ChanMap);  //spr:161388 - Klocwork (CL.SHALLOW.COPY)
	//FX2ChanMap = c.FX2ChanMap;
	// Copy the Bit mode data members.
	NumOfBdForBitMode = c.NumOfBdForBitMode;
	for (int i = 0; i < NumOfBdForBitMode; i++) {
	    RegSendCapBdArr [i]        = c.RegSendCapBdArr [i];
	    RegSendCap32BitModeArr [i] = c.RegSendCap32BitModeArr [i];
	}
}

void FxWaveform::Unload ()
{
	// Data mode is used inside ClearRunTimeCache method.
	ClearRunTimeCache ();  // ClearRunTime cache for 32-bit DVM error condition check.
	NumOfBdForBitMode = 0; // Initialize the Bit mode data member.

	start = 0;
	length = 0;
	width = 0;
	mode = 0;
	if (TR_NULL_PIN != (int) pgid && pgid != EV_Pgid::NIL) {
		MSDDeallocatePgid(pgid);
		pgid = EV_Pgid::NIL;
	}
	if (name) { free (name); name = NULL; }
	if (data) { delete data; data = NULL; }
	if (slotMap16) { delete slotMap16; slotMap16 = NULL; }
        if (serialRegSendSlotMap) { delete serialRegSendSlotMap; serialRegSendSlotMap = NULL; }
	if (serialCaptureSlotMap) { delete serialCaptureSlotMap; serialCaptureSlotMap = NULL; }
	if (MuxCaptureDef) { delete MuxCaptureDef; MuxCaptureDef = NULL; }
	if (HistogramDef) { delete HistogramDef; HistogramDef = NULL; }
	if (HistogramRCache) { delete HistogramRCache; HistogramRCache = NULL; }
	if (EnhCapSetup) { delete EnhCapSetup; EnhCapSetup = NULL; }
	if (FX2ChanMap) { delete FX2ChanMap; FX2ChanMap = NULL; }
	if (FxWaveParams) { delete FxWaveParams; FxWaveParams = NULL; }
}

MSD_STATUS FxWaveform::Emulate (const ev_multi_int32 *_data, const unsigned int offset, const unsigned int _length)
{
	if (!name) 
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No waveform name defined (FxWaveform::Emulate).", NULL, __FILE__, __LINE__);
	    return MSD_UNKNOWN_WAVEFORM;
        }
	unsigned int len = (_length)?_length:length;

	if (!_data || _data == NULL)
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No data passed (FxWaveform::Emulate).", NULL, __FILE__, __LINE__);
	    return MSD_BAD_PARAM;
        }
	if (offset+len > length) 
	{
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid waveform length (FxWaveform::Emulate).", NULL, __FILE__, __LINE__);
	    return MSD_BAD_ARRAY_SIZE;
        }  
	if (!data)
	{
		data = new ev_multi_int32 [length * BITTOBYTE(width)];
		if (!data || data == NULL)
    	        {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Can not allocate data (FxWaveform::Emulate).", NULL, __FILE__, __LINE__);
		    return MSD_ERROR;
		}	
	}

	unsigned int woffset = offset * BITTOBYTE(width);
	unsigned int wend = len * BITTOBYTE(width);

	unsigned int counter;

	for ( counter = 0; counter < wend; counter++ )
		data[counter+woffset] = _data[counter];

	return MSD_OK;
}

const boolean FxWaveform::operator == ( const FxWaveform& cmp) const
{
	return ((length==cmp.length)&&(width==cmp.width)
		&&((mode&FXWAVE_DATATYPE)==(cmp.mode&FXWAVE_DATATYPE))
		&&(pgid==cmp.pgid)&&(pgid.NumPins()==cmp.pgid.NumPins()));
}

const bool FxWaveform::IsValid ( void ) const
{
	return !((length==0)||(width==0)||(mode==0)||(name==0));
}

void FxWaveform::UpdateRunTimeCache ()
{
    int bd_idx;
    if (mode & FXWAVE_SEND) {
	ev_RunTime.SetRegSendEnable ((intptr_t)this, NumOfBdForBitMode, RegSendCapBdArr, RegSendCap32BitModeArr);
    }
    else if (mode & FXWAVE_CAPTURE) {
	ev_RunTime.SetRegCapEnable ((intptr_t)this, NumOfBdForBitMode, RegSendCapBdArr, RegSendCap32BitModeArr);
    }
}

void FxWaveform::ClearRunTimeCache ()
{
    int bd_idx;
    if (mode & FXWAVE_SEND) {
	ev_RunTime.ClearRegSendEnable ((intptr_t)this, NumOfBdForBitMode, RegSendCapBdArr);
    }
    else if (mode & FXWAVE_CAPTURE) {
	ev_RunTime.ClearRegCapEnable ((intptr_t)this, NumOfBdForBitMode, RegSendCapBdArr);
    }
}

FxWaveformMemory::FxWaveformMemory ()
{
}

void FxWaveformMemory::InitMemory ( void )
{
	heap = new FxWaveMemManager;
	heap->Init(MemoryDepth());
}

FxWaveformMemory::~FxWaveformMemory ()
{
	FxWaveform * wave = IteratorStart();

	while (wave)
	{
		try { delete wave; }
		catch (...) {}
		wave = IteratorNext();
	}

	IteratorFree();
	delete heap;
	seeker.clear();
}

static int GetHistogramBaselineAndReqPec(const EV_Pgid & pins);
#define HIST_BLRP_OK                 ( 0)
#define HIST_BLRP_BASELINE_ERROR     (-1)
#define HIST_BLRP_UNSUPPORTED_HW     (-2)

MSD_STATUS FxWaveformMemory::Define ( FxWaveform * wave )
{
        if ((!heap) || (wave == NULL))
	{
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "No waveform or heap space defined (FxWaveformMemory::Define).", NULL, __FILE__, __LINE__);
	    return MSD_NOT_READY;
	}    

	if ( !wave->IsValid() )
	{
            EV_String errorStr;
            errorStr.sprintf ("Invalid waveform \"%s\" (FxWaveformMemory::Define).",  wave->GetName());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
	    return MSD_BAD_PARAM;
        }

	FxWaveform *oldwave = &FxWaveform::NIL;
	FxWaveformMap::iterator itr = seeker.find ( wave->GetName() );
	if(itr != seeker.end()) {
	    oldwave = itr->second;
	}
	if( wave->IsWaveformCacheDirty() ) 
	{
	    // If the waveform cache is dirty we will delete the old waveform if it is valid
	    // and then replace it with the new one (wave)
	    if ( oldwave->IsValid() )
	    {
	        Free( wave->GetName() );
		wave->ClrMode(FXWAVE_WAVECACHE_DIRTY);
	    } 
	}
	else if ( oldwave->IsValid() )
        {
	  // The cache was not dirty so check for redefinition of the old waveform (if valid)
            if ((*oldwave) == (*wave))
                return MSD_REDEFINE_OK;
            else
	    {
                EV_String errorStr;
                errorStr.sprintf ("Waveform \"%s\" already defined (FxWaveformMemory::Define).",  wave->GetName());
                UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
                return MSD_ALREADY_DEFINED;
	    }	
        }

	if ( (wave->GetMode() & MemoryMask()) == 0 )
	{
            EV_String errorStr;
            errorStr.sprintf ("Waveform \"%s\" - invalid mode: %d (FxWaveformMemory::Define).",  wave->GetName(), wave->GetMode());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NULL, __FILE__, __LINE__);
	    return MSD_BAD_PARAM;
	}    
	if ( wave->GetSize() == 0 )
	{
            EV_String errorStr;
            errorStr.sprintf ("Waveform \"%s\" - invalid size: %d (FxWaveformMemory::Define).",  wave->GetName(), wave->GetSize());
            UTL_ReportError (UTL_ERR_INVALID_PARAMETER, errorStr.getString (), NULL, __FILE__, __LINE__);
	    return MSD_BAD_PARAM;
	}

	if (EV_CURTP->GetActivePatSetup() != NULL)  // Only perform the following license checks in case we are in MSDI usage model
	  {
	    unsigned short wavemode = wave->GetMode();
	    if ( (wavemode & FXWAVE_HISTOGRAM) == FXWAVE_HISTOGRAM )
	    {
		if ( HIST_BLRP_OK != GetHistogramBaselineAndReqPec(wave->GetPins()) )
		{
		    return MSD_UNSUPPORTED_HW;
		}
		// Add license check for RTH here if required
	    }
	    else if ( (wavemode & FXWAVE_SEND) == FXWAVE_SEND )
	    {
                if (DSP_License < 1)
                {
                    if(!UTLRuntimeSupport::TestAndCheckoutLicense("DSP"))
                    {
                        sprintf(traceBuf, "\nRegister Send waveform \"%s\" failed the DSP license validation.",  wave->GetName());
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
                        return MSD_LICENSE_FAILED;
                    }
                    else 
                    {
                        DSP_License = 1;
                    }
                }
	    }
	    else if ( (wavemode & FXWAVE_CAPTURE) == FXWAVE_CAPTURE )
	    {
                if (DSP_License < 1)
                {
                    if(!UTLRuntimeSupport::TestAndCheckoutLicense("DSP"))
                    {
                        sprintf(traceBuf, "\nCapture waveform \"%s\" failed the DSP license validation.",  wave->GetName());
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
                        return MSD_LICENSE_FAILED;
                    }
                    else 
                    {
                        DSP_License = 1;
                    }
                }
	    }
	    else if ( (wavemode & FXWAVE_DIGRF3G) == FXWAVE_DIGRF3G )
	    {
		// Add license check for DG3 here if required
	    }
	  }

	unsigned int address = PMMADDRNOTVALID;

    if ( (wave->GetMode () & FXWAVE_MEMTYPE) == FXWAVE_CAPTURE ) 
        address = heap->modalloc(wave->GetPins(), wave->GetSize(), 4);
    else
        address = heap->alloc(wave->GetPins(), wave->GetSize());

    if ( address == PMMADDRNOTVALID )
	{
            EV_String errorStr;
            errorStr.sprintf ("\nFailed to allocate memory for waveform \"%s\".",  wave->GetName());
            UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
	    return MSD_ALLOCATION_FAILED;
        }
	wave->SetAddress(address);
        seeker[wave->GetName()] = wave;

	return MSD_OK;
}

MSD_STATUS FxWaveformMemory::ResolveWaveFormCache(FxWaveform * wave)
{
        // This is a placeholder function.  If any work needs to be done
        // This function should be re-defined in the derived class requiring
        // the work
        return MSD_OK;
}

FxWaveform * FxWaveformMemory::Free   ( const char * wavename )
{
	if (!heap) return NULL;

	if ( !wavename || wavename == NULL )
		return NULL;

	FxWaveform *oldwave = &FxWaveform::NIL;
	FxWaveformMap::iterator itr = seeker.find ( wavename );
	if(itr != seeker.end()) {
	    oldwave = itr->second;
	}
	if (!oldwave->IsValid())
		return NULL;

	seeker.erase(itr);

	if(heap->free (oldwave->GetPins(), oldwave->GetAddress()) == PMMADDRNOTVALID)
	    return NULL;

	return oldwave;
}

MSD_STATUS FxWaveformMemory::ClearAll ( void )
{
	if (heap)
	{
		FxWaveform * wave = IteratorStart();

		// Delete all waveforms.
		while ( wave && wave->IsValid() )
		{
		        if(FXWAVE_DIGRF3G & wave->GetMode()) {
		            // Update lane enable status
		            DigRF3GEnableTracker::GetInstance()->UpdateClear(wave->GetPins());
		        }
		        CacheUpdateClear(wave);
			delete wave;
			wave = IteratorNext();
		}

		IteratorFree ();

		// Reset memory manager.
		delete heap;
	}

	heap = new FxWaveMemManager;
	heap->Init(MemoryDepth());

	// Reset name manager.
	seeker.clear();

	return MSD_OK;
}

void FxWaveformMemory::SetBoardCacheDirty ()
{
    if (heap) {
	FxWaveform * wave = IteratorStart();
	// Set waveform object Board cache flag to dirty 
	// for re-resolving of board cache for 32-bit DVM pattern execution check.
	while (wave && wave->IsValid()) {
	    wave -> SetMode (FXWAVE_BDCACHE_DIRTY);
	    wave = IteratorNext();
	}

	IteratorFree ();
    }
}

void FxWaveformMemory::SetWaveCacheDirty ()
{
    if (heap) {
	FxWaveform * wave = IteratorStart();
	// Set waveform object Wave cache flag to dirty 
	while (wave && wave->IsValid()) {
	    wave -> SetMode (FXWAVE_WAVECACHE_DIRTY);
	    wave = IteratorNext();
	}

	IteratorFree ();
    }
}

MSD_STATUS FxWaveformMemory::GetWaveformData (const char * wavename, unsigned short &mode, 
                                EV_Pgid &pgid1, unsigned int &vectors,
                                unsigned short &width, unsigned int &address )
{
    FxWaveform *wave = &FxWaveform::NIL;
    FxWaveformMap::iterator itr = seeker.find ( wavename );
    if(itr != seeker.end()) {
	wave = itr->second;
    }
    if (!wave->IsValid()) {
		sprintf(traceBuf, "Unknown waveform \"%s\" (in FxWaveformMemory::GetWaveformData).", wavename ? wavename : "(NULL)");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, traceBuf, NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }
    mode = wave->GetMode () & FXWAVE_DATATYPE;
    pgid1 = wave->GetPins();
    vectors = wave->GetLength();
    width = wave->GetWidth();
    address = wave->GetAddress();

    return MSD_OK;
}

FxWaveform * FxWaveformMemory::IteratorStart ( void )
{
    _waveformItr = seeker.begin(); 

    if(_waveformItr != seeker.end()) {
	return _waveformItr->second;
    }

    return (FxWaveform *)0;
}

FxWaveform * FxWaveformMemory::IteratorNext  ( void )
{
   if(_waveformItr != seeker.end()) {
	_waveformItr++;
	if(_waveformItr != seeker.end()) {
	    return _waveformItr->second;
	}
    }

    return (FxWaveform *)0;
}

void FxWaveformMemory::IteratorFree ( void )
{
}

FxWaveform * FxWaveformMemory::GetWaveform ( const char * name )
{
	FxWaveform *getWave = &FxWaveform::NIL;
	FxWaveformMap::iterator itr = seeker.find ( name );
	if(itr != seeker.end()) {
	    getWave = itr->second;
	}

	if ( !getWave->GetName() || !getWave->GetMode() )
		return ((FxWaveform *)0);
	else
		return getWave;
}

MSD_STATUS FxWaveformMemory::Load ( FxWaveform * wave, const unsigned int offset, const unsigned int length, const ev_multi_int32 * data, const boolean longword, const boolean emul )
{
    MSD_STATUS error;
    unsigned int len, lenreal;
    unsigned short * loaddata;

 	if (!heap) 
        {
 	    EV_String errorStr;
 	    errorStr.sprintf("Heap not initialized for waveform \"%s\" (FxWaveformMemory::Load).", wave->GetName());

            UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorStr.getString(), NULL, __FILE__, __LINE__);
	    return MSD_NOT_READY;
        }	    
 	if (!wave) 
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No waveform defined (FxWaveformMemory::Load).", NULL, __FILE__, __LINE__);
	    return MSD_UNKNOWN_WAVEFORM;
        }
	if ( length >= TR_NO_LONG )
		len = wave->GetLength() - offset;
	else if ( ( offset + length ) > wave->GetLength () )
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid offset or length (FxWaveformMemory::Load).", NULL, __FILE__, __LINE__);
            return MSD_BAD_ARRAY_SIZE;
	}    
	else if ( ((offset*wave->GetVectorSize()) % 4) != 0 && (wave->GetMode () & FXWAVE_MEMTYPE) == FXWAVE_CAPTURE)
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Offset must be in modulo 4ML (FxWaveformMemory::Load).", NULL, __FILE__, __LINE__);
            return MSD_BAD_PARAM;
	}    
	else
		len = length;

    if ((offset+len) < wave->GetLength() || (wave->GetMode () & FXWAVE_MEMTYPE) == FXWAVE_SEND)
    {
        if ( ( (len*wave->GetVectorSize()) % 4) != 0  && (wave->GetMode () & FXWAVE_MEMTYPE) == FXWAVE_CAPTURE) 
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "End of write must be in modulo 4ML (FxWaveformMemory::Load).", NULL, __FILE__, __LINE__);
            return MSD_BAD_PARAM;
        }

        lenreal = len*wave->GetVectorSize();
        loaddata = (unsigned short *) malloc(lenreal*sizeof(unsigned short)*2); // time 2 in case we use both lower and upper steam1s on one FX2 board
    }
    else
    {
        lenreal = len*wave->GetVectorSize();
        lenreal += (lenreal % 4) ? (4 - (lenreal % 4)) : 0;
        loaddata = (unsigned short *) malloc(lenreal*sizeof(unsigned short));
        for (int k = len*wave->GetVectorSize(); k < lenreal; k++)
            loaddata[k] = 0x0;
    }

 	if ( emul )
 		wave->Emulate (data, offset, length);

    if (wave->GetMode() & FXWAVE_PARALLEL) 
    {
        EV_Pgid pins = wave->GetPins();
        EV_Pgid boards = GetParallelRegSendBaseBoards (pins);

        MsdPinIterator i(boards);

        msd_start_block_write ((len+1) * boards.NumPins());

        for (i.Start(); !i.Done(); i.Next())
        {
	    memset (loaddata, 0, lenreal * sizeof(unsigned short));
            if ((error = UnZipParallelData( pins, loaddata, len, wave->GetWidth(), i.Pin(), data, longword )) != MSD_OK)
	    {
	    	free (loaddata);
                return error;
	    }
            LoadDirect (i.Pin(), wave->GetAddress()+offset, lenreal, loaddata);
        }

        msd_execute_block_write();
    }
    else // serial waveform
    {
	wave->InitSerialRegSendSlotMapArray(); // set to init values. We'll going to fill them for FX2 boards as we loop though all the boards

        EV_Pgid pins1 = wave->GetPins();
        EV_Pgid boards = GetBaseBoards (pins1);

        MsdPinIterator i(boards);

        for (i.Start(); !i.Done(); i.Next())
        {
	    memset (loaddata, 0, lenreal * sizeof(unsigned short)*2); // time 2 in case we use both lower and upper steam1s on one FX2 board

	    int channel = i.Pin().GetTCNum();
	    bool isFx2Board = IsFx2Board(channel) || IsHSBoard(channel);

	    if(!isFx2Board) {
		if ((error = ExpandSerialData(pins1, loaddata, len, wave->GetWidth(), i.Pin(), data, longword, wave->GetMode() & FXWAVE_SERIAL_MSB )) != MSD_OK)
		{
		    free (loaddata);
		    return error;
		}
		// load the reg send memory for the only stream1 on FX1 board
		msd_start_block_write (wave->GetVectorSize()*len+1);
		LoadDirect (i.Pin(), wave->GetAddress()+(offset*wave->GetVectorSize()), lenreal, loaddata);
		msd_execute_block_write();
	    }
	    else {
		// we used to treat one FX2 board as two FX1 boards(for example one board for channel 0-15 and another for 512-527) for the purpose of RegSend.
		// Now we want to share the two steam 1s on FX2 across all 32 channels, so, a new func is created to handle FX2.

		FxWaveformSerialRegSendSlotMapArray* serialRegSendSlotMap = wave->GetSerialRegSendSlotMapArray();
		FxWaveformSerialRegSendSlotMap &slotMap = serialRegSendSlotMap->serial_regsend_slot_map[PEC_IDX_FROM_CHAN(channel)];

		// this function is going to fill loaddata and slotMap
		if ((error = ExpandSerialDataForFX2(pins1, loaddata, loaddata + lenreal, len, wave->GetWidth(), i.Pin(), data, slotMap, longword, wave->GetMode() & FXWAVE_SERIAL_MSB )) != MSD_OK)
		{
		    free (loaddata);
		    return error;
  		}
		// load the reg send memory for the lower stream1 on FX2 board
		msd_start_block_write (wave->GetVectorSize()*len+1);
		LoadDirect (i.Pin(), wave->GetAddress()+(offset*wave->GetVectorSize()), lenreal, loaddata);
		msd_execute_block_write();

		// if the upper stream1 is used
		if(slotMap.upper_stream1_channel_mask) {
                    wave->SetMode(FXWAVE_32BIT_MODE); // make sure that it's 32 bit mode, so that the upper pin memory can be used
		    // load the reg send memory for the upper stream1 on FX2 board
		    msd_start_block_write (wave->GetVectorSize()*len+1);
		    LoadDirect (EVm_ChannelToPgid(channel + 512), wave->GetAddress()+(offset*wave->GetVectorSize()), lenreal, loaddata + lenreal);
		    msd_execute_block_write();
		}
	    }
	}
    }

    free (loaddata);

	return MSD_OK;
}

MSD_STATUS FxWaveformMemory::Enable ( FxWaveform * wave, const unsigned int offset, const unsigned int length, const unsigned short trigger )
{
 	if (!heap) return MSD_NOT_READY;
 	if (!wave) return MSD_UNKNOWN_WAVEFORM;

    unsigned int len;

	if ( length >= TR_NO_LONG )
		len = wave->GetLength() - offset;
	else if ( ( offset + length ) > wave->GetLength () )
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid offset or length (FxWaveformMemory::Enable).", NULL, __FILE__, __LINE__);
	    return MSD_BAD_ARRAY_SIZE;
	}    
	else if ( ((offset*wave->GetVectorSize()) % 4) != 0  && (wave->GetMode () & FXWAVE_MEMTYPE) == FXWAVE_CAPTURE)
	{
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FxWaveformMemory::Enable - Offset must be in modulo 4.", NULL, __FILE__, __LINE__);
            return MSD_BAD_PARAM;
	}    
	else
		len = length;

    if (trigger != FXWAVE_CPU_START && trigger != FXWAVE_CPU_START_IMMED && trigger != FXWAVE_CPU_START_END && trigger != FXWAVE_CPU_START_SIZE)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid trigger (FxWaveformMemory::Enable).", NULL, __FILE__, __LINE__);
        return MSD_BAD_PARAM;
    }	

    EV_Pgid pins = wave->GetPins();
    EV_Pgid AllPins = MSDCreateTmpPgid();
    AllPins += pins;

    EV_Pgid boards = GetBaseBoards (pins);

    unsigned short mode = wave->GetMode();

    // Get a pointer to the Enhanced Capture Object (may be NULL meaning none was defined
    EnhancedCaptureSetup * encapptr = wave->GetEnhCapSetup();

    msd_start_block_write ((9 + 32) * boards.NumPins());

    MsdPinIterator i(boards);
    for (i.Start(); !i.Done(); i.Next())
    {
       unsigned int chans1 = GetChannelSet (pins, i.Pin());
       unsigned int chans2 = TR_NULL_PIN;
       int bdnum = PEC_IDX_FROM_CHAN(i.Pin().GetTCNum());

       if(NULL == encapptr) {  // No Enhanced Capture Object defined
	   boolean IsParallelCapture = ((mode & (FXWAVE_CAPTURE|FXWAVE_PARALLEL)) == (FXWAVE_CAPTURE|FXWAVE_PARALLEL));
	   MSD_STATUS status = Arm (wave, 
				    i.Pin(), 
				    AllPins, 
				    chans1, 
				    chans2, 
				    wave->GetAddress()+(offset*wave->GetVectorSize()), 
				    (len * ((IsParallelCapture) ? 1 : wave->GetVectorSize())), 
				    wave->GetWidth(), 
				    mode, 
				    trigger);
	   if(status != MSD_OK) {
	       return status;
	   }
       }
	else {
	    Arm(encapptr, bdnum, wave->GetAddress()+(offset*wave->GetVectorSize()), len, wave->GetWidth());
	}
    }

    msd_execute_block_write();

    return MSD_OK;
}


typedef struct
{
	boolean			present;
	unsigned int	pinnum;
	ev_SiteNumber	site;
} chanInfo;

const EV_Pgid FxWaveformMemory::GetBaseBoards (const EV_Pgid &pins, bool loaded_site)
{
    EV_Pgid pgid = MSDCreateTmpPgid();
    vector<int> tmpChanList;
    MsdChannelIterator i(pins, loaded_site ? MSD_LOADED_SITES : MSD_ACTIVE_SITES);
    for (i.Start(); !i.Done(); i.Next())
      tmpChanList.push_back(PEC_IDX_FROM_CHAN(i.Channel()));

    vector<int>::iterator last = std::unique(tmpChanList.begin(), tmpChanList.end());
    for (vector<int>::iterator ii = tmpChanList.begin(); ii != last; ii++) {
        int chan = PEC_BASE_FROM_IDX(*ii);
        EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
        pgid += chanPgid;
    }

    return pgid;
}

const EV_Pgid FxWaveformMemory::GetParallelRegSendBaseBoards (const EV_Pgid &pins)
{
    EV_Pgid pgid = MSDCreateTmpPgid();
    vector<int> tmpChanList;
    MsdChannelIterator i(pins, MSD_ACTIVE_SITES);
    for (i.Start(); !i.Done(); i.Next())
        tmpChanList.push_back(i.Channel() >> 4);

    vector<int>::iterator last = std::unique(tmpChanList.begin(), tmpChanList.end());
    for (vector<int>::iterator ii = tmpChanList.begin(); ii != last; ii++) {
        int chan = (*ii) << 4;
        EV_Pgid chanPgid = EVm_ChannelToPgid(chan);
        pgid += chanPgid;
    }

    return pgid;
}

unsigned int FxWaveformMemory::GetChannelSet (const EV_Pgid &pins, const EV_Pgid &base)
{
  unsigned int channels = 0;
  MsdChannelIterator citer(pins, MSD_ACTIVE_SITES);  // Channel iterator
  MsdChannelIterator biter(base, MSD_ACTIVE_SITES);  // Board iterator
  biter.Start();

  int bchannel = PEC_BASE_CHAN(biter.Channel());   
  bchannel = bchannel - (bchannel % 16);   // Get the base channel for the board this channel set is for

  for (citer.Start(); !citer.Done(); citer.Next()) {
    unsigned short channel = citer.Channel();

    int base_ch_of_channel = PEC_BASE_CHAN(channel) - (PEC_BASE_CHAN(channel) % 16);
    if(base_ch_of_channel == bchannel) {  // Is channel on same board as bchannel?
      channels |= (1 << CHIDX_FROM_TCH(channel));
    }
  }

  return channels;
}


// Load: multisite array into board ready array for parallel reg send
// Must be called once per board.
MSD_STATUS FxWaveformMemory::UnZipParallelData( const EV_Pgid& pins, unsigned short * dataArray, const unsigned int count, const unsigned int width,
					const EV_Pgid& base_board, const ev_multi_int32 * ZipArray, const bool longword )
{
    chanInfo channels[16] = 
    { { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite },
      { FALSE, TR_NULL_PIN, ev_NoSite } };

    int c;
    unsigned int l;

    MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);
    boolean pinFound = FALSE;
    // it was using pins.NumPins(), but that "pins" doesn't include null pin type, so the NumPins() we got was less than total number of pins.
    unsigned short numPins = width; 
    for (c = iterator.Start(); !iterator.Done(); c = iterator.Next()) {
        if ((c - ( c % 16)) == base_board.GetTCNum()) {
            channels[c%16].pinnum = numPins - iterator.PinIndex() - 1;
            channels[c%16].site = iterator.Site();
            channels[c%16].present = TRUE;
            pinFound = TRUE;
        }
        }

    if (!pinFound)
    {
    	UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Internal Error: Failed to find any send pin on this board (FxWaveformMemory::UnZipParallelData).", NULL, __FILE__, __LINE__);
    	return MSD_ALLOCATION_FAILED;
    }	 

    int wordwidth = (longword && (numPins > 16)) ? 32 : 16;
    unsigned short vectorSize = (numPins - 1) / wordwidth + 1;

    for (l = 0; l < count; l++)
        for ( c = 0; c < 16; c++ )
        {
            if ( !channels[c].present ) continue;

            ev_multi_int32 m_vector = ZipArray[l * vectorSize + (channels[c].pinnum / wordwidth)];
            if (m_vector[channels[c].site] & (1<< (channels[c].pinnum % wordwidth) ) )
                dataArray[l] |= 1<<c;
            else
                dataArray[l] &= ~(1<<c);
        }

    return MSD_OK;

}

// This function is used by FxWaveformMemory::ExpandSerialData(...) and
// FxWaveformMemory::ExpandSerialDataForFX2(...)
static void CopyLongWordSerialDataForOneSite(unsigned short * outArray, 
					     const ev_multi_int32 * inArray, 
					     ev_SiteNumber & site,
					     const unsigned int word_count,
					     const unsigned short width, 
					     const bool msb_first)
{
    unsigned int vector_size = BITTOWORD (width); // how many 16bit words each "vector",user's word, contains
    unsigned int vector_size_mod_2 = vector_size%2;
    unsigned short *destData = outArray;
    const ev_multi_int32 *srcData = inArray;
    ev_multi_int32 tmp_multi_lword;
    int32 tmp_lword;

    for(unsigned int idx = 0; idx < word_count; idx++) {
	if(msb_first) {
	    if(vector_size_mod_2) { // vectorSize is odd
		//one 32bit word is mapped to one 16bit word
		tmp_multi_lword = (*srcData++);
		tmp_lword = tmp_multi_lword[site];
		*destData++ = (tmp_lword & 0xffff);
	    }
	    for(unsigned int vec_idx = 0; vec_idx < vector_size - vector_size_mod_2; vec_idx += 2)
	    {
		//every 32bit word is mapped to two 16bit words
		tmp_multi_lword = (*srcData++);
		tmp_lword = tmp_multi_lword[site];
		*destData++ = (tmp_lword >> 16);
		*destData++ = (tmp_lword & 0xffff);
	    }
	}
	else {
	    for(unsigned int vec_idx = 0; vec_idx < vector_size - vector_size_mod_2; vec_idx += 2)
	    {
		//every 32bit word is mapped to two 16bit words
		tmp_multi_lword = (*srcData++);
		tmp_lword = tmp_multi_lword[site];
		*destData++ = (tmp_lword & 0xffff);
		*destData++ = (tmp_lword >> 16);
	    }
	    if(vector_size_mod_2) { // vectorSize is odd
		//one 32bit word is mapped to one 16bit word
		tmp_multi_lword = (*srcData++);
		tmp_lword = tmp_multi_lword[site];
		*destData++ = (tmp_lword & 0xffff);
	    }
	}
    }
}

// Load: multisite array into board ready array for serial reg send
// Must be called once per board.
MSD_STATUS FxWaveformMemory::ExpandSerialData( const EV_Pgid& pins, unsigned short * dataArray, const unsigned int word_count, const unsigned short width,
					 const EV_Pgid& base_board, const ev_multi_int32 * ZipArray, const bool longword, const bool msb_first)
{
    chanInfo channels[16] = 
    //-----present---pin_num-----site_num---
	{ { FALSE, TR_NULL_PIN, ev_NoSite }, // for example: the 6th pin of SITE_1 is at channel 0
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite },
	  { FALSE, TR_NULL_PIN, ev_NoSite } };

    int c;
    unsigned int l, vs;

    MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);

    boolean pinFound = FALSE;
    ev_SiteNumber lastSite = ev_NoSite;
    boolean multiSite = FALSE;

    // fill the channels array
    for (c = iterator.Start(); !iterator.Done(); c = iterator.Next()) {
        if ((c - ( c % 16)) == base_board.GetTCNum()) {
            channels[c%16].pinnum = iterator.PinIndex();
            channels[c%16].site = iterator.Site();
            channels[c%16].present = TRUE;

            if (lastSite == ev_NoSite) lastSite = iterator.Site();
            else if (lastSite != iterator.Site()) multiSite = TRUE;
            pinFound = TRUE;
        }
    }

    if (!pinFound)
    {
    	UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Internal Error: Failed to find any send pin on this board (FxWaveformMemory::ExpandSerialData).", NULL, __FILE__, __LINE__);
    	return MSD_ALLOCATION_FAILED;
    }	 

    if (longword == false) { // word array process
	unsigned short vectorSize = BITTOWORD (width);
	unsigned int count = word_count * vectorSize;

	// fill dataArray with data from last site
	for (l = 0; l < count; l++) {
	    ev_multi_int32 m_vector = ZipArray[l];
	    dataArray[l] = m_vector[lastSite];
	}

	if (multiSite) {
	    unsigned short sites = 0xffff;

	    for ( c = 0; c < 16; c++ ) {
		if ( !channels[c].present ) continue;

		ev_SiteNumber currentSite = channels[c].site;
		if ( (currentSite != lastSite) && (sites & (1<<(currentSite-1)))) {
		    sites &= ~(1<<(currentSite-1));
		    for (l = 0; l < count; l++) {
			ev_multi_int32 m_vector = ZipArray[l];
			if (dataArray[l] != m_vector[currentSite]) {
			    sprintf(traceBuf, "Since site %d and site %d of pin \"%s\" share the same board, serial send data have to be same for these two sites",
				    currentSite, lastSite, EV_NS(pins.GetName()));
		            UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
			    return MSD_ALLOCATION_FAILED;
			}	 
		    }
		}
	    }
	}
    }
    else if (longword == true) { // long word array process
	// copy data from "ZipArray" to "dataArray" for site "lastSite"
	CopyLongWordSerialDataForOneSite(dataArray, ZipArray, lastSite, word_count, width, msb_first);

	// if there are more than one site on this board, make sure that the send data are same for all sites
	if (multiSite) {
	    unsigned short sites = 0xffff;
	    unsigned int vector_size = BITTOLWORD (width); // how many 32bit words each "vector", user's word, contains

	    for ( c = 0; c < 16; c++ ) {
		if ( !channels[c].present ) continue;

		ev_SiteNumber currentSite = channels[c].site;
		if ( (currentSite != lastSite) && (sites & (1<<(currentSite-1)))) {
		    sites &= ~(1<<(currentSite-1));
		    for (l = 0; l < word_count*vector_size; l++) {
			ev_multi_int32 m_vector = ZipArray[l];
			int32 last_site_lword_data = m_vector[lastSite];
			int32 curr_site_lword_data = m_vector[currentSite];
			if (curr_site_lword_data != last_site_lword_data) {
			    sprintf(traceBuf, "Since site %d and site %d of pin \"%s\" share the same board, serial send data have to be same for these two sites",
				    currentSite, lastSite, EV_NS(pins.GetName()));
		            UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
			    return MSD_ALLOCATION_FAILED;
			}
		    }	 
		}
	    }
	}
    }

    return MSD_OK;
}

// Load: multisite array into board ready array for serial reg send, for FX2 board
// Must be called once per board.
MSD_STATUS FxWaveformMemory::ExpandSerialDataForFX2( const EV_Pgid& pins, unsigned short * dataArray, unsigned short * dataArray2, const unsigned int word_count, const unsigned short width,
						     const EV_Pgid& base_board, const ev_multi_int32 * ZipArray, FxWaveformSerialRegSendSlotMap &slotMap, const bool longword, const bool msb_first)
{
    chanInfo channels[32] = 
    //-----present---pin_num-----site_num---
	{ { FALSE, TR_NULL_PIN, ev_NoSite }, // 0; for example: the 6th pin of SITE_1 is at channel 0
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 1
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 2
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 3
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 4
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 5
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 6
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 7
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 8
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 9
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 10
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 11
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 12
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 13
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 14
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 15
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 16
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 17
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 18
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 19
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 20
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 21
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 22
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 23
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 24
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 25
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 26
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 27
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 28
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 29
	  { FALSE, TR_NULL_PIN, ev_NoSite }, // 30
	  { FALSE, TR_NULL_PIN, ev_NoSite } }; // 31

    int c;
    unsigned int l, vs;

    MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);

    boolean pinFound = FALSE;
    ev_SiteNumber lower_stream1_site = ev_NoSite; // data from this site is going to be loaded to lower stream1
    ev_SiteNumber upper_stream1_site = ev_NoSite; // data from this site is going to be loaded to upper stream1
    boolean multiSite = FALSE;

    // ------------------
    // (1)  fill the local channels array
    // ------------------
    int lower_board_base_channel = base_board.GetTCNum();
    int upper_board_base_channel = lower_board_base_channel + 512;

    for (c = iterator.Start(); !iterator.Done(); c = iterator.Next()) {
        if(c < 512) { // goes to the lower half of the channels array
	    if((c - ( c % 16)) == lower_board_base_channel) {
		channels[c%16].pinnum = iterator.PinIndex();
		channels[c%16].site = iterator.Site();
		channels[c%16].present = TRUE;

		if (lower_stream1_site == ev_NoSite) lower_stream1_site = iterator.Site();
		else if (lower_stream1_site != iterator.Site()) multiSite = TRUE;
		pinFound = TRUE;
	    }
	}
	else { // goes to the upper half of channels array
	    if((c - ( c % 16)) == upper_board_base_channel){
		channels[16 + c%16].pinnum = iterator.PinIndex();
		channels[16 + c%16].site = iterator.Site();
		channels[16 + c%16].present = TRUE;

		if (lower_stream1_site == ev_NoSite) lower_stream1_site = iterator.Site();
		else if (lower_stream1_site != iterator.Site()) multiSite = TRUE;
		pinFound = TRUE;
	    }
	}
    }

    if (!pinFound)
    {
    	UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Internal Error: Failed to find any send pin on this board in (FxWaveformMemory::ExpandSerialDataForFX2).", NULL, __FILE__, __LINE__);
    	return MSD_ALLOCATION_FAILED;
    }	 

    // ------------------
    // (2)  fill dataArray and may be also dataArray2 to be loaded to HW by LoadDirect() later
    // ------------------

    ev_multi_boolean site_using_lower_stream1 = false;
    ev_multi_boolean site_using_upper_stream1 = false;

    if (longword == false) { // word array process
	unsigned short vectorSize = BITTOWORD (width);
	unsigned int count = word_count * vectorSize;

	// fill dataArray with data from lower stream1 site
	for (l = 0; l < count; l++) {
	    ev_multi_int32 m_vector = ZipArray[l];
	    dataArray[l] = m_vector[lower_stream1_site];
	}

	site_using_lower_stream1[lower_stream1_site] = true;

	if (multiSite) {

	    for ( c = 0; c < 32; c++ ) {
		if ( !channels[c].present ) continue;

		ev_SiteNumber currentSite = channels[c].site;
		bool site_data_equal = true;
		// if currentSite is not part of lower_stream1 or upper_stream1 yet
		if (!site_using_lower_stream1[currentSite] && !site_using_upper_stream1[currentSite]) {
		    // first see if this site data equals to lower stream1 data
		    for (l = 0; l < count; l++) {
			ev_multi_int32 m_vector = ZipArray[l];
			if (m_vector[lower_stream1_site] != m_vector[currentSite]) {
			    site_data_equal = false;
			    break;
			}	 
		    }
		    if(site_data_equal) {
			site_using_lower_stream1[currentSite] = true;
		    }
		    else { // if site data does not equal to the data from "lower_stream1_site"
			if(upper_stream1_site == ev_NoSite) { // if this is the first upper stream1 site
			    site_using_upper_stream1[currentSite] = true;
			    upper_stream1_site = currentSite;
			    // fill dataArray2 with data from currentSite
			    for (l = 0; l < count; l++) {
				ev_multi_int32 m_vector = ZipArray[l];
				dataArray2[l] = m_vector[currentSite];
			    }
			}
			else { // if upper stream1 already have sites assigned to it, and we already know the currentSite is not part of upper stream1 yet
			    site_data_equal = true;
			    // now we see if currentSite data equals to upper stream1 data
			    for (l = 0; l < count; l++) {
				ev_multi_int32 m_vector = ZipArray[l];
				if (m_vector[upper_stream1_site] != m_vector[currentSite]) {
				    site_data_equal = false;
				    break;
				}	 
			    }
			    if(site_data_equal) {
				site_using_upper_stream1[currentSite] = true;
			    }
			    else {
				sprintf(traceBuf, "Since site %d, site %d and site %d of pin \"%s\" share the same FX2 board, there can be only two sets of site specific serial send data",
					currentSite, lower_stream1_site, upper_stream1_site, EV_NS(pins.GetName()));
			            UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
				return MSD_ALLOCATION_FAILED;
			    }
			}
		    } // if currentSite data does not equal to the data from "lower_stream1_site"
		} // if currentSite is not part of lower_stream1 or upper_stream1  yet
	    } // for each of the 32 channels
	} // if multisite
    } // if not longword
    else if (longword == true) { // long word array process

	// copy data from "ZipArray" to "dataArray" for site "lastSite"
	CopyLongWordSerialDataForOneSite(dataArray, ZipArray, lower_stream1_site, word_count, width, msb_first);

	site_using_lower_stream1[lower_stream1_site] = true;

	if (multiSite) {

	    unsigned int vector_size = BITTOLWORD (width); // how many 32bit words each "vector", user's word, contains

	    for ( c = 0; c < 32; c++ ) {
		if ( !channels[c].present ) continue;

		ev_SiteNumber currentSite = channels[c].site;
		bool site_data_equal = true;
		// if currentSite is not part of lower_stream1  or upper_stream1  yet
                if (!site_using_lower_stream1[currentSite] && !site_using_upper_stream1[currentSite]) {
		    // first see if this site data equals to lower stream1 data
		    for (l = 0; l < word_count*vector_size; l++) {
			ev_multi_int32 m_vector = ZipArray[l];
			if (m_vector[lower_stream1_site] != m_vector[currentSite]) {
			    site_data_equal = false;
			    break;
			}	 
		    }
		    if(site_data_equal) {
			site_using_lower_stream1[currentSite] = true;
		    }
		    else { // if site data does not equal to the data from "lower_stream1_site"
			if(upper_stream1_site == ev_NoSite) { // if this is the first upper stream1 site
			    site_using_upper_stream1[currentSite] = true;
			    upper_stream1_site = currentSite;

			    // fill dataArray2 with data from currentSite
			    CopyLongWordSerialDataForOneSite(dataArray2, ZipArray, currentSite, word_count, width, msb_first);
			}
			else { // if upper stream1 already have sites assigned to it, and we already know the currentSite is not part of upper stream1 yet
			    site_data_equal = true;
			    // now we see if currentSite data equals to upper stream1 data
			    for (l = 0; l < word_count*vector_size; l++) {
				ev_multi_int32 m_vector = ZipArray[l];
				if (m_vector[upper_stream1_site] != m_vector[currentSite]) {
				    site_data_equal = false;
				    break;
				}	 
			    }
			    if(site_data_equal) {
				site_using_upper_stream1[currentSite] = true;
			    }
			    else {
				sprintf(traceBuf, "Since site %d, site %d and site %d of pin \"%s\" share the same FX2 board, there can be only two sets of site specific serial send data",
					currentSite, lower_stream1_site, upper_stream1_site, EV_NS(pins.GetName()));
				            UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
				return MSD_ALLOCATION_FAILED;
			    }
			}
		    } // if currentSite data does not equal to the data from "lower_stream1_site"
		} // if currentSite is not part of lower_stream1 or upper_stream1 yet
	    } // for each of the 32 channels
	} // if multisite
    } // if longword

    // ------------------
    // (3) save the information about which channel uses which stream into the waveFxWaveformSerialRegSendSlotMapArray
    // ------------------
    slotMap.present = true;
    slotMap.is_fx2 = true;

    for ( c = 0; c < 32; c++ ) {
	if ( !channels[c].present ) continue;

	ev_SiteNumber currentSite = channels[c].site;

	if(site_using_lower_stream1[currentSite]) {
	    slotMap.lower_stream1_channel_mask |= (1<<c);
	}
	else if(site_using_upper_stream1[currentSite]) {
	    slotMap.upper_stream1_channel_mask |= (1<<c);
	}
    }

    return MSD_OK;
}


const FxWaveformSlotMap16* FxWaveform::GetSlotMap16()
{
    if (!slotMap16) {
        MSD_STATUS sts = CreateSlotMap16();
        if (sts != MSD_OK) {
            sprintf(traceBuf, "Error creating PEC FX slot map for waveform \"%s\".", GetName());
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
        }
    }
    return slotMap16;
}

MSD_STATUS FxWaveform::CreateSlotMap16()
{
    if (pgid == EV_Pgid::NIL || (int)pgid == TR_NULL_PIN || !pgid.Valid() || pgid.NumPins() == 0) {
        return MSD_ERROR;
    }

    if (slotMap16)
        delete slotMap16;

    slotMap16 = new FxWaveformSlotMap16;
    memset(slotMap16, 0, sizeof(FxWaveformSlotMap16));

    ev_SiteInfo sites(MSDGetSiteInfo(MSD_LOADED_SITES));
    ev_SiteIterator siteIter(sites);
    int numPins = pgid.NumPins();
    MsdPinIterator i(pgid);
    int chan, bitIndex, slotIndex, vSlot;
    for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) {
        FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
        slotIndex = 0;
        siteMap.numSlots = 0;
        siteMap.naturalOrder = true;
        for (i.Start(); !i.Done(); i.Next()) {
            chan = i.Pin().GetTCNum(site);
            if (chan < 0) 
                continue;
            
            vSlot = (PEC_BASE_CHAN(chan) / Num_MSD_Pins_per_PEC)&Num_MSD_Slot_Mask;
            for (slotIndex = 0; slotIndex < siteMap.numSlots; slotIndex++) {
                if (siteMap.virtSlot[slotIndex] == vSlot)
                    break;                
            }
            if (slotIndex == siteMap.numSlots) {
                // found new slot on this site
                siteMap.virtSlot[slotIndex] = vSlot;
                siteMap.physSlot[slotIndex] = msd_GetPecPhysicalSlot(vSlot);
                siteMap.numSlots++;
            }

            bitIndex = numPins - i.PinIndex() - 1;
            siteMap.naturalOrder = siteMap.naturalOrder && (bitIndex == chan % 16) && (slotIndex == 0);
            siteMap.bitMap[bitIndex] = (1 << (chan % 16));
            siteMap.slotOffset[bitIndex] = slotIndex;
            siteMap.bitVSlot[bitIndex] = vSlot;
            siteMap.mask |= siteMap.bitMap[bitIndex]; // used only if numSlots == 1
        }
    }
    return MSD_OK;
}

FxWaveformSerialRegSendSlotMapArray* FxWaveform::GetSerialRegSendSlotMapArray()
{
    if (!serialRegSendSlotMap) {
        MSD_STATUS sts = InitSerialRegSendSlotMapArray();
        if (sts != MSD_OK) {
            sprintf(traceBuf, "Error creating PEC FX serial send slot map array for waveform \"%s\".", GetName());
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
        }
    }
    return serialRegSendSlotMap;
}

MSD_STATUS FxWaveform::InitSerialRegSendSlotMapArray()
{
    if (pgid == EV_Pgid::NIL || (int)pgid == TR_NULL_PIN || !pgid.Valid() || pgid.NumPins() == 0) {
        return MSD_ERROR;
    }

    if (!serialRegSendSlotMap) {
	serialRegSendSlotMap = new FxWaveformSerialRegSendSlotMapArray;
    }

    // initialize the slot maps
    memset(serialRegSendSlotMap, 0, sizeof(FxWaveformSerialRegSendSlotMapArray));
    for (int i = 0; i < Num_MSD_PECs; i++) {
	FxWaveformSerialRegSendSlotMap& slotMap = serialRegSendSlotMap->serial_regsend_slot_map[i];
	slotMap.present = false;
    }

    return MSD_OK;
}

const FxWaveformSerialCaptureSlotMapArray* FxWaveform::GetSerialCaptureSlotMapArray()
{
    if (!serialCaptureSlotMap) {
        MSD_STATUS sts = CreateSerialCaptureSlotMapArray();
        if (sts != MSD_OK) {
            sprintf(traceBuf, "Error creating PEC FX serial capture slot map array for waveform \"%s\".", GetName());
                        UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
        }
    }
    return serialCaptureSlotMap;
}

MSD_STATUS FxWaveform::CreateSerialCaptureSlotMapArray()
{
    if (pgid == EV_Pgid::NIL || (int)pgid == TR_NULL_PIN || !pgid.Valid() || pgid.NumPins() == 0) {
        return MSD_ERROR;
    }

    if (!serialCaptureSlotMap) {
	serialCaptureSlotMap = new FxWaveformSerialCaptureSlotMapArray;
    }

    // initialize the slot maps
    memset(serialCaptureSlotMap, 0, sizeof(FxWaveformSerialCaptureSlotMapArray));
    for (int i = 0; i < Num_MSD_PECs; i++) {
	FxWaveformSerialCaptureSlotMap& slotMap = serialCaptureSlotMap->serial_capture_slot_map[i];
	slotMap.present = false;
	slotMap.stream1_channel = TR_NULL_PIN;
	slotMap.stream2_channel = TR_NULL_PIN;
    }

    MsdChannelIterator citer(pgid, MSD_LOADED_SITES);  // Channel iterator

    for (citer.Start(); !citer.Done(); citer.Next()) {

	unsigned short channel = citer.Channel();

	// which board is this channel on?
	int bdnum = PEC_IDX_FROM_CHAN(channel); // 0-31 for 32 boards

	// get the slot map for this board
	FxWaveformSerialCaptureSlotMap& slotMap = serialCaptureSlotMap->serial_capture_slot_map[bdnum];
	if(!slotMap.present) {
	    slotMap.present = true;
	    slotMap.is_fx2 = IsFx2Board(channel) || IsHSBoard(channel);;
	}

	if(slotMap.is_fx2) { // FX2 or FXHS
	    if(slotMap.stream1_channel == TR_NULL_PIN) {
		slotMap.stream1_channel = channel;
	    }
	    else if (slotMap.stream2_channel == TR_NULL_PIN) {
		slotMap.stream2_channel = channel;
	    }
	    else {
		sprintf(traceBuf, "Failed to assign a serial capture stream to pin \"%s\". At most two serial capture streams can be on one FX2 board.", EV_NS(pgid.GetName()));
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
		return MSD_ALLOCATION_FAILED;
	    }
	}
	else { // FX1
	    if(slotMap.stream1_channel == TR_NULL_PIN) {
		slotMap.stream1_channel = channel;
	    }
	    else {
		sprintf(traceBuf, "Failed to assign a serial capture stream to pin \"%s\". There can only be one serial capture stream on an FX1 board.", EV_NS(pgid.GetName()));
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, traceBuf, NULL, __FILE__, __LINE__);
		return MSD_ALLOCATION_FAILED;
	    }
	}
    }

    return MSD_OK;
}

// size of the whole waveform
const unsigned int FxWaveform::GetSize() const 
{ 
    if((mode & (FXWAVE_PARALLEL|FXWAVE_SEND)) == (FXWAVE_PARALLEL|FXWAVE_SEND))
    {
	return length;
    }
    else 
    {
	// for serial capture
	return length * BITTOBYTE(width);
    }
}

// how many 16 bit chunks a data entry in the waveform is made of     
const unsigned short  FxWaveform::GetVectorSize () const 
{ 
    if((mode & (FXWAVE_PARALLEL|FXWAVE_SEND)) == (FXWAVE_PARALLEL|FXWAVE_SEND))
    {
	return BITTOBYTE(16); // isn't it just 1
    }
    else 
    {
	// for serial capture
	return BITTOBYTE(width);
    }
}

// Returns true if the board specified by "board" is okay for histogramming.
// Currently, only the PECFX is certified for histogramming.  This function
// will chage as other board types are certified for histogramming.
static boolean IsHistogramOkChan(int chan)
{
  boolean retval = false;
  evTestChAttr *pconf = EV_CURTP -> GetTesterChannelAttr (chan);
  if(NULL != pconf) {
    // returns true if chan is a PECFX (FX1)
    if((pconf->IsAttrFlagSet(evAttr_PECFX)) == true) {
      retval = true;
    }
  }
  return retval;
}



static void ev_CreateInvalidHWError (const EV_Pgid & pins, char *hwErrorMsg)
{
  evTestChAttrFilter InvalidHWFilter (evAttr_PECFX, evAttr_PECHV, evAttr_PECHS, evAttr_PECHD,
				      evAttrFilterMatchesAny);
  MsdChannelIterator ChanIter (pins, MSD_LOADED_SITES);
  char FXTypeBuff[256];
  for (ChanIter.Start(); !ChanIter.Done(); ChanIter.Next()) {
    int channel = ChanIter.Channel();
    const evTestChAttr *attr = EV_CURTP -> GetTesterChannelAttr (channel);
    if (attr != NULL) {
      if (attr->IsAttrFlagSet (evAttr_PECFX) == true) {
	sprintf (FXTypeBuff, "FX1");
      }
      else if (attr->IsAttrFlagSet (evAttr_PECHV) == true) {
	sprintf (FXTypeBuff, "FXHV");
      }
      else if (attr->IsAttrFlagSet (evAttr_PECHS) == true) {
	sprintf (FXTypeBuff, "FXHS");
      }
      else if (attr->IsAttrFlagSet (evAttr_PECHD) == true) {
	sprintf (FXTypeBuff, "FXHD");
      }
      else {
	sprintf (FXTypeBuff, "Unknown");
      }
    }
    else {
      sprintf (FXTypeBuff, "Unknown");
    }
    EV_Pgid pin = ChanIter.Pin();
    sprintf (hwErrorMsg, "  %-26s  %4d  %7d  %10s\n", EV_NS(pin.GetName()),
	     ChanIter.Site(), channel, EV_NS(FXTypeBuff));
  }
}

static int GetHistogramBaselineAndReqPec(const EV_Pgid & pins)
{
  // Check Baseline, must be >= 4 for histogramming
  int BaseLine = ev_ts->UserConfig.GetMinBaselineFoundByBoardtype(EVb_PECFX);
  if(BaseLine == -1) {
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, "Real Time Histogram is only supported on FX1 digital but no PECFX boards are installed.", NULL, __FILE__, __LINE__);
    return HIST_BLRP_UNSUPPORTED_HW;
  }

  if(BaseLine < 4) {
    EV_String errorStr;
    errorStr.sprintf("Hardware baseline does not support Real Time Histogram. A hardware\n");
    errorStr += "PECFX board baseline of 4 or greater is required. Please see the transcript for\n";
    errorStr += "additional information.";
    UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
    return HIST_BLRP_BASELINE_ERROR;
  }

  // Check PEC type, currently must be PECFX (FX1) for histogramming
  boolean BoardChecked[CH_NUM_CARDS];
  memset(BoardChecked, (char)0, (sizeof(boolean) * CH_NUM_CARDS));

  MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);

  for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
    // We only need to check a PEC once
    if(false == BoardChecked[chan / 16]) {
      if(false == IsHistogramOkChan(chan)) {
          char hwErrorMsg[256];
          ev_CreateInvalidHWError(pins, hwErrorMsg);
          EV_String errorStr;
          errorStr.sprintf ("Real Time Histogram is only supported on FX1 digital. Please see\n");
          errorStr += "below for additional information.\n";
          errorStr += "  Pin                          Site   Channel   FX Digital\n";
          errorStr += "----------------------------------------------------------\n";
          errorStr += hwErrorMsg;
          UTL_ReportError (UTL_ERR_GENERIC_WARNING, errorStr.getString (), NULL, __FILE__, __LINE__);
	return HIST_BLRP_UNSUPPORTED_HW;
      }
      BoardChecked[chan / 16] = true;
    }
  }

  return HIST_BLRP_OK;
}

// Enhanced capture regcap bit manipulation is only possible on regcap boards 
// with a regrev or 44 or greater.  This regrev corresponds to PECFX board baseline 3.
// If PECFX board baseline is -1 then no PECFX boards are installed and enhanced capture
// setups may be be allowed for PECHS and PECHD which are supported for all baselines.
// If PECFX board baseline is less than 3, enhanced capture setups must be disallowed.
static boolean EnhancedCaptureSetupOk(void)
{
  int BaseLine = ev_ts->UserConfig.GetMinBaselineFoundByBoardtype(EVb_PECFX);
  if(BaseLine < 0) return true; // no PECFX boards installed
  if(BaseLine < 3) return false; // found 1 or more PECFX boards at baseline < 3
  return true; // all installed PECFX boards are at baseline 3 or greater
}


/* ---------------------------------------------------------------------------------------------------------------*/

bool FxWaveform::Check_HW_fix_of_switch_on_size ()
{    
    bool rtn_value = false;

    // Read the PECFX board baseline number
    int BL_no = ev_ts->UserConfig.GetMinBaselineFoundByBoardtype(EVb_PECFX); 

    if (BL_no >= 4) {  // If Baseline >= 4, "switch on size" hardware fix is supported.
	rtn_value = true;
    }
    else if (BL_no < 0) {  // No PECFX boards installed. HW fix is present for other boards for all baselines.
	rtn_value = true;
    }
    else { // 1 or more installed PECFX boards has a baseline < 4
	rtn_value = false;
    }

    return rtn_value;
}

/* ---------------------------------------------------------------------------------------------------------------*/
