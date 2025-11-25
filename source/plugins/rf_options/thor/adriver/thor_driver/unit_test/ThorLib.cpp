/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx> //for EV_CURTP
#endif

#include "Unison.h"
#include "UnisonDriver.h"
#include "include/thor.h"
#include "unit_test/LtxUtso.h"
#include "../config/unit_test/unitTestDebug.h"
#include "stgcore/licensing/client/Licensing.h" // for LoadLicenseRestrictions

#define ENABLE_InitializeAdapterBoard   1
#define ENABLE_Defaults                 1
#define ENABLE_SiteControl              1
#define ENABLE_CheckTwoTones            1
#define ENABLE_OnStart                  1
#define ENABLE_Source                   1
#define ENABLE_SourceTwoTones           1
#define ENABLE_SourceMod                1
#define ENABLE_SourceTwoTonesCWMod      1
#define ENABLE_SourceTwoTonesMod        1
#define ENABLE_Measure                  1
#define ENABLE_MeasureUser              1
#define ENABLE_Measure1PortVector       1
#define ENABLE_Measure2PortsVector      1
#define ENABLE_License                  1
#define ENABLE_Negative                 1
#define ENABLE_Additional_Coverage      1

using namespace LTXC;
namespace{
    class SiteSetRestore {
    public:
        SiteSetRestore(Sites site) {
            SavedSites = ActiveSites;
            RunTime.SetActiveSites(site);
            if (verboseLevel() >= 1)
                std::cout << "ActiveSites " << ActiveSites << std::endl;
        }

        ~SiteSetRestore() {
            RunTime.SetActiveSites(SavedSites);
            if (verboseLevel() >= 1)
                std::cout << "~SiteSetRestore ActiveSites: " << ActiveSites << std::endl;
        }

    private:
        Sites SavedSites;
    };
    
