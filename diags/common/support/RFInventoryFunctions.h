#pragma once

#include<UnisonDiag.h>

namespace RFFunctions
{

    //-------------------------------------------------------------------------------------------------
    // Prerequisites:
    // 1) RFInitialize
    void Inventory();
    void dlogGeneratorInfo();
    PinM getFirstPinForBrick(int brickNum);

} // namespace RFFunctions
