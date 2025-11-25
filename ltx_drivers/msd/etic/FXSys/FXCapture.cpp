#include <UTLErrorHandlerSA.hxx>
#include <sstream>
#include <etic/EVe_VXControl.hxx>
#include "FXCapture.h"
#include "EVm_WriteReg.h"
#include "EVm_ReadReg.h"
#include "EVm_Iterator.h"
#include "EVm_ChanMap.h"
#include "EVm_BaselineInfo.h"
#include <IDriver.h>
#include "VirtualSlotTable.h"

#define OLD_DEBUG false


// For dual stream serial capture
static void CopyOneSerialStreamDataToUnsigned32Array(const unsigned16 *src, 
						     unsigned32 *dest, 
						     const unsigned int length, // length at destination
						     const unsigned int width, 
						     bool is_LSB, 
						     bool is_stream1)
{
    unsigned int vector_size_in_8bit_word = (width + 7)/8;
    unsigned int vector_size_mod_4 = vector_size_in_8bit_word % 4;

    if(is_stream1) {
	if (is_LSB) {
	    unsigned int src_idx = 0;
	    for(unsigned int idx = 0; idx < length; idx++) {
		for(unsigned int vec_idx = 0; vec_idx < vector_size_in_8bit_word - vector_size_mod_4; vec_idx += 4, src_idx += 4)
		{
		    *dest++ = src[src_idx] & 0xff | ((src[src_idx + 1] & 0xff) << 8) | ((src[src_idx + 2] & 0xff) << 16) | (src[src_idx + 3] << 24);
		}
		switch(vector_size_mod_4) { 
		case 3:
		    *dest++ = src[src_idx] & 0xff | ((src[src_idx + 1] & 0xff) << 8) | ((src[src_idx + 2] & 0xff) << 16);
		    src_idx += 3;
		    break;
		case 2:
		    *dest++ = src[src_idx] & 0xff | ((src[src_idx + 1] & 0xff) << 8);
		    src_idx += 2;
		    break;
		case 1:
		    *dest++ = src[src_idx++] & 0xff;
		    break;
		}
	    }
	}
	else { //MSB first
	    unsigned int src_idx = vector_size_in_8bit_word;
	    for(unsigned int idx = 0; idx < length; idx++) {
		for(unsigned int vec_idx = 0; vec_idx < vector_size_in_8bit_word - vector_size_mod_4; vec_idx += 4, src_idx -= 4)
		{
		    *dest++ = src[src_idx - 1] & 0xff | ((src[src_idx - 2] & 0xff) << 8) | ((src[src_idx - 3] & 0xff) << 16) | (src[src_idx - 4] << 24);
		}
		switch(vector_size_mod_4) { 
		case 3:
		    *dest++ = src[src_idx - 1] & 0xff | ((src[src_idx - 2] & 0xff) << 8) | ((src[src_idx - 3] & 0xff) << 16);
		    src_idx -= 3;
		    break;
		case 2:
		    *dest++ = src[src_idx - 1] & 0xff | ((src[src_idx - 2] & 0xff) << 8);
		    src_idx -= 2;
		    break;
		case 1:
		    *dest++ = src[--src_idx] & 0xff;
		}
		src_idx += (vector_size_in_8bit_word << 1);
	    }
	}
    }
    else { // stream2
	if (is_LSB) {
	    unsigned int src_idx = 0;
	    for(unsigned int idx = 0; idx < length; idx++) {
		for(unsigned int vec_idx = 0; vec_idx < vector_size_in_8bit_word - vector_size_mod_4; vec_idx += 4, src_idx += 4)
		{
		    *dest++ = src[src_idx] >> 8 | (src[src_idx + 1] & 0xff00) | ((src[src_idx + 2] & 0xff00) << 8) | ((src[src_idx + 3] & 0xff00)<< 16);
		}
		switch(vector_size_mod_4) { 
		case 3:
		    *dest++ = src[src_idx] >> 8 | (src[src_idx + 1] & 0xff00) | ((src[src_idx + 2] & 0xff00) << 8);
		    src_idx += 3;
		    break;
		case 2:
		    *dest++ = src[src_idx] >> 8 | (src[src_idx + 1] & 0xff00);
		    src_idx += 2;
		    break;
		case 1:
		    *dest++ = src[src_idx++] >> 8;
		    break;
		}
	    }
	}
	else { //MSB first
	    unsigned int src_idx = vector_size_in_8bit_word;
	    for(unsigned int idx = 0; idx < length; idx++) {
		for(unsigned int vec_idx = 0; vec_idx < vector_size_in_8bit_word - vector_size_mod_4; vec_idx += 4, src_idx -= 4)
		{
		    *dest++ = src[src_idx - 1] >> 8 | (src[src_idx - 2] & 0xff00) | ((src[src_idx - 3] & 0xff00) << 8) | ((src[src_idx - 4] & 0xff00) << 16);
		}
		switch(vector_size_mod_4) { 
		case 3:
		    *dest++ = src[src_idx - 1] >> 8 | (src[src_idx - 2] & 0xff00) | ((src[src_idx - 3] & 0xff00) << 8);
		    src_idx -= 3;
		    break;
		case 2:
		    *dest++ = src[src_idx - 1] >> 8 | (src[src_idx - 2] & 0xff00);
		    src_idx -= 2;
		    break;
		case 1:
		    *dest++ = src[--src_idx] >> 8;
		    break;
		}
		src_idx += (vector_size_in_8bit_word << 1);
	    }
	}
    }
}

// SPR127656 - reading capture memory cause CAPCNL's busy bit to be set. We used a
// multisite static variable "require_capture_busy_check" to work around the problem.
static ev_multi_boolean require_capture_busy_check = true;
#define CAPCNL_BUSY  (0x80000000)
MSD_STATUS IsCaptureMemoryReadyForRead(const char *wavename, const EV_Pgid& pins)
{
    MSD_STATUS sts = MSD_OK;
    std::ostringstream oss;
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);
    
    // if we are reading first time after execution, make sure CAPCNL busy bit is off
    oss << "Capture sub-system busy for "; 
    ev_multi_int32 Value;
    Value = msd_read_int (CAPCNL, pins);
    for (int chksite = siteIter.Start(); !siteIter.Done(); chksite = siteIter.Next()) {
	if(require_capture_busy_check[chksite] && (CAPCNL_BUSY == (Value[chksite] & CAPCNL_BUSY))) {
            oss << "site" << chksite << " ";
	    sts = MSD_ERROR;
	}
    }

    if(sts != MSD_OK)
    {
        oss << ". Please check the result of \"wait for\" command to see if capture had been completed for waveform \"" << wavename << "\" for these sites.";
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, oss.str().c_str(), NULL, __FILE__, __LINE__);
	return sts;
    }

    // We can read capture memory now. Don't check CAPCNL bust bit again for the subsequent reads!
    for (int chksite = siteIter.Start(); !siteIter.Done(); chksite = siteIter.Next()) {
	require_capture_busy_check[chksite] = false;
    }

    return MSD_OK;
}

// Inhibit the Capture system if the pattern is still running 
// i.e do not allow any capture data to be written to the memory.
const int CAP_INHIBIT_SETTLE_CYCLES = 96; 
void InhibitCapture(const EV_Pgid& boards) 
{
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);
    ev_multi_int32 orig_tssmode, cur_tssmode, orig_tstca, cur_tstca;
    MsdPinIterator i(boards);
    const EV_Pgid& firstPin = i.Start();

    orig_tssmode = msd_read_int(_TSSMODE16, firstPin);
    for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) {
	if (orig_tssmode[site] & EVr_AC_BUSY_BIT) {
	    msd_write_int(CAPCNL, boards, 0xC00);
	    orig_tstca = msd_read_int (_TSTCA16, firstPin);
	    cur_tstca[site] = orig_tstca[site];
	    while ((cur_tstca[site] - orig_tstca[site]) < CAP_INHIBIT_SETTLE_CYCLES) {
		cur_tssmode = msd_read_int(_TSSMODE16, firstPin);
		// check if pattern stopped or in keep alive mode
		if (((cur_tssmode[site] & EVr_AC_BUSY_BIT) == 0) || ((cur_tssmode[site] & EVr_AC_KAP_BUSY) == EVr_AC_KAP_BUSY))
		    break;
		cur_tstca = msd_read_int (_TSTCA16, firstPin);
	    }
	    break;   // Needs to wait for pipeline cycle once.
	}
    }
}

// Disables all RegCap capture modes on the board specified by "board"
// This function MUST receive a channel pgid
static void DisableCaptureModes(const EV_Pgid& board, boolean isd3g = false)
{
  int tester_chan = (int)board - EV_MAX_POSSIBLE_PINS;
  int base_board = PEC_BASE_FROM_CHAN(tester_chan);
  msd_write_int (CAPHCNL, EVm_ChannelToPgid(base_board), 0x00000040);       // Disable Histogram Capture
  msd_write_int (CAPMCNL, EVm_ChannelToPgid(base_board), 0x00000020);       // Disable MTO Capture

  if(true == isd3g) {
    msd_write_int (CAPRCNL, EVm_ChannelToPgid(tester_chan), 0x00000080);      // Called by DigRF3G Arm, just clear this lane
  }
  else {
    msd_write_int (CAPRCNL, EVm_ChannelToPgid(base_board +  0), 0x00000080);  // Called by any other Arm, clear all lanes
    msd_write_int (CAPRCNL, EVm_ChannelToPgid(base_board +  4), 0x00000080);
    msd_write_int (CAPRCNL, EVm_ChannelToPgid(base_board +  8), 0x00000080);
    msd_write_int (CAPRCNL, EVm_ChannelToPgid(base_board + 12), 0x00000080);
  }
}

/////////////////////////////////////////////////////////////////////////////////
// Implementation of Non Mux Mode CaptureMemory class
/////////////////////////////////////////////////////////////////////////////////
const unsigned int CaptureMemory::MemoryMask () const
{
	return FXWAVE_CAPTURE;
}

const unsigned int CaptureMemory::MemoryDepth () const
{
	return CAPTURE_SIZE;
}

CaptureMemory::CaptureMemory () : FxWaveformMemory ()
{
    InitMemory();
}


MSD_STATUS CaptureMemory::DefineParallel ( 
					  const char * wavename, const EV_Pgid& pins, 
					  const unsigned int length, boolean IsMuxUsed 
					 )
{
  const int MuxMode = 1;
  FxWaveform * wave = new FxWaveform;

  MSD_STATUS status = wave->Define (wavename, pins, FXWAVE_PARALLEL|FXWAVE_CAPTURE, pins.NumPins(), length);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;

  }

  EnhancedCaptureSetup * ecdef = new EnhancedCaptureSetup(*this, wave, pins, MuxMode, length);
  if((MSD_OK == ecdef->GetDefStatus()) && !IsMuxUsed) {
    wave->SetEnhCapSetup(ecdef);
  }
  else {
    // If an error occurred we don't need to about the define, but we will use the old style
    // capture definition rather than this enhanced one.  This will also be the case if MuxMode
    // is x2 or x4
    delete ecdef;
    ecdef = NULL;
    wave->SetEnhCapSetup(ecdef);

    FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
    status = cdef->Init(*this, pins, length, MuxMode);

    if (status != MSD_OK) {
      delete wave;
      wave = NULL;
      delete cdef;
      cdef = NULL;
      return status;
    }

    wave->SetMuxCaptureDef(cdef);
  }

  status = Define (wave);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }
	
  if (pins.NumPins() <= 16) {
    wave->CreateSlotMap16();
  }
	
  return MSD_OK;
}

MSD_STATUS CaptureMemory::DefineSerial (
	const char * wavename, const EV_Pgid& pins, 
	const unsigned int length, const unsigned short width,
					const boolean msb, boolean IsMuxUsed 
				       )
{
  const int MuxMode = 1;
  FxWaveform * wave = new FxWaveform;

  MSD_STATUS status = wave->Define (wavename, pins, 
				    ((msb)?FXWAVE_SERIAL_MSB:FXWAVE_SERIAL_LSB)|FXWAVE_CAPTURE, width, length);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
  status = cdef->Init(*this, pins, length, width, msb, MuxMode);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    delete cdef;
    cdef = NULL;
    return status;
  }

  wave->SetMuxCaptureDef(cdef);

  status = Define (wave);
  
  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }

  if (pins.NumPins() <= 16) {
    wave->CreateSlotMap16();
  }

  status = wave->CreateSerialCaptureSlotMapArray(); // do serial capture stream assignment
  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  return MSD_OK;
}

MSD_STATUS CaptureMemory::GetMuxMode(const char * wavename, int & MuxMode)
{
  MuxMode = 1;

  if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
  FxWaveform * wave = GetWaveform (wavename);
  if (!wave) return MSD_UNKNOWN_WAVEFORM;

  MuxMode = wave->GetMuxMode();

  return MSD_OK;
}

MSD_STATUS CaptureMemory::SetMuxMode(const char * wavename, int MuxMode)
{  
  if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
  FxWaveform * wave = GetWaveform (wavename);
  if (!wave) return MSD_UNKNOWN_WAVEFORM;

  wave->SetMuxMode(MuxMode);
  return MSD_OK;
}

MSD_STATUS CaptureMemory::Clear ( const char * wavename )
{
    FxWaveform * wave = Free (wavename);

    if (wave == NULL) {
        EV_String errorStr;
        errorStr.sprintf("Unknown waveform: \"%s\" (CaptureMemory::Clear).", wavename);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }

    // Clear the RunTime system for Capture 32-bit DVM mode data.
    wave -> ClearRunTimeCache ();

    delete wave;
    wave = NULL;
    return MSD_OK;
}


