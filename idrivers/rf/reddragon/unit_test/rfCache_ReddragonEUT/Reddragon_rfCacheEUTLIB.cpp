/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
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

#include "cap/area/CapArea.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/time/CpuTickTime.h"
#include "support_lib/rfgeneric_cache/UTLRFCacheData.h"
#include "UnisonDriver.h"
#include "support_lib/cache_data/ExecuteEngine.h"
#include "support_lib/cache_data/TestContext.h"
#include "support_lib/cache_data/TestStatusList.h"
#include "support_lib/rfgeneric_cache/UTLRFCacheData.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "testerbus/hwstate/HwStateTable.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
namespace 
{
    UTL_PROPERTY_MANAGER *dspPrMgr(0);
    
    PinM txPin1("RF_Tx1");
    PinM txPin2("RF_Tx2");
    PinM rxPin1("RF_Rx1");
    PinM rxPin2("RF_Rx2");
    PinML txPins("rfTxPins");
    PinML rxPins("rfRxPins");
    PinML rfPins("rfPins");
    PinML sysIn1("sysTrigIn1");
    PinML sysOut1("sysTrigOut1");
    
    bool isXSeries(true); // initialize in TEST(Pins)

    UTL::TestContext testCxt1;
    UTL::TestContext testCxt2;
    UTL::TestContext testCxt3;
}

#define TEST_PINS
#define TEST_CACHE_BASIC1
#define TEST_CACHE_BASIC2
#define TEST_CACHE_BASIC3
#ifdef TEST_PINS

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// PINS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(Pins)
{
  PrintTestName();
  isXSeries = !LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("Xseries");

  VERBOSE_CHECK(checkEqual(txPin1, true, txPin1.Valid()));
  VERBOSE_CHECK(checkEqual(txPin2, true, txPin2.Valid()));
  VERBOSE_CHECK(checkEqual(rxPin1, true, rxPin1.Valid()));
  VERBOSE_CHECK(checkEqual(rxPin2, true, rxPin2.Valid()));
  dspPrMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp");
}
#endif // TEST_PINS

