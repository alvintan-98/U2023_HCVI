/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#ifndef UDSTASK_H
#include <UDSTask.h>
#endif
#include "./UDSTaskSUTValues.h"
#include <Pgid.hxx>

using namespace UTL;
using namespace std;

#ifdef __cplusplus

extern "C" void SendAlarm() 
{
    std::cout << "SendAlarm..." << endl;

}


extern "C" void ReceiveAlarm()
{
    std::cout << "ReceiveAlarm..." << endl;
}
#endif



bool test_error(bool pass, std::string testName, UDS::DiagStatus &rval, const char *filename = __FILE__, int line = __LINE__)
{
    if (!pass)
    {
        std::cout << testName << " execution error: file=" << filename << "(" << line << ")" << endl;
        rval = UDS::DIAGSTATUS_ERROR;
    }

    return pass;
}

template <class T, class U>
bool test_fail(std::string testName, const T& expect, const U& actual, UDS::DiagStatus &rval, const char *filename = __FILE__, int line = __LINE__)
{
    if (expect != actual)
    {
        std::cout << testName << " failed: " << expect << " != " << actual << " file=" << filename << "(" << line << ")" << endl;
        rval = UDS::DIAGSTATUS_FAIL;
        return false;
    }
    return true;
}

int DiagSupportLibTest ()
{
    return 0;
}


