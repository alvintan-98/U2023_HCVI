#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <UnisonDiag.h>

#include "RFCommonFunctions.h"


namespace REDDRAGONFunctions
{
    // Get slot BitMask for requested instrument. If no slots exist, an empty Bitmask is returned.
    LTXC::Cosmos::BitMask const &GetDigSlots(StringS const &hwType);

    // Call back function the Maps the Focused Frequency File to One Port Per Module
    // This MapFFFToOnePortPerModule& is an argument to pREDDRAGONCalObj->GetPortList(...)
    fffMap MapFFFToFirst16Ports(fffMap origMap);
    fffMap MapFFFToOnePortPerModule(fffMap origMap);
    fffMap MapFFFToOnePortPerBrick(fffMap origMap);
    fffMap MapFFFToOnePortPerBrickRemoveBelow600MHzAbove8500MHz(fffMap origMap);
    fffMap MapFFFToOnePortPerSystemRemoveBelow600MHzAbove8500MHz(fffMap origMap);
    fffMap MapFFFToOnePortPerSystemRemoveBelow600MHzAbove10600MHz(fffMap origMap);
    fffMap MapFFFRemoveAboveMaxSourceFreq(fffMap origMap);
    fffMap MapFFFRemoveNonRD6Ports(fffMap origMap);
    
} // namespace REDDRAGONFunctions
