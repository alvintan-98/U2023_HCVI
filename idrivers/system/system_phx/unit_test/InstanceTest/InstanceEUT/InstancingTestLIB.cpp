////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009-2014
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Description:
//      Software unit test for testing DiamondX Instancing operations.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <stdio.h>

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>
#include <PinType.hxx>
#include "UTL_ModelInterface.h"
#include "/vobs/ima/system/src/SubflowSync/rt/SubflowSyncPublisherImpl.h"

using namespace UTL;

#undef PinML

#define ENABLE_TestSystemInstancingAPIs        (1)
#define ENABLE_TestInstancingContext_AnalogBus (1)
#define ENABLE_TestInstancingContext_DUTBus    (1)
#define ENABLE_TestInstancingContext_SDUPower  (1)
#define ENABLE_TestInstancingContext_DMM       (1)
#define ENABLE_TestInstancingContext_GPIB      (1)
#define ENABLE_InstancingTestSync              (0)
#define ENABLE_InstanceFailLinesTest           (1)
#define SingleExecSupport                      (0)  // Single Exec Support using the Begin/EndSingleExecution functionality is not yet available in EUT

//------------------------------------------------------------------------------

std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

//------------------------------------------------------------------------------

class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string functionName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mFunctionName = functionName;
        cout <<"================================================================"<< std::endl;
        cout <<mFileName << ":" << mLineNo << " begin " << mFunctionName << std::endl;
    }

    ~EntryExitMessage() {
        cout <<mFileName << ":" << mLineNo << " end   " << mFunctionName << std::endl;
    }
private:
    string mFileName;
    uint32_t mLineNo;
    string mFunctionName;
};

#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)



// ----------------------------------------------------------------------------------------
// -- Test for positive basic system Instancing APIs.
// ----------------------------------------------------------------------------------------
#if ENABLE_TestSystemInstancingAPIs
TEST(TestSystemInstancingAPIs)
{
    IntS numOfInstances = SYS.GetNumberOfInstances();
    CHECK_EQUAL (0, numOfInstances);
    IntS instNumber = SYS.GetInstanceNumber();
    CHECK_EQUAL (-1, instNumber);
}
#endif 



// ----------------------------------------------------------------------------------------
// -- Test for positive / negative Instancing context for DUT Bus
// ----------------------------------------------------------------------------------------
#if ENABLE_TestInstancingContext_AnalogBus
TEST(TestInstancingContext_AnalogBus)
{
    PrintEntryExitMessage();
    CHECK(tr_sp != NULL);
    // tell the system we are running in instancing mode
    tr_sp->instanceCount = 1;
    tr_sp->instanceIndex = 0;
    tr_sp->instanceExecution = true;
    stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetConnected(true); // pretend we are connected to MIUServer

    PinM  pinCal1 ("pinCal1");
    PinM  pinDmm1 ("pinDmm1");

    IntS numOfInstances = SYS.GetNumberOfInstances();
    CHECK_EQUAL (1, numOfInstances);
    IntS instNumber = SYS.GetInstanceNumber();
    CHECK_EQUAL (0, instNumber);

    //----------------------------------------------------------------------------------------
    // check for errors in SYS.Connect, SYS.Disconnect, SYS.DisconnectAll when running with instancing and
    // not in SingleExection or SerialExection
    //----------------------------------------------------------------------------------------
    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    ConnectStateM state = SYS.GetConnectState(pinCal1);
    SYS.Disconnect(pinCal1, pinDmm1);
    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    SYS.DisconnectAll();

#if SingleExecSupport
    //----------------------------------------------------------------------------------------
    // SYS.Connect, SYS.Disconnect, SYS.DisconnectAll, should not give error if in SingleExecution block
    //----------------------------------------------------------------------------------------

    UTL_INSTANCE::BeginSingleExecution(StringS("SingleExecutionBlock_SYSConnect"));

    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

    SYS.Disconnect(pinCal1, pinDmm1);
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));

    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

    SYS.DisconnectAll();
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));

    UTL_INSTANCE::EndSingleExecution(StringS("SingleExecutionBlock_SYSConnect"));
#endif


    //----------------------------------------------------------------------------------------
    // SYS.Connect, SYS.Disconnect, SYS.DisconnectAll, should not give error if in Serialization block
    //----------------------------------------------------------------------------------------

    UTL_INSTANCE::BeginSerialization(StringS("SerializationBlock_SYSConnect"));

    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

    SYS.Disconnect(pinCal1, pinDmm1);
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));

    SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
    CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

    SYS.DisconnectAll();
    CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));

    UTL_INSTANCE::EndSerialization(StringS("SerializationBlock_SYSConnect"));
    
    //----------------------------------------------------------------------------------------

    {
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::AnalogCalBus}));

        SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
        CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

        SYS.Disconnect(pinCal1, pinDmm1);
        CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));

        SYS.Connect(pinCal1, SYS_PATH_DUT, SYS_MODE_ABUS, pinDmm1, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
        CHECK_EQUAL(CONNECT_ON, SYS.GetConnectState(pinCal1));

        SYS.DisconnectAll();
        CHECK_EQUAL(CONNECT_OFF, SYS.GetConnectState(pinCal1));
        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::AnalogCalBus}));
    }
    
    //----------------------------------------------------------------------------------------
}
#endif


