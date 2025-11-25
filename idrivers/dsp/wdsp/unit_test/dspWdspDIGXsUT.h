#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/WDSP_DIG.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/InstrumentTable.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SitelessHwResource.h"
#include "cosmlib/time/LoopTimer.h"
#include "support_lib/wdsp_dig/WDSPADCSupport.h"
#include "support_lib/wdsp_dig/WDSPConfigSupport.h"
#include "support_lib/wdsp_dig/WDSPDDSSupport.h"
#include "support_lib/wdsp_dig/WDSPHMCSupport.h"
#include "support_lib/wdsp_dig/WDSPJESDSupport.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"
#include "support_lib/wdsp_dig/ADCRegisters.h"
#include "support_lib/wdsp_dig/wdspUnitTestDebug.h"
#include "cosmos/cosmlib/numeric/EngValue.h" 
#include "unit_test/LtxUtso.h"
#include <utl_PinML.h>
#include <cmath>
#include <numeric>

// #define DEBUG_LOAD_CAPTURE_MEMORY_DUMP_CAPTURE
// #define DEBUG_CAPTURE_USER_CONTINUOUS
// #define DEBUG_CAPTURE_MEMORY_ARBITRARY

using namespace LTXC;
using namespace LTXC::WDSP_DIG;
using namespace WDSP_DIG::SEG1::SAIL;

namespace WDSP_UT
{
  //----------------------------------------------------------------------------
  // Global pointers
  // Initialization of these pointers can occur here since this is a utso
  //----------------------------------------------------------------------------
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DRIVER *drvWdspDig = dvrMgr->GetDriver(LTXC::WDSP_DIG::UTL_DRIVER_NAME_WDSP_DIG);
  UTL_PROPERTY_MANAGER *dspPM = drvWdspDig->GetPropertyManager();
  UTL_WAVEFORM_MANAGER *wfMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  FloatM2D readRawTempData;

  //----------------------------------------------------------------------------
  // Global constants
  //----------------------------------------------------------------------------
  const unsigned DIGHB_STAT(0x100);
  const unsigned DIGHB_DSP_DBG_LOOP_CNT(0x504);
  const unsigned JESD_LANES = 0x58B;

  //----------------------------------------------------------------------------
  // FW values and limits
  const unsigned WDSP_DIG_DECIMATION_RATIO_MIN(1);
  const unsigned WDSP_DIG_DECIMATION_RATIO_MAX(8192);

  const double WDSP_DIG_CONVERTER_RATE_MIN  (1.8e+9);
  const double WDSP_DIG_CONVERTER_RATE_2000M(2.0e+9);
  const double WDSP_DIG_CONVERTER_RATE_2400M(2.4e+9);
  const double WDSP_DIG_CONVERTER_RATE_2500M(2.5e+9);
  const double WDSP_DIG_CONVERTER_RATE_MAX  (2.7e+9);
  const double MIN_TRIGGER_DELAY(-10.0e-6);
  const double MAX_TRIGGER_DELAY(10.0e-3);

  const double WDSP_DIG_SAMPLE_RATE_MIN(1.8e+9);
  const double WDSP_DIG_SAMPLE_RATE_MAX(2.7e+9);

  const unsigned long  MAX_SAMPLE_RATE_DDC = WDSP_DIG_CONVERTER_RATE_MAX / 2.0;

  // Swept values from http://pdeng.ltx.com/projects/Red_Dragon/Phase_3_-_Design/SweptSConcept.pdf
  const unsigned sweptNumSamples(128); // Complex Samples
  const unsigned sweptAdcDecimation(3);
  const unsigned sweptFpgaDecimationStage(4); // the number of stages of 2^n for fpgaDecimation of 16
  const unsigned sweptFpgaDownsample(4);
  const unsigned sweptFpgaDecimation(16);
  const unsigned sweptEffectiveDecimation(sweptAdcDecimation*sweptFpgaDownsample*sweptFpgaDecimation); // 192
  const double   sweptConverterRate(2.4576e9);
  const double   sweptEffectiveSampleRate(sweptConverterRate/sweptAdcDecimation/sweptFpgaDownsample/sweptFpgaDecimation); // 12.8MHz

  // MEMDAT limits
  const unsigned long  MEMDAT_DEPTH_HW = DIG_MEMDAT_P_ADR + 1;
  const unsigned long  MEMDAT_DEPTH_SIM = 65536;
 
  // Number of 16-bit captures sample per digitizer channel
  const unsigned long  MAX_CAPT_SAMPLES_REAL_HW   = 2*MEMDAT_DEPTH_HW;  //   2G = 0x80000000 = 2147483648
  const unsigned long  MAX_CAPT_SAMPLES_REAL_SIM  = 2*MEMDAT_DEPTH_SIM; // 128k =    0x20000 =     131072

  const unsigned long  MAX_CAPT_SAMPLES_COMPLEX_HW  = MEMDAT_DEPTH_HW;  //   1G = 0x40000000 = 1073741824
  const unsigned long  MAX_CAPT_SAMPLES_COMPLEX_SIM = MEMDAT_DEPTH_SIM; //  64k =    0x10000 =      65536

  // Limit for for ReadRaw structured variables
  const unsigned long  MAX_READ_SAMPLES = 0x7FFFFFFF; // 2GB-1 = 2147483647

  const unsigned short MIN_UTP_AVERAGES = 1;
  const unsigned short MAX_UTP_AVERAGES = 65535;
  const unsigned long  MIN_LOOP_COUNTS = 1;
  const unsigned long  MAX_LOOP_COUNTS = 65535;

  const unsigned long  DIG_CAP_DATA_MEMORY_DEPTH = 1024;

  //----------------------------------------------------------------------------
  // Default values
  const int      WDSP_DIG_TRIGGER_SYNCLINE_START_DEF(-1);

  const bool     WDSP_DIG_FIR_FILTER_DEF(false);
  const bool     WDSP_DIG_DOWNCONVERSION_STATUS_DEF(false);
  const bool     WDSP_DIG_SIM_OVERRANGE_DEF(false);
  const bool     WDSP_DIG_SYNCHRONIZE_DDC_DEF(false);
  const bool     WDSP_DIG_ENABLE_UTP_SYNC_DEF(false);

  const unsigned WDSP_DIG_DECIMATION_RATIO_DEF(WDSP_DIG_DECIMATION_RATIO_MIN);
  const unsigned WDSP_DIG_POINTS_DEF(1);
  const unsigned WDSP_DIG_UTP_AVERAGES_DEF(1);
  const unsigned WDSP_DIG_LOOP_COUNT_DEF(1);

  const double   WDSP_DIG_CONVERTER_RATE_DEF(1.9e+9);
  const double   WDSP_DIG_SAMPLE_RATE_DEF(1.9e+9);
  const double   WDSP_DIG_CARRIER_DEF(0.0);
  const double   WDSP_DIG_IF_DEF(0.0);
  const double   WDSP_DIG_TIMEOUT_DEF(1.0);
  const double   WDSP_DIG_TRIGGER_DELAY_DEF(0.0);
  const double   WDSP_DIG_FILTER_FREQUENCY_DEF(0.0);

  const char *             WDSP_DIG_TRIGGER_SYNCREF_START_DEF("");
  const CONNECT_STATE      WDSP_DIG_TRIGGER_STATUS_START_DEF(CONNECT_OFF);
  const CONNECT_STATE      WDSP_DIG_CONNECT_STATE_COAX1_DEF(CONNECT_OFF);
  const CONNECT_STATE      WDSP_DIG_TRIGGER_STATUS_ENVELOPE_DEF(CONNECT_OFF);
  
  const DSP_TRIGGER_SOURCE WDSP_DIG_TRIGGER_SOURCE_START_DEF(DSP_TRIGGER_SYNCBUS);
  const DSP_TRIGGER_EVENT  WDSP_DIG_ENVELOPE_TRIGGER_EDGE_DEF(DSP_TRIGGER_RISING);
  const double             WDSP_DIG_ENVELOPE_TRIGGER_THRESHOLD_DEF(0.0);
  const double             WDSP_DIG_ENVELOPE_TRIGGER_FILTER_DEF(0.0);
  const unsigned           WDSP_DIG_ENVELOPE_POWER_HOLD_DEF(0);
  const unsigned           WDSP_DIG_ENVELOPE_POWER_RATIO_DEF(1);
  const unsigned           WDSP_DIG_ENVELOPE_POWER_WINDOW_DEF(8);
  const bool               WDSP_DIG_ENVELOPE_POWER_SET_DEF(false);
  
  const int                WDSP_DIG_FIR_FILTER_SAMPLES(48);

  const std::vector<double> sweptSFirFilterCoefficients {
     0.006405807722893367,  0.00775736208209018,   0.008817435915362746,  0.009466847397045895,  0.009591228997591824,
     0.009087681194454592,  0.007871286411588692,  0.005881103047690821,  0.003085272495223913, -0.0005150924731186242,
    -0.004883513149751101, -0.009947444815034512, -0.01559938310770574,  -0.02169979098211759,  -0.02808175903874171,
    -0.03455721309970133,  -0.04092439234557966,  -0.04697624464732143,  -0.05250932767739915,  -0.05733276866930354,
    -0.06127682471728858,  -0.06420060021313993,  -0.06599851781700426,   0.8833947978379515,   -0.06599851781700426,
    -0.06420060021313993,  -0.06127682471728858,  -0.05733276866930354,  -0.05250932767739915,  -0.04697624464732143,
    -0.04092439234557966,  -0.03455721309970133,  -0.02808175903874171,  -0.02169979098211759,  -0.01559938310770574,
    -0.009947444815034512, -0.004883513149751101, -0.0005150924731186242, 0.003085272495223913,  0.005881103047690821,
     0.007871286411588692,  0.009087681194454592,  0.009591228997591824,  0.009466847397045895,  0.008817435915362746,
     0.00775736208209018,   0,                     0
  };

  //----------------------------------------------------------------------------
  // General purpose values
  bool isSimMode = isSim();
  bool isMod2(WDSPSupport::reference().isMod2(0)); // slot = 0 means "does any slot contain mod 2 firmware"

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

  bool EnablePatternGenerator(Core::HWContext &hwc, unsigned rate, bool utpSynchronous = false, bool pwrMeasureTest = false);  // Forward declaration
  bool SetDDSSineGenerator(Core::HWContext &hwc, bool enable, double freq = 0.0);  // Forward declaration

  bool isDMDx()
  {
    static bool isDMDxMode(false);
    static bool done(false);
    if (!done) {
      done = true;
      std::string const& tester_type(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
      if (tester_type == "PHX")
        isDMDxMode = true;
    }
    return isDMDxMode;
  }

  uint32_t isDebug()
  {
    uint32_t debug(WDSPDebugManager::reference().getVerboseLevel());
    return((0 == debug) ? (verboseLevel() >= 4) : debug);
  }

  //----------------------------------------------------------------------------
  u_int64_t GetMaxSamples(bool isComplex)
  {
    u_int64_t maxSamples(0);
                                                                                                         //         sim                       hw
    if(isComplex) maxSamples = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_CAPT_SAMPLES_COMPLEX_HW); //  64k (0x10000 =  65536) : 1G (0x40000000 = 1073741824)
    else          maxSamples = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_CAPT_SAMPLES_REAL_HW);    // 128k (0x20000 = 131072) : 2G (0x80000000 = 2147483648)
    
    return maxSamples;
  }

  //----------------------------------------------------------------------------
  double convertAdcShort2Double(short ival) 
  {
    return static_cast<double>(ival) * SEG1::SAIL::DIG_MEMDAT_VAL_LSB;
  }

  //----------------------------------------------------------------------------
  short convertDouble2AdcShort(double dval) 
  {
    return static_cast<short>(dval/SEG1::SAIL::DIG_MEMDAT_VAL_LSB);
  }

  //----------------------------------------------------------------------------
  void processEvent(UTL_DRIVER_EVENT event)
  {
    drvWdspDig->ProcessEvent(event);
  }

  //----------------------------------------------------------------------------
  void InitInstanceMap()
  {
    drvWdspDig->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP);
  }

  //----------------------------------------------------------------------------
  void InitPropertyCache()
  {
    // calls InitializeEntirePropertyCache();
    drvWdspDig->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
  }

  //----------------------------------------------------------------------------
  void InitAtEndOfTestBlock()
  {
    // calls InitializeEntirePropertyCache();
    drvWdspDig->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);
    // calls lastSelections.clear()
    drvWdspDig->ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST);
  }

  //----------------------------------------------------------------------------
  void DumpCapture(const FloatM1D &fresult1D, const char* fileName)
  {
    ofstream myFile;
    myFile.open(fileName);

    // Create csv header
    myFile << "indx";
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      myFile << ",S" << site << "_meas";
    }
    myFile << std::endl;

    // Add values
    FloatM1D val(fresult1D);  // need to do this since SetPrecision fails to compile when used on const fresult1D
    val.SetPrecision(20);
    for (int idx(0); idx < fresult1D.GetSize(1); ++idx) {
      myFile << idx << ", " << val[idx] << std::endl;
    }
    myFile.close();
  }

  //----------------------------------------------------------------------------
  void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp)
  {
    for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
      std::cout<<" "<<idx<<":"<<fresult1D[idx]<<" vs exp "<<fresult1Dexp[idx]<<std::endl;
  }

  //----------------------------------------------------------------------------
  void DumpCapture(const FloatM1D &fresult1D, const FloatM1D &fresult1Dexp, const char* fileName)
  {
    ofstream myFile;
    myFile.open(fileName);

    // Create csv header
    myFile << "indx";
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      myFile << ",S" << site << "_meas";
    }
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      myFile << ",S" << site << "_exp";
    }
    myFile << std::endl;

    // Add measured and expected values
    for (int idx(0); idx < fresult1D.GetSize(1); ++idx)
      myFile<<idx<<", "<<fresult1D[idx]<<", "<<fresult1Dexp[idx]<<std::endl;
    myFile.close();
  }

  //----------------------------------------------------------------------------
  void DumpCapture(FloatM2D &fresult2D)
  {
    fresult2D.SetPrecision(10);
    for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
      std::cout<<"P"<<pdx<<std::endl;
      for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
        std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<std::endl;
    }
  }

  //----------------------------------------------------------------------------
  void DumpCapture(FloatM2D &fresult2D, const char* fileName)
  {
    int numPins(fresult2D.GetSize(2));
    int numData(fresult2D.GetSize(1));

    ofstream myFile;
    myFile.open(fileName);
    fresult2D.SetPrecision(20);

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());

      FloatS2DRef dataS2D(fresult2D[site]);
      double *dataPtr, *dataPtrEnd;
      dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

      for (int pdx(0); pdx < numPins; ++pdx) {
        myFile <<"S"<< site << "P"<<pdx << std::endl;
        for (int idx(0); idx < numData; ++idx) {
          myFile << std::fixed << std::setprecision(20) << *dataPtr++ << std::endl;
        }
        myFile << std::endl;
      }
      myFile << std::endl;
    }
    myFile.close();
  }

  //----------------------------------------------------------------------------
  void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp)
  {
    fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
    for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
      std::cout<<"P"<<pdx<<std::endl;
      for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
        std::cout<<" "<<std::setw(4)<<std::setfill('0')<<idx<<": "<<fresult2D[pdx][idx]<<" vs exp "<<fresult2Dexp[pdx][idx]<<std::endl;
    }
  }

  //----------------------------------------------------------------------------
  void DumpCapture(FloatM2D &fresult2D, FloatM2D &fresult2Dexp, const char* fileName)
  {
    ofstream myFile;
    myFile.open(fileName);
    fresult2D.SetPrecision(10); fresult2Dexp.SetPrecision(10);
    for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
      myFile <<"P"<<pdx<<std::endl;

      // Create csv header
      myFile << "indx";
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        myFile << ",S" << site << "_meas";
      }
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        myFile << ",S" << site << "_exp";
      }
      myFile << std::endl;

      // Add measured and expected values
      for (int idx(0); idx < fresult2D.GetSize(1); ++idx)
        myFile <<std::setw(4)<<std::setfill('0')<<idx<<", "<<fresult2D[pdx][idx]<<","<<fresult2Dexp[pdx][idx]<<std::endl;
    }
    myFile.close();
  }

  //----------------------------------------------------------------------------
  typedef std::vector<double> SquareSamples;
  SquareSamples CreateSquareWave(double converterRate, unsigned size, double minAmplitude, double maxAmplitude, double freq)
  {
    SquareSamples squareSamples;
    squareSamples.resize(size);

    double converterPeriod(1.0/converterRate);
    double freqHalfPeriod(0.5/freq);
    double elapsedTime(0);
    bool isHigh(false); // square wave must start low for waveform to fit in sim memory (0x10000)
    for(unsigned idx(0); idx < size; ++idx) {
      squareSamples[idx] = isHigh ? maxAmplitude : minAmplitude;
      elapsedTime += converterPeriod;
      if(elapsedTime > freqHalfPeriod) {
        isHigh = !isHigh;
        elapsedTime -= freqHalfPeriod;
      }
    }
    return squareSamples;
  }

  //----------------------------------------------------------------------------
  class RestoreForceHwRead
  {
  public:
    RestoreForceHwRead() {}
    ~RestoreForceHwRead() { WDSP_DIG::WDSPConfigSupport::IsForceHwRead = false; }
  };

  //----------------------------------------------------------------------------
  class RestoreExtendedValidation
  {
  public:
    RestoreExtendedValidation() {mode = UTL_DRIVER_MANAGER::IsExtendedValidation(); }
    ~RestoreExtendedValidation() { setExtendedValidation(mode); }

  private:
    bool mode;
  };

  //----------------------------------------------------------------------------
  class SiteSetRestore
  {
  public:
    SiteSetRestore(Sites site)
    {
      SavedSites = ActiveSites;
      RunTime.SetActiveSites(site);
      VERBOSE_TEXT(std::cout << "SiteSetRestore " << site << std::endl);
    }

    ~SiteSetRestore()
    {
      RunTime.SetActiveSites(SavedSites);
      VERBOSE_TEXT(std::cout << "~SiteSetRestore " << SavedSites << std::endl);
    }

  private:
    Sites SavedSites;
  };

  //----------------------------------------------------------------------------
  class ExecutionTime
  {
  private:
    std::string msg;
    LTXC::Cosmos::CpuTickTime StartTime;
  public:
    ExecutionTime(std::string msg)  : msg(msg)
    {
      VERBOSE_TEXT(std::cout << "-- Entering " << msg << std::endl);
    }
    ~ExecutionTime() 
    {
      VERBOSE_TEXT(std::cout << "-- Exiting  " << msg << " elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime) << std::endl);
    }
  };

  //----------------------------------------------------------------------------
  // copied from /vobs/idrivers/dsp/apps/dsp.cpp
  //----------------------------------------------------------------------------
  bool ComputeNumPointsToRead(const UTL_DSP_WAVEFORM* waveform, const PinM& Pin,
                              const UnsignedM& Offset, const unsigned Count,
                              FloatM2D& Data, unsigned &numPointsToRead)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    // is this complex waveform?
    const UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform = dynamic_cast<const UTL_DSP_ARBITRARY_WAVEFORM*>(waveform);
    bool isComplex((arbWaveform != NULL) && (arbWaveform->IsComplex()));

    bool isFail(false);

    // number of pins
    int const numPins(1);

    // Get the buffer size
    unsigned maxBufferSize = Data.GetSize(1);

    // Get the maximum measure size from waveform by iterating through all sites and pins.
    unsigned maxMeasureSize = 0;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) 
    {
      for (int pinIndex = 0; pinIndex < numPins; ++pinIndex) 
      {
        SITE site = (*siter);

        // numPointsInWaveform is doubled if it's complex waveform
        unsigned numPointsInWaveform = (isComplex) ? (unsigned)(2*waveform->GetPoints()[site]) : (unsigned)(waveform->GetPoints()[site]);

        // Some instruments (including RF), supports LoopCount method for specifying multiple waveform acquisition
        // Some instruments (like Prism), does not support LoopCount method, 
        // instaed they support more flexible sequencer use-model on digitizer for achiving similar functionality.
        // if loopcount is more than 1, numPointsInWaveform needs to be multiply by the loopcount
        unsigned loopCount = (unsigned)(waveform->GetLoopCount()[site]);
        numPointsInWaveform = ( loopCount > 1 ) ? (numPointsInWaveform * loopCount) : numPointsInWaveform;

        // adjustedCount is set to 'Count'; if 'Count' is not specified, it's set to all available point in the waveform
        unsigned adjustedCount = (Count==0) ? numPointsInWaveform : Count;

        // number of points to read back
        numPointsToRead = adjustedCount;

        // local copy of offset
        unsigned offset = Offset[site];

        // Ensure that the offset + number of points to read is not more than number of points defined for waveform
        if (offset + adjustedCount > numPointsInWaveform)
        {
          std::ostringstream msg;
          msg << "ComputeNumPointsToRead: offset(" << offset << ") + adjustedCount(" << adjustedCount << ") > numPointsInWaveform(" << numPointsInWaveform << ")";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
          isFail = true;
          break;
        }
        else
        {
          // keep track of maximum numPointsToRead across site/pin
          if (adjustedCount > maxMeasureSize)
          {
            maxMeasureSize = adjustedCount;
          }
        }
      }
    }

    if ( maxBufferSize < maxMeasureSize )
    {
      std::ostringstream msg;
      msg << "ComputeNumPointsToRead: maxBufferSize(" << maxBufferSize << ") < maxMeasureSize(" << maxMeasureSize << ")";
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str());
      isFail = true;
    }
    CHECK(isFail == false);
    return (isFail);
  }

  //----------------------------------------------------------------------------
  // copied from UTL_RF32_PR_TIME_DOMAIN_READ::ReadRaw
  // enable_fir is not used for wdspd after reading data from capture memory.
  // For wdspd the fir coefficients are written into the ADC before the capture
  // is started.  There is no post processing of the data for fir coefficients.
  //----------------------------------------------------------------------------
   void ReadRawDataBuff(const PinM& pin, UTL_DSP_WAVEFORM* waveform, 
               const UnsignedM& offset, const unsigned size, 
			FloatM2D& data, const short pin_index, const StringS &namedBuffer,
               bool printExecutionTimes=false)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    CHECK(size <= MAX_READ_SAMPLES);

    UnsignedM1D offset_m1d(1, offset);
    UnsignedM1D size_m1d  (1, size);
    UnsignedM isCompleteM;
    const bool enable_fir=false;

    ExecutionTime *executionTime(NULL);
    if (pin_index == -1) { // 1 pin
      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(enable_fir));

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index == -1 PR_WAVEFORM_READ");
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      if(printExecutionTimes) delete executionTime; // dtor prints elapsed time

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index == -1 PR_DATABUFF_READ");
      dspPM->WriteProperty(UTL_DSP_PR_DATABUFF_READ, pin, UTL_DSP_DATABUFF_READ_STRUCT(UTL_DSP_DATABUFF_READ_TASK, namedBuffer));
      DATABUFF.Read(namedBuffer, pin, data);
      //      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
      isCompleteM = DATABUFF.WaitForData(namedBuffer, pin, 100e-3); // timed capture thus no VERBOSE
      if(printExecutionTimes) delete executionTime;
    }
    else { // multiple pins

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index != -1 readRawTempData.Resize");
      readRawTempData.Resize(1, size);
      if(printExecutionTimes) delete executionTime;

      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, readRawTempData, DSP_DATA_TYPE_ALL, enable_fir);

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index != -1 PR_WAVEFORM_READ");
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      if(printExecutionTimes) delete executionTime;

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index != -1 PR_DATABUFF_READ");
      dspPM->WriteProperty(UTL_DSP_PR_DATABUFF_READ, pin, UTL_DSP_DATABUFF_READ_STRUCT(UTL_DSP_DATABUFF_READ_TASK, namedBuffer));
      isCompleteM = DATABUFF.WaitForData(namedBuffer, pin, 100e-3); // timed capture thus no VERBOSE
      DATABUFF.Read(namedBuffer, pin, data);
      //      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, readRawTempData, UTL_VOID);
      if(printExecutionTimes) delete executionTime;

