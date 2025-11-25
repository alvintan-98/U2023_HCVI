// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalSetup.cpp
// Description: ViperCalSetup DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalSetup.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalSetup::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalSetup::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    // Char Params
    CP_ViperTrace = ViperTrace;
    if( !GetCharParameter ("CP_ViperTrace", CP_ViperTrace) ) cout<<"Internal Error: Characaterization Parameter CP_ViperTrace not found, defaulting to " << CP_ViperTrace << endl;
    ViperTrace = CP_ViperTrace; // This overrides ViperTrace set by Environmental variable "VIPER_TRACE" with "setenv VIPER_TRACE"

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID))   cout<<"Internal Error: Characaterization Parameter CP_ViperTrace not found, defaulting to " << CP_ViperTrace << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    // Other Srtup
    ConfigureCalObject(VIPER_DIAG_TYPE_CAL);

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalSetup::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   SetupTaskPassed = false;
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // Get the carrier frequencies from xml
   TaskPassed &= GetViperFreqArray();

   // test Title
   VIPER_TRACE("StartTestID", StartTestID);
   VIPER_TRACE("EndTestID", EndTestID);
   DLOG::DLogTestTitle( "ViperCalSetup", StartTestID, EndTestID);

   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid()); 
   int numPins = Pins.GetNumPins();
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
       int slot    = (*ipinIter).GetBoardSlot();
       int channel = (*ipinIter).GetBoardChannel();

       // Test Pin

       // Determine Value
       double value = 0.1;
       VIPER_TRACE("value", value);

       // Get Limits
       char limitName[100] = "ViperCalSetupLimit";
       double expected = 0.0; 
       double loLimit = -1.0;
       double hiLimit = +1.0;
       GetTaskLimits( limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit );
       char baseLimitName[100] = "ViperCalSetupLimit";
       double xVal = 23.7;
       //GetPWLTaskLimits( limitName, xVal, expected, loLimit, hiLimit, expected, loLimit, hiLimit );

       // Datalog
       int testINumber = GetDlogTestID( 0,0,0,0,0,7,0,0,channel);
       DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
       DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_VOLT;
       char comment[100] = "ViperCalSetup Description";
       TaskPassed &= DLOG::DLog ( testINumber,  slot, channel, value, expected, loLimit, hiLimit, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
   }

   // SetupTaskPassed
   if(  TaskPassed)
   {
       SetupTaskPassed = true;
   }

    // Trace
   VIPER_TRACE("TaskPassed", TaskPassed); 
   VIPER_TRACE("SetupTaskPassed", SetupTaskPassed); 
   VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalSetup::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   // save cal file
   CalObj->Save(true, CalPassed, true);

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalSetup::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}