// ----------------------------------------------------------------------------------------
// -- Test for positive / negative Instancing context for DUT Bus
// ----------------------------------------------------------------------------------------
#if ENABLE_TestInstancingContext_DUTBus
TEST(TestInstancingContext_DUTBus)
{
    PinM i2cPin("pinI2C");
    // GPI2C
    UnsignedS addrS = 0;
    UnsignedS writeDataS, readDataS;
    UnsignedM writeDataM, readDataM;
    UnsignedM expectedDataM;
    UnsignedS expectedDataS;

    SYSBusConfigInfoStruct configS;
    configS.ClockFrequency = 1 MHz;
    configS.SlaveID = 5;
    configS.AddressLength = 2;
    
    SYSBusExtendedConfigInfoStruct extendedConfigS;
    extendedConfigS.ClockFrequency = 1 MHz;
    extendedConfigS.SlaveID = 5;
    extendedConfigS.AddressLength = 2;
    extendedConfigS.SPIEnable = true;
    extendedConfigS.SPIMode = SYS_SPI_CPOL1_CPHA0;

    int dataCount(8);
    UnsignedS countS = dataCount;
    int IntDataArr1[] = {0x11, 0x22, 0x44, 0x53, 0x61, 0x76, 0x83, 0x99}; // 8 data elements (one slot)
    UnsignedM1D writeDataArrM1D(dataCount);
    UnsignedS1D writeDataArrS1D(dataCount);
    UnsignedS1D readDataArrS1D(dataCount);
    UnsignedS1D expectedDataArrS1D(dataCount);
    for (int idx=0; idx < dataCount; idx++){
        writeDataArrM1D[SITE_1][idx]    = IntDataArr1[idx];
        writeDataArrS1D[idx]            = IntDataArr1[idx];
        readDataArrS1D[idx]             = IntDataArr1[idx];
        expectedDataArrS1D[idx]         = IntDataArr1[idx];
    } 

    int numPins = 1;
    UnsignedM1D readDataArrM1D(numPins);
    readDataArrM1D[SITE_1][0] = 0;
    UnsignedM1D expectedDataArrM1D(numPins);
    expectedDataArrM1D[SITE_1][0] = 0;

    IntS imaMod(SYS.GetIMAModuleNumber());
    UnsignedS   busInstanceS((imaMod == 0) ? 0 : 32);



    //----------------------------------------------------------------------------------------
    // SYS.Config, SYS.WriteDUTBus, and SYS.ReadDUTBus should NOT trigger an error message. 
    // This is based on the Instancing rules and the use of Serialization Blocks.
    //----------------------------------------------------------------------------------------
    UTL_INSTANCE::BeginSerialization(StringS("SerializationBlock_DUTBus"));

    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, configS);
    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, extendedConfigS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataArrS1D);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, countS, readDataArrS1D, expectedDataArrS1D);
    
    SYS.ConfigDUTBus (i2cPin, configS);
    SYS.ConfigDUTBus (i2cPin, extendedConfigS);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataM);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataArrM1D);
    SYS.ReadDUTBus   (i2cPin, addrS, readDataM, expectedDataM);
    SYS.ReadDUTBus   (i2cPin, addrS, numPins, readDataArrM1D, expectedDataArrM1D);
    
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataS);
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataArrS1D);
    BoardInfoStruct info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, countS, readDataArrS1D, expectedDataArrS1D);

    UTL_INSTANCE::EndSerialization(StringS("SerializationBlock_DUTBus"));



    //----------------------------------------------------------------------------------------
    // SYS.Config, SYS.WriteDUTBus, and SYS.ReadDUTBus should trigger an error message. 
    // This is based on the Instancing rules and the lack of Instancing APIs while using
    // shared system resources
    //----------------------------------------------------------------------------------------
    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, configS);
    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, extendedConfigS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataArrS1D);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, countS, readDataArrS1D, expectedDataArrS1D);
    
    SYS.ConfigDUTBus (i2cPin, configS);
    SYS.ConfigDUTBus (i2cPin, extendedConfigS);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataM);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataArrM1D);
    SYS.ReadDUTBus   (i2cPin, addrS, readDataM, expectedDataM);
    SYS.ReadDUTBus   (i2cPin, addrS, numPins, readDataArrM1D, expectedDataArrM1D);
    
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataS);
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataArrS1D);
    info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, countS, readDataArrS1D, expectedDataArrS1D);


