//-------------------------------------------------------------------------------
// TestSystemXSeq.cpp
//-------------------------------------------------------------------------------
// This unit tests sequencer functionality of the system driver.
// Requires a tester with at least 1 ovi board, in order to pass.

// pinb1c12 are channels 1 and 2 of OVI board
// AdapterBoard my_lb {
//    Pin {
//        Name = pin3;
//        PinType = ovi_pt;
//        Connection[0] {
//            TesterCh[1] = OVI3;
//            TesterCh[2] = OVI4;
//        }
//    }

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>



// TODO: Need to add resources for ABUS pins


namespace {
bool PrepSyncTable(const char *Name)
{
    bool ret = false;

    BaseSymbol *symb = TR_FindSymbol(Name);
    //ev_RunTime.RegisterSyncRef((EVO_SyncReference *) symb);
    ret = ((EVO_SyncReference *) symb) -> Execute();

    return ret;
}

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("AWGHSB_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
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

TEST(SyncRef)
{
    DumpDebug0("SyncRef");
    PinML trigInPin = "TrigInPins";
    PinML trigOutPin = "TrigOutPins";
    PinML sbaSyncPins = "SbaSyncPins";
    CHECK(trigInPin.Valid());
    CHECK(trigOutPin.Valid());
    CHECK(sbaSyncPins.Valid());

    // forcing synctable creation/sync line resolution
    CHECK(PrepSyncTable("MySyncTable"));

    // test GenerateTrigger out of context, no error
    SYS.GenerateTrigger(trigOutPin);

    // test ConnectSyncRef
    DumpDebug1ML("ConnectSyncRef with Non-existing SyncRef (fault expected)");
    SYS.ConnectSyncRef(trigInPin, "NonExistingSyncRef");

    DumpDebug1ML("ConnectSyncRef with Valid SyncRef");
    SYS.ConnectSyncRef(trigInPin,  "SyncRef3");
    CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(trigInPin));
    CHECK_EQUAL("SyncRef3", SYS.GetTriggerSyncRef(trigInPin));

    SYS.ConnectSyncRef(trigOutPin, "SyncRef2");
    CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    // TODO ssbasync missing cache update!
    //CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(sbaSyncPins));
    //CHECK_EQUAL("", SYS.GetTriggerSyncRef(sbaSyncPins));

    SYS.ConnectSyncRef(sbaSyncPins, "SyncRef2");
    CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    // TODO ssbasync missing cache update!
    //CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(sbaSyncPins));
    //CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(sbaSyncPins));

    SYS.ConnectSyncRef(trigOutPin, "SyncRef2", SYNC_REF_SOURCE_SEQUENCE);
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    // TODO ssbasync missing cache update!
    //CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(sbaSyncPins));
    //CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(sbaSyncPins));

    // To do: test SyncType:Pattern
    //DIGITAL.ConnectSyncRefs("SomePatternName");
    //SYS.ConnectSyncRef(trigInPin,  "SyncRef1");
    //DIGITAL.DisconnectSyncRefs();

    // test Disconnect SyncRef
    DumpDebug1ML("DisconnectSyncRef with Valid Pins");
    SYS.DisconnectSyncRef(sbaSyncPins);
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL(CONNECT_ON, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL("SyncRef2", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigInPin));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigInPin));
    // TODO ssbasync missing cache update!
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(sbaSyncPins));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(sbaSyncPins));

    SYS.DisconnectSyncRef(trigInPin); // this disconnects trigOuts & trigIns
    //SYS.DisconnectSyncRef(trigOutPin); // this disconnects trigOuts & trigIns thus no need to call this
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_CPU));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigOutPin, SYNC_REF_SOURCE_SEQUENCE));
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(trigInPin));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(trigInPin));
    // TODO ssbasync missing cache update!
    CHECK_EQUAL(CONNECT_OFF, SYS.GetTriggerConnectState(sbaSyncPins));
    CHECK_EQUAL("", SYS.GetTriggerSyncRef(sbaSyncPins));

    // test Disconnect SyncRef
    DumpDebug1ML("GenerateTrigger");
    SYS.GenerateTrigger(trigInPin);

    // test ReadTriggerState - real testing is done in HUT
    DumpDebug1ML("ReadTriggerState");
    BoolM1D simStatus(trigInPin.GetNumPins(),  false);
    BoolM1D trigStatus(trigInPin.GetNumPins(), true);
    trigStatus = SYS.ReadTriggerState(trigInPin, simStatus);

    // test ClearTrigger - real testing is done in HUT
    DumpDebug1ML("ClearTrigger");
    SYS.ClearTrigger(trigInPin);
}