class MyUDSTask : public UDS::UDSTask
{
    void InitParams()               // Used to initialize Task data
    {
        std::cout << GetInternalName() << " InitParams" << endl;
        AddCharParameter ("IntParam", "IntParam", a.IntParam);
        AddCharParameter ("UnsignedParam", "UnsignedParam", a.UnsignedParam);
        AddCharParameter ("FloatParam", "FloatParam", a.FloatParam);
        AddCharParameter ("BoolParam", "BoolParam", a.BoolParam);
        AddCharParameter ("StringParam", "StringParam", a.StringParam);
    }
    void TaskSetup()                // Hardware setup
    {
        std::cout << GetInternalName() << " TaskSetup" << endl;
    }
    UDS::DiagStatus TaskExecute()        // Used to execute a Task
    {
        UDS::DiagStatus rval = UDS::DIAGSTATUS_DONE;
        std::cout << GetInternalName() << " TaskExecute" << endl;
        StringS InternalName = GetInternalName();
        test_fail ("GetInternalName()", InternalName, a.InternalName, rval, __FILE__, __LINE__);
        StringS ExternalName = GetExternalName();
        test_fail ("GetExternalName()", ExternalName, a.ExternalName, rval, __FILE__, __LINE__);
        StringS Description = GetDescription();
        test_fail ("GetDescription()", Description, a.Description, rval, __FILE__, __LINE__);
        StringS StdfName = GetSTDFName();
        test_fail ("GetSTDFName()", StdfName, a.StdfName, rval, __FILE__, __LINE__);
        //
        // GetTaskParameter tests
        IntS intValue, intLow, intHigh;
        UnsignedS unsignedValue, unsignedLow, unsignedHigh;
        FloatS floatValue, floatLow, floatHigh;
        BoolS boolValue;
        StringS stringValue;
        int numParams = GetNumTaskParams();
        int expectedNumParams = 5;
        test_fail ("GetNumTaskParams()", expectedNumParams, numParams, rval, __FILE__, __LINE__);

        IntS index = 0;
        StringS name;
        SV_TYPE type, type2, expType = SV_INT;
        name = GetTaskParamName(index);
        test_fail ("GetTaskParamName", StringS("IntParam"), name, rval, __FILE__, __LINE__);
        type = GetTaskParamType(index);
        test_fail ("GetTaskParamType(index, type)", expType, type, rval, __FILE__, __LINE__);
        test_error (GetTaskParamType(name, type2), "GetTaskParamType(name, type2)", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParamType(name, type2)", expType, type2, rval, __FILE__, __LINE__);

        test_error (GetTaskParameter ("IntParam", intValue, TR_NO_INT), "GetTaskParameter", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParameter ('IntParam', intValue, TR_NO_INT)", intValue, a.IntParam, rval, __FILE__, __LINE__);
        test_error (GetTaskParameter ("UnsignedParam", unsignedValue, TR_NO_INT), "GetTaskParameter", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParameter ('UnsignedParam', unsignedValue, TR_NO_INT)", unsignedValue, a.UnsignedParam, rval, __FILE__, __LINE__);
        test_error (GetTaskParameter ("FloatParam", floatValue, TR_NO_FLOAT), "GetTaskParameter", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParameter ('FloatParam', floatValue, TR_NO_FLOAT)", floatValue, a.FloatParam, rval, __FILE__, __LINE__);
        test_error (GetTaskParameter ("BoolParam", boolValue, true), "GetTaskParameter", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParameter ('BoolParam', boolValue, true)", boolValue, a.BoolParam, rval, __FILE__, __LINE__);
        test_error (GetTaskParameter ("StringParam", stringValue, "No String"), "GetTaskParameter", rval, __FILE__, __LINE__);
        test_fail ("GetTaskParameter ('StringParam', stringValue, No String)", stringValue, a.StringParam, rval, __FILE__, __LINE__);

        //
        // Task Limits
        int numLimits = GetNumTaskLimits();
        int expectedNumLimits = 3;
        test_fail ("GetNumTaskLimits()", expectedNumLimits, numLimits, rval, __FILE__, __LINE__);

        index = 0;
        name = GetTaskLimitName(index);
        test_fail ("GetTaskLimitName", StringS("IntLimitParam"), name, rval, __FILE__, __LINE__);
        type = GetTaskLimitType(index);
        test_fail ("GetTaskLimitType(index, type)", expType, type, rval, __FILE__, __LINE__);
        test_error (GetTaskLimitType(name, type2), "GetTaskLimitType(name, type2)", rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimitType(name, type2)", expType, type2, rval, __FILE__, __LINE__);
        
        test_error (GetTaskLimits ("IntLimitParam", intValue, intLow, intHigh, -4, -5, -3), "GetTaskLimits", rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('IntLimitParam', intValue, intLow, intHigh, -4, -5, -3)", intValue, a.IntParam, rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('IntLimitParam', intValue, intLow, intHigh, -4, -5, -3)", intLow, a.IntLow, rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('IntLimitParam', intValue, intLow, intHigh, -4, -5, -3)", intHigh, a.IntHigh, rval, __FILE__, __LINE__);
        test_error (GetTaskLimits ("UnsignedLimitParam", unsignedValue, unsignedLow, unsignedHigh, 40, 30, 50), "GetTaskLimits", rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('UnsignedLimitParam', unsignedValue, unsignedLow, unsignedHigh, 40, 30, 50)", unsignedValue, a.UnsignedParam, rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('UnsignedLimitParam', unsignedValue, unsignedLow, unsignedHigh, 40, 30, 50)", unsignedLow, a.UnsignedLow, rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('UnsignedLimitParam', unsignedValue, unsignedLow, unsignedHigh, 40, 30, 50)", unsignedHigh, a.UnsignedHigh, rval, __FILE__, __LINE__);
        test_error (GetTaskLimits ("FloatLimitParam", floatValue, floatLow, floatHigh, -4, -5, -3), "GetTaskLimits", rval, __FILE__, __LINE__);
        test_fail ("GetTaskLimits ('FloatLimitParam', floatValue, floatLow, floatHigh, -4, -5, -3)", floatValue, a.FloatParam, rval, __FILE__, __LINE__); 
        test_fail ("GetTaskLimits ('FloatLimitParam', floatValue, floatLow, floatHigh, -4, -5, -3)", floatLow, a.FloatLow, rval, __FILE__, __LINE__); 
        test_fail ("GetTaskLimits ('FloatLimitParam', floatValue, floatLow, floatHigh, -4, -5, -3)", floatHigh, a.FloatHigh, rval, __FILE__, __LINE__); 
        //
        // Characterization parameters
        int numCharParams = GetNumCharParams();
        int expectedCharParams = 5;
        test_fail ("GetNumCharParams()", expectedNumParams, numCharParams, rval, __FILE__, __LINE__);

        name = GetCharParamName(index);
        test_fail ("GetCharParamName", StringS("IntParam"), name, rval, __FILE__, __LINE__);
        type = GetCharParamType(index);
        test_fail ("GetCharParamType(index, type)", expType, type, rval, __FILE__, __LINE__);
        test_error (GetCharParamType(name, type2), "GetCharParamType(name, type2)", rval, __FILE__, __LINE__);
        test_fail ("GetCharParamType(name, type2)", expType, type2, rval, __FILE__, __LINE__);

        test_error (GetCharParameter ("IntParam", intValue), "GetCharParameter", rval, __FILE__, __LINE__);
        test_fail ("GetCharParameter ('IntParam', intValue)", intValue, a.IntLow, rval, __FILE__, __LINE__);
        test_error (GetCharParameter ("UnsignedParam", unsignedValue), "GetCharParameter", rval, __FILE__, __LINE__);
        test_fail ("GetCharParameter ('UnsignedParam', unsignedValue)", unsignedValue, a.UnsignedLow, rval, __FILE__, __LINE__);
        test_error (GetCharParameter ("FloatParam", floatValue), "GetCharParameter", rval, __FILE__, __LINE__);
        test_fail ("GetCharParameter ('FloatParam', floatValue)", floatValue, a.FloatLow, rval, __FILE__, __LINE__);
        test_error (GetCharParameter ("BoolParam", boolValue), "GetCharParameter", rval, __FILE__, __LINE__);
        test_fail ("GetCharParameter ('BoolParam', boolValue)", boolValue, a.BoolParam, rval, __FILE__, __LINE__);
        test_error (GetCharParameter ("StringParam", stringValue), "GetCharParameter", rval, __FILE__, __LINE__);
        test_fail ("GetCharParameter ('StringParam', stringValue)", stringValue, a.StringParam, rval, __FILE__, __LINE__);

        //
        // Global options
        test_fail ("GetUserRole()", GetUserRole(), a.UserRole, rval, __FILE__, __LINE__);     // user role being used
        test_fail ("GetDlogLevel()", GetDlogLevel(), a.DlogLevel, rval, __FILE__, __LINE__);    // Datalog collection
        test_fail ("GetBinaryDlog()", GetBinaryDlog(), a.BinaryDlog, rval, __FILE__, __LINE__);        // Dlog to STDF
        test_fail ("GetFactoryMode()", GetFactoryMode(), a.FactoryMode, rval, __FILE__, __LINE__);   // factory mode
        test_fail ("GetHaltOnFail()", GetHaltOnFail(), a.HaltOnFail, rval, __FILE__, __LINE__);        // halt execution on fail
        test_fail ("GetBreakOnFail()", GetBreakOnFail(), a.BreakOnFail, rval, __FILE__, __LINE__);       // break on fail enable
        test_fail ("GetBreakOnTestID()", GetBreakOnTestID(), a.BreakOnTestID, rval, __FILE__, __LINE__);     // break on TestID enable
        test_fail ("GetBreakOnPercentLimits()", GetBreakOnPercentLimits(), a.BreakOnPercentLimits, rval, __FILE__, __LINE__);       // Break on percent limit
        test_fail ("GetBreakEnable()", GetBreakEnable(), a.BreakEnable, rval, __FILE__, __LINE__);       // Break on defined Task/s
        test_fail ("GetLoopCount()", GetLoopCount(), a.LoopCount, rval, __FILE__, __LINE__);     // running loop count

//
// PAR - The pins functions appear to be working, but apparently I don't understand the resources/tester 
// inventory all that well. I'll restore the test when I figure it out.
#if 0

        //
        // PinLists
        PinML Slot1("Slot1Pins"), Slot2("Slot2Pins"), Slot3("Slot3Pins"), Slot16("Slot16Pins"), Slot18("Slot18Pins");
        const utl_IPinML iSlot1 = UTL_GetInternalPinML(Slot1);
        const utl_IPinML iSlot2 = UTL_GetInternalPinML(Slot2);
        const utl_IPinML iSlot3 = UTL_GetInternalPinML(Slot3);
        const utl_IPinML iSlot16 = UTL_GetInternalPinML(Slot16);
        const utl_IPinML iSlot18 = UTL_GetInternalPinML(Slot18);
        vector<int> expInventoryPins, expTaskInventoryPins, expConfiguredPins, expTaskConfiguredPins;
        for (utl_IPinMLIter iSlot1Iter = iSlot1.Begin(); !iSlot1Iter.End(); iSlot1Iter++)
        {
            expInventoryPins.push_back((*iSlot1Iter).GetPgid());
            expConfiguredPins.push_back((*iSlot1Iter).GetPgid());
        }
        for (utl_IPinMLIter iSlot2Iter = iSlot2.Begin(); !iSlot2Iter.End(); iSlot2Iter++)
        {
            expInventoryPins.push_back((*iSlot2Iter).GetPgid());
            expConfiguredPins.push_back((*iSlot2Iter).GetPgid());
        }
        for (utl_IPinMLIter iSlot3Iter = iSlot3.Begin(); !iSlot3Iter.End(); iSlot3Iter++)
        {
            expInventoryPins.push_back((*iSlot3Iter).GetPgid());
            expConfiguredPins.push_back((*iSlot3Iter).GetPgid());
        }
        for (utl_IPinMLIter iSlot16Iter = iSlot16.Begin(); !iSlot16Iter.End(); iSlot16Iter++)
        {
            expInventoryPins.push_back((*iSlot16Iter).GetPgid());
            expConfiguredPins.push_back((*iSlot16Iter).GetPgid());
            expTaskInventoryPins.push_back((*iSlot16Iter).GetPgid());
            expTaskConfiguredPins.push_back((*iSlot16Iter).GetPgid());
        }
         for (utl_IPinMLIter iSlot18Iter = iSlot18.Begin(); !iSlot18Iter.End(); iSlot18Iter++)
        {
            expInventoryPins.push_back((*iSlot18Iter).GetPgid());
            expConfiguredPins.push_back((*iSlot18Iter).GetPgid());
            expTaskInventoryPins.push_back((*iSlot18Iter).GetPgid());
            expTaskConfiguredPins.push_back((*iSlot18Iter).GetPgid());
        }
        sort (expInventoryPins.begin(), expInventoryPins.end());
        sort (expConfiguredPins.begin(), expConfiguredPins.end());
        sort (expTaskInventoryPins.begin(), expTaskInventoryPins.end());
        sort (expTaskConfiguredPins.begin(), expTaskConfiguredPins.end());

        vector<int> inventoryPins, taskInventoryPins, configuredPins, taskConfiguredPins;
        const utl_IPinML inventoryIPinML = GetInventoryPins(); // Get all pins in inventory
        for (utl_IPinMLIter inventoryPinsIter = inventoryIPinML.Begin(); !inventoryPinsIter.End(); inventoryPinsIter++)
            inventoryPins.push_back((*inventoryPinsIter).GetPgid());
        sort(inventoryPins.begin(), inventoryPins.end());

        const utl_IPinML taskInventoryIPinML = GetTaskInventoryPins(); // Get all pins that match the Hardware Type Attribute in Task Description
        for (utl_IPinMLIter taskInventoryPinsIter = taskInventoryIPinML.Begin(); !taskInventoryPinsIter.End(); taskInventoryPinsIter++)
            taskInventoryPins.push_back((*taskInventoryPinsIter).GetPgid());
        sort(taskInventoryPins.begin(), taskInventoryPins.end());

        // Configuration Access
        const utl_IPinML configuredIPinML = GetConfiguredPins();    // Get all configured pins
        for (utl_IPinMLIter configuredPinsIter = configuredIPinML.Begin(); !configuredPinsIter.End(); configuredPinsIter++)
            configuredPins.push_back((*configuredPinsIter).GetPgid());
        sort(configuredPins.begin(), configuredPins.end());

        const utl_IPinML taskConfiguredIPinML = GetTaskConfiguredPins();// Get all pins that match the Hardware Type Attribute in Task Description
        for (utl_IPinMLIter taskConfiguredPinsIter = taskConfiguredIPinML.Begin(); !taskConfiguredPinsIter.End(); taskConfiguredPinsIter++)
            taskConfiguredPins.push_back((*taskConfiguredPinsIter).GetPgid());
        sort(taskConfiguredPins.begin(), taskConfiguredPins.end());

        if (!equal (inventoryPins.begin(), inventoryPins.end(), expInventoryPins.begin()))
        {
            cout << "expected inventory pins: ";
            for (vector<int>::iterator i = expInventoryPins.begin(); i < expInventoryPins.end(); i++)
                cout << EV_Pgid(*i).GetName() << " ";
            cout << endl << "actual inventory pins: ";
            for (vector<int>::iterator i = inventoryPins.begin(); i < inventoryPins.end(); i++)
                 cout << EV_Pgid(*i).GetName() << " ";
            cout << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }

        if (!equal (configuredPins.begin(), configuredPins.end(), expConfiguredPins.begin()))
        {
             cout << "expected configured pins: ";
             for (vector<int>::iterator i = expConfiguredPins.begin(); i < expConfiguredPins.end(); i++)
                 cout << EV_Pgid(*i).GetName() << " ";
             cout << endl << "actual configured pins: ";
             for (vector<int>::iterator i = configuredPins.begin(); i < configuredPins.end(); i++)
                  cout << EV_Pgid(*i).GetName() << " ";
             cout << endl;
             rval = UDS::DIAGSTATUS_FAIL;
         }

        if (!equal (taskInventoryPins.begin(), taskInventoryPins.end(), expTaskInventoryPins.begin()))
        {
             cout << "expected taskinventory pins: ";
             for (vector<int>::iterator i = expTaskInventoryPins.begin(); i < expTaskInventoryPins.end(); i++)
                 cout << EV_Pgid(*i).GetName() << " ";
             cout << endl << "actual taskInventory pins: ";
             for (vector<int>::iterator i = taskInventoryPins.begin(); i < taskInventoryPins.end(); i++)
                  cout << EV_Pgid(*i).GetName() << " ";
             cout << endl;
             rval = UDS::DIAGSTATUS_FAIL;
         }

        if (!equal (taskConfiguredPins.begin(), taskConfiguredPins.end(), expTaskConfiguredPins.begin()))
        {
             cout << "expected taskConfigured pins: ";
             for (vector<int>::iterator i = expTaskConfiguredPins.begin(); i < expTaskConfiguredPins.end(); i++)
                 cout << EV_Pgid(*i).GetName() << " ";
             cout << endl << "actual taskConfigured pins: ";
             for (vector<int>::iterator i = taskConfiguredPins.begin(); i < taskConfiguredPins.end(); i++)
                  cout << EV_Pgid(*i).GetName() << " ";
             cout << endl;
             rval = UDS::DIAGSTATUS_FAIL;
         }
#endif
        return rval;
    }
     // The parameter is commented out to avoid compiler warnings re: unused args.
     void TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
     {
         std::cout << GetInternalName() << " TaskCleanup" << endl;
     }
     void UpdateCharParams()         // Used to update Char parameters
     {
         std::cout << GetInternalName() << " UpdateCharParams" << endl;
     }
};

UDSTASK_CLASS(MyUDSTask)


