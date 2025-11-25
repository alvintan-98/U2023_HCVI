/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

// Module : GX1_CalApplicator.cpp
// Purpose: GX1 Calibration Applicator
// History: 09/13/2013 Sam Kirk  Rev. 1.0  Created
//          01/06/2014 Sam Kirk - renamed from "GX1 Timing Cal Applicator" (TCA) to "GX1 Cal Applicator" (GX1CalApp)

#include "GX1CalApplicator.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"	// registers
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "cosmlib/time/CpuTickTime.h"				// for Cosmos::CpuTickTime
#include "cosmlib/numeric/EngValue.h"				// for Cosmos::SecondsValue
#include <map>										// for std::map
#include <iomanip>									// for std::setw()
#include "math.h"

using namespace LTXC;
using namespace LTXC::Core;

using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
//#define NO_REG 1
#define USE_SCATTER 1
//#define USE_ACCESS 1
// Constructor

namespace {
  void _myitoa(char *buf, unsigned int val) { // Need fastest possible conversion
    unsigned int i(val), cnt;
    for (cnt = 1;i / 10;cnt++,i /= 10);
    buf[cnt--] = '\0';
    for (;val / 10;cnt--,val /= 10) {
      buf[cnt] = (val % 10) + '0';
    }
    buf[cnt] = val + '0';
  }

  double rsrcTime;
  static const double Mhz50(50e6);
  static const double timingLSB(TGCAL_DAT0_DAT_LSB); // Timing LSB, 9.765625ps
  static const double Mhz49(49e6);
  static const int    NumTimingCalSlots(10);
  static const double TimingCalDataSlotResolution((Mhz50 - Mhz49)/NumTimingCalSlots);
  const Cosmos::BitMask defModeMSB;
  const Cosmos::BitMask defModeLSB;

#ifdef NO_REG
  // This class is only for the NO_REG compile option.
  // This is used to override the normal register class to do no actual register operations.
  // This is merely so we can time the cal applicator by itself.
  class GX1CalReg : public Core::HwAccess {
    unsigned int regWriteCnt;
    unsigned int regReadCnt;
    unsigned int chanCnt;

  public:
    GX1CalReg() {regWriteCnt = 0;regReadCnt = 0;chanCnt = 0;}
    virtual ~GX1CalReg() {};

    virtual void setResource(const Resource &r) { chanCnt++;HwAccess::setResource(r); }
    virtual void write(unsigned int func, unsigned int val) { regWriteCnt++;return; }
    virtual volatile unsigned int read(unsigned int func) { regReadCnt++;return 0; }

    virtual void write64(unsigned int func, Cosmos::ulong64)  { return; }
    virtual volatile Cosmos::ulong64 read64(unsigned int func) { return 0; }

    virtual void dmaWrite  (unsigned int func, const Cosmos::ConstArrayOfInt &data) {regWriteCnt += data.size(); return; }

    virtual void dmaRead   (unsigned int func, Cosmos::ArrayOfInt&) { return; }
    virtual void dmaScatter(const ConstDmaScatterArray&) { return; }

    virtual void waitForTag(HwStatus::TagPtr) {return; }

    virtual void postDmaWrite (unsigned int func, const Cosmos::ConstArrayOfInt &data) { regWriteCnt += data.size(); return; }
    virtual void postDmaScatter(const ConstDmaScatterArray&) { return; }
    virtual void postDmaScatter(const DmaScatterBuffer&) { return; }

    virtual int  postRead(unsigned int func) { return 0; } // Returns index used for retrieval
    virtual void postRead(unsigned int func, unsigned int &val) { return; }
    virtual void postDmaRead  (unsigned int func, Cosmos::ArrayOfInt&) { return; }

			/*! @brief Memory-Block Write/Read, uses incrementing address to for each array element.
			 *
			 * Useful for some old style hw interfaces as a DMA type access.
			 *  Implemented here for some old style hw interfaces as a DMA type access.
			 */
    virtual void memBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&) { return; }
    virtual void memBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&) { return; }
    virtual void postMemBlkWrite(unsigned int baseOffs, const Cosmos::ConstArrayOfInt&) { return; }
    virtual void postMemBlkRead (unsigned int baseOffs, Cosmos::ArrayOfInt&) { return; }
    void printStats() { std::cout << "Total register writes = " << regWriteCnt << ", register reads = " << regReadCnt << ", channels = " << chanCnt << std::endl; }

  private: //!< disallow copies of any kind.
    GX1CalReg(const GX1CalReg&);
    GX1CalReg &operator=(const GX1CalReg&);
  };
#endif

  double InterpolateSwing(const Cosmos::ArrayOfDouble &factors_, double swing, GX::GX_PowerModes pwrMode) {
    int pwrIndex(pwrMode);
    pwrIndex = (pwrIndex%2)*2;
    return (factors_[pwrIndex+1] * swing + factors_[pwrIndex+0]);
  }
}

void GX1CalApplicator::reportMsg(std::stringstream &detail) {
  if (detail.tellp() <= 0)
    return;
  Cosmos::BitMask tmpMask;
  newRsrc.constructMask(tmpMask);
  reportedErrs |= tmpMask;
  std::cout << detail.str();
}

static int debug_gx1_cal_applicator = -1;

// This code absolutely postively must be thread-safe !!!!
// There are NO private name space and NO static variables!
GX1CalApplicator::GX1CalApplicator(HWContext &hwc, int uid, GX1BoardBaseCalData &calData): 
	Uid(uid),		// Unique Id of the CalApplicator
	Frequency(Mhz50), 	// Frequency of the Master oscillator on the THCTL; defaults to 50 MHz
	FreqRatio(1.0),		// Ratio of master clock frequency from center
	adjLSB(FreqRatio * timingLSB),
	pwrMode(GX1_CAL_PWR_MODE_HS),		// the Power mode: default = Hi-Speed

	drvMode(GX1_CAL_DRV_WITH_CLOCK_MODE),	// the Drive mode
	ioeMode(GX1_CAL_IOE_VTT_MODE),			// the IO Enable mode

	DoSpan(true),				// Whether the Master Oscillator's frequency changed.
	DoStrobe(true),				// Whether the Master Oscillator's frequency changed.
	doS2S(true),

	MaxFineSpan((127.0/256.0) * 2.5e-9 * FreqRatio * 1.0e12),
	MaxFineSpanFix((128.0/256.0) * 2.5e-9 * FreqRatio * 1.0e12),

	S2S_deskew(0),				// The 5ns remainder of the slot to slot deskew, taken from the raw value
	S2S_raw(0),                             // The raw slot to slot cal, 5ns coarse increments are set in register STG::PAT_START_INST_T0_SLT

	// Performance measurement
	// Times accumulated into this map are printed at the end of the
	// the application so that print time doesn't get included
	//		See {lmullen_MPT_148460} /vobs/diags/libdiag/DcvUtils/DcvZoneSearch.h
	timers(),
	LAST_TIME(false),
	REG_CNT(0),
	CHAN_CNT(0),
	_initDone(false),
	_timingCalCommonDataMap(),
        _timingCalDataVectorMap(),
	LastExecCalId(0),
	LastExecCalIdFreqSlotIndex(0)

	// Note: All references MUST be intialized
{
  if (debug_gx1_cal_applicator < 0) {
    const char *debug_gx1_cal_applicator_env = getenv("DEBUG_GX1_CAL_APPLICATOR");
    debug_gx1_cal_applicator = (debug_gx1_cal_applicator_env != NULL) ? 1 : 0;
  }
  // Genereate the standard calibration (CalId: 0) data structure
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());
  unsigned int drh_ref_value = (3.0 - (-1.4)) / DRH_REF_VAL_LSB;
  reg.write(DRH_REF, drh_ref_value & DRH_REF_VAL);
  unsigned int drl_ref_value = (0.0 - (-1.4)) / DRL_REF_VAL_LSB;
  reg.write(DRL_REF, drl_ref_value & DRL_REF_VAL);
  // Cache the cal factors from the cal file (too slow to do it at runtime)
  for (int chanNum(0);chanNum < 64;chanNum++) {
    vihLevel[chanNum] = 3.0;
    vilLevel[chanNum] = 0.0;
    fixtureCalValue[chanNum] = 0.0;
  }
  loadCalData(hwc, calData, GX1_CAL_DO_ALL, defModeMSB, defModeLSB);
  GenCalibrateTiming(hwc, 0, true);
}

/*****************************************************************************/
/*	The call structure of the public and private methods follows a traditional
	Pascal style ordering with the public methods at the very bottom of this file.
*/
/*****************************************************************************/
// Private methods
	// The two private update routines each appropriately:
	// - Use the cal factors previously cached from the Cal Data facility
	// - Perform the calculations and 
	// - Write out the calculated values to hardware

