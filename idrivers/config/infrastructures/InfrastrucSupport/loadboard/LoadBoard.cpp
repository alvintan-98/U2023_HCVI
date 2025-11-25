/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "LoadBoard.h" // Assure can build standalone
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "cosmlib/silo/Silo.h"
#include "cosmlib/string_util/OStreamFlags.h"
#include "LBEepSec.h"

using namespace LTXC;
using namespace CommonSys;
using CommonSys::LoadBoard;

namespace {
	std::string makeName(const Core::InstrumentInfo &info, LoadBoard::HwInterface &hwIf) {
		std::stringstream sstr;
		sstr << info.getId().getName();
		sstr << "HwIf";
		sstr << hwIf.getProvider().getSlotId();
		return sstr.str();
	}

	static const Core::InstrumentId _adapterWithNoLbrdId("LoadBoard", "AdapterOnly", "00");
	static const Core::InstrumentId _notPresentLbrdId("LoadBoard", "NotPresent", "00");
	static const Core::InstrumentId _nonEepromLbrdId("LoadBoard", "NoEeprom", "00");

}

//-----------------------------------------------------------------------------
LoadBoard::LoadBoard(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf): 
    Instrument(brdId), _myBus(_instrInfo, makeName(_instrInfo, hwIf))
{
}

LoadBoard::LoadBoard(const Core::InstrumentId &brdId, const std::string &ifname):
    Instrument(brdId), _myBus(_instrInfo, ifname)
{
}

LoadBoard::~LoadBoard() 
{
}

const Core::InstrumentId &LoadBoard::adapterWithNoLbrd() {
	return _adapterWithNoLbrdId;
}
const Core::InstrumentId &LoadBoard::notPresentLbrd() {
	return _notPresentLbrdId;
}
const Core::InstrumentId &LoadBoard::nonEepromLbrd() {
	return _nonEepromLbrdId;
}

LoadBoard::HwInterface &LoadBoard::getHwInterface() 
{
	return _myBus.getHwInterface();
}
			
const std::string &LoadBoard::getInstallDir() const
{
	static std::string installDir = Cosmos::FileUtil::getArchPath();
	return installDir;
}

Core::Eeprom &LoadBoard::getUserData()
{
	Core::Eeprom *eep(findEeprom(LBEepSec::secName(LBEepSec::User)));
	if (eep) return *eep;
	return Core::Eeprom::getNullEeprom();
}

namespace {
	const std::string _lbrdXmlTag("LoadBoard");
}

const std::string &LoadBoard::xmlTagName() const
{
	return _lbrdXmlTag;
}

void LoadBoard::print(std::ostream &str) const
{
	if (Cosmos::OStreamFlags::isXml(str))
		str << "<InstrId><LoadBoard/>"<< getId() << "</InstrId>";
	else {
		str <<getInstrInfo().getIndexName()<<" ";
		str << "Slot[" << getSlotId() << "]:";
		if (!getId().getFullName().empty())
			str << getId().getFullName();
		if (getId().partNum().empty())
			return;
		str << ", PN# " << getId().partNum()
			<< ", SN# " << getId().serialNum()
			<< ", VRev " << getId().getFullVRev();
		if (!getId().comment().empty())
			str << ", Comment \""<<getId().comment()<<"\"";
		if (!getUniqueId().empty()) 
			str << ", UniqId " << getUniqueId();
	}
}

//-----------------------------------------------------------------------------
LoadBoard::LoadBoardBusSM::LoadBoardBusSM(const Core::InstrumentInfo &iInfo, const std::string &name):
	InstrumentBusSM(iInfo, name), _eLink(iInfo), _hwIf(0)
{
}

LoadBoard::LoadBoardBusSM::~LoadBoardBusSM()
{
}