#if SingleExecSupport
    //----------------------------------------------------------------------------------------
    // SYS.Config, SYS.WriteDUTBus, and SYS.ReadDUTBus should NOT trigger an error message. 
    // This is based on the Instancing rules and the use of SingleExecution Block.
    //----------------------------------------------------------------------------------------
    UTL_INSTANCE::BeginSingleExecution(StringS("SingleExecutionBlock_SYSDUTBus"));

    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, configS);
    SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, extendedConfigS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataS);
    SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataArrS1D);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, countS, readDataArrS1D, expectedDataArrS1D);
    
    SYS.ConfigDUTBus (i2cPin, configS);
    SYS.ConfigDUTBus (i2cPin, extendedConfigS);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataM);
    SYS.WriteDUTBus  (i2cPin, addrS, writeDataArrM1D);
    SYS.ReadDUTBus   (i2cPin, addrS, readDataM, expectedDataM);
    SYS.ReadDUTBus   (i2cPin, addrS, numPins, readDataArrM1D, expectedDataArrM1D);
    
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataS);
    SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataArrS1D);
    info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, readDataS, expectedDataS);
    SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, countS, readDataArrS1D, expectedDataArrS1D);

    UTL_INSTANCE::EndSingleExecution(StringS("SingleExecutionBlock_SYSDUTBus"));
#endif 


    // Checking for Ownership locks
    {
        //----------------------------------------------------------------------------------------
        // SYS.Config, SYS.WriteDUTBus, and SYS.ReadDUTBus should NOT trigger an error message. 
        // This is based on the Instancing rules and the use of Ownership Blocks.
        //----------------------------------------------------------------------------------------
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::DUTBus}));

        SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, configS);
        SYS.ConfigDUTBus(SYS_BUS_I2C, busInstanceS, extendedConfigS);
        SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataS);
        SYS.WriteDUTBus (SYS_BUS_I2C, busInstanceS, addrS, writeDataArrS1D);
        SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, readDataS, expectedDataS);
        SYS.ReadDUTBus  (SYS_BUS_I2C, busInstanceS, addrS, countS, readDataArrS1D, expectedDataArrS1D);
  
        SYS.ConfigDUTBus (i2cPin, configS);
        SYS.ConfigDUTBus (i2cPin, extendedConfigS);
        SYS.WriteDUTBus  (i2cPin, addrS, writeDataM);
        SYS.WriteDUTBus  (i2cPin, addrS, writeDataArrM1D);
        SYS.ReadDUTBus   (i2cPin, addrS, readDataM, expectedDataM);
        SYS.ReadDUTBus   (i2cPin, addrS, numPins, readDataArrM1D, expectedDataArrM1D);
    
        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::DUTBus}));
    }
    {
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::EEPROM}));

        SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataS);
        SYS.WriteDUTBoardInfo(DUT_BOARD_MAIN, addrS, writeDataArrS1D);
        info = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, readDataS, expectedDataS);
        SYS.ReadDUTBoardInfo (DUT_BOARD_MAIN, addrS, countS, readDataArrS1D, expectedDataArrS1D);

        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::EEPROM}));
    }
}
#endif



// ----------------------------------------------------------------------------------------
// -- Test for positive / negative Instancing context for DUT Power
// ----------------------------------------------------------------------------------------
#if ENABLE_TestInstancingContext_SDUPower
TEST(TestInstancingContext_SDUPower)
{
    PrintEntryExitMessage();
    CHECK(tr_sp != NULL);
    // tell the system we are running in instancing mode
    tr_sp->instanceCount = 1;
    tr_sp->instanceIndex = 0;
    tr_sp->instanceExecution = true;
    stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetConnected(true); // pretend we are connected to MIUServer
    PinML  pwrPins ("pinGroupSupplies");

    //----------------------------------------------------------------------------------------
    // SYS.EnableDUTPower, SYS.ReadDUTPowerStatus, SYS.DisableDUTPower should trigger an error
    // message. This is based on the Instancing rules and the lack of Instancing APIs while
    // using shared system resources.
    //----------------------------------------------------------------------------------------
    {
        SYS.EnableDUTPower (pwrPins);
        SYSPowerStateM1D pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_ON, pwrState);
    
        SYS.DisableDUTPower (pwrPins);
        pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_OFF, pwrState);
    }

    //----------------------------------------------------------------------------------------
    // SYS.EnableDUTPower, SYS.ReadDUTPowerStatus, SYS.DisableDUTPower should NOT trigger an
    // error message. This is based on the Instancing rules and the use of Ownership Blocks.
    //----------------------------------------------------------------------------------------
    {
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::SDUPower}));

        SYS.EnableDUTPower (pwrPins);
        SYSPowerStateM1D pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_ON, pwrState);
    
        SYS.DisableDUTPower (pwrPins);
        pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_OFF, pwrState);
    
        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::SDUPower}));
    }

    //----------------------------------------------------------------------------------------
    // SYS.EnableDUTPower, SYS.ReadDUTPowerStatus, SYS.DisableDUTPower should NOT trigger an
    // error message. This is based on the Instancing rules and the use of Serialization Blocks.
    //----------------------------------------------------------------------------------------
    {
        UTL_INSTANCE::BeginSerialization(StringS("SerializationBlock_SDUPower"));

        SYS.EnableDUTPower (pwrPins);
        SYSPowerStateM1D pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_ON, pwrState);
    
        SYS.DisableDUTPower (pwrPins);
        pwrState = SYS.ReadDUTPowerStatus (pwrPins);
        CHECK_EQUAL(SYS_POWER_STATE::SYS_POWER_OFF, pwrState);
    
        UTL_INSTANCE::EndSerialization(StringS("SerializationBlock_SDUPower"));        
    }
}
#endif