void GX1CalApplicator::CalculateSpans(Core::Register &reg, const Cosmos::ArrayOfDouble &factors_, const char *name)
{
  int spanFactor((MaxFineSpanFix - factors_[2])/factors_[3]);
  if ((spanFactor > VERN_FIX_SPAN_VAL || spanFactor < 0)) {
    if (!newRsrc.hasIntersect(reportedErrs)) {
      std::stringstream detail;
      detail << "GX1CalApplicator::CalculateSpans: VERN_FIX_SPAN value of " << spanFactor << ", for factor " << name << ", on resource " << newRsrc << ", exceeds limits of 0 - " << VERN_FIX_SPAN_VAL << std::endl;
      reportMsg(detail);
    }
  }
  else
    reg.write(VERN_FIX_SPAN, 1023-spanFactor);
  spanFactor = (MaxFineSpan - factors_[0])/factors_[1];
  if ((spanFactor > VERN_SPAN_VAL || spanFactor < 0)) {
    if (!newRsrc.hasIntersect(reportedErrs)) {
      std::stringstream detail;
      detail << "GX1CalApplicator::CalculateSpans: VERN_SPAN value of " << spanFactor << ", for factor " << name << ", on resource " << newRsrc << ", exceeds limits of 0 - " << VERN_SPAN_VAL << std::endl;
      reportMsg(detail);
    }
  }
  else
    reg.write(VERN_SPAN, VERN_SPAN_VAL_WE | spanFactor);
}

// Update1Chan_SpanAdjust() - Update the span values for a single channel. 
void GX1CalApplicator::Update1Chan_SpanAdjust(Core::Register &reg, unsigned int chanNum)
{
  // Span Adjust depends upon span cal factors and the Frequency (in the form of the base period)
  // 	but not on PatternStartT0 nor B2B skew cal factor
  // For each of 8 VernierSpans in the pin-chan write out the calculated value 
  // to the the the proper register in the proper manner.
  // See NOTEB about refactoring this code.
  
  // The span registers are really switched with an internal MUX that controlled by 
  // the pointer registers, VERN_FIX_SPAN_P and VERN_SPAN_P addressed here.
  // ERROR if the calculated span adjustment is greater than 10 bits
		
  // This code is optimized to use the register pointer auto-incrementing feature,
  // in this case, the VERN_FIX_SPAN_P and VERN_SPAN_P register
  // These enums could be used instead and are in the same order as the firmware:
  // enum SPAN_PTRS { DRVH=0, DRVL, IOEH, IOEL, STB1A, STB1B, STB0A, STB0B, nSpanPtrs };
  // !WARNING! The code in this method is order dependent!!
  //		If the order of those two pointer registers changes, then this code must modified accordingly!


  reg.write(VERN_FIX_SPAN_P, 0);
  reg.write(VERN_SPAN_P,     0);
  // DH:
  CalculateSpans(reg, dh_span_factors[chanNum], "DRVH");
  // DL:
  CalculateSpans(reg, dl_span_factors[chanNum], "DRVL");

  // DH2: Doesn't have a span adjustment
  // DL2: Doesn't have a span adjustment

  // IOH:
  CalculateSpans(reg, ioh_span_factors[chanNum], "IOEH");

  // IOL:
  CalculateSpans(reg, iol_span_factors[chanNum], "IOEL");

  // STB1A:
  CalculateSpans(reg, eh_span_factors[chanNum], "STB1A");

  // STB1B:
  CalculateSpans(reg, eh2_span_factors[chanNum], "STB1B");

  // STB0A:
  CalculateSpans(reg, el_span_factors[chanNum], "STB0A");

  // STB0B:
  CalculateSpans(reg, el2_span_factors[chanNum], "STB0B");
}

int GX1CalApplicator::CorrectSkew(double SkewL, double SkewH, double Skew1L, double Skew1H, int &fineSkewL, int &fineSkewH, int &fineSkew1L, int &fineSkew1H, double fixtureOffset, const char *name, const char *name1)
	// TODO - ERROR if the correct value has more than 10 bits worth of data.
{
  double hwValL((SkewL+fixtureOffset+S2S_deskew)/adjLSB);
  double hwValH((SkewH+fixtureOffset+S2S_deskew)/adjLSB);
  double hwVal1L((Skew1L+fixtureOffset+S2S_deskew)/adjLSB);
  double hwVal1H((Skew1H+fixtureOffset+S2S_deskew)/adjLSB);
  double tmpHwVal(hwValL);
  int coarseSkew;
  if (hwValH < tmpHwVal) // Find smallest HW skew value
    tmpHwVal = hwValH;
  if (name1) { // Only if correcting for 4 edges
    if (hwVal1L < tmpHwVal)
      tmpHwVal = hwVal1L;
    if (hwVal1H < tmpHwVal)
      tmpHwVal = hwVal1H;
  }

  coarseSkew = (int)(tmpHwVal/512.0); // Use smallest value as coarse skew
  fineSkewL = (int)hwValL-(coarseSkew*512);
  fineSkewH = (int)hwValH-(coarseSkew*512);
  if (name1) {
    fineSkew1L = (int)hwVal1L-(coarseSkew*512);
    fineSkew1H = (int)hwVal1H-(coarseSkew*512);
  }
  if (!newRsrc.hasIntersect(reportedErrs)) {
    std::stringstream detail;
    if (fineSkewL > TGCAL_DAT0_DAT || fineSkewL < 0)
      detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkewL << ", for factor " << name << "L, on resource " << newRsrc << ", exceeds limits of 0 - " << TGCAL_DAT0_DAT << std::endl;
    if (fineSkewH > TGCAL_DAT1_DAT || fineSkewH < 0)
      detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkewH << ", for factor " << name << "H, on resource " << newRsrc << ", exceeds limits of 0 - " << TGCAL_DAT0_DAT << std::endl;
    if (name1) {
      if (fineSkew1L > TGCAL_DAT0_DAT || fineSkew1L < 0)
	detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkew1L << ", for factor " << name1 << "L, on resource " << newRsrc << ", exceeds limits of 0 - " << TGCAL_DAT0_DAT << std::endl;
      if (fineSkew1H > TGCAL_DAT1_DAT || fineSkew1H < 0)
	detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkew1H << ", for factor " << name1 << "H, on resource " << newRsrc << ", exceeds limits of 0 - " << TGCAL_DAT0_DAT << std::endl;
    }
    if (coarseSkew > TG_DRVDAT_T0_DAT)
      detail << "GX1CalApplicator::CorrectSkew: coarse deskew value of " << coarseSkew << ", for factor " << name << ", on resource " << newRsrc << ", exceeds limits of 0 - " << TG_DRVDAT_T0_DAT << std::endl;

    if (detail.tellp() > 0){ // if any reported issue from above then report the rest of the parameters
         detail << "GX1CalApplicator::CorrectSkew: coarse deskew value " << coarseSkew << ", for factor " << name << ", on resource " << newRsrc << std::endl;   
         detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkewL << ", for factor " << name << "L"  << std::endl;   
         detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkewH << ", for factor " << name << "H"  << std::endl;   
         detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkew1L << ", for factor " << name1 << "L"  << std::endl;   
         detail << "GX1CalApplicator::CorrectSkew: fine deskew value of " << fineSkew1H << ", for factor " << name1 << "H"  << std::endl;   
         detail << "GX1CalApplicator::CorrectSkew: Raw Skew, for factor  " << name << "L= "<< SkewL <<", " << name << "H= "<< SkewH <<", " << name1 << "L= "<< Skew1L<<", " << name1 << "H= "<< Skew1H<< std::endl;   

         // if any error then go over the skew and program the best we can do.
         if (fineSkewL < 0)
           fineSkewL = 0;
         if (fineSkewL > TGCAL_DAT0_DAT)
           fineSkewL = TGCAL_DAT0_DAT;
         if (fineSkewH < 0)
           fineSkewH = 0;
         if (fineSkewH > TGCAL_DAT0_DAT)
           fineSkewH = TGCAL_DAT0_DAT;

         if (fineSkew1L < 0)
           fineSkew1L = 0;
         if (fineSkew1L > TGCAL_DAT0_DAT)
           fineSkew1L = TGCAL_DAT0_DAT;
         if (fineSkew1H < 0)
           fineSkew1H = 0;
         if (fineSkew1H > TGCAL_DAT0_DAT)
           fineSkew1H = TGCAL_DAT0_DAT;

         if (coarseSkew > TG_DRVDAT_T0_DAT)
           coarseSkew=TG_DRVDAT_T0_DAT;
    }
    
    reportMsg(detail);
  }
  return coarseSkew;
}

// All deskew re-scaling (DRV, STB and IOE) is dependent on all parameters as well as its cal factors.