TEST(Sequence)
{
  DumpDebug0("Sequence");
  PinML viPin   = "OviPin";      // channels 3 and 4 of OVI board
  FloatM forceV;
  forceV[SITE_1] = 1.0;
  forceV[SITE_2] = 2.0;
  VI.ForceV(viPin, 0.0);

  DumpDebug1ML("SEQ.BeginRecording");
  SEQ.BeginRecording("SEQ1");
  DumpDebug1ML("SEQ.BeginRecording bad parameter check");
  SEQ.BeginRecording("SEQ2");
  VI.ForceV(viPin, forceV);
  DumpDebug1ML("SEQ.EndRecording");
  SEQ.EndRecording();
  DumpDebug1ML("SEQ.EndRecording bad parameter check");
  SEQ.EndRecording();
  CHECK_EQUAL(0.0, VI.GetForceV(viPin));
  
  DumpDebug1ML("SEQ.Start");
  SEQ.Start("SEQ1");
  DumpDebug1ML("SEQ.Wait");
  SEQ.Wait();
  CHECK_EQUAL(forceV, VI.GetForceV(viPin));
  
  DumpDebug1ML("SEQ.Start bad parameter check");
  SEQ.Start("SEQ2");

  forceV[SITE_1] = 2.5;
  forceV[SITE_2] = 1.5;
  DumpDebug1ML("SEQ.BeginRecording duplicate sequence");
  SEQ.BeginRecording("SEQ1");
  VI.ForceV(viPin, forceV);
  SEQ.EndRecording();
  SEQ.Start("SEQ1");
  SEQ.Wait();
  CHECK_EQUAL(forceV, VI.GetForceV(viPin));

  SEQ.DeleteAll();
}

TEST(SeqDelete)
{
  DumpDebug0("Sequence Delete");
  PinML viPin   = "OviPin";      // channels 3 and 4 of OVI board
  
  FloatM forceV;
  forceV[SITE_1] = 1.0;
  forceV[SITE_2] = 2.0;
  
  
  DumpDebug1ML("SEQ.Delete");
  SEQ.BeginRecording("SEQ3");
  VI.ForceV(viPin, forceV);
  SEQ.EndRecording();
  
  SEQ.BeginRecording("SEQ4");
  VI.ForceV(viPin, forceV);
  SEQ.EndRecording();

  SEQ.DeleteAll();
  
  DumpDebug1ML("SEQ.Start with previously delected sequence");
  SEQ.Start("SEQ4");
  SEQ.Start("SEQ3");

}

