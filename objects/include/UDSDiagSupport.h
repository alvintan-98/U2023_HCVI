/////////////////////////////////////////////////////////////////////////////////////////////
// DiagSupportLib - library to support porting legacy diags into the unison diag
// environment. 
// 
// This class exists to give legacy diagnostics access to the diag
// task list in shared memory WITHOUT having to link in a bunch of unison structures
// that might cause issues with compilation, linking, namespace collisions, etc.
// 
// Note: The other include files from model support are all in UTL_ModelSupport.h
// this file, however, serves a different purpose and should not be included.
#ifndef UDSDIAGSUPPORT_H
#define UDSDIAGSUPPORT_H
#include <vector>
#include <string>

#include "UDSDiagSupportConstants.h"
#include "dev/DcvApiDiagSupport.h"

// Forward declaration
struct evR_DiagLoopDef;

class utl_IPinML;

class DiagSupportLib : public LTXC::DCVAPI::DiagSupportAPI
{
    public:

    // return slot number for first pin in pinlist

     static UDS::DiagRoles GetUserRole();     // user role being used
     static UDS::DlogLevel GetDlogLevel();    // Datalog collection
     static bool GetBinaryDlog();        // Dlog to STDF
     static bool GetHaltOnFail();        // halt execution on fail
     static bool GetBreakOnFail();       // break on fail enable
     static bool GetBreakOnTask();       // is current task break on task enable?
     static std::string GetBreakOnTestID();     // break on TestID number
     static bool GetBreakEnable();         // breakEnable On/off
     static double GetBreakOnPercentLimits(); // break when measurement value is > the percentage value
     static unsigned GetLoopCount();     // running loop count

     static void LaunchDiagBreakTool(const char *bpText, const evR_DiagLoopDef *loopDefs=NULL, const int& loopSize=0);

     //NOTE: The pin group is being returned as an int so we don't
     //have any enVision/UTL types defined in the class interface.
     //The conversion back to the desired pin type is made by the
     static int  GetTaskTestPins();      // Get task pins for current HW type

     static bool GetBoolOpVar(const char *Name );

     /// \brief Return the dash number (i.e. part number suffix) associated
     /// with the last fingerboard matched by \a DiagSupportAPI::rightFingerBoard.
     /// Note that fingerDashNum is a protected data member in the base class,
     /// so rightFingerBoard() can set the value.
     /// \return            - dash number as integer
     static int getFingerDashNum() { return(fingerDashNum); }

     /// \brief Access to UDSTask::GetInventoryPins:  get all pins in
     /// inventory, regardless of SMC+ user selection.
     static const utl_IPinML GetInventoryPins();
     /// \brief Access to UDSTask::GetInventoryPins:  get all pins that match
     /// the Hardware Type Attribute in Task Description, regardless of SMC+
     /// user selection.
     static const utl_IPinML GetTaskInventoryPins();
     /// \brief Access to UDSTask::GetConfiguredPins:  all pins selected by
     /// SMC+ user, regardless of hwtype.
     static const utl_IPinML GetConfiguredPins();
     /// \brief Access to UDSTask::GetTaskConfiguredPins:  all pins selected by
     /// SMC+ user, for the current task hardware hwtype.
     static const utl_IPinML GetTaskConfiguredPins();

};

#endif