#if 0
      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRawDataBuff pin_index != -1 data.SetValue");

      for (SiteIter sItr(LoadedSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          
          double* srcPtr, *srcEndPtr;
          FloatS2DRef srcTmpRref = readRawTempData[site];
          srcTmpRref.GetPointers(srcPtr, srcEndPtr);
          
          double* destPtr, *destEndPtr;
          FloatS2DRef destTmpRref = data[site];
          destTmpRref.GetPointers(destPtr, destEndPtr);

          if ((srcPtr != NULL) && (destPtr != NULL)) {
              destPtr += (pin_index * size);
              for (int index(0); index < size; ++index) {
                  *destPtr++ = *srcPtr++;
              }
          }
      }
#endif
      //      data.SetValue(pin_index, readRawTempData[0]); // copy into user space
      if(printExecutionTimes) delete executionTime;
    }
  }

   void ReadRaw(const PinM& pin, UTL_DSP_WAVEFORM* waveform, 
               const UnsignedM& offset, const unsigned size, 
               FloatM2D& data, const short pin_index,
               bool printExecutionTimes=false)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    CHECK(size <= MAX_READ_SAMPLES);

    UnsignedM1D offset_m1d(1, offset);
    UnsignedM1D size_m1d  (1, size);
    const bool enable_fir=false;

    ExecutionTime *executionTime(NULL);
    if (pin_index == -1) { // 1 pin
      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(enable_fir));

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index == -1 PR_WAVEFORM_READ");
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      if(printExecutionTimes) delete executionTime; // dtor prints elapsed time

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index == -1 PR_WAVEFORM_DATA");
      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
      if(printExecutionTimes) delete executionTime;
    }
    else { // multiple pins

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index != -1 readRawTempData.Resize");
      readRawTempData.Resize(1, size);
      if(printExecutionTimes) delete executionTime;

      UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, readRawTempData, DSP_DATA_TYPE_ALL, enable_fir);

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index != -1 PR_WAVEFORM_READ");
      dspPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
      if(printExecutionTimes) delete executionTime;

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index != -1 PR_WAVEFORM_DATA");
      dspPM->ReadProperty (UTL_DSP_PR_WAVEFORM_DATA, pin, readRawTempData, UTL_VOID);
      if(printExecutionTimes) delete executionTime;

      if(printExecutionTimes) executionTime = new ExecutionTime("ReadRaw pin_index != -1 data.SetValue");

      for (SiteIter sItr(LoadedSites.Begin()); !sItr.End(); ++sItr) {
          SITE site(sItr.GetValue());
          
          double* srcPtr, *srcEndPtr;
          FloatS2DRef srcTmpRref = readRawTempData[site];
          srcTmpRref.GetPointers(srcPtr, srcEndPtr);
          
          double* destPtr, *destEndPtr;
          FloatS2DRef destTmpRref = data[site];
          destTmpRref.GetPointers(destPtr, destEndPtr);

          if ((srcPtr != NULL) && (destPtr != NULL)) {
              destPtr += (pin_index * size);
              for (int index(0); index < size; ++index) {
                  *destPtr++ = *srcPtr++;
              }
          }
      }

      //      data.SetValue(pin_index, readRawTempData[0]); // copy into user space
      if(printExecutionTimes) delete executionTime;
    }
  }

  //-------------------------------------------------------------------------------
  // The firmware loads the samples on mod 32/16 (real/complex) boundaries for UTPs and loops > 1
  // so the DMA reads need to be on a mod 32/16 boundary for each loop.
  // The captureSize is not necessarily mod 32/16 so we need to get a mod padded value.
  u_int64_t GetModPaddedValue(bool ddc, u_int64_t captureSize)
  {
    u_int64_t ret(captureSize);
    if(ddc) {
      if(captureSize & 0x0f)
        ret = (captureSize & ~0x0f) + 0x10; // complex mod 16
    }
    else {
      if(captureSize & 0x1f)
        ret = (captureSize & ~0x1f) + 0x20; // real mod 32
    }
    return ret;
  }

  //----------------------------------------------------------------------------
  class LoadCaptureMemoryBase
  {
  public:

    PinML loadedPinML;
    const int numPins;

  protected:

    const double lsb, validMin, validMax;

    LoadCaptureMemoryBase() : 
      loadedPinML("Dig"), // AKA allDigPins
      numPins(loadedPinML.GetNumPins()),
      lsb(SEG1::SAIL::DIG_MEMDAT_VAL_LSB),
      validMin((short)0x8000*lsb),
      validMax((short)0x7FFF*lsb)
    {}
  };

  //----------------------------------------------------------------------------
  class LoadCaptureMemory : public LoadCaptureMemoryBase
  {
  public:

    unsigned loadedSize;
    FloatM2D dataM2DLoaded;

    LoadCaptureMemory(unsigned loadedSize=2048, unsigned offset=0, bool syncAllSites=false, 
                      double evenChanOffset=0.0, double oddChanOffset=0.0, unsigned decimation=1) : 
      LoadCaptureMemoryBase(), loadedSize(loadedSize)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      std::ostringstream msg;
      msg << "LoadCaptureMemory"
          << " loadedPinML " << loadedPinML 
          << " loadedSize " << loadedSize 
          << " offset " << offset;

      ExecutionTime executionTime(msg.str());

      dataM2DLoaded.Resize(numPins, loadedSize);
      dataM2DLoaded.SetPrecision(10);

      unsigned memdat_p(offset >> 1);
      VERBOSE_CHECK((memdat_p & 0xF) == 0);
      if(memdat_p & 0xf)
        return;

      // allDigPins = 
      // Dig = 
      // Dig_Odd+Dig_Even = 
      // Dig_OddA+Dig_OddB+Dig_EvenA+Dig_EvenB =
      //
      // wdsp
      // pin  name               SITE_1          SITE_2          SITE_3          SITE_4 comment
      // ---- ---------- --------------  --------------  --------------  -------------- -------------------------
      // P0   Dig_OddA;  @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
      // P1   Dig_OddB;  @Slot0.DIG_1_B; @Slot0.DIG_3_B; @Slot1.DIG_1_B; @Slot1.DIG_3_B; data is same as Dig_OddA
      // P2   Dig_EvenA; @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
      // P3   Dig_EvenB; @Slot0.DIG_2_B; @Slot0.DIG_4_B; @Slot1.DIG_2_B; @Slot1.DIG_4_B; data is same as Dig_EvenA

      Cosmos::ArrayOfInt rawData(1+loadedSize/2); // add 1 for odd size
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML ipins(UTL_GetInternalPinML(loadedPinML));

      // load sequence to MEMDAT
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        short dataRaw(0), step(0);
        if(!syncAllSites) {
          switch (site) {
          case SITE_1 : dataRaw =  312; step = -97*decimation; break;
          case SITE_2 : dataRaw = -495; step = -11*decimation; break;
          case SITE_3 : dataRaw =    8; step =  24*decimation; break; // will hit 0x8000 exactly at idx 1365 for pdx 0
          case SITE_4 : dataRaw =    7; step =  21*decimation; break; // will hit 0x7FFF exactly at idx 1560 for pdx 0
          default: VERBOSE_CHECK(false);
          }
        }
        else {
          dataRaw = 0x8000; step = 4*decimation; // start at -1, step size is to get 1 ramp period per 16k samples with decimation = 1
        }
        // Adjust dataRaw as if offset samples have already occurred
        dataRaw += offset*step;

        FloatS2DRef dataS2D(dataM2DLoaded[site]);
        double *dataPtr, *dataPtrEnd;
        dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]
        if(dataPtr == NULL) {
          VERBOSE_CHECK(dataPtr != NULL);
          return;
        }
        for (int pdx(0), ptrInc(0); pdx < numPins; pdx += 2, ++ptrInc) { // Dig_A and Dig_B get the same value
          utl_PinSRec const &pinSrec(ipins.GetFilteredPinRec(sItr.GetValue(), pdx));
          dataPtr += (ptrInc * loadedSize);
          double dataConvertedMin(DBL_MAX), dataConvertedMax(-DBL_MAX);

          if(pdx == 0)
            dataRaw += (ceil(oddChanOffset*step));
          else
            dataRaw += (ceil(evenChanOffset*step));

          // This loop relies on the pin order of allDigPins
          for (unsigned idx(0); idx < loadedSize; ++idx, dataRaw += step) {
            double dataConverted(convertAdcShort2Double(dataRaw));

            if((idx & 1) == 0)
              rawData[idx/2]  = dataRaw & 0xFFFF;
            else
              rawData[idx/2] |= dataRaw << 16;

            *(dataPtr             ) = dataConverted; // Dig_A
            *(dataPtr + loadedSize) = dataConverted; // Dig_B
            dataPtr++;
            dataConvertedMin = (dataConverted < dataConvertedMin ? dataConverted : dataConvertedMin);
            dataConvertedMax = (dataConverted > dataConvertedMax ? dataConverted : dataConvertedMax);
          }

          VERBOSE_CHECK((validMin <= dataConvertedMin) && (validMin <= dataConvertedMax) && 
                (validMax >= dataConvertedMin) && (validMax >= dataConvertedMax));

          reg.setResource(pinSrec.GetTesterBusResourceItem());
          reg.write   (DIG_MEMDAT_P, memdat_p /* memAddr */);
          reg.dmaWrite(DIG_MEMDAT, rawData);
        }
      }

      #ifdef DEBUG_LOAD_CAPTURE_MEMORY_DUMP_CAPTURE
      DumpCapture(dataM2DLoaded);
      #endif
    }
  };

  //----------------------------------------------------------------------------
  class LoadCaptureMemoryComplex : public LoadCaptureMemoryBase
  {
  public:

    unsigned loadedSize;
    FloatM2D dataM2DLoaded;
    FloatM1D freqM1D, scaleM1D;

    LoadCaptureMemoryComplex(unsigned loadedSize, unsigned decimation, double converterRate, 
                             FloatM1D freqM1D, FloatM1D scaleM1D, bool posFreq=true,
                             double evenChannelPhaseAngleRad=0.0) : 
      LoadCaptureMemoryBase(), loadedSize(loadedSize), freqM1D(freqM1D), scaleM1D(scaleM1D)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
      
      unsigned M2DLoadedSize( loadedSize*2); // 2x because I data is even index and Q data is odd index
      dataM2DLoaded.Resize(numPins, M2DLoadedSize);
      dataM2DLoaded.SetPrecision(10);

      unsigned memdat_p(0);;

      std::ostringstream msg;
      msg << "LoadCaptureMemoryComplex"
          << " loadedPinML " << loadedPinML 
          << " loadedSize " << loadedSize 
          << " freqM1D " << freqM1D
          << " scaleM1D " << scaleM1D
          << " posFreq " << (posFreq ? "true" : "false");

      ExecutionTime executionTime(msg.str());

      // allDigPins = 
      // Dig = 
      // Dig_Odd+Dig_Even = 
      // Dig_OddA+Dig_OddB+Dig_EvenA+Dig_EvenB =
      //
      // wdsp
      // pin  name               SITE_1          SITE_2          SITE_3          SITE_4 comment
      // ---- ---------- --------------  --------------  --------------  -------------- -------------------------
      // P0   Dig_OddA;  @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
      // P1   Dig_OddB;  @Slot0.DIG_1_B; @Slot0.DIG_3_B; @Slot1.DIG_1_B; @Slot1.DIG_3_B; data is same as Dig_OddA
      // P2   Dig_EvenA; @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
      // P3   Dig_EvenB; @Slot0.DIG_2_B; @Slot0.DIG_4_B; @Slot1.DIG_2_B; @Slot1.DIG_4_B; data is same as Dig_EvenA

      Cosmos::ArrayOfInt rawData(loadedSize);
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML ipins(UTL_GetInternalPinML(loadedPinML));

      // load sequence to MEMDAT
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        FloatS2DRef dataS2D(dataM2DLoaded[site]);
        double *dataPtr, *dataPtrEnd;
        dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]
        if(dataPtr == NULL) {
          VERBOSE_CHECK(dataPtr != NULL);
          return;
        }
        for (int pdx(0), ptrInc(0); pdx < numPins; pdx += 2, ++ptrInc) { // Dig_A and Dig_B get the same value

          double freq (freqM1D [site][pdx]);
          double scale(scaleM1D[site][pdx]);
          double peakAmplitude(scale*validMax);

          double sinPhaseAngle(0);
          if(pdx == 2) 
            sinPhaseAngle += evenChannelPhaseAngleRad;
          double phaseOffset(evenChannelPhaseAngleRad != 0.0 ? M_PI/2.0 : (posFreq ? -M_PI/2.0 : M_PI/2.0));
          double cosPhaseAngle(sinPhaseAngle+phaseOffset);

          FloatS1D sinArray = MATH.SineFrequency(FloatS(converterRate/decimation), UnsignedS(loadedSize), FloatS(peakAmplitude), FloatS(freq), FloatS(sinPhaseAngle));
          FloatS1D cosArray = MATH.SineFrequency(FloatS(converterRate/decimation), UnsignedS(loadedSize), FloatS(peakAmplitude), FloatS(freq), FloatS(cosPhaseAngle));

          double *sinePtr, *sinePtrEnd, *cosPtr, *cosPtrEnd = NULL;
          sinArray.GetPointers(sinePtr, sinePtrEnd);
          cosArray.GetPointers(cosPtr, cosPtrEnd);

          utl_PinSRec const &pinSrec(ipins.GetFilteredPinRec(sItr.GetValue(), pdx));
          dataPtr += (ptrInc * M2DLoadedSize);

          // This loop relies on the pin order of allDigPins
          unsigned rawDataIdx(0);
          for (unsigned idx(0); idx < loadedSize; ++idx) {
            double data(0.0);
            short  dataConverted(0);

            {
              data = sinePtr[idx];
              dataConverted  = convertDouble2AdcShort(data); // will round down
              rawData[rawDataIdx] = dataConverted & 0xFFFF;
              data = convertAdcShort2Double(dataConverted); // get rounded down value
              *(dataPtr                ) = data; // Dig_A
              *(dataPtr + M2DLoadedSize) = data; // Dig_B
              dataPtr++;
            }
            {
              data = cosPtr[idx];
              dataConverted  = convertDouble2AdcShort(data);
              rawData[rawDataIdx] |= dataConverted << 16;
              data = convertAdcShort2Double(dataConverted);
              ++rawDataIdx;      
              *(dataPtr                ) = data; // Dig_A
              *(dataPtr + M2DLoadedSize) = data; // Dig_B
              dataPtr++;
            }
          }

          reg.setResource(pinSrec.GetTesterBusResourceItem());
          reg.write   (DIG_MEMDAT_P, memdat_p /* memAddr */);
          reg.dmaWrite(DIG_MEMDAT, rawData);
        }
      }

      #ifdef DEBUG_LOAD_CAPTURE_MEMORY_DUMP_CAPTURE
      DumpCapture(dataM2DLoaded, "/tmp/LoadCaptureMemoryComplex.csv");
      #endif
    }
  };

  //----------------------------------------------------------------------------
  class LoadCaptureMemorySquare : public LoadCaptureMemoryBase
  {
  public:

    unsigned loadedSize;
    FloatM2D dataM2DLoaded;
    FloatM1D freqM1D, scaleM1D;

    LoadCaptureMemorySquare(unsigned loadedSize, unsigned decimation, double converterRate, FloatM1D freqM1D, FloatM1D scaleM1D, bool invertTestClk100MHz = false) : 
      LoadCaptureMemoryBase(), loadedSize(loadedSize), freqM1D(freqM1D), scaleM1D(scaleM1D)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      dataM2DLoaded.Resize(numPins, loadedSize);
      dataM2DLoaded.SetPrecision(10);

      unsigned memdat_p(0);;

      std::ostringstream msg;
      msg << "LoadCaptureMemorySquare"
          << " loadedPinML " << loadedPinML 
          << " loadedSize " << loadedSize 
          << " freqM1D " << freqM1D
          << " scaleM1D " << scaleM1D;

      ExecutionTime executionTime(msg.str());

      // allDigPins = 
      // Dig = 
      // Dig_Odd+Dig_Even = 
      // Dig_OddA+Dig_OddB+Dig_EvenA+Dig_EvenB =
      //
      // wdsp
      // pin  name               SITE_1          SITE_2          SITE_3          SITE_4 comment
      // ---- ---------- --------------  --------------  --------------  -------------- -------------------------
      // P0   Dig_OddA;  @Slot0.DIG_1_A; @Slot0.DIG_3_A; @Slot1.DIG_1_A; @Slot1.DIG_3_A;
      // P1   Dig_OddB;  @Slot0.DIG_1_B; @Slot0.DIG_3_B; @Slot1.DIG_1_B; @Slot1.DIG_3_B; data is same as Dig_OddA
      // P2   Dig_EvenA; @Slot0.DIG_2_A; @Slot0.DIG_4_A; @Slot1.DIG_2_A; @Slot1.DIG_4_A;
      // P3   Dig_EvenB; @Slot0.DIG_2_B; @Slot0.DIG_4_B; @Slot1.DIG_2_B; @Slot1.DIG_4_B; data is same as Dig_EvenA

      Cosmos::ArrayOfInt rawData(1+loadedSize/2); // add 1 for odd size
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML ipins(UTL_GetInternalPinML(loadedPinML));

      // load sequence to MEMDAT
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        FloatS2DRef dataS2D(dataM2DLoaded[site]);
        double *dataPtr, *dataPtrEnd;
        dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]
        if(dataPtr == NULL) {
          VERBOSE_CHECK(dataPtr != NULL);
          return;
        }

        for (int pdx(0), ptrInc(0); pdx < numPins; pdx += 2, ++ptrInc) { // Dig_A and Dig_B get the same value

          // The square wave starts high for half a cycle and then goes low for the other half
          double scale(scaleM1D[site][pdx]);
          double minAmplitude(scale*validMin);
          double maxAmplitude(scale*validMax);
          double freq (freqM1D [site][pdx]);

          SquareSamples squareSamples = CreateSquareWave(converterRate, loadedSize*decimation, minAmplitude, maxAmplitude, freq);

          utl_PinSRec const &pinSrec(ipins.GetFilteredPinRec(sItr.GetValue(), pdx));
          int channel(pinSrec.GetBoardChannel());
          dataPtr += (ptrInc * loadedSize);

          // This loop relies on the pin order of allDigPins
          int tempRawData(0);
          unsigned rawDataIdx(0);
          unsigned count(0);
          for (unsigned idx(0); idx < loadedSize*decimation; ++idx) {

            if((idx % decimation) == 0) {
              double data = squareSamples[idx];
              short  dataConverted(0);

              if((count & 1) == 0) {
                dataConverted  = convertDouble2AdcShort(data); // will round down
                tempRawData = dataConverted & 0xFFFF;
                data = convertAdcShort2Double(dataConverted); // get rounded down value
              }
              else {
                dataConverted  = convertDouble2AdcShort(data); // will round down
                tempRawData |= dataConverted << 16;
                data = convertAdcShort2Double(dataConverted); // get rounded down value
             
                // The testClk 100Mhz is flipped for Ch2 vs Ch1
                // if coming from the test clock Ch2 and Ch4 need inverted data put into capture memory
                if (invertTestClk100MHz && ((channel & 1) == 0)) {
                  rawData[rawDataIdx] = ~tempRawData;
                }
                else {
                  rawData[rawDataIdx] = tempRawData;
                }
                tempRawData = 0;
                ++rawDataIdx;
              }
              *(dataPtr             ) = data; // Dig_A
              *(dataPtr + loadedSize) = data; // Dig_B
              dataPtr++;
              ++count;
            }
          }

          reg.setResource(pinSrec.GetTesterBusResourceItem());
          reg.write   (DIG_MEMDAT_P, memdat_p /* memAddr */);
          reg.dmaWrite(DIG_MEMDAT, rawData);
        }
      }

      #ifdef DEBUG_LOAD_CAPTURE_MEMORY_DUMP_CAPTURE
      DumpCapture(dataM2DLoaded);
      #endif
    }
  };

  //----------------------------------------------------------------------------
  struct LoadCapMemArbData
  {
    double vi;
    double vq;
    u_int64_t numSamples;
    double iStep;
    double qStep;
    int holdCount;

    LoadCapMemArbData() :
      vi(0), vq(0), numSamples(0), iStep(0), qStep(0), holdCount(1) {}

    LoadCapMemArbData(double vi, double vq, int numSamples) :
      vi(vi), vq(vq), numSamples(numSamples), iStep(0), qStep(0), holdCount(1) {}

    LoadCapMemArbData(double vi, double vq, int numSamples, double iStep, double qStep, int holdCount) :
      vi(vi), vq(vq), numSamples(numSamples), iStep(iStep), qStep(qStep), holdCount(holdCount) {}
  };

  //----------------------------------------------------------------------------
  class LoadCaptureMemoryArbitrary : public LoadCaptureMemoryBase
  {
  private:
    u_int64_t loadedSize;
    FloatM2D dataM2DLoaded;
    bool isError;

  public:
    LoadCaptureMemoryArbitrary(const PinML &pinML, const std::vector<LoadCapMemArbData> &data, const bool isComplex, const bool isNegativeTest =  false) : 
      LoadCaptureMemoryBase(), loadedSize(0), isError(false)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      // constants
      int numPins(pinML.GetNumPins());
      unsigned memdat_p(0);
      
      // calculate number of samples given
      for (auto vec : data) {
        loadedSize += GetModPaddedValue(isComplex, vec.numSamples); // must align on mod 16/32 loop start address for mod 2 firmware
      }
      // check that loadedSize is within limits
      u_int64_t maxSamplesSize(0);                                                                             //         sim                       hw
      if(isComplex) maxSamplesSize = (isSimMode ? MAX_CAPT_SAMPLES_COMPLEX_SIM : MAX_CAPT_SAMPLES_COMPLEX_HW); //  64k (0x10000 =  65536) : 1G (0x40000000 = 1073741824)
      else          maxSamplesSize = (isSimMode ? MAX_CAPT_SAMPLES_REAL_SIM    : MAX_CAPT_SAMPLES_REAL_HW);    // 128k (0x20000 = 131072) : 2G (0x80000000 = 2147483648)

      if (0 == loadedSize) {
        if (!isNegativeTest) {
          VERBOSE_CHECK(loadedSize != 0);
        }
        isError = true;
        std::cout << "loadedSize = 0" << std::endl;
        return;
      }

      if (loadedSize > maxSamplesSize) {
        if (!isNegativeTest) {
          VERBOSE_CHECK(loadedSize <= maxSamplesSize);
        }
        isError = true;
        std::cout << "loadedSize:" << loadedSize << " maxSamplesSize:" << maxSamplesSize << std::endl;
        return;
      }

      u_int64_t M2DLoadedSize(loadedSize * (isComplex ? 2 : 1)); // 2x because I data is even index and Q data is odd index

      if (M2DLoadedSize > MAX_READ_SAMPLES) { // 2GB - 1
        if (!isNegativeTest) {
          VERBOSE_CHECK(M2DLoadedSize <= MAX_READ_SAMPLES);
        }
        isError = true;
        std::cout << "M2DLoadedSize:" << M2DLoadedSize << " MAX_READ_SAMPLES:" << MAX_READ_SAMPLES << std::endl;
        return;
      }

      u_int64_t realOddCorrection(((!isComplex) && (loadedSize & 1)) ? 1 : 0); // For real 2 vectors per memory location plus 1 for odd size
      u_int64_t rawDataSize((loadedSize / (isComplex ? 1 : 2)) + realOddCorrection);

      std::ostringstream msg;
      msg << "LoadCaptureMemoryArbitrary"
          << " pinML " << pinML 
          << " loadedSize " << loadedSize
          << " M2DLoadedSize " << M2DLoadedSize
          << " rawDataSize " << rawDataSize;
      ExecutionTime executionTime(msg.str());

      dataM2DLoaded.Resize(numPins, M2DLoadedSize); // Do this after declaring ExecutionTime

      Cosmos::ArrayOfInt rawData(rawDataSize); 
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML ipins(UTL_GetInternalPinML(pinML));

      // load sequence to MEMDAT
      for (utl_IPinMLIter pItr(ipins.Begin()); !pItr.End(); ++pItr) {
        SITE site((*pItr).GetSite());
        int pin_index((*pItr).GetPinIndex());
        FloatS2DRef dataS2D(dataM2DLoaded[site]);
        double *dataPtr, *dataPtrEnd;
        dataS2D.GetPointers(dataPtr, dataPtrEnd); 
        if(dataPtr == NULL) {
          VERBOSE_CHECK(dataPtr != NULL);
          return;
        }

        #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
        int memDatIdx(0);
        int sampleOffset(0);
        #endif

        utl_PinSRec const &pinSRec(*pItr);
        dataPtr += (pin_index * M2DLoadedSize);

        // stuff rawData and M2D with vector data.
        unsigned rawdataIdx(0);
        for (auto vec : data) {        
          double vi(vec.vi);
          double vq(vec.vq);
          double iStep(vec.iStep);
          double qStep(vec.qStep);
          u_int64_t numSamples(vec.numSamples);
          u_int64_t paddedSamples(GetModPaddedValue(isComplex, numSamples)); // must align on mod 16/32 loop start address for mod 2 firmware
          int holdCount(vec.holdCount);
         
          // error check holdCount needs to be at least 1
          if (holdCount <= 0) {
            if (!isNegativeTest) {
              VERBOSE_CHECK(holdCount > 0);
            }
            isError = true;
            std::cout << "holdCount:" << holdCount << " needs to be greater than 0" << std::endl;
            return;
          }

          // error checking that vi and vq are within min/max values.
          if (isComplex) {
            if ((validMin > vi) || (validMax < vi)) {
              if (!isNegativeTest) {
                VERBOSE_CHECK((validMin <= vi) && (validMax >= vi));
              }
              isError = true;
              std::cout << "validMin:" << validMin << " vi:" << vi << " validMax:" << validMax << std::endl;
              return;
            }
            if ((validMin > vq) || (validMax < vq)) {
              if (!isNegativeTest) {
                VERBOSE_CHECK((validMin <= vq) && (validMax >= vq));
              }
              isError = true;
              std::cout << "validMin:" << validMin << " vq:" << vq << " validMax:" << validMax << std::endl;
              return;
            }
          }
          else {
            // only look at vi (vq is for complex)
            if ((validMin > vi) || (validMax < vi)) {
              if (!isNegativeTest) {
                VERBOSE_CHECK((validMin <= vi) && (validMax >= vi));
              }
              isError = true;
              std::cout << "validMin:" << validMin << " vi:" << vi << " validMax:" << validMax << std::endl;
              return;
            }
          }

          // If iStep or qStep are non-zero values then need to use the step values
          // to generate a ramp with numSamples starting at vi or vq value.
          double wrapRampValI(0.0);
          double wrapRampValQ(0.0);
          if (iStep > 0) {
            wrapRampValI = validMax - validMin;
          }
          else if (iStep < 0) {
            wrapRampValI = validMin - validMax;
          }
          if (qStep > 0) {
            wrapRampValQ = validMax - validMin;
          }
          else if (qStep < 0) {
            wrapRampValQ = validMin - validMax;
          }

          double tempI(vi); 
          double tempQ(vq);
          double offsetI(0);
          double offsetQ(0);
          for (unsigned idx(0); idx < paddedSamples; ++idx)
          {
            if(idx < numSamples) 
            {
            // Calculate voltage based on starting val and step and holdCount
            // Keep the same voltage for holdCount 
            if ((idx % holdCount) == 0) {
              tempI = (vi + (idx * iStep) - offsetI);
              tempQ = (vq + (idx * qStep) - offsetQ);
            }

            if (isComplex) {

              // if iStep is non-zero then create a ramp that wraps.
              if (iStep > 0) { // positive ramp
                if (tempI > validMax) { // repeat ramp from min value if reached max value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              else if (iStep < 0) { // negative ramp
                if (tempI < validMin) { // repeat ramp from max value if reached min value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                 }
              }

              // if qStep is non-zero then create a ramp that wraps.
              if (qStep > 0) { // positive ramp
                if (tempQ > validMax) { // repeat ramp from min value if reached max value
                  tempQ -= wrapRampValQ;
                  offsetQ += wrapRampValQ;
                }
              }
              else if (qStep < 0) { // negative ramp
                if (tempQ < validMin) { // repeat ramp from max value if reached min value
                  tempQ -= wrapRampValQ;
                  offsetQ += wrapRampValQ;
                }
              }

              short convertedI = convertDouble2AdcShort(tempI);
              short convertedQ = convertDouble2AdcShort(tempQ);

              rawData[rawdataIdx] = ((convertedQ << 16) | (convertedI & 0xFFFF));
              *dataPtr = convertAdcShort2Double(convertedI);
              ++dataPtr;
              *dataPtr = convertAdcShort2Double(convertedQ);

              #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
              std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                        << " sampleOffset " << sampleOffset++
                        << " rawi 0x" << std::hex << std::setw(4)<<std::setfill('0') << (convertedI)  << std::dec
                        << " vi " << convertAdcShort2Double(convertedI)
                        << " rawq 0x" << std::hex << std::setw(4)<<std::setfill('0') << (convertedQ)  << std::dec
                        << " vq " << convertAdcShort2Double(convertedQ)
                        << std::endl;
              #endif
            }
            else { // real

              // if iStep is non-zero then create a ramp that wraps.
              if (iStep > 0) { // positive ramp
                if (tempI > validMax) { // repeat ramp from min value if reached max value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              else if (iStep < 0) { // negative ramp
                if (tempI < validMin) { // repeat ramp from max value if reached min value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }

              short convertedI = convertDouble2AdcShort(tempI);

              if((rawdataIdx & 1) == 0) {
                rawData[rawdataIdx/2]  = convertedI & 0xFFFF;
                #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
                std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                          << " sampleOffset " << sampleOffset++
                          << " raw 0x" << std::hex << std::setw(4)<<std::setfill('0') << convertedI  << std::dec
                          << " v " << convertAdcShort2Double(convertedI)
                          << std::endl;
                #endif
              }
              else {
                rawData[rawdataIdx/2] |= convertedI << 16;
                #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
                std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                          << " sampleOffset " << sampleOffset++
                          << " raw 0x" << std::hex << std::setw(4)<<std::setfill('0') << convertedI  << std::dec
                          << " v " << convertAdcShort2Double(convertedI)
                          << std::endl;
                #endif
              }
              *dataPtr = convertAdcShort2Double(convertedI);
            }
            }
            else // Unused 32-bit locations at the last modulo-16 address are cleared to 0.
            {
              if (isComplex) {
                short convertedI = 0;
                short convertedQ = 0;

                rawData[rawdataIdx] = ((convertedQ << 16) | (convertedI & 0xFFFF));
                *dataPtr = convertAdcShort2Double(convertedI);
                ++dataPtr;
                *dataPtr = convertAdcShort2Double(convertedQ);

                #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
                std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                          << " sampleOffset NA"
                          << " rawi 0x" << std::hex << std::setw(4)<<std::setfill('0') << (convertedI)  << std::dec
                          << " vi " << convertAdcShort2Double(convertedI)
                          << " rawq 0x" << std::hex << std::setw(4)<<std::setfill('0') << (convertedQ)  << std::dec
                          << " vq " << convertAdcShort2Double(convertedQ)
                          << std::endl;
                #endif
              }
              else {
                short convertedI = 0;

                if((rawdataIdx & 1) == 0) {
                  rawData[rawdataIdx/2]  = convertedI & 0xFFFF;
                  #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
                  std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                            << " sampleOffset NA"
                            << " raw 0x" << std::hex << std::setw(4)<<std::setfill('0') << convertedI  << std::dec
                            << " v " << convertAdcShort2Double(convertedI)
                            << std::endl;
                  #endif
                }
                else {
                  rawData[rawdataIdx/2] |= convertedI << 16;
                  #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
                  std::cout << "LCMA memDatIdx " << (memDatIdx++) << " idx " << idx
                            << " sampleOffset NA" 
                            << " raw 0x" << std::hex << std::setw(4)<<std::setfill('0') << convertedI  << std::dec
                            << " v " << convertAdcShort2Double(convertedI)
                            << std::endl;
                  #endif
                }
                *dataPtr = convertAdcShort2Double(convertedI);
              }
            }
            ++rawdataIdx;
            ++dataPtr;
          }
        }
        reg.setResource(pinSRec.GetTesterBusResourceItem());
        reg.write   (DIG_MEMDAT_P, memdat_p /* memAddr */);
        reg.dmaWrite(DIG_MEMDAT, rawData);
      }

      #ifdef DEBUG_LOAD_CAPTURE_MEMORY_DUMP_CAPTURE
      std::ostringstream filename;
      filename << "/tmp/LoadCaptureMemoryArbitrary_" 
               << "isComplex_" << isComplex << "_"
               << CpuTickTime::readCpuClockCount()
               << ".csv";      
      std::cout << "Dumping " << filename.str() << std::endl;
      DumpCapture(dataM2DLoaded, filename.str().c_str());
      #endif
    }

    //----------------------------------------------------------------------------
    u_int64_t GetLoadedSize()
    {
      return loadedSize;
    }

    //----------------------------------------------------------------------------
    FloatM2D &GetDataM2DLoaded()
    {
      return dataM2DLoaded;
    }

    //----------------------------------------------------------------------------
    bool IsError()
    {
      return isError;
    }
  };

  //----------------------------------------------------------------------------
  // helper function to find min patgen memory size to satisfy loading
  // numSamples with loadModulo.  used in both LoadPatgen and readPatgen
  // so made it a standalone function.
  //----------------------------------------------------------------------------
  unsigned FindModuloSamples(unsigned numSamples, unsigned loadModulo, unsigned moduloDivisor)
  {
    unsigned totalSamples(numSamples * loadModulo);
    unsigned tempTotalSamples(totalSamples);
    while (((tempTotalSamples % loadModulo) == 0) && ((tempTotalSamples % numSamples) == 0))  {
      // is divisible so divide and try again.
      totalSamples = tempTotalSamples;
      tempTotalSamples /= moduloDivisor;
    }
    return totalSamples;
  }

  //----------------------------------------------------------------------------
  // helper class to load patgen memory for envelope power measurement tests
  //----------------------------------------------------------------------------
  class LoadPatgenMemory
  {
  public:

    LoadPatgenMemory(const PinML &pinML, FloatM2D &dataM2D, UnsignedM1D &adcDecimationM1D, bool isComplex) :
      lsb(SEG1::SAIL::DIG_MEMDAT_VAL_LSB), loadModulo(8), moduloDivisor(2), maxSamples(SEG1::SAIL::SAIL_PATGEN_P_ADR + 1)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros
      
      int numPins(pinML.GetNumPins());
      utl_IPinML ipins(UTL_GetInternalPinML(pinML));

      // Determine how to load SAIL_PATGEN memory.
      // Iterate by site first to get FloatS2DRef pointers,
      for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
        SITE site(sItr.GetValue());
        FloatS2DRef dataS2D(dataM2D[site]);
        double *dataPtr, *dataPtrEnd;
        dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]
        if(dataPtr == NULL) {
          VERBOSE_CHECK(dataPtr != NULL);
          return;
        }
        for (int pdx(0), ptrInc(0); pdx < numPins; ++pdx, ++ptrInc) { 
          unsigned decimation(adcDecimationM1D[site][pdx]);
          unsigned numSamples(dataM2D.GetSize(1));
          totalModuloSamples = FindModuloSamples(numSamples, loadModulo, moduloDivisor);
          utl_PinSRec const &pinSrec(ipins.GetFilteredPinRec(site, pdx));
          dataPtr += (ptrInc * numSamples);

          switch (decimation) {
          case 1:
            // No such thing as complex with decimation 1.
            if (isComplex == false) {
              // Mod 8 samples
              // See sailboat spec from 12-Nov-2019 Rev 0.64 Figure 60 - Real-Only Sample Organization for ADC Decimation of 1

              unsigned startMemLocToSkip(totalModuloSamples);
              unsigned numMemLocToSkip(0);          
              LoadPatgenMemoryReal(pinSrec,numSamples, startMemLocToSkip, numMemLocToSkip, dataPtr);
            }
            break;
          case 2:
          case 3:
          case 4:
            if (isComplex) {
              // Mod 8 samples
              // See sailboat spec from 12-Nov-2019 Rev 0.64 Figure 64 - Complex Sample Organization for ADC Decimations of 2, 3, and 4

              unsigned startMemLocToSkip(totalModuloSamples);
              unsigned numMemLocToSkip(0);
              unsigned numIQToWrite(4);
              LoadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite, dataPtr);
            }
            else {
              // Mod 8 samples
              // See sailboat spec from 12-Nov-2019 Rev 0.64 Figure 61 - Real-Only Sample Organization for ADC Decimations of 2, 3, and 4

              unsigned startMemLocToSkip(4);
              unsigned numMemLocToSkip(4);
              LoadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, dataPtr);
            }
            break;
          case 6:
          case 8:
            if (isComplex) {
              // Mod 8 samples
              // See sailboat spec from 12-Nov-2019 Rev 0.64 Figure 65 - Complex Sample Organization for ADC Decimations of 6 and 8

              unsigned startMemLocToSkip(2);
              unsigned numMemLocToSkip(2);
              unsigned numIQToWrite(2);
              LoadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite, dataPtr);
            }
            else {
              // Mod 8 samples
              // See sailboat spec from 12-Nov-2019 Rev 0.64 Figure 62 - Real-Only Sample Organization for ADC Decimations of 6 and 8

                unsigned startMemLocToSkip(2);
                unsigned numMemLocToSkip(6);
                LoadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, dataPtr);
            }
            break;
          case 10:
          case 12:
          case 16:
            if (isComplex) {
              // Mod 8 samples
              // See sailboat spec Figure 66 - Complex Sample Organization for ADC Decimations of 10, 12, and 16

              unsigned startMemLocToSkip(1);
              unsigned numMemLocToSkip(3);
              unsigned numIQToWrite(1);
              LoadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite, dataPtr);
            }
            else {
              // Mod 8 samples
              // See sailboat spec  Figure 63 - Real-Only Sample Organization for Decimations of 10, 12, and 16

              unsigned startMemLocToSkip(1);
              unsigned numMemLocToSkip(7);
              LoadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, dataPtr);
            }
            break;
          default:
            break;
          }
        }
      }
    }

  private:
    double lsb;
    unsigned totalModuloSamples;
    unsigned loadModulo;
    unsigned moduloDivisor;
    unsigned maxSamples;

    //----------------------------------------------------------------------------
    void LoadPatgenMemoryReal(utl_PinSRec const &pinSrec, unsigned const numSamples, unsigned startMemLocToSkip, unsigned numMemLocToSkip, double *origDataPtr)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());

      unsigned numBlankGroupsToAdd(totalModuloSamples / startMemLocToSkip);
      unsigned numExtraSamplesToAdd(numBlankGroupsToAdd * numMemLocToSkip);

      unsigned rawDataSize(totalModuloSamples + numExtraSamplesToAdd);

      VERBOSE_CHECK(rawDataSize <= maxSamples);
      if (rawDataSize > maxSamples) {
        std::cout << "LoadPatgenMemoryReal " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples:" << numSamples
                  << " totalModuloSamples:" << totalModuloSamples
                  << " startMemLocToSkip:" << startMemLocToSkip
                  << " numMemLocToSkip:" << numMemLocToSkip
                  << " numBlankGroupsToAdd:" << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd:" << numExtraSamplesToAdd
                  << " rawDataSize: " << rawDataSize
                  << std::endl;
      }

      Cosmos::ArrayOfInt rawData(rawDataSize);
 
      unsigned idx(0);
      double *dataPtr(origDataPtr);
      for(unsigned ii(0); ii < totalModuloSamples; ++ii, ++dataPtr) {

        // wrap waveform loading
        if (((ii % numSamples) == 0) && (ii > 0)) {
          dataPtr = origDataPtr;
        }

        // Fill holes in patgen to accomodate decimation.
        if (((ii % startMemLocToSkip) == 0) && (ii > 0)) {
          for (unsigned zz(0); zz < numMemLocToSkip; ++zz) {
            rawData[idx] =  0;
            ++idx;
          } 
        }
        short dataConverted(convertDouble2AdcShort(*dataPtr));
        rawData[idx] =  dataConverted & SEG1::SAIL::SAIL_PATGEN_VAL;
#if 0
        std::cout << "rawData[" << idx << "]";
        std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec;
        std::cout << " dataPtr: " << *dataPtr << std::endl;
#endif
        ++idx;
      }

      // stuff the last set of don't care rawData.
      // Need this because we ran out of real data to stuff
      for (unsigned zz(0); zz < numMemLocToSkip; ++zz) {
        rawData[idx] =  0;
        ++idx;
      } 
      
      VERBOSE_CHECK(idx == rawDataSize);
      if (idx != rawDataSize) {
        std::cout << "LoadPatgenMemoryReal TesterBusResourceItem " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples:" << numSamples
                  << " totalModuloSamples:" << totalModuloSamples
                  << " startMemLocToSkip:" << startMemLocToSkip
                  << " numMemLocToSkip:" << numMemLocToSkip
                  << " numBlankGroupsToAdd:" << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd:" << numExtraSamplesToAdd
                  << " rawDataSize:" << rawDataSize
                  << " idx:" << idx
                  << std::endl;
      }