TEST(SeqTimeout)
{
  DumpDebug0("Sequence Timeout");
  PinML viPin   = "OviPin";      // channels 3 and 4 of OVI board
  PinM  trigPin = "TrigInPins";
  
  FloatM forceV;
  forceV[SITE_1] = 1.0;
  forceV[SITE_2] = 2.0;
  
  FloatS time = 5.0;
  FloatS getTime;

  // default value is supposed to be 120s per syntax document
  getTime = SEQ.GetTimeout();
  CHECK_CLOSE(FloatS(120.0), getTime, 1e-6);

  SEQ.SetTimeout(time);
  getTime = SEQ.GetTimeout();
  CHECK(getTime == time);

  DumpDebug1ML("SEQ.QueueDelay bad context check");  
  SEQ.QueueDelay("TestDelay", 1.0);

  SEQ.BeginRecording("SEQ3");
  DumpDebug1ML("SEQ.Wait bad context check");
  SEQ.Wait();
  SEQ.QueueDelay("TestDelay", 1.0);
  VI.ForceV(viPin, forceV);
  SEQ.Wait("TestDelay");
  SEQ.Wait(1.0);
  SEQ.EndRecording();

  DumpDebug1ML("SEQ.Wait bad context check");
  SEQ.Wait("TestDelay");
  DumpDebug1ML("SEQ.Wait bad context check");
  SEQ.Wait(1.0);

  SEQ.SetTimeout(0.999);
  SEQ.BeginRecording("SEQ_WAIT_TEST1");
    SEQ.Wait(0.999);                   // should not cause faults
    SEQ.QueueDelay("myDelay", 0.999);  // should not cause faults
    SEQ.Wait("myDelay");                 
    VI.ForceV(viPin, forceV);
    SEQ.WaitForTrigger(trigPin);
  SEQ.EndRecording();
  
  // invalid waits 
  SEQ.SetTimeout(1.001);
  SEQ.BeginRecording("SEQ_WAIT_TEST2");
    SEQ.Wait(1.010);                   // wait  is greater than 1.0 sec and should cause a fault 
    SEQ.QueueDelay("myDelay", 1.001);  // delay is greater than 1.0 sec and should cause a fault 
    SEQ.Wait("myDelay");                 
    VI.ForceV(viPin, forceV);
    SEQ.WaitForTrigger(trigPin);       // wait  is greater than 1.0 sec and should cause a fault
    SEQ.SetTimeout(1.001);			   // timeout in a sequence not allowed and should cause a fault
  SEQ.EndRecording();

  SEQ.DeleteAll();
}

TEST(SeqGetLastEvent)
{
    // OK in sim and tester
    DumpDebug0("SeqGetLastEvent");

    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    UTL_DRIVER_EVENT last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // Set last event to a known value

    SEQ.BeginRecording("SeqLastEventTest1");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqLastEventTest1");

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // It shouldn't change until we wait for the sequence to finish or we stop it.

    BoolS timedOut = SEQ.Wait();
    CHECK(timedOut == false);

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change after waiting for it and it does not timeout

    SEQ.DeleteAll();

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // Set last event to a known value

    SEQ.BeginRecording("SeqLastEventTest2");
    SEQ.Wait(0.001);
    SEQ.EndRecording();
    SEQ.Start("SeqLastEventTest2");

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_EVENT_PROGRAM_START, last_event); // It shouldn't change until we wait for the sequence to finish or we stop it.

    SEQ.Stop();

    last_event = dvrMgr->GetLastEvent();
    CHECK_EQUAL(UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED, last_event); // It will change unconditionally after SEQ.Stop

    SEQ.DeleteAll();

    dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_END_OF_TEST);
}

TEST(ReadSocketAdapterInfo)
{
  DumpDebug0("SYS.ReadSocketAdapterInfo");

  CHECK_EQUAL("EX", SYS.GetTestHeadType());

  BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
  printf("DUTBoardInfo(DUT_BOARD_MAIN)\n");
  printf("  Prefix    : "); info.Prefix.Print();
  printf("  Part No   : "); info.PartNumber.Print();
  printf("  Variation : "); info.Variation.Print();
  printf("  Revision  : "); info.Revision.Print();
  printf("  Serial No : "); info.SerialNumber.Print();
  printf("  Data      : "); info.Date.Print();

  CHECK_EQUAL(0, info.Prefix);
  CHECK_EQUAL(0, info.PartNumber);
  CHECK_EQUAL(0, info.Variation);
  CHECK_EQUAL("", info.Revision);
  CHECK_EQUAL("", info.SerialNumber);

  info = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
  printf("DUTBoardInfo(DUT_BOARD_AUX1)\n");
  printf("  Prefix    : "); info.Prefix.Print();
  printf("  Part No   : "); info.PartNumber.Print();
  printf("  Variation : "); info.Variation.Print();
  printf("  Revision  : "); info.Revision.Print();
  printf("  Serial No : "); info.SerialNumber.Print();
  printf("  Data      : "); info.Date.Print();

  CHECK_EQUAL(0, info.Prefix);
  CHECK_EQUAL(0, info.PartNumber);
  CHECK_EQUAL(0, info.Variation);
  CHECK_EQUAL("", info.Revision);
  CHECK_EQUAL("", info.SerialNumber);

  // DUT_BOARD_AUX2 to DUT_BOARD_AUX7 are not valid for X-series
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX2);
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX3);
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX4);
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX5);
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX6);
  SYS.ReadDUTBoardInfo(DUT_BOARD_AUX7);
}

