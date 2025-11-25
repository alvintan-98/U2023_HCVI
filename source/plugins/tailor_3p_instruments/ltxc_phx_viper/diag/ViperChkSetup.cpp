// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkSetup.cpp
// Description: ViperChkSetup DCV source file
//

#include "dev/DcvTaskBase.h"
#include "dev/TaskFactory.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "dev/PinSupport.h"
#include "Unison.h"

#include "UnisonIncludeDiag.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"

#include "ViperChkSetup.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"

using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkSetup::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkSetup::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    // Char Params
    CP_ViperTrace = ViperTrace;
    if( !GetCharParameter ("CP_ViperTrace", CP_ViperTrace) ) cout<<"Internal Error: Characaterization Parameter CP_ViperTrace not found, defaulting to " << CP_ViperTrace << endl;
    ViperTrace = CP_ViperTrace; // Static variable available to all tasks, This overrides ViperTrace set by Environmental variable "VIPER_TRACE" with "setenv VIPER_TRACE"

    CP_ExpandedDatalog = false;
    if( !GetCharParameter ("CP_ExpandedDatalog", CP_ExpandedDatalog) ) cout<<"Internal Error: Characaterization Parameter CP_ExpandedDatalog not found, defaulting to " << CP_ExpandedDatalog << endl;
    ExpandedDatalog = CP_ExpandedDatalog; 
    VIPER_TRACE("CP_ExpandedDatalog", CP_ExpandedDatalog);
    VIPER_TRACE("ExpandedDatalog;", ExpandedDatalog); // Static variable available to all tasks

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID) ) cout<<"Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;;
    VIPER_TRACE("StartTestID", StartTestID);

    CP_Slot = 0;
    if(!GetCharParameter("CP_Slot", CP_Slot)) cout << "Internal Error: Characaterization Parameter CP_Slot not found, defaulting to " << CP_Slot << endl;
    SelectedSlot = CP_Slot;
    VIPER_TRACE("CP_Slot", CP_Slot);
    VIPER_TRACE("SelectedSlot", SelectedSlot);

    CP_Channel = 0;
    if(!GetCharParameter("CP_Channel", CP_Channel)) cout << "Internal Error: Characaterization Parameter CP_Channel not found, defaulting to " << CP_Channel << endl;
    SelectedChannel = CP_Channel;
    VIPER_TRACE("CP_Channel", CP_Channel);
    VIPER_TRACE("SelectedChannel", SelectedChannel);


    // Other Setup Checks
    VIPER_TRACE("VIPER.Initialize();", "Call");
    VIPER.Initialize();
    VIPER_TRACE("VIPER.Initialize();", "Done");

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperChkSetup::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   SetupTaskPassed = false;
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // Get the carrier frequencies from xml
   TaskPassed &= GetViperFreqArray();

   // test Title
   VIPER_TRACE("StartTestID", StartTestID);
   VIPER_TRACE("EndTestID", EndTestID);
   DLOG::DLogTestTitle( "ViperChkSetup", StartTestID, EndTestID);

   // loop through pins
   PinML Pins = UTL_GetPinMLFromPgid(ipins.GetPgid()); 
   int numPins = Pins.GetNumPins();
   for (utl_IPinMLIter ipinIter = ipins.Begin(); !ipinIter.End(); ++ipinIter)
   {
       int slot    = (*ipinIter).GetBoardSlot();
       int channel = (*ipinIter).GetBoardChannel();

       // Check Channel
       int testINumber = GetDlogTestID( 0,0,0,0,0,0,0,0,channel);
       DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
       DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_NONE;
       char comment[100] = "ViperChkSetup Chan";
       TaskPassed &= DLOG::DLog ( testINumber,  slot, channel, channel, channel, channel, channel, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR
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
void ViperChkSetup::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkSetup::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}