MSD_STATUS FxWaveformMemory::EnhRead32 (const char                 * wavename, 
				     EnhancedCaptureSetup       * ecapSetup, 
				     const unsigned int          offset, 
				     const unsigned int          length, 
				     unsigned32                 * data, 
				     unsigned32                 * data2,
				     const unsigned int          dataLength)
{
  if (!wavename || wavename == 0 || wavename[0] == '\0') {
    return MSD_BAD_PARAM;
  }

  FxWaveform * wave = GetWaveform (wavename);
  
  if (!wave) {
    return MSD_UNKNOWN_WAVEFORM;
  }

  MSD_STATUS sts = MSD_OK;

  unsigned int startAddrAdj = (wave->GetAddress() + offset * wave->GetVectorSize() & 0xFFFFFFFC); // adjust for 4 vector boundary
  ev_SiteInfo Sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
  ev_SiteIterator sIter(Sites);
  unsigned int adjlength = length + ((0 == (length % 2)) ? 0 : 1);  // If length is odd, make adjlength even
  unsigned int dl_ptr = 0;
  int numpins = wave->GetPins().NumPins();
  boolean Is32PinCaptureMode = ecapSetup->GetIs32PinCaptureMode();

  MsdChannelIterator chIter(wave->GetPins(), MSD_ACTIVE_SITES);
  EV_Pgid tmp_pgid = GetBaseBoards(wave->GetPins());
  MsdPinIterator boards(tmp_pgid);
  CapSetupModes mode = ecapSetup->GetCapSetupMode();
  switch(mode) {
  case C_SITE_PER_BD_SETUP:
    {
      unsigned16 * dbuf = new unsigned16[adjlength * ((Is32PinCaptureMode) ? 2 : 1)];

      // Because we may be reading an odd length the last word of dbuf may be unwritten, but we need to make sure
      // it has a valid value when copied to user data
      dbuf[adjlength - 1] = 0;

      for(boards.Start(); !boards.Done(); boards.Next()) {
	int pslot = msd_GetPecPhysicalSlot((boards.Pin().GetTCNum()) / 16);
	BurstReadOneBoard(pslot, startAddrAdj, (adjlength * ((Is32PinCaptureMode) ? 2 : 1)), dbuf);
	if(Is32PinCaptureMode) {
	  for(unsigned int idx = 0; idx < adjlength * 2; idx += 2) {
	    data[dl_ptr++] = dbuf[idx] | (dbuf[idx + 1] << 16);
	  }
	}
	else {
	  for(unsigned int idx = 0; idx < adjlength; ++idx) {
	    data[dl_ptr++] = dbuf[idx];
	  }
	}
      }
      delete [] dbuf;
    }
    break;

  case C_SITE_PER_BD_SET_SETUP_16B16P:
  case C_SITE_PER_BD_SET_SETUP_16B32P:
  case C_SITE_PER_BD_SET_SETUP_32B:
    {
      unsigned int * ListOfBds          = ecapSetup->GetBdList();
      int            NumBds             = ecapSetup->GetNumBoards();
      boolean        Is32PinCaptureMode = ecapSetup->GetIs32PinCaptureMode();
      unsigned16  ** dbufs              = new unsigned16 * [NumBds];
      for(int idx = 0; idx < NumBds; ++idx) {
	dbufs[idx] = new unsigned16[adjlength * ((Is32PinCaptureMode) ? 2 : 1)];
	int pslot = msd_GetPecPhysicalSlot(ListOfBds[idx]);
	BurstReadOneBoard(pslot, startAddrAdj, (adjlength * ((Is32PinCaptureMode) ? 2 : 1)), dbufs[idx]);
      }

      int SiteIdx = 0;
      for (int site = sIter.Start(); !sIter.Done(); site = sIter.Next()) {
	int            dstidx     = SiteIdx * length; 
	unsigned int * BdList     = ecapSetup->GetSiteBdList(site);
	int            SiteNumBds = ecapSetup->GetSiteNumBds(site);
	if(mode == C_SITE_PER_BD_SET_SETUP_32B) {
	  for(unsigned int srcidx = 0, srcidx2 = 0; srcidx < length; ++srcidx, srcidx2+=2) {
	    data[dstidx + srcidx] = 0;
	    for(int bdidx = 0; bdidx < SiteNumBds; ++bdidx) {
	      data[dstidx + srcidx] |= dbufs[BdList[bdidx]][srcidx2];
	      data[dstidx + srcidx] |= (dbufs[BdList[bdidx]][srcidx2 + 1] << 16);
	    }
	  }
	}
	else if(mode == C_SITE_PER_BD_SET_SETUP_16B32P) {
	  for(unsigned int srcidx = 0; srcidx < length; ++srcidx) {
	    data[dstidx + srcidx] = 0;
	    for(int bdidx = 0; bdidx < SiteNumBds; ++bdidx) {
	      data[dstidx + srcidx] |= (ecapSetup->GetIsDataShifted(ListOfBds[BdList[bdidx]])) ? (dbufs[BdList[bdidx]][srcidx] << 16) : dbufs[BdList[bdidx]][srcidx];
	    }
	  }
	}
	else if(mode == C_SITE_PER_BD_SET_SETUP_16B16P) {
	  for(unsigned int srcidx = 0; srcidx < length; ++srcidx) {
	    data[dstidx + srcidx] = 0;
	    for(int bdidx = 0; bdidx < SiteNumBds; ++bdidx) {
	      data[dstidx + srcidx] |= dbufs[BdList[bdidx]][srcidx];
	    }
	  }
	}
	++SiteIdx;
      }    // for(site)

      for(int idx = 0; idx < NumBds; ++idx) {
	delete [] dbufs[idx];
      }
      delete [] dbufs;

    }

    break;

  case C_MULTI_SITE_PER_BD_SETUP:
    {
      EnhancedCaptureBdDef bddef[CH_NUM_CARDS];
      int bdidx = 0;
      // First, read all capture data into buffers for all boards we are captureing on
      for(boards.Start(); !boards.Done(); boards.Next()) {
	bddef[bdidx].bdnum = boards.Pin().GetTCNum() / 16;
	bddef[bdidx].Is32PinCaptureMode = ecapSetup->GetIs32PinCaptureMode();
	bddef[bdidx].data = new unsigned16[adjlength * ((bddef[bdidx].Is32PinCaptureMode) ? 2 : 1)];

	int pslot = msd_GetPecPhysicalSlot(bddef[bdidx].bdnum);
	BurstReadOneBoard(pslot, startAddrAdj, (adjlength * ((bddef[bdidx].Is32PinCaptureMode) ? 2 : 1)), bddef[bdidx].data);
	++bdidx;
      }
      // Now that we have all of the data we will transfer the data from read buffers into the 
      // user supplied data buffer, one site at a time.
      bdidx = 0;
      while(-1 != bddef[bdidx].bdnum) {
	int dstptr, site, ofs;
	unsigned int srcptr, siteidx;
	unsigned32 mask;
	// First, 16 and 32 bit capture modes are handled differently
	// Is it 32 bit capture mode?
	if(bddef[bdidx].Is32PinCaptureMode) {
	  // It is 32 bit capture mode
 	  int NumSitesOnBoard = ecapSetup->GetNumSitesOnBd(bddef[bdidx].bdnum);
	  for(siteidx = 0; siteidx < ecapSetup->GetNumSitesOnBd(bddef[bdidx].bdnum); ++siteidx) {
	    site = ecapSetup->GetSiteList(bddef[bdidx].bdnum)[siteidx];
	    mask = ecapSetup->GetSiteChanMask(bddef[bdidx].bdnum, site);
	    ofs  = ecapSetup->GetSiteLsbOfs(bddef[bdidx].bdnum, site);
	    // calculate SiteIdx
	    int SiteIdx = 0;
	    for (int Site = sIter.Start(); !sIter.Done(); Site = sIter.Next()) {
		if(Site == site) break;
		SiteIdx++;
	    }
	    // use SiteIdx
	    dstptr = (length * SiteIdx);    
	    for(srcptr = 0; srcptr < (length * 2); srcptr += 2) {
	      unsigned32 ldata = bddef[bdidx].data[srcptr] | ((bddef[bdidx].data[srcptr + 1]) << 16);
	      data[dstptr++] = (ldata & mask) >> ofs;
	    }
	  }
	}
	else {
	  // It is 16 bit capture mode
	  for(siteidx = 0; siteidx < ecapSetup->GetNumSitesOnBd(bddef[bdidx].bdnum); ++siteidx) {
	    site = ecapSetup->GetSiteList(bddef[bdidx].bdnum)[siteidx];
	    mask = ecapSetup->GetSiteChanMask(bddef[bdidx].bdnum, site);
	    ofs  = ecapSetup->GetSiteLsbOfs(bddef[bdidx].bdnum, site);
	    // calculate SiteIdx
	    int SiteIdx = 0;
	    for (int Site = sIter.Start(); !sIter.Done(); Site = sIter.Next()) {
		if(Site == site) break;
		SiteIdx++;
	    }
	    // use SiteIdx
	    dstptr = (length * SiteIdx);  
	    for(srcptr = 0; srcptr < length; ++srcptr) {
	      data[dstptr++] = ((bddef[bdidx].data[srcptr] & mask) >> ofs);
	    }
	  }
	}

	++bdidx;
      }
    }
    break;

  case C_BIT_TWIZZLE_SETUP:
    {
    }
    break;

  default:
    {
    }
    break;
  }

  // Clear the DVM Mode check runtime for this waveform
  wave->ClearRunTimeCache();
  return sts;
}


MSD_STATUS FxWaveformMemory::SerialCaptureRead32(const char * wavename,
						 const unsigned int offset, 
						 const unsigned int length, 
						 unsigned32* data,  
						 const unsigned int dataLength,
						 unsigned int* firstWordOffset,
						 int mux_mode)
{
    if (!wavename || wavename == 0 || wavename[0] == '\0'|| !firstWordOffset) {
	return MSD_BAD_PARAM;
    }
  
    FxWaveform * wave = GetWaveform (wavename);
  
    if (!wave) {
	return MSD_UNKNOWN_WAVEFORM;
    }

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);
    EV_Pgid pins = wave->GetPins();

    int NumSites  = sites.NumberOfSites();

    // calculate how much memory locations we have to read
    unsigned int startAddr, adjStartAddr, memSize;
    ReadMemSize(wavename, offset, length, &memSize, NULL, &startAddr, &adjStartAddr);
    // allocate memory size that is two times of memSize, in case dual streams are used in capture
    unsigned16 * tmpData = new unsigned16[memSize *2];
    *firstWordOffset = startAddr - adjStartAddr;

    int wave_width = wave->GetWidth()/mux_mode;
    unsigned int vector_size_in_8bit_word = (wave_width + 7)/8;
    unsigned int vector_size = BITTOBYTE(wave_width); // how many memory locations each vector takes
    unsigned int vector_size_in_lword = BITTOLWORD(wave_width);

    unsigned32 *retData = data;

    const FxWaveformSlotMap16* slotMap16 = wave->GetSlotMap16();
    const FxWaveformSerialCaptureSlotMapArray* serialCaptureSlotMap = wave->GetSerialCaptureSlotMapArray();

    // for every site, read the data from capture memory, pack it into the return "data" array
    for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) {
	// get value for "dual_stream" and "is_stream1"
	const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
	const FxWaveformSerialCaptureSlotMap &slotMap = serialCaptureSlotMap->serial_capture_slot_map[siteMap.virtSlot[0]];
	bool dual_stream = (slotMap.stream2_channel != TR_NULL_PIN);
	bool is_stream1 = ((unsigned int)pins.GetTCNum(site) == slotMap.stream1_channel); // pins is a single pin for serial capture.
        double dualStreamMemSizeRatio = ((double)vector_size_in_8bit_word)/vector_size;
	BurstReadOneBoard(siteMap.physSlot[0], adjStartAddr, (int)(memSize*(dual_stream? dualStreamMemSizeRatio:1)), tmpData);

	if(!dual_stream) {
	    if(wave_width <= 16) {
		for(unsigned int idx = 0; idx < length; ++idx) {
		    *retData++ = tmpData[idx];
		}
	    }
	    else {
		unsigned int vector_size_mod_2 = vector_size%2;
		if (wave->GetMode() & FXWAVE_SERIAL_LSB) {
		    unsigned int src_idx = 0;
		    for(unsigned int idx = 0; idx < length; idx++) {
			for(unsigned int vec_idx = 0; vec_idx < vector_size - vector_size_mod_2; vec_idx += 2, src_idx += 2)
			{
			    *retData++ = tmpData[src_idx] | (tmpData[src_idx + 1] << 16);
			}
			if(vector_size_mod_2) {
			    *retData++ = tmpData[src_idx++];
			}
		    }
		}
		else { // MSB first
		    unsigned int src_idx = vector_size;
		    for(unsigned int idx = 0; idx < length; idx++) {
			for(unsigned int vec_idx = 0; vec_idx < vector_size - vector_size_mod_2; vec_idx += 2, src_idx -= 2)
			{
			    *retData++ = tmpData[src_idx - 1] | (tmpData[src_idx - 2] << 16);
			}
			if(vector_size_mod_2) {
			    *retData++ = tmpData[--src_idx];
			}
			src_idx += (vector_size << 1);
		    }
		}
	    }
	}
	else {
	    CopyOneSerialStreamDataToUnsigned32Array(tmpData,
						     retData,
						     length,
						     wave_width,
						     wave->GetMode() & FXWAVE_SERIAL_LSB, 
						     is_stream1);
	    retData += length*vector_size_in_lword;

	}
    }

    if(tmpData) {
	delete [] tmpData;
    }
    // Clear the DVM Mode check runtime for this waveform
    wave->ClearRunTimeCache();
    return MSD_OK;  // All is well
}

// Read into 32-bit array
MSD_STATUS FxWaveformMemory::Read32 ( 
				     const char * wavename,
				     const unsigned int offset, 
				     const unsigned int length, 
				     unsigned32* data, 
				     const unsigned int dataLength, 
				     unsigned int* firstWordOffset,
				     int muxMode
				     )
{
  if (!wavename || wavename == 0 || wavename[0] == '\0'|| !firstWordOffset) {
    return MSD_BAD_PARAM;
  }
  
  FxWaveform * wave = GetWaveform (wavename);
  if (!wave) {
    return MSD_UNKNOWN_WAVEFORM;
  }

  MSD_STATUS sts = MSD_OK;

  EV_Pgid pins = wave->GetPins();
  
  if((sts = IsCaptureMemoryReadyForRead(wavename, pins)) != MSD_OK) return sts;

  InhibitCapture(pins);
 
 // If an enhanced capture was defined, then call the enhanced version of Read
  EnhancedCaptureSetup * ecap =  wave->GetEnhCapSetup();
  boolean IsEnhancedCapture   = (NULL != ecap);

  if(IsEnhancedCapture) {
    *firstWordOffset = 0;
    return EnhRead32(wavename, ecap, offset, length, data, NULL, dataLength);
  }

  // Check for a serial waveform and process it if it is serial
  if (wave->GetMode() & FXWAVE_SERIAL) {
      return SerialCaptureRead32(wavename,
				 offset, 
				 length, 
				 data,  
				 dataLength,
				 firstWordOffset,
				 muxMode);
  }

  // If we get this far then the waveform is neither enhanced nor serial.
  // Must need normal processing then.

  ev_SiteInfo       Sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
  ev_SiteIterator   sIter( Sites );
  int               NumLoadedSite = MSDGetSiteInfo(MSD_LOADED_SITES).NumberOfSites();


  // Find out the start address.
  unsigned int startAddrAdj = (wave->GetAddress() + offset * wave->GetVectorSize() & 0xFFFFFFFC); // adjust for 4 vector boundary

  FxMuxCaptureDef *CapDef = wave->GetMuxCaptureDef();
  if(NULL == CapDef) {
      return MSD_ERROR;
  }

  unsigned short  *Boards = CapDef->GetListOfBoards();

  
  unsigned short * CapMem = CapDef->GetCD_Array();
  if((NULL == CapMem) || (NULL == data)) {
      return MSD_ERROR;
  }
  int CapSize = CapDef->GetCaptureSize();

  // Now perform capture on boards that belong to active sites
  EV_Pgid tmp_pgid = GetBaseBoards(pins);  // Get pgid of active site boards
  for(int bdidx = 0; bdidx < CapDef->GetNumberOfBoards(); ++bdidx) {
      if (tmp_pgid.HasIntersection(TCH(Boards[bdidx] * 16))) {  // Check whether the current board belongs to active site pgid
	  int pslot = msd_GetPecPhysicalSlot(Boards[bdidx]);
	  BurstReadOneBoard(pslot, startAddrAdj, CapSize, CapMem + (bdidx * CapSize));
      }
  }

  MuxPinDefInfo *  PInfo = CapDef->GetPerPinInfo();

  int DstSize32 = CapDef->GetDstSize32();
  int DWidth  = CapDef->GetCaptureWidth();
  unsigned short lDstMask;
  int ActiveSiteIdx = 0;

  // we are going to move the data from "CapMem" to the user array one site at a time
  for (int site = sIter.Start () - 1; !sIter.Done (); site = sIter.Next() - 1, ActiveSiteIdx++) {
      int LoadedSiteIdx = 0;
      for(int i = 0; i < NumLoadedSite; i++) {
	  if(site ==  PInfo[i*muxMode].DstSite) {
	      LoadedSiteIdx = i;
	      break;
	  }
      }
      // we are going to start from LSB to MSB of the parallel capture pins
      unsigned int lSrcMask = 0;
      unsigned int lPinIdx = 0; // index of the first pin in this round of data move
      for(int pidx = DWidth - 1; pidx >= 0; pidx--) {
	  for(int muxIdx = 0; muxIdx < muxMode; muxIdx++) {
	      int cidx = NumLoadedSite * pidx * muxMode + LoadedSiteIdx*muxMode + (muxMode -1 -muxIdx);
	      if(PInfo[cidx].Channel == (-1)) { // null pin , no capture data, get out
		  if((lPinIdx ==0) && site == 0) { 
		      // first pin is null pin, need to init "data" array, for all site, once
		      memset(data, 0, sizeof(int)*DstSize32*Sites.NumberOfSites()); // init 
		  }
		  break;
	      }
	      int cidx_next = NumLoadedSite * (pidx - 1)* muxMode + LoadedSiteIdx*muxMode + (muxMode -1 -muxIdx);
	  // if this is not the last pin
	  if((pidx > 0) && 
	     //next pin is not null
	     (PInfo[cidx_next].Channel != (-1)) &&
	     // data from this pin and next pin are on the same FX board
	     (PInfo[cidx].CapMemOffset == PInfo[cidx_next].CapMemOffset) && 
	     // data from this pin and next pin are adjacent at the source and destination
	     ((PInfo[cidx_next].SrcMask>> 1) == PInfo[cidx].SrcMask) &&
	     ((PInfo[cidx_next].DstMask32>> 1) == PInfo[cidx].DstMask32)) {
	      lSrcMask |= PInfo[cidx].SrcMask;
	      continue;
	  }
	  //std::cout << "PInfo[" << cidx<< "].Channel = " << PInfo[cidx].Channel << ", "
	  //	    << "PInfo[" << cidx<< "].SrcMask = 0x" << std::hex << PInfo[cidx].SrcMask << std::dec << ", "
	  //	    << "PInfo[" << cidx<< "].DstMask32 = 0x" << std::hex << PInfo[cidx].DstMask32 << std::dec << ", "
	  //	    << "PInfo[" << cidx<< "].DstSite = " << PInfo[cidx].DstSite << std::endl;
	  // we are ready to copy this batch of data
	  lSrcMask |= PInfo[cidx].SrcMask;

	  unsigned int lCapMemOffset =  PInfo[cidx].CapMemOffset;

	  // figuring out how many bits the data from capture memory needs to be shifted before adding to destination array
	  int lNumShifts = 0;	
	  int lShiftDirection = 0;
	  if(PInfo[cidx].DstMask32 > PInfo[cidx].SrcMask) {
	      while((PInfo[cidx].SrcMask << lNumShifts) != PInfo[cidx].DstMask32) { // shift until they are equal
		  lNumShifts++;
	      }
	      lShiftDirection = - lNumShifts;
	  }
	  else {
	      while((PInfo[cidx].SrcMask >> lNumShifts) != PInfo[cidx].DstMask32) { // shift until they are equal
		  lNumShifts++;
	      }
	      lShiftDirection = lNumShifts;
	  }

	  // the beginning of destination array
	      unsigned32 *lData = data + DstSize32*ActiveSiteIdx + muxIdx;

	  int chan = PInfo[cidx].Channel;
	  boolean IsFX2 = IsFx2Board(chan) || IsHSBoard(chan);

	  if(CapDef->GetIs32PinCaptureMode() && IsFX2) {
	      // the beginning of source data
	      unsigned int *lCapMem = (unsigned int *)(CapMem + lCapMemOffset);
	      if(lPinIdx == 0) {
		  // first set of data, no need to ADD to the existing data. Just set the data
		  if(lShiftDirection > 0) {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask) >> lNumShifts;
		      }
		  }
		  else if (lShiftDirection < 0) {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask) << lNumShifts;
		      }
		  }
		  else {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask);
		      }
		  }
	      }
	      else {
		  if(lShiftDirection > 0) {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask) >> lNumShifts;
		      }
		  }
		  else if (lShiftDirection < 0) {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask) << lNumShifts;
		      }
		  }
		  else {
			  for(int Idx = 0; Idx < (CapSize >> 1); Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask);
		      }
		  }
	      }
	  }
	  else { // copying 16 bit wide capture data
	      // the beginning of source data
	      unsigned short *lCapMem = CapMem + lCapMemOffset;
	      if(lPinIdx == 0) {
		  // first set of data, no need to ADD to the existing data. Just set the data
		  if(lShiftDirection > 0) {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask) >> lNumShifts;
		      }
		  }
		  else if (lShiftDirection < 0) {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask) << lNumShifts;
		      }
		  }
		  else {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData = (*lCapMem & lSrcMask);
		      }
		  }
	      }
	      else {
		  if(lShiftDirection > 0) {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask) >> lNumShifts;
		      }
		  }
		  else if (lShiftDirection < 0) {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask) << lNumShifts;
		      }
		  }
		  else {
			  for(int Idx = 0; Idx < CapSize; Idx++, lData+=muxMode, lCapMem++) {
			  *lData += (*lCapMem & lSrcMask);
		      }
		  }
	      }
	  } // end of coping 16 bit wide capture data
	  lSrcMask = 0;
	  }
	  if(lSrcMask == 0) {
	      lPinIdx = DWidth - pidx;
	  }
      } // end of pin loop
  } // end of site loop

  // Clear the DVM Mode check runtime for this waveform
  wave->ClearRunTimeCache();
  return MSD_OK;
}

