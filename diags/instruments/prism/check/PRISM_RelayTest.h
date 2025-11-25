#pragma once

/*************************************************************************\
* (c) Copyright 2018-2019, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PRISM_RelayTest.h
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "../common/PRISM_DiagUtil.h"

// ---------------------------------------------------------------------------

class PRISM_RelayTest : public LTXC::DCVAPI::DcvTaskBase
{
 public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins) ;
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);

    bool checkValidPins(const utl_IPinML& iPins);
    bool ThcforceAndMeasure(int slot, int chan, int testID,
                            bool measureOnSenseLines, char const *limitName, char const *comment,
                            bool mlf_to_gnd=false);
    bool thcLoopback(const utl_IPinML& iPins);
    bool mems(const utl_IPinML& iPins);

    bool DspForceAndMeasure(LTXC::Core::Resource const &evenChan,
                            LTXC::Core::Resource const &oddChan,
                            char const *wvfmName,
                            char const *limitName, char const *comment,
                            int nSamples, int &testID);
    bool calRelays(const utl_IPinML& iPins);

    bool DspForceAndMeasure(const utl_IPinML& iPins,
                            char const *wvfmName,
                            char const *limitName,
                            char const *comment,
                            int nSamples,
                            int testID);

    bool AwgForceDigMeasure(const utl_IPinML& iPins,
                            char const *awgWvfm,
                            char const *digWvfm,
                            char const *limitName,
                            PRISMDcvUtil::ddsRangeType attenSelect,
                            char const *comment,
                            int nSamples,
                            double freq,
                            double sampleRate,
                            int testID);

    bool DspForceAndMeasure(const utl_IPinML& iPins,
                            char const *wvfmName,
                            char const *limitName,
                            PRISMDcvUtil::digRangeType gainSelect,
                            char const *comment,
                            int nSamples,
                            int testID);

    bool digVcmPath(const utl_IPinML& iPins);

    bool srcVcmPath(const utl_IPinML& iPins);

    bool srcAttenuator(const utl_IPinML& iPins);
    
    bool altPin(const utl_IPinML& iPins);
};

// ---------------------------------------------------------------------------