TEST(DMMProperties)
{
    DumpDebug0("DMMProperties");
    
    PinM dmmPin = "dmmPins";
    //    Testing:
    //        DMM.GetMeasureMode()
    //        DMM.SetMeasureMode()
    
    CHECK_EQUAL(DMM_DISCONNECTED, DMM.GetMeasureMode(dmmPin));
    
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);
    CHECK_EQUAL(DMM_MODE_MEASURE_V, DMM.GetMeasureMode(dmmPin));
    
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_I);
    CHECK_EQUAL(DMM_MODE_MEASURE_I, DMM.GetMeasureMode(dmmPin));
    
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_R2W);
    CHECK_EQUAL(DMM_MODE_MEASURE_R2W, DMM.GetMeasureMode(dmmPin));
    
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_R4W);
    CHECK_EQUAL(DMM_MODE_MEASURE_R4W, DMM.GetMeasureMode(dmmPin));
    
    
    //    Testing:
    //        DMM.SetMeasureSamples()
    //        DMM.GetMeasureSamples()
    DMM.SetMeasureSamples(dmmPin, 10);
    CHECK_EQUAL(10, DMM.GetMeasureSamples(dmmPin));

    DMM.SetMeasureSamples(dmmPin, 5);
    CHECK_EQUAL(5, DMM.GetMeasureSamples(dmmPin));

    //    Testing:
    //        DMM.Measure()            --- sets resolution and range
    //        DMM.GetMeasureRange()
    //        DMM.GetMeasureResolution()
    
    FloatM result;
    
    FloatM sim(2.0);
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dmmPin, 5);
    DMM.Measure(dmmPin, FloatS(1.0), FloatS(0.001), result, sim);
    CHECK_CLOSE( FloatM(1.0),    DMM.GetMeasureRange(dmmPin, FloatS(1.0)),      1e-6 );
    CHECK_CLOSE( 0.001,  DMM.GetMeasureResolution(dmmPin), 1e-6 );
    CHECK_CLOSE( result, sim,                              1e-6 );
    
    sim  = FloatM(0.05);
    DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dmmPin, 1);
    DMM.Measure(dmmPin, FloatS(0.1), FloatS(1e-5), result, sim);
    CHECK_CLOSE( 0.1,    DMM.GetMeasureRange(dmmPin, FloatS(0.1)),      1e-6 );
    CHECK_CLOSE( 1e-5,   DMM.GetMeasureResolution(dmmPin), 1e-6 );
    CHECK_CLOSE( result, sim,                              1e-6 );

    //    Testing:
    //        DMM.MeasurePower()
    //        DMM.GetMeasureFrequency()
    //        DMM.GetMeasureLevel()

    sim = -100;
    DMM.SetMeasureSamples (dmmPin, 5);
    //DMM.MeasurePower      (dmmPin, FloatS(10e6), FloatS(-50), result, sim);

    //CHECK_CLOSE( FloatM(10e6), DMM.GetPowerFrequency(dmmPin),   10e6*0.02 );
    //CHECK_CLOSE( -50.0,        DMM.GetPowerLevel(dmmPin),       -50*0.02 );
    //CHECK_CLOSE( result, sim, 1e-6 );


}