MSD_STATUS CaptureMemory::ReadMemSize ( const char * wavename, unsigned int offset, unsigned int numVectors, 
                                        unsigned int* memSize, unsigned int* totalBufferSize, 
                                        unsigned int* memStartAddr,unsigned int* adjustedMemStartAddr )
{
    if (!memSize) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if ( numVectors >= TR_NO_LONG )
        numVectors = wave->GetLength() - offset;

    if ( (offset + numVectors) > wave->GetLength () )
        return MSD_BAD_ARRAY_SIZE;

    unsigned int numMemLocs = numVectors * wave->GetVectorSize();

    unsigned int startAddr = wave->GetAddress() + offset * wave->GetVectorSize();
    unsigned int startAddrAdj = startAddr & 0xFFFFFFFC; // adjust for 4 vector boundary

    unsigned int lastAddr = startAddr + numMemLocs - 1;
    unsigned int lastAddrAdj = lastAddr | 0x03;

        *memSize = lastAddrAdj - startAddrAdj + 1;

    if (memStartAddr) 
        *memStartAddr = startAddr;
    
    if (adjustedMemStartAddr)
        *adjustedMemStartAddr = startAddrAdj;

    if (totalBufferSize) {
        // this logic has to be in sync with 16-bit Read routine
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
        unsigned int numSites = sites.NumberOfSites();
        ev_SiteIterator siteIter(sites);
        const FxWaveformSlotMap16* slotMap16 = wave->GetSlotMap16();

        bool naturalOrder = true;
        if (wave->GetMode() & FXWAVE_PARALLEL) {
            // check if any of the active sites needs bit-swizzling
            int site = siteIter.Start();
            while(naturalOrder && !siteIter.Done()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                naturalOrder = naturalOrder && siteMap.naturalOrder;
                site = siteIter.Next();
            }
        }

        if (naturalOrder) {
            (*totalBufferSize) = (*memSize) * numSites;
        }
        else {
            // Things get complicated. Parallel captures may use the same board
            // on more than one site, so have to count boards actually used
            // by active sites and also reserve first memSite*numSites for results
            // of bit-swizzling
            unsigned int numSlots = 0;
            int slotIndex, vSlot;
            unsigned int vSlotToOffset[Num_MSD_PECs];
            memset(vSlotToOffset, 0xFF, sizeof(vSlotToOffset));

            for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                for (slotIndex = 0; slotIndex < siteMap.numSlots; slotIndex++) {
                    vSlot = siteMap.virtSlot[slotIndex];
                    if (vSlotToOffset[vSlot] == 0xFFFFFFFF) {
                        vSlotToOffset[vSlot] = numSlots;
                        ++numSlots;
                    }
                }
            }

            (*totalBufferSize) = (*memSize) * (numSlots + numSites);
        }
    }

    return MSD_OK;
}

MSD_STATUS CaptureMemory::ReadStartAddr ( const char * wavename, unsigned int* startAddr )
{
    if (!startAddr) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if (startAddr) 
        *startAddr =  wave->GetAddress();
    
    return MSD_OK;
}


MSD_STATUS CaptureMemory::Enable ( const char * wavename,
	const unsigned int offset, const unsigned int length )
{
	if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
	FxWaveform * wave = GetWaveform (wavename);
	if (!wave) return MSD_UNKNOWN_WAVEFORM;

	MSD_STATUS status = MSD_OK;

	// Resolve the RegSendCap board cache if necessary (for instance Adapterboard change)
	if (wave -> GetMode() & FXWAVE_BDCACHE_DIRTY)
	    status = wave -> ResolveBoardCache ();

	// Update RunTime or check error condition of DVM 32-bit regsend/cap mode
	if ((status == MSD_OK) && (wave != NULL)) {
	    if ((wave -> GetMode () & FXWAVE_32BIT_MODE) &&  // Check 1: RegSend is in 32-bit mode
		(ev_RunTime.GetCurrentExecMode()) &&         // Check 2: Current execmode is DVM.
		(msd_read_int(TSSMODE) & EVr_AC_BUSY_BIT)) { // Check 3: Pattern running.
		EV_String errorStr;  // Display error : Error condition.
                // PAR UDIG - GetThreadName is gone and this file is defunct
                //errorStr.sprintf ("Unable to setup RegSend \"%s\" for the current evX2 pattern burst \"%s\". The FX2 digital option, in 32 channel mode, has limited RegSend and Capture capability for evX2 pattern executions. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels support RegSend and Capture operations in evX2 mode. The pins specified for the given waveform violate this rule.",
		//		  wave -> GetName (), ev_RunTime.GetThreadName ());
                // Critical error, will not returnn from UTL_ReportError()
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NULL, __FILE__, __LINE__);
		status = MSD_ERROR;
	    }
	    else { // Pattern Not Running : Update the run-time system BitMode data members. Error check will be done in Pattern Burst.
		wave -> UpdateRunTimeCache ();
	    }
	}

	if (MSD_OK == status) {
	    require_capture_busy_check = true;   // SPR122721, 123735, 127656
						 // The first read after enable checks for capture busy.
                                           	 // Subsequent reads don't need to do this.

	    status = FxWaveformMemory::Enable ( wave, offset, length, FXWAVE_CPU_START );
	}
	return status;
}

MSD_STATUS CaptureMemory::LoadDirect ( const EV_Pgid& board, const unsigned int address, const unsigned int size, const unsigned short * data)
{
    msd_write_int (CAPADDR, board, (int)address);
    for (unsigned int i = 0; i < size; i++) 
    {
        msd_write_int (CAPDATA, board, (int)(data[i]));
    }
    return MSD_OK;
}

MSD_STATUS CaptureMemory::ReadDirect ( const EV_Pgid& boards, const unsigned int address, const unsigned int size, int32 * data)
{
    MSD_STATUS sts;

    if (EVm_GetBaselineInfo() < 1) {
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
        ev_SiteIterator sIter( sites );
        int site = sIter.Start ();

        int32 channels[32], chnum = 0;

        MsdPinIterator i(boards);
        for (i.Start(); !i.Done(); i.Next()) { 
            channels[chnum] = i.Pin().GetTCNum(site); 
            chnum++; 
        }

	InhibitCapture(boards);
	
        sts = msd_read_memory (CAPDATA, CAPADDR, chnum, channels, (int)address, size, data) ? MSD_OK : MSD_ERROR;
    }
    else
        sts = BurstReadDirect(boards, address, size, data);

    return sts;
}

MSD_STATUS CaptureMemory::Arm (FxWaveform *wave, const EV_Pgid& board, const EV_Pgid& pins,
                               const unsigned int chan1, const unsigned int chan2,
                               const unsigned int address, const unsigned int size,
                               const unsigned short width, unsigned short mode,
                               const unsigned short trigger)
{
  const int MuxMode = 1;
  unsigned int ExCapDatSel[]   = { 
    0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 
    0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0 
  };

  unsigned int chanMask     = 0;
  unsigned int chanMask32   = 0;  // Used only for FX2 boards
  unsigned int SerSel_0     = 0;
  unsigned int SerSel_512   = 0;
  unsigned short chanNum     = 0;
  unsigned int chan;
  int chidx;
  unsigned int bchan       = board.GetTCNum();
  boolean IsFX2            = IsFx2Board(bchan) || IsHSBoard(bchan);
  boolean dual_stream      = false;

  Fx2ChannelMapper cmap;
  MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);

  if(true == IsFX2) {

      unsigned int chan_2 = TR_NULL_PIN;
      if(mode & FXWAVE_SERIAL) {
          // is dual_stream?
	  const FxWaveformSerialCaptureSlotMapArray* serialCaptureSlotMap = wave->GetSerialCaptureSlotMapArray();
	  const FxWaveformSerialCaptureSlotMap &slotMap = serialCaptureSlotMap->serial_capture_slot_map[PEC_IDX_FROM_CHAN(bchan)];
	  chan_2 = slotMap.stream2_channel;
	  dual_stream = (chan_2 != TR_NULL_PIN);
      }

    // Setup CapDatSel & CapSerSel for FX2 type cards
    cmap.Init(pins, MuxMode);
    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
	if(((chan & 0x1ff) - ( chan % 16)) == bchan) {
	    unsigned16 AfterPmdpChan = cmap.GetAfterPmdpChannel(chan);
	    unsigned16 CapChan =  cmap.GetCaptureChannel(chan);
	    unsigned32 SerSelMask = (FXWAVE_PARALLEL == (mode & FXWAVE_PARALLEL)) ? 0x3 : ((chan == chan_2) ? 0x2 : 0x1);

	if(16 > AfterPmdpChan) {
	    SerSel_0 |= (SerSelMask << (AfterPmdpChan * 2));
	}
	else {
	    SerSel_512 |= (SerSelMask << ((AfterPmdpChan - 16) * 2 ));
	}

	ExCapDatSel[CapChan / 4] &= ~(0x40 << ((CapChan % 4) * 8));  // Remove the mask bit
	ExCapDatSel[CapChan / 4] |= ((AfterPmdpChan << ((CapChan % 4) * 8)));
	chanNum++;
      }
    }
  }
  else {
    // Setup CapSerSel values for non-FX2 cards
    if (mode & FXWAVE_PARALLEL) {
      for (chidx = 0; chidx<32; chidx++) {
	if(chidx < 16) {
	  if (chan1 & (1<<chidx)) { chanMask |= (0x3 << (chidx*2)); chanNum++; }
	}
	else {
	  if (chan1 & (1<<chidx)) { chanMask32 |= (0x3 << ((chidx-16)*2)); chanNum++; }
	}
      }
    }
    else if (mode & FXWAVE_SERIAL) {
      for (chidx = 0; chidx<32; chidx++) {
	if(chidx < 16) {
	    // Kui: I don't understand why we allow multiple channels listen to the same
	    // stream(stream 1) here. Those channels are going to receive the same data.
	  if (chan1 & (1<<chidx)) { chanMask |= (0x1 << (chidx*2)); chanNum++; }
	}
	else {
	  // In serial mode, we ALWAYS want the serial stream on the SVM bus.  If it
	  // came out on the DVM bus it would force our FX2 card into 32-bit mode.
	  if (chan1 & (1<<chidx)) { chanMask |= (0x1 << ((chidx-16)*2)); chanNum++; }
	}
      }
    }
  }

  if (!chanNum) return MSD_ALLOCATION_FAILED;


  int NumChan = 0;
  for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if(((chan & 0x1ff) - ( chan % 16)) == bchan) {
	  NumChan++;
          unsigned16 AfterPmdpChan =  cmap.GetAfterPmdpChannel(chan);
	  // The output ports for ch 0..511 are 0..3,  for 512..1023 they are 4..7
	  // The ExChanBit value adds 4 to the port value for ch >= 512
	  unsigned int ExChanBit = (chan >= 512) ? 0x4 : 0; 
	  unsigned int pmdp_bits = 0x05F4;  //  These bits are common to FX1, HS, & HD
	  // for HS/HD compatibility (HS, HD only bits)
	  pmdp_bits |= 0x180000;            // Set Capture Out enable and the write bit
	  if(IsFX2) {
	      pmdp_bits |= (cmap.GetPmdpCode(chan) << 16);
	  }
	  else {
	      pmdp_bits |= (((AfterPmdpChan % 4) | ExChanBit) << 16);  // Set the Capture Output Port bits for this chan
	  }
	  msd_write_int (PMDP, EVm_ChannelToPgid(chan), pmdp_bits);
	  if(OLD_DEBUG) fprintf(stdout, "PMDP_Code[%d] = 0x%x\n", chan, cmap.GetPmdpCode(chan));
      }
  }


  //Disable all capture modes
  DisableCaptureModes(board);

  msd_write_int (CAPMEMRST,  board, 0x33);                  // SW Reset
  msd_write_int (CAPADDR,    board, (int) address );       // Set start address
  int vector_size_in_8bit_word = (width + 7)/8;
  int vector_size = BITTOBYTE(width); 
  double dualStreamMemSizeRatio = ((double)vector_size_in_8bit_word)/vector_size;
  msd_write_int (CAPSTOPVEC, board, (int) (size*(dual_stream?dualStreamMemSizeRatio :1)-1));       // Set array size
  msd_write_int (CAPDATSIZ,  board, (int) (width-1));

  if (true == IsFX2) {
    msd_write_int (CAPDATSEL0,  board, (int) ExCapDatSel[0]);
    msd_write_int (CAPDATSEL1,  board, (int) ExCapDatSel[1]);
    msd_write_int (CAPDATSEL2,  board, (int) ExCapDatSel[2]);
    msd_write_int (CAPDATSEL3,  board, (int) ExCapDatSel[3]);
    msd_write_int (CAPDATSEL4,  board, (int) ExCapDatSel[4]);
    msd_write_int (CAPDATSEL5,  board, (int) ExCapDatSel[5]);
    msd_write_int (CAPDATSEL6,  board, (int) ExCapDatSel[6]);
    msd_write_int (CAPDATSEL7,  board, (int) ExCapDatSel[7]);
    if(OLD_DEBUG) {
	fprintf(stdout, "ExCapDatSel[0] = 0x%x\n", ExCapDatSel[0]);
	fprintf(stdout, "ExCapDatSel[1] = 0x%x\n", ExCapDatSel[1]);
	fprintf(stdout, "ExCapDatSel[2] = 0x%x\n", ExCapDatSel[2]);
	fprintf(stdout, "ExCapDatSel[3] = 0x%x\n", ExCapDatSel[3]);
	fprintf(stdout, "ExCapDatSel[4] = 0x%x\n", ExCapDatSel[4]);
	fprintf(stdout, "ExCapDatSel[5] = 0x%x\n", ExCapDatSel[5]);
	fprintf(stdout, "ExCapDatSel[6] = 0x%x\n", ExCapDatSel[6]);
	fprintf(stdout, "ExCapDatSel[7] = 0x%x\n", ExCapDatSel[7]);
    } 
  }
  else {
    msd_write_int (CAPDATSELL,  board, (int) 0x76543210);
    msd_write_int (CAPDATSELH,  board, (int) 0xFEDCBA98);
  }
  if (true == IsFX2) {
    msd_write_int (CAPSERSEL,  board, (int) SerSel_0);
    msd_write_int (CAPSERSEL,  EVm_ChannelToPgid(bchan + 512), (int) SerSel_512);
    if(OLD_DEBUG) {
	fprintf(stdout, "SerSel_0 = 0x%lx\n", SerSel_0);
	fprintf(stdout, "SerSel_512 = 0x%lx\n", SerSel_512);
    }
  }
  else {
    msd_write_int (CAPSERSEL,  board, (int) chanMask);
  }

  int control = 0x0;
  if (mode & FXWAVE_PARALLEL) control = 0x9002A2;
  else if (mode & FXWAVE_SERIAL)
    {
      control = 0x9003A2;

      if (mode & FXWAVE_SERIAL_LSB) control |= 0x030;
      // setup for dual stream serial capture
      if (dual_stream) control |= 0x0c0;
    }

  // Does this board require 32 channel mode?
  control |= (cmap.Bit32ModeRequired()? 0xc000 : 0x8000);
  control |= 0x800; // disable Capture System Inhibit
    
  msd_write_int (CAPCNL, board, control);

  return MSD_OK;
}


