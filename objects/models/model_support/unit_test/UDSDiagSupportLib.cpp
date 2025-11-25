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
#ifndef UDSDIAGSUPPORT_H
#include <UDSDiagSupport.h>
#endif
#include "./UDSDiagSupportValues.h"
#include <Pgid.hxx>

#include <algorithm>

using namespace std;

bool DiagSupportInitParams ()
{
    bool rval = true;
    if (!DiagSupportLib::AddCharParameter(   // will return true if found
                                             "IntParam",        // name of parameter
                                             "Int characterization parameter",        // description of parameter
                                             (int)a.IntParam))   // what a clear in GUI will use
        rval = false;
    if (!DiagSupportLib::AddCharParameter(   // will return true if found
                                             "UnsignedParam",        // name of parameter
                                             "unsigned int characterization parameter",        // description of parameter
                                             (unsigned int)a.UnsignedParam))   // what a clear in GUI will use
        rval = false;

    if (!DiagSupportLib::AddCharParameter(   // will return true if found
                                             "FloatParam",        // name of parameter
                                             "float characterization parameter",        // description of parameter
                                             (double)a.FloatParam))   // what a clear in GUI will use
        rval = false;

    if (!DiagSupportLib::AddCharParameter(   // will return true if found
                                             "StringParam",        // name of parameter
                                             "string characterization parameter",        // description of parameter
                                             (const char *)a.StringParam))   // what a clear in GUI will use
        rval = false;

    if (!DiagSupportLib::AddCharParameter(   // will return true if found
                                             "BoolParam",        // name of parameter
                                             "boolean characterization parameter",        // description of parameter
                                             (bool)a.BoolParam))   // what a clear in GUI will use
        rval = false;
    return rval;
}

bool DiagSupportLibTest ()
{
     // GetTaskParameter tests
    bool rval = true;
     int intValue = 0;
     unsigned int unsignedValue = 0;
     double floatValue = 0;
     bool boolValue = false;
     const char* stringValue = NULL;
     if (!DiagSupportLib::GetTaskParameter ("IntParam", intValue, TR_NO_INT))
         rval = false;
     else if (intValue != a.IntParam)
         rval = false;
     if (!DiagSupportLib::GetTaskParameter ("UnsignedParam", unsignedValue, TR_NO_INT))
         rval = false;
     else if (unsignedValue != a.UnsignedParam)
          rval = false;
     if (!DiagSupportLib::GetTaskParameter ("FloatParam", floatValue, TR_NO_FLOAT))
         rval = false;
     else if (floatValue != a.FloatParam)
          rval = false;
     if (!DiagSupportLib::GetTaskParameter ("BoolParam", boolValue, true))
          rval = false;
     else if (boolValue != a.BoolParam)
          rval = false;
     if (!DiagSupportLib::GetTaskParameter ("StringParam", stringValue, "No String"))
           rval = false;
     else if (a.StringParam != stringValue)
          rval = false;
     //
     // Characterization parameters
     if (!DiagSupportLib::GetCharParameter ("IntParam", intValue))
         rval = false;
     else if (intValue != a.IntParam)
         rval = false;
     if (!DiagSupportLib::GetCharParameter ("UnsignedParam", unsignedValue))
         rval = false;
     else if (unsignedValue != a.UnsignedParam)
          rval = false;
     if (!DiagSupportLib::GetCharParameter ("FloatParam", floatValue))
         rval = false;
     else if (floatValue != a.FloatParam)
          rval = false;
     if (!DiagSupportLib::GetCharParameter ("BoolParam", boolValue))
          rval = false;
     else if (boolValue != a.BoolParam)
          rval = false;
     if (!DiagSupportLib::GetCharParameter ("StringParam", stringValue))
           rval = false;
     else if (a.StringParam != stringValue)
          rval = false;

     const char* extName = DiagSupportLib::GetExternalName();
     if (a.ExternalName != extName)
     {
         printf("ExternalName expect=%s, actual=%s\n", extName, (const char *)a.ExternalName);
         rval = false;
     }
     const char* desc = DiagSupportLib::GetDescription();
     if (a.Description != desc)
     {
         printf("Description expect=%s, actual=%s\n", desc, (const char *)a.Description);
         rval = false;
     }
     // expected values for get slots. This should match the slots in
     // the user_config file which are of the type specified in the
     // task's parameters.
     vector<int> expect_slots;
     expect_slots.push_back(0);
     sort (expect_slots.begin(), expect_slots.end());
     //
     // Slot numbers 
      vector<int> slots, slots2;
      if (DiagSupportLib::GetTargetLocation(slots))
      {
          sort (slots.begin(), slots.end());
          if (slots.size() != expect_slots.size() || !equal(expect_slots.begin(), expect_slots.end(), slots.begin()))
              rval = false;
      }
      else
          rval = false;

      slots2 = DiagSupportLib::GetSlotVector();
      sort (slots2.begin(), slots2.end());
      if (slots2.size() != expect_slots.size() || !equal(expect_slots.begin(), expect_slots.end(), slots2.begin()))
            rval = false;

      if (DiagSupportLib::GetSlotNumber() != 2)
          rval = false;
     //
     // Global Options
     if (DiagSupportLib::GetUserRole() != (UDS::DiagRoles)a.UserRole)
         rval = false;
     if (DiagSupportLib::GetDlogLevel() != (UDS::DlogLevel)a.DlogLevel)    // Datalog collection
         rval = false;
     if (DiagSupportLib::GetBinaryDlog() != a.BinaryDlog)        // Dlog to STDF
         rval = false;
     if (DiagSupportLib::GetFactoryMode() != a.FactoryMode)     // factory mode
         rval = false;
     if (DiagSupportLib::GetHaltOnFail() != a.HaltOnFail)        // halt execution on fail
         rval = false;
     if (DiagSupportLib::GetBreakOnFail() != a.BreakOnFail)       // break on fail enable
         rval = false;
     if (DiagSupportLib::GetBreakOnTestID() != (const char *)(a.BreakOnTestID))     // break on TestID enable
         rval = false;
     if (DiagSupportLib::GetBreakOnPercentLimits() != a.BreakOnPercentLimits)       // Break on %limit
         rval = false;
     if (DiagSupportLib::GetBreakEnable() != a.BreakEnable)     // break on all
         rval = false;

     if (DiagSupportLib::GetLoopCount() != a.LoopCount)     // running loop count
         rval = false;
     return rval;
}

class MyUDSTask : public UDS::UDSTask
{
     void InitParams()               // Used to initialize Task data
     {
         DiagSupportInitParams();
         std::cout << GetInternalName() << " InitParams" << endl;
     }
     void TaskSetup()                // Hardware setup
     {
         std::cout << GetInternalName() << " TaskSetup" << endl;
     }
     UDS::DiagStatus TaskExecute()        // Used to execute a Task
     {
         UDS::DiagStatus rval;
         std::cout << GetInternalName() << " TaskExecute" << endl;
         DiagSupportLib::SetSlotNumber(2);
         if (DiagSupportLibTest())
             rval = UDS::DIAGSTATUS_DONE;
         else
             rval = UDS::DIAGSTATUS_FAIL;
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

