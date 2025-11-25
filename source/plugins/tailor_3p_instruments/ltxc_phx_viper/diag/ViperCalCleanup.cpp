// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalCleanup.cpp
// Description: ViperCalCleanup DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "ViperCalCleanup.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"


using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperCalCleanup::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperCalCleanup::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    GetTaskParameter("StartTestID", StartTestID, StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperCalCleanup::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   DLOG::DLogTestTitle( "ViperCalCleanup", StartTestID, EndTestID);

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
       char limitName[100] = "ViperCalCleanupLimit";
       double expected = 0.0; 
       double loLimit = -1.0;
       double hiLimit = +1.0;
       GetTaskLimits( limitName, expected, loLimit, hiLimit, expected, loLimit, hiLimit );
       char baseLimitName[100] = "ViperCalCleanupLimit";
       double xVal = 23.7;
       //GetPWLTaskLimits( limitName, xVal, expected, loLimit, hiLimit, expected, loLimit, hiLimit );

       // Datalog
       int testINumber = GetDlogTestID( 0,0,0,0,0,7,0,0,channel);
       DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_AUTO;
       DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_VOLT;
       char comment[100] = "ViperCalCleanup Description";
       TaskPassed &= DLOG::DLog ( testINumber,  slot, channel, value, expected, loLimit, hiLimit, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

   }
/*
   // plot
   ViperGnuPlot* pPlot = new ViperGnuPlot();
   double dataArray[11] = {10, 0.1,0.2,0.3,0.4,0.5,0.6,0.7,0.8,0.9,1.0};
   pPlot->SaveData( "dataFileName", dataArray );
   double xMin = 0.0;
   double xMax = 15.0;
   bool xlogscale = false;
   double yMin = 0.0;
   double yMax = 1.5;
   bool ylogscale = false;
   pPlot->PlotData( true, "dataFileName", "graphTitle", "xLabel", xMin, xMax, xlogscale, "yLabel", yMin, yMax, ylogscale, "dataTitle" );
   if( pPlot) delete( pPlot);
*/
    // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperCalCleanup::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperCalCleanup::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}

