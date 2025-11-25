// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkCleanup.cpp
// Description: ViperChkCleanup DCV source file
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

#include "ViperChkCleanup.h"
#include "ViperGnuPlot.h"
//#include "GNUplotSV.h"


using namespace std;
using namespace LTXC;
using namespace DCVAPI;
using namespace DLOG;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void ViperChkCleanup::InitParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("InitParams", "Begin");

   VIPER_TRACE("InitParams", "End");
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void ViperChkCleanup::TaskSetup(const utl_IPinML& ipins)
{
    VIPER_TRACE("TaskSetup", "Begin");

    if( !GetTaskParameter("StartTestID", StartTestID, StartTestID)) cout<<"Internal Error: Task Parameter StartTestID not found, defaulting to " << StartTestID << endl;
    VIPER_TRACE("StartTestID", StartTestID);

    VIPER_TRACE("TaskSetup", "End");
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus ViperChkCleanup::Execute(const utl_IPinML& ipins)
{
    VIPER_TRACE("Execute", "Begin");

   if (SetupTaskPassed == false) return(DIAGSTATUS_FAIL);
   TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status

   // test Title
   VIPER_TRACE("StartTestID", StartTestID);
   VIPER_TRACE("EndTestID", EndTestID);
   DLOG::DLogTestTitle( "ViperChkCleanup", StartTestID, EndTestID);

   // Do cleanup items

   // Datalog something to pass
   DLOG_SCALE_ENUM displayScaling = DLOG_SCALE_NONE;
   DLOG_UNIT_ENUM baseUnit = DLOG_UNIT_NONE;
   char comment[100] = "ViperChkCleanup";
   TaskPassed &= DLOG::DLog ( 0,  0, 1, 999, 999, 999, 999, displayScaling, baseUnit, comment); // numDigits = -1, stdfRatio = STDF_RATIO_LINEAR

    // Trace
   VIPER_TRACE("TaskPassed", TaskPassed);
   VIPER_TRACE("Execute", "End");

    return( TaskPassed ? DIAGSTATUS_PASS : DIAGSTATUS_FAIL );
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void ViperChkCleanup::TaskCleanup(const utl_IPinML& ipins)
{
   VIPER_TRACE("TaskCleanup", "Begin");

   VIPER_TRACE("TaskCleanup", "End");

}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void ViperChkCleanup::UpdateCharParams(const utl_IPinML& ipins)
{
   VIPER_TRACE("UpdateCharParams", "Begin");

   VIPER_TRACE("UpdateCharParams", "End");

}

