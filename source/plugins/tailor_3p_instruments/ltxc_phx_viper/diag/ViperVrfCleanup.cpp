// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperVrfCleanup.cpp
// Description: ViperVrfCleanup DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperVrfCleanup.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperVrfCleanup::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperVrfCleanup::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    GetTaskParameter("StartTestID", StartTestID, StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperVrfCleanup::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle( "ViperVrfCleanup", StartTestID, EndTestID);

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
       char limitName[100] = "ViperVrfCleanupLimit";
       double expected = 0.0; 
       double loLimit = -1.0;
       double hiLimit = +1.0;
       GetTaskLimits( limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit );
       char baseLimitName[100] = "ViperVrfCleanupLimit";
       double xVal = 23.7;
       //GetPWLTaskLimits( limitName, xVal, expected, loLimit, hiLimit, expected, loLimit, hiLimit );

       // Datalog
       int testINumber = GetDlogTestID( 0,0,0,0,0,7,0,0,channel);
       DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
       DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_VOLT;
       char comment[100] = "ViperVrfCleanup Description";
       TaskPassed &= DLOG::DLog ( testINumber,  slot, channel, value, expected, loLimit, hiLimit, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

   }

    // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperVrfCleanup::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperVrfCleanup::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}

