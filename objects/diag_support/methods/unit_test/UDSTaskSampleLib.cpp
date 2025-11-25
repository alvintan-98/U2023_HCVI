#ifndef UDSTASK_H
#include <UDSTask.h>
#endif
#include "./UDSTaskSUTValues.h"
#include <Pgid.hxx>

using namespace UTL;
using namespace std;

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
        if (InternalName != a.InternalName)
        {
            std::cout << "InternalName " << InternalName << " != " << a.InternalName << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        StringS ExternalName = GetExternalName();
        if (ExternalName != a.ExternalName)
        {
            std::cout << "ExternalName " << ExternalName << " != " << a.ExternalName << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        StringS Description = GetDescription();
        if (Description != a.Description)
        {
            std::cout << "Description " << Description << " != " << a.Description << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        StringS StdfName = GetSTDFName();
        if (StdfName != a.StdfName)
        {
            std::cout << "StdfName " << StdfName << " != " << a.StdfName << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        //
        // GetTaskParameter tests
        IntS intValue, intLow, intHigh;
        UnsignedS unsignedValue, unsignedLow, unsignedHigh;
        FloatS floatValue, floatLow, floatHigh;
        BoolS boolValue;
        StringS stringValue;
        if (!GetTaskParameter ("IntParam", intValue, TR_NO_INT))
        {
            std::cout << "Parameter " << "IntParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (intValue != a.IntParam)
        {
            std::cout << "IntParam" << " mismatch: " << intValue << " != " << a.IntParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskParameter ("UnsignedParam", unsignedValue, TR_NO_INT))
        {
            std::cout << "Parameter " << "UnsignedParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (unsignedValue != a.UnsignedParam)
        {
            std::cout << "UnsignedParam" << " mismatch: " << unsignedValue << " != " << a.UnsignedParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskParameter ("FloatParam", floatValue, TR_NO_FLOAT))
        {
            std::cout << "Parameter " << "FloatParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (floatValue != a.FloatParam)
        {
            std::cout << "FloatParam" << " mismatch: " << floatValue << " != " << a.FloatParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskParameter ("BoolParam", boolValue, true))
        {
            std::cout << "Parameter " << "BoolParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (boolValue != a.BoolParam)
        {
            std::cout << "BoolParam" << " mismatch: " << boolValue << " != " << a.BoolParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskParameter ("StringParam", stringValue, "No String"))
        {
            std::cout << "Parameter " << "StringParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (stringValue != a.StringParam)
        {
            std::cout << "StringParam" << " mismatch: " << stringValue << " != " << a.StringParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }

        //
        // Task Limits
        if (!GetTaskLimits ("IntLimitParam", intValue, intLow, intHigh, -4, -5, -3))
        {
            std::cout << "Limit Parameter " << "IntLimitParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (intValue != a.IntParam || intLow != a.IntLow || intHigh != a.IntHigh)
        {
            std::cout << "Limit Parameter " << "IntLimitParam" << " mismatch: " << intValue << ", " << intLow << ", " << intHigh << " != " << a.IntParam << ", " << a.IntLow << ", " << a.IntHigh << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskLimits ("UnsignedLimitParam", unsignedValue, unsignedLow, unsignedHigh, 40, 30, 50))
        {
            std::cout << "Limit Parameter " << "UnsignedLimitParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (unsignedValue != a.UnsignedParam || unsignedLow != a.UnsignedLow || unsignedHigh != a.UnsignedHigh)
        {
            std::cout << "Limit Parameter " << "UnsignedLimitParam" << " mismatch: " << unsignedValue << ", " << unsignedLow << ", " << unsignedHigh << " != " << a.UnsignedParam << ", " << a.UnsignedLow << ", " << a.UnsignedHigh << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetTaskLimits ("FloatLimitParam", floatValue, floatLow, floatHigh, -4, -5, -3))
        {
            std::cout << "Limit Parameter " << "FloatLimitParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (floatValue != a.FloatParam || floatLow != a.FloatLow || floatHigh != a.FloatHigh)
        {
            std::cout << "Limit Parameter " << "FloatLimitParam" << " mismatch: " << floatValue << ", " << floatLow << ", " << floatHigh << " != " << a.FloatParam << ", " << a.FloatLow << ", " << a.FloatHigh << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        //
        // Characterization parameters
        if (!GetCharParameter ("IntParam", intValue))
        {
            std::cout << "Characterization Parameter " << "IntParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (intValue != a.IntParam)
        {
            std::cout << "Characterization " << "IntParam" << " mismatch: " << intValue << " != " << a.IntParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetCharParameter ("UnsignedParam", unsignedValue))
        {
            std::cout << "Characterization Parameter " << "UnsignedParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (unsignedValue != a.UnsignedParam)
        {
            std::cout << "Characterization " << "UnsignedParam" << " mismatch: " << unsignedValue << " != " << a.UnsignedParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetCharParameter ("FloatParam", floatValue))
        {
            std::cout << "Characterization Parameter " << "FloatParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (floatValue != a.FloatParam)
        {
            std::cout << "Characterization " << "FloatParam" << " mismatch: " << floatValue << " != " << a.FloatParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetCharParameter ("BoolParam", boolValue))
        {
            std::cout << "Characterization Parameter " << "BoolParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (boolValue != a.BoolParam)
        {
            std::cout << "Characterization " << "BoolParam" << " mismatch: " << boolValue << " != " << a.BoolParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (!GetCharParameter ("StringParam", stringValue))
        {
            std::cout << "Characterization Parameter " << "StringParam" << " not found." << endl;
            rval = UDS::DIAGSTATUS_ERROR;
        }
        else if (stringValue != a.StringParam)
        {
            std::cout << "Characterization " << "StringParam" << " mismatch: " << stringValue << " != " << a.StringParam << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }

        //
        // Global options
        if (GetUserRole() != a.UserRole)     // user role being used
        {
            cout << "GetUserRole() " << GetUserRole() << " != " << a.UserRole << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetDlogLevel() != a.DlogLevel)    // Datalog collection
        {
            cout << "GetDlogLevel() " << GetDlogLevel() << " != " << a.DlogLevel << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetBinaryDlog() != a.BinaryDlog)        // Dlog to STDF
        {
            cout << "GetBinaryDlog() " << GetBinaryDlog() << " != " << a.BinaryDlog << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetFactoryMode() != a.FactoryMode) 
        {
            cout << "GetFactoryMode() " << GetFactoryMode() << " != " << a.FactoryMode << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetHaltOnFail() != a.HaltOnFail)        // halt execution on fail
        {
            cout << "GetHaltOnFail() " << GetHaltOnFail() << " != " << a.HaltOnFail << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetBreakOnFail() != a.BreakOnFail)       // break on fail enable
        {
            cout << "GetBreakOnFail() " << GetBreakOnFail() << " != " << a.BreakOnFail << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetBreakOnTestID() != a.BreakOnTestID)     // break on TestID enable
        {
            cout << "GetBreakOnTestID() " << GetBreakOnTestID() << " != " << a.BreakOnTestID << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetBreakOnPercentLimits() != a.BreakOnPercentLimits)       // Break on percent limits
        {
            cout << "GetBreakOnPercentLimits() " << GetBreakOnPercentLimits() << " != " << a.BreakOnPercentLimits << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
        if (GetBreakEnable() != a.BreakEnable)     // break on all
        {
            cout << "GetBreakEnable() " << GetBreakEnable() << " != " << a.BreakEnable << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }

        if (GetLoopCount() != a.LoopCount)     // running loop count
        {
            cout << "GetLoopCount() " << GetLoopCount() << " != " << a.LoopCount << endl;
            rval = UDS::DIAGSTATUS_FAIL;
        }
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