    class LicenseRestriction
    {
        public:
        LicenseRestriction(int countTHR_HP46) {
            IMPORT_UT_CONTEXT();
            
            FILE *fp = fopen("license_restrictions.xml", "w");
            if (fp != NULL) {
                fprintf(fp, "<?xml version=\"1.0\"?>\n");      
                fprintf(fp, "<root>\n");
                fprintf(fp, "  <feature name=\"THR_HP46\" count=\"%d\"/>\n", countTHR_HP46);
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
};

#if ENABLE_InitializeAdapterBoard
TEST(InitializeAdapterBoard)
{
  PrintTestName();
  std::cout << "Running InitializeAdapterBoard ..." << std::endl;

  bool DBDone = false;
  StringS DB("my_lb");
  Adapterboard AB(DB);
  if (AB.Valid()) {
    BaseSymbol *symb = TR_FindSymbol((const char *)DB);
    if (symb != NULL) {
      EV_CURTP -> SetActiveLoadboard(symb);
      std::cout << "Setting Adapterboard to " << DB << std::endl;
      DBDone = true;
    }
  }
  
  CHECK(DBDone == true); 
}
#endif

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test
// CHECK_EQUAL() may be used as defaults are never rounded
#if ENABLE_Defaults
TEST(Defaults)
{
  PrintTestName();
  std::cout << "Running Defaults ..." << std::endl;

  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<std::endl;

  PinML src_HP("Src_HP");
  CHECK(src_HP.Valid());
  std::cout<<" Src_HP: "<<src_HP<<" == "<<UTL_GetInternalPinML(src_HP).GetFilteredTesterBusResource()<<std::endl;

  PinML src_LP("Src_LP");
  CHECK(src_LP.Valid());
  std::cout<<" Src_LP: "<<src_LP<<" == "<<UTL_GetInternalPinML(src_LP).GetFilteredTesterBusResource()<<std::endl;

  PinML meas_A("Meas_A");
  CHECK(meas_A.Valid());
  std::cout<<" Meas_A: "<<meas_A<<" == "<<UTL_GetInternalPinML(meas_A).GetFilteredTesterBusResource()<<std::endl;

  PinML meas_B("Meas_B");
  CHECK(meas_B.Valid());
  std::cout<<" Meas_B: "<<meas_B<<" == "<<UTL_GetInternalPinML(meas_B).GetFilteredTesterBusResource()<<std::endl;

  PinML sYSTRIGOUT("SYSTRIGOUT");
  CHECK(sYSTRIGOUT.Valid());
  std::cout<<" SYSTRIGOUT: "<<sYSTRIGOUT<<" == "<<UTL_GetInternalPinML(sYSTRIGOUT).GetFilteredTesterBusResource()<<std::endl;

  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  THOR.ShutDown();
}
#endif

#if ENABLE_License
// warning: must be first test (after default tests) because license checkout is done only once per program load
// warning: write test so that license count can only increase to avoid loading license error
// warning: will fail if eut is rerun without unload
TEST(Licensing)
{
    PrintTestName();
    
    BoolM initSuccess = THOR.Initialize(); 
    CHECK_EQUAL(true, initSuccess);

    subTestHeader("THR_HP46");
    {
        subTestHeader("THR_HP46 No License", 3);
        NEGATIVE(LicenseRestriction LicenseRestriction(0)); // licenses unavailable
        NEGATIVE(THOR.Source(HPRF1,45 dBm,900e6));
    }
    
    {
        subTestHeader("THR_HP46 License", 3);
        VERBOSE(LicenseRestriction LicenseRestriction(1)); // licenses available
        VERBOSE(THOR.Source(HPRF1,45 dBm,900e6));
    }

    THOR.ShutDown();
}
#endif

#if ENABLE_SiteControl
TEST(SiteControl)
{
  PrintTestName();
  std::cout << "Running SiteControl ..." << std::endl;

  Sites startSites(ActiveSites);
  Sites loadedSites(LoadedSites);

  RunTime.SetActiveSites(SITE_2+SITE_4);

  std::cout<<"\n SiteSelection: Active= "<<ActiveSites<<",  Loaded= "<<LoadedSites<<"  Startup=" <<startSites<<std::endl;

  PinML src_HP("Src_HP");
  CHECK(src_HP.Valid());
  std::cout<<" Src_HP: "<<src_HP<<" == "<<UTL_GetInternalPinML(src_HP).GetFilteredTesterBusResource()<<std::endl;

  PinML src_LP("Src_LP");
  CHECK(src_LP.Valid());
  std::cout<<" Src_LP: "<<src_LP<<" == "<<UTL_GetInternalPinML(src_LP).GetFilteredTesterBusResource()<<std::endl;

  PinML meas_A("Meas_A");
  CHECK(meas_A.Valid());
  std::cout<<" Meas_A: "<<meas_A<<" == "<<UTL_GetInternalPinML(meas_A).GetFilteredTesterBusResource()<<std::endl;

  PinML meas_B("Meas_B");
  CHECK(meas_B.Valid());
  std::cout<<" Meas_B: "<<meas_B<<" == "<<UTL_GetInternalPinML(meas_B).GetFilteredTesterBusResource()<<std::endl;

  PinML sYSTRIGOUT("SYSTRIGOUT");
  CHECK(sYSTRIGOUT.Valid());
  std::cout<<" SYSTRIGOUT: "<<sYSTRIGOUT<<" == "<<UTL_GetInternalPinML(sYSTRIGOUT).GetFilteredTesterBusResource()<<std::endl;

  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  THOR.ShutDown();

  RunTime.SetActiveSites(startSites);
}
#endif

#if ENABLE_CheckTwoTones
TEST(CheckTwoTones)
{
  PrintTestName();
  std::cout << "Running CheckTwoTones ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const PinM SysTrigOut("SYSTRIGOUT");
  const StringS waveName("Source_25pct_100uS_10x_Pulse");
  const StringS RFSync("RFSync");
  const UnsignedS arraySize(1000);
  const UnsignedS pulseWidthSize(250);
  const UnsignedS loopCount(10);
  const FloatS sampleRate(100e6); // 100MHz;
  FloatM1D iData(arraySize, 0);
  FloatM1D qData(arraySize, 0);
  for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
    iData.SetValue(dataIndex, 1);
  }

  // Gen A & Gen B CW
  // 0dBm, 900MHz, 1dBm, 1GHz
  THOR.SourceTwoTones(HPRF1, 0, 900e6, 1, 1e9);
    
  // Gen A Mod, Gen B CW
  // HPRF2, -1dBm, 800MHz, waveName, iData, qData, sampleRate, loopCount, -2dBm, 700MHz, RFSync
  THOR.SourceTwoTonesCWMod(HPRF2, -1, 800e6, waveName, iData, qData, sampleRate, loopCount, -2, 700e6, RFSync);
  
  THOR.SourceTwoTonesCWMod(HPRF1, -1, 800e6, waveName, iData, qData, sampleRate, loopCount, -2, 700e6, "");
  THOR.SourceTwoTonesCWMod(TRX1, -1, 800e6, waveName, iData, qData, sampleRate, loopCount, -2, 700e6, "");

  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(10e-3);
  THOR.CleanUp(SysTrigOut); 

  // Gen A & Gen B Mod
  // HPRF3, -3dBm, 1.1GHz, waveName, iData, qData, sampleRate, loopCount, -4dBm, 1.2GHz, waveName, iData, qData, sampleRate, loopCount, RFSync
  THOR.SourceTwoTonesMod(HPRF3, -3, 1.1e9, waveName, iData, qData, sampleRate, loopCount, -4, 1.2e9, waveName, iData, qData, sampleRate, loopCount, RFSync);
  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(10e-3);
  THOR.CleanUp(SysTrigOut); 

  // Shutting Down
  THOR.ShutDown();
}
#endif

#if ENABLE_OnStart
TEST(OnStart)
{
  PrintTestName();
  std::cout << "Running OnStart ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  TMResultM result(TM_NOTEST);
  const StringS RFSync("RFSync");
  const PinM SysTrigOut("SYSTRIGOUT");
  const PinM Meas_A("Meas_A");
  const PinM Src_HP("Src_HP");    
  const StringS waveName("25_percent_duty_cycle"); 
  const UnsignedS arraySize(1000);
  const FloatS awgFs(100e6); // 100MHz;
  FloatM1D iData(arraySize, 0);
  FloatM1D qData(arraySize, 0);
  const FloatS dutyCycle(0.25);
  const UnsignedS pulseWidthSize = dutyCycle * arraySize;
  for (unsigned dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
    iData.SetValue(dataIndex, 1);
  }
    
  const UnsignedS digN(512);
  const FloatS digFs(5.12e6); // 5.12MHz;
  const FloatS LOOffset(-1.16e6); // -1.16MHz;
  const UnsignedS triggerDelay(14);
  const UnsignedS ifBin = (digN/4*MATH.Abs(LOOffset))/digFs;
  const UnsignedS sliceN = digN/4;

  const double percent(0.05); // 5% of expect
  double expect(-286.99);
  double resolution(fabs(expect) * percent);

  // Output Power
  // HPRF1, 35dBm, 900MHz, waveName, iData, qData, awgFs, UnsignedS(1), RFSync
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  // RX1, SCALAR, 35dBm, 900MHz, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync
  THOR.MeasureUser(RX1, SCALAR, 35, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(20e-3);
  FloatM1D timeDomain = THOR.ReadTimeDomain();
  FloatM1D timeDomainSlice = timeDomain.Slice(triggerDelay, triggerDelay + sliceN - 1);
  FloatM1D pulseFFT = MATH.MagFFT(timeDomainSlice);
  FloatM outputPower = CONV.VoltsTodBm(pulseFFT[ifBin]/MATH.Sqrt(2.0)+1e-15, 50); // 1.0fV (femtoVolt)
  CHECK_CLOSE(expect, outputPower, resolution);
  THOR.CleanUp(SysTrigOut);
    
  // PIN Power
  // HPRF1, 37.1dBm, 900MHz, waveName, iData, qData, awgFs, UnsignedS(1), RFSync
  THOR.SourceMod(HPRF1, 37.1, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  // HPRF1, PIN, 37.1dBm, 900MHz, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync
  THOR.MeasureUser(HPRF1, PIN, 37.1, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(20e-3);
  timeDomain = THOR.ReadTimeDomain();
  timeDomainSlice = timeDomain.Slice(triggerDelay, triggerDelay + sliceN - 1);
  pulseFFT = MATH.MagFFT(timeDomainSlice);
  FloatM pinPower = CONV.VoltsTodBm(pulseFFT[ifBin]/MATH.Sqrt(2.0)+1.0e-16, 50); // 1.0fV (femtoVolt)
  expect = -306.99;
  resolution = fabs(expect) * percent;
  CHECK_CLOSE(expect, pinPower, resolution);
  THOR.CleanUp(SysTrigOut);

  // H2 Power
  // HPRF1, 35dBm, 900MHz, waveName, iData, qData, awgFs, UnsignedS(1), RFSync
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  // HPRF1, H2, -50dBm, 900MHz, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync
  THOR.MeasureUser(HPRF1, H2, -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(20e-3);
  timeDomain = THOR.ReadTimeDomain();
  timeDomainSlice = timeDomain.Slice(triggerDelay, triggerDelay + sliceN - 1);
  pulseFFT = MATH.MagFFT(timeDomainSlice);
  FloatM h2Power = CONV.VoltsTodBm(pulseFFT[ifBin]/MATH.Sqrt(2.0)+1.0e-15, 50); // 1.0fV (femtoVolt)
  expect = -286.99;
  resolution = fabs(expect) * percent;
  CHECK_CLOSE(expect, h2Power, resolution); 
  THOR.CleanUp(SysTrigOut);
    
  // H3 Power
  // HPRF1, 35dBm, 900MHz, waveName, iData, qData, awgFs, UnsignedS(1), RFSync
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  // HPRF1, H3, -50dBm, 900MHz, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync
  THOR.MeasureUser(HPRF1, H3, -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  TIME.Wait(3e-3);
  THOR.Start(SysTrigOut, RFSync);
  TIME.Wait(20e-3);
  timeDomain = THOR.ReadTimeDomain();
  timeDomainSlice = timeDomain.Slice(triggerDelay, triggerDelay + sliceN - 1);
  pulseFFT = MATH.MagFFT(timeDomainSlice);
  FloatM h3Power = CONV.VoltsTodBm(pulseFFT[ifBin]/MATH.Sqrt(2.0)+1.0e-15, 50); // 1.0fV (femtoVolt)
  expect = -286.99;
  resolution = fabs(expect) * percent;
  CHECK_CLOSE(expect, h2Power, resolution); 
  THOR.CleanUp(SysTrigOut); 
  
  //HPRF, SCALAR DATA,_RAW
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  THOR.MeasureUser(HPRF1, ThorMeasureTypeS(SCALAR), -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_RAW, RFSync);
  THOR.Start(SysTrigOut, RFSync);
  THOR.ReadTimeDomain();
 
  //HPRF, SCALAR, DATA_CALIBRATED
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  THOR.MeasureUser(HPRF1, ThorMeasureTypeS(SCALAR), -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  THOR.Start(SysTrigOut, RFSync);
  THOR.ReadTimeDomain();
  
  //HPRF, PIN, DATA_RAW
  THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  THOR.MeasureUser(HPRF1, ThorMeasureTypeS(PIN), -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_RAW, RFSync);
  THOR.Start(SysTrigOut, RFSync);
  THOR.ReadTimeDomain();
  
  //TRX, PIN, DATA_RAW
  THOR.SourceMod(TRX1, 9, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  THOR.MeasureUser(HPRF1, ThorMeasureTypeS(PIN), -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_RAW, RFSync);
  THOR.Start(SysTrigOut, RFSync);
  THOR.ReadTimeDomain();
  
  //TRX, PIN, DATA_CALIBRATED
  THOR.SourceMod(TRX1, 9, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
  THOR.MeasureUser(HPRF1, ThorMeasureTypeS(PIN), -50, 900e6, LOOffset, digFs, digN, 1, RF_DATA_CALIBRATED, RFSync);
  THOR.Start(SysTrigOut, RFSync);
  THOR.ReadTimeDomain();

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
void Source(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth = 100us):

Parameters:
sourcePort: HPRF1-4, TRX1-4
rfSourceLevel: -100dBm to +46dBm (only up to 10dBm for TRX1-4)
rfFreq: 10MHz to 6GHz (only 900MHz for rfSourceLevel > 10dBm)
pulseWidth: 1us to 100ms
*/
#if ENABLE_Source
TEST(Source)
{
  PrintTestName();
  std::cout << "Running Source ..." << std::endl;

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const int maxNumPorts(4);
  const int maxLevels(3);

  // High Power RF transmit ports 1..4
  {
    ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    double sourceLevels[maxLevels] = { -100,   0,    46     };
    double rfFreqs[maxLevels] =      { 6e9,    1e9,  900e6  };
    double pulseWidths[maxLevels] =  { 100e-3, 1e-3, 100e-6 };

    // Thor Source CW
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM sourceLevel(sourceLevels[lIdx]);
        const FloatS rfFreq(rfFreqs[lIdx]);
        const FloatS pulseWidth(pulseWidths[lIdx]);
        THOR.Source(thorPort, sourceLevel, rfFreq, pulseWidth);
      }
    }
  }

  // RF transmit / receive ports 1..4
  {
    const int maxNumPorts(4);
    const int maxLevels(3);

    ThorPortS thorPorts[maxNumPorts] = { TRX1, TRX2, TRX3, TRX4 };
    double sourceLevels[maxLevels] = { -100, 0,    10     };
    double rfFreqs[maxLevels] =      { 6e9,  1e9,  900e6  };
    double pulseWidths[maxLevels] =  { 1e-6, 1e-3, 100e-3 };

    // Thor Source CW
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM sourceLevel(sourceLevels[lIdx]);
        const FloatS rfFreq(rfFreqs[lIdx]);
        const FloatS pulseWidth(pulseWidths[lIdx]);
        THOR.Source(thorPort, sourceLevel, rfFreq, pulseWidth);
      }
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.Source()

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
void SourceTwoTones(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2):

Parameters:
sourcePort: HPRF1-4, TRX1-4
level1: -100dBm to +4dBm
freq1: 10MHz to 6GHz
level2: -100dBm to +4dBm
freq2: 10MHz to 6GHz
*/
#if ENABLE_SourceTwoTones
TEST(SourceTwoTones)
{
  PrintTestName();
  std::cout << "Running SourceTwoTones ..." << std::endl;

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const int maxNumPorts(8);
  const int maxLevels(3);

  // High Power RF transmit ports 1..4
  // RF transmit / receive ports 1..4
  {
    ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4, TRX1, TRX2, TRX3, TRX4 };
    double sourceLevel1s[maxLevels] = { -100, 0,   4     };
    double rfFreq1s[maxLevels] =      { 6e9,  1e9, 10e6  };
    double sourceLevel2s[maxLevels] = { 4,    1,   -100  };
    double rfFreq2s[maxLevels] =      { 5e9,  2e9, 10e6  };

    // Thor SourceTwoTones CW
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM sourceLevel1(sourceLevel1s[lIdx]);
        const FloatM sourceLevel2(sourceLevel2s[lIdx]);
        const FloatS rfFreq1(rfFreq1s[lIdx]);
        const FloatS rfFreq2(rfFreq2s[lIdx]);
        THOR.SourceTwoTones(thorPort, sourceLevel1, rfFreq1, sourceLevel2, rfFreq2);
      }
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.SourceTwoTones()
 
  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
void SourceMod(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, const FloatM1D &iData, const FloatM1D &qData, const FloatS& sampleRate, const UnsignedS &loop = 1, const StringS &syncRef = ""):

Parameters:
sourcePort: HPRF1-4, TRX1-4
rfSourceLevel: -100dBm to +46dBm (only up to 10dBm for TRX1-4)
rfFreq: 10MHz to 6GHz (only 900MHz for rfSourceLevel >= 10dBm).
waveName: Any String
iData: Array of any size with values between 0 - 1 
qData: Array of the same size as iData with values between 0 - 1
sampleRate: 1.15kHz - 250MHz, but EUT range is 75MHz to 250MHz. See Ricky's note below.
loop: 0 - anything
syncRef: valid syncRef in the Entry Object

Note for sampleRate:
This is tricky. Minimum SWG Sample Rate is 75MHz. Setting a number lower than this but higher than 1.144kHz
will result in interpolation where extra samples are taken then discarded. SWG has maximum memory size of
16Meg. If the number of interpolation factor multiplied by array data size is higher than this memory size,
this might cause the above problem. It would be easier to limit the EUT test from 75MHz to 250MHz only to
ensure no interpolation. Current application is using 100MHz sample rate. 
*/
#if ENABLE_SourceMod
TEST(SourceMod)
{
  PrintTestName();
  std::cout << "Running SourceMod ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const StringS RFSync("RFSync");
  const int maxNumPorts(4);
  const int maxLevels(3);

  // High Power RF transmit ports 1..4
  {
    ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    double sourceLevels[maxLevels] =  { -100,  9,     46     };
    double rfFreqs[maxLevels] =       { 6e9,   1e9,   900e6  };
    double sampleRates[maxLevels] =   { 75e6,  100e6, 250e6  };
    UnsignedS loopCounts[maxLevels] = { 0,     10,    100    };
    const StringS waveName("Source_25pct_100uS_10x_Pulse");
    const UnsignedS arraySize(1000);
    const UnsignedS pulseWidthSize(250);
    FloatM1D iData(arraySize, 0);
    FloatM1D qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
      iData.SetValue(dataIndex, 1);
    }

    // Thor SourceMod
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM sourceLevel(sourceLevels[lIdx]);
        const FloatS rfFreq(rfFreqs[lIdx]);
        FloatS sampleRate(sampleRates[lIdx]);
        const UnsignedS loopCount(loopCounts[lIdx]);
        THOR.SourceMod(thorPort, sourceLevel, rfFreq, waveName, iData, qData, sampleRate, loopCount, RFSync);
      }
    }
  }

  // RF transmit / receive ports 1..4
  {
    ThorPortS thorPorts[maxNumPorts] = { TRX1, TRX2, TRX3, TRX4 };
    double sourceLevels[maxLevels] =  { -100,  0,     10     };
    double rfFreqs[maxLevels] =       { 10e6,  1e9,   6e9    };
    double sampleRates[maxLevels] =   { 75e6,  100e6, 250e6  };
    UnsignedS loopCounts[maxLevels] = { 0,     10,    100    };
    const StringS waveName("Source_25pct_100uS_10x_Pulse");
    const UnsignedS arraySize(1000);
    const UnsignedS pulseWidthSize(250);
    FloatM1D iData(arraySize, 0);
    FloatM1D qData(arraySize, 0);
    for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
      iData.SetValue(dataIndex, 1);
    }

    // Thor SourceMod
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM sourceLevel(sourceLevels[lIdx]);
        const FloatS rfFreq(rfFreqs[lIdx]);
        FloatS sampleRate(sampleRates[lIdx]);
        const UnsignedS loopCount(loopCounts[lIdx]);
        THOR.SourceMod(thorPort, sourceLevel, rfFreq, waveName, iData, qData, sampleRate, loopCount, RFSync);
      }
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.SourceMod()

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
void SourceTwoTonesCWMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef):

Parameters:
sourcePort: HPRF1-4, TRX1-4
level1: -100dBm to +4dBm
freq1: 10MHz to 6GHz
waveName1: Any String
iData1: Array of any size with values between 0 - 1
qData1: Array of the same size as iData with values between 0 - 1
sampleRate: 1.15kHz - 250MHz, but EUT range is 75MHz to 250MHz. See Ricky's note below.
loop1: 0 - anything
level2: -100dBm to +4dBm
freq2: 10MHz to 6GHz
syncRef: valid syncRef in the Entry Object

Note for sampleRate:
This is tricky. Minimum SWG Sample Rate is 75MHz. Setting a number lower than this but higher than 1.144kHz
will result in interpolation where extra samples are taken then discarded. SWG has maximum memory size of
16Meg. If the number of interpolation factor multiplied by array data size is higher than this memory size,
this might cause the above problem. It would be easier to limit the EUT test from 75MHz to 250MHz only to
ensure no interpolation. Current application is using 100MHz sample rate.
*/
#if ENABLE_SourceTwoTonesCWMod
TEST(SourceTwoTonesCWMod)
{
  PrintTestName();
  std::cout << "Running SourceTwoTonesCWMod ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const StringS RFSync("RFSync");
  const int maxNumPorts(8);
  const int maxLevels(3);

  // High Power RF transmit ports 1..4
  // RF transmit / receive ports 1..4
  ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4, TRX1, TRX2, TRX3, TRX4 };
  double sourceLevel1s[maxLevels] =  { -100,  0,     4      };
  double rfFreq1s[maxLevels] =       { 6e9,   1e9,   10e6   };
  double sourceLevel2s[maxLevels] =  { 4,     0,    -100   };
  double rfFreq2s[maxLevels] =       { 10e6,  1e9,   6e9    };
  double sampleRates[maxLevels] =    { 75e6,  100e6, 250e6  };
  UnsignedS loopCounts[maxLevels] =  { 0,     10,    100    };
  const StringS waveName("Source_25pct_100uS_10x_Pulse");
  const UnsignedS arraySize(1000);
  const UnsignedS pulseWidthSize(250);
  FloatM1D iData(arraySize, 0);
  FloatM1D qData(arraySize, 0);
  for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
    iData.SetValue(dataIndex, 1);
  }

  // Thor SourceTwoTonesCWMod
  for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
    const ThorPortS thorPort(thorPorts[pIdx]);
    for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
      const FloatM sourceLevel1(sourceLevel1s[lIdx]);
      const FloatS rfFreq1(rfFreq1s[lIdx]);
      const FloatM sourceLevel2(sourceLevel2s[lIdx]);
      const FloatS rfFreq2(rfFreq2s[lIdx]);
      FloatS sampleRate(sampleRates[lIdx]);
      const UnsignedS loopCount(loopCounts[lIdx]);
      THOR.SourceTwoTonesCWMod(
        thorPort, sourceLevel1, rfFreq1, waveName, iData, qData, sampleRate, loopCount, sourceLevel2, rfFreq2, RFSync);
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.SourceTwoTonesCWMod()

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
void SourceTwoTonesMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef):

Parameters:
sourcePort: HPRF1-4, TRX1-4
level1: -100dBm to +4dBm
freq1: 10MHz to 6GHz
waveName1: Any String
iData1: Array of any size with values between 0 - 1
qData1: Array of the same size as iData1 with values between 0 - 1
sampleRate1: 1.15kHz - 250MHz
loop1: 0 - anything
level2: -100dBm to +4dBm
freq2: 10MHz to 6GHz
waveName2: Any String
iData2: Array of any size with values between 0 - 1
qData2: Array of the same size as iData2 with values between 0 - 1
sampleRate: 1.15kHz - 250MHz, but EUT range is 75MHz to 250MHz. See Ricky's note below.
loop2: 0 - anything
syncRef: valid SyncRef in Entry Object

Note for sampleRate:
This is tricky. Minimum SWG Sample Rate is 75MHz. Setting a number lower than this but higher than 1.144kHz
will result in interpolation where extra samples are taken then discarded. SWG has maximum memory size of
16Meg. If the number of interpolation factor multiplied by array data size is higher than this memory size,
this might cause the above problem. It would be easier to limit the EUT test from 75MHz to 250MHz only to
ensure no interpolation. Current application is using 100MHz sample rate.
*/
#if ENABLE_SourceTwoTonesMod
TEST(SourceTwoTonesMod)
{
  PrintTestName();
  std::cout << "Running SourceTwoTonesMod ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const StringS RFSync("RFSync");
  const int maxNumPorts(8);
  const int maxLevels(3);

  // High Power RF transmit ports 1..4
  // RF transmit / receive ports 1..4
  ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4, TRX1, TRX2, TRX3, TRX4 };
  double sourceLevel1s[maxLevels] =  { -100,  0,     4      };
  double sourceLevel2s[maxLevels] =  { 4,     0,     -100   };
  double rfFreq1s[maxLevels] =       { 6e9,   1e9,   10e6   };
  double rfFreq2s[maxLevels] =       { 10e6,  1e9,   6e9    };
  double sampleRates[maxLevels] =    { 75e6,  100e6, 250e6  };
  UnsignedS loopCounts[maxLevels] =  { 0,     10,    100    };
  const StringS waveName("Source_25pct_100uS_10x_Pulse");
  const UnsignedS arraySize(1000);
  const UnsignedS pulseWidthSize(250);
  FloatM1D iData(arraySize, 0);
  FloatM1D qData(arraySize, 0);
  for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
    iData.SetValue(dataIndex, 1);
  }

  // Thor SourceTwoTonesCWMod
  for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
    const ThorPortS thorPort(thorPorts[pIdx]);
    for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
      const FloatM sourceLevel1(sourceLevel1s[lIdx]);
      const FloatM sourceLevel2(sourceLevel2s[lIdx]);
      const FloatS rfFreq1(rfFreq1s[lIdx]);
      const FloatS rfFreq2(rfFreq2s[lIdx]);
      FloatS sampleRate(sampleRates[lIdx]);
      const UnsignedS loopCount(loopCounts[lIdx]);
      THOR.SourceTwoTonesMod(
        thorPort,
        sourceLevel1, rfFreq1, waveName, iData, qData, sampleRate, loopCount,
        sourceLevel2, rfFreq2, waveName, iData, qData, sampleRate, loopCount,
        RFSync);
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.SourceTwoTonesMod()

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
FloatM Measure(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW = 1kHz, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, FloatM1D &timeDomain = UTL_VOID):

Parameters:
measurePort: HPRF1-4, TRX1-4, RX1-16
measType: SCALAR for all measurePort, (PIN, 2H, 3H) for HPRF1-4 only
rfMeasureLevel: -100dBm to 20dBm for HPRF and TRX, -100dBm to +46dBm for RX
rfFreq: 10MHz to 6GHz for SCALAR measType, 900MHz only for PIN, 2H, 3H measType
resBW: 1Hz to 100kHz
average: 1 to anything
dataMode: RF_DATA_CALIBRATED or RF_DATA_RAW
timeDomain: empty array that will be resized internally according to selected resBW
*/
#if ENABLE_Measure
TEST(Measure)
{
  PrintTestName();
  std::cout << "Running Measure ..." << std::endl;

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  // High Power RF transmit ports 1..4
  {
    const int maxNumPorts(4);
    const int maxMeasTypes(4);
    const int maxLevels(3);

    ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    ThorMeasureTypeS measTypes[maxMeasTypes] = { SCALAR, PIN,   H2,    H3    };
    double rfFreqs[maxMeasTypes] =             { 6e9,    900e6, 900e6, 900e6 };
    double expects[maxMeasTypes] =             { 0,      45,    12,    12    };
    double measureLevels[maxLevels] =  { -100, 0,    20    };
    double resBWs[maxLevels] =         { 1.0,  10e3, 100e3 };
    UnsignedS averages[maxLevels] =    { 1,    10,   100   };
    RFDataModeS dataModes[maxLevels] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor Measure CW
    FloatM1D timeDomain;
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int mtIdx(0); mtIdx < maxMeasTypes; ++mtIdx) {
        ThorMeasureTypeS measType(measTypes[mtIdx]);
        const FloatS rfFreq(rfFreqs[mtIdx]);
        const double expect(expects[mtIdx]);
        for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
          const FloatM measureLevel(measureLevels[lIdx]);
          const FloatS resBW(resBWs[lIdx]);
          const UnsignedS average(averages[lIdx]);
          const RFDataModeS dataMode(dataModes[lIdx]);
          FloatM measPower = THOR.Measure(
            thorPort, measType, measureLevel, rfFreq, resBW, average, dataMode, timeDomain);
          CHECK_CLOSE(expect, measPower, 1e-9);
        }
      }
    }
  }

