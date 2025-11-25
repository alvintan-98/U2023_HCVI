#include "DMD_Multiwave.h" // including UTLDMDHelpers.h
#include <cmath>

//#define MW_DEBUG
// SPR152656 :
// see notes in DMD_Multiwave.h
// MWCLOCK_USE_SERIALIZER & MWCLOCK_RESOLVE_ONCE &MWCLOCK_COMBINE_HWTYPES code in /main/UTL_integration/dlam_U1709_152656/7
// turn on MWCLOCK_COMBINE_HWTYPES because it is faster than existing code on 1 and 4 sites
// results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet mwPte (rows with "mixedhwtypes")
// TODO replace std::set by ???

// **********
// ********** General purpose helpers **********
// helper to convert from internal UTL_WAVEFORM_TYPE to user DSP_WAVEFORM_TYPE
DSPWaveformTypeS UTL2DSPWaveformType(UTL_WAVEFORM_TYPE utlType) {
  DSP_WAVEFORM_TYPE dspType;
  switch (utlType) {
  case UTL_WAVEFORM_TYPE_ARBITRARY:
    dspType = DSP_WAVEFORM_REAL; // complex type not supported in awgmw/digmw
    break;
  case UTL_WAVEFORM_TYPE_SINE:
    dspType = DSP_WAVEFORM_SINEWAVE;
    break;
  case UTL_WAVEFORM_TYPE_NULL_SINE:
    dspType = DSP_WAVEFORM_NULL_SINEWAVE;
    break;
  case UTL_WAVEFORM_TYPE_RAMP:
    dspType = DSP_WAVEFORM_RAMP;
    break;
  case UTL_WAVEFORM_TYPE_TRIANGLE:
    dspType = DSP_WAVEFORM_TRIANGLE;
    break;
  default:
    break; // should never be here
  }
  return DSPWaveformTypeS(dspType);
}

// helper to return true if there are any pins of a given hwtype in the filtered pins
bool isAnyFilteredPin(utl_IPinML const &pins) {
  bool isAnyPin = false;
  for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
    isAnyPin = true;
  return isAnyPin;
}

bool UTL_MW_PR_TRIGGER_SYNCREF::Validate(utl_IPinML const &pins, StringM1D const &value) const
{
    return (true);
}

bool UTL_MW_PR_TRIGGER_SYNCREF::Validate(int hwType, StringS const &value) const
{
  // TODO need implementation if possible
  return true;
}

// **********
// ********** DDS Clock helpers **********
namespace {
  DMD_MWClock *MWClockInstance = 0;
  long double pll2dds(long double pll) { return pll / MW_DDS2PLL_RATIO; }
  long double const MW_PLL_MIN = dds2pll(MW_DDS_MIN);
  long double const MW_PLL_MAX = dds2pll(MW_DDS_MAX);
  double const MAX_ICLOCK = 20000000.0; // 20 MHz
  // no need to calculate the osr_min
  unsigned int const OSR_8   = 8;
  unsigned int const OSR_16  = 16;
  unsigned int const OSR_32  = 32;
  unsigned int const OSR_64  = 64;
  unsigned int const OSR_128 = 128;
  unsigned int const OSR_256 = 256;
  double const SAMPLE_RATE_FOR_OSR_8_MAX   = MAX_ICLOCK / OSR_8;
  double const SAMPLE_RATE_FOR_OSR_16_MAX  = MAX_ICLOCK / OSR_16;
  double const SAMPLE_RATE_FOR_OSR_32_MAX  = MAX_ICLOCK / OSR_32;
  double const SAMPLE_RATE_FOR_OSR_64_MAX  = MAX_ICLOCK / OSR_64;
  double const SAMPLE_RATE_FOR_OSR_128_MAX = MAX_ICLOCK / OSR_128;
  double const SAMPLE_RATE_FOR_OSR_256_MAX = MAX_ICLOCK / OSR_256;

  unsigned int convertOsr(double sampleRate)
  {
    unsigned int osr(DEFAULT_OSR);
    // no need to check against osr_256_min since sampleRateMin > osr_256_min
    if (sampleRate <= SAMPLE_RATE_FOR_OSR_256_MAX)
      osr = OSR_256;
    else if (sampleRate <= SAMPLE_RATE_FOR_OSR_128_MAX)
      osr = OSR_128;
    else if (sampleRate <= SAMPLE_RATE_FOR_OSR_64_MAX)
      osr = OSR_64;
    else if (sampleRate <= SAMPLE_RATE_FOR_OSR_32_MAX)
      osr = OSR_32;
    else if (sampleRate <= SAMPLE_RATE_FOR_OSR_16_MAX)
      osr = OSR_16;
    else //default: if (sampleRate <= SAMPLE_RATE_FOR_OSR_8_MAX)
      osr = OSR_8;
    // Prepare.Validate() guarantees sample rate to be between 48 Ksps and 2.5 Msps
    return osr;
  }
}