// ----------------------------------------------------------------------------------------
// -- Test for positive / negative Instancing context for DMM
// ----------------------------------------------------------------------------------------
#if ENABLE_TestInstancingContext_DMM
TEST(TestInstancingContext_DMM)
{
    PrintEntryExitMessage();
    CHECK(tr_sp != NULL);
    // tell the system we are running in instancing mode
    tr_sp->instanceCount = 1;
    tr_sp->instanceIndex = 0;
    tr_sp->instanceExecution = true;
    stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetConnected(true); // pretend we are connected to MIUServer

    {
  
        PinM dmmPin("pinDmm1");
        FloatM result;
        UnsignedM measSamples;
        FloatM simValue;

        DMM.Initialize(dmmPin);                       // Error in instancing
        CHECK_EQUAL(DMM_DISCONNECTED, DMM.GetMeasureMode(dmmPin)); // Property Cache Only
        CHECK_EQUAL(CONNECT_OFF, DMM.GetConnectState(dmmPin));     // Cached
        result = DMM.GetMeasureRange(dmmPin, UTL_VOID);            // Error in instancing
        result = DMM.GetMeasureResolution (dmmPin);                // Property Cache Only
        measSamples = DMM.GetMeasureSamples (dmmPin);              // Property Cache Only

        //  DMM.MeasurePower(dmmPin, 2_GHz, -30_dBm, result, -30_dBm);  // Unsupported API (DMMSCPI/DMM_MEASURE)
        result = DMM.GetPowerFrequency(dmmPin);       // Property Cache Only
        result = DMM.GetPowerLevel (dmmPin);          // Property Cache Only

        FloatM expectValM = 1.0;
        FloatM simValM = expectValM;
        float  resolution = 10e-6; // 10uV
        FloatM resultM;
        DMM.Measure (dmmPin, 0.0, resolution, resultM, simValM); // Error in instancing
        //  DMM.MeasurePower(dmmPin, -30_dBm, result, -30_dBm);  // Unsupported API (DMMSCPI/DMM_MEASURE)
        DMM.Measure(dmmPin, 0_V, 10_uV, result, 2_V);    // Error in instancing

        DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);  // Property Cache Only
        DMM.SetMeasureSamples(dmmPin, 10);               // Property Cache Only
    }


    {

        // these APIs should not give error because they are in an OwnershipContext
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::DMM}));
        // OwnershipContext oc(OwnershipResourceDMM);

        PinM dmmPin("pinDmm1");
        FloatM result;
        UnsignedM measSamples;
        FloatM simValue;
    
        DMM.Initialize(dmmPin);                       // Error in instancing
        DMM.SetMeasureMode(dmmPin, DMM_DISCONNECTED);  // Property Cache Only

        CHECK_EQUAL(DMM_DISCONNECTED, DMM.GetMeasureMode(dmmPin)); // Property Cache Only
        CHECK_EQUAL(CONNECT_OFF, DMM.GetConnectState(dmmPin));     // Cached
        result = DMM.GetMeasureRange(dmmPin, UTL_VOID);            // Error in instancing
        result = DMM.GetMeasureResolution (dmmPin);                // Property Cache Only
        measSamples = DMM.GetMeasureSamples (dmmPin);              // Property Cache Only

        //  DMM.MeasurePower(dmmPin, 2_GHz, -30_dBm, result, -30_dBm);  // Unsupported API (DMMSCPI/DMM_MEASURE)
        result = DMM.GetPowerFrequency(dmmPin);       // Property Cache Only
        result = DMM.GetPowerLevel (dmmPin);          // Property Cache Only

        FloatM expectValM = 1.0;
        FloatM simValM = expectValM;
        float  resolution = 10e-6; // 10uV
        FloatM resultM;
        DMM.Measure (dmmPin, 0.0, resolution, resultM, simValM); // Error in instancing
        //  DMM.MeasurePower(dmmPin, -30_dBm, result, -30_dBm);  // Unsupported API (DMMSCPI/DMM_MEASURE)
        DMM.Measure(dmmPin, 0_V, 10_uV, result, 2_V);    // Error in instancing
    
        DMM.SetMeasureMode(dmmPin, DMM_MODE_MEASURE_V);  // Property Cache Only
        DMM.SetMeasureSamples(dmmPin, 10);               // Property Cache Only
        
        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::DMM}));
    }
}
#endif