void GX1CalApplicator::Update1Chan_DrvDeSkew(Core::Register &reg, unsigned int chanNum, GX::GX_PowerModes pwrMode)
{
  int fineSkewL;
  int fineSkewH;
  int fineSkew2L;
  int fineSkew2H;
  int coarseSkewCor;
  double swing(fabs(vihLevel[chanNum]-vilLevel[chanNum]));
  if (drvMode != GX1_CAL_DRV_NONE) {
    // case dh - DAT1:
    coarseSkewCor = CorrectSkew(InterpolateSwing((pwrMode/2) ? dl_deskew_factorsFE[chanNum] : dl_deskew_factors[chanNum], swing, pwrMode), 
				InterpolateSwing((pwrMode/2) ? dh_deskew_factorsFE[chanNum] : dh_deskew_factors[chanNum], swing, pwrMode),
				InterpolateSwing((pwrMode/2) ? dl2_deskew_factorsFE[chanNum] : dl2_deskew_factors[chanNum], swing, pwrMode),
				InterpolateSwing((pwrMode/2) ? dh2_deskew_factorsFE[chanNum] : dh2_deskew_factors[chanNum], swing, pwrMode),
				fineSkewL, fineSkewH, fineSkew2L, fineSkew2H, (-fixtureCalValue[chanNum]), "DRV", "DRV2");
			


    // Write out final skew values: 4 fine + 2 coarse.
    reg.write(TGCAL_DAT1, fineSkewH);
    reg.write(TGCAL_DAT0, fineSkewL);
    // case dl2
    reg.write(TGCAL_IOD1, fineSkew2H);
    reg.write(TGCAL_IOD0, fineSkew2L);
    reg.write(TG_DRVDAT_T0, coarseSkewCor);
    reg.write(TG_IOCK_T0, coarseSkewCor);
  }

  coarseSkewCor = CorrectSkew(InterpolateSwing((pwrMode/2) ? dl_vtt_deskew_factorsFE[chanNum] : dl_vtt_deskew_factors[chanNum], swing/2.0, pwrMode),
			      InterpolateSwing((pwrMode/2) ? vtt_dl_deskew_factorsFE[chanNum] : vtt_dl_deskew_factors[chanNum], swing/2.0, pwrMode),
			      0.0, 0.0,
			      fineSkewL, fineSkewH, fineSkewL, fineSkewH, (-fixtureCalValue[chanNum]), "IOE", NULL);

  // case IOE0:
  // Write out final skew values: 2 fine.
  reg.write(TGCAL_IOE1, fineSkewH);
  reg.write(TGCAL_IOE0, fineSkewL);
  reg.write(TG_IOEN_T0, coarseSkewCor);

}

void GX1CalApplicator::Update1Chan_StbDeSkew(Core::Register &reg, unsigned int chanNum)
{
  int fineSkewL;
  int fineSkewH;
  int fineSkew2L;
  int fineSkew2H;
  int coarseSkewCor;
	// This code shows the coarse strobe alignment shared with the A strobes but *not* B strobes.
	// Is this right?  // TODO - Ask Mike or Jeff.
	// TODO - In this code is written in the A case, but not over-written in the B case.

  // Update the STB registers
  // Strobe does NOT have ANY interpolation !!

  // case eh - STB1A:
  // case el - STB0A:
  // case eh2 - STB1B:
  // case el2 - STB0B:
  coarseSkewCor = CorrectSkew(el[chanNum], eh[chanNum], el2[chanNum], eh2[chanNum], fineSkewL, fineSkewH, fineSkew2L, fineSkew2H, fixtureCalValue[chanNum], "STBA", "STBB");

  // Write out final skew values: 4 fine + 1 coarse.
  reg.write(TGCAL_STB1A, fineSkewH);
  reg.write(TGCAL_STB0A, fineSkewL);
  reg.write(TGCAL_STB1B, fineSkew2H);
  reg.write(TGCAL_STB0B, fineSkew2L);
  reg.write(TG_STROBE_T0, coarseSkewCor);
}

void GX1CalApplicator::DoPins(LTXC::Core::HWContext &hwc)
{
  Cosmos::BitMask rsrcMask;
  hwc.getResource().constructMask(rsrcMask, false); // Must apply to all resources, default to HS mode
  DoPins(hwc, rsrcMask, Cosmos::BitMask::emptyMask(), Cosmos::BitMask::emptyMask());
}

void GX1CalApplicator::DoPins(LTXC::Core::HWContext &hwc, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB)
{
  Cosmos::BitMask rsrcMask;
  hwc.getResource().constructMask(rsrcMask, false); // Must apply to all resources
  DoPins(hwc, rsrcMask, modeMaskMSB, modeMaskLSB);
}

void GX1CalApplicator::DoPins(LTXC::Core::HWContext &hwc, const Cosmos::BitMask &changeRsrcs, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB)
{
// See NOTEA regarding the ancestory of this code.
// This is routine assumes that only one segment is selected.
// It iterates on every pin in this resource channel index, chanIdx.

// Once we decide which HW access method is best, the others can be removed
#ifdef NO_REG
    GX1CalReg dscat;
#elif USE_SCATTER
    Core::Register &reg(hwc.getRegister());
    Core::DmaScatterBuffer dscat(reg);
#elif USE_ACCESS
    Core::Register &reg(hwc.getRegister());
    Core::DmaAccessBuffer dscat(reg);
#else
    Core::Register &dscat(hwc.getRegister());
#endif

    DoPinsWork(hwc, reg, dscat, changeRsrcs, modeMaskMSB, modeMaskLSB);

    // Dispatch the buffer to DMA and wait for the tag, i.e. for the DMA to finish.
#ifndef NO_REG
#ifdef USE_SCATTER
    if (dscat.size()) {

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setResource(hwc.getResource());  
                // Establish the segment resource on the execution bus. REF: rpoffen email, 12/19/2013
                reg.dmaScatter(dscat);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }


        // Clear the buffer for the next segment to follow in this loop.
        // dscat.clear();
        if (debug_gx1_cal_applicator) std::cout << "Inside GX1CalApplicator::DoPins(Uid: " << Uid << "), dscat.size(): " << dscat.size() << std::endl;
    }
#elif USE_ACCESS
    if (dscat.size()) {
        dscat.doDma();
        if (debug_gx1_cal_applicator) std::cout << "Inside GX1CalApplicator::DoPins(Uid: " << Uid << "), dscat.size(): " << dscat.size() << std::endl;
    }
#endif
#endif
    Core::HwStatus::TagPtr tag(reg.getTag(0));
    tag->append(Core::HwStatus::Event(reg.getStatusItem("LEVEL_BUSY"), Core::HwStatus::IsClear), 50000);  // 50ms timeout
    hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();  // wait for SPEAR done
// std::cout << "GX1CalApp: end of DoPins()" << std::endl;
}

void GX1CalApplicator::DoPinsWork(LTXC::Core::HWContext &hwc, Core::Register &reg, Core::DmaScatterBuffer &dscat, const Cosmos::BitMask &changeRsrcs, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB)
{
	newRsrc = *_instrRsrcList[0]; // First resource on segment
	dscat.setResource(newRsrc);
	if (doS2S) {
	  dscat.write(PAT_START_INST_T0, ((static_cast<unsigned int>(static_cast<int>(S2S_raw/PAT_START_INST_T0_SLT_LSB))) << PAT_START_INST_T0_SLT_OFFSET) | PAT_START_INST_T0_SLT_WE);
	  S2S_deskew = fmod(S2S_raw,PAT_START_INST_T0_SLT_LSB);
	}
	else {
	  dscat.write(PAT_START_INST_T0, PAT_START_INST_T0_SLT_WE); // Program 0
	  S2S_deskew = 0;
	}
	// For DMA I/O, see /vobs/lc-comp/testerbus/hwaccess/Register.h for the full API

	// Now loop through the individual resources (channels),
	//	Resource newRsrc;
	// We use the resource item list scoped to the segment (begin/end)
	// This is faster than a resource iterator because the resource iterator looks up the resource item
	// in a std::map which is slow. The method here is stepping linearly through a std::vector, and a fast bitmask intersection
	for (ResourceItemList::const_iterator rItr(_instrRsrcList.begin());rItr != _instrRsrcList.end();rItr++) {
	  if (!(*rItr)->getMask().hasIntersect(changeRsrcs)) // Does not check for site, will be checked below
	    continue;
	  newRsrc = **rItr;
	  int chanNum;
	  if (loadDefault)
	    chanNum = 64;
	  else
	    chanNum = newRsrc.getInstrRelativeId() % 64;  // was: chNum
	  if (chanNum < 0)
	    continue; // Will be -1 if pin is masked by site
	  dscat.setResource(newRsrc);
	  // Now update the calibration values.
	  // These routines must do something like this: 
	  // dscat.write(LTXC::PHX_GX1::SEG1::CPIN::FPGA_DIAG, 0xFFFF);
	  // where "dscat" is a substitute for "reg"
	  
	  // Note: If clock mode for Drive has been selected, IO Enable will not be updated.
	  // See Update1Chan_IoeDeSkew(). 
	  if (DoSpan) {
	    Update1Chan_SpanAdjust(dscat, chanNum);
	  }
	  if (DoStrobe) {
	    Update1Chan_StbDeSkew(dscat, chanNum);  
	  }
	  if (drvMode != GX1_CAL_DRV_NONE) { 
            GX::GX_PowerModes pwrMode (GX::HighSpeed);
            pwrMode = newRsrc.hasIntersect(modeMaskMSB) ? GX::FastEdge : (newRsrc.hasIntersect(modeMaskLSB) ? GX::HighVoltage : GX::HighSpeed);
	    Update1Chan_DrvDeSkew(dscat, chanNum, pwrMode);
	  }
	} // channel
	
#ifdef NO_REG
	//	dscat.printStats();
#endif
}

