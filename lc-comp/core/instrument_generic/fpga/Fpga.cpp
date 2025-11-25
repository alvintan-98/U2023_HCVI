/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cap/worker/capconnect/RootNavigator.h"
#include "cap/worker/server/CapServer.h"
#include "testerbus/manager/TesterBusIf.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include <string>
#include <fstream>
#include <iomanip>

#include <typeinfo> 

using namespace LTXC;
using Core::Fpga;

namespace {
    const std::string emptyStr;

	const std::string fpgaCtxMem("Core::FpgaCapPointer");
	class FpgaContextMem : public Core::HWContext::Memory {
		Cosmos::CapArea::Pointer fCap;
	public:
		FpgaContextMem(): 
			Memory(fpgaCtxMem) {
			if (!(Cosmos::CapServer::getServerMode() & Cosmos::CapServer::SessLeader))
				fCap = Cosmos::CapConnect::RootNavigator::accessSessionLeader(true);
			if (fCap.valid()) fCap->setAreaName("InstrGeneric.Fpga");
		}
		~FpgaContextMem() {}

		static Cosmos::CapArea::Pointer getCap(Core::HWContext &hwc) {
			FpgaContextMem *fMem(static_cast<FpgaContextMem*>(hwc.getNamedMemory(fpgaCtxMem)));
			if (!fMem) hwc.setNamedMemory(fpgaCtxMem, fMem = new FpgaContextMem());
			return fMem->fCap;
		}

	private: // Disallow copies of any kind.
		FpgaContextMem(const FpgaContextMem&);
		FpgaContextMem &operator=(const FpgaContextMem&);
	};
}

//---------------------------------------------------
Fpga::Fpga(const Core::InstrumentInfo &iInfo, const std::string &name, 
		   std::string const &altName, std::string const &features):
	_iInfo(iInfo), _name(name), _altName(altName), 
	_expectDesignRev(DefaultRev), _expectJTagUCode(DefaultRev),
	_supportedFeatures(features), _refOnly(false), _designRev(DefaultRev), 
	_pureDesignRev(DefaultRev & PureRevMask), _parentMod(0), _jTagDevice(0),
	_forceNext(false), _index(0), _sleepDly(0)
{
}

Fpga::~Fpga()
{
}

void Fpga::setJTagDevice(Core::JTagDevice &jdev)
{
	if (!_jTagDevice)
		_jTagDevice = &jdev;
	else 
		if (_jTagDevice != &jdev)
			COSMOS_THROW(Cosmos::RuntimeError, 
						 ("FPGA:"+_iInfo.getName()+" JtagDevice already defined"),
						 (getName()+" == "+_jTagDevice->getName()));
}

//---------------------------------------------------
bool Fpga::isSameType(Fpga const *rhs) const
{
	if (!rhs) return false;
	return !(typeid(*this) != typeid(*rhs));
}

bool Fpga::matchName(const std::string &name) const
{
	return (name == "*" || name == getName() || name == altName()) || // Need wild card/partial matching
	       (_jTagDevice && _jTagDevice->getName() == name);
}

//---------------------------------------------------
// return true if some features are supported
bool Fpga::matchFeatures(const Fpga::FeatureList &feats)
{
	_matchingFeatures.clear();
	FeatureList::const_iterator featItr(feats.begin());
	FeatureList::const_iterator const featEnd(feats.end());
	while (featItr != featEnd) {
		if (getSupportedFeatures().find(*featItr) != std::string::npos)
			_matchingFeatures.insert(*featItr);
		++featItr;
	}
	return !_matchingFeatures.empty();
}

//---------------------------------------------------
bool Fpga::isLoadCompatible(const Fpga *rhs) const
{
	if (!isSameType(rhs) || !matchName(rhs->getName())) return false;
	return (&_iInfo == &rhs->_iInfo || // Same parent instrument, no further checks needed
			_iInfo.getName() == rhs->_iInfo.getName()); // Same Instr type and name (includes parent+part)
}

//---------------------------------------------------
bool Fpga::isProgrammed(HWContext &hwc) const 
{	// FPGA without a JTag must be programmed.
	return !_jTagDevice || _jTagDevice->isProgrammed();
}

