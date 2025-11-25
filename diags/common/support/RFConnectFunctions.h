#pragma once

#include<UnisonDiag.h>

#include"RFCommonFunctions.h"

//namespace RFFunctions
//{

    // Manual Prompt APIs - Loadboard power must be on
    void RFManualLBSetLCDNumber (UTL::PinM i2cpin, UTL::IntS number);
    void RFManualLBSetPBR (UTL::PinM i2cPin, UTL::BoolS on);
    UTL::BoolS RFManualLBListenButton (UTL::PinM i2cPin, UTL::IntS timeout);

//}