void GX1CalApplicator::CalculatePeriodAndMaxSpan()
{
	//	Get the frequency current set on the master oscillator.
	Frequency = Core::TesterBusIf().getMasterClockFreq();
	FreqRatio = Mhz50/Frequency;
	adjLSB = FreqRatio * timingLSB;

	// Calculate MaxFineSpan based on the base period.
	MaxFineSpan = (127.0/256.0) * 2.5e-9 * FreqRatio * 1.0e12; 	
	MaxFineSpanFix = (128.0/256.0) * 2.5e-9 * FreqRatio * 1.0e12; 	
}

/*****************************************************************************/
// Public methods

// All the public methods MUST 
// - Set the base period appropriate to their use case
// - Set the hardware resource for CalFile access and register writes
// - Iterate through all the channels of their given resource whether it's a 
//	    utl_IPinML
//		segment resource
//		slot resource

void GX1CalApplicator::SegmentInit(Core::HWContext &hwc, enum GX1_CAL_DCV_MODES dcvMode, bool loadDefaults, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB)
{
// DEBUG
//std::cout << "GX1CalApp: SegmentInit() starting" << std::endl;
	// Allow for serial reusability
	CalculatePeriodAndMaxSpan();
	
	drvMode = GX1_CAL_DRV_NONE;
	ioeMode = GX1_CAL_IOE_NONE;
	DoSpan = false;
	DoStrobe = false;
	doS2S = true;

	switch (dcvMode) {
	case GX1_CAL_DO_SPAN:
	  DoSpan = true;
	  break;
	case GX1_CAL_DO_STB:
	  DoStrobe = true;
	  break;
	case GX1_CAL_DO_DRV:
	  drvMode = GX1_CAL_DRV_WITH_CLOCK_MODE;
	  ioeMode = GX1_CAL_IOE_VTT_MODE;
	  break;
	case GX1_CAL_DO_ALL_NOS2S:
	  doS2S = false;
	case GX1_CAL_DO_ALL:
	  DoSpan = true;
	  DoStrobe = true;
	  drvMode = GX1_CAL_DRV_WITH_CLOCK_MODE;
	  ioeMode = GX1_CAL_IOE_VTT_MODE;
	  break;
	}
	// LAST_TIME = true;
	REG_CNT = 0; CHAN_CNT = 0;

	// Do the pins.
	double save_S2S = S2S_raw;
	if (loadDefaults)
	  S2S_raw = 0.0;
	loadDefault = loadDefaults;
	DoPins(hwc, modeMaskMSB, modeMaskLSB); // DMA writes (scatter or non-scatter depending upon compile internal flag)
	loadDefault = false;
	S2S_raw = save_S2S;
}

void GX1CalApplicator::PowerModeUpdate(Core::HWContext &hwc, const Cosmos::BitMask &changeRsrcs,
				       const Cosmos::BitMask &modeRsrcsMSB,
				       const Cosmos::BitMask &modeRsrcsLSB,
				       GX1_CAL_DRV_MODES driveMode,
				       GX1_CAL_IOE_MODES ioEnableMode)
{
        if (debug_gx1_cal_applicator) {
	  std::cout << "Start of GX1CalApplicator::PowerModeUpdate(Uid: " << Uid << ", changeRsrcs: " << changeRsrcs << ", modeRsrcs: " << modeRsrcsMSB << modeRsrcsLSB << ")" << std::endl;
	}
	// Allow for serial reusability
	CalculatePeriodAndMaxSpan();

	drvMode = driveMode; 
	ioeMode = ioEnableMode;

	DoSpan = false;
	DoStrobe = false;

	// LAST_TIME = true;
	REG_CNT = 0; CHAN_CNT = 0;

	DoPins(hwc, changeRsrcs, modeRsrcsMSB, modeRsrcsLSB); // Do the pins.

	//	std::cout << "GX1CalApp: PowerModeUpdate() - number of registers written: " << REG_CNT << std::endl;
	//	std::cout << "GX1CalApp: PowerModeUpdate() - number of channels adjusted: " << CHAN_CNT << std::endl;
	if (debug_gx1_cal_applicator) std::cout << "End of GX1CalApplicator::PowerModeUpdate(Uid: " << Uid << ", changeRsrcs: " << changeRsrcs << ", modeRsrcs: " << modeRsrcsMSB << modeRsrcsLSB << ")" << std::endl;
}

// This updates the cache of drive levels values. This is required by the timing cal which is swing based.
void GX1CalApplicator::setLevelValue(int chanNum, GX1_CAL_VAL_TYPE valType, double value)
{
    if (valType == GX1_CAL_TYPE_VIH)
        vihLevel[chanNum] = value;
    else if (valType == GX1_CAL_TYPE_VIL)
        vilLevel[chanNum] = value;
}

void GX1CalApplicator::setLevelValue(const Core::Resource &rsrc, GX1_CAL_VAL_TYPE valType, double value)
{
  // We use the resource item list scoped to the segment (begin/end)
  // This is faster than a resource iterator because the resource iterator looks up the resource item
  // in a std::map which is slow. The method here is stepping linearly through a std::vector, and a fast bitmask intersection
  Cosmos::BitMask rsrcMask;
  rsrc.constructMask(rsrcMask, false); // Must apply to all resources, default to HS mode

  for (ResourceItemList::const_iterator rItr(_instrRsrcList.begin());rItr != _instrRsrcList.end();rItr++) {
    if (!(*rItr)->getMask().hasIntersect(rsrcMask))
        continue;
    int chanNum = (*rItr) -> getInstrRelativeId() % 64;
    setLevelValue(chanNum, valType, value);
  }
}

// This updates the cache of fixture (path length) values. This is required by the timing cal.
void GX1CalApplicator::setFixtureCalValue(const Core::ResourceItem &rsrcItem, double value)
{
    int chanNum  = rsrcItem.getInstrRelativeId() % 64;
    fixtureCalValue[chanNum] = value;
    // Mark all the TimingCalData dirty, due to change in FixtureCalValue
    for (std::map<int, std::vector<GX1TimingCalData *> >::iterator tcalVectorMapIter = _timingCalDataVectorMap.begin(); tcalVectorMapIter != _timingCalDataVectorMap.end(); ++tcalVectorMapIter) {
        for (std::vector<GX1TimingCalData *>::iterator tcalVectorIter = tcalVectorMapIter->second.begin(); tcalVectorIter != tcalVectorMapIter->second.end(); ++tcalVectorIter) {
            if (*tcalVectorIter != NULL) {
                (*tcalVectorIter)->SetDirty(true);
            }
        }
    }
}

void GX1CalApplicator::loadCalData(Core::HWContext &hwc, enum GX1_CAL_DCV_MODES dcvMode) { // Load default values
  SegmentInit(hwc, dcvMode, true, defModeMSB, defModeLSB); // Load default cal
}

void GX1CalApplicator::loadCalData(Core::HWContext &hwc, enum GX1_CAL_DCV_MODES dcvMode, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB) { // Load default values
  SegmentInit(hwc, dcvMode, true, modeMaskMSB, modeMaskLSB); // Load default cal
}

