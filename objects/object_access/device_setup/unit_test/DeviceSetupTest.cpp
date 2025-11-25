////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX Corporation  2022
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:  Tex Villarreal (tvillarr)
// Module:  DeviceSetupTest.cpp
// Created: Friday June 6, 2022
//
// History: Date             Comments
//          ----------  ---  ------------------------------------------------
//          2022/06/06       Initial implementation, tvillarr_U1909_TESTIP_187785
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- ENVISION LIBRARIES ************************************************
#include "symtab.hxx"
#include "expr.hxx"

// IMPORT -- LOCAL LIBRARIES ***************************************************
#include <unit_test/LtxSutMacros.h>
#include <Unison.h>
#include <BaseObjSupport.h>

// IMPORT -- ENVISION LIBRARIES ************************************************
#include <mtplib/mtp_client.hxx>

void *dlOpenHandle = NULL;

std::map<std::string, UTL::BasicVar>& GetDeviceSetupFunctionCallCache()
{
    static std::map<std::string, UTL::BasicVar> debugCache;
    return debugCache;
}

// TESTINT IMPLEMENTATION ******************************************************

TEST(DeviceSetupFind)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DeviceSetup_1");
    CHECK_EQUAL(dut_setup.GetName(), "DeviceSetup_1");
    CHECK_EQUAL(dut_setup.GetNumRows(), 3);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetupFind2)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DeviceSetup_2");
    CHECK_EQUAL(dut_setup.GetName(), "DeviceSetup_2");
    CHECK_EQUAL(dut_setup.GetNumRows(), 1);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetupFind3)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DeviceSetup_3");
    CHECK_EQUAL(dut_setup.GetName(), "DeviceSetup_3");
    CHECK_EQUAL(dut_setup.GetNumRows(), 1);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetupFind4)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("pwr_up_levels");
    CHECK_EQUAL(dut_setup.GetName(), "pwr_up_levels");
    CHECK_EQUAL(dut_setup.GetNumRows(), 9);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetupFind5)
{
    // "wake_up_routine" contains 5 RegWrite rows and 1 DeviceSetup row
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("wake_up_routine");
    CHECK_EQUAL(dut_setup.GetName(), "wake_up_routine");

    // Test GetNumRows.  Should be 6
    CHECK_EQUAL(dut_setup.GetNumRows(), 6);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetupConstructor)
{
    UTL::DeviceSetup dut_setup = DeviceSetup("DeviceSetup_2");
    CHECK_EQUAL(dut_setup.GetName(), "DeviceSetup_2");
    CHECK_EQUAL(dut_setup.GetNumRows(), 1);
    auto dutRow = dut_setup.GetRow(0);
    CHECK_EQUAL(dutRow.tag, "Tag_1");
    CHECK_EQUAL(dutRow.task, "DeviceSetup");
    CHECK_EQUAL(dutRow.value.GetInputString(), "&DeviceSetup_1");
    CHECK_EQUAL(dutRow.comment, String("Reference DeviceSetup_1"));
    CHECK_EQUAL(dut_setup.Valid(), true);
}


TEST(DeviceSetup_getRows)
{
    std::vector<DeviceSetupRow> expected_values = {
        {"Tag_1", "DeviceSetup", PinML(""), "&DeviceSetup_1", StringS("Reference DeviceSetup_1")},
    };
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DeviceSetup_2");
    auto          dutTask   = dut_setup.GetRow(0);
    CHECK_EQUAL(dutTask.tag, expected_values[0].tag);
    CHECK_EQUAL(dutTask.task, expected_values[0].task);
    CHECK_EQUAL(dutTask.pins, expected_values[0].pins);
    CHECK_EQUAL(dutTask.value.GetInputString(), expected_values[0].value.GetInputString());
    CHECK_EQUAL(dutTask.comment, expected_values[0].comment);
    CHECK_EQUAL(dut_setup.Valid(), true);
}

