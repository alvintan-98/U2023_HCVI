/*************************************************************************\
* (c) Copyright 2010-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*
 * Time capture for InstrGeneric Dll load start time. File is located in zzdllstart 
 * directory so it is the first file process in the dll initialization process.
 * This assures the time mark encompasses the load process of the DLL.
 * 
 * A matching capture occurs in _dllmain/DllMain after initialization is complete.
 * 
 */
#include "cosmlib/time/CpuTickTime.h" 

namespace {						// Local (static) private data.
	LTXC::Cosmos::CpuTickTime::RawTickVal _startTag = LTXC::Cosmos::CpuTickTime::readCpuClockCount();
}

// Dll initialization startTime access.
//   ** end time is available from matching method:
// 	  dllTimeTag_InstrGenericEnd(); in _dllmain/DllMain.cpp
namespace LTXC { namespace Core {
	Cosmos::CpuTickTime::RawTickVal dllTimeTag_InstrGenericStart() {
		return _startTag;
	}
}}