// ----------------------------------------------------------------------------------------
// -- Test for positive / negative Instancing context for GPIB
// ----------------------------------------------------------------------------------------
#if ENABLE_TestInstancingContext_GPIB
TEST(TestInstancingContext_GPIB)
{
    PrintEntryExitMessage();
    CHECK(tr_sp != NULL);
    // tell the system we are running in instancing mode
    tr_sp->instanceCount = 1;
    tr_sp->instanceIndex = 0;
    tr_sp->instanceExecution = true;
    stgcore::SubflowSync::SubflowSyncPublisherImpl::instance()->SetConnected(true); // pretend we are connected to MIUServer


    {
        // these APIs should give error when not run in an OwnershipContext and in instancing mode

        UnsignedS GpibAddress = 22; // set to the current 34401A gpib address
        UnsignedS eos_mode(GPIB_EOS_TERMINATE), eos_char(GPIB_EOS_NEWLINE);
        UnsignedS1D  uns_data(5, 0), uns_result_be (5), uns_result_le (5);
        int floatSize(2);
        FloatS1D float_data (floatSize,0.0), float_result_be (floatSize), float_result_le (floatSize);
        int intSize(5);

        GPIB.Initialize(GpibAddress, eos_mode, eos_char);
        BoolS stat = GPIB.Detect(GpibAddress);

        eos_char = GPIB.GetEosChar(GpibAddress);
        eos_mode = GPIB.GetEosMode(GpibAddress);


        GPIB.SetRemoteMode(true);
        CHECK (GPIB.GetRemoteMode());
    
        GPIB.SetTimeout(GpibAddress, 6);
        CHECK_EQUAL(6, GPIB.GetTimeout(GpibAddress));
    
        StringS IDN("");
        GPIB.DeviceClear(GpibAddress);
        GPIB.Talk(GpibAddress, "*IDN?");
        UnsignedS1D Data ;
        GPIB.Talk(GpibAddress, Data);

        StringS Sdata = GPIB.Listen(GpibAddress);
        Sdata = GPIB.Listen(GpibAddress, UnsignedS(intSize));

    
        IntS1D data = GPIB.ListenInt(GpibAddress);
        data = GPIB.ListenInt(GpibAddress, UnsignedS(intSize));
        data = GPIB.ListenInt(GpibAddress, BoolS(true));
        data = GPIB.ListenInt(GpibAddress, intSize, BoolS(true));
    
        uns_data = GPIB.ListenUnsigned(GpibAddress);
        uns_data = GPIB.ListenUnsigned(GpibAddress, BoolS(true));
        uns_data = GPIB.ListenUnsigned(GpibAddress, UnsignedS(intSize));
        uns_data = GPIB.ListenUnsigned(GpibAddress, intSize, BoolS(true));
    
        float_data = GPIB.ListenFloat(GpibAddress);
        float_data = GPIB.ListenFloat(GpibAddress, UnsignedS(floatSize));
        float_data = GPIB.ListenFloat(GpibAddress, BoolS(true));    
        float_data = GPIB.ListenFloat(GpibAddress, floatSize, BoolS(false));    
    
        UnsignedS statusreg = GPIB.Poll(GpibAddress);
        GPIB.UntalkUnlisten();
        GPIB.Trigger(GpibAddress);
            
    }

    {
        // these APIs should not give error because they are in an OwnershipContext
        UTL_SetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::GPIB}));
        // OwnershipContext oc(OwnershipResourceGPIB);  

        UnsignedS GpibAddress = 22; // set to the current 34401A gpib address
        UnsignedS eos_mode(GPIB_EOS_TERMINATE), eos_char(GPIB_EOS_NEWLINE);
        UnsignedS1D  uns_data(5, 0), uns_result_be (5), uns_result_le (5);
        int floatSize(2);
        FloatS1D float_data (floatSize,0.0), float_result_be (floatSize), float_result_le (floatSize);
        int intSize(5);
    
        GPIB.Initialize(GpibAddress, eos_mode, eos_char);
        BoolS stat = GPIB.Detect(GpibAddress);
    
        eos_char = GPIB.GetEosChar(GpibAddress);
        eos_mode = GPIB.GetEosMode(GpibAddress);
    
    
        GPIB.SetRemoteMode(true);
        CHECK (GPIB.GetRemoteMode());
    
        GPIB.SetTimeout(GpibAddress, 6);
        CHECK_EQUAL(6, GPIB.GetTimeout(GpibAddress));
    
        StringS IDN("");
        GPIB.DeviceClear(GpibAddress);
        GPIB.Talk(GpibAddress, "*IDN?");
        UnsignedS1D Data ;
        GPIB.Talk(GpibAddress, Data);

        StringS Sdata = GPIB.Listen(GpibAddress);
        Sdata = GPIB.Listen(GpibAddress, UnsignedS(intSize));

    
        IntS1D data = GPIB.ListenInt(GpibAddress);
        data = GPIB.ListenInt(GpibAddress, UnsignedS(intSize));
        data = GPIB.ListenInt(GpibAddress, BoolS(true));
        data = GPIB.ListenInt(GpibAddress, intSize, BoolS(true));
    
        uns_data = GPIB.ListenUnsigned(GpibAddress);
        uns_data = GPIB.ListenUnsigned(GpibAddress, BoolS(true));
        uns_data = GPIB.ListenUnsigned(GpibAddress, UnsignedS(intSize));
        uns_data = GPIB.ListenUnsigned(GpibAddress, intSize, BoolS(true));
    
        float_data = GPIB.ListenFloat(GpibAddress);
        float_data = GPIB.ListenFloat(GpibAddress, UnsignedS(floatSize));
        float_data = GPIB.ListenFloat(GpibAddress, BoolS(true));    
        float_data = GPIB.ListenFloat(GpibAddress, floatSize, BoolS(false));    
    
        UnsignedS statusreg = GPIB.Poll(GpibAddress);
        GPIB.UntalkUnlisten();
        GPIB.Trigger(GpibAddress);
                
        UTL_ResetOwnershipContext(std::set<OwnershipResource>({OwnershipResource::GPIB}));
    }
        
}
#endif


