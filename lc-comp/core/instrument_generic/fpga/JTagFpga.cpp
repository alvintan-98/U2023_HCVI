/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "JTagFpga.h" // Assure can compile standalone.
#include "JTagLoader.h"

using namespace LTXC;
using Core::JTagFpga;

//---------------------------------------------------
JTagFpga::JTagFpga(const Core::InstrumentInfo &iInfo, const std::string &name, 
				   const std::string &altName, const std::string &features):
	Fpga(iInfo, name, altName, features)
{
}

//---------------------------------------------------
bool JTagFpga::isLoadCompatible(const Core::Fpga *rhs) const
{
	if (!Fpga::isLoadCompatible(rhs)) return false;
	JTagDevBase const *const jDev = getJTagProgDevice();
	return (!jDev) ? false : jDev->isCompatible(rhs->getJTagProgDevice());
}

Core::JTagDevBase *JTagFpga::getJTagProgDevice() const
{
	return _jTagDevice;
}

Core::FpgaLoader *JTagFpga::getFpgaLoader() const
{
	return new JTagLoader(getImagePath());
}

void JTagFpga::refreshImageCache() const
{
	JTagLoader::refreshImages(false);
}

//---------------------------------------------------