DMD_MWClock *DMD_MWClock::instance()
{
  if (!MWClockInstance)
    MWClockInstance = new DMD_MWClock;
  return MWClockInstance;
}

DMD_MWClock::DMD_MWClock() :
  awgHwType(0), awgPRresolution(0), awgPRsampleClockRef(0),
  digHwType(0), digPRresolution(0), digPRsampleClockRef(0),
  digPrOsr(0),
  isResolved(false), waveformMgr(0)
{
  waveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  // init storage
  for (int refIdx = 0; refIdx < MAX_DDS_REF; ++refIdx)
    for (int slot = 0; slot < MAX_LOGICAL_SLOTS; ++slot) {
      ddsClocks[refIdx][slot] = 0.0;
      isSetDdsClocks[refIdx][slot] = false;
    }
}

void DMD_MWClock::setAwgProperties(int hwType, UTL_MW_PR_RESOLUTION *PRresolution, UTL_MW_PR_CLOCK_REF *PRsampleClockRef)
{
  awgHwType = hwType;
  awgPRresolution = PRresolution;
  awgPRsampleClockRef = PRsampleClockRef;
}

void DMD_MWClock::setDigProperties(
  int hwType,
  UTL_MW_PR_RESOLUTION *PRresolution,
  UTL_MW_PR_CLOCK_REF *PRsampleClockRef,
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr)
{
  digHwType = hwType;
  digPRresolution = PRresolution;
  digPRsampleClockRef = PRsampleClockRef;
  digPrOsr = prOsr;
}

void DMD_MWClock::init()
{
  if (isResolved) {
    // init storage which is filled in only when resolved
    for (int refIdx = 0; refIdx < MAX_DDS_REF; ++refIdx)
      for (int slot = 0; slot < MAX_LOGICAL_SLOTS; ++slot) {
        ddsClocks[refIdx][slot] = 0.0;
        isSetDdsClocks[refIdx][slot] = false;
      }
    digPrOsr->InitializeCache();
    isResolved = false;
  }
}

// Resolve the frequency of the DDS clocks for all sample clocks of all waveforms with AWGMW and DIGMW pins
bool DMD_MWClock::resolveDdsClock()
{
  if (isResolved)
    return isResolved;

  ClockSet sampleClocks[MAX_DDS_REF][MAX_LOGICAL_SLOTS]; // storage for sample clocks pre DDS per board

  // store sample frequency per channel per DDS
  utl_IPinMLIter pinItr;
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = static_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // no point handling scalar case as ther is not much performance gain here (no broadcast)
    utl_IRFloatMIter rateItr(waveform->GetSampleRate(), pinItr);
    // get pins, filtered by hardware types  AWGMW + DIGMW
    utl_IPinML mwpins(UTL_GetInternalPinML(waveform->GetPins()));
    mwpins.DisableInvalidPins();
    utl_HWAttr mwHwType(awgHwType);
    mwHwType += digHwType;
    mwpins.SetFilter(mwHwType);

    // If there are AWGMW pins then awg properties are valid as they are initialized in Initialize() of the loaded awg idriver.
    // If there are DIGMW pins then dig properties are valid as they are initialized in Initialize() of the loaded dig idriver.
    for (pinItr = mwpins.Begin(); !pinItr.End(); ++pinItr) {
      utl_PinSRec const &pinRec(*pinItr);
      int const inst(pinRec.GetInstance());
      bool const isDigmwHwType(digHwType == pinRec.GetHardwareType());
      bool const isHR(DSP_RESOLUTION_HR == (isDigmwHwType ? digPRresolution : awgPRresolution)->GetCache(inst));
      double sampleClock(*rateItr); // it's sampleRate here
      if (!isDigmwHwType) {
        if (isHR)
          sampleClock *= 32;
      }
      else {
        unsigned int const osr(isHR ? convertOsr(sampleClock) : DEFAULT_OSR);
        if (isHR)
          sampleClock *= osr;
        digPrOsr->SetCache(inst, osr);
      }
      // now sampleClock is the real sampleClock
      int const refIdx(DSP_CLOCK_REF_DDS2 == (isDigmwHwType ? digPRsampleClockRef : awgPRsampleClockRef)->GetCache(inst));
      sampleClocks[refIdx][pinRec.GetBoardSlot()].insert(sampleClock);
    }

    // Next waveform
    waveform = static_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }

  // resolve lcm per board (slot) per DDS to get DDS clock
  // Store dds clocks per DDS per board, initialize to 0 (unused)
  for (int refIdx = 0; refIdx < MAX_DDS_REF; ++refIdx)
    for (int slot = 0; slot < MAX_LOGICAL_SLOTS; ++slot) {
      ClockSet const &sClocks(sampleClocks[refIdx][slot]);
      if (sClocks.empty())
        continue;

      double &ddsClock = ddsClocks[refIdx][slot];
      ddsClock = resolveDdsClock(sClocks);
      if (!ddsClock) {
        FloatS1D sclocksS1D(sClocks.size());
        sclocksS1D.SetUnits("Hz");
        RWFloatS1DIter sItr(sclocksS1D.Begin());
        for (ClockSet::const_iterator cItr(sClocks.begin()), cEnd(sClocks.end()); cItr != cEnd; ++cItr, ++sItr)
          *sItr = *cItr;

        UTL_ReportError(UTL_ERR_INVALID_SETUP,
          "No common DDS Clock found",
          UTL_VOID, NO_SITES,
          "Board Slot", UnsignedS(slot),
          "Sample Clock Reference", DSPClockRefS((refIdx) ? DSP_CLOCK_REF_DDS2 : DSP_CLOCK_REF_DDS1),
          "Sample Clock List", sclocksS1D,
          __FILE__, __LINE__);
        return false;
      }
    }
  isResolved = true;
  return isResolved;
}