MSD_STATUS CaptureMemory::Arm(EnhancedCaptureSetup * encapptr, 
			      const int bidx,
			      const unsigned int address, 
			      const unsigned int size,
			      const unsigned short width)
{
  const int MuxMode = 1;
  MSD_STATUS status = MSD_ERROR;

  const CapPerBoardSetup & bsetup = encapptr->GetPerBdSetup(bidx);
  if(true == bsetup.BdUsed) {
    unsigned int CapDatSel[]  =  { 0x00000000, 0x00000000 };
    unsigned int ExCapDatSel[] = { 
                                   0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 
				   0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0 
                                 };

    boolean Is32ChMode     =   encapptr->GetIs32PinCaptureMode();
    boolean IsFx2          = IsFx2Board(bidx * CH_NUM_CHAN_PER_PEC) || IsHSBoard(bidx * CH_NUM_CHAN_PER_PEC);
    int idx;
    Fx2ChannelMapper ChMapper;
    ChMapper.Init(encapptr->GetWaveForm()->GetPins(), MuxMode);

    for(idx = 0; idx < CH_NUM_CHAN_PER_PEC; ++idx) {
      if(true == IsFx2) {
	if(0 != (bsetup.CapBitUsed0 & (1 << idx))) {
	  ExCapDatSel[idx / 4] &= ~(0x40 << ((idx % 4) * 8));  // Remove the mask bit
	  ExCapDatSel[idx / 4] |= (((0x1f & bsetup.DatSel[idx]) << ((idx % 4) * 8)));
	}
      }
      else {
	CapDatSel[idx / 8] |= (((0xf & bsetup.DatSel[idx]) << ((idx % 8) * 4)));
      }
    }

    if(true == IsFx2) {
      for(; idx < CH_NUM_FX2_CHAN_PER_PEC; ++idx) {
	if(0 != (bsetup.CapBitUsed512 & (1 << (idx - 16)))) {
	  ExCapDatSel[idx / 4] &= ~(0x40 << ((idx % 4) * 8));  // Remove the mask bit
	  ExCapDatSel[idx / 4] |= (((0x1f & bsetup.DatSel[idx]) << ((idx % 4) * 8)));
	}
      }
    }
    
    // New PMDP setup code
    int BaseChan = PEC_BASE_FROM_IDX(bidx);
    for(idx = 0; idx < CH_NUM_FX2_CHAN_PER_PEC; ++idx) {
      int chan = BaseChan + ((idx < 16) ? idx : (idx - 16 + 512));
      int PmdpCode = ChMapper.GetPmdpCode(chan);
      if(-1 == PmdpCode) { continue; }
      unsigned int PmdpBits = 0x05F4 | 0x180000 | (PmdpCode << 16);
      msd_write_int (PMDP, EVm_ChannelToPgid(chan), PmdpBits);
      if(OLD_DEBUG) fprintf(stdout, "PMDP_Code[%d] = 0x%x\n", chan, ChMapper.GetPmdpCode(chan));
    }

    int board = bidx * CH_NUM_CHAN_PER_PEC;
    //Disable all capture modes
    DisableCaptureModes(EVm_ChannelToPgid(board));

    msd_write_int (CAPMEMRST,  EVm_ChannelToPgid(board), 0x33);                  // SW Reset
    msd_write_int (CAPADDR,    EVm_ChannelToPgid(board), (int) address );       // Set start address
    msd_write_int (CAPSTOPVEC, EVm_ChannelToPgid(board), (int) (size-1));       // Set array size
    msd_write_int (CAPDATSIZ,  EVm_ChannelToPgid(board), (int) (width-1));
    if (true == IsFx2) {
      msd_write_int (CAPDATSEL0,  EVm_ChannelToPgid(board), (int) ExCapDatSel[0]);
      msd_write_int (CAPDATSEL1,  EVm_ChannelToPgid(board), (int) ExCapDatSel[1]);
      msd_write_int (CAPDATSEL2,  EVm_ChannelToPgid(board), (int) ExCapDatSel[2]);
      msd_write_int (CAPDATSEL3,  EVm_ChannelToPgid(board), (int) ExCapDatSel[3]);
      msd_write_int (CAPDATSEL4,  EVm_ChannelToPgid(board), (int) ExCapDatSel[4]);
      msd_write_int (CAPDATSEL5,  EVm_ChannelToPgid(board), (int) ExCapDatSel[5]);
      msd_write_int (CAPDATSEL6,  EVm_ChannelToPgid(board), (int) ExCapDatSel[6]);
      msd_write_int (CAPDATSEL7,  EVm_ChannelToPgid(board), (int) ExCapDatSel[7]);
      if(OLD_DEBUG) {
	  fprintf(stdout, "ExCapDatSel[0] = 0x%x\n", ExCapDatSel[0]);
	  fprintf(stdout, "ExCapDatSel[1] = 0x%x\n", ExCapDatSel[1]);
	  fprintf(stdout, "ExCapDatSel[2] = 0x%x\n", ExCapDatSel[2]);
	  fprintf(stdout, "ExCapDatSel[3] = 0x%x\n", ExCapDatSel[3]);
	  fprintf(stdout, "ExCapDatSel[4] = 0x%x\n", ExCapDatSel[4]);
	  fprintf(stdout, "ExCapDatSel[5] = 0x%x\n", ExCapDatSel[5]);
	  fprintf(stdout, "ExCapDatSel[6] = 0x%x\n", ExCapDatSel[6]);
	  fprintf(stdout, "ExCapDatSel[7] = 0x%x\n", ExCapDatSel[7]);
      } 
    }
    else {
      msd_write_int (CAPDATSELL,  EVm_ChannelToPgid(board), (int) CapDatSel[0]);
      msd_write_int (CAPDATSELH,  EVm_ChannelToPgid(board), (int) CapDatSel[1]);
    }
    msd_write_int (CAPSERSEL,  EVm_ChannelToPgid(board), (int) bsetup.SerSel_0);
    if (true == IsFx2) {
      msd_write_int (CAPSERSEL,  EVm_ChannelToPgid(board + 512), (int) bsetup.SerSel_512);
    }
    if(OLD_DEBUG) {
	fprintf(stdout, "SerSel_0 = 0x%x\n", bsetup.SerSel_0);
	fprintf(stdout, "SerSel_512 = 0x%x\n", bsetup.SerSel_512);
    }
    int CapCNL = 0xaaa | ((Is32ChMode) ? 0xc000 : 0x8000) | 0x900000;
    msd_write_int (CAPCNL,  EVm_ChannelToPgid(board),CapCNL);

    status = MSD_OK;
  }
  return status;
}

MSD_STATUS CaptureMemory::InProgress(ev_multi_boolean &status, EV_Pgid &pins)
{
    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);

    ev_multi_int32 Value;
    Value = msd_read_int (CAPCNL, pins);

    for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next())
	status[site] = ((Value[site] & 0x80000000) || (Value[site] == TR_MULTI_INT)) ? true : false;

    return MSD_OK;
}

MSD_STATUS CaptureMemory::Wait(const char * wavename, const double timeout, ev_multi_boolean &stopped)
{
    if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) return MSD_UNKNOWN_WAVEFORM;

    double  timeF1 = 0.0, timeF2 = 0.0, timeElapsed = 0.0;
    boolean isRunning = true;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);

    timeF1=StiIDriver::GetSystemTimeInSeconds();

    EV_Pgid pins = wave->GetPins();

    unsigned short mode = wave->GetMode() & FXWAVE_DATATYPE;

    while (isRunning && (timeElapsed < timeout)) 
    {
        isRunning = false;
        stopped = false;

        InProgress (stopped, pins);
	for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next())
	    if (stopped[site]) isRunning = true;

	if (isRunning) {
	    timeF2 = StiIDriver::GetSystemTimeInSeconds();
	    timeElapsed = timeF2- timeF1;
	}

	if(tr_sp->reset_flag == EVs_SOFT_RESET) 
	    break;
    }

    for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next())
	stopped[site] = !stopped[site];   // Invert the result

    return MSD_OK;
}

static void DoCaptureBurstRead(UINT slot, const unsigned int addr, const unsigned int size, 
                                STEPREG* rawData) 
{
    const UINT FX_CAPTURE_BURST_READ_ADDR_HI = 0x02B;
    const UINT FX_CAPTURE_BURST_READ_ADDR_LO = 0x02C;

    const UINT FX_CAPTURE_BURST_READ_SIZE_HI = 0x004;
    const UINT FX_CAPTURE_BURST_READ_SIZE_LO = 0x005;

    const UINT FX_CAPTURE_BURST_READ_DATA = 0x02D;

    STEPREG regValue;
    // Setup burst start addr
    regValue = (addr >> 16) & 0xFFFF;
    StiIDriver::WriteRegister (slot, FX_CAPTURE_BURST_READ_ADDR_HI, regValue);

    regValue = addr & 0xFFFF;
    StiIDriver::WriteRegister (slot, FX_CAPTURE_BURST_READ_ADDR_LO, regValue);

    // Setup number of words to burst
    regValue = ((size - 1) >> 16) & 0xFFFF;
    StiIDriver::WriteRegister (slot, FX_CAPTURE_BURST_READ_SIZE_HI, regValue);

    regValue = (size - 1) & 0xFFFF;
    StiIDriver::WriteRegister (slot, FX_CAPTURE_BURST_READ_SIZE_LO, regValue);

    StiIDriver::ReadBurst(slot, FX_CAPTURE_BURST_READ_DATA, size, rawData);
}

MSD_STATUS CaptureMemory::BurstReadDirect(const EV_Pgid& boards, const unsigned int addr, 
                                          const unsigned int size, int32 * data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    MsdChannelIterator i(boards);
    STEPREG* rawData;
    UINT slot;
    int dataIndex = 0;
    unsigned int thisSize, thisAddr;

    InhibitCapture(boards);
    
    if (size > FX1_MAX_BURST_READ_SIZE) 
        rawData = new STEPREG[FX1_MAX_BURST_READ_SIZE];
    else
        rawData = new STEPREG[size];

    for (i.Start(); !i.Done(); i.Next()) {
      slot = msd_GetPecPhysicalSlot( (i.Channel()/Num_MSD_Pins_per_PEC)&Num_MSD_Slot_Mask);

        thisAddr = addr;
        thisSize = size;
        while (thisSize > FX1_MAX_BURST_READ_SIZE) {
            DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, rawData);

            for (unsigned int j = 0; j < FX1_MAX_BURST_READ_SIZE; j++)
                data[dataIndex++] = rawData[j];

            thisSize -= FX1_MAX_BURST_READ_SIZE;
            thisAddr += FX1_MAX_BURST_READ_SIZE;
        }

        DoCaptureBurstRead(slot, thisAddr, thisSize, rawData);

        for (unsigned int j = 0; j < thisSize; j++)
            data[dataIndex++] = rawData[j];        
    }

    delete [] rawData;
    rawData = NULL;

    return MSD_OK;
}
                                            
MSD_STATUS CaptureMemory::BurstReadOneBoard(unsigned int slot, unsigned int addr, unsigned int size, 
                                            STEPREG* data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    unsigned int thisSize = size;
    unsigned int thisAddr = addr;
    while (thisSize > FX1_MAX_BURST_READ_SIZE) {
        DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, data + (thisAddr - addr));

        thisSize -= FX1_MAX_BURST_READ_SIZE;
        thisAddr += FX1_MAX_BURST_READ_SIZE;
    }

    DoCaptureBurstRead(slot, thisAddr, thisSize, data + (thisAddr - addr));

    return MSD_OK;
}


/////////////////////////////////////////////////////////////////////////////////
// Implementation of Dual Mux Mode CaptureMemory class
/////////////////////////////////////////////////////////////////////////////////
const unsigned int CaptureMemoryMux2::MemoryMask () const
{
	return FXWAVE_CAPTURE;
}

const unsigned int CaptureMemoryMux2::MemoryDepth () const
{
	return CAPTURE_SIZE;
}

CaptureMemoryMux2::CaptureMemoryMux2 () : FxWaveformMemory ()
{
    InitMemory();
}


MSD_STATUS CaptureMemoryMux2::DefineParallel ( 
	const char * wavename, const EV_Pgid& pins, const unsigned int length )
{
  const int MuxMode = 2;
  FxWaveform * wave = new FxWaveform;

  MSD_STATUS status = wave->Define (wavename, pins, FXWAVE_PARALLEL|FXWAVE_CAPTURE, pins.NumPins(), (length));

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  EnhancedCaptureSetup * ecdef = new EnhancedCaptureSetup(*this, wave, pins, MuxMode, length);
  if(MSD_OK == ecdef->GetDefStatus()) {
    wave->SetEnhCapSetup(ecdef);
  }
  else {
    // If an error occurred we don't need to about the define, but we will use the old style
    // capture definition rather than this enhanced one.
    delete ecdef;
    ecdef = NULL;
    wave->SetEnhCapSetup(ecdef);

  FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
  status = cdef->Init(*this, pins, length, MuxMode);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    delete cdef;
    cdef = NULL;
    return status;
  }

  wave->SetMuxCaptureDef(cdef);
  }

  status = Define (wave);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }
	
  if (pins.NumPins() <= 16) {
    wave->CreateSlotMap16();
  }
	
  return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::DefineSerial (
	const char * wavename, const EV_Pgid& pins, 
	const unsigned int length, const unsigned short width,
	const boolean msb )
{
  const int MuxMode = 2;
  FxWaveform * wave = new FxWaveform;

  MSD_STATUS status = wave->Define (wavename, pins, 
				    ((msb)?FXWAVE_SERIAL_MSB:FXWAVE_SERIAL_LSB)|FXWAVE_CAPTURE, (width * MuxMode), length);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
  status = cdef->Init(*this, pins, length, width, msb, MuxMode);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    delete cdef;
    cdef = NULL;
    return status;
  }

  wave->SetMuxCaptureDef(cdef);

  status = Define (wave);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }

  if (pins.NumPins() <= 16) {
    wave->CreateSlotMap16();
  }

  status = wave->CreateSerialCaptureSlotMapArray(); // do serial capture stream assignment
  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::Clear ( const char * wavename )
{
    FxWaveform * wave = Free (wavename);

    if (wave == NULL) {
        EV_String errorStr;
        errorStr.sprintf("Unknown waveform: \"%s\" (CaptureMemoryMux2::Clear).", wavename);
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, errorStr.getString(), NULL, __FILE__, __LINE__);
        return MSD_UNKNOWN_WAVEFORM;
    }

    // Clear the RunTime system for Capture 32-bit DVM mode data.
    wave -> ClearRunTimeCache ();

    delete wave;
    wave = NULL;
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::ReadMemSize ( const char * wavename, unsigned int offset, unsigned int numVectors, 
                                        unsigned int* memSize, unsigned int* totalBufferSize, 
                                        unsigned int* memStartAddr,unsigned int* adjustedMemStartAddr )
{
    if (!memSize) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if ( numVectors >= TR_NO_LONG )
        numVectors = wave->GetLength() - offset;

    if ( (offset + numVectors) > wave->GetLength () )
        return MSD_BAD_ARRAY_SIZE;

    unsigned int numMemLocs = numVectors * wave->GetVectorSize();
    unsigned int startAddr = wave->GetAddress() + offset * wave->GetVectorSize();
    unsigned int startAddrAdj = startAddr & 0xFFFFFFFC; // adjust for 4 vector boundary

    unsigned int lastAddr = startAddr + numMemLocs - 1;
    unsigned int lastAddrAdj = lastAddr | 0x03;

        *memSize = lastAddrAdj - startAddrAdj + 1;

    if (memStartAddr) 
        *memStartAddr = startAddr;
    
    if (adjustedMemStartAddr)
        *adjustedMemStartAddr = startAddrAdj;

    if (totalBufferSize) {
        // this logic has to be in sync with 16-bit Read routine
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
        unsigned int numSites = sites.NumberOfSites();
        ev_SiteIterator siteIter(sites);
        const FxWaveformSlotMap16* slotMap16 = wave->GetSlotMap16();

        bool naturalOrder = true;
        if (wave->GetMode() & FXWAVE_PARALLEL) {
            // check if any of the active sites needs bit-swizzling
            int site = siteIter.Start();
            while(naturalOrder && !siteIter.Done()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                naturalOrder = naturalOrder && siteMap.naturalOrder;
                site = siteIter.Next();
            }
        }

        if (naturalOrder) {
            (*totalBufferSize) = (*memSize) * numSites;
	    *totalBufferSize *= 2;
        }
        else {
            // Things get complicated. Parallel captures may use the same board
            // on more than one site, so have to count boards actually used
            // by active sites and also reserve first memSite*numSites for results
            // of bit-swizzling
            unsigned int numSlots = 0;
            int slotIndex, vSlot;
            unsigned int vSlotToOffset[Num_MSD_PECs];
            memset(vSlotToOffset, 0xFF, sizeof(vSlotToOffset));

            for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                for (slotIndex = 0; slotIndex < siteMap.numSlots; slotIndex++) {
                    vSlot = siteMap.virtSlot[slotIndex];
                    if (vSlotToOffset[vSlot] == 0xFFFFFFFF) {
                        vSlotToOffset[vSlot] = numSlots;
                        ++numSlots;
                    }
                }
            }

            (*totalBufferSize) = (*memSize) * (numSlots + numSites);
	    *totalBufferSize *= 2;
        }
    }

    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::ReadStartAddr ( const char * wavename, unsigned int* startAddr )
{
    if (!startAddr) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if (startAddr) 
        *startAddr =  wave->GetAddress();
    
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::Enable ( const char * wavename,
	const unsigned int offset, const unsigned int length )
{
	if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
	FxWaveform * wave = GetWaveform (wavename);
	if (!wave) return MSD_UNKNOWN_WAVEFORM;

	MSD_STATUS status = MSD_OK;

	// Resolve the RegSendCap board cache if necessary (for instance Adapterboard change)
	if (wave -> GetMode() & FXWAVE_BDCACHE_DIRTY)
	    status = wave -> ResolveBoardCache ();

	// Update RunTime or check error condition of DVM 32-bit regsend/cap mode
	if ((status == MSD_OK) && (wave != NULL)) {
	    if ((wave -> GetMode () & FXWAVE_32BIT_MODE) &&  // Check 1: RegSend is in 32-bit mode
		(ev_RunTime.GetCurrentExecMode()) &&         // Check 2: Current execmode is DVM.
		(msd_read_int(TSSMODE) & EVr_AC_BUSY_BIT)) { // Check 3: Pattern running.
		EV_String errorStr;  // Display error : Error condition.
                // PAR UDIG - GetThreadName is gone and this file is defunct
		//errorStr.sprintf ("Unable to setup RegSend \"%s\" for the current evX2 pattern burst \"%s\". The FX2 digital option, in 32 channel mode, has limited RegSend and Capture capability for evX2 pattern executions. Per group of 8 tester channels (i.e. 0-3, 512-515) only 4 channels support RegSend and Capture operations in evX2 mode. The pins specified for the given waveform violate this rule.",
		//		  wave -> GetName (), ev_RunTime.GetThreadName ());
		// Critical error, will not returnn from UTL_ReportError()
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, errorStr.getString(), NULL, __FILE__, __LINE__);
		status = MSD_ERROR;
	    }
	    else { // Pattern Not Running : Update the run-time system BitMode data members. Error check will be done in Pattern Burst.
		wave -> UpdateRunTimeCache ();
	    }
	}

	if (MSD_OK == status) {
	    require_capture_busy_check = true;   // SPR122721, 123735, 127656
						 // The first read after enable checks for capture busy.
                                           	 // Subsequent reads don't need to do this.

	    status = FxWaveformMemory::Enable ( wave, offset, length, FXWAVE_CPU_START );
	}

	return status;
}