  // RF transmit / receive ports 1..4
  {
    const int maxNumPorts(4);
    const int maxFreqs(4);
    const int maxLevels(3);

    ThorPortS thorPorts[maxNumPorts] = { TRX1, TRX2, TRX3, TRX4 };
    const ThorMeasureTypeS measType(SCALAR);
    const double expect(0);
    double rfFreqs[maxFreqs] =         { 6e9,  1e9, 900e6, 10e6 };
    double measureLevels[maxLevels] =  { -100, 0,    20    };
    double resBWs[maxLevels] =         { 1.0,  10e3, 100e3 };
    UnsignedS averages[maxLevels] =    { 1,    10,   100   };
    RFDataModeS dataModes[maxLevels] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor Measure CW
    FloatM1D timeDomain;
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
          const FloatM measureLevel(measureLevels[lIdx]);
          const FloatS resBW(resBWs[lIdx]);
          const UnsignedS average(averages[lIdx]);
          const RFDataModeS dataMode(dataModes[lIdx]);
          FloatM measPower = THOR.Measure(
            thorPort, measType, measureLevel, rfFreq, resBW, average, dataMode, timeDomain);
          CHECK_CLOSE(expect, measPower, 1e-9);
        }
      }
    }
  }

  // High Power RF receive ports 1..16
  {
    const int maxNumPorts(16);
    const int maxFreqs(4);
    const int maxLevels(3);

    ThorPortS thorPorts[maxNumPorts] = { RX1, RX2, RX3, RX4, RX5, RX6, RX7, RX8, RX9, RX10, RX11, RX12, RX13, RX14, RX15, RX16 };
    const ThorMeasureTypeS measType(SCALAR);
    const double expect(30);
    double rfFreqs[maxFreqs] =         { 6e9,  1e9, 900e6, 10e6 };
    double measureLevels[maxLevels] =  { -100, 0,    45    };
    double resBWs[maxLevels] =         { 1e3,  10e3, 100e3 };
    UnsignedS averages[maxLevels] =    { 1,    10,   100   };
    RFDataModeS dataModes[maxLevels] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor Measure CW
    FloatM1D timeDomain;
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
          const FloatM measureLevel(measureLevels[lIdx]);
          const FloatS resBW(resBWs[lIdx]);
          const UnsignedS average(averages[lIdx]);
          const RFDataModeS dataMode(dataModes[lIdx]);
          FloatM measPower = THOR.Measure(
            thorPort, measType, measureLevel, rfFreq, resBW, average, dataMode, timeDomain);
          CHECK_CLOSE(expect, measPower, 1e-9);
        }
      }
    }
  }

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
FloatM1D MeasureUser(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average = 1, RFDataModeS dataMode = RF_DATA_CALIBRATED, const StringS &syncRef = ""):

