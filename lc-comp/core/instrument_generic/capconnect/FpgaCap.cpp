/*************************************************************************\    
* (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "FpgaCap.h" // Assure can compile standalone.
#include "instrument_generic/fpga/FpgaLoader.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentModule.h"
#include "testerbus/capconnect/TesterBusCap.h"
#include "testerbus/manager/InstrumentTable.h"
#include "cap/worker/driver/CapDriverCapability.h"
#include <iomanip>

using namespace LTXC;
using Core::InstrGeneric::Cap::FpgaCap;

//-------------------------------------------------------------------------------------------
namespace {
	const Cosmos::Token _fpgaCapPath  ("InstrGeneric.Fpga");

	Cosmos::CapImpl::DriverDesc _fpgaDescription("\
InstrGeneric::Fpga:  Provides access to an Fpga.");

	Cosmos::CapImpl::CallbackToken tName("Name", "Fpga name");
	Cosmos::CapImpl::CallbackToken tPath("Path", "Parent instrument/module (resource) name");
	Cosmos::CapImpl::CallbackToken tIsPrg("IsProgrammed","Programmed (FPGA is functional) query.");
	Cosmos::CapImpl::CallbackToken tIsLdd("IsLoaded","Loaded (with expected revision) query.");
	Cosmos::CapImpl::CallbackToken tIPath("ImagePath","Full Path to FPGA image file.");
	Cosmos::CapImpl::CallbackToken tIName("ImageName","FileName only of FPGA image.");
	Cosmos::CapImpl::CallbackToken tIFeat("ImageFeatures","Feature set of FPGA image.");
	Cosmos::CapImpl::CallbackToken tBldId("BuildId","Build Id of FPGA image.");
	Cosmos::CapImpl::CallbackToken tEUCod("ExpUserCode", "Expected JTag userCode value of image.");
	Cosmos::CapImpl::CallbackToken tEDRev("ExpDesignRev","Expected Design revision of image.");
	Cosmos::CapImpl::CallbackToken tDevId("DeviceId","JTag DeviceID");
	Cosmos::CapImpl::CallbackToken tUCode("UserCode","JTag UserCode");
	Cosmos::CapImpl::CallbackToken tDRev ("DesignRev","Design revision of FPGA");
	Cosmos::CapImpl::CallbackToken tPRev ("PureRev",  "Pure Revision part of DesignRev");
	Cosmos::CapImpl::CallbackToken tUpdLImg("UpdateLoadImage", "Update fpga loaded image info. True=loaded, False=refOnly");
	Cosmos::CapImpl::CallbackToken tUpdNImg("UpdateNewImage", "Update new fpga image rev / path.");

	Cosmos::CapImpl::CallbackToken tSlot("Slot",   "Slot selection of instrument");
	Cosmos::CapImpl::CallbackToken tMod ("Module", "Parent module name");

	// Instanciate (register) our factories.
	FpgaCap::Factory         _fpgaFactory;

	//-------------------------------------------------------------
	class FpgaImageUpdater : public Core::FpgaLoader {
	public:
		FpgaImageUpdater() {}
		~FpgaImageUpdater() {}

		static FpgaImageUpdater &get(Core::FpgaLoader *&updater) {
			if (updater == 0) updater = new FpgaImageUpdater();
			return *(static_cast<FpgaImageUpdater*>(updater));
		}

		enum { ImgPath, ImgName, ImgFeat, ImgBldI, UCod, DRev };
		void clear() {
			_filePath.clear();
			_imgName.clear();
			_imgFeatures.clear();
			_imgBuildId.clear();
			_expUCode = Core::Fpga::DefaultRev;
			_expDRev  = Core::Fpga::DefaultRev;
		}

		void extractCurrInfo(Core::Fpga &fpga) {
			_filePath    = fpga.getImagePath();
			_imgName     = fpga.getImageName();
			_imgFeatures = fpga.getImageFeatures();
			_imgBuildId  = fpga.getBuildId();
			_expUCode    = fpga.expectJTagUCode();
			_expDRev     = fpga.expectDesignRev();
		}

		void doUpdate(int stype, const std::string &val) {
			switch (stype) {
			case ImgPath: _filePath    = val;  return;
			case ImgName: _imgName     = val;  return;
			case ImgFeat: _imgFeatures = val;  return;
			case ImgBldI: _imgBuildId  = val;  return;
			default: return;
			}
		}

		void doUpdate(int itype, int val) {
			switch (itype) {
			case UCod: _expUCode = val;  return;
			case DRev: _expDRev  = val;  return;
			default: return;
			}
		}

		void transferData(Core::Fpga &fpga, bool refOnly) {
			updateImageInfo(fpga, refOnly);
		}

		void transferNewImg(Core::Fpga &fpga, int newRev, Cosmos::CapContext &cxt) {
			fpga.setNewImageInfo(Core::TesterBusCap::getHWC(cxt), _filePath, newRev);
		}

	private: // Disallow copies of any kind.
		FpgaImageUpdater(const FpgaImageUpdater&);
		FpgaImageUpdater &operator=(const FpgaImageUpdater&);
	};
}

//--------------------------------------------------------------------------------------------		
FpgaCap::Factory::Factory(): CapFactory(_fpgaCapPath.str())
{
	if (this != &_fpgaFactory)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrGeneric::CapFactory(Fpga) only supports singleton existence.",
					 "Multiple existence requested");

	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tSlot, this,&FpgaCap::selSlot,&FpgaCap::getSlot));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tMod,  this,&FpgaCap::selMod,&FpgaCap::getMod));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tName, this,&FpgaCap::selFpga,&FpgaCap::getName));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tPath, this,0,&FpgaCap::getPath));
	add(new Cosmos::CapDriverBCallback<FpgaCap,FpgaCap::Factory>(tIsPrg,this,0,&FpgaCap::isProged));
	add(new Cosmos::CapDriverBCallback<FpgaCap,FpgaCap::Factory>(tIsLdd,this,0,&FpgaCap::isLoaded));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tIPath,this,&FpgaCap::setImgPath,&FpgaCap::getImgPath));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tIName,this,&FpgaCap::setImgName,&FpgaCap::getImgName));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tIFeat,this,&FpgaCap::setImgFeat,&FpgaCap::getImgFeat));
	add(new Cosmos::CapDriverSCallback<FpgaCap,FpgaCap::Factory>(tBldId,this,&FpgaCap::setImgBldI,&FpgaCap::getBuildId));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tDevId,this,0,&FpgaCap::getDevId));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tUCode,this,0,&FpgaCap::getUCode));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tDRev, this,0,&FpgaCap::getDesRev));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tPRev, this,0,&FpgaCap::getPurDRev));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tEUCod,this,&FpgaCap::setExpUCod,&FpgaCap::getExpUCod));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tEDRev,this,&FpgaCap::setExpDRev,&FpgaCap::getExpDRev));

	add(new Cosmos::CapDriverBCallback<FpgaCap,FpgaCap::Factory>(tUpdLImg,this,&FpgaCap::updLoadImg,0));
	add(new Cosmos::CapDriverICallback<FpgaCap,FpgaCap::Factory>(tUpdNImg,this,&FpgaCap::updNewImg,0));
}

FpgaCap::Factory::~Factory()
{
}

void FpgaCap::Factory::doInit(Cosmos::CapContext&)
{
}

void FpgaCap::Factory::doReset(Cosmos::CapContext&) 
{
}

const Cosmos::CapImpl::DriverDesc &FpgaCap::Factory::getDescription() const 
{
	return _fpgaDescription;
}

FpgaCap *FpgaCap::Factory::driverTokenHandler(Cosmos::CapContext &cxt, Cosmos::CapImpl::CallBack*) 
{
	FpgaCap *dvr(static_cast<FpgaCap*>(cxt.getDriver(this)));
	if (!dvr) cxt.setDriver(&_fpgaFactory, dvr = new FpgaCap(0));
	return dvr;
}

const Cosmos::CapRoute::Node *FpgaCap::Factory::stuff(Cosmos::CapContext &cxt, Core::Fpga &fp)
{
	cxt.setDriver(&_fpgaFactory, new FpgaCap(&fp));
	return _fpgaFactory.getRouteNode(_fpgaCapPath, cxt);
}

//--------------------------------------------------------------------------------------------		
FpgaCap::FpgaCap(Core::Fpga *fp):
  CapDriver(_fpgaFactory), _inst(0), _mod(0), _fpga(fp), _imgUpd(0), _fpgaIdx(0)
{
	if (_fpga)
		FpgaImageUpdater::get(_imgUpd).extractCurrInfo(*_fpga);	
}

FpgaCap::~FpgaCap()
{
	if (_imgUpd) delete _imgUpd;		
}

//-----------------------------------------------------------------------------
void FpgaCap::getSlot(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_fpga) val = -1;
	else val = _fpga->instrInfo().getSlotId();
}

void FpgaCap::getMod(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (_fpga && _fpga->getParentModule())
		val = _fpga->getParentModule()->getName();
	else 
		val.clear();
}

void FpgaCap::getName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (!_fpga) val.clear();
	else val = _fpga->getName();
}

void FpgaCap::getPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext &cxt)
{
	if (!_fpga) val.clear();
	else {
		val = _fpga->instrInfo().getPathName();
		if (_fpga->getParentModule()) {
			val += ":";
			val += _fpga->getParentModule()->getName();
		}
	}
}

void FpgaCap::getImgPath(const Cosmos::Token&, std::string &val, Cosmos::CapContext&) 
{
	if (!_fpga) val.clear();
	else val = _fpga->getImagePath();
}

void FpgaCap::getImgName(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)\
{
	if (!_fpga) val.clear();
	else val = _fpga->getImageName();
}

void FpgaCap::getImgFeat(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (!_fpga) val.clear();
	else val = _fpga->getImageFeatures();
}

void FpgaCap::getBuildId(const Cosmos::Token&, std::string &val, Cosmos::CapContext&)
{
	if (!_fpga) val.clear();
	else val = _fpga->getBuildId();
}

void FpgaCap::getDevId(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	JTagDevice *jdev(0);
	if (_fpga) jdev = _fpga->jTagDevice();
	if (jdev) val = jdev->devId();
	else val = 0;
}

void FpgaCap::getUCode(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	JTagDevice *jdev(0);
	if (_fpga) jdev = _fpga->jTagDevice();
	if (jdev) val = jdev->userCode();
	else val = 0;
}

void FpgaCap::getDesRev(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_fpga) val = 0;
	else val = _fpga->getDesignRev();
}

void FpgaCap::getPurDRev(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_fpga) val = 0;
	else val = _fpga->getPureDesignRev();
}

void FpgaCap::getExpDRev(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_fpga) val = 0;
	else val = _fpga->expectDesignRev();
}

void FpgaCap::getExpUCod(const Cosmos::Token&, int &val, Cosmos::CapContext&)
{
	if (!_fpga) val = 0;
	else val = _fpga->expectJTagUCode();
}

void FpgaCap::isProged(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	if (!_fpga) val = 0;
	else val = _fpga->isProgrammed(TesterBusCap::getHWC(cxt));
}

void FpgaCap::isLoaded(const Cosmos::Token&, bool &val, Cosmos::CapContext &cxt)
{
	if (!_fpga) val = 0;
	else val = _fpga->isLoaded(TesterBusCap::getHWC(cxt));
}

//-----------------------------------------------------------------------
void FpgaCap::setImgPath(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::ImgPath, val);
}

void FpgaCap::setImgName(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::ImgName, val);
}

void FpgaCap::setImgFeat(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::ImgFeat, val);
}

void FpgaCap::setImgBldI(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::ImgBldI, val);
}

void FpgaCap::setExpUCod(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::UCod, val);
}

void FpgaCap::setExpDRev(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	FpgaImageUpdater::get(_imgUpd).doUpdate(FpgaImageUpdater::DRev, val);
}

void FpgaCap::updLoadImg(const Cosmos::Token&, bool val, Cosmos::CapContext&, bool)
{
	if (_fpga && _imgUpd)
		FpgaImageUpdater::get(_imgUpd).transferData(*_fpga, !val);
}

void FpgaCap::updNewImg(const Cosmos::Token&, int val, Cosmos::CapContext &cxt, bool)
{
	if (_fpga && _imgUpd)
		FpgaImageUpdater::get(_imgUpd).transferNewImg(*_fpga, val, cxt);
}

//--------------------------------------------------------------------------------------------		
void FpgaCap::selSlot(const Cosmos::Token&, int val, Cosmos::CapContext&, bool)
{
	Core::Instrument *tmpInst = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(val);
	if (!tmpInst) {
		std::stringstream detail;
		detail<<"Slot "<<val<<". Valid slots: "<< Core::TesterBus::InstrumentTable::getInstrumentTable().getAllSlots();
		COSMOS_THROW(Cosmos::RuntimeError, "FpgaCap: Slot not available.", detail.str())
	}
	if (_inst != tmpInst) { // Keep track of consecutive calls for the same instrument
	  _mod  = 0;
	  _inst = tmpInst;
	}
}

void FpgaCap::selMod(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_inst) {
		std::stringstream detail;
		detail<<"Module "<<val; 
		COSMOS_THROW(Cosmos::RuntimeError, "FpgaCap:setS(Module) Instrument not selected", detail.str())
	}
	Core::InstrumentModule *tmpMod = _inst->findModule(val);
	if (!tmpMod) {
		Instrument::InstrModList lst(_inst->listModules());
		std::stringstream detail;
		detail<<"Module "<<val<<" selected, available:";
		for(int i(0); i < lst.size(); ++i)
			detail<<(i>0?',':' ')<<lst[i]->getName();
		COSMOS_THROW(Cosmos::RuntimeError, "FpgaCap:setS(Module) Module not available.", detail.str())
	}
	if (_mod != tmpMod) { // Keep track of consecutive calls for the same module
	  _fpga = 0;
	  _fpgaIdx = 0;
	  _lastFpgaName.clear();
	  _mod = tmpMod;
	}
}

void FpgaCap::selFpga(const Cosmos::Token&, const std::string &val, Cosmos::CapContext&, bool)
{
	if (!_mod) {
		std::stringstream detail;
		detail<<"Fpga "<<val; 
		COSMOS_THROW(Cosmos::RuntimeError, "FpgaCap:setS(Name) Module not selected", detail.str())
	}
	_fpga = 0;
	if (_lastFpgaName == val) // Everytime we call this consecutively, bump to the next same named FPGA
	  _fpgaIdx++;
	else {
	  _lastFpgaName = val; // Different FPGA name, reset to first instance of it
	  _fpgaIdx = 0;
	}
	FpgaList lst(_mod->getFpgaList());
	int idx(0);
	// Iterate through all FPGA's on module and find the Nth named one
	for (FpgaList::iterator fpgaIter(lst.begin());fpgaIter != lst.end();fpgaIter++) {
	  if ((*fpgaIter)->getName() == val && idx++ == _fpgaIdx) {
	    _fpga = *fpgaIter;
	    break;
	  }
	}
	if (!_fpga) {
		const FpgaList lst(_mod->getFpgaList());
		std::stringstream detail;
		detail<<"Fpga "<<val<<" selected, available:";
		for(int i(0); i < lst.size(); ++i)
			detail<<(i>0?',':' ')<<lst[i]->getName();
		COSMOS_THROW(Cosmos::RuntimeError, "FpgaCap:setS(Name) Fpga not available.", detail.str())
	}
	FpgaImageUpdater::get(_imgUpd).extractCurrInfo(*_fpga);	
}
