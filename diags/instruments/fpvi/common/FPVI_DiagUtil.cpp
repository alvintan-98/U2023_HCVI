/**************************************************************************
 * (c) Copyright 2023-2023, Cohu, Inc.                                    *
 *   This computer program includes Confidential, Proprietary Information *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in        *
 *   writing by Cohu, you have no license to use or exploit this          *
 *   program, and all use, disclosure, and/or reproduction is prohibited  *
 *   unless authorized in writing by an officer of Cohu.                  *
 *   All Rights Reserved.                                                 *
 **************************************************************************/
///////////////////////////////////////////////////////////////////////////
//
// Module: FPVI_DiagUtil.cpp
//
// Purpose: Utility functions for use by FPVI diags.
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "FPVI_DiagUtil.h"
#include "dev/PinGroupFilter.h"
#include "dev/PinSupport.h"

//#define FPVI_DEBUG
#ifdef FPVI_DEBUG
static int showDebug(1);
#else
static int showDebug(0);
#endif

using namespace LTXC;
using namespace UTL;
using namespace DCVAPI;

namespace {

    int instrRelId2RelChannelId(int const instrRelId)
    {
        return (instrRelId >= 0) ? (instrRelId + 1) : FPVI_DcvUtil::INVALID;
    }
}
// ---------------------------------------------------------------------------
void FPVI_DcvUtil::getAPins(const utl_IPinML &iPins, PinML &viAPins, utl_IPinML &viAiPins)
{
    std::vector<int> pinVector;
    int pinArray[8] = {0,1,2,3,4,5,6,7};
    int size = sizeof(pinArray)/sizeof(pinArray[0]);
    for(int i = 0; i <= size-1; i++) {
        pinVector.push_back(pinArray[i]);
    }
    PinGroupFilter filtGrpVi(iPins, pinVector);

    viAiPins = filtGrpVi.PinMLGroup();

    viAPins = UTL_GetPinMLFromPgid(viAiPins.GetPgid());
    if (showDebug) {
        std::cout << "viAPins: " << viAPins << std::endl;
        for (int i=0; i<size; ++i)
            std::cout << "pinArray[" << i << "]=" << pinArray[i] << std::endl;
    }
}
// ---------------------------------------------------------------------------
int FPVI_DcvUtil::getRelChannelId(const int instrRelId)
{
    if (instrRelId < 0) return INVALID;
    return instrRelId2RelChannelId(instrRelId);
}
// ---------------------------------------------------------------------------