Parameters:
measurePort: HPRF1-4, TRX1-4, RX1-16
measType: SCALAR for all measurePort, (PIN, 2H, 3H) for HPRF1-4 only
rfMeasureLevel: -100dBm to 20dBm for HPRF and TRX, -100dBm to +46dBm for RX
rfFreq: 10MHz to 6GHz for SCALAR measType, 900MHz only for PIN, 2H, 3H measType
LOOffset: -200MHz to +200MHz
sampleRate: 489kHz - 400MHz
samples: any unsigned number
average: 1 to anything
dataMode: RF_DATA_CALIBRATED or RF_DATA_RAW
syncRef: valid SyncRef in Entry Object
*/
#if ENABLE_MeasureUser
TEST(MeasureUser)
{
  PrintTestName();
  std::cout << "Running MeasureUser ..." << std::endl;

  UnitTestSetupObjects setupObjects("RFSyncTable");
  CHECK(setupObjects.Valid());

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const PinM SysTrigOut("SYSTRIGOUT");
  const StringS RFSync("RFSync");
  const StringS waveName("25_percent_duty_cycle");

  const UnsignedS arraySize(1000);
  const FloatS awgFs = 100e6; // 100MHz;
  FloatM1D iData(arraySize, 0);
  FloatM1D qData(arraySize, 0);
  const FloatS dutyCycle(0.25);
  const UnsignedS pulseWidthSize = dutyCycle * arraySize;
  for (unsigned dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
    iData.SetValue(dataIndex, 1);
  }
  const double expect(0.0);

  // High Power RF transmit ports 1..4
  {
    const int maxNumPorts(4);
    const int maxMeasTypes(4);
    const int maxSampleRates(3);

    ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    ThorMeasureTypeS measTypes[maxMeasTypes] = { SCALAR, PIN,   H2,    H3    };
    double rfFreqs[maxMeasTypes] =             { 6e9,    900e6, 900e6, 900e6 };
    double sourceLevels[maxMeasTypes] =        { 9,      0,     10,    20    };
    double measureLevels[maxMeasTypes] =       { 20,     0,     10,    -100  };
    double LOOffsets[maxSampleRates] =      { -200e6, 1e6,   200e6 };
    double sampleRates[maxSampleRates] =    { 489e3,  100e6, 400e6 };
    UnsignedS samples[maxSampleRates] =     { 16,     512,   32    };
    UnsignedS averages[maxSampleRates] =    { 1,      10,    100   };
    RFDataModeS dataModes[maxSampleRates] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor MeasureUser
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int mtIdx(0); mtIdx < maxMeasTypes; ++mtIdx) {
        ThorMeasureTypeS measType(measTypes[mtIdx]);
        const FloatS rfFreq(rfFreqs[mtIdx]);
        const FloatM measureLevel(measureLevels[mtIdx]);
        const FloatM sourceLevel(sourceLevels[mtIdx]);
        for (int srIdx(0); srIdx < maxSampleRates; ++srIdx) {
          const FloatS LOOffset(LOOffsets[srIdx]);
          const FloatS sampleRate(sampleRates[srIdx]);
          const UnsignedS sample(samples[srIdx]);
          const UnsignedS average(averages[srIdx]);
          const RFDataModeS dataMode(dataModes[srIdx]);
          THOR.SourceMod(thorPort, sourceLevel, rfFreq, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
          FloatM1D measPower = THOR.MeasureUser(
            thorPort, measType, measureLevel, rfFreq, LOOffset, sampleRate, sample, average, dataMode, RFSync);
          CHECK_CLOSE(expect, measPower, 1e-9);
          TIME.Wait(3e-3);
          THOR.Start(SysTrigOut, RFSync);
          TIME.Wait(20e-3);
          THOR.CleanUp(SysTrigOut);
        }
      }
    }
  }

  // RF transmit / receive ports 1..4
  {
    const int maxNumPorts(4);
    const int maxFreqs(4);
    //const int maxLevels(3);
    const int maxSampleRates(3);
    const ThorMeasureTypeS measType(SCALAR);

    ThorPortS thorPorts[maxNumPorts] = { TRX1, TRX2, TRX3, TRX4 };
    double rfFreqs[maxFreqs] =         { 6e9,  1e9, 900e6, 10e6 };
    double sourceLevels[maxFreqs] =    { -100, 0,   1,     10   };
    double measureLevels[maxFreqs] =   { -100, 0,   10,    20   };
    double sampleRates[maxSampleRates] =    { 489e3,  100e6, 400e6 };
    double LOOffsets[maxSampleRates] =      { -200e6, 1e6,   200e6 };
    UnsignedS samples[maxSampleRates] =     { 16,     512,   32    };
    UnsignedS averages[maxSampleRates] =    { 1,      10,    100   };
    RFDataModeS dataModes[maxSampleRates] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor MeasureUser
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        const FloatM sourceLevel(sourceLevels[fIdx]);
        const FloatM measureLevel(measureLevels[fIdx]);
        for (int srIdx(0); srIdx < maxSampleRates; ++srIdx) {
          const FloatS LOOffset(LOOffsets[srIdx]);
          const FloatS sampleRate(sampleRates[srIdx]);
          const UnsignedS sample(samples[srIdx]);
          const UnsignedS average(averages[srIdx]);
          const RFDataModeS dataMode(dataModes[srIdx]);
          THOR.SourceMod(thorPort, sourceLevel, rfFreq, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
          FloatM1D measPower = THOR.MeasureUser(
            thorPort, measType, measureLevel, rfFreq, LOOffset, sampleRate, sample, average, dataMode, RFSync);
          CHECK_CLOSE(expect, measPower, 1e-9);
          TIME.Wait(3e-3);
          THOR.Start(SysTrigOut, RFSync);
          TIME.Wait(20e-3);
          THOR.CleanUp(SysTrigOut);
        }
      }
    }
  }

  // High Power RF receive ports 1..16
  {
    const int maxNumPorts(16);
    const int maxFreqs(4);
    const int maxSampleRates(3);
    const ThorMeasureTypeS measType(SCALAR);

    ThorPortS thorPorts[maxNumPorts] = { RX1, RX2, RX3, RX4, RX5, RX6, RX7, RX8, RX9, RX10, RX11, RX12, RX13, RX14, RX15, RX16 };
    double rfFreqs[maxFreqs] =         { 6e9,   1e9,   2e9,   900e6 };
    double sourceLevels[maxFreqs] =    { -100,  0,     9,     46    };
    double measureLevels[maxFreqs] =   { -100,  0,     20,    46    };
    double sampleRates[maxSampleRates] =    { 489e3,  100e6, 400e6 };
    double LOOffsets[maxSampleRates] =      { -200e6, 1e6,   200e6 };
    UnsignedS samples[maxSampleRates] =     { 16,     512,   32    };
    UnsignedS averages[maxSampleRates] =    { 1,      10,    100   };
    RFDataModeS dataModes[maxSampleRates] = { RF_DATA_CALIBRATED, RF_DATA_RAW, RF_DATA_CALIBRATED };

    // Thor MeasureUser
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort(thorPorts[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        const FloatM sourceLevel(sourceLevels[fIdx]);
        const FloatM measureLevel(measureLevels[fIdx]);
        for (int srIdx(0); srIdx < maxSampleRates; ++srIdx) {
          const FloatS LOOffset(LOOffsets[srIdx]);
          const FloatS sampleRate(sampleRates[srIdx]);
          const UnsignedS sample(samples[srIdx]);
          const UnsignedS average(averages[srIdx]);
          const RFDataModeS dataMode(dataModes[srIdx]);
          THOR.SourceMod(HPRF1, sourceLevel, rfFreq, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
          FloatM1D measPower = THOR.MeasureUser(
            thorPort, measType, measureLevel, rfFreq, LOOffset, sampleRate, sample, average, dataMode, RFSync);
          CHECK_CLOSE(expect, measPower, 1e-9);
          TIME.Wait(3e-3);
          THOR.Start(SysTrigOut, RFSync);
          TIME.Wait(20e-3);
          THOR.CleanUp(SysTrigOut);
        }
      }
    }
  }

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
FloatM1D Measure1PortVector(ThorRFPort &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1kHz, const UnsignedS &average = 1):

Parameters:
thorPort: HPRF1-4, TRX1-4
rfMeasureLevel: -100dBm to +4dBm
rfFreq: 300MHz to 6GHz
resultType: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR, RF_VECTOR_POLAR, RF_VECTOR_VSWR, RF_VECTOR_RETURN_LOSS
resBW: 1Hz - 100kHz
average: 1 to anything
*/
#if ENABLE_Measure1PortVector
TEST(Measure1PortVector)
{
  PrintTestName();
  std::cout << "Running Measure1PortVector ..." << std::endl;

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);
  
  const int maxNumPorts(8);
  const int maxFreqs(4);
  const int maxLevels(3);
  const int maxResultTypes(5);

  // High Power RF transmit ports 1..4
  // RF transmit / receive ports 1..4

  ThorPortS thorPorts[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4, TRX1, TRX2, TRX3, TRX4 };
  double rfFreqs[maxFreqs] =         { 6e9,  1e9, 900e6, 300e6 };
  double measureLevels[maxLevels] =  { -100, 0,    4    };
  double resBWs[maxLevels] =         { 1,    10e3, 100e3 };
  UnsignedS averages[maxLevels] =    { 1,    10,   100   };
  RFVectorResultTypeS resultTypes[maxResultTypes] = {
    RF_VECTOR_CARTESIAN,
    RF_VECTOR_LOG_POLAR,
    RF_VECTOR_POLAR,
    RF_VECTOR_VSWR,
    RF_VECTOR_RETURN_LOSS
  };

  // Thor Measure 1 Port Vector
  for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
    const ThorPortS thorPort(thorPorts[pIdx]);
    for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
      const FloatS rfFreq(rfFreqs[fIdx]);
      for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
        const FloatM measureLevel(measureLevels[lIdx]);
        const FloatS resBW(resBWs[lIdx]);
        const UnsignedS average(averages[lIdx]);
        for (int rtIdx(0); rtIdx < maxResultTypes; ++rtIdx) {
          const RFVectorResultTypeS resultType(resultTypes[rtIdx]);
          FloatM1D onePortMeas = THOR.Measure1PortVector(thorPort, measureLevel, rfFreq, resultType, resBW, average);
          if (resultType == RF_VECTOR_CARTESIAN || resultType == RF_VECTOR_POLAR)
            CHECK_CLOSE(0.0, onePortMeas, 1e-9);
        }
      }
    }
  }

  // High Power RF receive ports 1..16: not supported on THOR.Measure1PortVector()

  // Shutting Down
  THOR.ShutDown();
}
#endif