// ----------------------------------------------------------------------------------------
// -- Check successful SyncTable sync line allocation
// ----------------------------------------------------------------------------------------
#if ENABLE_InstancingTestSync
TEST(InstancingTestSync)
{
    PrintEntryExitMessage();
    
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("TrigPins", DIGITAL_DRV_STATE_LOW);

    StringS const sync1("SyncRowPat1");
    StringS const sync2("SyncRowPat2");
    StringS const sync3("SyncRowPat3");
    StringS const sync4("SyncRowPat4");
    StringS const sync5("SyncRowPat5");
    StringS const sync6("SyncRowPat6");
    StringS const sync7("SyncRowPat7");
    StringS const sync8("SyncRowPat8");
    StringS const sync9("SyncRowPat9");

    PinML const trigIn1("TrigIn1");
    PinML const trigIn2("TrigIn2");
    PinML const trigIn3("TrigIn3");
    PinML const trigIn4("TrigIn4");
    PinML const trigIn5("TrigIn5");
    PinML const trigIn6("TrigIn6");
    PinML const trigIn7("TrigIn7");
    PinML const trigIn8("TrigIn8");
    PinML const trigIn9("TrigIn9");


    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest1Seg2Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync1Seg2Lines", "SyncTable1Seg2Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("BurstSync1Seg2Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);

        ////////////////////////////////////////////////////////////////////////
        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);

        DIGITAL.DisconnectSyncRefs();
    }

    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest1Seg3Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync1Seg3Lines", "SyncTable1Seg3Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("BurstSync1Seg3Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);

        ////////////////////////////////////////////////////////////////////////
        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);


        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);

        DIGITAL.DisconnectSyncRefs();
    }

    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest2Seg4Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync2Seg4Lines", "SyncTable2Seg4Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("BurstSync2Seg4Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);

        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);

        DIGITAL.DisconnectSyncRefs();
    }

    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest2Seg5Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync2Seg5Lines", "SyncTable2Seg5Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("BurstSync2Seg5Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);

        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);

        DIGITAL.DisconnectSyncRefs();
    }
    
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest3Seg8Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync3Seg8Lines", "SyncTable3Seg8Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("BurstSync3Seg8Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);
        SYS.ConnectSyncRef(trigIn6, sync6);
        SYS.ConnectSyncRef(trigIn7, sync7);
        SYS.ConnectSyncRef(trigIn8, sync8);


        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);

        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);
        SYS.DisconnectSyncRef(trigIn6);
        SYS.DisconnectSyncRef(trigIn7);
        SYS.DisconnectSyncRef(trigIn8);

        DIGITAL.DisconnectSyncRefs();
    }
    
    {
        ////////////////////////////////////////////////////////////////////////
        UnitTestSetupObjects setupObjects("SyncTest3Seg9Lines", "MaskTiming", "MaskLevels", "Levels0", "PatSetupSync3Seg9Lines", "SyncTable3Seg9Lines");
        CHECK(setupObjects.Valid());
    
        ////////////////////////////////////////////////////////////////////////
        StringS const burstName("PatSync3Seg9Lines");

        ////////////////////////////////////////////////////////////////////////
        // Connect generators
        DIGITAL.ConnectSyncRefs(burstName);

        ////////////////////////////////////////////////////////////////////////
        // Connect actors
        SYS.ConnectSyncRef(trigIn1, sync1);
        SYS.ConnectSyncRef(trigIn2, sync2);
        SYS.ConnectSyncRef(trigIn3, sync3);
        SYS.ConnectSyncRef(trigIn4, sync4);
        SYS.ConnectSyncRef(trigIn5, sync5);
        SYS.ConnectSyncRef(trigIn6, sync6);
        SYS.ConnectSyncRef(trigIn7, sync7);
        SYS.ConnectSyncRef(trigIn8, sync8);
        SYS.ConnectSyncRef(trigIn9, sync9);



        UnsignedM counter;
        UnsignedM expectCycles = 33;

        TMResultM result = DIGITAL.TestPattern(burstName, false, TM_NOTEST);
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, expectCycles);
        CHECK_EQUAL(expectCycles, counter);

        result = DIGITAL.WaitForPatternResult(TM_PASS);
        CHECK_EQUAL(TM_PASS, result);


        // disconnect
        SYS.DisconnectSyncRef(trigIn1);
        SYS.DisconnectSyncRef(trigIn2);
        SYS.DisconnectSyncRef(trigIn3);
        SYS.DisconnectSyncRef(trigIn4);
        SYS.DisconnectSyncRef(trigIn5);
        SYS.DisconnectSyncRef(trigIn6);
        SYS.DisconnectSyncRef(trigIn7);
        SYS.DisconnectSyncRef(trigIn8);
        SYS.DisconnectSyncRef(trigIn9);

        DIGITAL.DisconnectSyncRefs();
    }
}    
#endif


