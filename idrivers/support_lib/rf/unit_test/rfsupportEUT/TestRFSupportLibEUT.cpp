/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TestReddragonLibEUT.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

// Can't find  #include "mathConstants.h"
//#include "DiagCommonSupport.h"                          // for WriteSVArray
// Can't find HBDIG_RegTest.h
//#include "HBDIG_RegTest.h"           // Structures that show registers to test


//#include "rfnh_ck.h"

//#include "core/testerbus/manager/TesterBusIf.h"
//#include "config/icpi_dighb/DIGHBGlobals.h"             // for CHANNELS_PER_BOARD
//#include "dev/PinGroupFilter.h"                         // PinGroupFilter
//#include "dev/DcvPowerMonitor.h"                        
//#include "dev/DcvReg.h"
//#include "dev/DcvMemory.h"
//#include "testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
//#include "DcvSync.h"					  // for sync support


#include "SYSTEM.h"              // UTL::UTL_SYSTEM::GetProgramFileName() needed by rfUnitTestDebug.h
//#include "Unison.h"
#include "UTL_ModelInterface.h"  // for UTL_ProcessEvent
#include "stgcore/licensing/client/Licensing.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "support_lib/rf/rf_math.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
  UTL_PROPERTY_MANAGER *dspPrMgr(0);

  PinM pinTest1("reddragon1");
  PinM pinTest2("reddragon2");

  PinML rfPins1("rfPins1"), rfPins2("rfPins2"), rfPins3("rfPins3"), rfPins4("rfPins4");
  PinM  rfPin1(rfPins1[0]), rfPin2(rfPins2[0]), rfPin3(rfPins3[0]), rfPin4(rfPins4[0]);
  PinML rfPins12("rfPins12"), rfPins13("rfPins13"), rfPins24("rfPins24"), rfPins34("rfPins34");
  PinML rfPins1234("rfPins1234");
  PinML rfPins12345678;
  PinML sysIn1("sysTrigIn1"), sysIn2("sysTrigIn2"), sysIn3("sysTrigIn3");
  PinML sysOut1("sysTrigOut1"), sysOut3("sysTrigOut3");

  bool isXSeries(true); // initialize in TEST(Pins)

  double const tolerance(1e-10);

  enum ConfigType { INVALID, ODD, EVEN, DUAL } uconfig = INVALID;

  RF_SETUP_MODE const setupModes[] {RF_AWG_RESERVED, RF_DIG_RESERVED, RF_SOURCE_CW, RF_SOURCE_MOD, RF_SOURCE_2TONE, RF_SOURCE_2TONE_MOD, RF_SOURCE_2TONE_CW_MOD, RF_SOURCE_NOISE, RF_MEASURE, RF_MEASURE_LOG_AMP, RF_MEASURE_VECTOR, RF_MEASURE_SWEPT, RF_MEASURE_EXTENDED};
  RF_TONE const tones[] {RF_TONE_1, RF_TONE_2, RF_TONE_BOTH};
  RF_MODULATION_MODE const modulations[] {RF_MODULATION_I, RF_MODULATION_Q, RF_MODULATION_I_Q};
  RF_AVERAGE_MODE const averageModes[] {RF_AVERAGE_UTP, RF_AVERAGE_POWER};
  RF_DATA_MODE const dataModes[] {RF_DATA_CALIBRATED, RF_DATA_RAW};

  bool isSourceModulation(RF_SETUP_MODE setupMode) { return (setupMode & RF_SOURCE_CW) && (setupMode & RF_SETUP_AWG); }
  bool isSource2Tones(RF_SETUP_MODE setupMode) { return (setupMode & RF_SOURCE_CW) && (setupMode & RF_SETUP_2ND_GEN); }
  RF_MODULATION_MODE getModulationOther(RF_MODULATION_MODE modulation) { return (RF_MODULATION_I == modulation) ? RF_MODULATION_Q : RF_MODULATION_I; } // default to I

  //Used to test new licensing, as per SPR167463
  class LicenseRestriction
  {
  public:
    LicenseRestriction(int countHBC4, int countSWEPTS, int countRDSRC8P5G, int countRDMEAS8P5G) {
      IMPORT_UT_CONTEXT();

      FILE *fp = fopen("license_restrictions.xml", "w");
      if (fp != NULL) {
        fprintf(fp, "<?xml version=\"1.0\"?>\n");      
        fprintf(fp, "<root>\n");
        fprintf(fp, "  <feature name=\"HBF400\" count=\"%d\"/>\n", 0);
        fprintf(fp, "  <feature name=\"HBC4\" count=\"%d\"/>\n", countHBC4);
        fprintf(fp, "  <feature name=\"SWEPTS\" count=\"%d\"/>\n", countSWEPTS);
        fprintf(fp, "  <feature name=\"RDSRC8P5G\" count=\"%d\"/>\n", countRDSRC8P5G);
        fprintf(fp, "  <feature name=\"RDMEAS8P5G\" count=\"%d\"/>\n", countRDMEAS8P5G);
        fprintf(fp, "</root>\n");
        fclose(fp);

        // Load the new FNE license restriction file:
        try {
          VERBOSE(stgcore::Licensing::LoadLicenseRestrictions("./"));
        }
        catch(std::exception &exc) {
          std::cout << "LicenseRestriction: Error loading license: " << exc.what() << std::endl;
          CHECK(false);
        }
      }
    }

    ~LicenseRestriction() {
      //system("cat license_restrictions.xml");
      system("/bin/rm -f license_restrictions.xml");
    }
  };

  std::string const &rfSetupModeName(RF_SETUP_MODE mode) {
    static std::string const names[] = {"RF_AWG_RESERVED", "RF_DIG_RESERVED", "RF_SOURCE_CW", "RF_SOURCE_MOD",
                                        "RF_SOURCE_2TONE", "RF_SOURCE_2TONE_MOD", "RF_SOURCE_2TONE_CW_MOD", "RF_SOURCE_NOISE",
                                        "RF_MEASURE", "RF_MEASURE_LOG_AMP", "RF_MEASURE_VECTOR", "RF_MEASURE_SWEPT",
                                        "UNKNOWN"};
    return names[(RF_AWG_RESERVED)        ?  0 :
                 (RF_DIG_RESERVED)        ?  1 :
                 (RF_SOURCE_CW)           ?  2 :
                 (RF_SOURCE_MOD)          ?  3 :
                 (RF_SOURCE_2TONE)        ?  4 :
                 (RF_SOURCE_2TONE_MOD)    ?  5 :
                 (RF_SOURCE_2TONE_CW_MOD) ?  6 :
                 (RF_SOURCE_NOISE)        ?  7 :
                 (RF_MEASURE)             ?  8 :
                 (RF_MEASURE_LOG_AMP)     ?  9 :
                 (RF_MEASURE_VECTOR)      ? 10 :
                 (RF_MEASURE_SWEPT)       ? 11 :
                                            12];
  }

  void DumpSamplesM1D(FloatM1D const &fresult1D) {
    std::cout<<"P 0:";
    for (int pdx(0); pdx < fresult1D.GetSize(); ++pdx) {
      std::cout<<" "<<fresult1D[pdx];
      if ( (9 == (pdx % 10)) && (pdx != fresult1D.GetSize()-1) )
        std::cout<<"\n     ";
      if (pdx == fresult1D.GetSize()-1 )
        std::cout<<std::endl;
    }
  }
  void DumpSamplesM2D(FloatM2D const &fresult2D) {
    for (int pdx(0); pdx < fresult2D.GetSize(2); ++pdx) {
      std::cout<<"\nP"<<std::setw(2)<<pdx<<":";
      for (int idx(0); idx < fresult2D.GetSize(1); ++idx) {
        std::cout<<" "<<fresult2D[pdx][idx];
        if ( (9 == (idx % 10)) && (idx != fresult2D.GetSize(1)-1) )
          std::cout<<"\n     ";
        if ( idx == fresult2D.GetSize(1)-1 )
          std::cout<<std::endl;
      }
    }
  }
} // namespace