/*
FloatM1D Measure2PortsVector(ThorRFPort &thorPort1, ThorRFPort &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW = 1kHz, const UnsignedS &average = 1):

Parameters:
thorPort1: HPRF1-4, TRX1-4
thorPort2: TRX1-4 (if thorPort1 is HPRF1-4), HPRF1-4 (if thorPort1 is TRX1-4)
rfMeasureLevel: -100dBm to +4dBm
rfFreq: 300MHz to 6GHz
resultType: RF_VECTOR_CARTESIAN, RF_VECTOR_LOG_POLAR, RF_VECTOR_POLAR, RF_VECTOR_VSWR, RF_VECTOR_RETURN_LOSS
resBW: 1Hz - 100kHz
average: 1 to anything
*/
#if ENABLE_Measure2PortsVector
TEST(Measure2PortsVector)
{
  PrintTestName();
  std::cout << "Running Measure2PortsVector ..." << std::endl;

  // Initialize Thor
  BoolM initSuccess = THOR.Initialize(); 
  CHECK_EQUAL(true, initSuccess);

  const int maxNumPorts(4);
  const int maxFreqs(4);
  const int maxLevels(3);
  const int maxResultTypes(3);
  
  // Port1: High Power RF transmit ports 1..4
  // Port2: RF transmit / receive ports 1..4
  {
    ThorPortS thorPort1s[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    ThorPortS thorPort2s[maxNumPorts] = { TRX1,  TRX2,  TRX3,  TRX4  };
    double rfFreqs[maxFreqs] =        { 6e9,  1e9, 900e6, 300e6 };
    double measureLevels[maxLevels] = { -100, 0,    4     };
    double resBWs[maxLevels] =        { 1,    10e3, 100e3 };
    UnsignedS averages[maxLevels] =   { 1,    10,   100   };
    RFVectorResultTypeS resultTypes[maxResultTypes] =
    {
      RF_VECTOR_CARTESIAN,
      RF_VECTOR_LOG_POLAR,
      RF_VECTOR_POLAR,
      //RF_VECTOR_VSWR,       // caused exception
      //RF_VECTOR_RETURN_LOSS // caused exception
    };

    // Thor Measure 2 Ports Vector
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort1(thorPort1s[pIdx]);
      const ThorPortS thorPort2(thorPort2s[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
          const FloatM measureLevel(measureLevels[lIdx]);
          const FloatS resBW(resBWs[lIdx]);
          const UnsignedS average(averages[lIdx]);
          for (int rtIdx(0); rtIdx < maxResultTypes; ++rtIdx) {
            const RFVectorResultTypeS resultType(resultTypes[rtIdx]);
            FloatM1D twoPortsMeas = THOR.Measure2PortsVector(
              thorPort1, thorPort2, measureLevel, rfFreq, resultType, resBW, average);
            if (resultType == RF_VECTOR_CARTESIAN || resultType == RF_VECTOR_POLAR)
              CHECK_CLOSE(0.0, twoPortsMeas, 1e-9);
          }
        }
      }
    }
  }

  // Port1: RF transmit / receive ports 1..4
  // Port2: High Power RF transmit ports 1..4
  {
    ThorPortS thorPort1s[maxNumPorts] = { TRX1,  TRX2,  TRX3,  TRX4  };
    ThorPortS thorPort2s[maxNumPorts] = { HPRF1, HPRF2, HPRF3, HPRF4 };
    double rfFreqs[maxFreqs] =        { 6e9,  1e9, 900e6, 300e6 };
    double measureLevels[maxLevels] = { -100, 0,    4     };
    double resBWs[maxLevels] =        { 1,    10e3, 100e3 };
    UnsignedS averages[maxLevels] =   { 1,    10,   100   };
    RFVectorResultTypeS resultTypes[maxResultTypes] = {
      RF_VECTOR_CARTESIAN,
      RF_VECTOR_LOG_POLAR,
      RF_VECTOR_POLAR,
      //RF_VECTOR_VSWR,       // caused exception
      //RF_VECTOR_RETURN_LOSS // caused exception
    };

    // Thor Measure 2 Ports Vector
    for (int pIdx(0); pIdx < maxNumPorts; ++pIdx) {
      const ThorPortS thorPort1(thorPort1s[pIdx]);
      const ThorPortS thorPort2(thorPort2s[pIdx]);
      for (int fIdx(0); fIdx < maxFreqs; ++fIdx) {
        const FloatS rfFreq(rfFreqs[fIdx]);
        for (int lIdx(0); lIdx < maxLevels; ++lIdx) {
          const FloatM measureLevel(measureLevels[lIdx]);
          const FloatS resBW(resBWs[lIdx]);
          const UnsignedS average(averages[lIdx]);
          for (int rtIdx(0); rtIdx < maxResultTypes; ++rtIdx) {
            const RFVectorResultTypeS resultType(resultTypes[rtIdx]);
            FloatM1D twoPortsMeas = THOR.Measure2PortsVector(
              thorPort1, thorPort2, measureLevel, rfFreq, resultType, resBW, average);
            if (resultType == RF_VECTOR_CARTESIAN || resultType == RF_VECTOR_POLAR)
              CHECK_CLOSE(0.0, twoPortsMeas, 1e-9);
          }
        }
      }
    }
  }

  // Shutting Down
  THOR.ShutDown();
}
#endif