MSD_STATUS CaptureMemoryMux2::LoadDirect ( const EV_Pgid& board, const unsigned int address, const unsigned int size, const unsigned short * data)
{
    msd_write_int (CAPADDR, board, (int)address);
    for (unsigned int i = 0; i < size; i++) 
    {
        msd_write_int (CAPDATA, board, (int)(data[i]));
    }
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::ReadDirect ( const EV_Pgid& boards, const unsigned int address, const unsigned int size, int32 * data)
{
    MSD_STATUS sts;

    if (EVm_GetBaselineInfo() < 1) {
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
        ev_SiteIterator sIter( sites );
        int site = sIter.Start ();

        int32 channels[32], chnum = 0;

        MsdPinIterator i(boards);
        for (i.Start(); !i.Done(); i.Next()) { 
            channels[chnum] = i.Pin().GetTCNum(site); 
            chnum++; 
        }

	InhibitCapture(boards);
	
        sts = msd_read_memory (CAPDATA, CAPADDR, chnum, channels, (int)address, size, data) ? MSD_OK : MSD_ERROR;
    }
    else
        sts = BurstReadDirect(boards, address, size, data);

    return sts;
}

MSD_STATUS CaptureMemoryMux2::Arm (FxWaveform *wave, const EV_Pgid& board, const EV_Pgid& pins,
                               const unsigned int chan1, const unsigned int chan2,
                               const unsigned int address, const unsigned int inSize,
                               const unsigned short width, unsigned short mode,
                               const unsigned short trigger)
{
  const int MuxMode = 2;
  // In order to avoid problems with Reg Send it was necessary to undo a change in FxWaveformMemory::Enable(...)
  // This function used to deliver size as len (number of vectors) but now delivers len * VectorSize.  The following
  // will re-adjust that size to what we expect;
  unsigned int size = inSize / (((width - 1) / 16) + 1);

  unsigned int ExCapDatSel[]   = { 
                                   0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 
			  	   0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0, 0xc0c0c0c0 
                                 };

    unsigned int chanMask     = 0;
    unsigned int chanMask32   = 0;  // Used only for FX2 boards in 32 channel mode
    unsigned int SerSel_0     = 0;
    unsigned int SerSel_512   = 0;
    unsigned short chanNum     = 0;
    unsigned int chan;
    int chidx;
    unsigned int bchan       = board.GetTCNum();
    boolean IsFX2            = IsFx2Board(bchan) || IsHSBoard(bchan);
    boolean dual_stream      = false;

    Fx2ChannelMapper cmap;
    MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);
    
    if(true == IsFX2) {

      unsigned int chan_2 = TR_NULL_PIN;
      if(mode & FXWAVE_SERIAL) {
          // is dual_stream?
	  const FxWaveformSerialCaptureSlotMapArray* serialCaptureSlotMap = wave->GetSerialCaptureSlotMapArray();
	  const FxWaveformSerialCaptureSlotMap &slotMap = serialCaptureSlotMap->serial_capture_slot_map[PEC_IDX_FROM_CHAN(bchan)];
	  chan_2 = slotMap.stream2_channel;
	  dual_stream = (chan_2 != TR_NULL_PIN);
      }

      // Setup CapDatSel & CapSerSel for FX2 type cards
      cmap.Init(pins, MuxMode);
      for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
	if(((chan & 0x1ff) - ( chan % 16)) == bchan) {
	  // Do this for the mux master channel
	  unsigned16 AfterPmdpChan =  cmap.GetAfterPmdpChannel(chan);
          unsigned16 CapChan =  cmap.GetCaptureChannel(chan);
	  unsigned32 SerSelMask = (FXWAVE_PARALLEL == (mode & FXWAVE_PARALLEL)) ? 0x3 : ((chan == chan_2) ? 0x2 : 0x1);

	  if(16 > AfterPmdpChan) {
	    SerSel_0 |= (SerSelMask << (AfterPmdpChan * 2));
	    SerSel_0 |= (SerSelMask << ((AfterPmdpChan + 1) * 2));
	  }
	  else {
	    SerSel_512 |= (SerSelMask << ((AfterPmdpChan - 16) * 2 ));
	    SerSel_512 |= (SerSelMask << (((AfterPmdpChan + 1) - 16) * 2 ));
	  }
	  

	  ExCapDatSel[CapChan / 4] &= ~(0x40 << ((CapChan % 4) * 8));  // Remove the mask bit
	  ExCapDatSel[CapChan / 4] |= ((AfterPmdpChan << ((CapChan % 4) * 8)));
	  chanNum++;
	  // ...and for the mux slave channel
	  AfterPmdpChan =  cmap.GetAfterPmdpChannel(chan + 1);
          CapChan =  cmap.GetCaptureChannel(chan + 1);
	  ExCapDatSel[CapChan / 4] &= ~(0x40 << ((CapChan % 4) * 8));  // Remove the mask bit
	  ExCapDatSel[CapChan / 4] |= ((AfterPmdpChan << ((CapChan % 4) * 8)));
	  chanNum++;
	}
      }
    }
    else {
      // Setup CapSerSel values for non-FX2 cards
      if (mode & FXWAVE_PARALLEL) {
	for (chidx = 0; chidx<16; chidx++) {
	  if (chan1 & (1 << chidx)) { 
	    chanMask |= (0x3 << ((chidx + 0) * 2)); chanNum++;  // Surviving Chan
	    chanMask |= (0x3 << ((chidx + 1) * 2)); chanNum++;  // Mux Chan
	  }
	}
      }
      else if (mode & FXWAVE_SERIAL) {
	for (chidx = 0; chidx<16; chidx++) {
	  if (chan1 & (1<<chidx)) { 
	    chanMask |= (0x1 << ((chidx + 0) * 2)); chanNum++;   // Surviving Chan
	    chanMask |= (0x1 << ((chidx + 1) * 2)); chanNum++;   // Mux Chan
	  }
	}
      }
    }
    
    if (!chanNum) return MSD_ALLOCATION_FAILED;

    int NumChan = 0;
    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if(((chan & 0x1ff) - ( chan % 16)) == bchan) {
	NumChan++;
        unsigned16 AfterPmdpChan =  cmap.GetAfterPmdpChannel(chan);
	// The output ports for ch 0..511 are 0..3,  for 512..1023 they are 4..7
	// The ExChanBit value adds 4 to the port value for ch >= 512
	unsigned int ExChanBit = (chan >= 512) ? 0x4 : 0; 
	// Program the surviving channel (chan) as well as the mux chan (chan + 1)
	for(int mchanofs = 0; mchanofs <= 1; ++mchanofs) {
	  unsigned int pmdp_bits = 0x05F4;  //  These bits are common to FX1, HS, & HD

	  // for HS/HD compatibility (HS, HD only bits)
	  pmdp_bits |= 0x180000;            // Set Capture Out enable and the write bit
	  if(IsFX2) {
	    pmdp_bits |= (cmap.GetPmdpCode(chan + mchanofs) << 16);
	  }
	  else {
	    pmdp_bits |= ((((AfterPmdpChan + mchanofs) % 4) | ExChanBit) << 16);  // Set the Capture Output Port bits for this chan
	  }
	  
	  msd_write_int (PMDP, EVm_ChannelToPgid(chan + mchanofs), pmdp_bits);
	}
      }
    }
    int width_adj = (mode & FXWAVE_SERIAL) ? 2 : 1;
    int vec_size = (((width - 1) / 2) / 16) + 1;              // Width / MuxMode
    int stop_vec = size * vec_size;

    if(mode & FXWAVE_PARALLEL) {
	stop_vec /= 2;                    // In parallel, <MuxMode> (2) vectors are sent with one Next
    }

    //Disable all capture modes
    DisableCaptureModes(board);

    msd_write_int (CAPMEMRST,  board, 0x33);                          // SW Reset
    msd_write_int (CAPADDR,    board, (int) address );               // Set start address
    // compare to NonMux dualStreamMemSizeRatio calculation, all the width values have been doubled
    int v2 = (width + 15)/16;
    int v1 = (width + 31)/32; 
    double dualStreamMemSizeRatio = ((double)v2)/v1;
    msd_write_int (CAPSTOPVEC, board, (int) (stop_vec*(dual_stream? dualStreamMemSizeRatio:1) -1 ));         // Set array size
    msd_write_int (CAPDATSIZ,  board, (int) ((width / width_adj) - 1));
    if (true == IsFX2) {
      msd_write_int (CAPDATSEL0,  board, (int) ExCapDatSel[0]);
      msd_write_int (CAPDATSEL1,  board, (int) ExCapDatSel[1]);
      msd_write_int (CAPDATSEL2,  board, (int) ExCapDatSel[2]);
      msd_write_int (CAPDATSEL3,  board, (int) ExCapDatSel[3]);
      msd_write_int (CAPDATSEL4,  board, (int) ExCapDatSel[4]);
      msd_write_int (CAPDATSEL5,  board, (int) ExCapDatSel[5]);
      msd_write_int (CAPDATSEL6,  board, (int) ExCapDatSel[6]);
      msd_write_int (CAPDATSEL7,  board, (int) ExCapDatSel[7]);
    }
    else {
      msd_write_int (CAPDATSELL,  board, (int) 0x76543210);
      msd_write_int (CAPDATSELH,  board, (int) 0xFEDCBA98);
    }

    if (true == IsFX2) {
      msd_write_int (CAPSERSEL,  board, (int) SerSel_0);
      msd_write_int (CAPSERSEL,  EVm_ChannelToPgid(bchan + 512), (int) SerSel_512);
    }
    else {
      msd_write_int (CAPSERSEL,  board, (int) chanMask);
    }

	int control = 0x0;
    if (mode & FXWAVE_PARALLEL) control = 0x2A2;
    else if (mode & FXWAVE_SERIAL)
    {
      control = 0x3A2;

        if (mode & FXWAVE_SERIAL_LSB) control |= 0x030;
        if (dual_stream) control |= 0x0c0;
    }

    // Does this board require 32 channel mode?
    control |= (cmap.Bit32ModeRequired()? 0xc000 : 0x8000);

    // Dual mux mode
    control |= 0x003;
    control |= 0x800; // disable Capture System Inhibit
    control |= 0x900000; // enable the read back of last two bits of capture count, i.e. LCV field
    msd_write_int (CAPCNL, board, control);
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux2::BurstReadDirect(const EV_Pgid& boards, const unsigned int addr, 
                                          const unsigned int size, int32 * data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    MsdChannelIterator i(boards);
    STEPREG* rawData = NULL;
    int dataIndex = 0;
    unsigned int thisSize = 0, thisAddr = 0;

    InhibitCapture(boards);
    
    if (size > FX1_MAX_BURST_READ_SIZE) 
        rawData = new STEPREG[FX1_MAX_BURST_READ_SIZE];
    else
        rawData = new STEPREG[size];

    for (i.Start(); !i.Done(); i.Next()) {
        UINT slot = msd_GetPecPhysicalSlot(i.Channel()/Num_MSD_Pins_per_PEC);

        thisAddr = addr;
        thisSize = size;
        while (thisSize > FX1_MAX_BURST_READ_SIZE) {
            DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, rawData);

            for (unsigned int j = 0; j < FX1_MAX_BURST_READ_SIZE; j++)
                data[dataIndex++] = rawData[j];

            thisSize -= FX1_MAX_BURST_READ_SIZE;
            thisAddr += FX1_MAX_BURST_READ_SIZE;
        }

        DoCaptureBurstRead(slot, thisAddr, thisSize, rawData);

        for (unsigned int j = 0; j < thisSize; j++)
            data[dataIndex++] = rawData[j];        
    }

    delete [] rawData;
    rawData = NULL;

    return MSD_OK;
}
                                            
MSD_STATUS CaptureMemoryMux2::BurstReadOneBoard(unsigned int slot, unsigned int addr, unsigned int size, 
                                            STEPREG* data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    unsigned int thisSize = size;
    unsigned int thisAddr = addr;
    while (thisSize > FX1_MAX_BURST_READ_SIZE) {
        DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, data + (thisAddr - addr));

        thisSize -= FX1_MAX_BURST_READ_SIZE;
        thisAddr += FX1_MAX_BURST_READ_SIZE;
    }

    DoCaptureBurstRead(slot, thisAddr, thisSize, data + (thisAddr - addr));

    return MSD_OK;
}


/////////////////////////////////////////////////////////////////////////////////
// Implementation of Quad Mux Mode CaptureMemory class
/////////////////////////////////////////////////////////////////////////////////
const unsigned int CaptureMemoryMux4::MemoryMask () const
{
	return FXWAVE_CAPTURE;
}

const unsigned int CaptureMemoryMux4::MemoryDepth () const
{
	return CAPTURE_SIZE;
}

CaptureMemoryMux4::CaptureMemoryMux4 () : FxWaveformMemory ()
{
    InitMemory();
}