// Enables for individual tests

#define TEST_CPLX_STATS_MAG





#ifdef TEST_CPLX_STATS_MAG
TEST(CplxStatsMag)
{
    PrintTestName();

    // MATH::CplxStatsMag() in /vobs/idrivers/support_lib/rf/rf_math.cpp
    int arrsz;
    Sites mySites(ActiveSites);
    srand(-7);  // Force a repeatable set of numbers

    for (int trial = 5; trial; --trial) {
        FloatM1D cplxArr;
        bool is_negative;
        FloatM1D expCplxAvg(2);
        FloatM expMean;
        FloatM expRMS;
        FloatM expMin;
        FloatM expMax;
        FloatM expStdDev;

        switch (trial) {
        case 1: {
            subTestHeader("Corner Case: All 0"); 
            // Corner case: all 0 --> potential for divide by 0.
            arrsz = 2;
            cplxArr.Resize(arrsz, 0.0);
            is_negative = false;
            expCplxAvg = 0;
            expMean = 0;
            expRMS = 0;
            expMin = 0;
            expMax = 0;
            expStdDev = 0;
            break;
        }
        case 2: {
            subTestHeader("Corner Case: 0 length"); 
            // Corner case: 0 length
            arrsz = 0;
            cplxArr.Resize(arrsz);
            is_negative = true;
            break;
        }
        case 3: {
            subTestHeader("Toggled (predictable) value"); 
            arrsz = 4;
            cplxArr.Resize(arrsz);
            double toggle = 1;
            for (SiteIter site(mySites.Begin()); !site.End(); ++site) {
                for (RWFloatS1DIter iii = cplxArr[*site].Begin(); !iii.End();) {
                    *iii = toggle; ++iii;
                    *iii = toggle; ++iii;
                    toggle = -toggle;
                }
            } // for (SiteIter)
            is_negative = false;
            expCplxAvg = 0;
            expMean = 0; // even number of complex values
            FloatM mag(sqrt(2*fabs(toggle)));
            expRMS = mag;
            expMin = mag;
            expMax = mag;
            expStdDev = mag;
            break;
        }
        case 4: {
            subTestHeader("Random Array"); 
            arrsz = 32;
            cplxArr.Resize(arrsz);
            FloatM1D mags(arrsz/2);
            for (SiteIter site(mySites.Begin()); !site.End(); ++site) {
                double fullscale = double(RAND_MAX-1);
                double halfscale = fullscale/2;
                double scale = 1/halfscale;
                double re_offset((rand() - halfscale) * scale);
                double im_offset((rand() - halfscale) * scale);
                double mean_re(0.0);
                double mean_im(0.0);
                int jjj = 0;
                for (RWFloatS1DIter iii = cplxArr[*site].Begin(); !iii.End(); ++jjj) {
                    double re_, im_;
                    *iii = re_ = re_offset + (rand()-halfscale) * scale; ++iii;
                    *iii = im_ = im_offset + (rand()-halfscale) * scale; ++iii;
                    mags[*site][jjj] = sqrt(re_*re_+im_*im_);
                    mean_re += re_;
                    mean_im += im_;
                }
                mean_re /= arrsz/2;
                mean_im /= arrsz/2;
                expCplxAvg[*site][0] = mean_re;
                expCplxAvg[*site][1] = mean_im;
                expMean[*site] = sqrt(mean_re*mean_re+mean_im*mean_im);

                double dev2_acc = 0;
                jjj = 0;
                for (RWFloatS1DIter iii = cplxArr[*site].Begin(); !iii.End(); ++jjj) {
                    double re_ = *iii; ++iii;
                    double dev_re = re_ - mean_re;
                    double im_ = *iii; ++iii;
                    double dev_im = im_ - mean_im;
                    double dev2 = dev_re*dev_re + dev_im*dev_im;
                    dev2_acc += dev2;
                }
                dev2_acc /= arrsz/2;
                expStdDev[*site] = sqrt(dev2_acc);
            } // for (SiteIter)
            is_negative = false;
            expMax = MATH.Max(mags);
            expMin = MATH.Min(mags);
            expRMS = UTL_MATH::RMS(mags);
            break;
        }
        case 5: {
            subTestHeader("Bad Array: odd length"); 
            // Corner case: odd length for an array which is supposed to have complex value pairs
            arrsz = 3;
            cplxArr.Resize(arrsz);
            is_negative = true;
            break;
        }
        default:
            assert(0);
        } // switch (trial)

        FloatM1D cplxAvg(2);
        FloatM magMean;
        FloatM magMin;
        FloatM magMax;
        FloatM magRMS;
        FloatM magStdDev;
        if (is_negative) {
            NEGATIVE(RFS::MATH::CplxStatsMag(cplxArr, cplxAvg, magMean, magMin, magMax, magRMS, magStdDev));
            continue;
        } else {
            VERBOSE(RFS::MATH::CplxStatsMag(cplxArr, cplxAvg, magMean, magMin, magMax, magRMS, magStdDev));
        }

        VERBOSE_CHECK(checkClose(rfPin1, cplxAvg, expCplxAvg, 1e-6));

        VERBOSE_CHECK(checkClose(rfPin1, magMax, expMax, 1e-6));

        VERBOSE_CHECK(checkClose(rfPin1, magRMS, expRMS, 1e-6));

        VERBOSE_CHECK(checkClose(rfPin1, magMin, expMin, 1e-6));

        VERBOSE_CHECK(checkClose(rfPin1, magMean, expMean, 1e-6));

        VERBOSE_CHECK(checkClose(rfPin1, magStdDev, expStdDev, 1e-6));
        
    } // for (int trial)

    // All outputs are optional
    FloatM1D Arr(8, 3.14159);
    VERBOSE(RFS::MATH::CplxStatsMag(Arr, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
}
#endif