double DMD_MWClock::getDdsClock(int refIdx, int slot) const
{
  return ddsClocks[refIdx][slot];
}

bool DMD_MWClock::isDdsClockSet(int refIdx, int slot) const
{
  return isSetDdsClocks[refIdx][slot];
}

void DMD_MWClock::ddsClockIsSet(int refIdx, int slot)
{
  isSetDdsClocks[refIdx][slot] = true;
}

// Finds the Greates Commont Divisor (GCD) of two floating-point numbers.
double DMD_MWClock::fgcd(double f1, double f2) const
{
  double aa, bb, rem;
  aa = (f1 < f2) ? f2 : f1;
  bb = (f1 < f2) ? f1 : f2;
  if (bb == 0.0)
    return bb;
  while (bb > 1e-15) {
    rem = fmod(aa, bb);
    aa = bb;
    bb = rem;
  }
  return aa;
}

// Finds the Least Common Multiple (LCM) of two floating-point numbers.
double DMD_MWClock::flcm(double f1, double f2) const
{
  return (f1 * f2) / fgcd(f1, f2);
}

// Resolve the frequency of the DDS clock for a given sample clock
long double DMD_MWClock::resolveDdsClock(long double sampleClock)
{
  // divider = INT(PLL / sampleClock)
  // PLL = divider * sampleClock
  // DDS = PLL / MW_DDS2PLL_RATIO
  // iDDS = LONG_LONG(DDS / MW_DDS_LSB)

  unsigned divMin = static_cast<unsigned>(static_cast<int>((MW_PLL_MIN / sampleClock)));
  unsigned divMax = static_cast<unsigned>(static_cast<int>((MW_PLL_MAX / sampleClock + 0.5)));
  unsigned long long divider = divMax; // start fron highest PLL (thus highest div) for best jitter
  long double ddsClockBest = 0.0L;
  double clockErrBest = 1.0;
#ifdef MW_DEBUG
  std::cout << "sampleClock=" << sampleClock
            << ", divMin=" << divMin << "=0x" << std::hex << divMin << std::dec
            << ", divMax=" << divMax << "=0x" << std::hex << divMax << std::dec
            << ", divMax-divMin=" << (divMax - divMin) << std::endl;
#endif

  long double ddsClock = pll2dds(divider * sampleClock);
  if (ddsClock > MW_DDS_MAX)
    --divider;
 
  while (divider > divMin) {
    // get dds clock
    ddsClock = pll2dds(divider * sampleClock);
    unsigned long long iddsClock = dds2idds(ddsClock);

    // find best dds clock error
    long double ddsClockHw = idds2dds(iddsClock);
    double clockErr = ddsClock - ddsClockHw;
    if (clockErr < clockErrBest) {
      ddsClockBest = ddsClockHw;
#ifdef MW_DEBUG
      std::cout << "    bestdds=" << ddsClockBest << ", divider=" << divider << ", err=" << clockErr << std::endl;
#endif

      // TODO test for best err or spend less time and consider best if err < MW_DDS_LSB?
      if (!clockErr)
        break;
      clockErrBest = clockErr;
    }
    --divider;
  }
  return (ddsClockBest < MW_DDS_MIN || ddsClockBest > MW_DDS_MAX) ? 0.0L : ddsClockBest;
}

// Resolve the frequency of the DDS clock for a list of sample clocks
double DMD_MWClock::resolveDdsClock(ClockSet const &sampleClocks)
{
  if (sampleClocks.empty())
    return 0.0; // nothing to resolve

  ClockSet::const_iterator cItr(sampleClocks.begin());
  ClockSet::const_iterator const cEnd(sampleClocks.end());
  double lcmClock = *cItr;
  if (1 == sampleClocks.size())
    return resolveDdsClock(lcmClock);

  // resolve multiple clocks
  // find lcm of all clocks
  while (++cItr != cEnd)
    lcmClock = flcm(lcmClock, *cItr);

#ifdef MW_DEBUG
  std::cout << "    lcm=" << lcmClock << std::endl;
#endif
  return resolveDdsClock(lcmClock);
}