TEST(DUTBUS_IO)
{
    DumpDebug0("DUT Bus IO");
    PinM ioPin("XIOPin");
    PinML ioPinML(ioPin);

    UnsignedS   address;
    UnsignedM   data;
    UnsignedM   simData;
    UnsignedM1D invalidData(ioPinML.GetNumPins(), 10);
    UnsignedM1D invalidSimData(ioPinML.GetNumPins(), 10);

    Sites        savedSites = ActiveSites;

    for (SiteIter siter = savedSites.Begin(); !siter.End(); ++siter)
    {
        RunTime.SetActiveSites(*siter);

	DumpDebug1ML("SYS.ConfigDUTBus Not supported");
	//	SYSTEM_CONFIG_BUS_SETUP_STRUCT configInfo(FloatS(10e6), UnsignedS(1), UnsignedS(4));
	SYSBusConfigInfoStruct configInfo;
	SYS.ConfigDUTBus(ioPin, configInfo);
	
	DumpDebug1ML("SYS.WriteDUTBus invalid address");
	address = 16;
	data    = 0xFF;
	SYS.WriteDUTBus(ioPin, address, data);
	
	DumpDebug1ML("SYS.WriteDUTBus invalid task/data");
	address = 0;
	invalidData = UnsignedM1D(0xFF);
	SYS.WriteDUTBus(ioPin, address, invalidData);
	
	DumpDebug1ML("SYS.WriteDUTBus");
	address = 1;
	data    = 0xFF;
	SYS.WriteDUTBus(ioPin, address, data);
	
	DumpDebug1ML("SYS.ReadDUTBus invalid address");
	address = 16;
	simData = 0x08;
	SYS.ReadDUTBus(ioPin, address, data, simData);
	
	DumpDebug1ML("SYS.ReadDUTBus invalid task/data");
	address = 2;
	invalidSimData = 0x08;
	SYS.ReadDUTBus(ioPin, address, 1, invalidData, invalidSimData);
	
	DumpDebug1ML("SYS.ReadDUTBus");
	address = 3;
	simData = 0x10;
	SYS.ReadDUTBus(ioPin, address, data, simData);
	CHECK(data == simData);
    }
    
    RunTime.SetActiveSites(savedSites);
}


TEST(PINLESS_DUTBUS_IO)
{
  DumpDebug0("Pinless DUT Bus IO");
  
  UnsignedS   address;
  UnsignedS   busInstance;
  UnsignedS   data;
  UnsignedS   simData;
  UnsignedM1D invalidData;
  UnsignedM1D invalidSimData;
  
	DumpDebug1ML("SYS.WriteDUTBus invalid bus instance (pinless)");
	address = 1;
	data    = 0xFF;
	busInstance = 4;
	SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, data);

	DumpDebug1ML("SYS.WriteDUTBus invalid bus type (pinless)");
	address = 1;
	data    = 0xFF;
	busInstance = 4;
	SYS.WriteDUTBus(SYS_BUS_I2C, busInstance, address, data);
	
	DumpDebug1ML("SYS.WriteDUTBus invalid address (pinless)");
	address = 16;
	data    = 0xFF;
	busInstance = 0;
	SYS.WriteDUTBus(SYS_BUS_PARALLEL, busInstance, address, data);


	DumpDebug1ML("SYS.ReadDUTBus invalid bus instance (pinless)");
	address = 1;
	data    = 0xFF;
	busInstance = 4;
	SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, data, simData);

	DumpDebug1ML("SYS.ReadDUTBus invalid bus type (pinless)");
	address = 1;
	data    = 0xFF;
	busInstance = 4;
	SYS.ReadDUTBus(SYS_BUS_I2C, busInstance, address, data, simData);
	
	DumpDebug1ML("SYS.ReadDUTBus invalid address (pinless)");
	address = 16;
	data    = 0xFF;
	busInstance = 0;
	SYS.ReadDUTBus(SYS_BUS_PARALLEL, busInstance, address, data, simData);

}