#ifdef TEST_CACHE_BASIC1
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFAULTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(DefaultsSourceCW)
{
  PrintTestName();

  VERBOSE(RF.DefineSetup("setup", txPins, RF_SOURCE_CW, RF_GEN_SPLIT));
  VERBOSE(RF.DefineSetup("setup", rxPins, RF_MEASURE));
  VERBOSE(RF.ResolveSetup("setup"));
  VERBOSE(RF.SelectSetup("setup"));

  {
      UTL::TestContext &tcxt(testCxt1);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPins;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -5.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.5e9); //dBM
          srcCache->Performance = RF_PERFORMANCE_HIGH_SNR;
          srcCache->MaxLevel    = 0.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      else CHECK(false);
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPins,  4.5e9, RF.GetSourceFrequency(txPins), 0.001));
      VERBOSE_CHECK(checkClose(txPins,  -5.0,  RF.GetSourceLevel(txPins), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_SNR,  RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  {
      UTL::TestContext &tcxt(testCxt2);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPin1;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -3.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.3e9); //dBM
          srcCache->Performance = RF_PERFORMANCE_HIGH_LINEARITY;
          srcCache->MaxLevel    = 2.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      else CHECK(false);
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPin1,  4.3e9, RF.GetSourceFrequency(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin1,  -3.0,  RF.GetSourceLevel(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  4.5e9, RF.GetSourceFrequency(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  -5.0,  RF.GetSourceLevel(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_LINEARITY,  RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  {
      UTL::TestContext &tcxt(testCxt3);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPin2;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -4.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.7e9);
          srcCache->Performance = RF_PERFORMANCE_HIGH_LINEARITY;
          srcCache->MaxLevel    = 1.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      else CHECK(false);
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPin1,  4.3e9, RF.GetSourceFrequency(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin1,  -3.0,  RF.GetSourceLevel(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  4.7e9, RF.GetSourceFrequency(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  -4.0,  RF.GetSourceLevel(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_LINEARITY, RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  { // Re-execute of testCxt2.
      UTL::TestContext &tcxt(testCxt2);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          std::cout<<"*** Expected SrcCache not found in testCxt2"<<std::endl;
          CHECK(false);          
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPin1;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -3.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.3e9); //dBM
          srcCache->Performance = RF_PERFORMANCE_HIGH_LINEARITY;
          srcCache->MaxLevel    = 2.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      srcCache->setup(tcxt); // setup should not reload since reused from last setup.

      VERBOSE_CHECK(checkClose(txPin1,  4.3e9, RF.GetSourceFrequency(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin1,  -3.0,  RF.GetSourceLevel(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  4.7e9, RF.GetSourceFrequency(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  -4.0,  RF.GetSourceLevel(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_LINEARITY, RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  { // Re-execute of testCxt2.
      UTL::TestContext &tcxt(testCxt2);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          std::cout<<"*** Expected SrcCache not found in testCxt2"<<std::endl;
          CHECK(false);          
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPin1;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -3.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.3e9); //dBM
          srcCache->Performance = RF_PERFORMANCE_HIGH_LINEARITY;
          srcCache->MaxLevel    = 2.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPin1,  4.3e9, RF.GetSourceFrequency(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin1,  -3.0,  RF.GetSourceLevel(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  4.7e9, RF.GetSourceFrequency(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  -4.0,  RF.GetSourceLevel(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_LINEARITY, RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  { // Re-execute of testCxt1.
      UTL::TestContext &tcxt(testCxt1);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          std::cout<<"*** Expected SrcCache not found in testCxt1"<<std::endl;
          CHECK(false);          
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPins;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -5.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.5e9); //dBM
          srcCache->Performance = RF_PERFORMANCE_HIGH_SNR;
          srcCache->MaxLevel    = 0.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPins,  4.5e9, RF.GetSourceFrequency(txPins), 0.001));
      VERBOSE_CHECK(checkClose(txPins,  -5.0,  RF.GetSourceLevel(txPins), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_SNR, RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  { // Re-execute of testCxt3.
      UTL::TestContext &tcxt(testCxt3);
      UTL::ExecuteEngine exec(tcxt);
      IDriver::RfSourceCacheData *srcCache(tcxt.findCacheData<IDriver::RfSourceCacheData>());
      if (!srcCache) {
          std::cout<<"*** Expected SrcCache not found in testCxt3"<<std::endl;
          CHECK(false);          
          tcxt.appendCache(srcCache = new IDriver::RfSourceCacheData());
          srcCache->Pins = txPin2;
          srcCache->Level1     .Resize(srcCache->Pins.GetNumPins(), -4.0); //dBM
          srcCache->Frequency1 .Resize(srcCache->Pins.GetNumPins(), 4.7e9);
          srcCache->Performance = RF_PERFORMANCE_HIGH_LINEARITY;
          srcCache->MaxLevel    = 1.0; //dBM
          srcCache->markUpdated(); // Mark as updated.
      }
      srcCache->setup(tcxt);

      VERBOSE_CHECK(checkClose(txPin1,  4.5e9, RF.GetSourceFrequency(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin1,  -5.0,  RF.GetSourceLevel(txPin1), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  4.7e9, RF.GetSourceFrequency(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPin2,  -4.0,  RF.GetSourceLevel(txPin2), 0.001));
      VERBOSE_CHECK(checkClose(txPins,   0.0,  RF.GetSourceFrequency(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkClose(txPins, -200.0, RF.GetSourceLevel(txPins, RF_TONE_2), 0.001));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_ON,   RF.GetSourceConnectState(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, RF_NOISE_OFF, RF.GetNoiseSource(txPins)));
      VERBOSE_CHECK(checkEqual(txPins, CONNECT_OFF,  RF.GetSourceNoiseConnectState(txPins)));
      //VERBOSE_CHECK(checkEqual(txPins, RF_PERFORMANCE_HIGH_LINEARITY, RF.GetSourcePerformance(txPins))); // No API for this.

      exec.setup();
      TestStatusList tStatList;
      exec.getStatus(tStatList);
  }

  {
      Core::TesterBus::HwStateTable &hwStateTbl(Core::TesterBus::HwStateTable::Reference());
      std::cout<<"*HwStateTable:"<<std::endl;
      hwStateTbl.display(std::cout);
      //hwStateTbl.clearTable();
      //std::cout<<"**************"<<std::endl;
      //std::cout<<"After clear:"<<std::endl;
      //hwStateTbl.display(std::cout);
      std::cout<<"**************"<<std::endl;
  }
}

#endif // TEST_CACHE_BASIC1
