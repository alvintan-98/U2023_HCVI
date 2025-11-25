/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#ifndef TESTPROG_HXX
#include <TestProg.hxx>
#endif
#ifndef UDSTASK_H
#endif
#ifndef UDIAGS_CONTROLLAYER_H
#endif
#ifndef UTL_UDSTaskDescription_H
#include <UTL_UDSTaskDescription.h>
#endif
#include <unit_test/LtxSutMacros.h>
#include "./UDSDiagSupportValues.h"
#include <DiagAdapterBoardGen.h>
#include <Device.hxx>

using namespace UDS;
const char *taskName = "DiagSampleTask";

TEST(UDSTaskTest)
{
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (!globalTaskList)
        return;
    UTL_UDSTaskDesc *taskDesc = globalTaskList->GetTaskDesc(taskName);
    if (!taskDesc)
        return;
    int taskIndex = taskDesc->GetTaskDescIndex();
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();
    controlLayer->Initialize(taskIndex);
    controlLayer->ExecuteTask(taskIndex);
    int status = controlLayer->GetTaskStatus(taskIndex);
    CHECK_EQUAL (status, DIAGSTATUS_DONE);

}

bool Setup()
{
    UTLDiagAdapterBoardAutogen();
    Loadboard *lb = (Loadboard *) EV_CURTP->GetActiveLoadboard();
    if (!lb)
        return false;
    lb->Execute();

    setenv ("LTXC_DIAG_PATH", "/vobs/objects/models/model_support/unit_test", 1);
    // Add some tasks to the global task list
    UTL_UDSGlobalTaskList *globalTaskList = EV_CURTP->GetUDSGlobalTaskList();
    if (!globalTaskList)
        return false;
    globalTaskList->AddTaskDesc((bool)a.IsGroup, (const char *)a.InternalName, (const char *)a.Parent, (const char *)a.SourceLibrary, (const char *)a.ClassName);
    UTL_UDSTaskDesc *taskDesc = globalTaskList->GetTaskDesc(taskName);
    if (!taskDesc)
        return false;
    taskDesc->EnableTask();
    taskDesc->SetExternalName(a.ExternalName);
    taskDesc->SetDescription(a.Description);
    taskDesc->SetOrder(a.Order);
    taskDesc->SetHardwareTypeStr(a.HardwareType);
    taskDesc->SetStdfName(a.StdfName);
    bool rval = true;
    rval &= taskDesc->AddTaskParameter("IntParam", (int)a.IntParam, "Sample Int Parameter");
    rval &= taskDesc->AddTaskParameter("UnsignedParam", (unsigned int)a.UnsignedParam, "Sample Unsigned Parameter");
    rval &= taskDesc->AddTaskParameter("FloatParam", (double)a.FloatParam, "Sample Float Parameter");
    rval &= taskDesc->AddTaskParameter("BoolParam", (bool)a.BoolParam, "Sample Bool Parameter");
    rval &= taskDesc->AddTaskParameter("StringParam", (const char *)a.StringParam, "Sample String Parameter");
    rval &= taskDesc->AddTaskLimits ("IntLimitParam", (int)a.IntParam, (int)a.IntLow, (int)a.IntHigh, (int)a.IntCond, "Sample Int Limit");
    rval &= taskDesc->AddTaskLimits ("UnsignedLimitParam", (unsigned int)a.UnsignedParam, (unsigned int)a.UnsignedLow, (unsigned int)a.UnsignedHigh, (unsigned int)a.UnsignedCond, "Sample Unsigned Limit");
    rval &= taskDesc->AddTaskLimits ("FloatLimitParam", (double)a.FloatParam, (double)a.FloatLow, (double)a.FloatHigh, (double)a.FloatCond, "Sample Float Limit");
    UDIAGS_ControlLayer *controlLayer = UDIAGS_ControlLayer::GetUDIAGS_ControlLayer();

    UTL::PinML configuredPins("Slot0_DP_0+Slot0_DP_1");
    if (controlLayer)
	controlLayer->SetConfiguredPins(configuredPins);

    // global options
    UTL_UDSGlobalOptions *global = EV_CURTP->GetUDSGlobalOptions();
     if (global)
     {
         global->SetUserRole(a.UserRole);
         global->SetDlogLevel(a.DlogLevel);    // Datalog collection
         if (a.BinaryDlog)
             global->EnableBinaryDlog();        // Dlog to STDF
         else
             global->DisableBinaryDlog();        // Dlog to STDF
         global->SetFactoryMode(a.FactoryMode);   // factory mode
         global->SetHaltOnFail(a.HaltOnFail);        // halt execution on fail
         global->SetBreakEnable(a.BreakEnable);       // Break on all
         global->SetBreakOnFail(a.BreakOnFail);       // break on fail enable
         global->SetBreakOnTestID(a.BreakOnTestID);     // break on TestID 
         global->SetBreakOnPercentLimits(a.BreakOnPercentLimits);  // break on percent limits
         global->SetLoopCount(a.LoopCount);     // running loop count
     }

    return rval;
}

SIMPLE_RUN_ALL_WITH_SETUP(Setup)           
