#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/


#include "DCVBase.h"


class SDU_Cleanup : public DCVBase
{
   virtual void InitParams() {};               // Used to initialize Task data
   virtual void TaskSetup() {};                // Hardware setup
   virtual void TaskCleanup(bool) {}; // Hardware teardown
   virtual void DCVTaskExecute();           // Used to execute a Task
   virtual void UpdateCharParams() {};         // Used to update Char parameter
};

UDSTASK_CLASS(SDU_Cleanup)

