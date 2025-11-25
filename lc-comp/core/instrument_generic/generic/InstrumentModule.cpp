/*************************************************************************\    
* (c) Copyright 2002-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/string_util/OStreamFlags.h"
#include "Instrument.h"
#include "InstrumentBusSM.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrumentModule;

//-----------------------------------------------------------------------------
InstrumentModule::InstrumentModule(const Core::InstrumentInfo &iInfo, const std::string &name):
	_parInstr(&iInfo), _rsrcId(0), _name(name)
{
}

InstrumentModule::~InstrumentModule()
{
}

void InstrumentModule::updateInstrInfo(const Core::InstrumentInfo &iInfo, const std::string &name)
{
	_parInstr = &iInfo;
	if (!name.empty()) _name = name;
}

const Core::ResourceId &InstrumentModule::getRsrcId() const
{
	if (_rsrcId) return *_rsrcId;
	return InstrumentConfig::getRsrcId();
}

const Cosmos::BitMask &InstrumentModule::getRsrcList() const
{
	if (_rsrcId) return _rsrcId->getMask();
	return InstrumentConfig::getRsrcList();
}

int InstrumentModule::getBaseRsrc() const 
{
	if (_rsrcId) return _rsrcId->getMask().first();
	return InstrumentConfig::getBaseRsrc();
}

//-----------------------------------------------------------------------------
bool InstrumentModule::isAlive(Core::HWContext&, std::ostream *str) const
{
	bool alive(_state == IsAlive);	// Default for modules with no registers.
	if (str) *str << getStateString(alive);
	return alive;
}

//-----------------------------------------------------------------------------
void InstrumentModule::setFpgaDesignRev(Core::Fpga &fpga, unsigned int rev, unsigned int pureRev)
{
	fpga._designRev = rev;
	if (pureRev == 0xFFFFFFFF)
		fpga._pureDesignRev = rev & 0xFFFFFF00;
	else
		fpga._pureDesignRev = pureRev;

}

//-----------------------------------------------------------------------------
void InstrumentModule::registerFpga(Core::Fpga &fpga, bool forceNext)
{
	fpga._parentMod = this;
	fpga._forceNext = forceNext;
	_myFpgas.push_back(&fpga);
}

Core::Fpga *InstrumentModule::findFpga(std::string const &name) const
{
	for(FpgaList::const_iterator itr(_myFpgas.begin()), 
			eItr(_myFpgas.end()); itr != eItr; ++itr)
		if (name == (*itr)->getName()) return (*itr);
	return 0;
}

Core::Fpga &InstrumentModule::getFpga(std::string const &name) const
{
	Fpga *fpga(findFpga(name));
	if (fpga) return *fpga;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 (getName()+" Fpga not available"), ("Fpga: "+name));
}

//-----------------------------------------------------------------------------
void InstrumentModule::addFpgasToList(Core::FpgaList &fpgaList, const std::string &name)
{
	if (doesExist())
		for (FpgaList::iterator iter = _myFpgas.begin(); (iter != _myFpgas.end()); iter++) {
			Fpga *fpga(*iter);
			if (fpga->matchName(name))
				fpgaList.push_back(fpga);
		}
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void InstrumentModule::hwProbe(Core::HWContext &hwc)
{	// If the bus is not available nothing else can exist.
	_state = ((getInstrInfo().getInstr().getBus().isConfigured())
			  ? Instanciated : NonExistent);
}

void InstrumentModule::configInitialize(Core::HWContext &hwc, InstrumentModule::ConfigMode cmode)
{								
	validId(hwc);
	if (doesExist()) {
		// Do what we need to prior to Fpga loading.
		bool alreadyProgrammed = true;
		if (cmode == Reload)
			alreadyProgrammed = false;
		else {
			for (FpgaList::iterator iter = _myFpgas.begin(); (iter != _myFpgas.end()); iter++) {
				Fpga *fpga(*iter);
				if (!fpga->isProgrammed(hwc))
					alreadyProgrammed = false;
			}
		}
		_state = ((alreadyProgrammed) ? Configured : NeedsFpga);

		// If all Fpga's are already loaded, do configFinalize to try to
		//  eliminate as many Fpga's as possible from being reloaded.
		if ((_state == Configured) && (cmode == Load))
			configFinalize(hwc, cmode);
	}
}

bool InstrumentModule::verifyConfig(Core::HWContext &hwc) 
{								
	bool err((_state == ConfigError) || (_state == NeedsFpga));
	if (_state > NeedsFpga) {
	        _errState = NoErr; // Clear out initially, will set error state again if FPGA revs are not correct
		for (FpgaList::iterator iter = _myFpgas.begin(); (iter != _myFpgas.end()); iter++) {
			Fpga *fpga(*iter);
			if (!fpga->isLoaded(hwc)) {
				err = true;
				break;
			}
		}
		if (err) _errState = RevErr; // Indicate there is an error with the FPGA revision
	}
	return !err; // Return true if we verify correctly.  False == Error.
}

//-----------------------------------------------------------------------------
void InstrumentModule::setRsrcList(Cosmos::BitMask rList) 
{
	if (rList.empty()) return;
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	std::stringstream sstr;		// Create our slot/module specific resource group.
	sstr<<"Slot"<<getSlotId()<<"_"<<getName();
	_rsrcId = &rMgr.createResourceGroup(sstr.str(),rList);

	std::stringstream tstr;		// Create our type/module specific resource group.
	tstr<<getInstrTypeInfo().getTypeName()<<"_"<<getName();
	const Core::ResourceId *typeId(rMgr.findResourceId(tstr.str().c_str()));
	if (typeId) rList |= typeId->getMask(); // Accumulate resources across all slots.
	rMgr.createResourceGroup(tstr.str(), rList);
}

//-----------------------------------------------------------------------------
void InstrumentModule::displayConfig(Core::HWContext &hwc, std::ostream &str, 
									 Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
	if (Cosmos::OStreamFlags::isXml(str)) {
		str <<offsIn<<"<Module>";
		if ((int) flgs & ConfigDisplay::Id) {
			str << *this << "<IsAlive>";
			isAlive(hwc, &str);
			str<<"</IsAlive>"<<std::endl<<offsIn;
			if (hasTemp()) {
				str<<"<Temp>"<<getTemp(hwc); // Include cold if present.
				if (hasTemp(false)) str<<" "<<getTemp(hwc,false);
				str<<"</Temp>";
			}
		}
		else if ((int) flgs & ConfigDisplay::Name)
		  str << *this << std::endl << offsIn;
		displayExtra(hwc, str, flgs, "");
		if (doesExist() && ((int) flgs & ConfigDisplay::Fpgas))
			for (FpgaList::const_iterator itr(_myFpgas.begin()); itr!=_myFpgas.end(); itr++)
				str << *(*itr);
		str <<"</Module>"<<std::endl;
		return;
	}

	std::string offs(offsIn);
	if ((int) flgs & ConfigDisplay::Id) {
		str << offs << *this << "  ";
		isAlive(hwc, &str);
		if (hasTemp()) str<<" Temp="<<getTemp(hwc);
		str << std::endl;
		offs += "  ";
	}
	else if ((int) flgs & ConfigDisplay::Name) {
	  str << offs << *this << std::endl;
	  offs += "  ";
	}
	else if (((int) flgs & ConfigDisplay::Errors) && doesExist() && (!isConfigured() || _errState > NoErr)) {
		str << offs << "Module ConfigError: "<<getName()<<" == ";
		isAlive(hwc, &str);
		if (_state == NeedsFpga || _errState > NoErr)
			for (FpgaList::const_iterator itr(_myFpgas.begin()); itr!=_myFpgas.end(); itr++) {
				if (!(*itr)->isLoaded(hwc)) {
					(*itr)->print(str<<", ",false);
					// The following statement was removed so all FPGA's that are incorrect are printed.
					//					break;
				}
			}
		str << std::endl;
	}
	displayExtra(hwc, str, flgs, offs);
	if (doesExist() && ((int) flgs & ConfigDisplay::Fpgas))
		for (FpgaList::const_iterator itr(_myFpgas.begin()); itr!=_myFpgas.end(); itr++)
			str << offs << *(*itr) << std::endl;
}

//-----------------------------------------------------------------------------
void InstrumentModule::print(std::ostream &str) const
{
	bool hasId(&getId() != &getInstrInfo().getId());
	if(Cosmos::OStreamFlags::isXml(str)) {
		str << "<Mod name='"<<_name;
		if (hasId) str <<"'>" << getId() << "</Mod>";
		else str <<"'/>";
	}
	else {
		str <<"Mod:"<<std::left<<std::setw(9)<< (_name+":: ")<<std::right;
		if (hasId) str <<getId();
	}
}

//-----------------------------------------------------------------------------
