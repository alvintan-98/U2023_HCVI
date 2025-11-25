/*************************************************************************\    
* (c) Copyright 2009-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SpiFlashFpga.h" // 1st include to assure can compile standalone
#include "SpiFlashLoader.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <iomanip>

using namespace LTXC;
using Core::SpiFlashFpga;

//-----------------------------------------------------------------------------
SpiFlashFpga::SpiFlashFpga(const Core::InstrumentInfo &i, const std::string &n, Core::SpiFlash &f, Core::Fpga::LoadAssist *lda, bool mirrorInv):
        JTagFpga(i, n), _flashDev(f), _loadPort(lda), _mirrorInv(mirrorInv)
{
}

SpiFlashFpga::~SpiFlashFpga()
{
}

//-----------------------------------------------------------------------------
Core::FpgaLoader *SpiFlashFpga::getFpgaLoader() const
{
	return new SpiFlashLoader(_mirrorInv);
}

void SpiFlashFpga::refreshImageCache() const
{
	SpiFlashLoader::refreshImages(false);
}

bool SpiFlashFpga::isLoadCompatible(const Core::Fpga *rhs) const
{ // Spi Fpgas with same file can always load in parallel with the SpiFlashLoader.
	return dynamic_cast<const SpiFlashFpga *>(rhs) != 0;
}

bool SpiFlashFpga::isProgrammed(Core::HWContext&) const
{ // An Eeprom loaded Fpga is always in a programmed state after power-on.
	return true;
}

//---------------------------------------------------
void SpiFlashFpga::print(std::ostream &str, bool fullInfo) const
{
	unsigned int eRev(_expectDesignRev);
	std::string pname;
	pname = getName();
	if (fullInfo && (!altName().empty())) pname += "|" + altName();
	pname += ":" + _flashDev.getBus().name();
    if ((eRev == Fpga::DefaultRev) && (instrInfo().getInstr().getBus().getFpgaMatchType(this) != MatchEQ)) eRev = 0;
	if ((eRev != 0) && ((eRev & Fpga::DefaultRev) == (_designRev & Fpga::DefaultRev))) eRev = 0;

	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<Fpga name='"<<pname<< "'>"<<std::hex;
		str << "<DesignRev>0x" << _designRev << "</DesignRev>";
		if (eRev) str << "<ExpectRev>0x" << eRev << "</ExpectRev>";
		if (fullInfo) {
			if (!_imageName.empty())     str << "<ImageName>" << _imageName << "</ImageName>";
			if (!_imageFeatures.empty()) str << "<Features>"  << _imageFeatures << "</Features>";
			if (!_imageBuildId.empty())  str << "<BuildId>"   << _imageBuildId << "</BuildId>";
			if (!_imagePath.empty())     str << "<ImageFile>" << _imagePath << "</ImageFile>";
		}
		str << "</Fpga>" << std::dec;
	}
	else {
		str << "Fpga:";
		if (fullInfo) {
			pname += "::";
			str << std::left << std::setw(10) << pname << std::right;
		}
		else str <<pname <<" ";
		str << "DesignRev 0x" << std::hex << _designRev;
		if (eRev) str << ", ExpectRev 0x"<< eRev;
		if (fullInfo) {
			if (!_imageName.empty() && !_refOnly)            str << ", Loaded with " << _imageName;
			if (!_imageName.empty() && _refOnly)            str << ", Compared against " << _imageName;
			if (!_imageFeatures.empty())        str << ", Features {" << _imageFeatures << "}";
			if (!_imageBuildId.empty())         str << ", BuildId "     << _imageBuildId;
			if (!_imagePath.empty())            str << ", ImageFile "   << _imagePath;
		}
		str << std::dec;
	}
}
//-----------------------------------------------------------------------------
