#pragma once
/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "Unison.h"
#include "genericDlog.h"

/// A name space to differentiate between vendors
namespace LTXC {

class ThorDlog : public DCV::GenericDlog
{
public:
    static TMResultM AccumulateResults(TMResultM &testResult, const TMResultM newResult);
    static TMResultM Value(
        const int testID,
        const PinML& pins,
        const FloatM& testValue,
        const FloatM& lowLimit,
        const FloatM& highLimit,
        const StringS& units,
        const StringS& comment,
        const StringS& failBin);
    static void Text(const StringS& str);
};

}; // namespace LTXC 