void GX1CalApplicator::loadCalData(Core::HWContext &hwc, GX1BoardBaseCalData &calData, enum GX1_CAL_DCV_MODES dcvMode, const Cosmos::BitMask &modeMaskMSB, const Cosmos::BitMask &modeMaskLSB) { // Load values from CAL file
  const Resource &rsrcs(hwc.getResource());
  if (!_initDone) {
		// This is a board-level factor that applies to each segment
		// (but not to any specific register though it impacts mainly the coarse skew registers).
		// Normalize by divide by 9.766 psecs (but don't cast to int).
    dh_span_factors[64] = TimingCalSpanCoeffPairDefault;
    dl_span_factors[64] = TimingCalSpanCoeffPairDefault;
    ioh_span_factors[64] = TimingCalSpanCoeffPairDefault;
    iol_span_factors[64] = TimingCalSpanCoeffPairDefault;
    eh_span_factors[64] = TimingCalSpanCoeffPairDefault;
    el_span_factors[64] = TimingCalSpanCoeffPairDefault;
    el2_span_factors[64] = TimingCalSpanCoeffPairDefault;
    eh2_span_factors[64] = TimingCalSpanCoeffPairDefault;
    dh_deskew_factors[64] = TimingCalCoeffPairDefault;
    dl_deskew_factors[64] = TimingCalCoeffPairDefault;
    dh2_deskew_factors[64] = TimingCalCoeffPairDefault;
    dl2_deskew_factors[64] = TimingCalCoeffPairDefault;
    dl_vtt_deskew_factors[64] = TimingCalCoeffPairDefault;
    vtt_dl_deskew_factors[64] = TimingCalCoeffPairDefault;
    dh_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    dl_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    dh2_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    dl2_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    dl_vtt_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    vtt_dl_deskew_factorsFE[64] = TimingCalCoeffPairDefault;
    eh[64] = TimingCalSinglePointDefault;
    el[64] = TimingCalSinglePointDefault;
    eh2[64] = TimingCalSinglePointDefault;
    el2[64] = TimingCalSinglePointDefault;
    vihLevel[64] = 3.0;
    vilLevel[64] = 0.0;
    fixtureCalValue[64] = 0.0;
    const ResourceItemList &instrRsrcItem(rsrcs.getInstrument().getResourceItemList());
    for (ResourceItemList::const_iterator rItr(instrRsrcItem.begin());rItr != instrRsrcItem.end();rItr++) {
      if (!rsrcs.hasIntersect(**rItr))
	continue;
      _instrRsrcList.push_back(*rItr);
    }
    _initDone = true;
  }
  for (ResourceItemList::const_iterator rItr(_instrRsrcList.begin());rItr != _instrRsrcList.end();rItr++) {

    // Read the levels for cal applicator to operate on directly from hardware
    int chanNum  = (*rItr)->getInstrRelativeId();  // Instrument relative offset for cal file
    char buf[8];
    _myitoa(buf,chanNum);
    Cosmos::Token chanToken(buf);
    chanNum %= 64;  // Only want segment relative channel number
    newRsrc = **rItr;
    Core::Register &reg(hwc.getRegister());
    reg.setResource(newRsrc);
    // Read DRH value and update cache
    unsigned int drh_ref = reg.read(DRH_REF) & DRH_REF_VAL;
    double drh_value = (drh_ref * DRH_REF_VAL_LSB) + (-1.4);
    setLevelValue(chanNum, GX1_CAL_TYPE_VIH, drh_value);
    // Read DRL value and update cache
    unsigned int drl_ref = reg.read(DRL_REF) & DRL_REF_VAL;
    double drl_value = (drl_ref * DRL_REF_VAL_LSB) + (-1.4);
    setLevelValue(chanNum, GX1_CAL_TYPE_VIL, drl_value);

    // Get the rest of the data to operate on from the supplied calData object
    dh_span_factors[chanNum] = calData.timing.span.dh.getElement()[chanToken].getDArray();
    dl_span_factors[chanNum] = calData.timing.span.dl.getElement()[chanToken].getDArray();
    ioh_span_factors[chanNum] = calData.timing.span.ioh.getElement()[chanToken].getDArray();
    iol_span_factors[chanNum] = calData.timing.span.iol.getElement()[chanToken].getDArray();
    eh_span_factors[chanNum] = calData.timing.span.st1a.getElement()[chanToken].getDArray();
    el_span_factors[chanNum] = calData.timing.span.st0a.getElement()[chanToken].getDArray();
    el2_span_factors[chanNum] = calData.timing.span.st1b.getElement()[chanToken].getDArray();
    eh2_span_factors[chanNum] = calData.timing.span.st0b.getElement()[chanToken].getDArray();
    dh_deskew_factors[chanNum] = calData.timing.fineDeskew.dh.getElement()[chanToken].getDArray();
    dl_deskew_factors[chanNum] = calData.timing.fineDeskew.dl.getElement()[chanToken].getDArray();
    dh2_deskew_factors[chanNum] = calData.timing.fineDeskew.dh2.getElement()[chanToken].getDArray();
    dl2_deskew_factors[chanNum] = calData.timing.fineDeskew.dl2.getElement()[chanToken].getDArray();
    dl_vtt_deskew_factors[chanNum] = calData.timing.fineDeskew.dl_vtt.getElement()[chanToken].getDArray();
    vtt_dl_deskew_factors[chanNum] = calData.timing.fineDeskew.vtt_dl.getElement()[chanToken].getDArray();
    dh_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.dh.getElement()[chanToken].getDArray();
    dl_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.dl.getElement()[chanToken].getDArray();
    dh2_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.dh2.getElement()[chanToken].getDArray();
    dl2_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.dl2.getElement()[chanToken].getDArray();
    dl_vtt_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.dl_vtt.getElement()[chanToken].getDArray();
    vtt_dl_deskew_factorsFE[chanNum] = calData.timing.fineDeskewSS.vtt_dl.getElement()[chanToken].getDArray();
    eh[chanNum] = calData.timing.fineDeskew.eh.getElement()[chanToken].getD();
    el[chanNum] = calData.timing.fineDeskew.el.getElement()[chanToken].getD();
    eh2[chanNum] = calData.timing.fineDeskew.eh2.getElement()[chanToken].getD();
    el2[chanNum] = calData.timing.fineDeskew.el2.getElement()[chanToken].getD();
    fixtureCalValue[chanNum] = 0.0; // Must reset it to zero to avoid accumulating factor when run by DCV

  }
  // Update the S2S factor from the Cal File.
  S2S_raw = calData.timing.deskewSlotOffset.getElement().getD(); 
  SegmentInit(hwc, dcvMode, false, modeMaskMSB, modeMaskLSB); // Load cal
}


void GX1CalApplicator::PerformanceTEST(Core::HWContext &hwc)
{
  const Core::InstrumentInfo &info(hwc.getResource().getInstrInfo());
  GX1BoardBaseCalData *calData(dynamic_cast<GX1BoardBaseCalData*>(InstrCal::findCalTable(info.getSlotId())));
  if (!calData)
    COSMOS_THROW(Cosmos::RuntimeError, "GX1BoardBaseCalData::reference() error", 
		 ("Instrument cal has not been initialized: "+info.getName()));
  loadCalData(hwc, *calData, GX1_CAL_DO_ALL, defModeMSB, defModeLSB);
  Cosmos::BitMask modeRsrcs;
  hwc.getResource().constructMask(modeRsrcs);
  {
	Cosmos::CpuTickTime startTime;
	SegmentInit(hwc, GX1_CAL_DO_ALL, false, defModeMSB, defModeLSB);
	Cosmos::CpuTickTime stopTime;
	timers["1 - SegmentInit Total 1st time"] = stopTime.time(startTime);
  }
  {
	// Let's do SegmentInit() again 
	// and check that the performance times are the same as an object reusability check.
	Cosmos::CpuTickTime startTime;
	SegmentInit(hwc, GX1_CAL_DO_ALL, false, defModeMSB, defModeLSB);
	Cosmos::CpuTickTime stopTime;
	timers["2 - SegmentInit Total 2nd time"] = stopTime.time(startTime);
  }
  {
	Cosmos::CpuTickTime startTime;
	PowerModeUpdate(hwc, modeRsrcs,
			defModeMSB, defModeLSB, 
			GX1_CAL_DRV_NORMAL_ONLY,
			GX1_CAL_IOE_VTT_MODE);
	Cosmos::CpuTickTime stopTime;
	timers["4 - PowerModeUpdate - HV, 2.5V, Only Drv Normal, Vtt, no levels - Total"] = stopTime.time(startTime);
  }
  {
	Cosmos::CpuTickTime startTime;
	PowerModeUpdate(hwc, modeRsrcs,
			defModeMSB, defModeLSB, 
			GX1_CAL_DRV_NORMAL_ONLY,
			GX1_CAL_IOE_TRISTATE_MODE);
	Cosmos::CpuTickTime stopTime;
	timers["5 - PowerModeUpdate - HV, 2.5V, Only Drv Normal, Tri, no levels - Total"] = stopTime.time(startTime);
  }
  {
	Cosmos::CpuTickTime startTime;
	PowerModeUpdate(hwc, modeRsrcs,
			defModeMSB, defModeLSB, 
			GX1_CAL_DRV_WITH_CLOCK_MODE,
			GX1_CAL_IOE_TRISTATE_MODE);
	Cosmos::CpuTickTime stopTime;
	timers["6 - PowerModeUpdate - HV, 2.5V, Clock and Drv Normal, Tri, no levels - Total"] = stopTime.time(startTime);}

  {
	Cosmos::CpuTickTime startTime;
	PowerModeUpdate(hwc, modeRsrcs,
			defModeMSB, defModeLSB, 
			GX1_CAL_DRV_NONE,
			GX1_CAL_IOE_NONE);
	Cosmos::CpuTickTime stopTime;
	timers["7 - PowerModeUpdate - **nothing updated** - Total"] = stopTime.time(startTime);
  }

#if 0
	// 
	PowerModeUpdate(hwc, modeRsrcs,
			modeRsrcs,
			GX1_CAL_DRV_NONE,
			GX1_CAL_IOE_NONE);
	Cosmos::CpuTickTime stopTime6;
	timers["PowerModeUpdate - **segmented levels only** - Total"] = stopTime6.time(stopTime5);
#endif
	// TODO - Add this to the destructor
	//		See DcvSearchStep::~DcvSearchStep() in 
	//		{lmullen_MPT_148460} /vobs/diags/instruments/mpt/common/DcvZoneSearch.cpp
#if 0
	if (LAST_TIME) {
	std::cout << "GX1CalApp: LAST-time ONLY non-Total run-times for a full, initial load of GX1 cal adjustments: "
		<< std::endl; 
	} else {
	std::cout << "GX1CalApp: FIRST-time ONLY non-Total run-times for a full, initial load of GX1 cal adjustments: " 
		<< std::endl; 
	}
#endif
	std::map<std::string, double> ::iterator timerItr;
	for (timerItr = timers.begin(); timerItr != timers.end(); ++timerItr) {
		std::cout
			<< "GX1CalApp Timer: "
			<< Cosmos::SecondsValue(timerItr->second)
			<< " '" << timerItr->first << "'"
			<< std::endl;
	}
}