void LoadBoard::LoadBoardBusSM::finalizeConstruction(LoadBoard::HwInterface &hwIf)
{
	if (_hwIf)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "LoadBoardBusSM:finalizeConstruction Illegal setup",
					 "Redefinition of HwInterface not allowed");
	_hwIf = &hwIf;

	if (&hwIf.regBus() != &Core::RegisterBus::getNullBus())
		_regBuses.push_back(&hwIf.regBus()); // [0] - Lbrd Bus
	_i2cBuses.push_back(&hwIf.idI2c());  // [0] - Id I2c interface.
	_i2cBuses.push_back(&hwIf.i2cBus()); // [1] - LbrdI2c for user
}

LoadBoard::HwInterface &LoadBoard::LoadBoardBusSM::getHwInterface() 
{
	if (_hwIf) return *_hwIf;

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "LoadBoardBusSM:getHwInterface Illegal setup", 
				 "HwInterface not available");
}
			
void LoadBoard::LoadBoardBusSM::registerEeprom(Core::Eeprom &eep)
{
	_lbrdEeps.push_back(&eep);
}

Core::Eeprom *LoadBoard::LoadBoardBusSM::findEeprom(const std::string &name, std::string *avList)
{
	Cosmos::Token tok(name.c_str());
	for(unsigned int i(0); i < _lbrdEeps.size(); ++i) {
		if (tok == _lbrdEeps[i]->getName().c_str())
			return _lbrdEeps[i];
	}
	for(unsigned int i(0); i < _lbrdEeps.size(); ++i) {
		size_t pos = _lbrdEeps[i]->getName().find_last_of('-');
		if (pos != std::string::npos) {
			std::string suffix(_lbrdEeps[i]->getName().substr(pos+1));
			if (tok == suffix.c_str())
				return _lbrdEeps[i];
		}
	}

	if (avList && name.empty()) {
		for(unsigned int i(0); i < _lbrdEeps.size(); ++i) {
			if (i > 0) *avList += ',';
			*avList += _lbrdEeps[i]->getName();
		}
		return 0;
	}
	return 0;
}

Core::RegisterBus &LoadBoard::LoadBoardBusSM::getAssignedRegBus(int)
{
	if (!_regBuses.empty()) return *_regBuses[0]; // Return the loadboard RegisterBus interface.
	return Core::RegisterBus::getNullBus();
}

void LoadBoard::LoadBoardBusSM::print(std::ostream &str) const
{
	if(Cosmos::OStreamFlags::isXml(str))
		str <<std::hex<< "<LbrdIf>"
			<< getName() << "<RsrcId>"<<getRsrcId()<<"</RsrcId>"
			<<"</LbrdIf>";
	else
		str <<"LbrdIf:: " << getName() <<", RsrcId "<<getRsrcId();
}

//-----------------------------------------------------------------------------
LoadBoardFactoryItf::LoadBoardFactoryItf(const Cosmos::PooledString &name):
	SiloFactoryInterface(name, getSilo()), _strName(name.cString())
{
}

LoadBoardFactoryItf::~LoadBoardFactoryItf()
{
}

Cosmos::Silo &LoadBoardFactoryItf::getSilo() {
	return Cosmos::Silo::Manager::getSilo(Cosmos::PooledString("LoadBrdFactory"));
}

//-----------------------------------------------------------------------------
const std::string &LoadBoardFactoryItf::findInstallDir()
{
	if (_installDir.empty() && !pluginPath().empty()) {
		Cosmos::PooledString idir(CommonSys::PluginFinder::getInstallDir(pluginPath()));
		if (!idir.empty())
			_installDir = idir;
		else {
			const std::string path(pluginPath());
			std::string::size_type x(path.find_last_of('/'));
			std::string::size_type y(path.find("lib",x));
			std::string::size_type z(path.find(".so",y));
			if ((x > 0) && (z != std::string::npos))
				_installDir = path.substr(0, x);
		}
	}
	return _installDir;
}

//-----------------------------------------------------------------------------