bool checkFailSharing(const Loadboard* lb, std::map<int, std::vector<int>>& instanceMap, bool dumpTables = false)
{
    bool status = false;
    std::map <int, std::set<int>> instancesPerSlot;
    std::map <int, std::set<int>> slotsPerInstance;
   
    int numPins = lb->NumOfPins();
    for (int pinIndex = 0; pinIndex < numPins; pinIndex++) {
        const PackagePin* packagePin = lb->GetPin(pinIndex);
        EVO_PinType *pt = (EVO_PinType *)packagePin->GetPinTypePtr();
        ev_RTLS_pin_type pin_type = pt ? pt->GetType() : NULL_PIN;
        if (pin_type != NORMAL_PIN)
          continue;
    
        if (dumpTables)
            std::cout << "pin[" << pinIndex << "] = " << packagePin->GetPinName() << std::endl;
        ev_SiteIterator siteIter(&EV_CURTP->GetLoadedSites());

        for (ev_SiteNumber site = siteIter.Start(); !siteIter.Done(); site = siteIter.Next())  {
            int slot = -1;
            int channel = -1;
            packagePin->GetSlotAndChannel(slot, channel, site);
            if (dumpTables)
                std::cout << "  site = " << site << " ,slot = " << slot << ", channel = " << channel << std::endl;
        
            bool found = false;
            for (std::map<int, std::vector<int>>::iterator mapIter = instanceMap.begin(); mapIter != instanceMap.end() && found == false; mapIter++) {
                int instance = mapIter->first;

                std::vector<int>::iterator siteIter = std::find(mapIter->second.begin(), mapIter->second.end(), site);
                if (siteIter != mapIter->second.end()) {
                    // found the instance where site is used
                    found = true;
                    // slot is used by this instance add the slot to the instancesPerSlot and slotsPerInstance maps
            
                    // a dd to slots per instance map
                    std:: map <int, std::set<int>>::iterator spiIter = slotsPerInstance.find(instance);
                    std::set<int> slots;
                    if (spiIter != slotsPerInstance.end()) 
                        slots = spiIter->second;
                    slots.insert(slot);
                    slotsPerInstance[instance] = slots;

                    // add to instances per slot map
                    std::map <int, std::set<int>>::iterator ipsIter = instancesPerSlot.find(slot);
                    std::set<int> instances;
                    if (ipsIter != instancesPerSlot.end())
                        instances = ipsIter->second;
                    instances.insert(instance);
                    instancesPerSlot[slot] = instances;
                }
            }
        }
    }

    if (dumpTables) {
        std::cout << "Dump of instancesPerSlot:" << std::endl;
        std::cout << "num Slots = " << instancesPerSlot.size() << std::endl;
        for (std::map <int, std::set<int>>::iterator ipsIter = instancesPerSlot.begin(); ipsIter != instancesPerSlot.end(); ipsIter++) {
            int slot = ipsIter->first;
            std::cout << "  instancesPerSlot[" << slot << "] = <";
            for(std::set<int>::iterator instIter = ipsIter->second.begin(); instIter != ipsIter->second.end(); instIter++) {
                std::cout << *instIter << ", ";
            }
            std::cout << ">" << std::endl;
        }
        std::cout << std::endl;
        std::cout << std::endl;
    
        std::cout << "Dump of slotsPerInstance:" << std::endl;
        std::cout << "num Instances = " << slotsPerInstance.size() << std::endl;
        for (std::map <int, std::set<int>>::iterator spiIter = slotsPerInstance.begin(); spiIter != slotsPerInstance.end(); spiIter++) {
            int instance = spiIter->first;
            std::cout << "  slotsPerInstance[" << instance << "] = <";
            for(std::set<int>::iterator slotIter = spiIter->second.begin(); slotIter != spiIter->second.end(); slotIter++) {
              std::cout << *slotIter << ", ";
            }
            std::cout << ">" << std::endl;
        }
        std::cout << std::endl;
        std::cout << std::endl;
    }
    

    // check to see if there are 3 instances per Slot
    bool found = false;
    for (std::map <int, std::set<int>>::iterator ipsIter = instancesPerSlot.begin(); ipsIter != instancesPerSlot.end() && found == false; ipsIter++) {
        if (ipsIter->second.size() == 3) {
            // three are 3 instances for this slot, now check to see if the instance uses more than one slot.
            int slot = ipsIter->first;
            if (dumpTables)
                std::cout << "Slot " << slot << "has 3 instances " << std::endl;

            // check to see if any of instances use more than one slot
            int numInsancesMulipleSlots = 0;
            for(std::set<int>::iterator instIter = ipsIter->second.begin(); instIter != ipsIter->second.end(); instIter++) {
                int instance = *instIter;
                // check to see how many slots this instance uses
                std::map <int, std::set<int>>::iterator spiIter = slotsPerInstance.find(instance);
                if (spiIter->second.size() > 1) 
                  numInsancesMulipleSlots++;
            }
            if (numInsancesMulipleSlots == 3) {
              // found 3 instances per slot and each instance requires muliple slots
              found = true;
              status = true;
            }
        }
    }
    return status;
}


