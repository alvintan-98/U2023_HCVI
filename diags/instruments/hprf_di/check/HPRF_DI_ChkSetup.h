// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved

#pragma once

#include "dev/DcvTaskBase.h"


class HPRF_DI_ChkSetup : public LTXC::DCVAPI::DcvTaskBase
{
    void InitParams(const utl_IPinML& pins);                    // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML&);                          // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);  // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& iPins);                  // Cleanup hardware setup
    
    void UpdateCharParams(const utl_IPinML& iPins);             // Used to update Char parameters

     
};
