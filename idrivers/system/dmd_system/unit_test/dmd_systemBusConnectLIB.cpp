//-----------------------------------------------------------------------------
// dmd_systemBusConnectLIB.cpp
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("DIBU_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
  }
}

// Enable extended validation for a pin/pingroup
TEST(ExtendedValidation)
{
  DumpDebug0("ExtendedValidation");
  char const drivername[] = "dmd_system";
  int hwType;

  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DIBUCAL");
  UTL_AddValidationTypes("pinCal", &hwType, 1);
  hwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType("DMM34401A");
  UTL_AddValidationTypes("pinDmm", &hwType, 1);
  dvrMgr->GetDriver(drivername)->GetPropertyManager()->SetExtendedValidation(true);
}

TEST(CalBusAbus)
{
  DumpDebug0("CalBusAbus");
  // run both on hardware and simulator

  PinML pinCal("pinCal");
  PinML pinDmm("pinDmm");
  SYSConnectPathS Path1(SYS_PATH_DUT);
  SYSConnectPathS Path2(SYS_PATH_INSTRUMENT);
  SYSConnectModeS Mode1(SYS_MODE_ABUS);
  SYSConnectModeS Mode2(SYS_DMM_MODE_MEASURE_R2W);
  DumpDebug1ML("Connect");
  SYS.Connect(pinCal, Path1, Mode1, pinDmm, Path2, Mode2);
  DumpDebug1ML("GetConnectState");
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));

  DumpDebug1ML("Disconnect");
  SYS.Disconnect(pinCal, pinDmm);
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDmm));

  SYS.Connect(pinCal, Path1, Mode1, pinDmm, Path2, Mode2);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));

  SYS.DisconnectAll();
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDmm));

  Mode2 = SYS_DMM_MODE_MEASURE_I;
  SYS.Connect(pinCal, Path1, Mode1, pinDmm, Path2, Mode2);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));

  SYS.Disconnect(pinCal, pinDmm);

  Mode2 = SYS_DMM_MODE_MEASURE_V;
  SYS.Connect(pinCal, Path1, Mode1, pinDmm, Path2, Mode2);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));

  SYS.Disconnect(pinCal, pinDmm);

  Mode2 = SYS_DMM_MODE_MEASURE_R4W;
  SYS.Connect(pinCal, Path1, Mode1, pinDmm, Path2, Mode2);
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal));
  CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDmm));

  SYS.Disconnect(pinCal, pinDmm);

  /*The following tests the Dpin PPmu connection to the meter */

  PinM pinDMM("pinDmm");
  PinM MyDPIN("pin10");

  if (!isSim()) {
    DumpDebug1ML("Initialize");
    DMM.Initialize(pinDMM);
  }

  Sites savedSites = ActiveSites;
    
  for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter){    
    RunTime.SetActiveSites (*siter);

    float rangeI=0.00008; // small Current range
    float forceV=1.00; // start with 1V.

    //loop on few voltages.
    for (int loopcnt=0; loopcnt<2; loopcnt++){

      forceV=forceV +  1.50;
      
      VI.ForceI(MyDPIN,0,rangeI); // Opens Force connection. Must be before SYS.Connect
      VI.ForceV(MyDPIN,forceV); // Opens Force connection. Must be before SYS.Connect
      
      SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, MyDPIN, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
      
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(MyDPIN));
      
      VI.Connect(MyDPIN,VI_TO_DUT,VI_MODE_LOCAL); // This is needed, SYS.Connect is not enough
      
      DMM.SetMeasureSamples(pinDMM, 10);
      CHECK_EQUAL(10, DMM.GetMeasureSamples(pinDMM));
      
      // Configure DMM 
      DMM.SetMeasureMode(pinDMM, DMM_MODE_MEASURE_V);
      CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDMM));
      
      (UTL_DELAY_MANAGER::GetDelayManager())->Wait(10.0e-3); // wait 10mS
      
      // Measure with range 5.0V
      if (!isSim()) {
        FloatM expectValM = forceV;
        FloatM simValM = expectValM;
        float  resolution = 10e-6; // 10uV
        float  marginErr = 0.10;    
        FloatM resultM;
        
        DMM.Measure (pinDMM, 5.0, resolution, resultM, simValM); // Make the measurements
        CHECK_CLOSE(10.0, DMM.GetMeasureRange(pinDMM), 1e-10);
        CHECK_CLOSE(resolution, DMM.GetMeasureResolution(pinDMM), 1e-10);
        CHECK_CLOSE ( expectValM, resultM, expectValM * marginErr );
      }
      
      SYS.Disconnect(pinDMM, MyDPIN);
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(MyDPIN));
      
      SYS.Connect(pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V, MyDPIN, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(MyDPIN));
      
      SYS.DisconnectAll();
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinDMM));
      CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(MyDPIN));
      
      SYS.Connect( MyDPIN, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, pinDMM, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
      ConnectStateM cs = SYS.GetConnectState(pinDMM);
      CHECK_EQUAL(CONNECT_ON, cs);
      CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(MyDPIN));
      
      SYS.DisconnectAll(); 
    }
  }
  RunTime.SetActiveSites(savedSites);

}

TEST(DMM)
{
  DumpDebug0("DMM");
  // run both on hardware and simulator

  PinM pinCal("pinCal");
  PinM pinDmm("pinDmm");
  if (!isSim()) {
    DumpDebug1ML("Initialize");
    DMM.Initialize(pinDmm);
  }

  DumpDebug1ML("SetMeasureMode, GetMeasureMode");
  enum { DMMModeSize = 4 };
  DMM_MEASURE_MODE modes[DMMModeSize] = {DMM_MODE_MEASURE_V, DMM_MODE_MEASURE_I, DMM_MODE_MEASURE_R2W, DMM_MODE_MEASURE_R4W};
  for (int ddx = 0; ddx < DMMModeSize; ++ddx) {
    DMM.SetMeasureMode(pinDmm, modes[ddx]);
    CHECK_EQUAL(modes[ddx], DMM.GetMeasureMode(pinDmm));
  }

  SYS.Connect(pinCal, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
  CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(pinDmm));

//TODO  DumpDebug1ML("GetconnectState");
  DumpDebug1ML("SetMeasureSamples");
  DMM.SetMeasureSamples(pinDmm, 1);
  DumpDebug1ML("GetMeasureSamples");
  CHECK_EQUAL(1, DMM.GetMeasureSamples(pinDmm));

  if (!isSim()) {
    FloatM measure;
    DumpDebug1ML("Measure");
    DMM.Measure(pinDmm, 5.0, 10e-6, measure, 2.0);
    DumpDebug1ML("GetMeasureRange");
    CHECK_CLOSE(10.0, DMM.GetMeasureRange(pinDmm), 1e-10);
    DumpDebug1ML("GetMeasureResolution");
    CHECK_CLOSE(10e-6, DMM.GetMeasureResolution(pinDmm), 1e-10);
  }
  DMM.SetMeasureSamples(pinDmm, 12);
  CHECK_EQUAL(12, DMM.GetMeasureSamples(pinDmm));

//TODO  DumpDebug1ML("MeasurePower");
//TODO  DumpDebug1ML("GetPowerFrequency");
//TODO  DumpDebug1ML("GetPowerLevel");

  SYS.Disconnect(pinCal, pinDmm);
}
