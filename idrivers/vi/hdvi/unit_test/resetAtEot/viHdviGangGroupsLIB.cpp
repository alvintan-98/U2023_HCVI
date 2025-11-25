//-----------------------------------------------------------------------------
// viHdviGangGroupsLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the hdvi driver.
// Requires a tester with at least 1 hdvi board, in order to pass.
// The viHdviEUT.uno/viHdviHUT.una file must be adjusted to match the hdvi board in the
// particular tester.
//
// This is a 1 site program.
//
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include "CSCHDVIRegDef.h"
#include <cmath>
#include "dev/unit_test/UTL_UnitTestUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include <stdlib.h>
#include "testerbus/manager/TesterBusIf.h"
#include "TestProg.hxx"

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

  // To debug the gang groups, need to uncomment out the debug printing in CSCHDVICardImpl::updateHWPinGrp
  // Look for the lines that have the following: "get new gang group" and "reuse gang group"
  bool isDebug() {
    static bool debug = !!::getenv("GANG_GROUP_DEBUG");
    return debug;
  }

  enum { vforceSize = 2 };
  double vfRanges[vforceSize] =           { 3.6,   7.0   };
  double vGangForces[vforceSize]  =       { 2.0,   3.8   };
  double imGangRanges[vforceSize] =       { 0.128, 0.256 };

  unsigned int const gangMultiplier(2);
  double const resistorVal(8.0);

} // namespace

