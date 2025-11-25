/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "udc_brick.h" // first include to assure can compile standalone.
#include "include/dev/UTLRFCommon.h"
#include "instrument_generic/generic/Instrument.h"

using namespace UTL;
using namespace LTXC;
using namespace mmWave_UpDownConverter;

//-----------------------------------------------------------------------------------------------
UDC_BRICK::UDC_BRICK(Xseries::RF_ModuleSupportBoard &msb, int i):
	RFSystem::MsbBrick(msb, i, (i&1?"UDC1":"UDC2"))
{
}

UDC_BRICK::~UDC_BRICK()
{
}

//------------------------------------------------------------
namespace {
    class UdcMod : public RFSystem::MsbModule {
        virtual ~UdcMod() {}
    public:
        UdcMod(Xseries::RF_BrickModule &par, int id): RFSystem::MsbModule(par, id) {}
        void reset(Core::HWContext&, bool full=true) {}
    };
}

void UDC_BRICK::finalizeConfig()
{
	const Core::Instrument::InstrModList &modList(getInstrInfo().getInstr().getModules());
	for(unsigned int i(0); i < modList.size(); ++i) {
		Core::InstrumentModule *mod(modList[i]);
		if (mod == &getConfigMod()) continue; // MSB Brick module.

		LTXC::Xseries::RF_BrickModule *bMod(dynamic_cast<LTXC::Xseries::RF_BrickModule*>(mod));
		if (bMod) {
			setMsbModule(new UdcMod(*bMod, bMod->getModNum()));
			if (bMod->isPortMod()) _portIds.push_back(bMod->getModNum());
			if (bMod->isDistMod()) _muxIds.push_back(bMod->getModNum());
		}
		else if (!mod->getName().compare(0,5,"RsUdc",5)) {
			int udId(mod->getName().back() - '0');
			if ((udId >= 1) && (udId <= 4))
				_rsMods[udId] = new UD_RSModule(*mod, udId);
		}
	}
}

RFSystem::MsbModule* UDC_BRICK::getMuxModule(int id) const 
{
	id -= RF_MODULE_1;
	if ((id >= 0) && (id < (int)_muxIds.size()))
		return getMsbModule(_muxIds[id]);
	return 0;
}

RFSystem::MsbModule* UDC_BRICK::getPortModule(int id) const 
{
	id -= RF_MODULE_1;
	if ((id >= 0) && (id < (int)_portIds.size()))
		return getMsbModule(_portIds[id]);
	return 0;
}

int UDC_BRICK::getMuxId(int id) const
{
	for(unsigned int i(0); i < _muxIds.size(); ++i) 
		if (_muxIds[i] == id)
			return RF_MODULE_1 + i;
	return -1;
}

int UDC_BRICK::getPortId(int id) const
{
	for(unsigned int i(0); i < _portIds.size(); ++i) 
		if (_portIds[i] == id)
			return RF_MODULE_1 + i;
	return -1;
}

UD_RSModule *UDC_BRICK::getUdModule(int id) const
{
	RSModMap::const_iterator itr(_rsMods.find(id));
	if (itr != _rsMods.end()) return itr->second;
	return 0;
}

void UDC_BRICK::initialize(Core::HWContext &hwc)
{ // For program startup.
}

void UDC_BRICK::shutdown(Core::HWContext &hwc)
{ // For program shutdown.
}

void UDC_BRICK::reset(LTXC::Core::HWContext&, bool full)
{
}

void UDC_BRICK::dump(Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<"UDC_Brick"<<getBrickId();
	if (!getName().empty()) ostr<<":"<<getName();
	ostr<<", "<<getId()
		<<std::endl;
	std::string noffs(offs+" ");
	for(auto itr(_msbModMap.begin()), etr(_msbModMap.end()); itr != etr; ++itr) {
		ostr<<noffs;
		if      (itr->second->getConfigMod().isPortMod()) ostr<<"Port"<<getPortId(itr->second->getModuleId())<<":";
		else if (itr->second->getConfigMod().isDistMod()) ostr<<"Mux"<<getMuxId(itr->second->getModuleId())<<":";
		ostr<<"Mod"<<itr->second->getModuleId();
		if (!itr->second->getName().empty()) ostr<<":"<<itr->second->getName();
		ostr<<", "<<itr->second->getId()
			<<std::endl;
	}
	for(auto itr(_rsMods.begin()), etr(_rsMods.end()); itr != etr; ++itr)
		itr->second->dump(hwc, ostr, noffs);
}

//-----------------------------------------------------------------------------------------------
UD_RSModule::UD_RSModule(Core::InstrumentModule &mod, int i):
	_modId(i), _configMod(mod)
{
}

UD_RSModule::~UD_RSModule()
{
}

void UD_RSModule::sendCommand(LTXC::Core::HWContext&, int, double, double)
{
}

void UD_RSModule::sendCommand(LTXC::Core::HWContext&, const std::string&)
{
}

std::string UD_RSModule::readResponse(LTXC::Core::HWContext&)
{
	return "";
}

void UD_RSModule::dump(LTXC::Core::HWContext &hwc, std::ostream &ostr, const std::string &offs)
{
	ostr<<offs<<getConfigMod().getName()
		<<", "<<getId()
		<<std::endl;
}

//-----------------------------------------------------------------------------------------------
