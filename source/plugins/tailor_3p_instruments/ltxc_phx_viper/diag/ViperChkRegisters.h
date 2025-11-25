// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperChkRegisters.h
// Description: ViperChkRegisters DCV header file
//

#pragma once

#include "ViperBase.h"
#include "../adriver/include/Viper.h"
#include "../adriver/include/ViperDiag.h"


class ViperChkRegisters : public ViperBase
{
    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

    void CheckVDDSRegWrite(PinM& vipPin, LTXC::VIPER_DDS_ENUM reg, unsigned short data, unsigned short mask, unsigned short wenable, unsigned int testID, int slot, int chan);
    void CheckVDDSRegWriteReadInstData(PinM& vipPin, LTXC::VIPER_DDS_ENUM instreg, unsigned short instdata, unsigned short data0, unsigned short data1, unsigned short data2, unsigned short data3, unsigned int testID, int slot, int chan);
    void CheckVTHATRegWrite(PinM& vipPin, LTXC::VIPER_WAVEG_ENUM reg, unsigned short data, unsigned short mask, unsigned short wenable, unsigned int testID, int slot, int chan);

    void CheckVDDSRegRead(PinM& vipPin, LTXC::VIPER_DDS_ENUM reg, unsigned short data, unsigned short mask, unsigned int testID, int slot, int chan);
    void CheckVTHATRegRead(PinM& vipPin, LTXC::VIPER_WAVEG_ENUM reg, unsigned short data, unsigned short mask, unsigned int testID, int slot, int chan);


};
