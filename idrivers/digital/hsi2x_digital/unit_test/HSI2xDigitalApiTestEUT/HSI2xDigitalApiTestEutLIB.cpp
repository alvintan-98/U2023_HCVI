//-----------------------------------------------------------------------------
// digital HSI2xEutLIB.cpp
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
  #include <RunTimeData.hxx>
#endif


#include "UnisonDriver.h"
#include "hsi2x_digital_driver.h"
#include <unit_test/LtxUtso.h>
#include "dev/UTLDigitalSupport.h"
#include <limits>


using namespace std;

TEST(Defaults)
{
  //This is needed to initialize the Driver. This is needed for the .ut test.
  UTL_DRIVER_MANAGER::GetDriverManager()->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);

    // run both on simulator and tester
    cout << "Running Defaults Test..." << endl;
    PinML pins("AllSerdesPins");

    CHECK(pins.Valid());

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(pins));
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
    CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
}

TEST(Initialize)
{
    PinML pins("AllSerdesPins");
    cout << "--Running Initialize Test..." << endl;

    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(pins));

    DIGITAL.Initialize(pins);

    // Pin Modes
    CHECK_EQUAL(DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(pins));
    CHECK_EQUAL(DIGITAL_LD_MODE_OFF, DIGITAL.GetLoadMode(pins));
    CHECK_EQUAL(DIGITAL_CMP_MODE_MASK, DIGITAL.GetCompareMode(pins));
}

// Test APIs which are not supported and not issuing an error (bypass)
TEST(NoOp)
{ 

    PinML AllGXPins("AllGXPins");
    PinML AllSerdesPins("AllSerdesPins");
    
    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1", "SyncTable1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
        return; 

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL Synchronization of Instruments

    PinM MyTriggerPin("D2P");   

    SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

    DIGITAL.ConnectSyncRefs(StringS("Th1"));

    DIGITAL.GetSyncRefs (StringS("Th1"));
    DIGITAL.GetSyncRefPinInfo(StringS("Th1"));

    DIGITAL.DisconnectSyncRef("MySyncRef");

    DIGITAL.ConnectSyncRefs(StringS("Th1"));
    DIGITAL.DisconnectSyncRefs(); 

    DIGITAL.ConnectSyncRefs("Pat1");
    DIGITAL.DisconnectSyncRefs();

    SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT);
    DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT); 

}

////////////////////////////////////////////////////////////////////////////////
// Negative test