#if ENABLE_Additional_Coverage
//This test was added to increase GCOV coverage
TEST(Additional_Coverage)
{
    PrintTestName();
    // Initialize Thor
    BoolM initSuccess = THOR.Initialize(); 
    CHECK_EQUAL(true, initSuccess);
    
    const PinM SysTrigOut("SYSTRIGOUT");
    const StringS waveName("Source_25pct_100uS_10x_Pulse");
    const StringS RFSync("RFSync");
    const UnsignedS arraySize(1000);
    const FloatS awgFs = 100e6; // 100MHz;
    const UnsignedS pulseWidthSize(250);
    const UnsignedS loopCount(10);
    const FloatS sampleRate(100e6); // 100MHz;
    FloatM1D iData(arraySize, 0);
    FloatM1D qData(arraySize, 0);
    double measureLevels[2] =  { -100, 0};
    const FloatM measureLevel(measureLevels[0]);
    for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    
    THOR.SourceMod(HPRF1, 9 dBm, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), "");
    THOR.SourceMod(HPRF1, 12 dBm, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), "");
    THOR.SourceMod(TRX1, 9 dBm, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), "");
        
    {
        SiteSetRestore(SITE_1+SITE_2);
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(SITE_1+SITE_4);
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(SITE_2+SITE_3);
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(SITE_3+SITE_4);
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(Sites(SITE_1));
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(Sites(SITE_2));
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(Sites(SITE_3));
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }
    {
        SiteSetRestore(Sites(SITE_4));
        THOR.Measure2PortsVector(HPRF1, TRX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
        THOR.Measure2PortsVector(TRX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1);
    }

    // Shutting Down
    THOR.ShutDown();
}
#endif

