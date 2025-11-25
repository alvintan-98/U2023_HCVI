#pragma once
/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: HCVI_Rail.h
//
// Purpose: Checks that the initialize, config, and programmable rails of each channel work within the expected ranges.
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "vi/diag/VI.h"

class utl_IPinML;

// ---------------------------------------------------------------------------
class HCVI_Rail : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& iPins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&) {};
private:
    struct railStruct
    {
        double posRailV;
        double negRailV;
        UTL::VI_RAILS_MODE railMode;

        // Constructor
        railStruct(
            double posRailV,
            double negRailV,
            UTL::VI_RAILS_MODE railMode) :
        posRailV(posRailV),
        negRailV(negRailV),
        railMode(railMode)
        {}
    };
};
