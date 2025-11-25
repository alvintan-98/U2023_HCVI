/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentPogoMap.h" // Assure can compile standalone.
#include <map>

using namespace LTXC;
using Core::InstrumentPogoMap;

namespace {
	const std::string surfPlan("Planar");
	const std::string surfHiC ("HiCurrent");
	const std::string surfRF16("RF16");
	const std::string surfRF32("RF32");
	const std::string surfUndef("undefined");
}

//-----------------------------------------------------------------------------
InstrumentPogoMap::InstrumentPogoMap(InstrumentPogoMap::SurfaceType stype, 
									 const Core::InstrumentInfo &iInfo):
	_instrInfo(iInfo), _surfaceType(stype)
{
}

InstrumentPogoMap::~InstrumentPogoMap()
{
}

const std::string &InstrumentPogoMap::surfaceName(InstrumentPogoMap::SurfaceType stype) 
{
	switch (stype) {
	case PLANAR_SURFACE:    return surfPlan;
	case HICURRENT_SURFACE: return surfHiC;
	case RF16_SURFACE:      return surfRF16;
	case RF32_SURFACE:      return surfRF32;
	default: return surfUndef;
	}
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, const InstrumentPogoMap &rhs) { 
		rhs.print(str);
		return str; 
	}
}}

//-----------------------------------------------------------------------------