// For S2S De-Skew
void GX1CalApplicator::S2S_SetStep(Core::HWContext &hwc, double s2S_step_value, bool init)
{
	// See NOTEA regarding the ancestory of this code.
	// Caller does span timing update just once initially with the Init flag set true.
	// Thereafter, the callers calls with the init flag False.

	// The effect of init flag is to skip the span calculations when it is False
	// so that span calculation are done only once (on the first call with init true).

// The following code is very similar to DoPins(LTXC::Core::HWContext &hwc)

//	TODO
//	unsigned int segmentPinCount = aSlotResource.getNumResourceItems(); // Could be handy !!

	// Now iterate on just the first 16 pins (PinItr) on this board along with the channel index, chanIdx.
	// The first 16 pins comparise the first FB node group.
	unsigned int chanIdx(0);
	Core::Register &reg(hwc.getRegister());
		for (Core::SlotRsrcIter rtr(hwc.getResource()); chanIdx <=16; ++rtr, ++chanIdx) {
		Core::HWContext::ResourcePusher pushit(hwc, *rtr);
		reg.setResource(hwc.getResource());
		// Now update the calibration values.
		char buf[8];
		_myitoa(buf,chanIdx);
		Cosmos::Token chanTok(buf);
		if (init) {
			Update1Chan_SpanAdjust(reg, chanIdx);	// not &calData
		}
		Update1Chan_SpanAdjust(reg, chanIdx);	// not &calData
		Update1Chan_DrvDeSkew(reg, chanIdx, GX::HighSpeed);
		Update1Chan_StbDeSkew(reg, chanIdx);
		//		Update1Chan_IoeDeSkew(reg, chanIdx, false);
	}
	Core::HwStatus::TagPtr tag = reg.getTag(0).get(); // Add delay tag to wait for.

	// Make sure the StgPat timing register FIFO has a status bit for when it's empty (not busy).
//	TODO  Change from LEVELS_BUSY to SPEAR_BUSY.  See NOTEF.
//	tag->append(Core::HwStatus::Event(reg.getStatusItem("SPEAR_BUSY"), Core::HwStatus::IsClear), 10000); 
//  TODO 
//	Exception (RuntimeError) at databus/CpiRegMirror.cpp:952
//	PHX_GX1_SPEARLET:IMA0_Slot0.Seg0CpiRegMirror:getStatusItem Item not available
//	Item= SPEAR_BUSY

//	tag->append(Core::HwStatus::Event(reg.getStatusItem("LEVELS_BUSY"), Core::HwStatus::IsClear), 10000); 
		// wait for SPEAr fifo on StgPat to go empty within 10 msec.  See NOTEF.
	hwc.usDelay() |= tag.get(); // Add delay tag to wait for.  See NOTEC.
}

void GX1CalApplicator::GenCalibrateTiming(Core::HWContext &hwc, int CalId, bool force)
{
    Core::Register &reg(hwc.getRegister());
    const Core::Resource &hwc_res = hwc.getResource();
    if (debug_gx1_cal_applicator) std::cout << "Start of GX1CalApplicator::GenCalibrateTiming(Uid: " << Uid << ", Res: " << hwc_res << ", CalId: " << CalId << ") called" << std::endl;

    // Allow for serial reusability
    CalculatePeriodAndMaxSpan();
    DoSpan = true;
    DoStrobe = true;
    drvMode = GX1_CAL_DRV_WITH_CLOCK_MODE;
    ioeMode = GX1_CAL_IOE_VTT_MODE;
    loadDefault = false;
    doS2S = true;

    if (CalId == 0) force = false; // CalId of 0 represents standard calibration, it should not read from hardware levels and hs/hv mode unless its 1st time (tCalCommonDataPtr == NULL)
    Cosmos::BitMask hvModeMaskMSB, hvModeMaskLSB, tcalRsrcMask;

    GX1TimingCalCommonData *tCalCommonDataPtr = GetTimingCalCommonData(CalId, false);
    if ((force == false) && (tCalCommonDataPtr != NULL)) {
        hvModeMaskMSB = tCalCommonDataPtr->GetTCalHvModeMaskMSB();
        hvModeMaskLSB = tCalCommonDataPtr->GetTCalHvModeMaskLSB();
        tcalRsrcMask = tCalCommonDataPtr->GetTCalRsrcMask();
        tCalCommonDataPtr->restoreLevelValue(vihLevel, vilLevel);
    }
    else {
        Cosmos::BitMask temp_hvModeMask; // Need to build hvModeMask for current context resources
	// hvModeMask.setOffset(hwc_res.getFirstResourceItem().getRsrcNum());
        for (Core::RsrcItemIter rItr(hwc_res); !rItr.atEnd(); ++rItr) {
            newRsrc = *rItr;
            reg.setResource(newRsrc);
            int chanNum(rItr -> getInstrRelativeId() % 64); // Index relative to segment
            // Read Hs/Hv mode cache mask
            unsigned int hs_mode_lev = (reg.read(DRVR_MODE) & DRVR_MODE_LEV) << DRVR_MODE_LEV_OFFSET;
            newRsrc.constructMask(temp_hvModeMask, false); // Add the resource without siteMask.
            if (hs_mode_lev == 0) { // High Voltage
	      hvModeMaskMSB -= temp_hvModeMask;
	      hvModeMaskLSB |= temp_hvModeMask;
            }
	    else if (hs_mode_lev == 1) { // High Speed
	      hvModeMaskMSB -= temp_hvModeMask;
              hvModeMaskLSB -= temp_hvModeMask;
            }
	    else if (hs_mode_lev == 3) { // Fast Edge
	      hvModeMaskMSB |= temp_hvModeMask;
              hvModeMaskLSB -= temp_hvModeMask;
            }

            // Read DRH value and update cache
            unsigned int drh_ref = reg.read(DRH_REF) & DRH_REF_VAL;
            double drh_value = (drh_ref * DRH_REF_VAL_LSB) + (-1.4);
            setLevelValue(chanNum, GX1_CAL_TYPE_VIH, drh_value);
            // Read DRL value and update cache
            unsigned int drl_ref = reg.read(DRL_REF) & DRL_REF_VAL;
            double drl_value = (drl_ref * DRL_REF_VAL_LSB) + (-1.4);
            setLevelValue(chanNum, GX1_CAL_TYPE_VIL, drl_value);
        }
        hwc_res.constructMask(tcalRsrcMask, false); // Must apply to all resources defined on hwc
        if (debug_gx1_cal_applicator) {
            std::cout << "GenCalibrateTiming() - tcalRsrcMask: " << tcalRsrcMask << std::endl;
	    std::cout << "GenCalibrateTiming() - hvModeMask: " << hvModeMaskMSB << hvModeMaskLSB << std::endl;
        }
        tCalCommonDataPtr = GetTimingCalCommonData(CalId, true);
        if (tCalCommonDataPtr != NULL) {
            // Save the hvModeMask and tcalRsrcMask
            tCalCommonDataPtr->SetTCalHvModeMaskMSB(hvModeMaskMSB);
            tCalCommonDataPtr->SetTCalHvModeMaskLSB(hvModeMaskLSB);
            tCalCommonDataPtr->SetTCalRsrcMask(tcalRsrcMask);
            tCalCommonDataPtr->saveLevelValue(vihLevel, vilLevel);
        }
    }

    GX1TimingCalData *tcalDataPtr = GetTimingCalData(hwc, CalId, Frequency, true);
    if (tcalDataPtr != NULL) {
        Core::DmaScatterBuffer& tcalDmaBuffer = tcalDataPtr->GetDmaBuffer();
        tcalDmaBuffer.clear(); // Empty the old content of the buffer before filling it with new ones
        DoPinsWork(hwc, reg, tcalDmaBuffer, tcalRsrcMask, hvModeMaskMSB, hvModeMaskLSB);
    }
    if (debug_gx1_cal_applicator) std::cout << "AFTER:" << *this << std::endl;
    if (debug_gx1_cal_applicator) std::cout << "End of GX1CalApplicator::GenCalibrateTiming(Res: " << hwc_res << ", CalId: " << CalId << ") called" << std::endl;
}

// This method logic is based on ExecCalibrateTiming() to quickly check and return whether
// a) GenCal needs to happen or not
// b) ExecCal needs to happen or not
void GX1CalApplicator::CheckCalibrateTiming(Core::HWContext &hwc, int CalId, bool &GenCal, bool &ExecCal)
{
    GenCal = ExecCal = false;
    double masterRefClkFreq = Core::TesterBusIf().getMasterClockFreq();
    GX1TimingCalData *tcalDataPtr = GetTimingCalData(hwc, CalId, masterRefClkFreq, false);
    if (tcalDataPtr == NULL) {
        if (CalId > 0) {
            // The TimingCalData does not exist for given masterRefClkFreq, so re-create the data using masterRefClkFreq
            GenCal = ExecCal = true;
        }
        else if (CalId == 0) {
            // For standard calibration, use 50MHz as masterRefClkFreq
            masterRefClkFreq = Mhz50;
            tcalDataPtr = GetTimingCalData(hwc, CalId, masterRefClkFreq, false);
        }
    }
    if (tcalDataPtr != NULL) {
        if (tcalDataPtr -> IsDirty()) {
            GenCal = ExecCal = true;
        }
        if ((CalId != LastExecCalId) || (tcalDataPtr -> GetFreqSlotIndex() != LastExecCalIdFreqSlotIndex)) {
            ExecCal = true;
        }
    }
}