TEST(DeviceSetup_TestNoChangeRowValue)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DeviceSetup_2");
    auto          dutTask   = dut_setup.GetRow(0);

    // Test original value
    StringS value = "&DeviceSetup_1";
    CHECK_EQUAL(dutTask.value.GetInputString(), value);

    // Change original values and test that it hasn't changed
    dutTask.tag     = "Tag_2";
    dutTask.value   = "&DeviceSetup_3";
    dutTask.comment = "Updated Comment";
    dutTask         = dut_setup.GetRow(0);
    CHECK_EQUAL(dutTask.tag, "Tag_1");
    CHECK_EQUAL(dutTask.value.GetInputString(), "&DeviceSetup_1");
    CHECK_EQUAL(dutTask.comment, StringS("Reference DeviceSetup_1"));
}
TEST(DeviceSetup_pwr_up_levels)
{
    std::vector<DeviceSetupRow> expected_values = {
        {"SR1", "SetVoltage",   PinML("PwrPins"), "'2.2V'", StringS("Comment1")},
        {"SR2", "MaxExpectedVoltage", PinML("PwrPins"), "'2.5V'", StringS("")},
        {"SR3", "MinAllowedCurrent", PinML("PwrPins"), "'0mA'", StringS("Comment2")},
        {"SR4", "MaxAllowedCurrent", PinML("PwrPins"), "'300mA'", StringS("")},
        {"SR5", "Vil", PinML("LogicPins"), "'100mV'", StringS("Comment3")},
        {"SR6", "Vih", PinML("LogicPins"), "'2V'", StringS("")},
        {"SR7", "Vol", PinML("LogicPins"), "'500mV'", StringS("Comment4")},
        {"SR8", "Voh", PinML("LogicPins"), "'1500mV'", StringS("")},
        {"SR11", "Vref", PinML("LogicPins"), "'1V'", StringS("Comment6")}};
    UTL::DeviceSetup dut_setup    = UTL::DeviceSetup::Find("pwr_up_levels");
    int           numRows      = dut_setup.GetNumRows();
    for (int ii = 0; ii < numRows; ++ii)
    {
        auto deviceSetupRow = dut_setup.GetRow(ii);
        CHECK_EQUAL(deviceSetupRow.tag, expected_values[ii].tag);
        CHECK_EQUAL(deviceSetupRow.task, expected_values[ii].task);
        CHECK_EQUAL(deviceSetupRow.pins, expected_values[ii].pins);
        CHECK_EQUAL(deviceSetupRow.value.GetInputString(), expected_values[ii].value.GetInputString());
        CHECK_EQUAL(deviceSetupRow.comment, expected_values[ii].comment);
    }
}
TEST(DeviceSetup_Execute_Test)
{
    UTL::DeviceSetup dut_setup = UTL::DeviceSetup::Find("DS_Function_Call_Test");
    auto dutTask   = dut_setup.GetRow(0);

    // Test original value
    CHECK_EQUAL(dutTask.task, "FunctionCall");
    CHECK_EQUAL(dutTask.value.GetInputString(), "&Execute_Test_Pass");
    CHECK_EQUAL(dutTask.tag, "DS0");
    CHECK_EQUAL(dutTask.comment, StringS("Execute Test"));
    CHECK_EQUAL(dut_setup.Execute(), true);

    CHECK_EQUAL(1234, GetDeviceSetupFunctionCallCache()["functionCallPass"].GetIntS());
    CHECK_EQUAL(-1234, GetDeviceSetupFunctionCallCache()["functionCallFail"].GetIntS());
}

///////////////////////////////////////////////////////////////////////////////////
// Negative Testing
///////////////////////////////////////////////////////////////////////////////////

TEST(ObjectNotFound)
{
    auto nonExist = DeviceSetup::Find("NoObject");
    int  temp     = nonExist.GetNumRows();
}

TEST(ObjectNotCreateable)
{
    // Will be tested in DeviceSetupTest.err
    auto nonExist = DeviceSetup::Create("DoNotObject", OBJ_DEVICE_SETUP);
}

TEST(ObjectNotDeleteable)
{
    auto existingObject = DeviceSetup::Find("DeviceSetup_1");
    int  numRows        = existingObject.GetNumRows();
    CHECK_EQUAL(numRows, 3);
    DeviceSetup::Delete(existingObject); // Should do nothing
    existingObject = DeviceSetup::Find("DeviceSetup_1");
    numRows        = existingObject.GetNumRows();
    CHECK_EQUAL(numRows, 3); // Verify still exists
}

#include <dev/UTLDriverManager.h>

bool PreSetupDeviceSetup()
{
    UTOverrideDriverLoad();
    const char* sourceFile = "./libDeviceSetupTestSource.un.so";

    bool dlstat = true;

    if (access(sourceFile, F_OK) == 0) {
        dlOpenHandle = dlopen(sourceFile, RTLD_NOW);
        if (dlOpenHandle == NULL) {
        std::cerr << "FAILED: dlopen(" << sourceFile << ", RTLD_NOW): "
            << dlerror() << std::endl;
        dlstat = false;
        }
    }
    else {
        std::cerr << "FAILED: access(" << sourceFile << ", F_OK)" << std::endl;
        dlstat = false;
    }

    return dlstat;
}

// *****************************************************************************
LOAD_OBJECTS_RUN_ALL_WITH_PRE_SETUP("DeviceSetupTest.uno", PreSetupDeviceSetup);