TEST(Inventory)
{
  DumpDebug0("Inventory");

  {
    //--------------------------------------------------------------------------
    // Test static StringS1D  GetHardwareType (const IntS &Slot, BoolS &SlotValid)

    //--------------------------------------------------------------------------
    // Test slots with instruments common to all of the unison_config files
    struct TestHardwareType
    {
      int slot;
      std::vector<std::string> hwTypes;
    };

    std::vector<TestHardwareType> testHardwareTypes = 
    {
      {   0, { "SYSTEM", "SYSTRIGIN", "SYSTRIGOUT" } },
      {   1, { "ABUS", "SSBASYNC", "XIO" } },
      {   2, { "OVICBIT", "OVI" } },
      {   9, { "AWGHSB_BASELINE_2", "AWGHSBCLK" } },
      {  11, { "DIGHSB_BASELINE_3", "DIGHSBCLK" } },
      {  14, { "FX1" } },
      {  17, { "FXTMU" } },
      { 192, { "RFE_GEN_SGMA_6G" } },
      { 193, { "RFE_GEN_SGMA_6G" } },
      { 194, { "RFE_GEN_SGMA_6G" } },
      { 195, { "RFE_GEN_SGMA_6G" } },
      { 196, { "RFE_GEN_SGMA_12G" } },
      { 228, { "RF32_BRICK" } },
      { 229, { "RF32_BRICK" } },
    };

    for(auto testHardwareType : testHardwareTypes) 
    {
      BoolS slotValid;
      StringS1D getHardwareTypes = SYS.GetHardwareType( testHardwareType.slot,  slotValid );
      CHECK_EQUAL(true, slotValid);
      CHECK_EQUAL(testHardwareType.hwTypes.size(), getHardwareTypes.GetSize());
      for ( int idx = 0; idx < getHardwareTypes.GetSize(); idx++ )
      {
        CHECK_EQUAL(testHardwareType.hwTypes[idx].c_str(), getHardwareTypes[idx]);
      }
    }

    //--------------------------------------------------------------------------
    // Test an empty slot
    int emptySlot(8);
    BoolS slotValid;
    StringS1D getHardwareTypes = SYS.GetHardwareType( emptySlot, slotValid);
    CHECK_EQUAL(false, slotValid);
    CHECK_EQUAL(0, getHardwareTypes.GetSize());
  }

  DumpDebug1ML("DUTBoardPowered");
  CHECK_EQUAL(false, SYS.DUTBoardPowered());

  DumpDebug1ML("DUTBoardPresent");
  SYS.DUTBoardPresent(); //on X-series, SYS.DUTBoardPresent() always returns true on a simulator. DiamondX returns false

  DumpDebug0("GetIMAModuleNumber");
  CHECK_EQUAL(0, SYS.GetIMAModuleNumber()); //Unsupported for X Series, should give error? Returns 0 right now

  DumpDebug0("GetNumberOfIMAModules");
  CHECK_EQUAL(0, SYS.GetNumberOfIMAModules()); //Also unsupported for X Series

  DumpDebug0("GetProgramFileName");
  SYS.GetProgramFileName();

  DumpDebug1ML("GetProgramPath");
  SYS.GetProgramPath();

  DumpDebug1ML("GetSoftwareBin");
  CHECK_EQUAL(-1, SYS.GetSoftwareBin()); //Test will fail of any of the sites are not equal to -1

  DumpDebug0("GetTesterName");
  CHECK_EQUAL(getenv("LTX_TESTER"), SYS.GetTesterName());

  DumpDebug0("GetTesterOS");
  CHECK_RANGE("U1.0", "U9912.P9", SYS.GetTesterOS());
  CHECK_RANGE("U1.0", "U7.0", SYS.GetTesterOS());

  DumpDebug0("IMAHost"); //not supported
  CHECK_EQUAL(false, SYS.IMAHost());

  DumpDebug0("ModuleIMAMode"); //not supported
  CHECK_EQUAL(false, SYS.ModuleIMAMode());

  DumpDebug0("TesterBoardInfo");
  struct BoardInfo {
    BoardInfo(int Slot, 
              UnsignedS Prefix, UnsignedS PartNumber, UnsignedS Variation, 
              StringS Revision, StringS SerialNumber, StringS Date, StringS PartName)
    {
      slot = Slot;
      biStruct.Prefix = Prefix;
      biStruct.PartNumber = PartNumber;
      biStruct.Variation = Variation;
      biStruct.Revision = Revision;
      biStruct.SerialNumber = SerialNumber;
      biStruct.Date = Date;
      biStruct.PartName = PartName;
    }
    int slot;
    BoardInfoStruct biStruct;

    void Display()
    {
      std::cout << "Slot: " << slot << std::endl;
      std::cout << "Prefix: " << biStruct.Prefix << std::endl;
      std::cout << "Part Number: " << biStruct.PartNumber << std::endl;
      std::cout << "Variation: " << biStruct.Variation << std::endl;
      std::cout << "Revision: " << biStruct.Revision << std::endl;
      std::cout << "SerialNumber: " << biStruct.SerialNumber << std::endl;
      std::cout << "Date: " << biStruct.Date << std::endl;
      std::cout << "PartName: " << biStruct.PartName << std::endl << std::endl;
    }
  };

  std::vector<BoardInfo> boardInfos = 
  {
  // Slot Prefix PartNumber Variation Revision SerialNumber Date  PartName
    {  0, 956,   249,       1,        "",      "0",         "",   "EX_BACKPLANE" },
    {  2, 974,   122,       0,        "09",    "12345",     "",   "OCTAL_VI" },
    {  9, 974,   1005,      2,        "00",    "0",         "",   "AWGHSB"},
    { 11, 974,   1004,      3,        "05",    "0",         "",   "DIGHSB"},
    { 14, 974,   1008,      0,        "AA",    "0",         "",   "TH_PECFX"},
    { 17, 974,   500,       0,        "AA",    "0",         "",   "TH_TMBDFX_TMU_REFCLK"},
    {192, 118,   8259,      0,        "AA",    "7654",      "",   "RFE_GEN_SGMA_6G"},
    {214, 874,   5193,      0,        "",      "0",         "",   "HP3458A"},
    {228, 979,   1259,      0,        "AA",    "0",         "",   "RF32_BRICK"}
  };

  for(auto bi : boardInfos) {
    if (isDebug()) {
      bi.Display();
    }
    BoolS slotValid(false);
    BoardInfoStruct readInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, bi.slot, slotValid); //call the API with each slot number
    CHECK_EQUAL(bi.biStruct.Prefix, readInfo.Prefix);
    CHECK_EQUAL(bi.biStruct.PartNumber, readInfo.PartNumber);
    CHECK_EQUAL(bi.biStruct.Variation, readInfo.Variation);
    CHECK_EQUAL(bi.biStruct.Revision, readInfo.Revision);
    CHECK_EQUAL(bi.biStruct.SerialNumber, readInfo.SerialNumber);
    CHECK_EQUAL(bi.biStruct.Date, readInfo.Date);
    CHECK_EQUAL(bi.biStruct.PartName, readInfo.PartName);
  }

  DumpDebug0("TesterSimulated");
  CHECK_EQUAL(true, SYS.TesterSimulated());

  DumpDebug0("TestHeadPowered");
  CHECK_EQUAL(false, SYS.TestHeadPowered());
 
  DumpDebug0("WriteDUTBoardInfo");

  std::vector<DUTBoardIDPromS> IDProms = {
    DUT_BOARD_MAIN, DUT_BOARD_AUX1, // these are supported on X-series 
  };
  UnsignedS AddressS(9);
  //UnsignedS CountS(4); TODO 
  UnsignedS DataS;
  UnsignedS1D DataS1D;
  for (auto IDProm : IDProms) {
    SYS.WriteDUTBoardInfo(IDProm, AddressS, DataS); // In simulation, this API has no effect
    SYS.WriteDUTBoardInfo(IDProm, AddressS, DataS1D); // In simulation, this API has no effect
    //SYS.WriteDUTBoardInfo(IDProm, AddressS, CountS, DataS1D); // Not implemented
  }
}