#if 0
      // printout rawData
      unsigned maxPerRow(16);
      std::cout << "LoadPatgenMemoryReal rawData for " << pinSrec.GetTesterBusResourceItem() << ":";
      for(unsigned ii(0); ii < rawDataSize; ++ii) {
        if ((ii % maxPerRow) == 0) {
          std::cout << std::endl;
        }
        std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[ii] << ", " << std::dec;
      }
      std::cout << std::endl;
#endif
       
      // Check the loaded memory is a modulo of patgen groups
      VERBOSE_CHECK((rawDataSize % loadModulo) == 0);
      if ((rawDataSize % loadModulo) != 0) {
        std::cout << "rawDataSize:" << rawDataSize << " loadModulo:" << loadModulo << std::endl;
      }

      // Write to h/w
      unsigned patgen_p(0);;
      reg.setResource(pinSrec.GetTesterBusResourceItem());
      reg.write   (SAIL_PATGEN_P, patgen_p);
      reg.dmaWrite(SAIL_PATGEN, rawData);

      // write the number of patgen groups to repeat on
      unsigned patgenGroups((rawDataSize / loadModulo) & SAIL_PATGEN_SZ_VAL);
      reg.write (SAIL_PATGEN_SZ,(SAIL_PATGEN_SZ_VAL_WE | patgenGroups));      
    }

    //----------------------------------------------------------------------------
    void LoadPatgenMemoryComplex(utl_PinSRec const &pinSrec, unsigned const numSamples, unsigned startMemLocToSkip, unsigned numMemLocToSkip, unsigned numIQToWrite, double *origDataPtr)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());

      unsigned numBlankGroupsToAdd(totalModuloSamples / startMemLocToSkip);
      unsigned numExtraSamplesToAdd(numBlankGroupsToAdd * numMemLocToSkip); // need to skip for both I and Q.
      unsigned rawDataSize(totalModuloSamples + numExtraSamplesToAdd);

      VERBOSE_CHECK(rawDataSize <= maxSamples);
      if (rawDataSize > maxSamples) {
        std::cout << "LoadPatgenMemoryComplex " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples:" << numSamples
                  << " totalModuloSamples:" << totalModuloSamples
                  << " startMemLocToSkip:" << startMemLocToSkip
                  << " numMemLocToSkip:" << numMemLocToSkip
                  << " numBlankGroupsToAdd:" << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd:" << numExtraSamplesToAdd
                  << " rawDataSize:" << rawDataSize
                  << std::endl;
      }

      Cosmos::ArrayOfInt rawData(rawDataSize);
 
      unsigned ii(0);   // totalModuleSamples count
      unsigned idx(0);  // rawData index
      unsigned IDataCnt(0);  // I dataPtr count are even indexes
      unsigned QDataCnt(1);  // Q dataPtr count are odd indexes
      double *IDataPtr(origDataPtr);     // even index
      double *QDataPtr(origDataPtr + 1); // odd index

      // Loop until gone thru totalModuloSamples
      // Increment count by number of I and Q samples that are written into memory.
      while(ii < totalModuloSamples) {

        // I data is first numIQToWrite locations, Q data is next numIQToWrite locations
        // data comes in as I on even indexes and Q on odd indexes.
        // I Data
        for (unsigned zz(0); zz < numIQToWrite; ++zz) {
          short dataConverted(convertDouble2AdcShort(*IDataPtr));
          rawData[idx] =  dataConverted & SEG1::SAIL::SAIL_PATGEN_VAL;
#if 0
          std::cout << "IDataCnt:" << IDataCnt << " " << (*IDataPtr);
          std::cout << " rawData[" << idx << "]";
          std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec << std::endl;
#endif
          IDataPtr += 2;  // every other data is I data;
          IDataCnt += 2;

          // Check if need to wrap waveform.
          if (IDataCnt >= numSamples) {
            IDataPtr = origDataPtr;
            IDataCnt = 0;
          }
          ++idx; 
        }
        ii += numIQToWrite;

        // Fill holes in patgen for I Data to accomodate decimation
        if (((ii % startMemLocToSkip) == 0) && (ii > 0)) {
          for (unsigned zz(0); zz < numMemLocToSkip; ++zz) {
            rawData[idx] =  0;
           ++idx;
          }          
        }
        
        // Q data
        for (unsigned zz(0); zz < numIQToWrite; ++zz) {
          short dataConverted(convertDouble2AdcShort(*QDataPtr));
          rawData[idx] =  dataConverted & SEG1::SAIL::SAIL_PATGEN_VAL;
#if 0
          std::cout << "QDataCnt:" << QDataCnt << " " << (*QDataPtr);
          std::cout << " rawData[" << idx << "]";
          std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec << std::endl;
#endif
          QDataPtr += 2;  // every other data is Q data;
          QDataCnt += 2;
    
          // Check if need to wrap waveform.
          // Since incrementing by 2 and starting at 1 need to go 1 past numSamples.
          if (QDataCnt >= numSamples) {
            QDataPtr = origDataPtr +1;
            QDataCnt = 1;
          }
          ++idx; 
        }
        ii += numIQToWrite;

        // Fill holes in patgen for Q Data to accomodate decimation
        if (((ii % startMemLocToSkip) == 0) && (ii > 0)) {
          for (unsigned zz(0); zz < numMemLocToSkip; ++zz) {
            rawData[idx] =  0;
           ++idx;
          } 
        }       
      }
      
      VERBOSE_CHECK(idx == rawDataSize);
      if (idx != rawDataSize) {
        std::cout << "LoadPatgenMemoryComplex TesterBusResourceItem " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples:" << numSamples
                  << " totalModuloSamples:" << totalModuloSamples
                  << " startMemLocToSkip:" << startMemLocToSkip
                  << " numMemLocToSkip:" << numMemLocToSkip
                  << " numBlankGroupsToAdd:" << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd:" << numExtraSamplesToAdd
                  << " numIQToWrite:" << numIQToWrite
                  << " rawDataSize:" << rawDataSize
                  << " idx:" << idx
                  << std::endl;
      }