MSD_STATUS CaptureMemoryMux4::DefineParallel ( 
	const char * wavename, const EV_Pgid& pins, const unsigned int length )
{
  const int MuxMode = 4;
  FxWaveform * wave = new FxWaveform;

  MSD_STATUS status = wave->Define (wavename, pins, FXWAVE_PARALLEL|FXWAVE_CAPTURE, pins.NumPins(), (length));

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
  status = cdef->Init(*this, pins, length, MuxMode);

  if (status != MSD_OK) {
      delete wave;
      wave = NULL;
      delete cdef;
      cdef = NULL;
      return status;
  }

  wave->SetMuxCaptureDef(cdef);

  status = Define (wave);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }
	
  if (pins.NumPins() <= 16) {
        wave->CreateSlotMap16();
  }
	
  return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::DefineSerial (
	const char * wavename, const EV_Pgid& pins, 
	const unsigned int length, const unsigned short width,
	const boolean msb )
{
  const int MuxMode = 4;
  FxWaveform * wave = new FxWaveform;
  
  MSD_STATUS status = wave->Define (wavename, pins, 
				    ((msb)?FXWAVE_SERIAL_MSB:FXWAVE_SERIAL_LSB)|FXWAVE_CAPTURE, (width * MuxMode), length);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  FxMuxCaptureDef * cdef = new FxMuxCaptureDef;
  status = cdef->Init(*this, pins, length, width, msb, MuxMode);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    delete cdef;
    cdef = NULL;
    return status;
  }

  wave->SetMuxCaptureDef(cdef);

  status = Define (wave);

  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    // delete cdef; Note : commented out as it would be deleted as part of wave destructor
    return (status == MSD_REDEFINE_OK) ? MSD_OK : status;
  }
	
  if (pins.NumPins() <= 16) {
    wave->CreateSlotMap16();
  }

  status = wave->CreateSerialCaptureSlotMapArray(); // do serial capture stream assignment
  if (status != MSD_OK) {
    delete wave;
    wave = NULL;
    return status;
  }

  return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::Clear ( const char * wavename )
{
    FxWaveform * wave = Free (wavename);

    if (wave == NULL)
        return MSD_UNKNOWN_WAVEFORM;

    delete wave;
    wave = NULL;
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::ReadMemSize ( const char * wavename, unsigned int offset, unsigned int numVectors, 
                                        unsigned int* memSize, unsigned int* totalBufferSize, 
                                        unsigned int* memStartAddr,unsigned int* adjustedMemStartAddr )
{
    if (!memSize) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if ( numVectors >= TR_NO_LONG )
        numVectors = wave->GetLength() - offset;

    if ( (offset + numVectors) > wave->GetLength () )
        return MSD_BAD_ARRAY_SIZE;

    unsigned int numMemLocs = numVectors * wave->GetVectorSize();
    unsigned int startAddr = wave->GetAddress() + offset * wave->GetVectorSize();
    unsigned int startAddrAdj = startAddr & 0xFFFFFFFC; // adjust for 4 vector boundary

    unsigned int lastAddr = startAddr + numMemLocs - 1;
    unsigned int lastAddrAdj = lastAddr | 0x03;

        *memSize = lastAddrAdj - startAddrAdj + 1;
	// And since we are in by 4 mux mode...
	*memSize *= 4;

    if (memStartAddr) 
        *memStartAddr = startAddr;
    
    if (adjustedMemStartAddr)
        *adjustedMemStartAddr = startAddrAdj;

    if (totalBufferSize) {
        // this logic has to be in sync with 16-bit Read routine
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
        unsigned int numSites = sites.NumberOfSites();
        ev_SiteIterator siteIter(sites);
        const FxWaveformSlotMap16* slotMap16 = wave->GetSlotMap16();

        bool naturalOrder = true;
        if (wave->GetMode() & FXWAVE_PARALLEL) {
            // check if any of the active sites needs bit-swizzling
            int site = siteIter.Start();
            while(naturalOrder && !siteIter.Done()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                naturalOrder = naturalOrder && siteMap.naturalOrder;
                site = siteIter.Next();
            }
        }

        if (naturalOrder) {
            (*totalBufferSize) = (*memSize) * numSites;
	    *totalBufferSize *= 4;
        }
        else {
            // Things get complicated. Parallel captures may use the same board
            // on more than one site, so have to count boards actually used
            // by active sites and also reserve first memSite*numSites for results
            // of bit-swizzling
            unsigned int numSlots = 0;
            int slotIndex, vSlot;
            unsigned int vSlotToOffset[Num_MSD_PECs];
            memset(vSlotToOffset, 0xFF, sizeof(vSlotToOffset));

            for (int site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) { 
                const FxWaveformSiteSlotMap16& siteMap = slotMap16->siteMap[site];
                for (slotIndex = 0; slotIndex < siteMap.numSlots; slotIndex++) {
                    vSlot = siteMap.virtSlot[slotIndex];
                    if (vSlotToOffset[vSlot] == 0xFFFFFFFF) {
                        vSlotToOffset[vSlot] = numSlots;
                        ++numSlots;
                    }
                }
            }

            (*totalBufferSize) = (*memSize) * (numSlots + numSites);
	    *totalBufferSize *= 4;
        }
    }

    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::ReadStartAddr ( const char * wavename, unsigned int* startAddr )
{
    if (!startAddr) 
        return MSD_ERROR;

    if (!wavename || wavename == 0 || wavename[0] == '\0') 
        return MSD_BAD_PARAM;
    FxWaveform * wave = GetWaveform (wavename);
    if (!wave) 
        return MSD_UNKNOWN_WAVEFORM;

    if (startAddr) 
        *startAddr =  wave->GetAddress();
    
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::Enable ( const char * wavename,
	const unsigned int offset, const unsigned int length )
{
	if (!wavename || wavename == 0 || wavename[0] == '\0') return MSD_BAD_PARAM;
	FxWaveform * wave = GetWaveform (wavename);
	if (!wave) return MSD_UNKNOWN_WAVEFORM;

	    require_capture_busy_check = true;   // SPR122721, 123735, 127656
						 // The first read after enable checks for capture busy.
                                           	 // Subsequent reads don't need to do this.

    return FxWaveformMemory::Enable ( wave, offset, length, FXWAVE_CPU_START );
}

MSD_STATUS CaptureMemoryMux4::LoadDirect ( const EV_Pgid& board, const unsigned int address, const unsigned int size, const unsigned short * data)
{
    msd_write_int (CAPADDR, board, (int)address);
    for (unsigned int i = 0; i < size; i++) 
    {
        msd_write_int (CAPDATA, board, (int)(data[i]));
    }
    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::ReadDirect ( const EV_Pgid& boards, const unsigned int address, const unsigned int size, int32 * data)
{
    MSD_STATUS sts;

    if (EVm_GetBaselineInfo() < 1) {
        ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
        ev_SiteIterator sIter( sites );
        int site = sIter.Start ();

        int32 channels[32], chnum = 0;

        MsdPinIterator i(boards);
        for (i.Start(); !i.Done(); i.Next()) { 
            channels[chnum] = i.Pin().GetTCNum(site); 
            chnum++; 
        }

	InhibitCapture(boards);
	
        sts = msd_read_memory (CAPDATA, CAPADDR, chnum, channels, (int)address, size, data) ? MSD_OK : MSD_ERROR;
    }
    else
        sts = BurstReadDirect(boards, address, size, data);

    return sts;
}

MSD_STATUS CaptureMemoryMux4::Arm (FxWaveform *wave, const EV_Pgid& board, const EV_Pgid& pins,
                               const unsigned int chan1, const unsigned int chan2,
                               const unsigned int address, const unsigned int inSize,
                               const unsigned short width, unsigned short mode,
                               const unsigned short trigger)
{
  int bchan                = board.GetTCNum();
  boolean IsFX2            = IsFx2Board(bchan) || IsHSBoard(bchan);
  boolean dual_stream      = (mode & FXWAVE_SERIAL) && IsFX2 && (chan2 != TR_NULL_PIN);

  // In order to avoid problems with Reg Send it was necessary to undo a change in FxWaveformMemory::Enable(...)
  // This function used to deliver size as len (number of vectors) but now delivers len * VectorSize.  The following
  // will re-adjust that size to what we expect;
  unsigned int size = inSize / (((width - 1) / 16) + 1);

    unsigned int  chanMask = 0;
    unsigned short chanNum  = 0;

    int          mchanofs[]  = { -2, -1, 0, 1 };
    unsigned int lc_cap_en[] = { 0, 0, 0x80000, 0xa0000 };  // Low  (16-bit mode) chan pmdp cap enable and output port code
    unsigned int hc_cap_en[] = { 0, 0, 0x90000, 0xb0000 };  // High (32-bit mode)chan pmdp cap enable and output port code
    if (mode & FXWAVE_PARALLEL)
    {
      for (int i = 0; i<16; i++) {
	if (chan1 & (1<<i)) { 
	  chanMask |= (0x3 << ((i - 2) *2)); chanNum++;   // Mux Chan
	  chanMask |= (0x3 << ((i - 1) *2)); chanNum++;   // Mux Chan
	  chanMask |= (0x3 << ((i + 0) *2)); chanNum++;   // Surviving Chan
	  chanMask |= (0x3 << ((i + 1) *2)); chanNum++;   // Mux Chan
	}
      }
    }
    else if (mode & FXWAVE_SERIAL) 
    {
      for (int i = 0; i<16; i++) {
	if (chan1 & (1<<i)) { 
	  // In qcm mode the sersel register is programmed to parallel capture even in serial mode
	  chanMask |= (0x3 << ((i - 2) * 2)); chanNum++;   // Mux Chan
	  chanMask |= (0x3 << ((i - 1) * 2)); chanNum++;   // Mux Chan
	  chanMask |= (0x3 << ((i + 0) * 2)); chanNum++;   // Surviving Chan
	  chanMask |= (0x3 << ((i + 1) * 2)); chanNum++;   // Mux Chan
	}
      }
    }

    if (!chanNum) return MSD_ALLOCATION_FAILED;

    int chan = 0;

    msd_write_int(PEBIBBMD, board, 0xc0000000);  // Turn on 32 channel mode

    MsdChannelIterator iterator (pins, MSD_ACTIVE_SITES);
    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if((chan - ( chan % 16)) == bchan) {
	// Program the surviving channel (chan) as well as the mux 3 chans (chan-2, chan-1, and chan+1)
	for(int idx = 0; idx <= 3; ++idx) {
	  unsigned int pmdp_lc_bits = 0x100504 | lc_cap_en[idx];  // Low channel PMDP bits
	  unsigned int pmdp_hc_bits = 0x100504 | hc_cap_en[idx];  // High channel PMDP bits

	  msd_write_int (PMDP, EVm_ChannelToPgid(chan + mchanofs[idx]), pmdp_lc_bits);
	  msd_write_int (PMDP, EVm_ChannelToPgid(512 + chan + mchanofs[idx]), pmdp_hc_bits);
	}
      }
    }

    msd_write_int(PEBIBBMD, board, 0x80000000);  // Revert to 16 channel mode

    int width_adj = (mode & FXWAVE_SERIAL) ? 4 : 1;
    int vec_size = (((width - 1) / 4) / 16) + 1;       // Width / MuxMode
    int stop_vec = size * vec_size;

    if(mode & FXWAVE_PARALLEL) {
	stop_vec /= 4;                    // In parallel, <MuxMode> (4) vectors are sent with one Next
    }

    //Disable all capture modes
    DisableCaptureModes(board);

    msd_write_int (CAPMEMRST,  board, 0x33);                        // SW Reset
    msd_write_int (CAPADDR,    board, (int) address );             // Set start address
    int v2 = (width + 31)/32;
    int v1 = (width + 63)/64; 
    double dualStreamMemSizeRatio = ((double)v2)/v1;
    msd_write_int (CAPSTOPVEC, board, (int) (stop_vec*(dual_stream?dualStreamMemSizeRatio:1) - 1));       // Set array size
    msd_write_int (CAPDATSIZ,  board, (int) ((width / width_adj) - 1));
    msd_write_int (CAPDATSELL,  board, (int) 0x76543210);
    msd_write_int (CAPDATSELH,  board, (int) 0xfedcba98);
    msd_write_int (CAPSERSEL,  board, (int) chanMask);

    int control = 0x0;
    if(mode & FXWAVE_PARALLEL) {
      control = 0x2A2;
    }
    else if(mode & FXWAVE_SERIAL) {
      control = 0x3A2;

      if (mode & FXWAVE_SERIAL_LSB) control |= 0x030;
      if (dual_stream) control |= 0x0c0;
    }

    // Quad mux mode
    control |= 0x3000;
    control |= 0x800; // disable Capture System Inhibit
    control |= 0x900000; // enable the read back of last two bits of capture count, i.e. LCV field

    msd_write_int (CAPCNL, board, control);

    // Finally, write the PSTMUX register for qcm capture mode
    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      if((chan - ( chan % 16)) == bchan) {
	msd_write_int(PSTMUX, EVm_ChannelToPgid(chan), 0xf0000000);
      }
    }

    boolean lsb_first = ((mode & FXWAVE_SERIAL_LSB) == FXWAVE_SERIAL_LSB);
    // In x4 mux mode, whatever channel the user has chosen as the capture channel 
    // must be routed to capture channel 2 meaning that the 4 channels for the mux 
    // will be capture channels 0..3.  Similarly, when dual capture is implemented, 
    // the second capture channel must be routed to capture channels 4..7
    if(mode & FXWAVE_SERIAL) {
      // CAPDATSEL needs to be reprogrammed if the capture channel is any other than board channel 2
      msd_write_int(CAPDATSELH,  board, 0x00000000);
      if(chan1 == 0x4) {
	msd_write_int(CAPDATSELL,  board, lsb_first ? 0x00003210 : 0x00000123);
      }
      if(chan1 == 0x40) {
	msd_write_int(CAPDATSELL,  board, lsb_first ? 0x00007654 : 0x00004567);
      }
      if(chan1 == 0x400) {
	msd_write_int(CAPDATSELL,  board, lsb_first ? 0x0000ba98 : 0x000089ab);
      }
      if(chan1 == 0x4000) {
	msd_write_int(CAPDATSELL,  board, lsb_first ? 0x0000fedc : 0x0000cdef);
      }
    }

    return MSD_OK;
}

MSD_STATUS CaptureMemoryMux4::BurstReadDirect(const EV_Pgid& boards, const unsigned int addr, 
                                          const unsigned int size, int32 * data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    MsdChannelIterator i(boards);
    STEPREG* rawData;
    UINT slot;
    int dataIndex = 0;
    unsigned int thisSize, thisAddr;

    InhibitCapture(boards);
    
    if (size > FX1_MAX_BURST_READ_SIZE) 
        rawData = new STEPREG[FX1_MAX_BURST_READ_SIZE];
    else
        rawData = new STEPREG[size];

    for (i.Start(); !i.Done(); i.Next()) {
      slot = msd_GetPecPhysicalSlot( (i.Channel()/Num_MSD_Pins_per_PEC)&Num_MSD_Slot_Mask);

        thisAddr = addr;
        thisSize = size;
        while (thisSize > FX1_MAX_BURST_READ_SIZE) {
            DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, rawData);

            for (unsigned int j = 0; j < FX1_MAX_BURST_READ_SIZE; j++)
                data[dataIndex++] = rawData[j];

            thisSize -= FX1_MAX_BURST_READ_SIZE;
            thisAddr += FX1_MAX_BURST_READ_SIZE;
        }

        DoCaptureBurstRead(slot, thisAddr, thisSize, rawData);

        for (unsigned int j = 0; j < thisSize; j++)
            data[dataIndex++] = rawData[j];        
    }

    delete [] rawData;
    rawData = NULL;

    return MSD_OK;
}
                                            
MSD_STATUS CaptureMemoryMux4::BurstReadOneBoard(unsigned int slot, unsigned int addr, unsigned int size, 
                                            STEPREG* data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    unsigned int thisSize = size;
    unsigned int thisAddr = addr;
    while (thisSize > FX1_MAX_BURST_READ_SIZE) {
        DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, data + (thisAddr - addr));

        thisSize -= FX1_MAX_BURST_READ_SIZE;
        thisAddr += FX1_MAX_BURST_READ_SIZE;
    }

    DoCaptureBurstRead(slot, thisAddr, thisSize, data + (thisAddr - addr));

    return MSD_OK;
}



/////////////////////////////////////////////////////////////////////////////////
// Implementation of Histogram CaptureMemory class
/////////////////////////////////////////////////////////////////////////////////
const unsigned int CaptureMemoryHistogram::MemoryMask () const
{
	return FXWAVE_HISTOGRAM;
}

////////////////////////////////////////////////////////////////////////////////////////
const unsigned int CaptureMemoryHistogram::MemoryDepth () const
{
	return CAPTURE_SIZE;
}

////////////////////////////////////////////////////////////////////////////////////////
CaptureMemoryHistogram::CaptureMemoryHistogram () : FxWaveformMemory ()
{
    InitMemory();
}

#define CAPHCNL_BUSY  (0x80000000)
#define CAPHCNL_DR_OV (0x00800000)


////////////////////////////////////////////////////////////////////////////////////////
MSD_STATUS CaptureMemoryHistogram::LoadDirect ( const EV_Pgid& board, const unsigned int address, const unsigned int size, const unsigned short * data)
{
    msd_write_int (CAPADDR, board, (int)address);

    for (unsigned int i = 0; i < size; i++) 
    {
        msd_write_int (CAPDATA, board, (int)(data[i]));
    }
    return MSD_OK;
}