void GX1CalApplicator::ExecCalibrateTiming(Core::HWContext &hwc, int CalId)
{
    const Core::Resource &hwc_res = hwc.getResource();
    if (debug_gx1_cal_applicator) std::cout << "GX1CalApplicator::ExecCalibrateTiming(Uid: " << Uid << ", Res: " << hwc_res << ", CalId: " << CalId << ") called" << std::endl;
    double masterRefClkFreq = Core::TesterBusIf().getMasterClockFreq();
    GX1TimingCalData *tcalDataPtr = GetTimingCalData(hwc, CalId, masterRefClkFreq, false);
    if (tcalDataPtr == NULL) {
        if (CalId > 0) {
            // The TimingCalData does not exist for given masterRefClkFreq, so re-create the data using masterRefClkFreq
            if (debug_gx1_cal_applicator) std::cout << "Using tcalDataPtr: NULL, Calling GenCalibrateTiming(CalId > 0)" << std::endl;
            GenCalibrateTiming(hwc, CalId, false);
            tcalDataPtr = GetTimingCalData(hwc, CalId, masterRefClkFreq, false);
        }
        else if (CalId == 0) {
            // For standard calibration, use 50MHz as masterRefClkFreq
            if (debug_gx1_cal_applicator) std::cout << "Using tcalDataPtr: NULL, Calling GenCalibrateTiming(CalId == 0)" << std::endl;
            masterRefClkFreq = Mhz50;
            tcalDataPtr = GetTimingCalData(hwc, CalId, masterRefClkFreq, false);
        }
    }
    if (tcalDataPtr != NULL) {
        if (tcalDataPtr -> IsDirty()) {
            if (debug_gx1_cal_applicator) std::cout << "As TimingCalData is dirty, Calling GenCalibrateTiming()" << std::endl;
            GenCalibrateTiming(hwc, CalId, false);
            tcalDataPtr -> SetDirty(false);
            LastExecCalId = -1;
            LastExecCalIdFreqSlotIndex = -1;
        }
        if ((CalId != LastExecCalId) || (tcalDataPtr -> GetFreqSlotIndex() != LastExecCalIdFreqSlotIndex)) {
            tcalDataPtr->Execute(hwc);
            LastExecCalId = CalId;
            LastExecCalIdFreqSlotIndex = tcalDataPtr -> GetFreqSlotIndex();
        }
    }
}

static int GetTimingCalDataBucketIndex(double freq)
{
    // Input freq expected between range of 49MHz (smallest) to 50MHz (largest)
    int index = (freq - 49e6) / TimingCalDataSlotResolution;
    for (int ii = 1; ii < NumTimingCalSlots; ++ii) {
        if (freq > (Mhz50 - (ii * TimingCalDataSlotResolution))) {
            return (ii - 1);
        }
    }
    return (NumTimingCalSlots - 1);
}

GX1TimingCalData *GX1CalApplicator::GetTimingCalData(Core::HWContext &hwc, int calId, double freq, bool create)
{
    GX1TimingCalData *tcalPtr = NULL;
    std::map<int, std::vector<GX1TimingCalData *> >::const_iterator tcalVectorMapIter = _timingCalDataVectorMap.find(calId);
    int freqSlotIndex = GetTimingCalDataBucketIndex(freq);
    if (tcalVectorMapIter != _timingCalDataVectorMap.end()) {
        // Found vector for calId
        if (freqSlotIndex < tcalVectorMapIter->second.size()) {
            tcalPtr = tcalVectorMapIter->second[freqSlotIndex];
            if (tcalPtr != NULL) {
                return (tcalPtr);
            }
        }
    }
    if (create == true) {
        // Create new GX1TimingCalData object and return it
        tcalPtr = new GX1TimingCalData(hwc, calId, freq, freqSlotIndex);
        if (tcalVectorMapIter == _timingCalDataVectorMap.end()) {
            std::vector<GX1TimingCalData *> calDataVec(NumTimingCalSlots);
            _timingCalDataVectorMap[calId] = calDataVec;
        }
        _timingCalDataVectorMap[calId][freqSlotIndex] = tcalPtr;
    }
    return (tcalPtr);
}

GX1TimingCalCommonData *GX1CalApplicator::GetTimingCalCommonData(int calId, bool create)
{
    GX1TimingCalCommonData *tcalCommonDataPtr = NULL;
    std::map<int, GX1TimingCalCommonData *>::const_iterator tcalCommonDataMapIter = _timingCalCommonDataMap.find(calId);
    if (tcalCommonDataMapIter != _timingCalCommonDataMap.end()) {
        tcalCommonDataPtr = tcalCommonDataMapIter->second;
        return (tcalCommonDataPtr);
    }
    if (create == true) {
        tcalCommonDataPtr = new GX1TimingCalCommonData(calId);
        _timingCalCommonDataMap[calId] = tcalCommonDataPtr;
    }
    return (tcalCommonDataPtr);
}

// ---------------------------------------------------------------------------

static void DumpDouble65(std::ostream& ostr, const double data[], int size, const char units[])
{
    extern const char * feng ( double real_value, int sig_digits = 0 );

    ostr << "[";
    for (int ii = 0; ii < (size - 1); ++ii) {
        ostr << std::fixed << std::setw(11) << std::setprecision(5) << feng(data[ii]) << units << ", ";
    }
    if (size > 1) {
        ostr << std::fixed << std::setw(11) << std::setprecision(5) << feng(data[size - 1]) << units;
    }
    ostr << "]" << std::endl;
}

// ---------------------------------------------------------------------------
#define NUM_ELEMENTS(a) (sizeof(a)/sizeof(a[0]))
namespace LTXC { namespace PHX_GX1 {
std::ostream& operator<<(std::ostream& ostr, const GX1CalApplicator& obj)
{
    ostr << "GX1CalApplicator (Uid: " << obj.Uid << ")" << std::endl;
    ostr << "    Frequency: " << obj.Frequency << ", FreqRatio: " << obj.FreqRatio << ", adjLSB: " << obj.adjLSB << std::endl;
    ostr << "    pwrMode: " << obj.pwrMode << ", drvMode: " << obj.drvMode << ", ioeMode: " << obj.ioeMode << std::endl;
    ostr << "    DoSpan: " << obj.DoSpan << ", DoStrobe: " << obj.DoStrobe << ", loadDefault: " << obj.loadDefault << ", doS2S: " << obj.doS2S << std::endl;
    ostr << "    MaxFineSpan: " << obj.MaxFineSpan << ", MaxFineSpanFix: " << obj.MaxFineSpanFix << ", S2S_deskew: " << obj.S2S_deskew << ", S2S_raw : " << obj.S2S_raw << std::endl;
    // ostr << "    _rsrcBegin: " << **(obj._rsrcBegin) << ", _rsrcEnd: " << **(obj._rsrcEnd) << std::endl;
    ostr << "    _instrRsrcList.begin(): " << **(obj._instrRsrcList.begin()) << std::endl;
    // ostr << "    _instrRsrcList.end(): "   << **(obj._instrRsrcList.end())   << std::endl;
    ostr << "    LAST_TIME: " << obj.LAST_TIME << ", REG_CNT: " << obj.REG_CNT << ", CHAN_CNT: " << obj.CHAN_CNT << ", _initDone: " << obj._initDone << std::endl;
    ostr << "                               ["; for (int ii = 0; ii < 65; ++ii) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << ii                       << " , "; } ostr << "]" << std::endl;
    ostr << "                               ["; for (int ii = 0; ii < 65; ++ii) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << "----------"             << " , "; } ostr << "]" << std::endl;
    ostr << "          eh[65]:              "; DumpDouble65(ostr, obj.eh,              NUM_ELEMENTS(obj.eh),              "S");
    ostr << "          el[65]:              "; DumpDouble65(ostr, obj.el,              NUM_ELEMENTS(obj.el),              "S");
    ostr << "          eh2[65]:             "; DumpDouble65(ostr, obj.eh2,             NUM_ELEMENTS(obj.eh2),             "S");
    ostr << "          el2[65]:             "; DumpDouble65(ostr, obj.el2,             NUM_ELEMENTS(obj.el2),             "S");
    ostr << "          vihLevel[65]:        "; DumpDouble65(ostr, obj.vihLevel,        NUM_ELEMENTS(obj.vihLevel),        "V");
    ostr << "          vilLevel[65]:        "; DumpDouble65(ostr, obj.vilLevel,        NUM_ELEMENTS(obj.vilLevel),        "V");
    ostr << "          fixtureCalValue[65]: "; DumpDouble65(ostr, obj.fixtureCalValue, NUM_ELEMENTS(obj.fixtureCalValue), "S");

//     ostr << "          dh_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dh_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dh_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "          dl_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dl_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dl_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "         ioh_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.ioh_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.ioh_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "         iol_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.iol_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.iol_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "          eh_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.eh_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.eh_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "         eh2_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.eh2_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.eh2_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;

//     ostr << "          el_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.el_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.el_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "         el2_span_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.el2_span_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.el2_span_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;

//     ostr << "        dl_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dl_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dl_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "        dh_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dh_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dh_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "       dl2_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dl2_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dl2_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "       dh2_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dh2_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dh2_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;

//     ostr << "    vtt_dl_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.vtt_dl_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.vtt_dl_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;
//     ostr << "    dl_vtt_deskew_factors[65]: [" << std::endl; for (int ii = 0; ii < 65; ++ii) { ostr << "                   [" << std::fixed << std::setw( 2 ) << ii << "]: ["; for (int jj = 0; jj < obj.dl_vtt_deskew_factors[ii].size(); ++jj) { ostr << std::fixed << std::setw(11) << std::setprecision(5) << obj.dl_vtt_deskew_factors[ii][jj]  << ", "; } ostr << "]" << std::endl; } ostr << "                         ]" << std::endl;