#if 0
      // printout rawData
      unsigned maxPerRow(16);
      std::cout << "LoadPatgenMemoryComplex rawData for " << pinSrec.GetTesterBusResourceItem() << ":";
      for(unsigned ii(0); ii < rawDataSize; ++ii) {
        if ((ii % maxPerRow) == 0) {
          std::cout << std::endl;
        }
        std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[ii] << ", " << std::dec;
      }
      std::cout << std::endl;
#endif
       
      // Check the loaded memory is a modulo of patgen groups
      VERBOSE_CHECK((rawDataSize % loadModulo) == 0);
      if ((rawDataSize % loadModulo) != 0) {
        std::cout << "rawDataSize:" << rawDataSize << " loadModulo:" << loadModulo << std::endl;
      }

      // Write to h/w
      unsigned patgen_p(0);;
      reg.setResource(pinSrec.GetTesterBusResourceItem());
      reg.write   (SAIL_PATGEN_P, patgen_p);
      reg.dmaWrite(SAIL_PATGEN, rawData);
   
      // write the number of patgen groups to repeat on
      unsigned patgenGroups((rawDataSize / loadModulo) & SAIL_PATGEN_SZ_VAL);
      reg.write (SAIL_PATGEN_SZ,(SAIL_PATGEN_SZ_VAL_WE | patgenGroups));
    }

   };

  //----------------------------------------------------------------------------
  // helper class to read patgen memory for envelope power measurement tests
  // Since we can have different decimations across segments we are going to 
  // read 1 PinSRec at a time.
  //----------------------------------------------------------------------------
  class ReadPatgenMemory
  {
  public:

    ReadPatgenMemory(utl_PinSRec const &pinSrec, unsigned const &numSamples, unsigned const &adcDecimation, bool isComplex) :
      lsb(SEG1::SAIL::DIG_MEMDAT_VAL_LSB), loadModulo(8), moduloDivisor(2), maxSamples(SEG1::SAIL::SAIL_PATGEN_P_ADR + 1)
    {
      totalModuloSamples = FindModuloSamples(numSamples, loadModulo, moduloDivisor);

      switch (adcDecimation) {
      case 1:
        // No such thing as complex with decimation 1.
        if (isComplex == false) {
          // Mod 8 samples
          // See sailboat spec Figure 60 - Real-Only Sample Organization for ADC Decimation of 1

          unsigned startMemLocToSkip(totalModuloSamples);
          unsigned numMemLocToSkip(0);          
          ReadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip);
        }
        break;
      case 2:
      case 3:
      case 4:
        if (isComplex) {
          // Mod 8 samples
          // See sailboat spec Figure 64 - Complex Sample Organization for ADC Decimations of 2, 3, and 4

          unsigned startMemLocToSkip(totalModuloSamples);
          unsigned numMemLocToSkip(0);
          unsigned numIQToWrite(4);
          ReadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite);
        }
        else {
          // Mod 8 samples
          // See sailboat spec Figure 61 - Real-Only Sample Organization for ADC Decimations of 2, 3, and 4

          unsigned startMemLocToSkip(4);
          unsigned numMemLocToSkip(4);
          ReadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip);
        }
        break;
      case 6:
      case 8:
        if (isComplex) {
          // Mod 8 samples
          // See sailboat spec Figure 65 - Complex Sample Organization for ADC Decimations of 6 and 8

          unsigned startMemLocToSkip(2);
          unsigned numMemLocToSkip(2);
          unsigned numIQToWrite(2);
          ReadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite);
        }
        else {
          // Mod 8 samples
          // See sailboat spec Figure 62 - Real-Only Sample Organization for ADC Decimations of 6 and 8

          unsigned startMemLocToSkip(2);
          unsigned numMemLocToSkip(6);
          ReadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip);
        }
        break;
      case 10:
      case 12:
      case 16:
        if (isComplex) {
          // Mod 8 samples
          // See sailboat spec Figure 66 - Complex Sample Organization for ADC Decimations of 10, 12, and 16

          unsigned startMemLocToSkip(1);
          unsigned numMemLocToSkip(3);
          unsigned numIQToWrite(1);
          ReadPatgenMemoryComplex(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip, numIQToWrite);
        }
        else {
          // Mod 8 samples
          // See sailboat spec  Figure 63 - Real-Only Sample Organization for Decimations of 10, 12, and 16

          unsigned startMemLocToSkip(1);
          unsigned numMemLocToSkip(7);
          ReadPatgenMemoryReal(pinSrec, numSamples, startMemLocToSkip, numMemLocToSkip);
        }
        break;
      default:
        break;      
      }
    }

    //----------------------------------------------------------------------------
    unsigned GetTotalSamples()
    {
      return totalModuloSamples;
    }

    //----------------------------------------------------------------------------
    FloatS1D & GetDataS1D()
    {
      return dataS1D;
    }

  private:
    double lsb;
    FloatS1D dataS1D;
    unsigned totalModuloSamples;
    unsigned loadModulo;
    unsigned moduloDivisor;
    unsigned maxSamples;

    //----------------------------------------------------------------------------
    void ReadPatgenMemoryReal(utl_PinSRec const &pinSrec, unsigned const numSamples, unsigned startMemLocToSkip, unsigned numMemLocToSkip)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());

      unsigned numBlankGroupsToAdd(totalModuloSamples / startMemLocToSkip);
      unsigned numExtraSamplesToAdd(numBlankGroupsToAdd * numMemLocToSkip);

      unsigned rawDataSize(totalModuloSamples + numExtraSamplesToAdd);

      VERBOSE_CHECK(rawDataSize <= maxSamples);
      if (rawDataSize > maxSamples) {
        std::cout << "ReadPatgenMemoryReal " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples: " << numSamples
                  << " totalModuloSamples: " << totalModuloSamples
                  << " startMemLocToSkip: " << startMemLocToSkip
                  << " numMemLocToSkip: " << numMemLocToSkip
                  << " numBlankGroupsToAdd: " << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd: " << numExtraSamplesToAdd
                  << " rawDataSize: " << rawDataSize
                  << std::endl;
      }

      Cosmos::ArrayOfInt rawData(rawDataSize);
 
      // Read from h/w
      unsigned patgen_p(0);;
      reg.setResource(pinSrec.GetTesterBusResourceItem());
      reg.write  (SAIL_PATGEN_P, patgen_p);
      reg.dmaRead(SAIL_PATGEN, rawData);

      // Stuff dataS1D with converted data.
      unsigned idx(0);
      dataS1D.Resize(totalModuloSamples);
      double *dataPtr, *dataPtrEnd = NULL;
      dataS1D.GetPointers(dataPtr, dataPtrEnd);

      for(unsigned ii(0); ii < totalModuloSamples; ++ii) {

        // delete holes from data that was to accomodate decimation.
        if (((ii % startMemLocToSkip) == 0) && (ii > 0)) {
          idx += numMemLocToSkip;
        }
        double dataConverted(convertAdcShort2Double(rawData[idx] & SEG1::SAIL::SAIL_PATGEN_VAL));
        dataPtr[ii] =  dataConverted;
#if 0
        std::cout << "dataS1D[" << ii << "]" << " " << dataS1D[ii];
        std::cout << " rawData[" << idx << "]";
        std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec << std::endl;
#endif
        ++idx;
      } 
    }

    //----------------------------------------------------------------------------
    void ReadPatgenMemoryComplex(utl_PinSRec const &pinSrec, unsigned const numSamples, unsigned startMemLocToSkip, unsigned numMemLocToSkip, unsigned numIQToWrite)
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());

      unsigned numBlankGroupsToAdd(totalModuloSamples / startMemLocToSkip);
      unsigned numExtraSamplesToAdd(numBlankGroupsToAdd * (numMemLocToSkip * 2)); // need to skip for both I and Q.
      unsigned rawDataSize(totalModuloSamples + numExtraSamplesToAdd);

      VERBOSE_CHECK(rawDataSize <= maxSamples);
      if (rawDataSize > maxSamples) {
        std::cout << "ReadPatgenMemoryComplex " << pinSrec.GetTesterBusResourceItem()
                  << " numSamples: " << numSamples
                  << " totalModuloSamples: " << totalModuloSamples
                  << " startMemLocToSkip: " << startMemLocToSkip
                  << " numMemLocToSkip: " << numMemLocToSkip
                  << " numBlankGroupsToAdd: " << numBlankGroupsToAdd
                  << " numExtraSamplesToAdd: " << numExtraSamplesToAdd
                  << " rawDataSize: " << rawDataSize
                  << std::endl;
      }

      Cosmos::ArrayOfInt rawData(rawDataSize);
 
      // Read from h/w
      unsigned patgen_p(0);;
      reg.setResource(pinSrec.GetTesterBusResourceItem());
      reg.write  (SAIL_PATGEN_P, patgen_p);
      reg.dmaRead(SAIL_PATGEN, rawData);

      // Stuff dataS1D with converted data.
      // Increment by number of samples read from memory (numIQToWrite * 2)
      unsigned idx(0);  // rawData index
      dataS1D.Resize(totalModuloSamples);
      double *dataPtr, *dataPtrEnd = NULL;
      dataS1D.GetPointers(dataPtr, dataPtrEnd);

      for (unsigned ii(0); ii < totalModuloSamples; ii += (numIQToWrite * 2)) {

        // I data is first numIQToWrite locations, Q data is next numIQToWrite locations
        // data comes in as I on even indexes and Q on odd indexes.
        // I Data
        unsigned dataIdx(ii);
        for (unsigned zz(0); zz < numIQToWrite; ++zz) {
          double dataConverted(convertAdcShort2Double(rawData[idx] & SEG1::SAIL::SAIL_PATGEN_VAL));
          dataPtr[dataIdx] = dataConverted;

#if 0
          std::cout << "dataS1D[" << dataIdx << "]" << " " << dataS1D[dataIdx];
          std::cout << " rawData[" << idx << "]";
          std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec << std::endl;
#endif
          ++idx;
          dataIdx += 2; // skip every other because dataS1D order is I,Q,I,Q etc
        }

        // delete holes in patgen for I Data to accomodate decimation
        // numIQToWrite is num samples from memory        
        if (((ii + numIQToWrite) % startMemLocToSkip) == 0) {
          idx += numMemLocToSkip;
        }
        
        // Q data
        dataIdx = ii + 1;
        for (unsigned zz(0); zz < numIQToWrite; ++zz) {
          double dataConverted(convertAdcShort2Double(rawData[idx] & SEG1::SAIL::SAIL_PATGEN_VAL));
          dataPtr[dataIdx] = dataConverted;
#if 0
          std::cout << "dataS1D[" << dataIdx << "]" << " " << dataS1D[dataIdx];
          std::cout << " rawData[" << idx << "]";
          std::cout << " 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[idx] << std::dec << std::endl;
#endif
          ++idx;
          dataIdx += 2; // skip every other because dataS1D order is I,Q,I,Q etc
        }

        // delete holes in patgen for Q Data to accomodate decimation
        // numIQToWrite is num samples from memory and times 2 to account for I read above.
        if (((ii + (numIQToWrite * 2)) % startMemLocToSkip) == 0) {
          idx += numMemLocToSkip;
        }
      }
    }

  };

  //----------------------------------------------------------------------------
  // inspired from UTL_RF32_PR_DIG_MEASURE_SETUP::Write()
  // The unit tests put the converterRate and decimationRatio into this class.
  // The RF32 APIs store sampleRate and decimation into it's Waveform class.
  // This class will take a converterRate as input for sampleRate but store it as 
  // sampleRate if the decimationRatio is not UTL_VOID.
  // If the decimationRatio is UTL_VOID then the sampleRate is being passed in.
  //----------------------------------------------------------------------------
  class DefineWaveform
  {
  public:
      DefineWaveform(StringS const &name, PinML const &pins,
                   UnsignedM const &points,
                   FloatM const &sampleRate,
                   UnsignedM const &decimationRatio = UTL_VOID,
                   UnsignedM const &utpAverages = 1,
                   UnsignedM const &loopCount = 1,
                   UTL_COMPLEX_OR_REAL complexType = UTL_REAL) :
      waveform(new UTL_DSP_ARBITRARY_WAVEFORM(name, pins, complexType)) {
      wfMgr->Add(waveform); // needed for wf mgr to be aware of the waveform (filled in container)
      waveform->SetPoints(points);
      if((decimationRatio != UTL_VOID) && (decimationRatio > 0))
        waveform->SetSampleRate(sampleRate/decimationRatio); // treat sampleRate as a converter rate
      else
        waveform->SetSampleRate(sampleRate); // treat sampleRate as sample rate
      waveform->SetDecimationRatio(decimationRatio);
      waveform->SetUTPAverages(utpAverages);
      waveform->SetLoopCount(loopCount);
      waveform->SetRange(1.0);
      waveform->SetRedundantButAverages(false);
      waveform->SetSelection(0, 0);
    }

    ~DefineWaveform() {
      wfMgr->Delete(waveform); // delete from container and also delete waveform object
    }

    void SetSampleRateAndDecimationRatio(FloatM const &sampleRate, UnsignedM const &decimationRatio) {
      if((decimationRatio != UTL_VOID) && (decimationRatio > 0))
        waveform->SetSampleRate(sampleRate / decimationRatio); // treat sampleRate as a converter rate
      else
        waveform->SetSampleRate(sampleRate); // treat sampleRate as sample rate
      waveform->SetDecimationRatio(decimationRatio);
    }

    void SetPoints(UnsignedM const &points) {
      waveform->SetPoints(points);
    }

    void SetLoopCount(UnsignedM const &loopCount) {
      waveform->SetLoopCount(loopCount);
    }

  private:
    UTL_DSP_ARBITRARY_WAVEFORM *waveform;
  };

  //----------------------------------------------------------------------------
  // Test Time Helper
  //----------------------------------------------------------------------------
  class TestTimeHelper
  {
  public:
    TestTimeHelper(std::string const &TestStr) : TestStr(TestStr) 
    {
      VERBOSE_TEXT(std::cout << "TestTimeHelper entry: " << " \"" << TestStr << "\"" << std::endl);
    }

    ~TestTimeHelper() {}

    void StartTimer()
    {
      LTXC::Cosmos::CpuTickTime startTime;
      StartTime = startTime;
    }

    void StopTimer()
    {
      TestTimes.push_back(LTXC::Cosmos::CpuTickTime().time(StartTime));
    }

    void Display()
    {
      int numTestTimes(TestTimes.size());
      double totalTime(FindTotal());
      double medianTime(FindMedian(TestTimes));
      double stDev(FindStDev(TestTimes));
      double minTime, maxTime;
      FindMinMax(TestTimes, minTime, maxTime);
      VERBOSE_TEXT(std::cout << "TestTimeHelper" 
                << TestStr
                << "; numTestTimes; " << numTestTimes
                << "; totalTime; " << totalTime
                << "; medianTime; " << medianTime
                << "; stDev; " << stDev
                << "; minTime; " << minTime
                << "; maxTime; " << maxTime
                << std::endl);
    }

  private:

    std::string TestStr;
    std::vector<double> TestTimes;
    LTXC::Cosmos::CpuTickTime StartTime;

    double FindTotal()
    {
      double total(0);
      for(auto time : TestTimes)
        total += time;
      return total;
    }

    double FindMedian(std::vector<double> v) // pass by value to leave original vector unmodified
    {
      const auto b = v.begin();
      const auto e = v.end();

      // Find the two middle positions (they will be the same if size is odd)
      const auto i1 = b + (v.size()-1) / 2;
      const auto i2 = b +  v.size()    / 2;

      // Partial sort to place the correct elements at those indexes (it's okay to modify the vector,
      // as we've been given a copy; otherwise, we could use std::partial_sort_copy to populate a
      // temporary vector).
      std::nth_element(b, i1, e);
      std::nth_element(i1, i2, e);
          
      return 0.5 * (*i1 + *i2);
    }

    double FindStDev(std::vector<double> v)
    {
      double sum = std::accumulate(std::begin(v), std::end(v), 0.0);
      double m = sum / v.size();
      double accum = 0.0;
      std::for_each (std::begin(v), std::end(v), [&](const double d) {accum += (d - m) * (d - m);});
      double stdev = sqrt(accum / (v.size()-1));
      return stdev;
    }

    void FindMinMax(std::vector<double> v, double &minTime, double &maxTime)
    {
      minTime = *std::min_element(v.begin(), v.end());
      maxTime = *std::max_element(v.begin(), v.end());
    }

  };

  //----------------------------------------------------------------------------
  struct ClockParams
  {
    BoolS real;
    UnsignedS dec;
    FloatS rate;
  };

  //----------------------------------------------------------------------------
  struct TriggerConnectTestStruct
  {
    PinML connectPins;
    PinML nonconnectPins;
    std::string comment;

    TriggerConnectTestStruct(PinML connectPins,  PinML nonconnectPins, std::string comment) :
      connectPins(connectPins), nonconnectPins(nonconnectPins), comment(comment) {}
  };

  //----------------------------------------------------------------------------
  struct WaitParams
  {
    unsigned    OddPinPoints;
    unsigned    EvenPinPoints;
    bool        OddPinWaitVal;
    bool        EvenPinWaitVal;
    std::string Comment;
  };

  //----------------------------------------------------------------------------
  bool GetFpgaJesdLinkStatus(Core::HWContext &hwc) 
  {
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    bool ret = true;
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      Core::Instrument &instr(segItr.getInstrument());
      int slot = segItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int instrRelId(segItr.getFirstResourceItem().getInstrRelativeId());
      WDSPConfigSupport::getAdcRsrcStrFromRelId(instrRelId, slot, adcRsrcName, adcRegbusName);
      reg.setRegisterBus(instr.getRegisterBusByName(adcRegbusName));
      unsigned int lanes = (reg.read(JESD_LANES) & 0x1f) + 1;
      unsigned int expectDebugStatus(0);
      if (!isSimMode) {
        for (unsigned int i = 0; i < lanes; ++i) {
          expectDebugStatus |= (0xe << (i*4));
        }
      }

      bool syncAchieved(true);
      bool sysrefCaptured(true);
      uint32_t linkErrStatus(0);
      uint32_t debugStatus(0);
      bool linkSuccess = WDSPJESDSupport::reference().GetFpgaJesdLinkStatus(hwc, syncAchieved, sysrefCaptured, linkErrStatus, debugStatus);
      if (!linkSuccess || !syncAchieved || !sysrefCaptured || (linkErrStatus != 0) || (expectDebugStatus != debugStatus)) {
        int seg = instrRelId / MAX_RESOURCES_PER_SEGMENT;
        std::cout << "WDSPJESDSupport::getFpgaJesdLinkStatus returned 0x" << std::hex << std::setw(8)<<std::setfill('0') <<  linkErrStatus << " for segment " << seg
                  << " syncAchieved = " << syncAchieved
                  << " sysrefCaptured = " << sysrefCaptured
                  << " linkErrStatus = 0x" << std::hex << linkErrStatus
                  << " debugStatus = 0x" << std::hex << debugStatus
                  << std::endl;
        ret = false;
      }
    }
    return (ret);
  }

  //----------------------------------------------------------------------------
  bool VerifyRateAndDecimation(const bool real, const UnsignedS &userDecimationS, const FloatS &userRateS)
  {
    wdspGetClkSubsystemInfoStatus status;
    wdspCaptureType captureType(real ? wdsp_real : wdsp_complex);
    Clk_Subsystem_Info csi;

    if(userDecimationS == UTL_VOID)
      status = GetClkSubsystemInfo(captureType, static_cast<double>(userRateS), csi);
    else
      status = GetClkSubsystemInfo(captureType, static_cast<double>(userRateS), static_cast<uint16_t>(userDecimationS), csi);
    return (status == wdspGetClkSubsystemInfoStatus::Success);
  }

  //----------------------------------------------------------------------------
  unsigned FindExpJesdValueIndex(const uint16_t val, const uint16_t *dataArray, const unsigned arrLen)
  {
    // initalize at 0 index.  If we didn't find the correct index the initial index 
    // is valid but the data won't align.  
    int index(0);
    for (unsigned ii=0; ii<arrLen; ++ii) {
      if (val == dataArray[ii]) {
        index = ii;
        break;
      }
    }
    return index;
  }
    
  //-------------------------------------------------------------------------------------------------
  // Read Register helper for a PinML
  //-------------------------------------------------------------------------------------------------
  IntM1D ReadRegister(const XDB::REG_ADDR_TYPE addr, Core::Register &reg, const PinML &pinML, unsigned mask = 0)
  {
    utl_IPinML ipins = UTL_GetInternalPinML(pinML);
    IntM1D regVal(pinML.GetNumPins());
    utl_IPinMLIter pinIter;
    utl_IRWIntM1DIter regItr(regVal, pinIter);
    for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
      reg.setResource(pinIter->GetTesterBusResourceItem());
      *regItr = reg.read(addr) & (mask ? mask : 0xFFFFFFFF); // only return interested bits if set in mask
    }
    return regVal;
  }

  //----------------------------------------------------------------------------
  void CaptureUserContinuousTestPattern(Core::HWContext &hwc,const PinML &pins)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    int numPins(pins.GetNumPins());

    // Start ADC TestMode. Both ADC's of the slice will execute the same user test pattern data
    WDSPADCSupport::wdspAdcTestMode testModeUserRepeatPattern(WDSPADCSupport::UserRepeatPattern);
    WDSPADCSupport::wdspAdcTestMode testModeOff              (WDSPADCSupport::Off);

    // The loading of the user test pattern data gets swizzled. 
    // See AD9689 Datasheet table 39.
    //
    // Register 0x0551 to Register 0x0558
    //
    // User Pattern 1[15:2], User Pattern 2[15:2], 
    // User Pattern 3[15:2], User Pattern 4[15:2], 
    // User Pattern 1[15:2] ... for repeat mode
    //
    // Make the lost bits [1:0] all 4 possible values 00,01,10,11
    // 1111 1
    // 5432 1098 7654 3210 uint16_t
    // ---- ---- ---- ---- ---------------
    // xxxx xxxx xxxx xx00 user_pattern[0]
    // xxxx xxxx xxxx xx01 user_pattern[1]
    // xxxx xxxx xxxx xx10 user_pattern[2]
    // xxxx xxxx xxxx xx11 user_pattern[3]
    //
    // Make all 16 hex nibbles unique in random order
    // ---- ---- ---- ---- ---------------
    //    4    8    6    C user_pattern[0]
    //    F    2    B    1 user_pattern[1]
    //    3    E    5    A user_pattern[2]
    //    D    9    0    7 user_pattern[3]
    //
    // Expected hex values after losing bits [1:0]
    // ---- ---- ---- ---- ---------------
    //    4    8    6    C user_pattern[0]
    //    F    2    B    0 user_pattern[1]
    //    3    E    5    8 user_pattern[2]
    //    D    9    0    4 user_pattern[3]
    const unsigned userSize(8);
    const unsigned expSize(4);
    const uint8_t  user_pattern[userSize] = { 0x6c, 0x48, 0xB1, 0xF2, 0x5A, 0x3E, 0x07, 0xD9 };
    const uint16_t  exp_pattern[expSize]  = { 0x486C, 0xF2B0, 0x3E58, 0xD904 };
    VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeUserRepeatPattern, user_pattern) == true);

    // Start the capture.
    //
    // The user test pattern execution will start prior to the Sailboat FPGA capture start.
    // First capture is guaranteed to be user_pattern[0].
    // In sprint 7, starting the capture via SAIL.DIG_CONTROL_CAPTURE_START will start capture from both ADC's.
    dspPM->WriteProperty(UTL_DSP_PR_START, pins, 1);

    // Check Captured Pattern matches expected
    //
    // The layout of the captured data in the internal memory accessed via SAIL.DIG_CAP_DATA is also swizzled back to correct 2's comp ordering
    // See Sailboat V0.27 FPGA FS table 5.
    //
    // 4.4.4.2  JESD IP Core Sample Ordering
    //
    // IMPORTANT NOTE: CONTENT IN THIS SECTION IS INCLUDED FOR FIRMWARE USE ONLY AND AS ADDITIONAL INFORMATION FOR OTHERS. 
    // NO ACTION IS REQUIRED BY SOFTWARE IN RELATION TO THE INFORMATION IN THIS SECTION.
    //
    // At sample rates of 1.9GSPS to 2.5GSPS with no DSP in the ADC datapath, 
    // the JESD interface in the FPGA generates a 256-bit data word for each clock cycle in the FPGA. 
    // This 256-bit word, jesd_rx_data[255:0], contains 16, two's complement samples organized as given in Table 5. 
    // In the Table, sample number 1 is the earliest sample taken on the corresponding channel and sample number 8 is the latest.
    //
    // Table 5 - JESD Rx Interface Sample Ordering
    //                  JESD Rx Interface Output Data
    // Channel# Sample# jesd_rx_data[255:0]
    // -------- ------- --------------------------------------------
    //    2        8    {jesd_rx_data[247:240],jesd_rx_data[255:248]}
    //    2        7    {jesd_rx_data[215:208],jesd_rx_data[223:216]}
    //    2        6    {jesd_rx_data[183:176],jesd_rx_data[191:184]}
    //    2        5    {jesd_rx_data[151:144],jesd_rx_data[159:152]}
    //    2        4    {jesd_rx_data[231:224],jesd_rx_data[239:232]}
    //    2        3    {jesd_rx_data[199:192],jesd_rx_data[207:200]}
    //    2        2    {jesd_rx_data[167:160],jesd_rx_data[175:168]}
    //    2        1    {jesd_rx_data[135:128],jesd_rx_data[143:136]}
    //
    //    1        8    {jesd_rx_data[119:112],jesd_rx_data[127:120]}
    //    1        7    {jesd_rx_data[087:080],jesd_rx_data[095:088]}
    //    1        6    {jesd_rx_data[055:048],jesd_rx_data[063:056]}
    //    1        5    {jesd_rx_data[023:016],jesd_rx_data[031:024]}
    //    1        4    {jesd_rx_data[103:096],jesd_rx_data[111:104]}
    //    1        3    {jesd_rx_data[071:064],jesd_rx_data[079:072]}
    //    1        2    {jesd_rx_data[039:032],jesd_rx_data[047:040]}
    //    1        1    {jesd_rx_data[007:000],jesd_rx_data[015:008]}
    //
    // The SAIL.DIG_ADC_IMM_DATA should be based on SAIL.DIG_CAP_DATA_P = 1023 and readback from SAIL.DIG_CAP_DATA 
    // (TBD swizzling?)
    //
    // Worst capture time:
    //
    // 1.80E+09 Samples Per Second (lowest rate)
    // 1024     Capture sample count
    // 5.69E-07 Capture Time seconds
    //

    BoolM1D timeout(numPins);
    dspPM->GetProperty (UTL_DSP_PR_WAIT, pins, timeout);
    VERBOSE_CHECK(timeout.AnyEqual(true) == false);

    // Check we're still synced after capture.
    bool linkStatus = GetFpgaJesdLinkStatus(hwc);
    VERBOSE_CHECK(linkStatus != false);

    // Verify Capture
    Core::Register &reg(hwc.getRegister());
    IntM1D  expStartCapCount(numPins, isSimMode ? 0 : DIG_CAP_DATA_MEMORY_DEPTH);
    IntM1D actStartCapCnt(ReadRegister(DIG_CAPTURE_CNT, reg, pins));
    VERBOSE_CHECK(checkEqual(pins, expStartCapCount, actStartCapCnt));

    // Verify the ADC User Pattern
    Core::Resource rsrc1(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc1); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName);
      Core::Resource adcRsrc(adcRsrcName);
      reg.setResource(adcRsrc);

      uint8_t readVal(reg.read(ADC_TEST_MODE_CONTROL_LOCAL) & 0xFF);
      if (readVal != testModeUserRepeatPattern) {
        VERBOSE_CHECK_EQUAL(testModeUserRepeatPattern, readVal);
        std::cout << *rsrcItr << " testModeUserRepeatPattern:0x" << std::hex << std::setw(2)<<std::setfill('0') 
                  << testModeUserRepeatPattern << " readVal:0x" << readVal << std::dec << std::endl;         
      }

      unsigned int addr = ADC_TEST_MODE_USER_PATTERN;
      for(int idx(0); idx < 8; ++idx, ++addr) {
        uint8_t readVal(reg.read(addr) & 0xFF);
        if (readVal != user_pattern[idx]) {
          VERBOSE_CHECK_EQUAL(user_pattern[idx], readVal);
          std::cout << "user_pattern[" << idx << "]:0x" << std::hex << std::setw(2)<<std::setfill('0') 
                    << user_pattern[idx] << " readVal:0x" << readVal << std::dec <<  std::endl;
        }
      }
    }
    
    // Read DIG_CAP_DATA
    unsigned long memSize = DIG_CAP_DATA_MEMORY_DEPTH; // Memory depth=1024
    Cosmos::ArrayOfInt rawData(memSize);

    Core::Resource rsrc(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) { 
      reg.setResource(*rsrcItr);
      reg.write(DIG_CAP_DATA_P, 0 /* memAddr */);
      reg.dmaRead(DIG_CAP_DATA, rawData);

      if(!isSimMode) {
        unsigned startIndex = FindExpJesdValueIndex((uint16_t)rawData[0], exp_pattern, expSize);
#ifdef DEBUG_CAPTURE_USER_CONTINUOUS
        std::cout << *rsrcItr << " rawData[0] 0x" << std::hex << std::setw(4)<<std::setfill('0') << rawData[0]
                  << " exp_pattern[startIndex] 0x" << exp_pattern[startIndex] << std::dec << " startIndex " << startIndex << std::endl;
#endif

        // Check against expected
        // The VERBOSE_CHECK_EQUAL generates ALOT of dataviewer output when performed for each captured sample that amounts to noise in the datalog.
        // So only perform the check if we find a failure
        for(int i(0); i<memSize; ++i) {
          if (exp_pattern[(i+startIndex)%4] != rawData[i]) {
            VERBOSE_CHECK_EQUAL(exp_pattern[(i+startIndex)%4], rawData[i]);
            std::cout << "exp_pattern[" << (i+startIndex)%4 << "] 0x" << std::hex << std::setw(4) << std::setfill('0') << exp_pattern[(i+startIndex)%4] << std::dec
                      <<  "  rawData[" <<  i << "] 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[i] << std::dec 
                      << " i: " << i << std::endl;
          }
          if ( rawData[i] & 0x3 ) {
            VERBOSE_CHECK_EQUAL(0, rawData[i] & 0x0003); // Verify that bit[1:0] were lost
          }
        }
      }
    }

    VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeOff) == true);
  }

  //----------------------------------------------------------------------------
  void CaptureUserContinuousTestPatternAndRamp(Core::HWContext &hwc,const PinML &pins, bool rampThenUserPattern)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    // Start ADC TestMode. Both ADC's of the slice will execute the same user test pattern data
    WDSPADCSupport::wdspAdcTestMode testModeUserRepeatPattern(WDSPADCSupport::UserRepeatPattern);
    WDSPADCSupport::wdspAdcTestMode testModeRamp             (WDSPADCSupport::Ramp);
    WDSPADCSupport::wdspAdcTestMode testModeOff              (WDSPADCSupport::Off);

    // The loading of the user test pattern data gets swizzled. 
    // See AD9689 Datasheet table 39.
    //
    // Register 0x0551 to Register 0x0558
    //
    // User Pattern 1[15:2], User Pattern 2[15:2], 
    // User Pattern 3[15:2], User Pattern 4[15:2], 
    // User Pattern 1[15:2] ... for repeat mode
    //
    // Make the lost bits [1:0] all 4 possible values 00,01,10,11
    // 1111 1
    // 5432 1098 7654 3210 uint16_t
    // ---- ---- ---- ---- ---------------
    // xxxx xxxx xxxx xx00 user_pattern[0]
    // xxxx xxxx xxxx xx01 user_pattern[1]
    // xxxx xxxx xxxx xx10 user_pattern[2]
    // xxxx xxxx xxxx xx11 user_pattern[3]
    //
    // Make all 16 hex nibbles unique in random order
    // ---- ---- ---- ---- ---------------
    //    4    8    6    C user_pattern[0]
    //    F    2    B    1 user_pattern[1]
    //    3    E    5    A user_pattern[2]
    //    D    9    0    7 user_pattern[3]
    //
    // Expected hex values after losing bits [1:0]
    // ---- ---- ---- ---- ---------------
    //    4    8    6    C user_pattern[0]
    //    F    2    B    0 user_pattern[1]
    //    3    E    5    8 user_pattern[2]
    //    D    9    0    4 user_pattern[3]
    const unsigned userSize(8);
    const unsigned expSize(4);
    const uint8_t  user_pattern[userSize] = { 0x6c, 0x48, 0xB1, 0xF2, 0x5A, 0x3E, 0x07, 0xD9 };
    const uint16_t  exp_pattern[expSize]  = { 0x486C, 0xF2B0, 0x3E58, 0xD904 };

    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    int index(0);
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
       Core::HWContext::ResourcePusher push(hwc, *rsrcItr);
      
      // Write Ramp on first resource, user_pattern on 2nd resource
      if (rampThenUserPattern) {
        if ((index & 1) == 0) { // ramp
          VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeRamp) == true);
        }
        else { // user_pattern
          VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeUserRepeatPattern, user_pattern) == true);
        }
      }
      else {
        if ((index & 1) == 0) { // user_pattern
          VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeUserRepeatPattern, user_pattern) == true);
        }
        else { // ramp
          VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeRamp) == true);
        }
      }
      index++;
    }

    // Start the capture.
    //
    // The user test pattern execution will start prior to the Sailboat FPGA capture start.
    // First capture is guaranteed to be user_pattern[0].
    // In sprint 7, starting the capture via SAIL.DIG_CONTROL_CAPTURE_START will start capture from both ADC's.
    dspPM->WriteProperty(UTL_DSP_PR_START, pins, 1);

    // Check Captured Pattern matches expected
    //
    // The layout of the captured data in the internal memory accessed via SAIL.DIG_CAP_DATA is also swizzled back to correct 2's comp ordering
    // See Sailboat V0.27 FPGA FS table 5.
    //
    // 4.4.4.2  JESD IP Core Sample Ordering
    //
    // IMPORTANT NOTE: CONTENT IN THIS SECTION IS INCLUDED FOR FIRMWARE USE ONLY AND AS ADDITIONAL INFORMATION FOR OTHERS. 
    // NO ACTION IS REQUIRED BY SOFTWARE IN RELATION TO THE INFORMATION IN THIS SECTION.
    //
    // At sample rates of 1.9GSPS to 2.5GSPS with no DSP in the ADC datapath, 
    // the JESD interface in the FPGA generates a 256-bit data word for each clock cycle in the FPGA. 
    // This 256-bit word, jesd_rx_data[255:0], contains 16, two's complement samples organized as given in Table 5. 
    // In the Table, sample number 1 is the earliest sample taken on the corresponding channel and sample number 8 is the latest.
    //
    // Table 5 - JESD Rx Interface Sample Ordering
    //                  JESD Rx Interface Output Data
    // Channel# Sample# jesd_rx_data[255:0]
    // -------- ------- --------------------------------------------
    //    2        8    {jesd_rx_data[247:240],jesd_rx_data[255:248]}
    //    2        7    {jesd_rx_data[215:208],jesd_rx_data[223:216]}
    //    2        6    {jesd_rx_data[183:176],jesd_rx_data[191:184]}
    //    2        5    {jesd_rx_data[151:144],jesd_rx_data[159:152]}
    //    2        4    {jesd_rx_data[231:224],jesd_rx_data[239:232]}
    //    2        3    {jesd_rx_data[199:192],jesd_rx_data[207:200]}
    //    2        2    {jesd_rx_data[167:160],jesd_rx_data[175:168]}
    //    2        1    {jesd_rx_data[135:128],jesd_rx_data[143:136]}
    //
    //    1        8    {jesd_rx_data[119:112],jesd_rx_data[127:120]}
    //    1        7    {jesd_rx_data[087:080],jesd_rx_data[095:088]}
    //    1        6    {jesd_rx_data[055:048],jesd_rx_data[063:056]}
    //    1        5    {jesd_rx_data[023:016],jesd_rx_data[031:024]}
    //    1        4    {jesd_rx_data[103:096],jesd_rx_data[111:104]}
    //    1        3    {jesd_rx_data[071:064],jesd_rx_data[079:072]}
    //    1        2    {jesd_rx_data[039:032],jesd_rx_data[047:040]}
    //    1        1    {jesd_rx_data[007:000],jesd_rx_data[015:008]}
    //
    // The SAIL.DIG_ADC_IMM_DATA should be based on SAIL.DIG_CAP_DATA_P = 1023 and readback from SAIL.DIG_CAP_DATA 
    // (TBD swizzling?)
    //
    // Worst capture time:
    //
    // 1.90E+09 Samples Per Second (lowest rate)
    // 1024     Capture sample count
    // 5.39E-07 Capture Time seconds
    //

    BoolM1D timeout(pins.GetNumPins());
    dspPM->GetProperty (UTL_DSP_PR_WAIT, pins, timeout);
    VERBOSE_CHECK(timeout.AnyEqual(true) == false);

    // Check we're still synced after capture.
    bool linkStatus = GetFpgaJesdLinkStatus(hwc);
    VERBOSE_CHECK(linkStatus != false);

    // Read DIG_CAP_DATA
    unsigned long memSize = DIG_CAP_DATA_MEMORY_DEPTH; // Memory depth=1024
    Cosmos::ArrayOfInt rawData(memSize);

    unsigned index2(0);
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) { 
      reg.setResource(*rsrcItr);
      reg.write(DIG_CAP_DATA_P, 0 /* memAddr */);
      reg.dmaRead(DIG_CAP_DATA, rawData);

      if(!isSimMode) {

        // Check for Ramp on first resource, user_pattern on 2nd resource
        if (rampThenUserPattern) {
          if ((index2 & 1) == 0) { // ramp
            uint16_t rampStart((uint16_t)rawData[0]);
#ifdef DEBUG_CAPTURE_USER_CONTINUOUS
            std::cout << "rampStart: 0x" << std::hex << std::setw(4)<<std::setfill('0') << rampStart << std::dec << std::endl;
#endif

            // Check against expected
            // The VERBOSE_CHECK_EQUAL generates ALOT of dataviewer output when performed for each captured sample that amounts to noise in the datalog.
            // So only perform the check if we find a failure
            for(int i(0); i<memSize; ++i) {
              uint16_t exp_ramp = (rampStart+(i*4) & 0xFFFF);  // keep to 16 bits
              if (exp_ramp != rawData[i]) {
                VERBOSE_CHECK_EQUAL(exp_ramp, rawData[i]);
                std::cout << "exp_ramp: 0x"<< std::hex << std::setw(4) << std::setfill('0') << exp_ramp << std::dec <<  "  rawData[" <<  i << "] 0x" 
                          << std::hex << std::setw(4) << std::setfill('0') << rawData[i] << std::dec << std::endl;
              }
            }
          }
          else { // user_pattern
            unsigned startIndex = FindExpJesdValueIndex((uint16_t)rawData[0], exp_pattern, expSize);
#ifdef DEBUG_CAPTURE_USER_CONTINUOUS
            std::cout << "rawData[0] 0x" << std::hex << std::setw(4)<<std::setfill('0') << rawData[0]
                      << " exp_pattern[startIndex] 0x" << exp_pattern[startIndex] << std::dec << " startIndex " << startIndex << std::endl;
#endif

            // Check against expected
            // The VERBOSE_CHECK_EQUAL generates ALOT of dataviewer output when performed for each captured sample that amounts to noise in the datalog.
            // So only perform the check if we find a failure
            for(int i(0); i<memSize; ++i) {
              if (exp_pattern[(i+startIndex)%4] != rawData[i]) {
                VERBOSE_CHECK_EQUAL(exp_pattern[(i+startIndex)%4], rawData[i]);
                std::cout << "exp_pattern[" << (i+startIndex)%4 << "] 0x" << std::hex << std::setw(4) << std::setfill('0') << exp_pattern[(i+startIndex)%4] << std::dec
                          <<  "  rawData[" <<  i << "] 0x" << std::hex << std::setw(4) << std::setfill('0') << rawData[i] << std::dec << std::endl;
              }
              if ( rawData[i] & 0x3 ) {
                VERBOSE_CHECK_EQUAL(0, rawData[i] & 0x0003); // Verify that bit[1:0] were lost
              }
            }
          }
        }
        else {
          if ((index2 & 1) == 0) { // user_pattern
            unsigned startIndex = FindExpJesdValueIndex((uint16_t)rawData[0], exp_pattern, expSize);
#ifdef DEBUG_CAPTURE_USER_CONTINUOUS
            std::cout << "rawData[0] 0x" << std::hex << std::setw(4)<<std::setfill('0') << rawData[0]
                      << " exp_pattern[startIndex] 0x" << exp_pattern[startIndex] << std::dec << " startIndex " << startIndex << std::endl;
#endif

            // Check against expected
            // The VERBOSE_CHECK_EQUAL generates ALOT of dataviewer output when performed for each captured sample that amounts to noise in the datalog.
            // So only perform the check if we find a failure
            for(int i(0); i<memSize; ++i) {
              if (exp_pattern[(i+startIndex)%4] != rawData[i]) {
                VERBOSE_CHECK_EQUAL(exp_pattern[(i+startIndex)%4], rawData[i]);
                std::cout << "exp_pattern[" << (i+startIndex)%4 << "] 0x" << std::hex << std::setw(4) << std::setfill('0') <<  exp_pattern[(i+startIndex)%4] << std::dec <<  "  rawData[" <<  i << "] 0x" 
                          << std::hex << std::setw(4) << std::setfill('0') << rawData[i] << std::dec << std::endl;
              }
              if ( rawData[i] & 0x3 ) {
                VERBOSE_CHECK_EQUAL(0, rawData[i] & 0x0003); // Verify that bit[1:0] were lost
              }
            }
          }
          else {
            uint16_t rampStart((uint16_t)rawData[0]);
#ifdef DEBUG_CAPTURE_USER_CONTINUOUS
            std::cout << "rampStart: 0x" << std::hex << std::setw(4)<<std::setfill('0') << rampStart << std::dec << std::endl;
#endif
            
            // Check against expected
            // The VERBOSE_CHECK_EQUAL generates ALOT of dataviewer output when performed for each captured sample that amounts to noise in the datalog.
            // So only perform the check if we find a failure
            for(int i(0); i<memSize; ++i) {
              uint16_t exp_ramp = (rampStart+(i*4) & 0xFFFF);  // keep to 16 bits
              if (exp_ramp != rawData[i]) {
                VERBOSE_CHECK_EQUAL(exp_ramp, rawData[i]);
                std::cout << "exp_ramp: 0x"<< std::hex << std::setw(4) << std::setfill('0') << exp_ramp << std::dec <<  "  rawData[" <<  i << "] 0x" 
                          << std::hex << std::setw(4) << std::setfill('0') << rawData[i] << std::dec << std::endl;
              }
            }
          }
        }
      }
      index2++;
    }

    VERBOSE_CHECK(WDSPADCSupport::reference().SetAdcTestMode(hwc, testModeOff) == true);
  }

  //-------------------------------------------------------------------------------
  u_int64_t ComputeCaptureSize(bool isComplex, u_int64_t samples)
  {
    // Sailboat FPGA before Rev 0.111
    // DIG_CAPTURE_SZ must be mod 32(real) or mod 16 (complex) with a minimum of 128

    // Sailboat FPGA after  Rev 0.111 (Mod 2)
    // DIG_CAPTURE_SZ must be mod  2(real) or mod  1 (complex) with a minimum of 128

    static unsigned COMPLEX_SAMPLES_MODULUS = (isMod2 ? 1 : 16);
    static unsigned REAL_SAMPLES_MODULUS    = (isMod2 ? 2 : 32);

    unsigned MOD_VAL(isComplex ? COMPLEX_SAMPLES_MODULUS : REAL_SAMPLES_MODULUS);
    u_int64_t val(MOD_VAL*(1+(samples-1)/MOD_VAL));
    return (val < 128) ? 128 : val;
  }

  //-------------------------------------------------------------------------------
  double GetCaptureTime(bool isComplex, unsigned utpAverages, u_int64_t captureSize, double sampleRate)
  {
    u_int64_t computeCaptureSize(ComputeCaptureSize(isComplex, captureSize));
    unsigned ddcFactor(isComplex ? 2 : 1);
    return computeCaptureSize*ddcFactor*utpAverages/sampleRate;
  }

  //----------------------------------------------------------------------------
  bool VerifyDigCaptureSzZero(Core::HWContext &hwc, bool expectTrue)
  {
    // When expectTrue is true then register value should be at default value
    // print out resources that are wrong.
    // Returns true if the read value is the default value. Otherwise false.
    bool result(true);
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      reg.setResource(*rsrcItr);
      unsigned val(reg.read(DIG_CAPTURE_SZ));
      if (val != 0) {
        if (expectTrue) {
          std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
        }
        result = false;
      }
      else if (!expectTrue) {
        std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
      }
    }
    return result;
  }

  //----------------------------------------------------------------------------
  bool VerifyUtpAveragesDefault(Core::HWContext &hwc, bool expectTrue)
  {
    // When expectTrue is true then register value should be at default value
    // print out resources that are wrong.
    // Returns true if the read value is the default value. Otherwise false.
    bool result(true);
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      unsigned val(reg.read(DIG_NUM_AVG_REQ));
      if (val != WDSP_DIG_UTP_AVERAGES_DEF) {
        if (expectTrue) {
          std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
        }
        result = false;
      }
      else if (!expectTrue) {
        std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
      }
    }
      return result;
  }

  //----------------------------------------------------------------------------
  bool VerifyLoopCountDefault(Core::HWContext &hwc, bool expectTrue)
  {
    // When expectTrue is true then register value should be at default value
    // print out resources that are wrong.
    // Returns true if the read value is the default value. Otherwise false.
    bool result(true);
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      reg.setResource(*rsrcItr);
      unsigned val(reg.read(DIG_NUM_LOOPS_REQ));
      if (val != WDSP_DIG_LOOP_COUNT_DEF) {
        if (expectTrue) {
          std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
        }
        result = false;
      }
      else if (!expectTrue) {
        std::cout << "ResourceItem " << *rsrcItr << " val " << val << std::endl;
      }
    }
    return result;
  }

  //----------------------------------------------------------------------------
  bool VerifyAdcInvertDefault(Core::HWContext &hwc, bool expectTrue)
  {
    // When expectTrue is true then register value should be at default value
    // print out resources that are wrong.
    // Returns true if the read value is the default value. Otherwise false.
    bool result(true);
    Core::Register &reg(hwc.getRegister());
    Core::Resource rsrc(hwc.getResource());
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      uint16_t dataInvert(0);

      // wdsp/d ch2 ADC_DATA_INVERT bit should be set.
      dataInvert = ((1 & WDSPConfigSupport::getDspRelChannelId(rsrcItr->getFirstResourceItem())) ? 0 : 1);

      reg.setResource(*rsrcItr);
      unsigned val(reg.read(DIG_CONTROL));
      if ((val & (1 << DIG_CONTROL_ADC_DATA_INVERT_OFFSET)) != (dataInvert << DIG_CONTROL_ADC_DATA_INVERT_OFFSET)) {
        if (expectTrue) {
          std::cout << "ResourceItem " << *rsrcItr << " val 0x" <<std::hex << val << std::dec << std::endl;
        }
        result = false;
      }
      else if (!expectTrue) {
        std::cout << "ResourceItem " << *rsrcItr << " val 0x" << std::hex << val << std::dec << std::endl;
      }
    }
    return result;
  }

  //----------------------------------------------------------------------------
  // Copied from UTL_RF::ConnectTrigger
  // Connects an envelope trigger
  //----------------------------------------------------------------------------
  void ConnectEnvelopeTrigger(const PinML& Pins)
  {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, 
                                                                DSP_TRIGGER_ENVELOPE_DETECTOR, 
                                                                DSP_TRIGGER_RISING, true)));
  }

  //----------------------------------------------------------------------------
  // Copied from UTL_DSP::ConnectTrigger
  // Connects a trigger of specified type to the SyncBus
  //----------------------------------------------------------------------------
  void ConnectTrigger(const PinML& Pins, const StringS& SyncRef)
  {
    const DSPTriggerTypeS Type(DSP_TRIGGER_START);
    const DSPTriggerEventS Event(DSP_TRIGGER_RISING);

    IntM1D SyncLine(Pins.GetNumPins(), -1);
    if (!UTL_GetSyncRefDestinationLine(SyncRef, Pins, SyncLine)) {
      if (!UTL_GetSyncRefSourceLine(SyncRef, Pins, SyncLine)) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("SyncRef", SyncRef));
        errors.push_back(UTL_ErrorValueInfo("Pins", Pins));
        std::stringstream msg;
        msg << "Failed to find valid sync reference line for the supplied SyncRef and Pins to the ConnectTrigger() API." << std::endl
            << "Possible common cause include, missing or invalid SyncReferenceTable context, invalid SyncRef name definition,"
            << " missing one or more Pins in the SyncRef definition, invalid PinType association for the pins, running out of sync line allocation.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, msg.str().c_str(), NO_SITES, errors, __FILE__, __LINE__);
        return;
      }
    }
    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins,
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK, Type, Event, SyncRef, SyncLine, UTL_VOID, UTL_VOID));
  }

  //----------------------------------------------------------------------------
  // Connect Trigger Internal
  //----------------------------------------------------------------------------
  void ConnectTriggerInternal(const PinML& Pins)
  {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins,
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK, DSP_TRIGGER_START, 
                                                                UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID)));
  }

  //-------------------------------------------------------------------------------------------------
  // Copied from UTL_DSP::DisconnectTrigger
  // Disconnects the currently connected trigger
  //-------------------------------------------------------------------------------------------------
  void DisconnectTrigger(const PinML& Pins, const DSPTriggerTypeS& Type)
  {
    dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
                         UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, Type, UTL_VOID, 
                                                        UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
  }

  //-------------------------------------------------------------------------------------------------
  // Get Real part of a complex capture
  //-------------------------------------------------------------------------------------------------
  FloatM1D GetRealArrayFromComplexCapture(const FloatM1D &complexData)
  {
    int size(complexData.GetSize(1));
    FloatM1D realArray(size/2);
    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      FloatS1D complexData1D = complexData[site];
      double *complexDataPtr, *complexDataPtrEnd = NULL;
      complexData1D.GetPointers(complexDataPtr, complexDataPtrEnd);

      FloatS1DRef realData1DRef = realArray[site];
      double *realDataPtr, *realDataPtrEnd = NULL;
      realData1DRef.GetPointers(realDataPtr, realDataPtrEnd);

      for (int idx(0); idx < size; ++idx) {
        if((idx & 1) == 0) {
          realDataPtr[idx/2] = complexDataPtr[idx];
        }
      }
    }
    return realArray;
  }

  //-------------------------------------------------------------------------------------------------
  // Get Real and Complex parts of a complex capture
  //-------------------------------------------------------------------------------------------------
  void GetIAndQArrayFromComplexCapture(const FloatM1D &inputData, FloatM1D &realArray, FloatM1D &complexArray)
  {
    int size(inputData.GetSize(1));
    realArray.Resize(size/2);
    complexArray.Resize(size/2);

    for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(sItr.GetValue());
      FloatS1D inputData1D = inputData[site];
      double *inputDataPtr, *inputDataPtrEnd = NULL;
      inputData1D.GetPointers(inputDataPtr, inputDataPtrEnd);

      FloatS1DRef realData1DRef = realArray[site];
      FloatS1DRef complexData1DRef = complexArray[site];
      double *realDataPtr, *realDataPtrEnd = NULL;
      double *complexDataPtr, *complexDataPtrEnd = NULL;
      realData1DRef.GetPointers(realDataPtr, realDataPtrEnd);
      complexData1DRef.GetPointers(complexDataPtr, complexDataPtrEnd);

      for (int idx(0); idx < size; ++idx) {
        if((idx & 1) == 0) {
          realDataPtr[idx/2] = inputDataPtr[idx];
        }
        else {
          complexDataPtr[idx/2] = inputDataPtr[idx];
        }
      }
    }
  }

  //-------------------------------------------------------------------------------------------------
  // class InternalTestWaveform
  //-------------------------------------------------------------------------------------------------
  class InternalTestWaveform
  {
  private:
    Core::HWContext &hwc;
    Core::Resource &rsrc;

  public: 

    // Constructor connects 100MHz internal test waveform
    InternalTestWaveform(Core::HWContext &hwc, Core::Resource &rsrc)
      : hwc(hwc), rsrc(rsrc)
    {
      Core::HWContext::ResourcePusher push(hwc, rsrc);
      WDSPSupport &suppRef(WDSPSupport::reference()); 
      WDSPSupport::wdspConnect connectMode = WDSPSupport::TEST_SQR_100MHZ;
      suppRef.Connect(hwc, connectMode);
      hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
    }

    // Destructor disconnects 100MHz internal test waveform
    ~InternalTestWaveform()
    {
      //disconnect 100MHz internal test waveform to all pins for this test
      Core::HWContext::ResourcePusher push(hwc, rsrc);
      WDSPSupport &suppRef(WDSPSupport::reference());  
      WDSPSupport::wdspConnect connectMode = WDSPSupport::TEST_SQR_100MHZ;
      suppRef.Disconnect(hwc, connectMode);  
      hwc.usDelay().wait(); // Changing the state of the input switches has a 40us settling time
    }
  };

  //-------------------------------------------------------------------------------------------------
  // InternalGain2X turn on/off GAIN_2X
  //-------------------------------------------------------------------------------------------------
  void InternalGain2X(Core::HWContext &hwc, bool enable)
  {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    unsigned gainBits(DIG_DSP_GAIN_2X_WE);
    if (enable)
      gainBits |= DIG_DSP_GAIN_2X;
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DIG_DSP, gainBits);        
    }
  }

  //----------------------------------------------------------------------------
  // Copied from UTL_RF32_PR_ENVELOPE_POWER::Write
  // Sets up the tester to perform an envelope power measurement.
  //----------------------------------------------------------------------------
  void SetMeasureEnvelopePower(const PinML& Pins, const UnsignedS& Window, const UnsignedS& Hold, const UnsignedS& Ratio)
  {
    unsigned short num_pins = Pins.GetNumPins();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, Pins, UnsignedM1D(num_pins, (unsigned int)Window)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, Pins, UnsignedM1D(num_pins, (unsigned int)Hold)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, Pins, UnsignedM1D(num_pins, (unsigned int)Ratio)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, Pins, BoolM1D(num_pins, true)));
  }
  
  //----------------------------------------------------------------------------
  // Copied from UTL_RF32_PR_ENVELOPE_POWER::Write
  // Sets up the tester to perform an envelope power measurement.
  // SPECIAL CASE USED FOR NEGATIVE TEST PASSING RATIO DIFFERENT PER PIN.
  // Use the const UnsignedS& Ratio (above) for normal use. 
  //----------------------------------------------------------------------------
  void SetMeasureEnvelopePower(const PinML& Pins, const UnsignedS& Window, const UnsignedS& Hold, const UnsignedM1D& Ratio)
  {
    unsigned short num_pins = Pins.GetNumPins();
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, Pins, UnsignedM1D(num_pins, (unsigned int)Window)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, Pins, UnsignedM1D(num_pins, (unsigned int)Hold)));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, Pins, Ratio));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, Pins, BoolM1D(num_pins, true)));
  }
  
  //----------------------------------------------------------------------------
  // Copied from UTL_DSP::SetEnvelopeTriggerLevel()
  // Sets the levels used by the WDSP envelope detection trigger.
  // When the signal envelope exceeds the specified threshold level, the trigger fires.
  //----------------------------------------------------------------------------
  void SetEnvelopeTriggerLevel(const PinML& Pins, const FloatM& ThresholdLevelInDbm, const FloatS& EnvelopeFilterParam,
                               const DSPTriggerEventS& Event, const FloatM& RfCalfactors, const BoolS& FilterTypeFrequency)
  {
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, Pins, 
                                 UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK, Event,
                                 ThresholdLevelInDbm, EnvelopeFilterParam, RfCalfactors, FilterTypeFrequency, false)));
  }

  //----------------------------------------------------------------------------
  void GenerateRampData(const PinML &pinML, unsigned numOfSamplesPerPeriod, unsigned numOfPeriods, double minAmplitude, double maxAmplitude, bool isComplex, FloatM2D &data)
  {
    double amplitude(maxAmplitude - minAmplitude);
    double stepSize(amplitude/(numOfSamplesPerPeriod-1));
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);
    int numPins(pinML.GetNumPins());

    unsigned M2DLoadedSize = 0;
    M2DLoadedSize = (numOfPeriods*numOfSamplesPerPeriod);
    if (isComplex) 
      M2DLoadedSize *= 2;

    data.Resize(numPins, M2DLoadedSize);

    for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {   
      SITE site((*pItr).GetSite());
      FloatS2DRef dataS2D(data[site]);
      double *dataPtr, *dataPtrEnd;
      dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]
      
      int pin_index((*pItr).GetPinIndex());
      dataPtr += (pin_index * M2DLoadedSize);
      if (!isComplex) {
        for (unsigned period(0); period < numOfPeriods; ++period)
        {
          for (unsigned sample(0); sample < numOfSamplesPerPeriod; ++sample)
          {
            dataPtr[sample+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*sample);
            //std::cout << dataPtr[sample+(period*numOfSamplesPerPeriod)] << std::endl;
          }
        }
      }
      else { // Complex data
        for (unsigned period(0); period < numOfPeriods; ++period)
        {
          for (unsigned sample(0); sample < (numOfSamplesPerPeriod*2); sample+=2)
          {
            dataPtr[sample+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*(sample/2));
            if(sample < numOfSamplesPerPeriod)
              dataPtr[(sample+1)+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*((sample/2)+(numOfSamplesPerPeriod/2)));
            else
              dataPtr[(sample+1)+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*((sample/2)-(numOfSamplesPerPeriod/2)));
            //std::cout << dataPtr[sample+(period*numOfSamplesPerPeriod)] <<  "          " << data[site][pin_index][(sample+1)+(period*numOfSamplesPerPeriod)] << std::endl;
          }
        }
      }
    }
  }

  //----------------------------------------------------------------------------
  void GenerateTriangleData(const PinML &pinML, unsigned numOfSamplesPerPeriod, unsigned numOfPeriods, double minAmplitude, double maxAmplitude, bool isComplex, FloatM2D &data)
  {
    double amplitude(maxAmplitude - minAmplitude);
    double stepSize(amplitude/((numOfSamplesPerPeriod)/2));
    utl_IPinML iPins = UTL_GetInternalPinML(pinML);
    int numPins(pinML.GetNumPins());

    unsigned M2DLoadedSize(numOfPeriods*numOfSamplesPerPeriod);
    if (isComplex)
      M2DLoadedSize *= 2;
    data.Resize(numPins, M2DLoadedSize);

    for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {   
      SITE site((*pItr).GetSite());
      FloatS2DRef dataS2D(data[site]);
      double *dataPtr, *dataPtrEnd;
      dataS2D.GetPointers(dataPtr, dataPtrEnd); // much faster than using dataS2D[pdx][idx]

      int pin_index((*pItr).GetPinIndex());
      dataPtr += (pin_index * M2DLoadedSize);

      if (!isComplex) {
        for (unsigned period(0); period < numOfPeriods; ++period)
        {
          for (unsigned sample(0); sample < numOfSamplesPerPeriod; ++sample)
          {
            if (sample < numOfSamplesPerPeriod/2)
              dataPtr[sample+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*sample);
            else
              dataPtr[sample+(period*numOfSamplesPerPeriod)] = maxAmplitude - (stepSize*(sample-(numOfSamplesPerPeriod/2))) ;
            //std::cout << dataPtr[sample+(period*numOfSamplesPerPeriod)] << std::endl;
          }
        }
      }
      else { // Complex data
        for (unsigned period(0); period < numOfPeriods; ++period)
        {
          for (unsigned sample(0); sample < (numOfSamplesPerPeriod*2); sample+=2)
          {
            if (sample < numOfSamplesPerPeriod) {
              dataPtr[sample+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*(sample/2));
              dataPtr[(sample+1)+(period*numOfSamplesPerPeriod)] = maxAmplitude - (stepSize*((sample/2))); 
            }
            else {
              dataPtr[sample+(period*numOfSamplesPerPeriod)] = maxAmplitude - (stepSize*((sample/2)-(numOfSamplesPerPeriod/2)));
              dataPtr[(sample+1)+(period*numOfSamplesPerPeriod)] = minAmplitude + (stepSize*((sample/2)-(numOfSamplesPerPeriod/2)));        
            }
            //std::cout << dataPtr[sample+(period*numOfSamplesPerPeriod)] <<  "          " << data[site][pin_index][(sample+1)+(period*numOfSamplesPerPeriod)] << std::endl;
          }
        }
      }
    }
  }

  //----------------------------------------------------------------------------
  double GetExpectedMeasuredPower(const PinM &pinM, const FloatM2D &dataM2DAct, const int pinIndex, const SITE site, const UTL_COMPLEX_OR_REAL &complexOrReal, const unsigned powerWindowSize, const unsigned holdoff, const unsigned powerDecimation)
  {
    double power(0);
    const double normalizationFactor = 1073709056.25; // square of the max sample value (65535/2)^2
    utl_IPinML ipins = UTL_GetInternalPinML(pinM);
    utl_IPinMLIter pinIter = ipins.Begin();
    double *ptr_start, *ptr_stop;
    auto tmpRef(dataM2DAct[site][pinIndex]);
    tmpRef.GetPointers(ptr_start, ptr_stop);

    // Legal Power decimation values are 1, 2, or 4
    if ((powerDecimation != 1) && (powerDecimation != 2) && (powerDecimation != 4)) {
      std::cout << "Error in GetExpectedMeasuredPower(): Power Decimation of " << powerDecimation << " is not a legal value\n"
                << "Legal values are 1, 2, or 4\n";
      return -1;
    }

    // make vector of vectors of points.
    // single vector for real capture
    // two vectors for complex (I and Q)

    std::vector<double> iData;
    std::vector<double> qData;

    if (complexOrReal == UTL_REAL) {
      for (; ptr_start != ptr_stop; ++ptr_start) {
        iData.push_back(*ptr_start);
      }

      if ((powerWindowSize + holdoff) > iData.size()) { // Holdoff + Window Size must be less than or equal to the capture size 
        std::cout << "Error in GetExpectedMeasuredPower(): Power window size + holdoff (" << (powerWindowSize + holdoff) << ") must be less than the capture size (" << iData.size() << "). \n";
        return -1;
      }
#if 1
      for(unsigned i(holdoff); i < (powerWindowSize + holdoff); ++i) {
        power += iData[i] * iData[i];
      }
#else
      for(unsigned i(holdoff); i < (((powerWindowSize + holdoff)*powerDecimation)); i += powerDecimation) {
        power += iData[i] * iData[i];
        //std:: cout << "iData[" << i << "] = " << iData[i] << std::endl;
      }
#endif
    }
    else { // complex
      for (unsigned ii(0); ptr_start != ptr_stop; ++ptr_start, ++ii) {
        if ((ii & 1) == 0) { // iData
          iData.push_back(*ptr_start);
        }
        else { // qData
          qData.push_back(*ptr_start);
        }
      }

      if ((powerWindowSize + holdoff) > iData.size()) { // Holdoff + Window Size must be less than or equal to the capture size 
        std::cout << "Error in GetExpectedMeasuredPower(): Power window size + holdoff (" << (powerWindowSize + holdoff) << ") must be less than the capture size (" << iData.size() << "). \n";
        return -1;
      }
#if 1
      for(unsigned i(holdoff); i < (powerWindowSize + holdoff); ++i) {
        power += (iData[i] * iData[i]) + (qData[i] * qData[i]);
      }
#else
      for(unsigned i(holdoff); i < (((powerWindowSize + holdoff)*powerDecimation)); i += powerDecimation) {
        power += iData[i] * iData[i];
        //std:: cout << "iData[" << i << "] = " << iData[i] << std::endl;
      }
#endif

    }

    // The WDSP_DIG_PR_ENVELOPE_POWER property returns a normalized power val 
    double normalizedVal = (power/(DIG_MEMDAT_VAL_LSB*DIG_MEMDAT_VAL_LSB)) / normalizationFactor;
    return (normalizedVal / powerWindowSize);    
  }

  //----------------------------------------------------------------------------
  // Enable/Disable the Pattern Generator
  //----------------------------------------------------------------------------

  bool EnablePatternGenerator(Core::HWContext &hwc, unsigned rate, bool utpSynchronous, bool pwrMeasureTest)
  {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());
    uint32_t digControlRateVal(0);
    uint32_t digTestAuxRateVal(0);
    bool disable(false);

    // DIG_CONTROL.PATGEN_RATE and DIG_TEST_AUX.PATGEN_RATE_EXT
    // Specifies the rate at which the Pattern Generator Address Generator increments in units of JESD (Sailboat DSP datapath) clock cycles.
    // digControlRateVal digTestAuxRateVal
    // 0                 0                 Address Generator increments by 1 every clock cycle.
    // X                 1                 Address Generator increments by 1 every    2 clock cycles.
    // X                 2                 Address Generator increments by 1 every    4 clock cycles.
    // X                 3                 Address Generator increments by 1 every    8 clock cycles.
    // X                 4                 Address Generator increments by 1 every   16 clock cycles.
    // 1                 0                 Address Generator increments by 1 every   32 clock cycles.
    // 2                 0                 Address Generator increments by 1 every   64 clock cycles.
    // 3                 0                 Address Generator increments by 1 every  128 clock cycles.
    // X                 5                 Address Generator increments by 1 every  256 clock cycles.
    // X                 6                 Address Generator increments by 1 every  512 clock cycles.
    // X                 7                 Address Generator increments by 1 every 1024 clock cycles.

    switch(rate) {
      case 0: // Off
        disable = true;
        break;
      case 1: 
        digControlRateVal = 0x0;
        break;
      case 2: 
        digTestAuxRateVal = 0x1;
        break;
      case 4: 
        digTestAuxRateVal = 0x2;
        break;
      case 8: 
        digTestAuxRateVal = 0x3;
        break;
      case 16: 
        digTestAuxRateVal = 0x4;
        break;
      case 32: 
        digControlRateVal = 0x1;
        break;
      case 64: 
        digControlRateVal = 0x2;
        break;
      case 128: 
        digControlRateVal = 0x3;
        break;
      case 256: 
        digTestAuxRateVal = 0x5;
        break;
      case 512: 
        digTestAuxRateVal = 0x6;
        break;
      case 1024: 
        digTestAuxRateVal = 0x7;
        break;
      default:
        std::cout << "In EnablePatternGenerator(), Rate " << rate << " is Invalid!\n Valid rates are 0(off), 1, 2, 4, 8, 16, 32, 64, 128, 256, 512 and 1024.\n";
        return false;
    }

    uint32_t digControlRegData(DIG_CONTROL_PATGEN_SYNC_WE | DIG_CONTROL_PATGEN_RATE_WE | DIG_CONTROL_PATGEN_EN_WE);
    uint32_t digTestAuxRegData(DIG_TEST_AUX_PWR_MEASURE_TEST_WE | DIG_TEST_AUX_PATGEN_RATE_EXT_WE);

    if ( !disable ) {
      // Ensure other Test Data Sources (DDS and Ramp) are disabled when enabling the PatGen.
      digControlRegData |= (DIG_CONTROL_TEST_DDS_EN_WE | DIG_CONTROL_TEST_RAMP_EN_WE | DIG_CONTROL_PATGEN_EN | (digControlRateVal << DIG_CONTROL_PATGEN_RATE_OFFSET));
      if ( utpSynchronous )
        digControlRegData |= DIG_CONTROL_PATGEN_SYNC;

      digTestAuxRegData |= (digTestAuxRateVal << DIG_TEST_AUX_PATGEN_RATE_EXT_OFFSET);
      if ( pwrMeasureTest )
        digTestAuxRegData |= DIG_TEST_AUX_PWR_MEASURE_TEST;
    }

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DIG_TEST_AUX, digTestAuxRegData);
      reg.write(DIG_CONTROL, digControlRegData);
    }
    return true;
  }

  //----------------------------------------------------------------------------
  struct EnvelopeTriggerTestStruct
  {
    unsigned AdcDec;
    unsigned FpgaDecStages;
    unsigned PowerDecStages;
    UTL_COMPLEX_OR_REAL ComplexOrReal;
    DSPTriggerEventS RiseOrFall;
    unsigned Window;
    double Threshold;
    unsigned PowerWindow;
    unsigned Holdoff;
    double ExpectedFirstSample;
    double TriggerDelay;

    // Constructor
    EnvelopeTriggerTestStruct(unsigned AdcDec,
        unsigned FpgaDecStages,
        unsigned PowerDecStages,
        UTL_COMPLEX_OR_REAL ComplexOrReal,
        DSPTriggerEventS RiseOrFall,
        unsigned Window,
        double Threshold,
        unsigned PowerWindow,
        unsigned Holdoff,
        double ExpectedFirstSample,
        double TriggerDelay) :
      AdcDec(AdcDec), 
      FpgaDecStages(FpgaDecStages), 
      PowerDecStages(PowerDecStages), 
      ComplexOrReal(ComplexOrReal), 
      RiseOrFall(RiseOrFall), 
      Window(Window), 
      Threshold(Threshold), 
      PowerWindow(PowerWindow), 
      Holdoff(Holdoff), 
      ExpectedFirstSample(ExpectedFirstSample),
      TriggerDelay(TriggerDelay)
    {}
  };

  //----------------------------------------------------------------------------
  struct PowerMeasurementStruct
  {
    unsigned AdcDecimation;
    unsigned FpgaDecimation;
    unsigned PowerDecimation;

    // Constructor
    PowerMeasurementStruct(unsigned AdcDecimation,
        unsigned FpgaDecimation,
        unsigned PowerDecimation) :
      AdcDecimation(AdcDecimation), 
      FpgaDecimation(FpgaDecimation), 
      PowerDecimation(PowerDecimation)
    {}
  };

  //consants used in methods below
  unsigned const fpgaScaleForDbm(4096);
  double const convert2milliWatt(0.001);

  double ConvertEnvelopeTriggerSamplesToSecs(unsigned samples, double sampleRate, unsigned powerDecimation)
  {
    return (double(samples) / (sampleRate / double(powerDecimation)));
  }

  unsigned ConvertEnvelopeTriggerSecsToSamples(double secs, double sampleRate, unsigned powerDecimation)
  {
    return ((secs * (sampleRate / powerDecimation)) + 0.5);
  }

  uint32_t ConvertdBmToFwVal(double thresholdLevelInDbm)
  {
    return (static_cast<uint32_t>((((pow(10, (thresholdLevelInDbm/ 10.0)) * convert2milliWatt) / (SEG1::SAIL::DIG_MEMDAT_VAL_LSB * SEG1::SAIL::DIG_MEMDAT_VAL_LSB)) / 4096)));    
  }

  double ConvertAccumatedPowerTodBm(double vpeakSquared)
  {
    return (10 * log10(((vpeakSquared + 1.0e-21)) * 1000));  // add 1.0e-21 to avoid log10(0) NaN error
  }

  //----------------------------------------------------------------------------
  bool AverageArbitraryValues(const PinML &pinML, const bool isComplex, const int loopCount, const int numAverages, 
                              const std::vector<LoadCapMemArbData> &loadMemArbData,  
                              FloatM2D &averagedDataM2D)
  {
    IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

    const double validMin((short)0x8000 * SEG1::SAIL::DIG_MEMDAT_VAL_LSB); // -1.0190848
    const double validMax((short)0x7FFF * SEG1::SAIL::DIG_MEMDAT_VAL_LSB); //  1.0190537

    // Initialize the averaged data
    int numPins(pinML.GetNumPins());
    averagedDataM2D.Resize(numPins, 0);

    // Verify that there is enough data to average
    CHECK(loopCount*numAverages == loadMemArbData.size());
    if(loopCount*numAverages != loadMemArbData.size())
      return false;

    // Verify that the number of samples to average is the same for all voltages
    unsigned minSamples(UINT_MAX), maxSamples(0);
    for(auto d : loadMemArbData) {
      minSamples = d.numSamples < minSamples ? d.numSamples : minSamples;
      maxSamples = d.numSamples > maxSamples ? d.numSamples : maxSamples;
    }
    CHECK(minSamples == maxSamples);
    if(minSamples != maxSamples)
      return false;

    // Resize the averaged data
    int samplesPerAverage(isComplex ? 2*minSamples : minSamples);

    // Get the average factor
    double averageFactor(1.0/numAverages); // use factor rather than divisor for speed

    std::ostringstream msg;
    msg << "AverageArbitraryValues"
        << " pinML " << pinML 
        << " numPins " << numPins
        << " isComplex " << isComplex
        << " numSamples " << minSamples
        << " samplesPerAverage " << samplesPerAverage
        << " numAverages " << numAverages
        << " loopCount " << loopCount
        << " resize " << (samplesPerAverage*loopCount);
    ExecutionTime executionTime(msg.str());

    averagedDataM2D.Resize(numPins, samplesPerAverage*loopCount, 0.0);

    utl_IPinML iPins(UTL_GetInternalPinML(pinML));
    for(utl_IPinMLIter pItr = iPins.Begin(); !pItr.End(); ++pItr) {
      int pin_index((*pItr).GetPinIndex());
      SITE site((*pItr).GetSite());
      FloatS2DRef dataS2D(averagedDataM2D[site]);
      double *dataPtr, *dataPtrEnd;
      dataS2D.GetPointers(dataPtr, dataPtrEnd);
      double *dataPtrPin(dataPtr);
      dataPtrPin += (pin_index * samplesPerAverage * loopCount);

      // Accumulate the sums of the data for each loop
      #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
      int sampleOffset(0);
      #endif
      int loadMemArbDataIdxOffset(0);
      for(int loop(0); loop < loopCount; ++loop) {
        double *dataPtrLoop(dataPtrPin + loop*samplesPerAverage);
        for(int avg(0); avg < numAverages; ++avg) {
          double *dataPtrAvg(dataPtrLoop);
          auto d(loadMemArbData[loadMemArbDataIdxOffset+avg]);
          double vi(d.vi);
          double vq(d.vq);
          double iStep(d.iStep);
          double qStep(d.qStep);
          unsigned holdCount(d.holdCount);

          // If iStep or qStep are non-zero values then need to use the step values
          // to generate a ramp with numSamples starting at vi or vq value.

          double wrapRampValI(0.0);
          double wrapRampValQ(0.0);
          if (iStep > 0) {
            wrapRampValI = validMax - validMin;
          }
          else if (iStep < 0) {
            wrapRampValI = validMin - validMax;
          }
          if (qStep > 0) {
            wrapRampValQ = validMax - validMin;
          }
          else if (qStep < 0) {
            wrapRampValQ = validMin - validMax;
          }
     
          double tempI(vi);
          double tempQ(vq);
          double offsetI(0);
          double offsetQ(0);
          for(int idx(0); idx < minSamples; ++idx) 
          {
            // Calculate voltage based on starting val and step and holdCount
            // Keep the same voltage for holdCount 
            if ((idx % holdCount) == 0) {
              tempI = (vi + (idx * iStep) - offsetI);
              tempQ = (vq + (idx * qStep) - offsetQ);
            }

            if (isComplex) {

              // if iStep is non-zero then create a ramp that wraps.
              if (iStep > 0) { // positive ramp
                if (tempI > validMax) { // repeat ramp from min value if reached max value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              else if (iStep < 0) { // negative ramp
                if (tempI < validMin) { // repeat ramp from max value if reached min value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              
              // if qStep is non-zero then create a ramp that wraps.
              if (qStep > 0) { // positive ramp
                if (tempQ > validMax) { // repeat ramp from min value if reached max value
                  tempQ -= wrapRampValQ;
                  offsetQ += wrapRampValQ;
                }
              }
              else if (qStep < 0) { // negative ramp
                if (tempQ < validMin) { // repeat ramp from max value if reached min value
                  tempQ -= wrapRampValQ;
                  offsetQ += wrapRampValQ;
                }
              }
              #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
              std::cout << "AAV pin_index " << pin_index 
                        << " isComplex " << isComplex 
                        << " loop " << loop 
                        << " avg " << avg 
                        << " idx " << idx 
                        << " rawi 0x" << std::hex << convertDouble2AdcShort(tempI) << std::dec
                        << " vi " << convertAdcShort2Double(convertDouble2AdcShort(tempI)) 
                        << " rawq 0x" << std::hex << convertDouble2AdcShort(tempQ) << std::dec
                        << " vq " << convertAdcShort2Double(convertDouble2AdcShort(tempQ)) 
                        << std::endl;
              #endif
              *dataPtrAvg++ += convertAdcShort2Double(convertDouble2AdcShort(tempI));
              *dataPtrAvg++ += convertAdcShort2Double(convertDouble2AdcShort(tempQ));
            }
            else {

              // if iStep is non-zero then create a ramp that wraps.
              if (iStep > 0) { // positive ramp
                if (tempI > validMax) { // repeat ramp from min value if reached max value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              else if (iStep < 0) { // negative ramp
                if (tempI < validMin) { // repeat ramp from max value if reached min value
                  tempI -= wrapRampValI;
                  offsetI += wrapRampValI;
                }
              }
              #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
              std::cout << "AAV pin_index " << pin_index 
                        << " isComplex " << isComplex 
                        << " loop " << loop 
                        << " avg " << avg 
                        << " idx " << idx 
                        << " raw 0x" << std::hex << convertDouble2AdcShort(tempI) << std::dec
                        << " v " << convertAdcShort2Double(convertDouble2AdcShort(tempI)) 
                        << std::endl;
              #endif
              *dataPtrAvg++ += convertAdcShort2Double(convertDouble2AdcShort(tempI));
            }
          }
        } // for avg

        // Compute the average of the data
        double *dataPtrAvg(dataPtrLoop);
        for(int idx(0); idx < minSamples; ++idx) {
          if (isComplex) {
            #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
            std::cout << "AAV pin_index " << pin_index 
                      << " sampleOffset " << sampleOffset++
                      << " isComplex " << isComplex 
                      << " loop " << loop 
                      << " idx " << idx 
                      << " avg vi " << ((*dataPtrAvg) * averageFactor);
            #endif
            *dataPtrAvg++ *= averageFactor;

            #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
            std::cout << " avg vq " << ((*dataPtrAvg) * averageFactor) 
                      << std::endl;
            #endif
            *dataPtrAvg++ *= averageFactor;
          }
          else {
            #ifdef DEBUG_CAPTURE_MEMORY_ARBITRARY
            std::cout << "AAV pin_index " << pin_index 
                      << " sampleOffset " << sampleOffset++
                      << " isComplex " << isComplex 
                      << " loop " << loop 
                      << " idx " << idx 
                      << " avg v " << ((*dataPtrAvg) * averageFactor) 
                      << std::endl;
            #endif
            *dataPtrAvg++ *= averageFactor;
          }
        }

        // Increment for the next loop
        loadMemArbDataIdxOffset += numAverages;

      } // for loop
    } // for pin

    #if 0
    std::ostringstream filename;
    filename << "/tmp/AverageArbitraryValues_"
             << "isComplex_" << isComplex << "_"
             << CpuTickTime::readCpuClockCount()
             << ".csv";
    std::cout << "Dumping " << filename.str() << std::endl;
    DumpCapture(averagedDataM2D, filename.str().c_str());
    #endif

    return true;
  }

  //----------------------------------------------------------------------------
  // Enable/Disable the Test DDS Sine Generator
  // - N.B. the ClockSubsystem must be programmed to the desired setup before calling this method
  //----------------------------------------------------------------------------

  bool SetDDSSineGenerator(Core::HWContext &hwc, bool enable, double freq)
  {
    Core::Resource rsrc(hwc.getResource());
    Core::Register &reg(hwc.getRegister());

    if ( freq < 0 ) {
        std::cout << "In SetDDSSineGenerator(), Freq " << freq << " is Invalid!" << std::endl;
        return false;
    }

    // Ensure other Test Data Sources (PatGen and Ramp) are disabled when enabling the DDS.
    uint32_t digControlRegData(DIG_CONTROL_TEST_DDS_EN_WE | DIG_CONTROL_PATGEN_EN_WE | DIG_CONTROL_TEST_RAMP_EN_WE);
    if ( enable ) {
      digControlRegData |= DIG_CONTROL_TEST_DDS_EN;
    }

    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      uint32_t phase_inc(0);

      if ( 0 < freq ) {
        static const WDSPDDSSupport &dds_suppRef(WDSPDDSSupport::reference());
        static const WDSPHMCSupport &hmcRef(WDSPHMCSupport::reference());

        // Determine Fjesd = Fadc / fpgaClkDiv

        double fadc(0.0);
        {
          Core::HWContext::ResourcePusher push(hwc, *segItr);
          WDSPDDSSupport::wdspDDSErr dds_rc = dds_suppRef.getFrequency(hwc, WDSPDDSSupport::digDDS, fadc);
          if ( WDSPDDSSupport::ddsSuccess != dds_rc ) {
            std::cout << "In SetDDSSineGenerator() for " << *segItr
                      << ",\n    Failed to determine Fadc; WDSPDDSSupport.getFrequency() returned " << dds_rc << std::endl;
            return false;
          }
          if ( fadc <= 0.0 ) {
            std::cout << "In SetDDSSineGenerator() for " << *segItr
                      << ",\n    Unsupported Fadc = " << fadc << std::endl;
            return false;
          }
        }

        uint16_t fpgaClkDiv(0);
        {
          Core::HWContext::ResourcePusher push(hwc, *segItr);
          bool hmc_rc = hmcRef.GetFpgaClkDivRatio(hwc, fpgaClkDiv); 
          if ( false == hmc_rc ) {
            std::cout << "In SetDDSSineGenerator() for " << *segItr
                      << ",\n    Failed to determine fpgaClkDiv; WDSPHMCSupport.GetFpgaClkDivRatio() returned " << hmc_rc << std::endl;
            return false;
          }
          if ( 0 == fpgaClkDiv ) {
            std::cout << "In SetDDSSineGenerator() for " << *segItr
                      << ",\n    Unsupported fpgaClkDiv = " << fpgaClkDiv << std::endl;
            return false;
          }
        }

        double fjesd(fadc / fpgaClkDiv);

        // Determine phase_inc = (freq / Fjesd) * (2 ^ 30)
        double dphase_inc = freq / fjesd;
        dphase_inc *= 1073741824.0;  // 1073741824 = 0x40000000 = (1 << 30) = pow(2, 30);
        phase_inc = static_cast<uint32_t>(dphase_inc);

        if ( phase_inc & ~DIG_TEST_DDS_CTL_PHASE_INC ) {
          std::cout << "In SetDDSSineGenerator() for " << *segItr
                    << ",\n    Fs " << freq << " is not achievable at current Fjesd setting (" << fjesd << ")!" << std::endl;
          std::cout << "    Fadc: " << fadc << ", fpgaClkDiv: " << fpgaClkDiv << std::endl;
          return false;
        }
      }
      uint32_t digTestDdsRegData(DIG_TEST_DDS_CTL_PHASE_INC_WE | (phase_inc << DIG_TEST_DDS_CTL_PHASE_INC_OFFSET));

      reg.setResource(*segItr);
      reg.write(DIG_TEST_DDS_CTL, digTestDdsRegData);
      reg.write(DIG_CONTROL, digControlRegData);
    }
    return true;
  }

  //----------------------------------------------------------------------------
  class LoadCaptureMemoryM1D : public LoadCaptureMemoryBase
  {
  public:
    LoadCaptureMemoryM1D(const PinML &pinML, const LoadCapMemArbData &loadCapMemArbData, const bool isComplex, FloatM1D &dataM1DLoaded) : 
      LoadCaptureMemoryBase()
    {
      IMPORT_UT_CONTEXT(); // This allows us to use CHECK macros

      // Perform simple, non-time consuming statements before declaring ExecutionTime
      int numPins(pinML.GetNumPins());
      CHECK(numPins == 1);
      unsigned memdat_p(0);
      unsigned ddcFactor(isComplex ? 2 : 1);
      u_int64_t maxSamples(GetMaxSamples(isComplex));

      double    vi        (loadCapMemArbData.vi);
      double    vq        (loadCapMemArbData.vq);
      u_int64_t numSamples(loadCapMemArbData.numSamples);
      double    iStep     (loadCapMemArbData.iStep);
      double    qStep     (loadCapMemArbData.qStep);
      int       holdCount (loadCapMemArbData.holdCount);

      // If iStep or qStep are non-zero values then need to use the step values
      // to generate a ramp with numSamples starting at vi or vq value.
      double wrapRampValI(0.0), wrapRampValQ(0.0);

      if (iStep > 0)
        wrapRampValI = validMax - validMin;
      else if (iStep < 0)
        wrapRampValI = validMin - validMax;

      if (qStep > 0)
        wrapRampValQ = validMax - validMin;
      else if (qStep < 0)
        wrapRampValQ = validMin - validMax;

      u_int64_t dataM1DLoadedSize(ddcFactor*numSamples); // 2x because I data is even index and Q data is odd index
      u_int64_t realOddCorrection(((!isComplex) && (numSamples & 1)) ? 1 : 0); // For real 2 vectors per memory location plus 1 for odd size
      u_int64_t rawDataSize((numSamples / (isComplex ? 1 : 2)) + realOddCorrection); // FIXME think about this

      CHECK(holdCount > 0);
      CHECK((validMin <= vi) && (validMax >= vi));
      if (isComplex)
        CHECK((validMin <= vq) && (validMax >= vq));

      CHECK(numSamples        <= MAX_READ_SAMPLES); // 2GB - 1
      CHECK(dataM1DLoadedSize <= MAX_READ_SAMPLES); 

      std::ostringstream msg;
      msg << "LoadCaptureMemoryM1D"
          << " pinML " << pinML
          << " numSamples " << numSamples
          << " maxSamples " << maxSamples
          << " MAX_READ_SAMPLES " << MAX_READ_SAMPLES
          << " dataM1DLoadedSize " << dataM1DLoadedSize
          << " rawDataSize " << rawDataSize;

      ExecutionTime executionTime(msg.str());

      // Perform complex, time consuming statements after declaring ExecutionTime
      dataM1DLoaded.Resize(dataM1DLoadedSize);

      Cosmos::ArrayOfInt rawData(rawDataSize); 
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      utl_IPinML ipins(UTL_GetInternalPinML(pinML));

      // Load sequence to MEMDAT and fill dataM1DLoaded
      for (utl_IPinMLIter pItr(ipins.Begin()); !pItr.End(); ++pItr) {
        SITE site((*pItr).GetSite());
        int pin_index((*pItr).GetPinIndex());
        CHECK(pin_index == 0);
        utl_PinSRec const &pinSRec(*pItr);
        FloatS1DRef dataS1DRef(dataM1DLoaded[site]);
        double *dataPtr, *dataPtrEnd;
        dataS1DRef.GetPointers(dataPtr, dataPtrEnd); 
        CHECK(dataPtr != NULL);
        unsigned rawdataIdx(0);

        double tempI(vi); 
        double tempQ(vq);
        double offsetI(0.0);
        double offsetQ(0.0);
        for (unsigned idx(0); idx < numSamples; ++idx) {

          // Calculate voltage based on starting val and step and holdCount
          // Keep the same voltage for holdCount 
          if ((idx % holdCount) == 0) {
            tempI = (vi + (idx * iStep) - offsetI);
            tempQ = (vq + (idx * qStep) - offsetQ);
          }

          if (isComplex) {

            // if iStep is non-zero then create a ramp that wraps.
            if (iStep > 0) { // positive ramp
              if (tempI > validMax) { // repeat ramp from min value if reached max value
                tempI -= wrapRampValI;
                offsetI += wrapRampValI;
              }
            }
            else if (iStep < 0) { // negative ramp
              if (tempI < validMin) { // repeat ramp from max value if reached min value
                tempI -= wrapRampValI;
                offsetI += wrapRampValI;
              }
            }
              
            // if qStep is non-zero then create a ramp that wraps.
            if (qStep > 0) { // positive ramp
              if (tempQ > validMax) { // repeat ramp from min value if reached max value
                tempQ -= wrapRampValQ;
                offsetQ += wrapRampValQ;
              }
            }
            else if (qStep < 0) { // negative ramp
              if (tempQ < validMin) { // repeat ramp from max value if reached min value
                tempQ -= wrapRampValQ;
                offsetQ += wrapRampValQ;
              }
            }
              
            short convertedI = convertDouble2AdcShort(tempI);
            short convertedQ = convertDouble2AdcShort(tempQ);

            rawData[rawdataIdx] = ((convertedQ << 16) | (convertedI & 0xFFFF));
            *dataPtr = convertAdcShort2Double(convertedI);
            ++dataPtr;
            *dataPtr = convertAdcShort2Double(convertedQ);
          }
          else {

            // if iStep is non-zero then create a ramp that wraps.
            if (iStep > 0) { // positive ramp
              if (tempI > validMax) { // repeat ramp from min value if reached max value
                tempI -= wrapRampValI;
                offsetI += wrapRampValI;
              }
            }
            else if (iStep < 0) { // negative ramp
              if (tempI < validMin) { // repeat ramp from max value if reached min value
                tempI -= wrapRampValI;
                offsetI += wrapRampValI;
              }
            }

            short convertedI = convertDouble2AdcShort(tempI);

            if((rawdataIdx & 1) == 0) {
              rawData[rawdataIdx/2]  = convertedI & 0xFFFF;
            }
            else {
              rawData[rawdataIdx/2] |= convertedI << 16;
            }
            *dataPtr = convertAdcShort2Double(convertedI);
          }
          ++rawdataIdx;
          ++dataPtr;
        }
        reg.setResource(pinSRec.GetTesterBusResourceItem());
        reg.write   (DIG_MEMDAT_P, memdat_p /* memAddr */);
        reg.dmaWrite(DIG_MEMDAT, rawData);
      }
    }
  };

  //----------------------------------------------------------------------------
  // Get the max capture time per trigger.
  // Pass this value exactly (without fudge factor) to UTL_DSP_PR_CAPTURE_STATUS.
  // It has the logic to retry if capture is not complete.
  // This helper needs to be kept in sync with reddragon_write.cpp helper GetMaxCaptureTimePerTrigger
  double GetMaxCaptureTimePerTrigger(const PinML &pins, bool isDdc, bool isUtpSync,
                                     unsigned long samples, unsigned averages, double effectiveSampleRate)
  {
    unsigned numPins(pins.GetNumPins());
    UTL_DSP_CALC_CAPTURE_TIME_STRUCT calcCaptureTimeStruct(isDdc, isUtpSync, samples, averages, effectiveSampleRate);
    calcCaptureTimeStruct.DigitizerCaptureTimeSec.Resize(numPins, 0.0);
    dspPM->WriteProperty(UTL_DSP_PR_CALC_CAPTURE_TIME, pins, calcCaptureTimeStruct);

    // Get the max capture time
    double maxCaptureTime(0.0);
    const utl_IPinML& i_pins(UTL_GetInternalPinML(pins));
    utl_IPinMLIter i_pins_itr;
    utl_IRFloatM1DIter i_time(calcCaptureTimeStruct.DigitizerCaptureTimeSec, i_pins_itr);
    for (i_pins_itr = i_pins.Begin(); !i_pins_itr.End(); ++i_pins_itr)
      maxCaptureTime = std::max(maxCaptureTime, *i_time);
    return maxCaptureTime;
  }

  //----------------------------------------------------------------------------
  bool IsNcoOn(const PinML &pinML)
  {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    const utl_IPinML ipinml = UTL_GetInternalPinML(pinML);
    Core::Resource rsrc(ipinml.GetFilteredTesterBusResource());

    unsigned int ddcCtrlAddr(0);  
    bool isNcoOn(false);
    for (Core::RsrcItemIter rsrcItr(rsrc); !rsrcItr.atEnd(); ++rsrcItr) {
      int slot = rsrcItr.getSlotId();
      std::string adcRsrcName, adcRegbusName;
      int chan(WDSPConfigSupport::getAdcRsrcStrFromRelId(rsrcItr.getFirstResourceItem().getInstrRelativeId(), slot, adcRsrcName, adcRegbusName));
      Core::Resource adcRsrc(adcRsrcName);    
      reg.setResource(adcRsrc);
      if ( (chan & 1) != 0 ) { // Chan 1 or 3
        ddcCtrlAddr =  DDC_0_CTRL;
      } else { // Chan 2 or 4
        ddcCtrlAddr =  DDC_1_CTRL;
      }
      unsigned val(reg.read(ddcCtrlAddr));
      if((val & 0x30) != 0x10) // see https://www.analog.com/media/en/technical-documentation/data-sheets/ad9689.pdf page 106
        isNcoOn = true;
    }
    return isNcoOn;
  }

  void selfTest(PinM pins)
  {
    FloatM2D dummyData(1024, 1024, 5);
    FloatM1D dummyDataM1D(1024, 5), dummyDataM1DReal(512, 3), dummyDataM1DComplex(512, 4);
    uint16_t dataArray[4] = {0, 1, 2, 3};
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    string arrayOfStrings[] = {"one", "two", "three"};
    uint32_t randNum(rand());
    string filename("/tmp/");
    filename += std::to_string(randNum);
    filename += ".txt";
    dump(EnumM1D<DSP_CONNECT_PATH>(DSP_TO_DUT));
    dump(ArrayOfBasicEnumM(UTL_VOID));
    checkEqual(set<string>(arrayOfStrings, arrayOfStrings + 3), StringS1D());
    checkEqual(pins, StringM(), StringM());
    isHUT();
    GenerateTriangleData(pins, 400, 4, 0.5, 1.0, true, dummyData);
    GenerateTriangleData(pins, 400, 4, 0.5, 1.0, false, dummyData);
    InternalGain2X(hwc, true);
    InternalGain2X(hwc, false);
    GetIAndQArrayFromComplexCapture(dummyDataM1D, dummyDataM1DReal, dummyDataM1DComplex);
    GetRealArrayFromComplexCapture(dummyDataM1D);
    CaptureUserContinuousTestPatternAndRamp(hwc, pins, true);
    CaptureUserContinuousTestPatternAndRamp(hwc, pins, false);
    FindExpJesdValueIndex(45, dataArray, 4);
    DumpCapture(dummyData, filename.c_str());
    DumpCapture(dummyData);
    DumpCapture(dummyDataM1D, dummyDataM1D, filename.c_str());
    DumpCapture(dummyDataM1D, dummyDataM1D);
    DumpCapture(dummyDataM1D, filename.c_str());
    GetMaxSamples(false);
    GetMaxSamples(true);
    ConvertEnvelopeTriggerSecsToSamples(45, 4096, 20);
    SetDDSSineGenerator(hwc, true, 45);
    SetDDSSineGenerator(hwc, false, 45);
    SetDDSSineGenerator(hwc, true, -45);
    SetDDSSineGenerator(hwc, false, -45);

    for (int rate = 0; rate < 1025; ++rate)
      EnablePatternGenerator(hwc, rate, true, false);
    unlink(filename.c_str());
  }
};
