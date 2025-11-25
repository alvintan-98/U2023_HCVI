#pragma once
/*************************************************************************\
* (c) Copyright 2022-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/
// UTL::ExecuteEngine
#include "TestContext.h"

namespace UTL 
{
    class ExecuteEngine { // A stack based object that manages the test execution.
        TestContext &_testContext;
        bool _hasReleased;
    public:
        ExecuteEngine(TestContext&);
        ~ExecuteEngine();

        void setup(); // Performs final / re-arming setup of the testContext for test execution. 
        bool reExecute(); // Query to determine if system needs test to re-execute for datalog / tool (debug) support.
        bool userExecution(); // Incase of reExecution, informs user this execution is to be processed for test results.
        bool getStatus(TestStatusList&);
        void release();

        ExecuteEngine(const ExecuteEngine&) = delete; // No copies
        ExecuteEngine &operator=(const ExecuteEngine&) = delete; // No assignment
    };
}