    ostr << "    _timingCalCommonDataMap.size() : " << obj._timingCalCommonDataMap.size() << std::endl;
    for (std::map<int, GX1TimingCalCommonData *>::const_iterator tcalCommonDataMapIter = obj._timingCalCommonDataMap.begin(); tcalCommonDataMapIter != obj._timingCalCommonDataMap.end(); ++tcalCommonDataMapIter) {
        if (tcalCommonDataMapIter->second != NULL) {
            ostr << *(tcalCommonDataMapIter->second);
        }
    }

    ostr << "    _timingCalDataVectorMap.size() : " << obj._timingCalDataVectorMap.size() << std::endl;
    for (std::map<int, std::vector<GX1TimingCalData *> >::const_iterator tcalVectorMapIter = obj._timingCalDataVectorMap.begin(); tcalVectorMapIter != obj._timingCalDataVectorMap.end(); ++tcalVectorMapIter) {
        ostr << "        _timingCalDataVectorMap[" << tcalVectorMapIter->first << "] has " << tcalVectorMapIter->second.size() << " entries" << std::endl;
        for (int ii = 0; ii < tcalVectorMapIter->second.size(); ++ii) {
            GX1TimingCalData *tcalPtr = tcalVectorMapIter->second[ii];
            if (tcalPtr != NULL) {
                ostr << "            [" << ii << "]: " << (*tcalPtr);
            }
        }
    }
    ostr << "    LastExecCalId: " << obj.LastExecCalId << ", LastExecCalIdFreqSlotIndex: " << obj.LastExecCalIdFreqSlotIndex << std::endl;
    
    return ostr;
}
}}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX1TimingCalData::
GX1TimingCalData(LTXC::Core::HWContext &hwc, int calId, double freq, int freqSlotIndex) :
    CalId(calId),
    Frequency(freq),
    FreqSlotIndex(freqSlotIndex),
    DScatBuf(hwc.getRegister()),
    Dirty(false)
{
    // Intentionally left blank
}

GX1TimingCalData::
~GX1TimingCalData()
{
    // Intentionally left blank
}

int GX1TimingCalData::
GetCalId() const
{
    return CalId;
}

double GX1TimingCalData::
GetFrequency() const
{
    return Frequency;
}

int GX1TimingCalData::
GetFreqSlotIndex() const
{
    return FreqSlotIndex;
}

void GX1TimingCalData::
SetDirty(bool flag)
{
    Dirty = flag;
}

bool GX1TimingCalData::
IsDirty() const
{
    return Dirty;
}

Core::DmaScatterBuffer&GX1TimingCalData::
GetDmaBuffer()
{
    return DScatBuf;
}

void GX1TimingCalData::
Execute(LTXC::Core::HWContext &hwc)
{
    if (DScatBuf.size()) {
        if (debug_gx1_cal_applicator) std::cout << "GX1TimingCalData::Execute() called, CalId: " << CalId << ", FreqSlotIndex: " << FreqSlotIndex << ", DScatBuf.size(): " << DScatBuf.size() << std::endl;
        Core::Register &reg(hwc.getRegister());

        // loop to recover from dma interrupt
        long long TryLimit = 3;
        for (int tryCount(TryLimit); tryCount > 0; ) {
            try {
                reg.setResource(hwc.getResource());
                reg.dmaScatter(DScatBuf);
                tryCount = 0; // Good dma, terminate try loop.
            }
            catch (LTXC::Cosmos::DmaInterrupt &err) {
                if (--tryCount <= 0) {
                    err.prependDetail("DmaInterupt retried "+std::to_string(TryLimit)+" times", true);
                    throw err;
                }
            }
            Cosmos::BaseException::clearException();
        }
    }
}

namespace LTXC { namespace PHX_GX1 {
std::ostream& operator<<(std::ostream &ostr, const GX1TimingCalData &obj)
{
    ostr << "GX1TimingCalData(CalId: " << obj.CalId << ", Frequency: " << obj.Frequency << ", FreqSlotIndex: " << obj.FreqSlotIndex << ", DScatBuf.size(): " << obj.DScatBuf.size() << ", Dirty: " << obj.Dirty << ")" << std::endl;
    return ostr;
}
}}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

GX1TimingCalCommonData::
GX1TimingCalCommonData(int calId) :
    CalId(calId),
    TCalRsrcMask(),
    HvModeMaskMSB(),
    HvModeMaskLSB()
{
    for (int chanNum(0); chanNum < 64; ++chanNum) {
        vihLevel[chanNum] = 3.0; // Default level
        vilLevel[chanNum] = 0.0; // Default level
    }
}

GX1TimingCalCommonData::
~GX1TimingCalCommonData()
{
    // Intentionally left blank
}

int GX1TimingCalCommonData::
GetCalId() const
{
    return CalId;
}

void GX1TimingCalCommonData::
SetTCalRsrcMask(const Cosmos::BitMask &bitMask)
{
    TCalRsrcMask = bitMask;
}

const Cosmos::BitMask &GX1TimingCalCommonData::
GetTCalRsrcMask() const
{
    return TCalRsrcMask;
}

void GX1TimingCalCommonData::
SetTCalHvModeMaskMSB(const Cosmos::BitMask &bitMask)
{
    HvModeMaskMSB = bitMask;
}

void GX1TimingCalCommonData::
SetTCalHvModeMaskLSB(const Cosmos::BitMask &bitMask)
{
    HvModeMaskLSB = bitMask;
}

const Cosmos::BitMask &GX1TimingCalCommonData::
GetTCalHvModeMaskMSB() const
{
    return HvModeMaskMSB;
}

const Cosmos::BitMask &GX1TimingCalCommonData::
GetTCalHvModeMaskLSB() const
{
    return HvModeMaskLSB;
}

void GX1TimingCalCommonData::
saveLevelValue(const double *drh_value, const double *drl_value)
{
    memcpy(vihLevel, drh_value, sizeof(vihLevel));
    memcpy(vilLevel, drl_value, sizeof(vilLevel));
}

void GX1TimingCalCommonData::
restoreLevelValue(double *drh_value, double *drl_value) const
{
    memcpy(drh_value, vihLevel, sizeof(vihLevel));
    memcpy(drl_value, vilLevel, sizeof(vilLevel));
}

namespace LTXC { namespace PHX_GX1 {
std::ostream& operator<<(std::ostream &ostr, const GX1TimingCalCommonData &obj)
{
    ostr << "        GX1TimingCalCommonData(CalId: " << obj.CalId << ", TCalRsrcMask: " << obj.TCalRsrcMask << ", HvModeMask: " << obj.HvModeMaskMSB << obj.HvModeMaskLSB << ")" << std::endl;
    ostr << "            vihLevel[65]:      "; DumpDouble65(ostr, obj.vihLevel, NUM_ELEMENTS(obj.vihLevel), "V");
    ostr << "            vilLevel[65]:      "; DumpDouble65(ostr, obj.vilLevel, NUM_ELEMENTS(obj.vilLevel), "V");
    return ostr;
}
}}

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

/*********************************** NOTES *********************************** 
NOTEA - ancestor of the idiomatic code
An example of the called routine code that does the unpacking resource is in the MPT
diagnostic pattern loader here:
/vobs/idrivers/support/mp_digital/diag/patternLoader/MP1DiagPatternLoader.cpp
in the routine
MP1DiagPatternLoader::load()
Be sure to read the object within which getManagedResources() occurs here:
/vobs/lc-comp/testerbus/instrument/InstrumentInfo.h

NOTEB - A re-factoring of the calData access code with pointers is highly desirable.

NOTEC - No need for a time-out check here or by the caller.
Checking for a timeout violation on the status flag is an additional check.
The hardware will not throw an exception on its own.
However, no such check is needed because
(a) Such a break will be rare.
(b) Any such break-down will be catastrophic, but will not cause a "mouse freeze" since a non-zero
time-out has been specified.
REF: /vobs/lc-comp/testerbus/hwaccess/HwStatus.h

TODO - A correction in DcvUtils.cpp (but not needed for this routine).
in
	/vobs/diags/libdiags/DcvUtils/DcvUtils.cpp
RegWriteVector() MUST have a *non*-zero default there.

NOTED - See Anatoly about elapsed timing instrumentation code.

NOTEE - Where did this code come from?
The code with this reference tag is derived from RegWriteVector()
in /vobs/diags/libdiags/DcvUtils/DcvUtils.cpp

NOTEF - A change is required in module init code
At runtime this will require a change in 
	/vobs/idrivers/config/phx_gx1/GX1BoardSection.cpp	
from "LEVELS_BUSY" to "SPEAR_BUSY".
TODO Rebase and make this change.

*/
