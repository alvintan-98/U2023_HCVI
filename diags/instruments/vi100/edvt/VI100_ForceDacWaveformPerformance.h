#pragma once

/*************************************************************************\
* (c) Copyright 2024-2024, Cohu, Inc.                                     *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu, Inc.              *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: VI100_ForceDacWaveformPerformance.h
//
// Purpose:
//
// History:
//
//////////////////////////////////////////////////////////////////////////

#include "dev/DcvTaskBase.h"
#include "UnisonDriver.h"
#include "XDB/Phoenix/derived/registers/PHX_VI100.h"
#include "config/phx_vi100/VI100Globals.h"
//#include "support_lib/vi100/vi100UnitTestDebug.h"
#include "support_lib/vi100/config/vi100CommonUtil.h"
#include "support_lib/vi100/config/vi100ConfigSupport.h"
#include "support_lib/vi100/config/vi100ChannelGangSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SitelessHwResource.h"
//#include "utl_PinML.h"   // for utl_IPinML and utl_PinMCast
#include <functional>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <bitset>
#include <sys/utsname.h>

using namespace LTXC;
using namespace LTXC::Core;
using namespace LTXC::PHX_VI100;


class VI100_ForceDacWaveformPerformance : public LTXC::DCVAPI::DcvTaskBase
{
public:
    virtual LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& Pins);
    virtual void TaskSetup(const utl_IPinML&) {};
    virtual void TaskCleanup(const utl_IPinML&);
};