////////////////////////////////////////////////////////////////////////////////////////
MSD_STATUS CaptureMemoryHistogram::Arm (FxWaveform * wave)
{
  FxHistogramDef       * hdef = wave->GetHistogramDef();
  FxHistogramReadCache * cdef = wave->GetHistogramRCache();

  boolean          IsParallel          = hdef->GetIsParallel();
  boolean          IsSerial            = !IsParallel;
  short        *   WeightTable         = hdef->GetWeightTable();
  boolean          WeightTableNotUsed  = (NULL == WeightTable);
  boolean          WeightTableUsed     = !WeightTableNotUsed;
  int              WeightTableSz       = -1;
  int              OrderedChans[24];
  memset (OrderedChans, 0, sizeof (OrderedChans));
  int              idx = 0;
  int              hpdsdefidx = 0;
  int              Site = 0, site = 0;
  // Histogram capture register variables
  unsigned int     CapHPDS[6]          = { 0 };
  unsigned int     CapHCNL             = 0;
  unsigned int     CapHGCONV           = 0;
  int              CardNum             = 0;
  ev_multi_boolean lIsStopped;

  const EV_Pgid    pins                = wave->GetPins();
  int              NumChans            = 0;
  ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
  ev_SiteIterator siteIter(sites);
  ev_SiteIterator siter(sites);

  for(site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next()) {
    for(idx = 0; idx < 6; ++idx) {
      CapHPDS[idx] = 0x80808080;
    }
  CapHCNL   = 0;
  CapHGCONV = 0;
  CardNum   = 0;
  NumChans  = (IsParallel) ? pins.NumPins() :hdef->GetNumADCBits();
    // CapHCNL NHP bits
    // Number of histograms is set here for parallel and for interleaved serial.  
    // This value will be re-set later if we are in non-interleaved serial mode
    CapHCNL |= (0x10 | (hdef->GetNumConverters() - 1));
    // CapHCNL Enable bit
    CapHCNL |= 0x60;
    // CapHCNL SG bit (signed data)
    CapHCNL |= (0x100 | ((hdef->GetIs2Comp()) << 7));
    // CapHCNL Serial Mode bit
    int smode = 0;  // Parallel ADC mode
    if(IsSerial) {
      smode = (hdef->GetIsMsb()) ? 1 : 2;
    }
    CapHCNL |= (0x800 | ((smode & 0x3) << 9));
    
    // CapHCNL ADCSiz bits
    int numadcbits = hdef->GetNumADCBits() - 1;
    CapHCNL |= (0x20000 | (numadcbits << 12));
    
    // CapHCNL PARW bits
    int parw = hdef->GetNumParWords() - 1;
    CapHCNL |= (0x400000 | (parw << 20));
    
    if(WeightTableUsed) {
      WeightTableSz = hdef->GetWTSize();
    }

    msd_start_block_write(0);  // parameter is unused
    // Fill the variables for the CapHPDS registers
    if(IsParallel) {
      MsdPinIterator piter(pins);
      int idx = 0;
      piter.Start();
      Site  = site;
      CardNum = piter.Pin().GetTCNum(site) / PINS_PER_PE;
      // This loop supplies all of the channels in non-WeightTable mode.  It also supplies the Ordered
      // ADC bus channels  for WeightTable mode.
      for (idx = 0; !piter.Done(); piter.Next(), idx++) {
	OrderedChans[idx] = piter.Pin().GetTCNum(site) % PINS_PER_PE;  // This expression is NOT 32 channel safe
	// While we're at it, we can setup the PMDP for this channel as well
	int chan = piter.Pin().GetTCNum(site);
	msd_write_int (PMDP, EVm_ChannelToPgid(chan), (0x1805f4 | ((chan % 4) << 16)));
      }

      // Program the HPDS reg array when there is no Weight Table
      if(WeightTableNotUsed) {
	hpdsdefidx = NumChans - 1;
	while(0 <= hpdsdefidx) {
	  // 0x80 is write enable, all bits are in LoadWord 0
	  CapHPDS[hpdsdefidx / 4] |= ((0x80 | OrderedChans[(NumChans - 1) - hpdsdefidx]) << (8 * (hpdsdefidx % 4))); 
	  --hpdsdefidx;
	}
      }

      // Program the HPDS reg array when there is a Weight Table
      if(WeightTableUsed) {
	int LoadWord, NumLoadWords;
	int NumBusChans = NumChans;  // With a WeightTable NumChans represents the number of ADC bus channels
	NumChans = 0;                // The number of channels (total adc bits) if found by evaluating the WeightTable
	int OrderedChanidx = 0;
	for(idx = 0; idx < WeightTableSz; ++idx) {
	  if(-1 != WeightTable[idx]) {
	    ++NumChans;
	  }
	}
	NumLoadWords = 1 + ((NumChans - 1) / NumBusChans);
	hpdsdefidx = NumChans - 1;

	int WeightTableIdx = 0;
	while(WeightTableSz > WeightTableIdx) {
	  if(-1 != WeightTable[WeightTableIdx]) {
	    //	  LoadWord = NumLoadWords - (hpdsdefidx / NumBusChans);
	    LoadWord = (WeightTableIdx / NumBusChans);
	    CapHPDS[hpdsdefidx / 4] |= ((0x80 | (LoadWord << 5) | OrderedChans[WeightTableIdx % NumBusChans]) << (8 * (hpdsdefidx % 4)));
	    --hpdsdefidx;
	  }
	  ++WeightTableIdx;
	}
      }
    }

    if(IsSerial) {
      int hpdsdefidx = 0;
      int idx = 0;
      // What card are we on?  All pins passed to us will be on the same card
      MsdChannelIterator siter(pins);
      for(siter.Start(); !siter.Done(); siter.Next()) {
	if( siter.Site() == site) {
	  break;
	}
      }
      int channel = siter.Channel();
      Site = siter.Site();
      CardNum  = channel / PINS_PER_PE;
      // Now that we know the card num we can get the number of
      int   NumChans = hdef->GetSerialCardChans(CardNum);
      int * ChanMap  = hdef->GetPECChanMap(CardNum);
      // If we are in non-interleaved serial (this includes concurrent serial) then a NumChans > 1
      // must also be programmed into the CapHCnl NHP bits
      if((!hdef->GetIsInterleavedSerial()) && (NumChans > 1)) {
	CapHCNL &= ~0xf;    // Clear out existing NHP bits
	CapHCNL |= (NumChans - 1);
      }

      if(hdef->GetIsInterleavedSerial()) {
          for(idx = 0; idx < NumChans; ++idx) {
              CapHPDS[idx / 4] |= ((0x80 | (ChanMap[0] % 16)) << (8 * (idx % 4)));
          }
          // While we're at it, we can setup the PMDP for this channel as well
          int chan = ChanMap[0];
          msd_write_int (PMDP, EVm_ChannelToPgid(chan), (0x1805f4 | ((chan % 4) << 16)));
      }
      else {
          for(idx = 0; idx < NumChans; ++idx) {
              CapHPDS[hpdsdefidx / 4] |= ((0x80 | (ChanMap[hpdsdefidx] % 16)) << (8 * (hpdsdefidx % 4)));
              // While we're at it, we can setup the PMDP for this channel as well
              int chan = ChanMap[hpdsdefidx];
              msd_write_int (PMDP, EVm_ChannelToPgid(chan), (0x1805f4 | ((chan % 4) << 16)));
              
              ++hpdsdefidx;
          }
      }

      // Clear the interleaved serial bit
      CapHCNL |= 0x20000000;
      // If we are in interleaved  serial mode we need to set a caphcnl bit to enable
      if(hdef->GetIsInterleavedSerial()) {
	CapHCNL |= 0x10000000;
      }
    }

    int CardCh = CardNum * PINS_PER_PE;

    //Disable all capture modes
    DisableCaptureModes(EVm_ChannelToPgid(CardCh));

    msd_write_int(CAPMEMRST,  EVm_ChannelToPgid(CardCh), 0x33);                        // SW Reset
    msd_write_int(CAPHCNL,    EVm_ChannelToPgid(CardCh), CapHCNL);
    for(idx = 0; idx < 6; ++idx) {
      msd_write_int(CAPHCNL,  EVm_ChannelToPgid(CardCh), (0x8000000 | (idx << 24)));
      msd_write_int(CAPHPDS,  EVm_ChannelToPgid(CardCh), CapHPDS[idx]);
    }

    msd_execute_block_write();
  }

  // Write the regcap clear bit in CAPHCNL
  msd_write_int(CAPHCNL,    pins, 0xc0000);
  MSD_STATUS status = Wait(wave, 2.0, lIsStopped);

  // This programs the global # conversions, it also acts as an arm, setting the
  // busy bit in caphcnl high
  CapHGCONV = (hdef->GetNumConversions()) * (hdef->GetNumConverters());
  msd_write_int(CAPHGCONV, pins, CapHGCONV);

  if(MSD_OK != status) {
    return status;
  }

  for(site = siteIter.Start(); !siteIter.Done(); siteIter.Next()) {
    if(site == Site) {
    if(lIsStopped[site] == false) {
      status = MSD_ERROR;
    }
  }
  }
  cdef->Clear();
  return status;
}

////////////////////////////////////////////////////////////////////////////////////////
MSD_STATUS CaptureMemoryHistogram::Wait(FxWaveform * wave, const double timeout, ev_multi_boolean & stopped)
{
    if (!wave) return MSD_UNKNOWN_WAVEFORM;

    double  timeF1 = 0.0, timeF2 = 0.0, timeElapsed = 0.0;
    boolean isRunning = true;

    ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES));
    ev_SiteIterator siteIter(sites);

    timeF1=StiIDriver::GetSystemTimeInSeconds();

    EV_Pgid pins = wave->GetPins();

    unsigned short mode = wave->GetMode() & FXWAVE_DATATYPE;
    
    stopped = ev_read_rth_status(pins, (float)timeout);

    return MSD_OK;
}

////////////////////////////////////////////////////////////////////////////////////////
MSD_STATUS CaptureMemoryHistogram::BurstReadOneBoard(unsigned int slot, unsigned int addr, unsigned int size, 
                                            STEPREG* data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    unsigned int thisSize = size;
    unsigned int thisAddr = addr;
    while (thisSize > FX1_MAX_BURST_READ_SIZE) {
        DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, data + (thisAddr - addr));

        thisSize -= FX1_MAX_BURST_READ_SIZE;
        thisAddr += FX1_MAX_BURST_READ_SIZE;
    }

    DoCaptureBurstRead(slot, thisAddr, thisSize, data + (thisAddr - addr));

    return MSD_OK;
}


// Not used by this class
 MSD_STATUS CaptureMemoryHistogram::ReadDirect(const EV_Pgid& boards, const unsigned int addr, 
                                          const unsigned int size, int32 * data)
{
  return MSD_ERROR;
}

// Not used by this class
MSD_STATUS CaptureMemoryHistogram::Arm (FxWaveform *wave, const EV_Pgid& board, const EV_Pgid& pins,
                               const unsigned int chan1, const unsigned int chan2,
                               const unsigned int address, const unsigned int inSize,
                               const unsigned short width, unsigned short mode,
                               const unsigned short trigger)
{
  return MSD_ERROR;
}

/////////////////////////////////////////////////////////////////////////////////
// Implementation of DigRF3G CaptureMemory class
/////////////////////////////////////////////////////////////////////////////////

const unsigned int CaptureMemoryDigRF3G::MemoryMask () const
{
	return FXWAVE_DIGRF3G;
}

const unsigned int CaptureMemoryDigRF3G::MemoryDepth () const
{
	return CAPTURE_SIZE;
}

CaptureMemoryDigRF3G::CaptureMemoryDigRF3G () : FxWaveformMemory ()
{
    InitMemory();
}

MSD_STATUS CaptureMemoryDigRF3G::Arm(FxWaveform * wave)
{
    MSD_STATUS ret_status = MSD_OK;
    // Get the parameters specific to this waveform
    FxWaveformParams * Params  = wave->GetFxWaveParams();
    DigRF3GReadCache * RdCache = DigRF3GReadCache::GetInstance();

    // Check to see if we are trying to enable a lane multiple times
    if(false == DigRF3GEnableTracker::GetInstance()->UpdateEnable(wave)) {
        return MSD_ERROR;
    }

    ret_status = RdCache->CacheUpdateEnable(Params->DigRF3g.chan_list, Params->DigRF3g.chlist_size);
    if(MSD_OK != ret_status) {
        return ret_status;
    }
    
    // DigRF3g can support up to 4 concurrent captures per PEC.  Each capture
    // uses a lane.  There are 4 lanes per PEC and each lane corresponds to one
    // of the 4 patgens per PEC.
    // At most, one tester channel can be specified per patgen.  The pgid has
    // already been checked and verified to comply with the rules of DigRF3G
    // capture.
    for(int chidx = 0; chidx < Params->DigRF3g.chlist_size; ++chidx) {
        int chan = Params->DigRF3g.chan_list[chidx];
        // Make a Pgid from the base channel of the board that chan lives on
        int bdchan = PEC_BASE_FROM_CHAN(chan);
	int lanechan = DIGRF_LANE_CH_FROM_TCH(chan);
        EV_Pgid bdpgid   = EVm_ChannelToPgid(bdchan);
	EV_Pgid lanepgid = EVm_ChannelToPgid(lanechan);
	// Disable all capture modes
	DisableCaptureModes(lanepgid, true);

	//CapSerSel - set all channels to parallel capture
	unsigned32 CapSerSel  = 0xffffffff;
	// CapDatSel registers (L&H) are set to straight, unscrambled mapping
	unsigned32 CapDatSelL = 0x76543210;
	unsigned32 CapDatSelH = 0xfedcba98;
	// CapMMsk - Secret sauce, set to 0xffff because Tim and Rakesh say so
	unsigned32 CapMMsk    = 0xffffffff;

	// CapRCNL - initial value, sets all write protect bits high, sets 
	// enable high, search mode low, and loop flag address to 0
	unsigned32 CapRCNL    = 0x001408e0;
	// CapRchMsk - Set to allow all logical channels
	unsigned32 CapRchMsk  = 0x00000000;
	// CapRSync - Set to 0xa84b, the value specified in the DigRF3g spec
	unsigned32 CapRSync   = 0x0000a84b;
	// CapRSyncM - set this mask to enable searching of all CapRSync bits
	unsigned32 CapRSyncM  = 0x00000000;

	//Set the custom payload size
	CapRCNL |= ((Params->DigRF3g.payload_sz & 0x3f) << 12);
	// Set the strobe count
	CapRCNL |= ((Params->DigRF3g.mux_mode & 0x7) << 8);
	// Set the digrf3g arm bit;
	CapRCNL |= 0x00600000;

	// Set the logical channel mask
	CapRchMsk = ~(Params->DigRF3g.lchan_mask) & 0xffff;
	    
	msd_write_int (CAPMEMRST, bdpgid,   0x00000033);                  // SW Reset
	msd_write_int(CAPCNL,     bdpgid,   0x00002aaa);
	msd_write_int(CAPSERSEL,  bdpgid,   0xffffffff);
	msd_write_int(CAPDATSELL, bdpgid,   0x76543210);
	msd_write_int(CAPDATSELH, bdpgid,   0xfedcba98);
	msd_write_int(CAPMMSK,    bdpgid,   0xffffffff);
	msd_write_int(CAPADDR,    bdpgid,   0);
	msd_write_int(CAPRCNL,    lanepgid, CapRCNL);
	msd_write_int(CAPRCHMSK,  lanepgid, CapRchMsk);
	msd_write_int(CAPRSYNC,   lanepgid, CapRSync);
	msd_write_int(CAPRSYNCM,  lanepgid, CapRSyncM);

	// Now program the pmdp registers as required for this lane.
	switch(Params->DigRF3g.mux_mode) {
	case 1:
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan), 0x1805f4);
	break;
	case 2:
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan), 0x1805f4);
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan+1), 0x1905f4);
	break;
	case 4:
	  // msd_write_int(PSTMUX, EVm_ChannelToPgid(chan), 0xf0000000);  // Set 4X mux mode

	    msd_write_int(PEBIBBMD, bdpgid, 0xc0000000);   // Turn on 32 channel mode

	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-2), 0x100504);       // No channel enabled
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-1), 0x100504);       // No channel enabled
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-0), 0x180504);
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan+1), 0x1a0504);

	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-2+512), 0x100504);   // No channel enabled
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-1+512), 0x100504);   // No channel enabled
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan-0+512), 0x190504);
	    msd_write_int(PMDP, EVm_ChannelToPgid(chan+1+512), 0x1b0504);

	    msd_write_int(PEBIBBMD, bdpgid, 0x80000000);   // Revert to 16 channel mode
	break;
	}
    }
    // Finally, write the PSTMUX register for qcm capture mode, only in 4x mux mode
    if(4 == (Params->DigRF3g.mux_mode)) {
        for(int chidx = 0; chidx < Params->DigRF3g.chlist_size; ++chidx) {
	    int chan = Params->DigRF3g.chan_list[chidx];
	    msd_write_int(PSTMUX, EVm_ChannelToPgid(chan), 0xf0000000);
	}
    }
    return MSD_OK;
}

MSD_STATUS CaptureMemoryDigRF3G::VerifyPins(FxWaveform * wave)
{
    int chan;
    short unique_pg[MAX_FX1_PATGEN];
    char ebuf[512];

    memset(unique_pg, (char)-1, sizeof(unique_pg));

    FxWaveformParams * Params = wave->GetFxWaveParams();

    MsdChannelIterator iterator (wave->GetPins(), MSD_ACTIVE_SITES);
    Params->DigRF3g.chlist_size = 0;
    for(chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
        // Each channel must be an HS channel
        if(!IsHSBoard(chan)) {
	    sprintf(ebuf, "DigRF3G tester channels must reside on a PecHS card.  "
		          "Tester channel %d does not meet this requirement", chan);
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, ebuf, NULL, __FILE__, __LINE__);
	    return MSD_ERROR;
      }
        // Each channel must belong to a unique patgen
        if(-1 != (unique_pg[PEC_BASE_CHAN(chan) / CH_NUM_PATGEN_PER_PEC])) {
	    // Non-uniqe patgen
	    sprintf(ebuf, "There may be only one DigRF3G Capture channel defined per patgen.  "
		          "Tester channels %d and %d both reside on the same patgen", 
		          chan, (unique_pg[PEC_BASE_CHAN(chan) / CH_NUM_PATGEN_PER_PEC]));
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, ebuf, NULL, __FILE__, __LINE__);
	    return MSD_ERROR;
	}
        // In 2 way mux mode the user is restricted to defining pins that resolve to 
        // even numbered tester channels
        if(2 == Params->DigRF3g.mux_mode) {
            if(0 != (chan % 2)) {
	        sprintf(ebuf, "In dual pin mux mode each pin must resolve to an even numbered "
			      "tester channel.  Tester channel %d does not meet this requirement", chan);
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ebuf, NULL, __FILE__, __LINE__);
		return MSD_ERROR;
	    }
	}
	// In 4 way mux mode the user is restricted to defining pins that resolve to 
	// a mod 0 channel + 2
	if(4 == Params->DigRF3g.mux_mode) {
            if(2 != (chan % 4)) {
	        sprintf(ebuf, "In quad pin mux mode each pin must resolve to tester channel that "
			      "is the third channel of a patgen.  Tester channel %d does not meet this "
			      "requirement", chan);
		UTL_ReportError(UTL_ERR_GENERIC_WARNING, ebuf, NULL, __FILE__, __LINE__);
		return MSD_ERROR;
	    }
	}
	unique_pg[PEC_BASE_CHAN(chan) / CH_NUM_PATGEN_PER_PEC] = chan;
    }
    return MSD_OK;
}


MSD_STATUS CaptureMemoryDigRF3G::ResolveWaveFormCache(FxWaveform * wave)
{
  MSD_STATUS sts = MSD_OK;;
    
    if(wave->IsWaveformCacheDirty()) {
        sts = VerifyPins(wave);
	if(MSD_OK == sts) {
	    FxWaveformParams * Params = wave->GetFxWaveParams();
	    MsdChannelIterator iterator(wave->GetPins(), MSD_ACTIVE_SITES);
	    Params->DigRF3g.chlist_size = 0;
	    for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
	        Params->DigRF3g.chan_list[Params->DigRF3g.chlist_size] = chan;
	        Params->DigRF3g.site_list[Params->DigRF3g.chlist_size++] = iterator.Site();
	    }
	    
	    sts = Define(wave);
	}
    }
    return sts;
}

void CaptureMemoryDigRF3G::CacheUpdateClear(FxWaveform * wave)
{
     DigRF3GReadCache * RdCache = DigRF3GReadCache::GetInstance();
     FxWaveformParams * Params  = wave->GetFxWaveParams();
     RdCache->CacheUpdateClear(Params->DigRF3g.chan_list, Params->DigRF3g.chlist_size);
}

/////////////////////////////////////////////////////////////////////////////////
// Implementation of DigRF3G ReadCache  Classes
/////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////
// class DigRF3GCacheLookup
DigRF3GCacheLookup::DigRF3GCacheLookup(int num_entries)
{
    LookupTable    = new DigRF3GCacheLookupEntry[num_entries];
    LookupTablePtr = 0;
    TotalEntries = 0;
    //WordCounter[0] = WordCounter[1] =  WordCounter[2] =  WordCounter[3] = 0;
    MaxEntries     = num_entries;
}