void testGangGroups(PinML const & pins)
{
    FloatM1D utlVoidM1D(pins.GetNumPins());
    utlVoidM1D = UTL_VOID;
    FloatM1D Results;

    VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
    VI.Gate(pins, VI_GATE_ON);

    VI.InitializeMeasure(pins);

    VI.SetMeasureMethod(MEASURE_PARALLEL);

    for (int forceIdx = 0; forceIdx < vforceSize; ++forceIdx) {
      // Clamp/Force setup
      double const vForce(vGangForces[forceIdx]);
      double const iClamp((imGangRanges[forceIdx]) * gangMultiplier);
      VI.Force(pins, VI_FORCE_V, vForce, vfRanges[forceIdx], iClamp);

      double const imRange((imGangRanges[forceIdx]) * gangMultiplier);
      // start measure
      VI.StartMeasure(
        pins,
        VI_MEASURE_I,
        VI_MEASURE_AVERAGE,
        imRange,
        4,
        10e-6);

      // read measure
      VI.ReadMeasureAverage(pins, Results, utlVoidM1D);
    }
    VI.Gate(pins, VI_GATE_OFF_LOZ); // include force 0V
    VI.Disconnect(pins);
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        UT_LoadBoardInfo(); // print installed load board
    const bool isVtap(LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP");
    int numImas(SYS.GetNumberOfIMAModules());
    std::string adapterName((numImas > 1) ? (isVtap ? "my_lb_Mima_DxV" : "my_lb_Mima") : "my_lb");
    BaseSymbol *lbrdSym(TR_FindSymbol(adapterName.c_str(), EV_LOADBOARD));
  
    if (lbrdSym) {
        std::cout << "Selecting Loadboard: "<< adapterName << std::endl;
        EV_CURTP->SetActiveLoadboard(lbrdSym);
    }        
}

#if 1
TEST(VFIM_50_GangGroups)
{
  std::cout << "Testing VFIM_50_GangGroups ..." << std::endl;

  PinML const allPins("pinGroupAll");

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  PinML gangGrp1;
  gangGrp1 += allPins[0];
  if (isDebug())
    std::cout << "gangGrp1 = " << gangGrp1 << std::endl;
  testGangGroups(gangGrp1);

  PinML gangGrp2;
  gangGrp2 += allPins[1];
  if (isDebug())
    std::cout << "gangGrp2 = " << gangGrp2 << std::endl;
  testGangGroups(gangGrp2);

  PinML gangGrp3;
  gangGrp3 += allPins[2];
  if (isDebug())
    std::cout << "gangGrp3 = " << gangGrp3 << std::endl;
  testGangGroups(gangGrp3);

  PinML gangGrp4;
  gangGrp4 += allPins[3];
  if (isDebug())
    std::cout << "gangGrp4 = " << gangGrp4 << std::endl;
  testGangGroups(gangGrp4);

  PinML gangGrp5;
  gangGrp5 += allPins[4];
  if (isDebug())
    std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
  testGangGroups(gangGrp5);

  PinML gangGrp6;
  gangGrp6 += allPins[5];
  if (isDebug())
    std::cout << "gangGrp6 = " << gangGrp6 << std::endl;
  testGangGroups(gangGrp6);

  PinML gangGrp7;
  gangGrp7 += allPins[6];
  if (isDebug())
    std::cout << "gangGrp7 = " << gangGrp7 << std::endl;
  testGangGroups(gangGrp7);

  PinML gangGrp8;
  gangGrp8 += allPins[7];
  if (isDebug())
    std::cout << "gangGrp8 = " << gangGrp8 << std::endl;
  testGangGroups(gangGrp8);

  PinML gangGrp9;
  gangGrp9 += allPins[8];
  if (isDebug())
    std::cout << "gangGrp9 = " << gangGrp9 << std::endl;
  testGangGroups(gangGrp9);

  PinML gangGrp10;
  gangGrp10 += allPins[9];
  if (isDebug())
    std::cout << "gangGrp10 = " << gangGrp10 << std::endl;
  testGangGroups(gangGrp10);

  PinML gangGrp11;
  gangGrp11 += allPins[10];
  if (isDebug())
    std::cout << "gangGrp11 = " << gangGrp11 << std::endl;
  testGangGroups(gangGrp11);

  PinML gangGrp12;
  gangGrp12 += allPins[11];
  if (isDebug())
    std::cout << "gangGrp12 = " << gangGrp12 << std::endl;
  testGangGroups(gangGrp12);

  PinML gangGrp13;
  gangGrp13 += allPins[12];
  if (isDebug())
    std::cout << "gangGrp13 = " << gangGrp13 << std::endl;
  testGangGroups(gangGrp13);

  PinML gangGrp14;
  gangGrp14 += allPins[13];
  if (isDebug())
    std::cout << "gangGrp14 = " << gangGrp14 << std::endl;
  testGangGroups(gangGrp14);

  PinML gangGrp15;
  gangGrp15 += allPins[14];
  if (isDebug())
    std::cout << "gangGrp15 = " << gangGrp15 << std::endl;
  testGangGroups(gangGrp15);

  PinML gangGrp16;
  gangGrp16 += allPins[15];
  if (isDebug())
    std::cout << "gangGrp16 = " << gangGrp16 << std::endl;
  testGangGroups(gangGrp16);

  PinML gangGrp17;
  gangGrp17 += allPins[16];
  if (isDebug())
    std::cout << "gangGrp17 = " << gangGrp17 << std::endl;
  testGangGroups(gangGrp17);

  PinML gangGrp18;
  gangGrp18 += allPins[17];
  if (isDebug())
    std::cout << "gangGrp18 = " << gangGrp18 << std::endl;
  testGangGroups(gangGrp18);

  PinML gangGrp19;
  gangGrp19 += allPins[18];
  if (isDebug())
    std::cout << "gangGrp19 = " << gangGrp19 << std::endl;
  testGangGroups(gangGrp19);

  PinML gangGrp20;
  gangGrp20 += allPins[19];
  if (isDebug())
    std::cout << "gangGrp20 = " << gangGrp20 << std::endl;
  testGangGroups(gangGrp20);

  PinML gangGrp21;
  gangGrp21 += allPins[20];
  if (isDebug())
    std::cout << "gangGrp21 = " << gangGrp21 << std::endl;
  testGangGroups(gangGrp21);

  PinML gangGrp22;
  gangGrp22 += allPins[21];
  if (isDebug())
    std::cout << "gangGrp22 = " << gangGrp22 << std::endl;
  testGangGroups(gangGrp22);

  PinML gangGrp23;
  gangGrp23 += allPins[22];
  if (isDebug())
    std::cout << "gangGrp23 = " << gangGrp23 << std::endl;
  testGangGroups(gangGrp23);

  PinML gangGrp24;
  gangGrp24 += allPins[23];
  if (isDebug())
    std::cout << "gangGrp24 = " << gangGrp24 << std::endl;
  testGangGroups(gangGrp24);

  PinML gangGrp25;
  gangGrp25 += allPins[24];
  if (isDebug())
    std::cout << "gangGrp25 = " << gangGrp25 << std::endl;
  testGangGroups(gangGrp25);

  PinML gangGrp26;
  gangGrp26 += allPins[25];
  if (isDebug())
    std::cout << "gangGrp26 = " << gangGrp26 << std::endl;
  testGangGroups(gangGrp26);

  PinML gangGrp27;
  gangGrp27 += allPins[26];
  if (isDebug())
    std::cout << "gangGrp27 = " << gangGrp27 << std::endl;
  testGangGroups(gangGrp27);

  PinML gangGrp28;
  gangGrp28 += allPins[27];
  if (isDebug())
    std::cout << "gangGrp28 = " << gangGrp28 << std::endl;
  testGangGroups(gangGrp28);

  PinML gangGrp29;
  gangGrp29 += allPins[28];
  if (isDebug())
    std::cout << "gangGrp29 = " << gangGrp29 << std::endl;
  testGangGroups(gangGrp29);

  PinML gangGrp30;
  gangGrp30 += allPins[29];
  if (isDebug())
    std::cout << "gangGrp30 = " << gangGrp30 << std::endl;
  testGangGroups(gangGrp30);

  PinML gangGrp31;
  gangGrp31 += allPins[30];
  if (isDebug())
    std::cout << "gangGrp31 = " << gangGrp31 << std::endl;
  testGangGroups(gangGrp31);

  PinML gangGrp32;
  gangGrp32 += allPins[31];
  if (isDebug())
    std::cout << "gangGrp32 = " << gangGrp32 << std::endl;
  testGangGroups(gangGrp32);

  PinML gangGrp33;
  gangGrp33 += allPins[32];
  if (isDebug())
    std::cout << "gangGrp33 = " << gangGrp33 << std::endl;
  testGangGroups(gangGrp33);

  PinML gangGrp34;
  gangGrp34 += allPins[33];
  if (isDebug())
    std::cout << "gangGrp34 = " << gangGrp34 << std::endl;
  testGangGroups(gangGrp34);

  PinML gangGrp35;
  gangGrp35 += allPins[34];
  if (isDebug())
    std::cout << "gangGrp35 = " << gangGrp35 << std::endl;
  testGangGroups(gangGrp35);

  PinML gangGrp36;
  gangGrp36 += allPins[35];
  if (isDebug())
    std::cout << "gangGrp36 = " << gangGrp36 << std::endl;
  testGangGroups(gangGrp36);

  PinML gangGrp37;
  gangGrp37 += allPins[0];
  if (isDebug())
    std::cout << "gangGrp37 = " << gangGrp37 << std::endl;
  testGangGroups(gangGrp37);

  PinML gangGrp38;
  gangGrp38 += allPins[1];
  if (isDebug())
    std::cout << "gangGrp38 = " << gangGrp38 << std::endl;
  testGangGroups(gangGrp38);

  PinML gangGrp39;
  gangGrp39 += allPins[2];
  if (isDebug())
    std::cout << "gangGrp39 = " << gangGrp39 << std::endl;
  testGangGroups(gangGrp39);

  PinML gangGrp40;
  gangGrp40 += allPins[3];
  if (isDebug())
    std::cout << "gangGrp40 = " << gangGrp40 << std::endl;
  testGangGroups(gangGrp40);

  PinML gangGrp41;
  gangGrp41 += allPins[4];
  if (isDebug())
    std::cout << "gangGrp41 = " << gangGrp41 << std::endl;
  testGangGroups(gangGrp41);

  PinML gangGrp42;
  gangGrp42 += allPins[5];
  if (isDebug())
    std::cout << "gangGrp42 = " << gangGrp42 << std::endl;
  testGangGroups(gangGrp42);

  PinML gangGrp43;
  gangGrp43 += allPins[6];
  if (isDebug())
    std::cout << "gangGrp43 = " << gangGrp43 << std::endl;
  testGangGroups(gangGrp43);

  PinML gangGrp44;
  gangGrp44 += allPins[7];
  if (isDebug())
    std::cout << "gangGrp44 = " << gangGrp44 << std::endl;
  testGangGroups(gangGrp44);

  PinML gangGrp45;
  gangGrp45 += allPins[8];
  if (isDebug())
    std::cout << "gangGrp45 = " << gangGrp45 << std::endl;
  testGangGroups(gangGrp45);

  PinML gangGrp46;
  gangGrp46 += allPins[9];
  if (isDebug())
    std::cout << "gangGrp46 = " << gangGrp46 << std::endl;
  testGangGroups(gangGrp46);

  PinML gangGrp47;
  gangGrp47 += allPins[10];
  if (isDebug())
    std::cout << "gangGrp47 = " << gangGrp47 << std::endl;
  testGangGroups(gangGrp47);

  PinML gangGrp48;
  gangGrp48 += allPins[11];
  if (isDebug())
    std::cout << "gangGrp48 = " << gangGrp48 << std::endl;
  testGangGroups(gangGrp48);

  PinML gangGrp49;
  gangGrp49 += allPins[12];
  if (isDebug())
    std::cout << "gangGrp49 = " << gangGrp49 << std::endl;
  testGangGroups(gangGrp49);

  PinML gangGrp50;
  gangGrp50 += allPins[13];
  if (isDebug())
    std::cout << "gangGrp50 = " << gangGrp50 << std::endl;
  testGangGroups(gangGrp50);

}
#endif

#if 1
TEST(VFIM_Max_GangGroups)
{
    std::cout << "Testing large amount of unique GangGroups ..." << std::endl;
    
    PinML const allPins("pinGroupAll");
    int nr_pins = allPins.GetNumPins();
    
    // the maximum amount of additional groups we can create without an exeption
    // this leaves 1 free gang group
    int clr_grps = 3973;
    // some amount of groups greater then clr_grps
    int nr_grps = 4096;
    
    // create an array of pingroups
    // to force the creation of new groupid's in the driver
    PinML test_pin_arr[nr_grps];
    
    // start creating and accassing the pingroups
    for(int k = 0; k < nr_grps; ++k)
    {
        if(k > clr_grps)
        {
            // we need to start releasing groups to avoid exceptions
            test_pin_arr[k-clr_grps].Erase();
        }
        
        // create a variable group
        test_pin_arr[k] += allPins[k%nr_pins];
        // do something with the pingroup
        VI.Disconnect(test_pin_arr[k]);
            
        if (isDebug())
            std::cout << "gangGrp " << k << " = " << test_pin_arr[k] << std::endl;
    }
    
    // cleanup
    for(int k = 0; k < nr_grps; ++k)
    {
        test_pin_arr[k].Erase();
    }
}
#endif

#if 1
TEST(VFIMGangGroupsInLoop)
{
  std::cout << "Testing VFIMGangGroupsInLoop, taking about 72 seconds ..." << std::endl;

  PinML const allPins("pinGroupAll");

  VI.SetTimeout(0.002); // 2 msec
  CHECK_EQUAL(0.002, VI.GetTimeout());

  {
    int pinIdx(0);
    {
      PinML gangGrp1;
      gangGrp1 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp1 = " << gangGrp1 << std::endl;
      testGangGroups(gangGrp1);

      PinML gangGrp2;
      gangGrp2 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp2 = " << gangGrp2 << std::endl;
      testGangGroups(gangGrp2);
    }

    pinIdx = 0;

    PinML gangGrp1;
    gangGrp1 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp1 = " << gangGrp1 << std::endl;
    testGangGroups(gangGrp1);

    PinML gangGrp2;
    gangGrp2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp2 = " << gangGrp2 << std::endl;
    testGangGroups(gangGrp2);

    pinIdx = 0;

    PinML gangGrp1p2;
    gangGrp1p2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp1p2 = " << gangGrp1p2 << std::endl;
    testGangGroups(gangGrp1p2);

    PinML gangGrp2p2;
    gangGrp2p2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp2p2 = " << gangGrp2p2 << std::endl;
    testGangGroups(gangGrp2p2);

    PinML gangGrp4;
    gangGrp4 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp4 = " << gangGrp4 << std::endl;
    testGangGroups(gangGrp4);

    PinML gangGrp5;
    gangGrp5 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
    testGangGroups(gangGrp5);

    gangGrp5 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
    testGangGroups(gangGrp5);

    {
      pinIdx = 0;

      PinML gangGrp1p2;
      gangGrp1p2 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp1p2 = " << gangGrp1p2 << std::endl;
      testGangGroups(gangGrp1p2);

      PinML gangGrp2p2;
      gangGrp2p2 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp2p2 = " << gangGrp2p2 << std::endl;
      testGangGroups(gangGrp2p2);

      PinML gangGrp4;
      gangGrp4 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp4 = " << gangGrp4 << std::endl;
      testGangGroups(gangGrp4);

      PinML gangGrp5;
      gangGrp5 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
      testGangGroups(gangGrp5);

      gangGrp5 += allPins[pinIdx++];
      if (isDebug())
        std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
      testGangGroups(gangGrp5);
    }
  }

  int pinIdx(0);
  {
    PinML gangGrp1;
    gangGrp1 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp1 = " << gangGrp1 << std::endl;
    testGangGroups(gangGrp1);

    PinML gangGrp2;
    gangGrp2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp2 = " << gangGrp2 << std::endl;
    testGangGroups(gangGrp2);
  }

  pinIdx = 0;

  PinML gangGrp1;
  gangGrp1 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp1 = " << gangGrp1 << std::endl;
  testGangGroups(gangGrp1);

  PinML gangGrp2;
  gangGrp2 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp2 = " << gangGrp2 << std::endl;
  testGangGroups(gangGrp2);

  pinIdx = 0;

  PinML gangGrp1p2;
  gangGrp1p2 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp1p2 = " << gangGrp1p2 << std::endl;
  testGangGroups(gangGrp1p2);

  PinML gangGrp2p2;
  gangGrp2p2 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp2p2 = " << gangGrp2p2 << std::endl;
  testGangGroups(gangGrp2p2);

  PinML gangGrp4;
  gangGrp4 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp4 = " << gangGrp4 << std::endl;
  testGangGroups(gangGrp4);

  PinML gangGrp5;
  gangGrp5 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
  testGangGroups(gangGrp5);

  gangGrp5 += allPins[pinIdx++];
  if (isDebug())
    std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
  testGangGroups(gangGrp5);

  {
    pinIdx = 0;

    PinML gangGrp1p2;
    gangGrp1p2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp1p2 = " << gangGrp1p2 << std::endl;
    testGangGroups(gangGrp1p2);

    PinML gangGrp2p2;
    gangGrp2p2 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp2p2 = " << gangGrp2p2 << std::endl;
    testGangGroups(gangGrp2p2);

    PinML gangGrp4;
    gangGrp4 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp4 = " << gangGrp4 << std::endl;
    testGangGroups(gangGrp4);

    PinML gangGrp5;
    gangGrp5 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
    testGangGroups(gangGrp5);

    gangGrp5 += allPins[pinIdx++];
    if (isDebug())
      std::cout << "gangGrp5 = " << gangGrp5 << std::endl;
    testGangGroups(gangGrp5);
  }

  int maxLoops(10);
  if (isDebug() || !isSim())
    maxLoops = 4000;

  for (int loopIdx = 0; loopIdx < maxLoops; ++loopIdx) {
    PinML testPins;
    for (int pinIdx = 0; pinIdx < 5; ++pinIdx) {
      testPins += allPins[pinIdx];
      if (isDebug())
        std::cout << "testPins = " << testPins << std::endl;
    }
    testGangGroups(testPins);
  }
}
#endif
