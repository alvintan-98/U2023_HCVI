#pragma once

#include<UnisonDiag.h>

namespace RFFunctions
{

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) RFInitialize
    BoolS LoadboardOpen(BoolS openLB);

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) RFInitialize
    // 2) LoadboardOpen
    // 
    // Manual Prompt APIs - Loadboard power must be on
    void manualLBSetLCDNumber (UTL::PinM i2cpin, UTL::IntS number);
    void manualLBSetPBR (UTL::PinM i2cPin, UTL::BoolS on);
    UTL::BoolS manualLBListenButton (UTL::PinM i2cPin, UTL::IntS timeout);

} //namespace RFFunctions