TEST(UnsupportedApi)
{

    PinM TxPin("D1P");
    PinML AllSerdesPins("AllSerdesPins");
    PinML AllGXPins("AllGXPins");


    // Testing by real executing ReadCompareState: simState = UTL_VOID
    // When simState has some sim value, the ReadCompareState function is not executed
    // and cmpState = simState in property manager
    DigitalCmpStateM1D simState = UTL_VOID;
    DigitalCmpStateM1D cmpState;

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1", "SyncTable1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 

    ////////////////////////////////////////////////////////////////////////////
    //DIGITAL Connections

    DIGITAL.Connect(TxPin, DIGITAL_DCL_TO_DUT);  
    DIGITAL.Connect(TxPin, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.Connect(TxPin, DIGITAL_CAN_DCL_TO_DUT);

    DIGITAL.Disconnect(TxPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.Disconnect(TxPin, DIGITAL_ALL_PATHS);
    DIGITAL.Disconnect(TxPin, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.Disconnect(TxPin, DIGITAL_CAN_DCL_TO_DUT);

    DIGITAL.GetConnectState(TxPin, DIGITAL_DCL_TO_DUT);
    DIGITAL.GetConnectState(TxPin, DIGITAL_ABUS_TO_DUT);
    DIGITAL.GetConnectState(TxPin, DIGITAL_LIN_DCL_TO_DUT);
    DIGITAL.GetConnectState(TxPin, DIGITAL_CAN_DCL_TO_DUT);

    ////////////////////////////////////////////////////////////////////////////
    //DIGITAL Levels

    DIGITAL.SetVih(TxPin, 1.4_V);
    DIGITAL.SetVil(TxPin, -2.4_V);
    DIGITAL.SetVihVil(TxPin, 1.4, -2.4);

    DIGITAL.GetVih(TxPin);
    DIGITAL.GetVil(TxPin);

    DIGITAL.SetVoh(TxPin, 1.4_V); 
    DIGITAL.SetVoh(TxPin, 1.4_V, 1.0_V);
    DIGITAL.SetVol(TxPin, -2.4_V);
    DIGITAL.SetVol(TxPin, 1.4_V, 1.0_V);
    DIGITAL.SetVohVol(TxPin, 1.4_V, -2.4_V);

    DIGITAL.GetVoh(TxPin);
    DIGITAL.GetVol(TxPin);

    DIGITAL.SetIoh(TxPin, 2_mA); 
    DIGITAL.SetIoh (TxPin, 2_mA, 1_mA);   
    DIGITAL.SetIol(TxPin, -2_mA);
    DIGITAL.SetIol(TxPin, 2_mA, 1_mA);

    DIGITAL.SetVref(TxPin, 0_V);
    DIGITAL.SetRlv (TxPin, 820);

    DIGITAL.SetIohIol(TxPin, 2_mA, -2_mA, 0_V);

    DIGITAL.GetIoh(TxPin);
    DIGITAL.GetIohRange(TxPin);
    DIGITAL.GetIol(TxPin);
    DIGITAL.GetIolRange(TxPin);

    DIGITAL.GetVref(TxPin);
    DIGITAL.GetVref(AllSerdesPins);

    DIGITAL.SetVch(TxPin, 2.5_V);
    DIGITAL.SetVcl(TxPin, 2.5_V);
    DIGITAL.SetVchVcl(TxPin, 3_V, 0_V);

    DIGITAL.GetVch(TxPin);
    DIGITAL.GetVcl(TxPin);

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL Modes

    DIGITAL.SetInstrumentMode(TxPin, "HSI2X:PWRMODE:HIVOLTAGE");
    DIGITAL.GetInstrumentMode(TxPin, "HSI2X:PWRMODE");

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL States

    DIGITAL.SetDriveState(TxPin, DIGITAL_DRV_STATE_OFF);
    DIGITAL.GetDriveState(TxPin);

    DIGITAL.ReadCompareState(TxPin, cmpState, simState);
    DIGITAL.TestCompareState(TxPin, DIGITAL_CMP_STATE_LOW, TM_PASS); 

/*
    DigitalDrvStateM1D MyDrvState(DIGITAL_DRV_STATE_LOW);
    DigitalCmpStateM1D ExpectedCmpState(DIGITAL_CMP_STATE_LOW);
    TMResultM ExpectedResult = TM_PASS;
    FloatM1D delay(AllSerdesPins.GetNumPins(), 3ms);
    DIGITAL.TestCompareStateSequential (AllSerdesPins, MyDrvState, ExpectedCmpState, delay, TM_PASS); */ //TODO

    ////////////////////////////////////////////////////////////////////////////
    // SERDES.SetDriveOffset
    SERDES.SetDriveOffset(AllSerdesPins, 10_ns);



    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL Flags

    BoolM flags = true;

    SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

    DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);
    DIGITAL.SetFlag(DIGITAL_FLAG_F1, flags);
    DIGITAL.SetFlag(DIGITAL_FLAG_F2, flags);
    DIGITAL.SetFlag(DIGITAL_FLAG_F3, flags);

    BoolM1D pinFailFlags;
    DIGITAL.ReadFlag(TxPin, DIGITAL_FLAG_USEQ_F1, pinFailFlags, UTL_VOID);
    DIGITAL.ReadFlag(TxPin, DIGITAL_FLAG_USEQ_F2, pinFailFlags, UTL_VOID);
    DIGITAL.ReadFlag(TxPin, DIGITAL_FLAG_USEQ_F3, pinFailFlags, UTL_VOID); 

    BoolM failFlag;
    DIGITAL.ReadFlag(DIGITAL_FLAG_CPU, failFlag, UTL_VOID);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F1, failFlag, UTL_VOID);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F2, failFlag, UTL_VOID);
    DIGITAL.ReadFlag(DIGITAL_FLAG_F3, failFlag, UTL_VOID);


    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL Fail Log 

    DigitalPackedFailsStruct failInfo;

    failInfo = DIGITAL.CaptureFailCycles(AllSerdesPins, "Pat1", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    CHECK(failInfo.CycleCount == 0);

    failInfo = DIGITAL.CaptureAllCycles(AllSerdesPins, "Pat1", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    CHECK(failInfo.CycleCount == 100);

    DigitalPackedFailsStructArray domainFailInfo;

    domainFailInfo = DIGITAL.CaptureDomainFailCycles(AllSerdesPins, "Pat1", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    CHECK(domainFailInfo.CycleCount.GetSize() == 1);
    CHECK_EQUAL(domainFailInfo.CycleCount[0], 0);

    domainFailInfo = DIGITAL.CaptureAllDomainCycles(AllSerdesPins, "Pat1", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100);
    CHECK_EQUAL(domainFailInfo.CycleCount.GetSize(), 1);
    CHECK_EQUAL(domainFailInfo.CycleCount[0], 100);

    domainFailInfo =DIGITAL.CaptureAllDomainCycles(AllGXPins, "Pat1", 1, DIGITAL_PACK_BY_CYCLE, 10366, 100); // should not throw an error
    CHECK_EQUAL(domainFailInfo.CycleCount.GetSize(), 1);
    CHECK_EQUAL(domainFailInfo.CycleCount[0], 25);

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL DSP Send 

    {
        
        SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
        DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

        StringS sendName("SendRef1");
        PinML sendPins("SendPins");
        int MaxWords = 16;

        DIGITAL.DefineParallelSend(sendPins, sendName, UnsignedS(MaxWords));  

        SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT); 
        DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT); 
    }

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL DSP Capture 
    
    {

        StringS captureName("CapRef1");
        PinML capturePins("CapturePins");
        int MaxWords = 16;

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures();

        DIGITAL.DefineParallelCapture(capturePins, captureName, UnsignedS(MaxWords)); 

        DIGITAL.ClearAllSends();
        DIGITAL.ClearAllCaptures(); 
    } 

    ////////////////////////////////////////////////////////////////////////////
    // DIGITAL Synchronization of Instruments

    {
        PinM MyTriggerPin("D2P");
        PinM MyClockPin("D3P");

        SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
        DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

        DIGITAL.ConnectSyncRefTrigger("MySyncRef", MyTriggerPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
        DIGITAL.ConnectSyncRefClock ("MySyncRef", MyClockPin, DIGITAL_CMP_VOH, EDGE_RISING);

        DIGITAL.ConnectSyncRefTrigger("MySyncRef", MyTriggerPin, DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_LATCH); 

        DIGITAL.ClearSyncRefTriggerLatch("MySyncRef");

        DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, "MySyncRef");
        DIGITAL.GetFlagSyncRef (DIGITAL_FLAG_GF);
        DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);

        SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT); 
        DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT); 
    }

} 

