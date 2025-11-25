/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// Description: REDDRAGON DCV source file
#pragma once

#include "REDDRAGONBase.h"

class PortModuleIFCircuit: public REDDRAGONBase
{
    RF_AUTOCAL_TYPE AutoCalLBType;
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();           // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

    //Port module Tasks
    void CheckDSA7();
    void CheckFilter();
    void CheckDiplexer();

    void GetIFCircuitValues(double& dsaGenLevel);
    void GetDigFilterValues(double& sampleRate, unsigned int& numSamples, StringS &DigType);
    void GetDigDiplexerValues(double& sampleRate, unsigned int& numSamples, StringS &DigType);
};