//----------------------------------------------------
bool Fpga::alwaysReload(unsigned int expJTagUCode, unsigned int expDesignRev)
{
	if ((expJTagUCode & AlwaysReload) != 0) return true;
	if ((expDesignRev & AlwaysReload) != 0) return true;
	return false;
}

bool Fpga::isLoaded(Core::HWContext &hwc, unsigned int expJTagUCode, unsigned int expDesignRev, Fpga::MatchType mtype) const
{
	if (mtype == MatchDflt) mtype = instrInfo().getInstr().getBus().getFpgaMatchType(this);

	// If MatchGE use whole revision so we do not go backwards. With exactMatch, just look at pure rev.
	unsigned int mustMatch((mtype == MatchEQ) ? RevisionMask : 0);
	unsigned int geMask   ((mtype == MatchEQ) ? 0 : GEMaxRevMask);
	bool desOK((_designRev != DefaultRev) &&
			   ((_designRev & mustMatch) == (expDesignRev & mustMatch)) &&
			   ((_designRev & geMask)    >= (expDesignRev & geMask)));
	if (!desOK && (_pureDesignRev != DefaultRev))
		desOK = (((_pureDesignRev & mustMatch) == (expDesignRev & mustMatch)) &&
				 ((_pureDesignRev & geMask)    >= (expDesignRev & geMask)));

	if (!_jTagDevice)	// If we don't have a JTAG device (like FLASH based FPGA's), then just use rev
		return ((expDesignRev == DefaultRev) || 
			((expDesignRev & ConfigLdFlgs) == NoAutoReload) || desOK);

	if (_jTagDevice->isValid()) { // FPGA with a JTag device that is not programmed cannot be programmed.
		if (!_jTagDevice->isProgrammed()) return false;
	}

	if ((mtype != MatchEQ) && (expDesignRev == DefaultRev) && (expJTagUCode == DefaultRev))
		return true; // No rev to check, must be loaded.

	if ((expDesignRev != DefaultRev) && desOK) // FPGA with an expected design rev that matches is loaded.
		return true; // Match to design rev, must be loaded.

	if (expJTagUCode != DefaultRev) { // Only look at userCode if expJTagUCode is given.

        if (((_jTagDevice->userCode() & DefaultRev) != DefaultRev) &&
            ((_jTagDevice->userCode() & mustMatch) == (expJTagUCode & mustMatch)) && 
            ((_jTagDevice->userCode() & geMask)    >= (expJTagUCode & geMask)))
            return true; // FPGA with an expected JTag UserCode that matches is loaded.

        if ((_designRev != DefaultRev) &&
            ((_designRev & mustMatch) == (expJTagUCode & mustMatch)) && 
            ((_designRev & geMask)    >= (expJTagUCode & geMask)))
            return true; // design Rev Match to JTag UserCode, must be loaded.

        if ((_pureDesignRev != DefaultRev) &&
            ((_pureDesignRev & mustMatch) == (expJTagUCode & mustMatch)) && 
            ((_pureDesignRev & geMask)    >= (expJTagUCode & geMask)))
            return true; // pureRev Match to JTag UserCode, must be loaded.
    }

	if ((expDesignRev & ConfigLdFlgs) == NoAutoReload) {
		hwc.getCOut()<< "// FPGA " << getName() << " in slot " << instrInfo().getSlotId() 
					 << " contains incorrect revision, but is marked no autoload. Recommend force loading." << std::endl;
		return true;
	}

	return false; // Not loaded to get here.
}

// FPGA's can have up to 3 images, one for each blank check, erase, and load.
const std::string &Fpga::getNewImagePath(revType cmdType)  const {
	switch (cmdType) {
	case loadType:  return _newImagePath;
	case eraseType: return _newErasePath;
	case blankType: return _newBlankPath;
	default: break;
	}
	return emptyStr;
}

void Fpga::setNewImageInfo(HWContext &hwc, std::string const &iPath, unsigned int iRev, Fpga::revType cmdType)
{
	switch (cmdType) {
	case loadType:
		_newImagePath    = iPath;
		_expectDesignRev = iRev;
		{
			Cosmos::CapArea::Pointer fCap(FpgaContextMem::getCap(hwc));
			if (fCap.valid()) {
				fCap->cacheI("Slot",   instrInfo().getSlotId());
				fCap->cacheS("Module", getParentModule()->getName());
				fCap->cacheS("Name",   getName());
				// Only set expected design rev.  File name is set when image is actually loaded.
				fCap->setI("UpdateNewImage", iRev);
			}
		}
		break;

	case eraseType:
		_newErasePath = iPath;
		break;
	case blankType:
		_newBlankPath = iPath;
		break;
	case endType:
		break;
	default:
		std::string dname(getName()+" == ");
		if (_jTagDevice) dname += _jTagDevice->getName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("FPGA:"+_iInfo.getName()+" Invalid FPGA image type."), dname);
	}
}