// ----------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------
// ----------------------------------------------------------------------------------------
#if ENABLE_InstanceFailLinesTest
TEST(InstanceFailLinesTest)
{
    PrintEntryExitMessage();

    {
        std::map<int, std::vector<int>> InstanceMap;
        std::vector<int> instanceMapRowInst0 = {1, 2};
        std::vector<int> instanceMapRowInst1 = {3, 4};
        std::vector<int> instanceMapRowInst2 = {5, 6};
    
    
        InstanceMap[0] = instanceMapRowInst0;
        InstanceMap[1] = instanceMapRowInst1;
        InstanceMap[2] = instanceMapRowInst2;
    
        // get the Three Segment Six site adapterboard, check for fail line allocation errrors
        const Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard3Instance6Sites", EV_LOADBOARD);
        CHECK(lb != NULL);
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);

    
        bool fail_line_err = checkFailSharing(lb, InstanceMap);
        CHECK_EQUAL(true, fail_line_err);
    }

    {
        std::map<int, std::vector<int>> InstanceMap;
        std::vector<int> instanceMapRowInst0 = {1, 2};
        std::vector<int> instanceMapRowInst1 = {3, 4};
        std::vector<int> instanceMapRowInst2 = {5, 6};
    
    
        InstanceMap[0] = instanceMapRowInst0;
        InstanceMap[1] = instanceMapRowInst1;
        InstanceMap[2] = instanceMapRowInst2;

        // pins for a site are all on the same board. instance contains 2 sites one on each board
        const Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard3Instance6Sites_2", EV_LOADBOARD);
        CHECK(lb != NULL);
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    
        bool fail_line_err = checkFailSharing(lb, InstanceMap);
        CHECK_EQUAL(true, fail_line_err);
    }

    {
        std::map<int, std::vector<int>> InstanceMap;
        std::vector<int> instanceMapRowInst0 = {1};
        std::vector<int> instanceMapRowInst1 = {2};
        std::vector<int> instanceMapRowInst2 = {3};
        std::vector<int> instanceMapRowInst3 = {4};
        std::vector<int> instanceMapRowInst4 = {5};
        std::vector<int> instanceMapRowInst5 = {6};
    
    
        InstanceMap[0] = instanceMapRowInst0;
        InstanceMap[1] = instanceMapRowInst1;
        InstanceMap[2] = instanceMapRowInst2;
        InstanceMap[3] = instanceMapRowInst3;
        InstanceMap[4] = instanceMapRowInst4;
        InstanceMap[5] = instanceMapRowInst5;
    
        // get the Three Segment Six site adapterboard, check for fail line allocation errrors
        const Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard3Instance6Sites_2", EV_LOADBOARD);
        CHECK(lb != NULL);
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    
        bool fail_line_err = checkFailSharing(lb, InstanceMap);
        CHECK_EQUAL(false, fail_line_err);
    }

    {
        std::map<int, std::vector<int>> InstanceMap;
        std::vector<int> instanceMapRowInst0 = {1, 3};
        std::vector<int> instanceMapRowInst1 = {5, 2};
        std::vector<int> instanceMapRowInst2 = {4, 6};
    
    
        InstanceMap[0] = instanceMapRowInst0;
        InstanceMap[1] = instanceMapRowInst1;
        InstanceMap[2] = instanceMapRowInst2;
    
        // get the Three Segment Six site adapterboard, check for fail line allocation errrors
        const Loadboard* lb = (Loadboard *)TR_FindSymbol("AdapterBoard3Instance6Sites_2", EV_LOADBOARD);
        CHECK(lb != NULL);
        EV_CURTP->SetActiveLoadboard((BaseSymbol*)lb);
    
        bool fail_line_err = checkFailSharing(lb, InstanceMap);
        CHECK_EQUAL(false, fail_line_err);
    }
}
#endif 