TEST(PinModes)
{

    PinM TxPin("D1P");
    PinML AllSerdesPins("AllSerdesPins");
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(TxPin));
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_MODE_LOW, DIGITAL.GetDriveMode(TxPin));
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_PATTERN);
    CHECK_EQUAL(DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(TxPin));
    
    DigitalDrvModeM1D drvMode(AllSerdesPins.GetNumPins(), DIGITAL_DRV_MODE_PATTERN);   
    drvMode[SITE_1] = DIGITAL_DRV_MODE_LOW;
    drvMode[SITE_2] = DIGITAL_DRV_MODE_HIGH;
    DIGITAL.SetDriveMode(AllSerdesPins, drvMode);
    CHECK_EQUAL(drvMode, DIGITAL.GetDriveMode(AllSerdesPins));
    
    // Interaction between Serdes and Digital
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_HIGH);
    CHECK_EQUAL(SERDES_DRV_MODE_HIGH, SERDES.GetDriveMode(TxPin));
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_LOW);
    CHECK_EQUAL(SERDES_DRV_MODE_LOW, SERDES.GetDriveMode(TxPin));
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_PATTERN);
    CHECK_EQUAL(SERDES_DRV_MODE_PAT, SERDES.GetDriveMode(TxPin));
    
    DIGITAL.SetDriveMode(TxPin, DIGITAL_DRV_MODE_ON);
    CHECK_EQUAL(SERDES_DRV_MODE_PAT, SERDES.GetDriveMode(TxPin));
    
    SERDES.SetDriveMode(TxPin, SERDES_DRV_MODE_HIGH);
    CHECK_EQUAL(DIGITAL_DRV_MODE_HIGH, DIGITAL.GetDriveMode(TxPin));
    
    SERDES.SetDriveMode(TxPin, SERDES_DRV_MODE_LOW);
    CHECK_EQUAL(DIGITAL_DRV_MODE_LOW, DIGITAL.GetDriveMode(TxPin));
    
    SERDES.SetDriveMode(TxPin, SERDES_DRV_MODE_LOOPBACK);
    CHECK_EQUAL(DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(TxPin));
    
    SERDES.SetDriveMode(TxPin, SERDES_DRV_MODE_PAT);
    CHECK_EQUAL(DIGITAL_DRV_MODE_ON, DIGITAL.GetDriveMode(TxPin));
    
    //To do - Set Pin modes panel and Read back with Digital API with group of pin set to different settings
}

TEST(GDTSequenceName)
{
    UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    static UTL_PROPERTY_MANAGER *serdesPM = driverMgr -> GetPropertyManager ("serdes");

    PinML AllGXPins("AllGXPins");
    PinML AllSerdesPins("AllSerdesPins");

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup1", "SyncTable1");
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return; 

    SERDES.Connect(AllSerdesPins, SERDES_DCL_TO_DUT); // Connect the pins before test
    DIGITAL.Connect(AllGXPins, DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("Pat1");

    BoolM1D coupling;
    BoolM1D vcom;
    BoolM1D ppmu;
    StringM1D sequence;
    UTL_SERDES_PIN_STATUS_STRUCT PinStatus (AllSerdesPins, coupling, vcom, ppmu, sequence);
    // Get the Pin Status
    serdesPM -> ReadProperty (UTL_SERDES_PR_RD_PIN_STATUS, AllSerdesPins, PinStatus); 

    CHECK_EQUAL("DIGSetup1.Pat1", PinStatus.SequenceExecuted);

    SERDES.Disconnect(AllSerdesPins, SERDES_DCL_TO_DUT); 
    DIGITAL.Disconnect(AllGXPins, DIGITAL_DCL_TO_DUT); 
}

TEST(HSIConflictingUsage)
{

    UnitTestSetupObjects setupObjects("TestGroup_Digital", "ACMask", "DCMask", "BasicLevels", "DIGSetup_ConflictingUsage", "SyncTable1");
    
}