//---------------------------------------------------
void Fpga::print(std::ostream &str, bool fullInfo) const
{
	unsigned int devId((_jTagDevice) ? _jTagDevice->devId()    : 0);
	unsigned int uCod((_jTagDevice) ? _jTagDevice->userCode() : Fpga::DefaultRev);
	unsigned int eRev(_expectDesignRev);
	unsigned int eCod(_expectJTagUCode);
	bool isProg(!_jTagDevice || !_jTagDevice->isValid() || // Only mark as not programmed if JTag indicates.
				_jTagDevice->isProgrammed() || TesterBusIf().isSimMode());
	std::string pname;
	pname = getName();
	if (fullInfo && (!altName().empty())) pname += "|" + altName();
	if (_jTagDevice && (getName() != _jTagDevice->getName()))
		pname += ":" + _jTagDevice->getName();
	if (uCod == Fpga::DefaultRev) uCod = 0;		// Set so does not display if default or Null.
	if (eCod == Fpga::DefaultRev) eCod = 0;
    if ((eRev == Fpga::DefaultRev) && (instrInfo().getInstr().getBus().getFpgaMatchType(this) != MatchEQ)) eRev = 0;
	if (uCod  == 0xffffffff) uCod  = 0; // JTag default is -1.
	if (devId == 0xffffffff) devId = 0;
	if ((eRev != 0) && ((eRev & Fpga::DefaultRev) == (_designRev & Fpga::DefaultRev))) eRev = 0;
	if ((uCod != 0) && ((uCod & Fpga::DefaultRev) == (_designRev & Fpga::DefaultRev))) uCod = 0;
	if ((eCod != 0) && ((eCod & Fpga::DefaultRev) == (uCod & Fpga::DefaultRev))) eCod = 0;

	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<Fpga name='"<<pname<< "'>"<<std::hex;
		str << "<DesignRev>0x" << _designRev << "</DesignRev>";
		if (!isProg) str << "<NotProgrammed/>";
		if (eRev) str << "<ExpectRev>0x" << eRev << "</ExpectRev>";
		if (uCod) str << "<UserCode>0x" << uCod << "</UserCode>";
		if (eCod) str << "<ExpectCode>0x" << eCod << "</ExpectCode>";
		if (fullInfo) {
			if (devId) str << "<DevId>0x" << devId << "</DevId>";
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
		if (!isProg) str << " **NotProgrammed**";
		if (eRev) str << ", ExpectRev 0x"<< eRev;
		if (uCod) str << ", UserCode 0x" << uCod;
		if (eCod) str << ", ExpectCode 0x" << eCod;
		if (fullInfo) {
			if (devId) str << ", DevId 0x" << devId;
			if (!_imageName.empty() && !_refOnly)            str << ", Loaded with " << _imageName;
			if (!_imageName.empty() && _refOnly)            str << ", Compared against " << _imageName;
			if (!_imageFeatures.empty())        str << ", Features {" << _imageFeatures << "}";
			if (!_imageBuildId.empty())         str << ", BuildId "     << _imageBuildId;
			if (!_imagePath.empty())            str << ", ImageFile "   << _imagePath;
		}
		str << std::dec;
	}
}

//---------------------------------------------------
// Helper function for printing.
namespace LTXC { namespace Core { 
	std::ostream &operator<<(std::ostream &out, const Fpga::FeatureList &feats) {
		bool isFirst(true);
		for(Fpga::FeatureList::const_iterator itr(feats.begin()), 
				itrEnd(feats.end()); itr != itrEnd; ++itr) {
			if (!isFirst) out << ", ";
			out << *itr;
		}
		return out;
	}

	std::ostream &operator<<(std::ostream &out, Fpga const &rhs) {
		rhs.print(out,true); 
		return out; 
	}
}}
//---------------------------------------------------