#if ENABLE_Negative
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
    // run on simulator only 
    if (!isSim())            
        return;
    PrintTestName();
    
     // Initialize Thor
    BoolM initSuccess = THOR.Initialize(); 
    CHECK_EQUAL(true, initSuccess);
    
    const PinM SysTrigOut("SYSTRIGOUT");
    const StringS waveName("Source_25pct_100uS_10x_Pulse");
    const StringS RFSync("RFSync");
    const UnsignedS arraySize(1000);
    const FloatS awgFs = 100e6; // 100MHz;
    const UnsignedS pulseWidthSize(250);
    const UnsignedS loopCount(10);
    const FloatS sampleRate(100e6); // 100MHz;
    FloatM1D iData(arraySize, 0);
    FloatM1D qData(arraySize, 0);
    double measureLevels[2] =  { -100, 0};
    const FloatM measureLevel(measureLevels[0]);
    for (UnsignedS dataIndex = 0; dataIndex < pulseWidthSize; ++dataIndex) {
        iData.SetValue(dataIndex, 1);
    }
    
    NEGATIVE(THOR.Source(HPRF1,17 dBm,0));                        //High Power error
    NEGATIVE(THOR.Source(HPRF1,999 dBm,900e6));                   //Max Power   
    NEGATIVE(THOR.Source(RX1,999 dBm,900e6));                     //Rx
    NEGATIVE(THOR.Source(TRX1,999 dBm,900e6));                    //Trx Max Power
    
    NEGATIVE(THOR.SourceTwoTones(HPRF1, 999 dBm, 900e6, 1, 1e9));                     //Power out of Range
    NEGATIVE(THOR.SourceTwoTones(RX1, 0, 900e6, 1, 1e9));                             //Rx
    NEGATIVE(THOR.SourceTwoTones(TRX1, 999 dBm, 900e6, 1, 1e9));                      //Max Power
  
    NEGATIVE(THOR.SourceMod(HPRF1, 9 dBm, 910e6, waveName, iData, qData, sampleRate, UnsignedS(1), RFSync));                       //Frequency
    NEGATIVE(THOR.SourceMod(HPRF1, 999 dBm, 900e6, waveName, iData, qData, sampleRate, UnsignedS(1), RFSync));                     //MaxPower
    NEGATIVE(THOR.SourceMod(RX1, 999 dBm, 900e6, waveName, iData, qData, sampleRate, UnsignedS(1), RFSync));                       //Rx
    NEGATIVE(THOR.SourceMod(TRX1, 999 dBm, 900e6, waveName, iData, qData, sampleRate, UnsignedS(1), RFSync));                      //Max Power
    
    NEGATIVE(THOR.SourceTwoTonesCWMod(HPRF1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, RFSync));  //Power
    NEGATIVE(THOR.SourceTwoTonesCWMod(RX1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, RFSync));    //Rx
    NEGATIVE(THOR.SourceTwoTonesCWMod(TRX1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, RFSync));   //Power

    NEGATIVE(THOR.SourceTwoTonesMod(HPRF1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, waveName, iData, qData, sampleRate, loopCount, RFSync));
    NEGATIVE(THOR.SourceTwoTonesMod(HPRF1, 9 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, waveName, iData, qData, sampleRate, loopCount, ""));
    NEGATIVE(THOR.SourceTwoTonesMod(RX1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, waveName, iData, qData, sampleRate, loopCount, RFSync));
    NEGATIVE(THOR.SourceTwoTonesMod(TRX1, 12 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, waveName, iData, qData, sampleRate, loopCount, RFSync));
    NEGATIVE(THOR.SourceTwoTonesMod(TRX1, 9 dBm, 900e6, waveName, iData, qData, sampleRate, loopCount, 1, 1e9, waveName, iData, qData, sampleRate, loopCount, ""));

    NEGATIVE(THOR.Measure(HPRF1, ThorMeasureTypeS(SCALAR), measureLevel, 900e6, 300, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(HPRF1, ThorMeasureTypeS(SCALAR), measureLevel, 900e6, 3e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(HPRF1, ThorMeasureTypeS(SCALAR), 999 dBm, 900e6, 30e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(HPRF1, ThorMeasureTypeS(PIN), 999 dBm, 90e6, 30e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(HPRF1, ThorMeasureTypeS(PIN), 999 dBm, 900e6, 30e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(RX1, ThorMeasureTypeS(PIN), 999 dBm, 900e6, 30e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    NEGATIVE(THOR.Measure(TRX1, ThorMeasureTypeS(PIN), 999 dBm, 900e6, 30e3, 1, RF_DATA_CALIBRATED, UTL_VOID));
    
    NEGATIVE(THOR.MeasureUser(HPRF1, ThorMeasureTypeS(SCALAR), 999 dBm, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, RFSync));
    NEGATIVE(THOR.MeasureUser(HPRF1, ThorMeasureTypeS(SCALAR), measureLevel, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(HPRF1, ThorMeasureTypeS(PIN), measureLevel, 90e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(HPRF1, ThorMeasureTypeS(PIN), measureLevel, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(RX1, ThorMeasureTypeS(PIN), measureLevel, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(RX1, ThorMeasureTypeS(PIN), 999 dBm, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(TRX1, ThorMeasureTypeS(PIN), 999 dBm, 900e6, 1e6, 489e3, 16, 1, RF_DATA_CALIBRATED, ""));
    NEGATIVE(THOR.MeasureUser(TRX1, ThorMeasureTypeS(PIN), measureLevel, 900e6, 200e6, 400e6, 16, 1, RF_DATA_CALIBRATED, ""));
    
    THOR.SourceMod(HPRF1, 35, 900e6, waveName, iData, qData, awgFs, UnsignedS(1), RFSync);
    THOR.MeasureUser(HPRF1, ThorMeasureTypeS(SCALAR), measureLevel, 900e6, 1e6, 489e3, 16, 1, RF_DATA_RAW, RFSync);
    THOR.Start(SysTrigOut, RFSync);
    NEGATIVE(THOR.ReadTimeDomain());
    
    NEGATIVE(THOR.Measure1PortVector(RX1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));
    NEGATIVE(THOR.Measure1PortVector(HPRF1, 999 dBm, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));
    NEGATIVE(THOR.Measure1PortVector(TRX1, 999 dBm, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));
    
    NEGATIVE(THOR.Measure2PortsVector(RX1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));
    NEGATIVE(THOR.Measure2PortsVector(HPRF1, HPRF1, measureLevel, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));
    NEGATIVE(THOR.Measure2PortsVector(HPRF1, TRX1, 999 dBm, 900e6, RF_VECTOR_CARTESIAN, 1e+3, 1));

    // Shutting Down
    THOR.ShutDown();
}
#endif