DigRF3GCacheLookup::~DigRF3GCacheLookup()
{
    if(NULL != LookupTable) {
        delete [] LookupTable;
    }
}

boolean DigRF3GCacheLookup::AddLookup(int index, int lane, int lchan, int size, unsigned16 * entry)
{
    boolean ret_status = true;
    if(MaxEntries > LookupTablePtr) {
        LookupTable[LookupTablePtr].Index = index;
	LookupTable[LookupTablePtr].Lane = lane;
	LookupTable[LookupTablePtr].LogicalChan = (1 << lchan);
	LookupTable[LookupTablePtr].EntrySize = size;
	LookupTable[LookupTablePtr].Entry = entry;
	TotalEntries = LookupTablePtr = LookupTablePtr + 1;
    }
    else {
        ret_status = false;
    }
    return ret_status;
}
///////////////////////////////////////////////////////////
// class DigRF3GBdCache
DigRF3GBdCache::DigRF3GBdCache(int bd)
{
    int idx;

    BdNum     = bd;
    LaneValid = 0;
    LaneArmed = 0;
    Site      = 0;

    for(idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
        PcRegCapBuffer[idx] = NULL;
	PcLookups[idx]      = NULL;
	PcRegCapSize[idx]   = 0;
	PcLaneValid[idx]  = 0;
    }
    for(idx = 0; idx < DIGRF3G_LANES_PER_PEC; ++idx) {
        PlWordCount[idx] = 0;
	PlHeaderCount[idx] = 0;
    }
}

DigRF3GBdCache::~DigRF3GBdCache()
{
    for(int idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
        if(NULL != PcRegCapBuffer[idx]) {
	    delete [] PcRegCapBuffer[idx];
	}
        if(NULL != PcLookups[idx]) {
	    delete PcLookups[idx];
	}
    }
}

MSD_STATUS DigRF3GBdCache::CacheUpdateEnable(unsigned short lane_mask)
{
    LaneArmed |= lane_mask;
    LaneValid &= ~lane_mask;
    for(int idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
        PcLaneValid[idx] &= ~lane_mask;
	if(0 == PcLaneValid[idx]) {
	    if(NULL != PcRegCapBuffer[idx]) {
 	        delete [] PcRegCapBuffer[idx];
		PcRegCapBuffer[idx] = NULL;
	    }
	    if(NULL != PcLookups[idx]) {
	      delete PcLookups[idx];
		PcLookups[idx] = NULL;
	    }
	}
    }
    return MSD_OK;
}

void DigRF3GBdCache::CacheUpdateClear(unsigned short lane_mask)
{
    LaneArmed &= ~lane_mask;
    LaneValid &= ~lane_mask;
    for(int idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
        PcLaneValid[idx] &= ~lane_mask;
	if(0 == PcLaneValid[idx]) {
	    if(NULL != PcRegCapBuffer[idx]) {
	        delete [] PcRegCapBuffer[idx];
		PcRegCapBuffer[idx] = NULL;
	    }
	    if(NULL != PcLookups[idx]) {
	        delete PcLookups[idx];
		PcLookups[idx] = NULL;
	    }
	}
    }
}


// Decide whether the cache for the board needs to be rebuilt and manage
// valid and armed variables.  This function returns the index of the
// cache that contains the data for the desired lane
int DigRF3GBdCache::CacheUpdateRead(unsigned short lane_mask, DigRF3GReadStatus & final_status)
{
    final_status = DIGRF3G_RD_OK;

    // If the bit in the lane mask is reflected in the "valid" system then
    // there is nothing to do.  We just return so the read can take place.
    boolean lane_found = false;
    int idx = 0;
    if(lane_mask == (LaneValid & lane_mask)) {
        for(idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
	    if(lane_mask == (PcLaneValid[idx] & lane_mask)) {
	        lane_found = true;
		break;
	    }
	}
    }

    // If lane_found we are done.  Otherwise we need to create
    // and do some management of the valid system.
    if(false == lane_found) {
	// Find a free cache slot
	int cache_idx = FindCacheSlot();  // -1 means we didn't find a free slot
	idx = cache_idx;
	// A cache_idx >= 0 is a good thing
	if(0 <= cache_idx) {
	  // Find the index of the first lane
	  int lane_idx = 0;
	  while(0 == (lane_mask & (1 << lane_idx))) lane_idx++;

	  ev_multi_int32 rcsize = 0;
	  rcsize  = msd_read_int(CAPWRADDR, Wave->GetPins());
	  int regcap_sz = rcsize[Site] + 4;
	  // Check to see if anything was actually captured
	  if(4 == regcap_sz) {
	      final_status = DIGRF3G_RD_NO_DATA_FOUND;
	      idx = -1;  //  Use this as a flag that no data was found
	  }

	  FxWaveformParams * Params = Wave->GetFxWaveParams();

	  if(0 <= idx) {  // Data was found
	      // Allocate Rurst Read memory and lookup tables 
	      PcRegCapBuffer[cache_idx] = new unsigned16[regcap_sz];

	      PcRegCapSize[cache_idx]   = regcap_sz;
	      int pslot                 = msd_GetPecPhysicalSlot(BdNum);
	      
	      BurstReadOneBoard(pslot, 0, regcap_sz, PcRegCapBuffer[cache_idx]);
	      
	      // Take care of the cache management housekeeping
	      LaneValid |= LaneArmed;
	      PcLaneValid[cache_idx] = LaneArmed;
	      LaneArmed = 0;
	      
	      // Get Per lane word counts from HW
	      GetPerLaneCounts();

	      // Make lookups max_frames * 4 because there may be as many as 4 lanes in any cache
	      int num_frames = 0;
	      for(int lane = 0; lane < DIGRF3G_LANES_PER_PEC; ++lane) {
		if(0 != (LaneValid & (1 << lane))) {
		    num_frames += PlHeaderCount[lane];
		}
	      }
	      PcLookups[cache_idx]      = new DigRF3GCacheLookup(num_frames);
	      ParseCache(cache_idx, final_status);
	  }  // if(0 <= idx)
	  else {  // Data was not found
	      // Take care of the cache management housekeeping
	      LaneArmed = 0;
	  }
	}  // if(0 <= cache_idx)
	else {
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DigRF3GBdCache::Read: Free cache slot not found");
	}
	
    }

    return idx;
}

// Find a free cache slot for a new cache
int DigRF3GBdCache::FindCacheSlot(void)
{
    int idx;
    for(idx = 0; idx < DIGRF3G_NUM_CACHE_PER_BD; ++idx) {
        if(NULL == PcRegCapBuffer[idx]) {
	    break;
	}
    }
    return (DIGRF3G_NUM_CACHE_PER_BD == idx) ? -1 : idx;
}

static int DigRFPayloadFromCode[] = { 8, 32, 64, 96, 128, 256, 512, 0 };
#define PAYLOAD_CODE_TO_WORDS(c) ((((c) - 1) / 16) + 1)

boolean DigRF3GBdCache::ParseCache(int idx, DigRF3GReadStatus & final_status)
{
    unsigned16         * parse_buffer      = PcRegCapBuffer[idx];
    DigRF3GCacheLookup * lookup            = PcLookups[idx];
    int                  buff_ptr          = 0;
    int                  curr_hdr_count[]  = { 0, 0, 0, 0 };
    int                  curr_word_count[] = { 0, 0, 0, 0 };
    int                  max_header_count  = lookup->GetMaxEntries();
    int                  still_parsing     = PcLaneValid[idx];
    int                  glbl_hdr_count    = 0;
    int			 lane; // 0, 1, 2 or 3
    FxWaveformParams * Params = Wave->GetFxWaveParams();

    DigRFPayloadFromCode[7] = Params->DigRF3g.payload_sz;     // Set custom payload profile size

    final_status = DIGRF3G_RD_OK;

    // We need to figure out cache size for this pin card. 
    // We can use PcRegCapSize[idx], but it can be 3 too big, because it is counted by 4.
    // We will add up PlWordCount[lane] for all valid lanes on this pin card
    int buff_size = 0;
    for(lane = 0; lane < DIGRF3G_LANES_PER_PEC; ++lane) {
	if(0 != (LaneValid & (1 << lane))) {
	    buff_size += PlWordCount[lane];
	}
    }
    // make sure we don't step beyound PcRegCapSize[idx]
    buff_size = min(buff_size, PcRegCapSize[idx]);

    // parse complete frames and, possibly, the last partial frame for each lane.
    while(
	    (buff_size > buff_ptr) && 
	    (0 != still_parsing)         &&
	    (max_header_count > glbl_hdr_count) &&
	    (DIGRF3G_RD_OK == final_status)
	 ) {
        lane         = LTX_BD_LANE_FROM_RC_HDR(parse_buffer[buff_ptr]);
	int packet_size  = LTX_PAYLOAD_SZ_FROM_RC_HDR(parse_buffer[buff_ptr]) + 1;
        int packet_size_in_bits = DigRFPayloadFromCode[DIGRF_PAYLOAD_SZ_FROM_RC_HDR(parse_buffer[buff_ptr])];
	int logical_chan = DIGRF_LOGICAL_CH_FROM_RC_HDR(parse_buffer[buff_ptr]);

	if((0 != (still_parsing & (1 << lane))) && (packet_size == PAYLOAD_CODE_TO_WORDS(packet_size_in_bits))) {
            int actual_packet_size = min(PlWordCount[lane] - curr_word_count[lane] - 1, packet_size);
	    if(PlHeaderCount[lane] == curr_hdr_count[lane] + 1) {
		still_parsing &= ~(1 << lane);
	    }
	    //  We need to adjust actual_pactet_size here due to SPR126458
	    if(actual_packet_size < packet_size) actual_packet_size--; 
            // add an entry to the lookup table.
	    if(true == lookup->AddLookup(++glbl_hdr_count, lane, logical_chan, actual_packet_size, &parse_buffer[buff_ptr + 1])) {
	        buff_ptr += (actual_packet_size + 1);   // ptr is advanced by payload size + header size
		curr_hdr_count[lane] += 1;
		curr_word_count[lane] += (actual_packet_size + 1);
	    }
	}
	else {  // not a valid header
	    break;
	}
    } // end while

    // if this frame has no header, but has a sync, still add an empty packet
    for(lane = 0; lane < DIGRF3G_LANES_PER_PEC; ++lane) {
	if(0 != (LaneValid & (1 << lane))) {
	    if(PlHeaderCount[lane] == curr_hdr_count[lane] + 1) 
	    {
		lookup->AddLookup(++glbl_hdr_count, lane, 0, 0, NULL);
	    }
	}
    }

    return DIGRF3G_RD_OK == final_status;
}

void DigRF3GBdCache::GetPerLaneCounts(void)
{
    int base_chan = BdNum * CH_NUM_CHAN_PER_PEC;
    ev_multi_int32 ms_wc = 0;
    ev_multi_int32 ms_sc = 0;
    
    for(int idx = 0; idx < DIGRF3G_LANES_PER_PEC; ++idx) {
       // First, initialize all lane counters
        PlWordCount[idx] = PlHeaderCount[idx] = 0;
	// If this lane is enabled in this cache
	if(0 != (LaneValid & (1 << idx))) {

	  ms_wc = msd_read_int(CAPRWC, EVm_ChannelToPgid(base_chan + (idx * DIGRF3G_LANES_PER_PEC)));
	  PlWordCount[idx] = ms_wc[Site];

	  // Write the loop flag pointer to 0 before reading CAPRSC
	  msd_write_int(CAPRCNL, EVm_ChannelToPgid(base_chan + (idx * DIGRF3G_LANES_PER_PEC)), 0x20);
	  ms_sc = msd_read_int(CAPRSC, EVm_ChannelToPgid(base_chan + (idx * DIGRF3G_LANES_PER_PEC))); 
	  PlHeaderCount[idx] = ms_sc[Site];
	}
    }
}
///////////////////////////////////////////////////////////
// class DigRF3GReadCache

// This constructor is protected.  It is only called by  the static function,
// DigRF3GReadCache::GetInstance() when a single static instance of this class 
// is created
DigRF3GReadCache::DigRF3GReadCache(void)
{
    for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
        BdCache[idx] = new DigRF3GBdCache(idx);
    }
}

// Normal class destructor
DigRF3GReadCache::~DigRF3GReadCache()
{
    for(int idx = 0; idx < CH_NUM_CARDS; ++idx) {
        if(NULL != BdCache[idx]) {
	    delete  BdCache[idx];
	}
    }
}

// This function both creates the DigRF3GReadCache singleton when called
// for the first time, and also returns a pointer to it each time it is
// called
DigRF3GReadCache * DigRF3GReadCache::GetInstance(void)
{
    static DigRF3GReadCache inst;
    return &inst;
}

// Updates the cache state for a waveform enable function
MSD_STATUS DigRF3GReadCache::CacheUpdateEnable(unsigned short * ch_list, unsigned short list_sz)
{
    MSD_STATUS ret_status = MSD_OK;

    for(int idx = 0; idx < list_sz; ++idx) {
        int board = PEC_IDX_FROM_CHAN(ch_list[idx]);

	MSD_STATUS status = BdCache[board]->CacheUpdateEnable(1 << DIGRF_BD_LANE_FROM_TCH(ch_list[idx]));

	if(MSD_OK != status) {
	    ret_status = status;
	}
    }
    return ret_status;
}

// Updates the cache state for a waveform clear function
void DigRF3GReadCache::CacheUpdateClear(unsigned short * ch_list, unsigned short list_sz)
{
    for(int idx = 0; idx < list_sz; ++idx) {
        int board = PEC_IDX_FROM_CHAN(ch_list[idx]);
	BdCache[board]->CacheUpdateClear(1 << DIGRF_BD_LANE_FROM_TCH(ch_list[idx]));
    }
}

MSD_STATUS DigRF3GBdCache::BurstReadOneBoard(unsigned int slot, unsigned int addr, unsigned int size, 
                                            STEPREG* data) 
{
    const unsigned int FX1_MAX_BURST_READ_SIZE = 256 * 1024;

    unsigned int thisSize = size;
    unsigned int thisAddr = addr;
    while (thisSize > FX1_MAX_BURST_READ_SIZE) {
        DoCaptureBurstRead(slot, thisAddr, FX1_MAX_BURST_READ_SIZE, data + (thisAddr - addr));

        thisSize -= FX1_MAX_BURST_READ_SIZE;
        thisAddr += FX1_MAX_BURST_READ_SIZE;
    }

    DoCaptureBurstRead(slot, thisAddr, thisSize, data + (thisAddr - addr));

    return MSD_OK;
}

///////////////////////////////////////////////////////////
// class DigRF3GEnableTracker
DigRF3GEnableTracker::DigRF3GEnableTracker(void)
{
    memset(IsLaneEnabled, 0, (sizeof(boolean) * DIGRF3G_LANES_PER_PEC * CH_NUM_CARDS));
}

DigRF3GEnableTracker::~DigRF3GEnableTracker()
{
}

// This constructor is protected.  It is only called by  the static function,
// DigRF3GEnableTracker::GetInstance() when a single static instance of this class 
// is created


// This function both creates the DigRF3GEnableTracker singleton when called
// for the first time, and also returns a pointer to it each time it is
// called
DigRF3GEnableTracker * DigRF3GEnableTracker::GetInstance(void)
{
    static DigRF3GEnableTracker inst;
    return &inst;
}

boolean DigRF3GEnableTracker::UpdateEnable(const FxWaveform * wave)
{
    boolean retval = true;
    EV_Pgid pgid = wave->GetPins();
    MsdChannelIterator iterator(pgid, MSD_ACTIVE_SITES);

    // First, check all lanes for previous enables
    for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
        // If this lane was previously enabled throw an error message
        if(true == IsLaneEnabled[DIGRF_LANE_FROM_TCH(chan)]) {
	    int lane_chan = DIGRF_LANE_CH_FROM_TCH(chan);
	    EV_String errorStr;
	    errorStr.sprintf("Can not enable DigRF3G lane (channels %d to %d) for waveform \"%s\". This lane has already been enabled and it will remain enabled until a \"wait for digital digrf3g\" statement is used to clear it.", lane_chan, (lane_chan + 3), wave->GetName());
	    UTL_ReportError(UTL_ERR_GENERIC_WARNING, errorStr.getString(), NULL, __FILE__, __LINE__);
	    retval = false;
	} 
    }

    // We'll only set the enabled flag on lanes if no errors were found above
    if(true == retval) {
        for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
	    IsLaneEnabled[DIGRF_LANE_FROM_TCH(chan)] = true;
	}
    }
    return retval;
}

void DigRF3GEnableTracker::UpdateClear(const EV_Pgid  & pgid)
{
    MsdChannelIterator iterator(pgid, MSD_ACTIVE_SITES);

    for(int chan = iterator.Start(); !iterator.Done(); chan = iterator.Next()) {
      IsLaneEnabled[DIGRF_LANE_FROM_TCH(chan)] = false;
    }
}

void DigRF3GEnableTracker::UpdateClear()
{
    memset(IsLaneEnabled, 0, (sizeof(boolean) * DIGRF3G_LANES_PER_PEC * CH_NUM_CARDS));
}

// this function is called by EVR_RuntimeData::StartOfTest()
// in /vobs/src/4gl/class/run_time/RunTimeData_Stage3.cxx
void EVm_ClearAllDigRF3GEnable()
{
    DigRF3GEnableTracker::GetInstance()->UpdateClear();
}
